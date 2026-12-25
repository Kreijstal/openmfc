// COleIPFrameWnd: the frame of a server around an object that is active in
// place. It is a child of the container's window. The document creates it, fills
// in what it got from the container and tells it where the object is.
//
// The frame is as large as its bars and the view need around the object. Two
// more frames stand for the windows of the container, so that the server's bars
// can also be docked there; commands for bars look in all three.

#define OPENMFC_APPCORE_IMPL

#include "detail/COleCntrFrameWndSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/OleMenuSupport.h"
#include "detail/OleStorage.h"
#include "detail/OlecoreSupport.h"
#include "detail/MessageMapEntries.h"

#include <utility>
#include <vector>

extern "C" CDocument* MS_ABI impl__GetActiveDocument_CFrameWnd__UEAAPEAVCDocument__XZ(CFrameWnd*);
extern "C" int MS_ABI impl__OnBarCheck_CFrameWnd__QEAAHI_Z(CFrameWnd*, UINT);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd*);
extern "C" void MS_ABI impl__OnContextHelp_CFrameWnd__QEAAXXZ(CFrameWnd*);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd*);
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(CFrameWnd*, MSG*);
extern "C" void MS_ABI impl__DisconnectViews_CDocument__QEAAXXZ(CDocument*);
extern "C" void MS_ABI impl__RequestPositionChange_COleServerDoc__QEAAXPEBUtagRECT___Z(COleServerDoc*, const RECT*);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

namespace {
using openmfc::detail::storage::Owner;

constexpr UINT kPane = 0xE900;                 // AFX_IDW_PANE_FIRST
constexpr UINT kLastBar = 0xFFFF;
constexpr UINT kAdjustBorder = 0;              // CWnd::adjustBorder
constexpr UINT kAdjustOutside = 1;             // CWnd::adjustOutside
constexpr UINT kSetMessageString = 0x0362;     // WM_SETMESSAGESTRING
constexpr UINT kIdleUpdateCmdUI = 0x0363;      // WM_IDLEUPDATECMDUI
constexpr UINT kRecalcParent = 0x0368;         // WM_RECALCPARENT
constexpr UINT kSizeChild = 0x0369;            // WM_SIZECHILD
constexpr int kGroupOfObject = 1;              // the first menu group of the object
constexpr BOOL kHelpOff = 0;
constexpr BOOL kHelpActive = 1;

COleServerDoc* ServerDocument(CDocument* document) {
    return document && document->IsKindOf(COleServerDoc::GetThisClass()) ? static_cast<COleServerDoc*>(document) : nullptr;
}

// What a window needs outside of a rectangle, on each side.
struct Margins {
    LONG left, top, right, bottom;
    Margins(const RECT& inside, const RECT& outside)
        : left(inside.left - outside.left), top(inside.top - outside.top),
          right(outside.right - inside.right), bottom(outside.bottom - inside.bottom) {}
    void AddTo(RECT& rect) const {
        rect.left -= left;
        rect.top -= top;
        rect.right += right;
        rect.bottom += bottom;
    }
    void RemoveFrom(RECT& rect) const {
        rect.left += left;
        rect.top += top;
        rect.right -= right;
        rect.bottom -= bottom;
    }
};

void MapRect(HWND from, HWND to, RECT& rect) {
    ::MapWindowPoints(from, to, reinterpret_cast<POINT*>(&rect), 2);
}

template<class Interface> Owner<Interface> Hold(Interface* object) {
    if (object) object->AddRef();
    return Owner<Interface>(object);
}

// A bar may close another one while it is updated.
std::vector<HWND> BarWindows(CFrameWnd* frame) {
    std::vector<HWND> windows;
    for (const auto* node = openmfc::detail::frame::ControlBars(frame).m_pNodeHead; node; node = node->pNext)
        if (const auto* bar = static_cast<const CControlBar*>(node->data); bar && bar->m_hWnd) windows.push_back(bar->m_hWnd);
    return windows;
}

// The window belongs to the container.
void DeleteContainerFrame(COleCntrFrameWnd* frame) {
    if (!frame) return;
    if (frame->m_hWnd && CWnd::FromHandlePermanent(frame->m_hWnd) == static_cast<CWnd*>(frame)) frame->Detach();
    delete frame;
}
}  // namespace

struct InPlaceFrameHandlers {
    using Frame = COleIPFrameWnd;

    static int OnCreate(Frame* frame, CREATESTRUCTW* creation) {
        if (frame->OnCreate(creation) == -1) return -1;   // that of CFrameWnd
        // The object looks the same as when it is not active.
        CWnd::ModifyStyleEx(frame->m_hWnd, WS_EX_CLIENTEDGE, 0, 0);
        return 0;
    }
    static CDocument* Document(Frame* frame) { return static_cast<CDocument*>(frame->GetActiveDocument()); }

    static void Clear(Frame* frame) {
        frame->m_bUIActive = FALSE;
        frame->m_frameInfo = {};
        frame->m_frameInfo.cb = sizeof(frame->m_frameInfo);
        frame->m_lpFrame = nullptr;
        frame->m_lpDocFrame = nullptr;
        frame->m_pMainFrame = frame->m_pDocFrame = nullptr;
        frame->m_hSharedMenu = nullptr;
        frame->m_menuWidths = {};
        frame->m_hOleMenu = nullptr;
        frame->m_rectPos = frame->m_rectClip = {};
        frame->m_bInsideRecalc = frame->m_bPreviewMode = FALSE;
        frame->m_hMenuHelpPopup = frame->_m_Reserved = nullptr;
    }

    // Gives back what the document has not taken back.
    static void Release(Frame* frame) {
        DropSharedMenu(frame, nullptr);
        DeleteContainerFrame(std::exchange(frame->m_pMainFrame, nullptr));
        DeleteContainerFrame(std::exchange(frame->m_pDocFrame, nullptr));
        if (auto* window = std::exchange(frame->m_lpFrame, nullptr)) window->Release();
        if (auto* window = std::exchange(frame->m_lpDocFrame, nullptr)) window->Release();
    }

    // ---- menus ----
    static BOOL BuildSharedMenu(Frame* frame) {
        const HMENU own = frame->GetInPlaceMenu();
        const auto container = Hold(frame->m_lpFrame);
        if (!container) return FALSE;
        const HMENU shared = ::CreateMenu();
        if (!shared) return FALSE;
        frame->m_menuWidths = {};
        if (container->InsertMenus(shared, &frame->m_menuWidths) != S_OK) {
            ::DestroyMenu(shared);
            return FALSE;
        }
        frame->m_hSharedMenu = shared;
        if (!own) return TRUE;
        frame->m_hMenuHelpPopup = impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(
            shared, own, frame->m_menuWidths.width, kGroupOfObject, TRUE);
        frame->m_hOleMenu = ::OleCreateMenuDescriptor(shared, &frame->m_menuWidths);
        return frame->m_hOleMenu != nullptr;
    }

    // `own` is the menu of the object that was merged, if it is still known.
    static void DropSharedMenu(Frame* frame, HMENU own) {
        const HMENU shared = std::exchange(frame->m_hSharedMenu, nullptr);
        const HOLEMENU descriptor = std::exchange(frame->m_hOleMenu, nullptr);
        const HMENU help = std::exchange(frame->m_hMenuHelpPopup, nullptr);
        if (shared) {
            if (own) impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(shared, own, help);
            if (const auto container = Hold(frame->m_lpFrame)) container->RemoveMenus(shared);
            // Popups that are left belong to somebody else.
            while (::RemoveMenu(shared, 0, MF_BYPOSITION)) {}
            ::DestroyMenu(shared);
        }
        if (descriptor) ::OleDestroyMenuDescriptor(descriptor);
    }

    // ---- layout ----
    static void RecalcLayout(Frame* frame) {
        if (!frame->m_hWnd) return;
        RECT rect = frame->m_rectPos;
        const COleServerDoc* document = ServerDocument(Document(frame));
        const bool docObject = document && document->m_retailTail.m_pDocObjectServer;

        // From the inside to the outside: the view's border, the bars and the
        // frame's own border.
        if (CWnd* pane = frame->GetDlgItem(kPane)) pane->CalcWindowRect(&rect, kAdjustOutside);
        RECT withoutBars = rect;
        frame->RepositionBars(0, kLastBar, kPane, CWnd::reposQuery, &withoutBars, &rect);
        Margins(withoutBars, rect).AddTo(rect);
        frame->CalcWindowRect(&rect, docObject ? kAdjustOutside : kAdjustBorder);

        const HWND window = frame->m_hWnd;
        const HWND parent = ::GetParent(window);
        RECT visible, current;
        ::IntersectRect(&visible, &rect, &frame->m_rectClip);
        ::GetWindowRect(window, &current);
        MapRect(nullptr, parent, current);
        if (!::EqualRect(&visible, &current))
            ::SetWindowPos(window, nullptr, visible.left, visible.top, visible.right - visible.left,
                           visible.bottom - visible.top, SWP_NOZORDER | SWP_NOACTIVATE);
        if (!::IsWindow(window)) return;

        // The parts of the frame stay where they are if the container shows
        // only a part of it.
        MapRect(parent, window, rect);
        frame->RepositionBars(0, kLastBar, kPane, CWnd::reposDefault, nullptr, &rect);
    }

    static void RepositionFrame(Frame* frame, const RECT* position, const RECT* clip) {
        if (frame->m_bInsideRecalc) return;
        const HWND window = frame->m_hWnd;
        frame->m_bInsideRecalc = TRUE;
        if (position) frame->m_rectPos = *position;
        if (clip) frame->m_rectClip = *clip;
        try {
            frame->RecalcLayout(TRUE);
        } catch (...) {
            frame->m_bInsideRecalc = FALSE;
            throw;
        }
        if (!window || ::IsWindow(window)) frame->m_bInsideRecalc = FALSE;
    }

    // The view has another position or another border.
    static LRESULT OnRecalcParent(Frame* frame, RECT* position) {
        const RECT pos = frame->m_rectPos, clip = frame->m_rectClip;
        frame->RepositionFrame(&pos, &clip);
        if (position) *position = pos;
        return TRUE;
    }

    // The user has changed the size of the frame. The container is asked for a
    // position of the object with which the frame gets this size.
    static LRESULT OnResizeChild(Frame* frame, const RECT* size) {
        Document(frame);
        CWnd* pane = frame->GetDlgItem(kPane);
        if (!pane || !size) return 0;
        RECT rect = *size, outside = frame->m_rectPos;
        MapRect(frame->m_hWnd, ::GetParent(frame->m_hWnd), rect);
        pane->CalcWindowRect(&outside, kAdjustOutside);
        Margins(frame->m_rectPos, outside).RemoveFrom(rect);
        frame->OnRequestPositionChange(&rect);
        return 0;
    }

    // ---- bars and commands ----
    static void OnIdleUpdateCmdUI(Frame* frame) {
        using namespace openmfc::detail::dock;
        const HWND window = frame->m_hWnd;
        for (const bool main : {true, false}) {
            COleCntrFrameWnd* bars = main ? frame->m_pMainFrame : frame->m_pDocFrame;
            if (!bars) continue;
            if (const DWORD flags = bars->m_retailTail.m_dwBorderFlags & (idleLayout | idleNotify)) {
                bars->RecalcLayout(flags & idleNotify);
                if (!::IsWindow(window) || (main ? frame->m_pMainFrame : frame->m_pDocFrame) != bars) return;
            }
            for (const HWND bar : BarWindows(bars)) ::SendMessageW(bar, kIdleUpdateCmdUI, TRUE, 0);
            if (!::IsWindow(window)) return;
        }
    }

    static BOOL OnBarCheck(Frame* frame, UINT id) {
        for (CFrameWnd* place : {static_cast<CFrameWnd*>(frame), static_cast<CFrameWnd*>(frame->m_pMainFrame),
                                 static_cast<CFrameWnd*>(frame->m_pDocFrame)})
            if (place && impl__OnBarCheck_CFrameWnd__QEAAHI_Z(place, id)) return TRUE;
        return FALSE;
    }

    static void OnUpdateControlBarMenu(Frame* frame, CCmdUI* ui) {
        for (CFrameWnd* place : {static_cast<CFrameWnd*>(frame), static_cast<CFrameWnd*>(frame->m_pMainFrame),
                                 static_cast<CFrameWnd*>(frame->m_pDocFrame)}) {
            CControlBar* bar = place ? place->GetControlBar(ui->m_nID) : nullptr;
            if (bar) return ui->SetCheck(bar->IsVisible() ? 1 : 0);
        }
        ui->ContinueRouting();
    }

    static BOOL PreTranslateMessage(Frame* frame, MSG* message) {
        // This also tries the accelerators of the document.
        if (impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(frame, message)) return TRUE;
        if (message->message < WM_KEYFIRST || message->message > WM_KEYLAST) return FALSE;
        const auto container = Hold(frame->m_lpFrame);
        if (!container) return FALSE;
        OLEINPLACEFRAMEINFO info = frame->m_frameInfo;
        return ::OleTranslateAccelerator(container.get(), &info, message) == S_OK;
    }

    static LRESULT OnSetMessageString(Frame* frame, UINT id, const wchar_t* text) {
        if (const auto container = Hold(frame->m_lpFrame)) {
            CString string;
            if (!text && id) frame->GetMessageString(id, string);
            container->SetStatusText(text ? text : string.GetString());
        }
        const UINT last = std::exchange(frame->m_nIDLastMessage, id);
        frame->m_nIDTracking = id;
        return last;
    }

    // ---- help ----
    // The windows of the container enter the help mode first, and each of them
    // can refuse it.
    static void OnContextHelp(Frame* frame) {
        BOOL& mode = frame->m_retailMiddle.m_bHelpMode;
        if (mode == kHelpActive || !impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(frame)) return;
        const HWND window = frame->m_hWnd;
        const auto main = Hold(frame->m_lpFrame);
        const auto document = Hold(frame->m_lpDocFrame);
        const bool mainReady = !main || main->ContextSensitiveHelp(TRUE) == S_OK;
        const bool ready = mainReady && (!document || document->ContextSensitiveHelp(TRUE) == S_OK);
        if (ready && ::IsWindow(window)) {
            impl__OnContextHelp_CFrameWnd__QEAAXXZ(frame);
            // The first call only posts the command that comes back here.
            if (::IsWindow(window) && mode != kHelpOff) return;
        } else if (::IsWindow(window)) {
            mode = kHelpOff;
        }
        if (main && mainReady) main->ContextSensitiveHelp(FALSE);
        if (document && ready) document->ContextSensitiveHelp(FALSE);
    }

    // ---- the end ----
    static void OnDestroy(Frame* frame) {
        for (COleCntrFrameWnd* bars : {frame->m_pMainFrame, frame->m_pDocFrame})
            if (bars) bars->DestroyControlBars();
        // The document has no other frame; it does not live longer than this one.
        if (CDocument* document = Document(frame)) {
            impl__DisconnectViews_CDocument__QEAAXXZ(document);
            document->OnCloseDocument();
        }
        impl__OnDestroy_CFrameWnd__IEAAXXZ(frame);
    }
};

//=============================================================================
// Creation
//=============================================================================
COleIPFrameWnd::COleIPFrameWnd() { InPlaceFrameHandlers::Clear(this); }
COleIPFrameWnd::~COleIPFrameWnd() { InPlaceFrameHandlers::Release(this); }

// Symbol: ?CreateObject@COleIPFrameWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_COleIPFrameWnd__SAPEAVCObject__XZ() {
    return COleIPFrameWnd::CreateObject();
}

// Symbol: ?LoadFrame@COleIPFrameWnd@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__LoadFrame_COleIPFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    COleIPFrameWnd* pThis, UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd,
    CCreateContext* pContext) {
    return pThis && pThis->COleIPFrameWnd::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext);
}

// A child window has no title and no menu; only the accelerators are loaded.
BOOL COleIPFrameWnd::LoadFrame(UINT resourceId, DWORD style, CWnd* parent, CCreateContext* context) {
    m_nIDHelp = resourceId;
    const RECT empty = {};
    if (!parent || !CWnd::Create(nullptr, nullptr, style, empty, parent, resourceId, context)) return FALSE;
    LoadAccelTable(MAKEINTRESOURCEW(resourceId));
    return TRUE;
}

// Symbol: ?OnCreate@COleIPFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_COleIPFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    COleIPFrameWnd* pThis, CREATESTRUCTW* lpCreateStruct) {
    return pThis ? InPlaceFrameHandlers::OnCreate(pThis, lpCreateStruct) : -1;
}

BOOL COleIPFrameWnd::OnCreateAggregates() { return TRUE; }

// Symbol: ?OnCreateControlBars@COleIPFrameWnd@@UEAAHPEAVCWnd@@0@Z
extern "C" int MS_ABI impl__OnCreateControlBars_COleIPFrameWnd__UEAAHPEAVCWnd__0_Z(
    COleIPFrameWnd* pThis, CWnd* pWndFrame, CWnd* pWndDoc) {
    return TRUE;   // for servers that have bars
}
BOOL COleIPFrameWnd::OnCreateControlBars(CFrameWnd* pWndFrame, CFrameWnd* pWndDoc) {
    return OnCreateControlBars(static_cast<CWnd*>(pWndFrame), static_cast<CWnd*>(pWndDoc));
}

// Symbol: ?OnDestroy@COleIPFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd* pThis) {
    if (pThis) InPlaceFrameHandlers::OnDestroy(pThis);
}

//=============================================================================
// Menus
//=============================================================================
// Symbol: ?GetInPlaceMenu@COleIPFrameWnd@@MEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__GetInPlaceMenu_COleIPFrameWnd__MEAAPEAUHMENU____XZ(COleIPFrameWnd* frame) {
    return frame ? frame->COleIPFrameWnd::GetInPlaceMenu() : nullptr;
}
HMENU COleIPFrameWnd::GetInPlaceMenu() {
    CDocument* document = InPlaceFrameHandlers::Document(this);
    CDocTemplate* source = document ? document->GetDocTemplate() : nullptr;
    return source ? source->m_hMenuInPlaceServer : nullptr;
}

// Symbol: ?BuildSharedMenu@COleIPFrameWnd@@MEAAHXZ
extern "C" int MS_ABI impl__BuildSharedMenu_COleIPFrameWnd__MEAAHXZ(COleIPFrameWnd* frame) {
    return frame && InPlaceFrameHandlers::BuildSharedMenu(frame);
}
// A document object has the same menus.
HRESULT COleIPFrameWnd::BuildSharedMenu(BOOL) {
    return InPlaceFrameHandlers::BuildSharedMenu(this) ? S_OK : E_FAIL;
}

// Symbol: ?DestroySharedMenu@COleIPFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__DestroySharedMenu_COleIPFrameWnd__MEAAXXZ(COleIPFrameWnd* frame) {
    if (frame) frame->COleIPFrameWnd::DestroySharedMenu();
}
void COleIPFrameWnd::DestroySharedMenu() {
    if (m_hSharedMenu) InPlaceFrameHandlers::DropSharedMenu(this, GetInPlaceMenu());
}

//=============================================================================
// Position
//=============================================================================
// Symbol: ?RecalcLayout@COleIPFrameWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_COleIPFrameWnd__UEAAXH_Z(COleIPFrameWnd* frame, BOOL notify) {
    if (frame) frame->COleIPFrameWnd::RecalcLayout(notify);
}
void COleIPFrameWnd::RecalcLayout(BOOL) { InPlaceFrameHandlers::RecalcLayout(this); }

// Symbol: ?RepositionFrame@COleIPFrameWnd@@UEAAXPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__RepositionFrame_COleIPFrameWnd__UEAAXPEBUtagRECT__0_Z(
    COleIPFrameWnd* pThis, const RECT* lpPosRect, const RECT* lpClipRect) {
    if (pThis) pThis->COleIPFrameWnd::RepositionFrame(lpPosRect, lpClipRect);
}
void COleIPFrameWnd::RepositionFrame(LPCRECT position, LPCRECT clip) {
    InPlaceFrameHandlers::RepositionFrame(this, position, clip);
}

void COleIPFrameWnd::OnRequestPositionChange(LPCRECT lpRect) {
    if (COleServerDoc* document = ServerDocument(InPlaceFrameHandlers::Document(this)))
        impl__RequestPositionChange_COleServerDoc__QEAAXPEBUtagRECT___Z(document, lpRect);
}

// Symbol: ?OnRecalcParent@COleIPFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnRecalcParent_COleIPFrameWnd__IEAA_J_K_J_Z(
    COleIPFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis ? InPlaceFrameHandlers::OnRecalcParent(pThis, reinterpret_cast<RECT*>(lParam)) : 0;
}

// Symbol: ?OnResizeChild@COleIPFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnResizeChild_COleIPFrameWnd__IEAA_J_K_J_Z(
    COleIPFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis ? InPlaceFrameHandlers::OnResizeChild(pThis, reinterpret_cast<const RECT*>(lParam)) : 0;
}

// The document decides about the size, not the window.
// Symbol: ?OnSize@COleIPFrameWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_COleIPFrameWnd__IEAAXIHH_Z(
    COleIPFrameWnd* pThis, UINT nType, int cx, int cy) {
    if (pThis) impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnWindowPosChanging@COleIPFrameWnd@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_COleIPFrameWnd__IEAAXPEAUtagWINDOWPOS___Z(
    COleIPFrameWnd* pThis, WINDOWPOS* lpWndPos) {
    if (pThis) impl__Default_CWnd__IEAA_JXZ(pThis);
}

//=============================================================================
// Bars, keys and messages
//=============================================================================
void COleIPFrameWnd::RecalcContainerControlBars(CFrameWnd* frame) {
    if (COleServerDoc* document = ServerDocument(InPlaceFrameHandlers::Document(this)))
        document->RecalcContainerControlBars(frame);
}

// Symbol: ?OnIdleUpdateCmdUI@COleIPFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd* frame) {
    if (frame) InPlaceFrameHandlers::OnIdleUpdateCmdUI(frame);
}

// Symbol: ?OnBarCheck@COleIPFrameWnd@@IEAAHI@Z
extern "C" int MS_ABI impl__OnBarCheck_COleIPFrameWnd__IEAAHI_Z(COleIPFrameWnd* pThis, UINT nID) {
    return pThis && InPlaceFrameHandlers::OnBarCheck(pThis, nID);
}

// Symbol: ?OnUpdateControlBarMenu@COleIPFrameWnd@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateControlBarMenu_COleIPFrameWnd__IEAAXPEAVCCmdUI___Z(COleIPFrameWnd* frame, CCmdUI* ui) {
    if (frame && ui) InPlaceFrameHandlers::OnUpdateControlBarMenu(frame, ui);
}

// Symbol: ?PreTranslateMessage@COleIPFrameWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_COleIPFrameWnd__UEAAHPEAUtagMSG___Z(
    COleIPFrameWnd* pThis, MSG* pMsg) {
    if (!pMsg) impl__AfxThrowInvalidArgException__YAXXZ();
    return pThis && InPlaceFrameHandlers::PreTranslateMessage(pThis, pMsg);
}

// Symbol: ?OnSetMessageString@COleIPFrameWnd@@UEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetMessageString_COleIPFrameWnd__UEAA_J_K_J_Z(
    COleIPFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    return pThis ? InPlaceFrameHandlers::OnSetMessageString(pThis, static_cast<UINT>(wParam),
                                                            reinterpret_cast<const wchar_t*>(lParam)) : 0;
}

// Symbol: ?OnContextHelp@COleIPFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnContextHelp_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd* pThis) {
    if (pThis) InPlaceFrameHandlers::OnContextHelp(pThis);
}

// The message goes to the virtual function, unlike in CFrameWnd.
static LRESULT MS_ABI SetMessageString(COleIPFrameWnd* frame, WPARAM id, LPARAM text) {
    return frame->OnSetMessageString(id, text);
}

OPENMFC_BEGIN_MESSAGE_MAP(COleIPFrameWnd, CFrameWnd)
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_COleIPFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_COleIPFrameWnd__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_COleIPFrameWnd__IEAAXIHH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_COleIPFrameWnd__IEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(kSetMessageString, 0, 0, 0, AfxSig_l_w_l, SetMessageString)
    OPENMFC_EXPORTED_HANDLER(kIdleUpdateCmdUI, 0, 0, 0, AfxSig_v_v_v, impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(kRecalcParent, 0, 0, 0, AfxSig_l_w_l, impl__OnRecalcParent_COleIPFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(kSizeChild, 0, 0, 0, AfxSig_l_w_l, impl__OnResizeChild_COleIPFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe801, 0xe801, AfxSigCmdUI, impl__OnUpdateControlBarMenu_COleIPFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, 0, 0xe801, 0xe801, AfxSigCmd_EX, impl__OnBarCheck_COleIPFrameWnd__IEAAHI_Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, static_cast<UINT>(CN_UPDATE_COMMAND_UI), 0xe800, 0xe800, AfxSigCmdUI, impl__OnUpdateControlBarMenu_COleIPFrameWnd__IEAAXPEAVCCmdUI___Z)
    OPENMFC_EXPORTED_HANDLER(WM_COMMAND, 0, 0xe800, 0xe800, AfxSigCmd_EX, impl__OnBarCheck_COleIPFrameWnd__IEAAHI_Z)
END_MESSAGE_MAP()
