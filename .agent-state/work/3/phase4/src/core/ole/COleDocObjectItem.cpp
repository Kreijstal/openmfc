// COleDocObjectItem: an active document in a container. It fills the whole
// view, prints itself and takes part in the help menu of the frame.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/OleMenuSupport.h"
#include "detail/OlePrintDevice.h"
#include "detail/RegcoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <new>
#include <utility>

extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);
extern "C" const void* MS_ABI impl__GetThisCommandMap_CCmdTarget__KAPEBUAFX_OLECMDMAP__XZ();
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

namespace {

// m_pIPrint of an object that could not be started. It is not asked again.
IPrint* const kCannotPrint = reinterpret_cast<IPrint*>(static_cast<INT_PTR>(-1));

struct ReleaseInterface {
    void operator()(IUnknown* object) const { object->Release(); }
};
template<class T> using Pointer = std::unique_ptr<T, ReleaseInterface>;

template<class T> HRESULT Query(IUnknown* object, Pointer<T>& result) {
    T* found = nullptr;
    const HRESULT status = object ? object->QueryInterface(__uuidof(T), reinterpret_cast<void**>(&found)) : E_NOINTERFACE;
    result.reset(SUCCEEDED(status) ? found : nullptr);
    return SUCCEEDED(status) && !found ? E_NOINTERFACE : status;
}

COleDocument* DocumentOf(CView* view) {
    CDocument* document = view ? view->GetDocument() : nullptr;
    return document && document->IsKindOf(RUNTIME_CLASS(COleDocument)) ? static_cast<COleDocument*>(document) : nullptr;
}

COleDocObjectItem* AsDocObject(COleClientItem* item) {
    return item && item->IsKindOf(COleDocObjectItem::GetThisClass()) ? static_cast<COleDocObjectItem*>(item) : nullptr;
}

template<class Action> void ForEachDocObject(COleDocument* document, Action action) {
    POSITION position = document->GetStartPosition();
    while (COleClientItem* entry = document->GetNextClientItem(position)) {
        if (COleDocObjectItem* item = AsDocObject(entry)) action(*item);
    }
}

COleDocObjectItem* ActiveDocObject(COleDocument* document, const CView* view) {
    COleDocObjectItem* active = nullptr;
    ForEachDocObject(document, [&](COleDocObjectItem& item) {
        if (!active && item.COleClientItem::m_retailTail.m_pView == view) active = &item;
    });
    return active;
}

// The object prints on the device of the dialog, page by page as it likes.
void Print(COleDocObjectItem& item, const CPrintInfo& info) {
    if (!item.SupportsIPrint() || !info.m_pPD) return;
    const PRINTDLGW& dialog = info.m_pPD->m_pd;
    openmfc::detail::storage::TargetDevice device = openmfc::detail::storage::PrintTarget(&dialog);
    if (!device) return;

    PAGESET pages = {sizeof(pages)};
    pages.fOddPages = TRUE;
    pages.fEvenPages = TRUE;
    pages.cPageRange = 1;
    pages.rgPages[0].nFromPage = dialog.nFromPage;
    pages.rgPages[0].nToPage = dialog.nToPage;

    DWORD flags = PRINTFLAG_RECOMPOSETODEVICE;
    if (dialog.Flags & PD_PRINTTOFILE) flags |= PRINTFLAG_PRINTTOFILE;
    DVTARGETDEVICE* target = device.get();
    PAGESET* set = &pages;
    LONG printed = 0, last = 0;
    const HRESULT result = item.m_pIPrint->Print(flags, &target, &set, nullptr, nullptr,
                                                static_cast<LONG>(info.m_nCurPage), &printed, &last);
    (void)result;       // the caller has no use for it
}

CString MenuText(HMENU menu, UINT position) {
    wchar_t text[256] = L"";
    ::GetMenuStringW(menu, position, text, _countof(text), MF_BYPOSITION);
    return text;
}

}  // namespace

COleDocObjectItem::COleDocObjectItem(COleDocument* document) : COleClientItem(document) {}

COleDocObjectItem::~COleDocObjectItem() {
    ReleaseDocumentView();
    if (!m_pHelpPopupMenu) return;
    // The menu in it belongs to the frame.
    while (::GetMenuItemCount(m_pHelpPopupMenu->m_hMenu) > 0 &&
           ::RemoveMenu(m_pHelpPopupMenu->m_hMenu, 0, MF_BYPOSITION)) {
    }
    delete m_pHelpPopupMenu;
}

IOleDocumentView* COleDocObjectItem::GetActiveView() const { return m_pActiveView; }

void COleDocObjectItem::ReleaseDocumentView() {
    if (IOleDocumentView* view = std::exchange(m_pActiveView, nullptr)) view->Release();
    if (m_pIPrint == kCannotPrint) return;
    if (IPrint* print = std::exchange(m_pIPrint, nullptr)) print->Release();
}

void COleDocObjectItem::Release(OLECLOSE closeOption) {
    ReleaseDocumentView();
    COleClientItem::Release(closeOption);
}

void COleDocObjectItem::ActivateAndShow() {
    IOleDocumentView* const view = m_pActiveView;
    if (!view) return;
    view->AddRef();
    // Another view can become active in each call.
    view->UIActivate(TRUE);
    CView* const host = COleClientItem::m_retailTail.m_pView;
    RECT bounds;
    if (view == m_pActiveView && host && ::GetClientRect(host->m_hWnd, &bounds)) view->SetRect(&bounds);
    if (view == m_pActiveView) view->Show(TRUE);
    view->Release();
}

void COleDocObjectItem::OnGetItemPosition(CRect& position) {
    if (const CView* host = COleClientItem::m_retailTail.m_pView) ::GetClientRect(host->m_hWnd, position);
}

// --- Printing ---------------------------------------------------------------

BOOL COleDocObjectItem::SupportsIPrint() {
    if (m_pIPrint) return m_pIPrint != kCannotPrint;
    if (!m_lpObject) return FALSE;
    if (SUCCEEDED(m_lpObject->QueryInterface(IID_IPrint, reinterpret_cast<void**>(&m_pIPrint))) && m_pIPrint) return TRUE;
    m_pIPrint = nullptr;
    // A handler does not know what the running object can do.
    if (FAILED(::OleRun(m_lpObject))) {
        m_pIPrint = kCannotPrint;
        return FALSE;
    }
    if (FAILED(m_lpObject->QueryInterface(IID_IPrint, reinterpret_cast<void**>(&m_pIPrint)))) m_pIPrint = nullptr;
    return m_pIPrint != nullptr;
}

BOOL COleDocObjectItem::GetPageCount(LONG* firstPage, LONG* pages) {
    if (!SupportsIPrint()) return FALSE;
    LONG first = 0, count = 0;
    const HRESULT result = m_pIPrint->GetPageInfo(&first, &count);
    if (firstPage) *firstPage = first;
    if (pages) *pages = count;
    return SUCCEEDED(result);
}

BOOL COleDocObjectItem::OnPreparePrinting(CView* caller, CPrintInfo* info, BOOL printAll) {
    COleDocument* const document = DocumentOf(caller);
    if (!document) return FALSE;
    if (!info || !info->m_pPD) return FALSE;
    PRINTDLGW& dialog = info->m_pPD->m_pd;
    constexpr UINT unlimited = 0xFFFF;
    UINT pages = dialog.nMaxPage == unlimited ? 0 : dialog.nMaxPage;
    // The pages of the program come first. An object that does not print by
    // itself counts as one page, one that does not know its pages as none.
    const auto count = [&pages](COleDocObjectItem& item) {
        LONG first = 0, own = 1;
        const bool known = !item.SupportsIPrint() || item.GetPageCount(&first, &own);
        if (known) pages += own;
        return known;
    };

    if (!printAll) {
        COleDocObjectItem* const item = ActiveDocObject(document, caller);
        if (!item) return TRUE;
        info->m_bDocObject = TRUE;
        if (count(*item)) info->SetMaxPage((std::min)(pages, unlimited));
        return TRUE;
    }

    bool found = false;
    ForEachDocObject(document, [&](COleDocObjectItem& item) {
        found = true;
        count(item);
    });
    if (found) {
        info->m_bDocObject = TRUE;
        // The objects number their pages themselves.
        dialog.Flags |= PD_NOPAGENUMS;
        info->SetMaxPage((std::min)(pages, unlimited));
    }
    return TRUE;
}

void COleDocObjectItem::OnPrint(CView* caller, CPrintInfo* info, BOOL printAll) {
    COleDocument* const document = DocumentOf(caller);
    if (!document || !info) return;
    if (printAll) {
        ForEachDocObject(document, [info](COleDocObjectItem& item) { Print(item, *info); });
    } else if (COleDocObjectItem* item = ActiveDocObject(document, caller)) {
        Print(*item, *info);
    }
}

// The first object prints as if the user had chosen the command in it.
HRESULT COleDocObjectItem::DoDefaultPrinting(CView* caller, CPrintInfo* info) {
    if (!info) impl__AfxThrowInvalidArgException__YAXXZ();
    COleDocument* const document = DocumentOf(caller);
    if (!document) return E_FAIL;
    POSITION position = document->GetStartPosition();
    COleDocObjectItem* item = nullptr;
    while (COleClientItem* entry = document->GetNextClientItem(position)) {
        if ((item = AsDocObject(entry)) != nullptr) break;
    }
    if (!item) return E_FAIL;

    Pointer<IOleCommandTarget> target;
    HRESULT result = Query(item->m_lpObject, target);
    if (FAILED(result)) return result;
    OLECMD command = {OLECMDID_PRINT, 0};
    result = target->QueryStatus(nullptr, 1, &command, nullptr);
    if (FAILED(result)) return result;
    constexpr DWORD usable = OLECMDF_SUPPORTED | OLECMDF_ENABLED;
    if ((command.cmdf & usable) != usable) return S_OK;
    return target->Exec(nullptr, OLECMDID_PRINT, OLECMDEXECOPT_PROMPTUSER, nullptr, nullptr);
}

// --- Commands ---------------------------------------------------------------

HRESULT COleDocObjectItem::ExecCommand(DWORD command, DWORD options, const GUID* group) {
    Pointer<IOleCommandTarget> target;
    if (FAILED(Query(m_lpObject, target))) return E_NOTIMPL;
    return target->Exec(group, command, options, nullptr, nullptr);
}

HRESULT COleDocObjectItem::QueryCommand(ULONG command, DWORD* status, OLECMDTEXT* text, const GUID* group) {
    Pointer<IOleCommandTarget> target;
    if (FAILED(Query(m_lpObject, target))) return E_NOTIMPL;
    OLECMD query = {command, 0};
    const HRESULT result = target->QueryStatus(group, 1, &query, text);
    if (SUCCEEDED(result) && status) *status = query.cmdf;
    return result;
}

const AFX_OLECMDMAP* AFXAPI COleDocObjectItem::GetThisCommandMap() {
    static const AFX_OLECMDMAP_ENTRY entries[] = {{nullptr, 0, 0}};
    static const AFX_OLECMDMAP map = {
        reinterpret_cast<decltype(AFX_OLECMDMAP::pfnGetBaseMap)>(&impl__GetThisCommandMap_CCmdTarget__KAPEBUAFX_OLECMDMAP__XZ),
        entries};
    return &map;
}

const AFX_OLECMDMAP* COleDocObjectItem::GetCommandMap() const { return GetThisCommandMap(); }

int COleDocObjectItem::OnCmdMsg(unsigned int nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    return impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this, nID, nCode, pExtra, pHandlerInfo);
}

// --- Menus --------------------------------------------------------------------

// The last menu of the frame is the help menu, unless the program knows better.
CMenu* COleDocObjectItem::GetHelpMenu(UINT& position) {
    const CView* const host = COleClientItem::m_retailTail.m_pView;
    const CFrameWnd* const frame = host ? host->GetTopLevelFrame() : nullptr;
    CMenu* const menu = frame ? CMenu::FromHandle(frame->m_retailPrefix.m_hMenuDefault) : nullptr;
    if (menu) position = ::GetMenuItemCount(menu->m_hMenu) - 1;
    return menu;
}

CMenu* COleDocObjectItem::HelpPopup(HMENU frameHelp, const CString& title) {
    if (m_pHelpPopupMenu && ::IsMenu(m_pHelpPopupMenu->m_hMenu)) return m_pHelpPopupMenu;
    auto popup = std::make_unique<CMenu>();
    if (!popup->CreateMenu()) return nullptr;
    const wchar_t* const program = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_lpszCurrentAppName;
    CString label(program ? program : L"");
    if (!label.IsEmpty()) label += L" ";
    label += title;
    label.Remove(L'&');
    if (!::AppendMenuW(popup->m_hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(frameHelp), label.GetString())) return nullptr;
    if (m_pHelpPopupMenu) {
        m_pHelpPopupMenu->Detach();         // its menu was destroyed together with a shared menu
        delete m_pHelpPopupMenu;
    }
    return m_pHelpPopupMenu = popup.release();
}

void COleDocObjectItem::OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (!shared || !widths) return;
    // The groups of the object are empty if it did not say anything else.
    for (const int group : {1, 3, 5}) {
        if (widths->width[group] == -1) widths->width[group] = 0;
    }
    // Without own menus the container does not offer its help either.
    if (openmfc::detail::olecore::GetOleMenuResource(COleClientItem::GetDocument(), false)) {
        UINT position = 0;
        const CMenu* const frameMenu = GetHelpMenu(position);
        const HMENU frameHelp = frameMenu ? ::GetSubMenu(frameMenu->m_hMenu, position) : nullptr;
        if (frameHelp) {
            const CString title = MenuText(frameMenu->m_hMenu, position);
            const CMenu* const popup = HelpPopup(frameHelp, title);
            if (popup && ::AppendMenuW(shared->m_hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(popup->m_hMenu),
                                       title.GetString()))
                widths->width[5] = 1;
        }
    }
    COleClientItem::OnInsertMenus(shared, widths);
    widths->width[0] = 1;
}

void COleDocObjectItem::OnRemoveMenus(CMenu* shared) {
    if (!shared) return;
    // Destroying the shared menu must not take the help menu of the frame along.
    if (m_pHelpPopupMenu) {
        for (int index = ::GetMenuItemCount(shared->m_hMenu); index-- > 0;) {
            if (::GetSubMenu(shared->m_hMenu, index) == m_pHelpPopupMenu->m_hMenu)
                ::RemoveMenu(shared->m_hMenu, index, MF_BYPOSITION);
        }
    }
    COleClientItem::OnRemoveMenus(shared);
}

// --- IOleDocumentSite ---------------------------------------------------------

COleDocObjectItem& COleDocObjectItem::XOleDocumentSite::Item() {
    return *reinterpret_cast<COleDocObjectItem*>(
        reinterpret_cast<BYTE*>(this) - offsetof(COleDocObjectItem, m_xOleDocumentSite));
}

HRESULT STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(&Item(), &iid, result);
}
ULONG STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(&Item());
}
ULONG STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(&Item());
}

// The object shows a view, either its own or a new one that is made here.
HRESULT STDMETHODCALLTYPE COleDocObjectItem::XOleDocumentSite::ActivateMe(IOleDocumentView* view) {
    COleDocObjectItem& item = Item();
    const openmfc::detail::CmdTargetModuleScope module(item.m_pModuleState);
    if (item.m_pActiveView && (!view || view == item.m_pActiveView)) {
        item.ActivateAndShow();
        return S_OK;
    }
    auto* const site = static_cast<IOleInPlaceSite*>(item.GetInterface(&IID_IOleInPlaceSite));
    if (!site) return E_FAIL;

    Pointer<IOleDocumentView> next;
    if (view) {
        const HRESULT result = view->SetInPlaceSite(site);
        if (FAILED(result)) return result;
        view->AddRef();
        next.reset(view);
    } else {
        Pointer<IOleDocument> document;
        if (FAILED(Query(item.m_lpObject, document))) return E_FAIL;
        IOleDocumentView* created = nullptr;
        const HRESULT result = document->CreateView(site, nullptr, 0, &created);
        if (FAILED(result) || !created) return E_OUTOFMEMORY;
        next.reset(created);
    }

    if (const Pointer<IOleDocumentView> previous{std::exchange(item.m_pActiveView, next.release())}) {
        previous->Show(FALSE);
        previous->UIActivate(FALSE);
    }
    item.ActivateAndShow();
    return S_OK;
}

// --- Exports ------------------------------------------------------------------

// Symbol: ??0COleDocObjectItem@@QEAA@PEAVCOleDocument@@@Z
extern "C" void* MS_ABI impl___0COleDocObjectItem__QEAA_PEAVCOleDocument___Z(
    void* storage, COleDocument* document) {
    return new (storage) COleDocObjectItem(document);
}

// Symbol: ?OnPreparePrinting@COleDocObjectItem@@SAHPEAVCView@@PEAUCPrintInfo@@H@Z
extern "C" int MS_ABI impl__OnPreparePrinting_COleDocObjectItem__SAHPEAVCView__PEAUCPrintInfo__H_Z(
        CView* pCaller, void* pInfo, int bPrintAll) {
    return COleDocObjectItem::OnPreparePrinting(pCaller, static_cast<CPrintInfo*>(pInfo), bPrintAll);
}

// Symbol: ?OnPrint@COleDocObjectItem@@SAXPEAVCView@@PEAUCPrintInfo@@H@Z
extern "C" void MS_ABI impl__OnPrint_COleDocObjectItem__SAXPEAVCView__PEAUCPrintInfo__H_Z(
        CView* pCaller, void* pInfo, int bPrintAll) {
    COleDocObjectItem::OnPrint(pCaller, static_cast<CPrintInfo*>(pInfo), bPrintAll);
}

// Symbol: ?DoDefaultPrinting@COleDocObjectItem@@SAJPEAVCView@@PEAUCPrintInfo@@@Z
extern "C" long MS_ABI impl__DoDefaultPrinting_COleDocObjectItem__SAJPEAVCView__PEAUCPrintInfo___Z(
        CView* pCaller, void* pInfo) {
    return COleDocObjectItem::DoDefaultPrinting(pCaller, static_cast<CPrintInfo*>(pInfo));
}

// Symbol: ?GetCommandMap@COleDocObjectItem@@MEBAPEBUAFX_OLECMDMAP@@XZ
extern "C" const void* MS_ABI impl__GetCommandMap_COleDocObjectItem__MEBAPEBUAFX_OLECMDMAP__XZ(
        const COleDocObjectItem* pThis) {
    return pThis->COleDocObjectItem::GetCommandMap();
}

namespace {
struct Overridables : COleDocObjectItem {
    static CMenu* HelpMenu(COleDocObjectItem* item, UINT& position) {
        return static_cast<Overridables*>(item)->COleDocObjectItem::GetHelpMenu(position);
    }
    static void ItemPosition(COleDocObjectItem* item, CRect& position) {
        static_cast<Overridables*>(item)->COleDocObjectItem::OnGetItemPosition(position);
    }
};
}  // namespace

// Symbol: ?GetHelpMenu@COleDocObjectItem@@MEAAPEAVCMenu@@AEAI@Z
extern "C" CMenu* MS_ABI impl__GetHelpMenu_COleDocObjectItem__MEAAPEAVCMenu__AEAI_Z(
    COleDocObjectItem* item, UINT* position) {
    return Overridables::HelpMenu(item, *position);
}

// Symbol: ?GetPageCount@COleDocObjectItem@@QEAAHPEAJ0@Z
extern "C" int MS_ABI impl__GetPageCount_COleDocObjectItem__QEAAHPEAJ0_Z(
        COleDocObjectItem* pThis, LONG* pnFirstPage, LONG* pcPages) {
    return pThis->GetPageCount(pnFirstPage, pcPages);
}

// Symbol: ?GetThisCommandMap@COleDocObjectItem@@KAPEBUAFX_OLECMDMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisCommandMap_COleDocObjectItem__KAPEBUAFX_OLECMDMAP__XZ() {
    return COleDocObjectItem::GetThisCommandMap();
}

// Symbol: ?OnCmdMsg@COleDocObjectItem@@MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_COleDocObjectItem__MEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
        COleDocObjectItem* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo) {
    return pThis->COleDocObjectItem::OnCmdMsg(nID, nCode, pExtra, static_cast<AFX_CMDHANDLERINFO*>(pHandlerInfo));
}

// Symbol: ?OnGetItemPosition@COleDocObjectItem@@MEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__OnGetItemPosition_COleDocObjectItem__MEAAXAEAVCRect___Z(
        COleDocObjectItem* pThis, CRect* rPosition) {
    Overridables::ItemPosition(pThis, *rPosition);
}

// Symbol: ?OnInsertMenus@COleDocObjectItem@@UEAAXPEAVCMenu@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" void MS_ABI impl__OnInsertMenus_COleDocObjectItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z(
    COleDocObjectItem* item, CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    item->COleDocObjectItem::OnInsertMenus(shared, widths);
}

// Symbol: ?OnRemoveMenus@COleDocObjectItem@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnRemoveMenus_COleDocObjectItem__UEAAXPEAVCMenu___Z(
    COleDocObjectItem* item, CMenu* shared) {
    item->COleDocObjectItem::OnRemoveMenus(shared);
}

// Symbol: ?QueryCommand@COleDocObjectItem@@QEAAJKPEAKPEAU_tagOLECMDTEXT@@PEBU_GUID@@@Z
extern "C" long MS_ABI impl__QueryCommand_COleDocObjectItem__QEAAJKPEAKPEAU_tagOLECMDTEXT__PEBU_GUID___Z(
        COleDocObjectItem* pThis, ULONG nCmdID, DWORD* pdwStatus, OLECMDTEXT* pCmdText,
        const GUID* pguidCmdGroup) {
    return pThis->QueryCommand(nCmdID, pdwStatus, pCmdText, pguidCmdGroup);
}

// Symbol: ?Release@COleDocObjectItem@@UEAAXW4tagOLECLOSE@@@Z
extern "C" void MS_ABI impl__Release_COleDocObjectItem__UEAAXW4tagOLECLOSE___Z(
        COleDocObjectItem* pThis, OLECLOSE dwCloseOption) {
    pThis->COleDocObjectItem::Release(dwCloseOption);
}

// Symbol: ?SupportsIPrint@COleDocObjectItem@@IEAAHXZ
extern "C" int MS_ABI impl__SupportsIPrint_COleDocObjectItem__IEAAHXZ(COleDocObjectItem* pThis) {
    return pThis->SupportsIPrint();
}

// Symbol: ?ActivateMe@XOleDocumentSite@COleDocObjectItem@@UEAAJPEAUIOleDocumentView@@@Z
extern "C" long MS_ABI impl__ActivateMe_XOleDocumentSite_COleDocObjectItem__UEAAJPEAUIOleDocumentView___Z(
    void* part, IOleDocumentView* view) {
    return static_cast<COleDocObjectItem::XOleDocumentSite*>(part)->COleDocObjectItem::XOleDocumentSite::ActivateMe(view);
}
