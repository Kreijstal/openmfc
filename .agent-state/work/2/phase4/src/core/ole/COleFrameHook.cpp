// COleFrameHook: the IOleInPlaceFrame that a frame window of a container shows
// to the object that is active in it, and the way back: what happens to the
// frame is passed on to the object.
//
// An active item has one hook for the main frame and, in an MDI application,
// another one for the child frame. Only the hook of the main frame speaks for
// the application: it forwards accelerators, activation and modal states.

#define OPENMFC_APPCORE_IMPL

#include "openmfc/afxdocob.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/OlecoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(COleClientItem* pThis);
extern "C" BOOL MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleClientItem__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocObjectItem__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ();
extern "C" CMenu* MS_ABI impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(HMENU hMenu);
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp*);
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(
    const CWinApp*, void**);
extern "C" CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd* pThis);

typedef BOOL(MS_ABI* PFN_HOOKNOTIFY)(COleFrameHook*, BOOL);

extern "C" BOOL MS_ABI impl__NotifyAllInPlace_COleFrameHook__QEAAHHP81_EAAHH_Z_Z(
    COleFrameHook* pThis, BOOL parameter, PFN_HOOKNOTIFY notify);
extern "C" int MS_ABI impl__DoContextSensitiveHelp_COleFrameHook__QEAAHH_Z(COleFrameHook* pThis, int bEnter);
extern "C" int MS_ABI impl__DoEnableModeless_COleFrameHook__QEAAHH_Z(COleFrameHook* pThis, int bEnable);

namespace {
using ModuleScope = openmfc::detail::CmdTargetModuleScope;

constexpr UINT borderGet = 1, borderRequest = 2, borderSet = 3;   // BorderCmd of afxwin.h
constexpr UINT idContextHelp = 0xe145;                            // ID_CONTEXT_HELP of afxres.h

COleFrameHook* NotifyHook(const CFrameWnd* frame) {
    COleFrameHook* hook;
    std::memcpy(&hook, frame->m_retailMiddle.m_pNotifyHook, sizeof(hook));
    return hook;
}
void SetNotifyHook(CFrameWnd* frame, COleFrameHook* hook) {
    std::memcpy(frame->m_retailMiddle.m_pNotifyHook, &hook, sizeof(hook));
}

COleFrameHook* MainHook(const COleFrameHook* hook) {
    return hook->m_pActiveItem ? hook->m_pActiveItem->m_retailTail.m_pInPlaceFrame : nullptr;
}
COleFrameHook* DocumentHook(const COleFrameHook* hook) {
    return hook->m_pActiveItem ? hook->m_pActiveItem->m_retailTail.m_pInPlaceDoc : nullptr;
}
bool SpeaksForMainFrame(const COleFrameHook* hook) {
    return hook->m_lpActiveObject && MainHook(hook) == hook;
}

// Keeps a hook or an object alive while it is called: the server may end the
// activation in any call.
class HookReference {
public:
    explicit HookReference(COleFrameHook* hook) : hook_(hook) { if (hook_) ::InterlockedIncrement(&hook_->m_dwRef); }
    HookReference(HookReference&& other) noexcept : hook_(std::exchange(other.hook_, nullptr)) {}
    HookReference(const HookReference&) = delete;
    HookReference& operator=(const HookReference&) = delete;
    ~HookReference() { if (hook_) impl__InternalRelease_CCmdTarget__QEAAKXZ(hook_); }
    COleFrameHook* operator->() const { return hook_; }
    COleFrameHook* Get() const { return hook_; }
    explicit operator bool() const { return hook_ != nullptr; }

private:
    COleFrameHook* hook_;
};

class ActiveObject {
public:
    explicit ActiveObject(const COleFrameHook* hook) : object_(hook->m_lpActiveObject) { if (object_) object_->AddRef(); }
    ActiveObject(const ActiveObject&) = delete;
    ActiveObject& operator=(const ActiveObject&) = delete;
    ~ActiveObject() { if (object_) object_->Release(); }
    IOleInPlaceActiveObject* operator->() const { return object_; }
    explicit operator bool() const { return object_ != nullptr; }

private:
    IOleInPlaceActiveObject* object_;
};

HWND ServerWindow(const COleFrameHook* hook) {
    CWnd* window = hook->m_pActiveItem
        ? impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(hook->m_pActiveItem) : nullptr;
    return window ? window->m_hWnd : nullptr;
}

// --- Document objects ---------------------------------------------------------

COleDocObjectItem* DocObject(const COleFrameHook* hook) {
    COleClientItem* item = hook->m_pActiveItem;
    return item && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                       item, impl__GetThisClass_COleDocObjectItem__SAPEAUCRuntimeClass__XZ())
        ? static_cast<COleDocObjectItem*>(item) : nullptr;
}

// The help menu of the container also holds the help menus of the server,
// which gets the messages of its own ones. The first entry belongs to the
// container.
BOOL ForwardFromHelpMenu(const COleFrameHook* hook, UINT message, WPARAM wParam, LPARAM lParam) {
    const HWND window = ServerWindow(hook);
    if (!window) return FALSE;
    ::SendMessageW(window, message, wParam, lParam);
    return TRUE;
}

// --- OLE commands of a document object ------------------------------------------

bool IsSameGroup(const GUID* first, const GUID* second) {
    return first && second ? *first == *second : first == second;
}

// The command id that the OLECMD map of a target or its base classes has for
// an OLE command, or 0.
UINT FindCommand(const CCmdTarget* target, const GUID* group, ULONG command) {
    for (const AFX_OLECMDMAP* map = target->GetCommandMap(); map;
         map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        for (const AFX_OLECMDMAP_ENTRY* entry = map->lpEntries; entry && entry->nID; ++entry)
            if (entry->cmdID == command && IsSameGroup(entry->pguid, group)) return entry->nID;
    return 0;
}

// The commands go to the view that shows the object. The map of its document
// counts too.
struct CommandRoute {
    CView* view;
    CDocument* document;

    explicit CommandRoute(const COleDocObjectItem* item)
        : view(item->COleClientItem::m_retailTail.m_pView), document(item->m_pDocument) {}

    UINT Find(const GUID* group, ULONG command) const {
        UINT id = view ? FindCommand(view, group, command) : 0;
        if (!id && view && document) id = FindCommand(document, group, command);
        return id;
    }
};

// Microsoft's DLL delivers the end of a text that is too long.
void ReturnText(const CString& text, OLECMDTEXT& result) {
    result.cwActual = 0;
    if (!result.cwBuf) return;
    const ULONG length = static_cast<ULONG>(text.GetLength());
    const ULONG count = length < result.cwBuf ? length : result.cwBuf - 1;
    std::memcpy(result.rgwz, text.GetString() + (length - count), count * sizeof(wchar_t));
    result.rgwz[count] = L'\0';
    result.cwActual = count;
}

HRESULT QueryCommands(const COleDocObjectItem* item, const GUID* group, ULONG count, OLECMD* commands,
                      OLECMDTEXT* text) {
    if (!commands) return E_POINTER;
    const CommandRoute route(item);
    COleCmdUI state(commands, count, group);
    state.m_nCmdTextFlag = text ? text->cmdtextf : OLECMDTEXTF_NONE;
    for (ULONG i = 0; i < count; ++i) {
        const UINT id = route.Find(group, commands[i].cmdID);
        if (!id) {
            commands[i].cmdf &= ~(OLECMDF_SUPPORTED | OLECMDF_ENABLED);
            continue;
        }
        state.m_nIndex = i;
        state.m_nID = id;
        state.DoUpdate(route.view, TRUE);
    }
    if (text && text->cmdtextf != OLECMDTEXTF_NONE) ReturnText(state.m_strText, *text);
    return S_OK;
}

HRESULT ExecuteCommand(const COleDocObjectItem* item, const GUID* group, DWORD command, DWORD options) {
    if (options == OLECMDEXECOPT_SHOWHELP) return OLECMDERR_E_DISABLED;
    const CommandRoute route(item);
    const UINT id = route.Find(group, command);
    if (!id) return OLECMDERR_E_NOTSUPPORTED;

    OLECMD status{command, 0};
    COleCmdUI state(&status, 1, group);
    state.m_nID = id;
    state.DoUpdate(route.view, TRUE);
    if (!(status.cmdf & OLECMDF_SUPPORTED)) return OLECMDERR_E_NOTSUPPORTED;
    if (!(status.cmdf & OLECMDF_ENABLED)) return OLECMDERR_E_DISABLED;
    return route.view->OnCmdMsg(id, CN_COMMAND, nullptr, nullptr) ? S_OK : E_FAIL;
}

// --- Interface parts ------------------------------------------------------------

COleFrameHook* HookOf(COleFrameHook::XOleInPlaceFrame* part) {
    return reinterpret_cast<COleFrameHook*>(
        reinterpret_cast<BYTE*>(part) - offsetof(COleFrameHook, m_retailTail.m_xOleInPlaceFrame));
}
COleFrameHook* HookOf(COleFrameHook::XOleCommandTarget* part) {
    return reinterpret_cast<COleFrameHook*>(
        reinterpret_cast<BYTE*>(part) - offsetof(COleFrameHook, m_retailTail.m_xOleCommandTarget));
}

// For the functions that call into the program and report its exceptions as an
// error.
template<class Function>
HRESULT Guarded(COleFrameHook* hook, Function function) {
    const ModuleScope scope(hook->m_pModuleState);
    try {
        function();
        return S_OK;
    } catch (CException* error) {
        error->Delete();
        return E_UNEXPECTED;
    }
}

// Takes back the borders and the menu that the object had in both frames.
void RemoveInterface(COleFrameHook* main, COleFrameHook* document) {
    main->m_retailTail.m_xOleInPlaceFrame.SetBorderSpace(nullptr);
    if (document) document->m_retailTail.m_xOleInPlaceFrame.SetBorderSpace(nullptr);
    main->m_retailTail.m_xOleInPlaceFrame.SetMenu(nullptr, nullptr, nullptr);
}

// The hooks of the items in all documents that belong to the same frame.
std::vector<HookReference> HooksOfFrame(const CFrameWnd* frame) {
    std::vector<HookReference> result;
    const CWinApp* app = AfxGetApp();
    if (!app || !frame) return result;
    for (void* at = impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app); at;) {
        const CDocTemplate* documents =
            impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(app, &at);
        for (void* next = documents->GetFirstDocPosition(); next;) {
            const CDocument* document = documents->GetNextDoc(next);
            if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                    document, impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) continue;
            const auto* container = static_cast<const COleDocument*>(document);
            for (POSITION position = container->GetStartPosition(); position;) {
                CDocItem* entry = container->GetNextItem(position);
                if (!entry || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                                  entry, impl__GetThisClass_COleClientItem__SAPEAUCRuntimeClass__XZ())) continue;
                const auto& state = static_cast<COleClientItem*>(entry)->m_retailTail;
                for (COleFrameHook* hook : {state.m_pInPlaceFrame, state.m_pInPlaceDoc})
                    if (hook && hook->m_pFrameWnd == frame) result.emplace_back(hook);
            }
        }
    }
    return result;
}
}  // namespace

// Symbol: ??0COleFrameHook@@QEAA@PEAVCFrameWnd@@PEAVCOleClientItem@@@Z
extern "C" void* MS_ABI impl___0COleFrameHook__QEAA_PEAVCFrameWnd__PEAVCOleClientItem___Z(
    void* pThis, CFrameWnd* pFrameWnd, COleClientItem* pItem) {
    return new (pThis) COleFrameHook(pFrameWnd, pItem);
}
COleFrameHook::COleFrameHook(CFrameWnd* frame, COleClientItem* item)
    : m_pFrameWnd(frame), m_lpActiveObject(nullptr), m_pActiveItem(item) {
    if (!frame) return;
    m_retailTail.m_hWndFrame = frame->m_hWnd;
    SetNotifyHook(frame, this);
}

// The active object is not released: an object takes itself out of the frame
// with SetActiveObject, and one that did not may be gone.
COleFrameHook::~COleFrameHook() {
    if (m_pFrameWnd && NotifyHook(m_pFrameWnd) == this) SetNotifyHook(m_pFrameWnd, nullptr);
}

// --- What happens to the frame ----------------------------------------------------

void COleFrameHook::OnRecalcLayout() {
    if (!m_lpActiveObject || !m_pFrameWnd) return;
    RECT space{};
    m_pFrameWnd->NegotiateBorderSpace(borderGet, &space);
    COleFrameHook::OnResizeBorder(&space, &m_retailTail.m_xOleInPlaceFrame, MainHook(this) == this);
}

BOOL COleFrameHook::OnResizeBorder(LPCRECT space, LPOLEINPLACEUIWINDOW window, BOOL mainWindow) {
    const ActiveObject object(this);
    return object && SUCCEEDED(object->ResizeBorder(space, window, mainWindow));
}

BOOL COleFrameHook::OnPreTranslateMessage(MSG* message) {
    if (!SpeaksForMainFrame(this) || message->message < WM_KEYFIRST || message->message > WM_KEYLAST) return FALSE;
    return ActiveObject(this)->TranslateAccelerator(message) == S_OK;
}

void COleFrameHook::OnActivate(BOOL active) {
    if (SpeaksForMainFrame(this) && m_pFrameWnd && ::IsWindowEnabled(m_pFrameWnd->m_hWnd))
        ActiveObject(this)->OnFrameWindowActivate(active);
}

// The frame with the object was activated, or another child frame takes its
// place. The result says whether the frame shows its own menu and bars: an
// object that is activated puts its ones there.
BOOL COleFrameHook::OnDocActivate(BOOL activate) {
    const ActiveObject object(this);
    if (!object) return TRUE;
    const HookReference self(this), main(MainHook(this)), document(DocumentHook(this));

    object->OnDocWindowActivate(activate);
    if (!activate && main) RemoveInterface(main.Get(), document.Get());
    if (main && main->m_pFrameWnd && main->m_pFrameWnd != m_pFrameWnd)
        SetNotifyHook(main->m_pFrameWnd, activate ? main.Get() : nullptr);
    return activate != FALSE;
}

BOOL COleFrameHook::OnContextHelp(BOOL entering) {
    if (!SpeaksForMainFrame(this)) return TRUE;
    return impl__NotifyAllInPlace_COleFrameHook__QEAAHHP81_EAAHH_Z_Z(
        this, entering, &impl__DoContextSensitiveHelp_COleFrameHook__QEAAHH_Z);
}
BOOL COleFrameHook::OnContextHelp() { return FALSE; }

void COleFrameHook::OnEnableModeless(BOOL enable) {
    if (SpeaksForMainFrame(this))
        impl__NotifyAllInPlace_COleFrameHook__QEAAHHP81_EAAHH_Z_Z(
            this, enable, &impl__DoEnableModeless_COleFrameHook__QEAAHH_Z);
}

BOOL COleFrameHook::OnUpdateFrameTitle() {
    return SpeaksForMainFrame(this) && m_pActiveItem->OnUpdateFrameTitle();
}

void COleFrameHook::OnPaletteChanged(CWnd* focus) {
    if (const HWND window = ServerWindow(this))
        ::SendMessageW(window, WM_PALETTECHANGED, reinterpret_cast<WPARAM>(focus ? focus->m_hWnd : nullptr), 0);
}

BOOL COleFrameHook::OnQueryNewPalette() {
    const HWND window = ServerWindow(this);
    return window && ::SendMessageW(window, WM_QUERYNEWPALETTE, 0, 0) != 0;
}

void COleFrameHook::OnInitMenu(CMenu*) {
    if (COleDocObjectItem* item = DocObject(this)) item->m_retailTail.m_bInHelpMenu = FALSE;
}

BOOL COleFrameHook::OnInitMenuPopup(CMenu* menu, int index, BOOL systemMenu) {
    const COleDocObjectItem* item = DocObject(this);
    if (!item || !item->m_retailTail.m_bInHelpMenu || systemMenu || !menu) return FALSE;
    return ForwardFromHelpMenu(this, WM_INITMENUPOPUP, reinterpret_cast<WPARAM>(menu->m_hMenu), MAKELPARAM(index, FALSE));
}

BOOL COleFrameHook::OnMenuSelect(UINT entry, UINT flags, HMENU menu) {
    COleDocObjectItem* item = DocObject(this);
    if (!item) return FALSE;
    BOOL& inHelpMenu = item->m_retailTail.m_bInHelpMenu;
    if (flags & MF_POPUP) {
        const CMenu* help = item->m_retailTail.m_pHelpPopupMenu;
        if (menu != (help ? help->m_hMenu : nullptr)) return FALSE;
        inHelpMenu = entry != 0;
    }
    return inHelpMenu &&
           ForwardFromHelpMenu(this, WM_MENUSELECT, MAKEWPARAM(entry, flags), reinterpret_cast<LPARAM>(menu));
}

BOOL COleFrameHook::OnGetClipboardData(COleDataSource*) { return FALSE; }

// Symbol: ?OnRecalcLayout@COleFrameHook@@UEAAXXZ
extern "C" void MS_ABI impl__OnRecalcLayout_COleFrameHook__UEAAXXZ(COleFrameHook* hook) {
    hook->COleFrameHook::OnRecalcLayout();
}

// Symbol: ?OnPreTranslateMessage@COleFrameHook@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__OnPreTranslateMessage_COleFrameHook__UEAAHPEAUtagMSG___Z(
    COleFrameHook* pThis, MSG* pMsg) {
    return pThis->COleFrameHook::OnPreTranslateMessage(pMsg);
}

// Symbol: ?OnActivate@COleFrameHook@@UEAAXH@Z
extern "C" void MS_ABI impl__OnActivate_COleFrameHook__UEAAXH_Z(COleFrameHook* pThis,
                                                                int bActive) {
    pThis->COleFrameHook::OnActivate(bActive);
}

// Symbol: ?OnContextHelp@COleFrameHook@@UEAAHH@Z
extern "C" int MS_ABI impl__OnContextHelp_COleFrameHook__UEAAHH_Z(COleFrameHook* pThis,
                                                                  int bEnter) {
    return pThis->COleFrameHook::OnContextHelp(bEnter);
}

// Symbol: ?OnEnableModeless@COleFrameHook@@UEAAXH@Z
extern "C" void MS_ABI impl__OnEnableModeless_COleFrameHook__UEAAXH_Z(COleFrameHook* pThis,
                                                                      int bEnable) {
    pThis->COleFrameHook::OnEnableModeless(bEnable);
}

// Symbol: ?OnUpdateFrameTitle@COleFrameHook@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateFrameTitle_COleFrameHook__UEAAHXZ(COleFrameHook* pThis) {
    return pThis->COleFrameHook::OnUpdateFrameTitle();
}

// Symbol: ?OnPaletteChanged@COleFrameHook@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnPaletteChanged_COleFrameHook__UEAAXPEAVCWnd___Z(
    COleFrameHook* pThis, CWnd* pFocusWnd) {
    pThis->COleFrameHook::OnPaletteChanged(pFocusWnd);
}

// Symbol: ?OnQueryNewPalette@COleFrameHook@@UEAAHXZ
extern "C" int MS_ABI impl__OnQueryNewPalette_COleFrameHook__UEAAHXZ(COleFrameHook* pThis) {
    return pThis->COleFrameHook::OnQueryNewPalette();
}

// Symbol: ?OnInitMenu@COleFrameHook@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnInitMenu_COleFrameHook__UEAAXPEAVCMenu___Z(
    COleFrameHook* pThis, CMenu* pMenu) {
    pThis->COleFrameHook::OnInitMenu(pMenu);
}

// Symbol: ?OnInitMenuPopup@COleFrameHook@@UEAAHPEAVCMenu@@HH@Z
extern "C" int MS_ABI impl__OnInitMenuPopup_COleFrameHook__UEAAHPEAVCMenu__HH_Z(
    COleFrameHook* pThis, CMenu* pMenu, int nIndex, int bSysMenu) {
    return pThis->COleFrameHook::OnInitMenuPopup(pMenu, nIndex, bSysMenu);
}

// Symbol: ?OnMenuSelect@COleFrameHook@@UEAAHIIPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__OnMenuSelect_COleFrameHook__UEAAHIIPEAUHMENU_____Z(
    COleFrameHook* pThis, unsigned int nItemID, unsigned int nFlags, HMENU hSysMenu) {
    return pThis->COleFrameHook::OnMenuSelect(nItemID, nFlags, hSysMenu);
}

// --- Notifications for all objects in a frame ----------------------------------------

// Symbol: ?NotifyAllInPlace@COleFrameHook@@QEAAHHP81@EAAHH@Z@Z
// Stops at the first object that refuses.
extern "C" BOOL MS_ABI impl__NotifyAllInPlace_COleFrameHook__QEAAHHP81_EAAHH_Z_Z(
    COleFrameHook* self, BOOL parameter, PFN_HOOKNOTIFY notify) {
    for (const HookReference& hook : HooksOfFrame(self->m_pFrameWnd))
        if (!notify(hook.Get(), parameter)) return FALSE;
    return TRUE;
}

// Symbol: ?DoContextSensitiveHelp@COleFrameHook@@QEAAHH@Z
extern "C" int MS_ABI impl__DoContextSensitiveHelp_COleFrameHook__QEAAHH_Z(
    COleFrameHook* pThis, int bEnter) {
    const ActiveObject object(pThis);
    return !object || SUCCEEDED(object->ContextSensitiveHelp(bEnter));
}

// Symbol: ?DoEnableModeless@COleFrameHook@@QEAAHH@Z
// The calls nest. The object hears of the first one and of the last one.
extern "C" int MS_ABI impl__DoEnableModeless_COleFrameHook__QEAAHH_Z(COleFrameHook* pThis,
                                                                     int bEnable) {
    const ActiveObject object(pThis);
    UINT& count = pThis->m_retailTail.m_nModelessCount;
    if (!object || (bEnable && !count)) return TRUE;
    const bool changes = bEnable ? --count == 0 : count++ == 0;
    if (changes) object->EnableModeless(bEnable);
    return TRUE;
}

// --- IOleInPlaceFrame ------------------------------------------------------------------

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::QueryInterface(REFIID iid, void** out) {
    return static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(HookOf(this), &iid, out));
}
ULONG STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(HookOf(this));
}
ULONG STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(HookOf(this));
}

// The handle stays the same after the frame is gone.
HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::GetWindow(HWND* window) {
    if (!window) return E_POINTER;
    *window = HookOf(this)->m_retailTail.m_hWndFrame;
    return *window ? S_OK : E_FAIL;
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::ContextSensitiveHelp(BOOL entering) {
    const HookReference hook(HookOf(this));
    const ModuleScope scope(hook->m_pModuleState);
    CFrameWnd* frame = hook->m_pFrameWnd
        ? impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(hook->m_pFrameWnd) : nullptr;
    if (!frame) return E_UNEXPECTED;
    if (!entering) {
        frame->ExitHelpMode();
        return S_OK;
    }
    if (frame->m_retailMiddle.m_bHelpMode) return S_OK;
    // The frame starts the mode itself when the command arrives.
    if (!impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(frame) || !hook->OnContextHelp(TRUE) ||
        !::PostMessageW(frame->m_hWnd, WM_COMMAND, idContextHelp, 0)) return E_UNEXPECTED;
    return S_OK;
}

// All of the space that the frame has without the bars and borders that are
// there now. Bars that disappear for the question come back.
HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::GetBorder(LPRECT border) {
    if (!border) return E_POINTER;
    const HookReference hook(HookOf(this));
    const ModuleScope scope(hook->m_pModuleState);
    CFrameWnd* frame = hook->m_pFrameWnd;
    COleClientItem* item = hook->m_pActiveItem;
    if (!frame || !item) return E_UNEXPECTED;

    const BOOL hidden = item->OnShowControlBars(frame, FALSE);
    RECT current = frame->m_retailMiddle.m_rectBorder;
    frame->NegotiateBorderSpace(borderSet, nullptr);
    frame->NegotiateBorderSpace(borderGet, border);
    frame->NegotiateBorderSpace(borderSet, &current);
    if (hidden) item->OnShowControlBars(frame, TRUE);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::RequestBorderSpace(LPCBORDERWIDTHS widths) {
    const HookReference hook(HookOf(this));
    const ModuleScope scope(hook->m_pModuleState);
    if (!hook->m_pFrameWnd) return E_UNEXPECTED;
    return hook->m_pFrameWnd->NegotiateBorderSpace(borderRequest, const_cast<RECT*>(widths))
        ? S_OK : INPLACE_E_NOTOOLSPACE;
}

// An object that wants no space of its own leaves the bars of the container.
HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::SetBorderSpace(LPCBORDERWIDTHS widths) {
    const HookReference hook(HookOf(this));
    const ModuleScope scope(hook->m_pModuleState);
    CFrameWnd* frame = hook->m_pFrameWnd;
    if (!frame) return E_UNEXPECTED;
    if (frame->NegotiateBorderSpace(borderSet, const_cast<RECT*>(widths))) frame->RecalcLayout(FALSE);
    if (hook->m_pActiveItem) hook->m_pActiveItem->OnShowControlBars(frame, widths == nullptr);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::SetActiveObject(IOleInPlaceActiveObject* active,
                                                                           LPCOLESTR name) {
    const HookReference hook(HookOf(this));
    return Guarded(hook.Get(), [&] {
        if (active) active->AddRef();
        if (IOleInPlaceActiveObject* old = std::exchange(hook->m_lpActiveObject, active)) old->Release();
        hook->m_retailTail.m_strObjName = name ? name : L"";
        if (name && active && hook->m_pActiveItem) hook->m_pActiveItem->OnUpdateFrameTitle();
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::InsertMenus(HMENU menu, LPOLEMENUGROUPWIDTHS widths) {
    const HookReference hook(HookOf(this));
    if (!hook->m_pActiveItem) return E_UNEXPECTED;
    return Guarded(hook.Get(), [&] {
        hook->m_pActiveItem->OnInsertMenus(impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(menu), widths);
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::SetMenu(HMENU menu, HOLEMENU descriptor, HWND active) {
    const HookReference hook(HookOf(this));
    if (!hook->m_pActiveItem) return E_UNEXPECTED;
    return Guarded(hook.Get(), [&] {
        hook->m_pActiveItem->OnSetMenu(impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(menu), descriptor, active);
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::RemoveMenus(HMENU menu) {
    const HookReference hook(HookOf(this));
    if (!hook->m_pActiveItem) return E_UNEXPECTED;
    return Guarded(hook.Get(), [&] {
        hook->m_pActiveItem->OnRemoveMenus(impl__FromHandle_CMenu__SAPEAV1_PEAUHMENU_____Z(menu));
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::SetStatusText(LPCOLESTR text) {
    const HookReference hook(HookOf(this));
    if (!hook->m_pFrameWnd) return E_UNEXPECTED;
    return Guarded(hook.Get(), [&] {
        const CWnd* bar = hook->m_pFrameWnd->GetMessageBar();
        if (bar && bar->m_hWnd) ::SetWindowTextW(bar->m_hWnd, text);
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::EnableModeless(BOOL enable) {
    const HookReference hook(HookOf(this));
    if (!hook->m_pFrameWnd) return E_UNEXPECTED;
    return Guarded(hook.Get(), [&] {
        if (enable) hook->m_pFrameWnd->EndModalState();
        else hook->m_pFrameWnd->BeginModalState();
    });
}

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleInPlaceFrame::TranslateAccelerator(LPMSG message, WORD) {
    const HookReference hook(HookOf(this));
    if (!message) return E_POINTER;
    if (!hook->m_pFrameWnd) return E_UNEXPECTED;
    BOOL translated = FALSE;
    const HRESULT result = Guarded(hook.Get(), [&] { translated = hook->m_pFrameWnd->PreTranslateMessage(message); });
    return FAILED(result) ? result : translated ? S_OK : S_FALSE;
}

namespace {
COleFrameHook::XOleInPlaceFrame* FramePart(void* part) { return static_cast<COleFrameHook::XOleInPlaceFrame*>(part); }
}

// Symbol: ?ContextSensitiveHelp@XOleInPlaceFrame@COleFrameHook@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceFrame_COleFrameHook__UEAAJH_Z(
    void* pThis, int fEnterMode) {
    return FramePart(pThis)->XOleInPlaceFrame::ContextSensitiveHelp(fEnterMode);
}

// Symbol: ?EnableModeless@XOleInPlaceFrame@COleFrameHook@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_XOleInPlaceFrame_COleFrameHook__UEAAJH_Z(
    void* pThis, int fEnable) {
    return FramePart(pThis)->XOleInPlaceFrame::EnableModeless(fEnable);
}

// Symbol: ?GetBorder@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUtagRECT@@@Z
extern "C" long MS_ABI impl__GetBorder_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUtagRECT___Z(
    void* part, RECT* border) {
    return FramePart(part)->XOleInPlaceFrame::GetBorder(border);
}

// Symbol: ?GetWindow@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceFrame_COleFrameHook__UEAAJPEAPEAUHWND_____Z(
    void* pThis, HWND* phwnd) {
    return FramePart(pThis)->XOleInPlaceFrame::GetWindow(phwnd);
}

// Symbol: ?InsertMenus@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUHMENU__@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" long MS_ABI impl__InsertMenus_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUHMENU____PEAUtagOleMenuGroupWidths___Z(
    void* part, HMENU shared, OLEMENUGROUPWIDTHS* widths) {
    return FramePart(part)->XOleInPlaceFrame::InsertMenus(shared, widths);
}

// Symbol: ?RemoveMenus@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUHMENU__@@@Z
extern "C" long MS_ABI impl__RemoveMenus_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUHMENU_____Z(
    void* part, HMENU shared) {
    return FramePart(part)->XOleInPlaceFrame::RemoveMenus(shared);
}

// Symbol: ?RequestBorderSpace@XOleInPlaceFrame@COleFrameHook@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__RequestBorderSpace_XOleInPlaceFrame_COleFrameHook__UEAAJPEBUtagRECT___Z(
    void* part, const RECT* requested) {
    return FramePart(part)->XOleInPlaceFrame::RequestBorderSpace(requested);
}

// Symbol: ?SetActiveObject@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUIOleInPlaceActiveObject@@PEB_W@Z
extern "C" long MS_ABI impl__SetActiveObject_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUIOleInPlaceActiveObject__PEB_W_Z(
    void* part, IOleInPlaceActiveObject* active, const wchar_t* name) {
    return FramePart(part)->XOleInPlaceFrame::SetActiveObject(active, name);
}

// Symbol: ?SetBorderSpace@XOleInPlaceFrame@COleFrameHook@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__SetBorderSpace_XOleInPlaceFrame_COleFrameHook__UEAAJPEBUtagRECT___Z(
    void* part, const RECT* requested) {
    return FramePart(part)->XOleInPlaceFrame::SetBorderSpace(requested);
}

// Symbol: ?SetMenu@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUHMENU__@@PEAXPEAUHWND__@@@Z
extern "C" long MS_ABI impl__SetMenu_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUHMENU____PEAXPEAUHWND_____Z(
    void* part, HMENU shared, HOLEMENU descriptor, HWND activeWindow) {
    return FramePart(part)->XOleInPlaceFrame::SetMenu(shared, descriptor, activeWindow);
}

// Symbol: ?SetStatusText@XOleInPlaceFrame@COleFrameHook@@UEAAJPEB_W@Z
extern "C" long MS_ABI impl__SetStatusText_XOleInPlaceFrame_COleFrameHook__UEAAJPEB_W_Z(
    void* pThis, const wchar_t* pszStatusText) {
    return FramePart(pThis)->XOleInPlaceFrame::SetStatusText(pszStatusText);
}

// Symbol: ?TranslateAcceleratorW@XOleInPlaceFrame@COleFrameHook@@UEAAJPEAUtagMSG@@G@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleInPlaceFrame_COleFrameHook__UEAAJPEAUtagMSG__G_Z(
    void* pThis, MSG* lpmsg, unsigned short wID) {
    return FramePart(pThis)->XOleInPlaceFrame::TranslateAccelerator(lpmsg, wID);
}

// --- IOleCommandTarget -------------------------------------------------------------------

HRESULT STDMETHODCALLTYPE COleFrameHook::XOleCommandTarget::QueryInterface(REFIID iid, void** out) {
    return static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(HookOf(this), &iid, out));
}
ULONG STDMETHODCALLTYPE COleFrameHook::XOleCommandTarget::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(HookOf(this));
}
ULONG STDMETHODCALLTYPE COleFrameHook::XOleCommandTarget::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(HookOf(this));
}

// Only a document object sends commands to its container.
HRESULT STDMETHODCALLTYPE COleFrameHook::XOleCommandTarget::QueryStatus(
    const GUID* group, ULONG count, OLECMD* commands, OLECMDTEXT* text) {
    const HookReference hook(HookOf(this));
    const COleDocObjectItem* item = DocObject(hook.Get());
    return item ? QueryCommands(item, group, count, commands, text) : OLECMDERR_E_UNKNOWNGROUP;
}
HRESULT STDMETHODCALLTYPE COleFrameHook::XOleCommandTarget::Exec(
    const GUID* group, DWORD id, DWORD options, VARIANT*, VARIANT*) {
    const HookReference hook(HookOf(this));
    const COleDocObjectItem* item = DocObject(hook.Get());
    return item ? ExecuteCommand(item, group, id, options) : OLECMDERR_E_UNKNOWNGROUP;
}

// Symbol: ?Exec@XOleCommandTarget@COleFrameHook@@UEAAJPEBU_GUID@@KKPEAUtagVARIANT@@1@Z
extern "C" long MS_ABI impl__Exec_XOleCommandTarget_COleFrameHook__UEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(void* part, const GUID* group, unsigned long id, unsigned long options, VARIANT* input, VARIANT* output) {
    return static_cast<COleFrameHook::XOleCommandTarget*>(part)->XOleCommandTarget::Exec(group, id, options, input, output);
}

// Symbol: ?QueryStatus@XOleCommandTarget@COleFrameHook@@UEAAJPEBU_GUID@@KQEAU_tagOLECMD@@PEAU_tagOLECMDTEXT@@@Z
extern "C" long MS_ABI impl__QueryStatus_XOleCommandTarget_COleFrameHook__UEAAJPEBU_GUID__KQEAU_tagOLECMD__PEAU_tagOLECMDTEXT___Z(void* part, const GUID* group, unsigned long count, OLECMD* commands, OLECMDTEXT* text) {
    return static_cast<COleFrameHook::XOleCommandTarget*>(part)->XOleCommandTarget::QueryStatus(group, count, commands, text);
}
