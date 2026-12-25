// CMDIChildWnd: a frame inside the client window of an MDI frame.
#define OPENMFC_APPCORE_IMPL

#include "detail/FrameFontExportsSupport.h"
#include "detail/WincoreSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxole.h"

extern "C" void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND, LPCWSTR);
extern "C" int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(CString&, LPCWSTR, int, wchar_t);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" BOOL MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();

namespace {
MDICREATESTRUCTW ChildCreateStruct(const CREATESTRUCTW& cs) {
    MDICREATESTRUCTW mdi{};
    mdi.szClass = cs.lpszClass;
    mdi.szTitle = cs.lpszName;
    mdi.hOwner = cs.hInstance;
    mdi.x = cs.x;
    mdi.y = cs.y;
    mdi.cx = cs.cx;
    mdi.cy = cs.cy;
    // The window is shown and maximized after it has been created.
    mdi.style = cs.style & ~(WS_MAXIMIZE | WS_VISIBLE);
    mdi.lParam = reinterpret_cast<LPARAM>(cs.lpCreateParams);
    return mdi;
}

COleFrameHook* InPlaceHook(const CFrameWnd& frame) {
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, frame.m_retailMiddle.m_pNotifyHook, sizeof hook);
    return hook;
}
}

CMDIChildWnd::CMDIChildWnd() : m_hMenuShared(nullptr), m_bPseudoInactive(FALSE) {}

int CMDIChildWnd::Create(const wchar_t* lpszClassName, const wchar_t* lpszWindowName,
                         DWORD dwStyle, const struct tagRECT& rect,
                         CMDIFrameWnd* pParentWnd, CCreateContext* pContext) {
    auto* thread = AfxGetThread();
    CWnd* parent = pParentWnd ? pParentWnd : thread ? thread->m_pMainWnd : nullptr;
    if (!parent || !parent->m_hWnd) AfxThrowInvalidArgException();
    auto* frame = dynamic_cast<CMDIFrameWnd*>(parent);
    // The client window gets its size before Windows chooses a place in it.
    if (frame) frame->RecalcLayout(TRUE);

    CREATESTRUCTW cs{};
    cs.lpCreateParams = pContext;
    cs.hInstance = AfxGetInstanceHandle();
    cs.hwndParent = parent->m_hWnd;
    cs.x = rect.left;
    cs.y = rect.top;
    cs.cx = static_cast<int>(static_cast<UINT>(rect.right) - static_cast<UINT>(rect.left));
    cs.cy = static_cast<int>(static_cast<UINT>(rect.bottom) - static_cast<UINT>(rect.top));
    cs.style = static_cast<LONG>(dwStyle);
    cs.lpszName = lpszWindowName;
    cs.lpszClass = lpszClassName;
    if (!PreCreateWindow(cs) || !frame) {
        PostNcDestroy();   // may delete the window object
        return FALSE;
    }

    const HWND client = frame->m_hWndMDIClient;
    const MDICREATESTRUCTW mdi = ChildCreateStruct(cs);
    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(this);
    const HWND window = reinterpret_cast<HWND>(::SendMessageW(client, WM_MDICREATE, 0, reinterpret_cast<LPARAM>(&mdi)));
    if (!impl__AfxUnhookWindowCreate__YAHXZ()) PostNcDestroy();   // Windows did not begin to create it
    if (!window) return FALSE;

    if (cs.style & WS_VISIBLE) {
        ::BringWindowToTop(window);
        ::ShowWindow(window, cs.style & WS_MINIMIZE ? SW_SHOWMINIMIZED : cs.style & WS_MAXIMIZE ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL);
        ::SendMessageW(client, WM_MDIACTIVATE, reinterpret_cast<WPARAM>(window), 0);
        ::SendMessageW(client, WM_MDIREFRESHMENU, 0, 0);
    }
    return TRUE;
}

BOOL CMDIChildWnd::OnNcCreate(CREATESTRUCTW* create) {
    if (!Default()) return FALSE;
    // WM_MDICREATE has no place for the extended style.
    CREATESTRUCTW cs = *create;
    PreCreateWindow(cs);
    ::SetWindowLongW(m_hWnd, GWL_EXSTYLE, static_cast<LONG>(cs.dwExStyle));
    return TRUE;
}

int CMDIChildWnd::OnCreate(CREATESTRUCTW* create) {
    // The context comes inside the structure of the client window.
    const auto* mdi = static_cast<const MDICREATESTRUCTW*>(create->lpCreateParams);
    return OnCreateHelper(create, mdi ? reinterpret_cast<CCreateContext*>(mdi->lParam) : nullptr);
}

void CMDIChildWnd::SetHandles(HMENU menu, HACCEL accelerators) {
    m_hMenuShared = menu;
    m_hAccelTable = accelerators;
}

// The client window has no edge around a maximized child without an edge.
// Returns whether the edge changed.
BOOL CMDIChildWnd::UpdateClientEdge(RECT* rect) {
    CMDIFrameWnd* frame = GetMDIFrame();
    auto* active = frame ? static_cast<CMDIChildWnd*>(frame->MDIGetActive()) : nullptr;
    if (!active || active->IsTabbedMDIChild() || active != this) return FALSE;
    const HWND client = frame->m_hWndMDIClient;
    const DWORD edge = (GetStyle() & WS_MAXIMIZE) && !(GetExStyle() & WS_EX_CLIENTEDGE) ? 0 : WS_EX_CLIENTEDGE;
    const DWORD exStyle = static_cast<DWORD>(::GetWindowLongW(client, GWL_EXSTYLE));
    if ((exStyle & WS_EX_CLIENTEDGE) == edge) return FALSE;
    ::SetWindowLongW(client, GWL_EXSTYLE, static_cast<LONG>((exStyle & ~WS_EX_CLIENTEDGE) | edge));
    ::SetWindowPos(client, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);
    if (rect) ::GetClientRect(client, rect);
    return TRUE;
}

void CMDIChildWnd::OnSize(UINT type, int cx, int cy) {
    CFrameWnd::OnSize(type, cx, cy);
    // The title of a maximized child belongs to the title of the frame.
    if (CMDIFrameWnd* frame = GetMDIFrame()) frame->OnUpdateFrameTitle(TRUE);
}

BOOL CMDIChildWnd::OnNcActivate(BOOL) { return static_cast<BOOL>(Default()); }

void CMDIChildWnd::OnMDIActivate(BOOL activate, CWnd* activated, CWnd*) {
    m_bPseudoInactive = FALSE;
    UpdateClientEdge();

    CView* view = GetActiveView();
    if (view && !activate) view->OnActivateView(FALSE, view, view);
    // An item that is active in place shows its own title and menu.
    COleFrameHook* hook = InPlaceHook(*this);
    const bool shown = hook && hook->OnDocActivate(activate);
    if (!shown) OnUpdateFrameTitle(activate || activated);
    if (view && activate) view->OnActivateView(TRUE, view, view);
    if (shown) return;
    OnUpdateFrameMenu(activate, activated, nullptr);
    if (CMDIFrameWnd* frame = GetMDIFrame()) ::DrawMenuBar(frame->m_hWnd);
}

// Symbol: ?CreateObject@CMDIChildWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMDIChildWnd__SAPEAVCObject__XZ() {
    return CMDIChildWnd::CreateObject();
}
// Symbol: ?DefWindowProcW@CMDIChildWnd@@MEAA_JI_K_J@Z
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CMDIChildWnd__MEAA_JI_K_J_Z(
    CMDIChildWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam) {
    return ::DefMDIChildProcW(pThis->m_hWnd, message, wParam, lParam);
}
// Symbol: ?GetMessageBar@CMDIChildWnd@@MEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetMessageBar_CMDIChildWnd__MEAAPEAVCWnd__XZ(CMDIChildWnd* pThis) {
    return pThis ? pThis->CFrameWnd::GetMessageBar() : nullptr;
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMDIChildWnd__KAPEBUAFX_MSGMAP__XZ();
// Symbol: ?GetMessageMap@CMDIChildWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMDIChildWnd__MEBAPEBUAFX_MSGMAP__XZ(
    const CMDIChildWnd* pThis) {
    (void)pThis;
    return impl__GetThisMessageMap_CMDIChildWnd__KAPEBUAFX_MSGMAP__XZ();
}
// Symbol: ?GetRuntimeClass@CMDIChildWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIChildWnd__UEBAPEAUCRuntimeClass__XZ(
    const CMDIChildWnd* pThis) {
    return CMDIChildWnd::GetThisClass();
}
// Symbol: ?GetThisClass@CMDIChildWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIChildWnd__SAPEAUCRuntimeClass__XZ() {
    return CMDIChildWnd::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CMDIChildWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ();

const AFX_MSGMAP* CMDIChildWnd::GetThisMessageMap() {
    static const AFX_MSGMAP map = {impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ,
        openmfc::message_maps::Entries(openmfc::message_maps::CMDIChildWnd)};
    return &map;
}

const AFX_MSGMAP* CMDIChildWnd::GetMessageMap() const {
    return GetThisMessageMap();
}

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMDIChildWnd__KAPEBUAFX_MSGMAP__XZ() {
    return CMDIChildWnd::GetThisMessageMap();
}
// Symbol: ?GetTrackingID@CMDIChildWnd@@UEAAIXZ
extern "C" UINT MS_ABI impl__GetTrackingID_CMDIChildWnd__UEAAIXZ(CMDIChildWnd* pThis) {
    // The MDI frame shows the texts of the menu commands.
    CMDIFrameWnd* frame = pThis->GetMDIFrame();
    return frame ? frame->GetTrackingID() : 0;
}
// Symbol: ?LoadFrame@CMDIChildWnd@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__LoadFrame_CMDIChildWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    CMDIChildWnd* pThis, UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) {
    pThis->m_nIDHelp = nIDResource;
    // The first part of the document string is the title.
    CString text, title;
    if (text.LoadStringW(nIDResource))
        impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
            title, text.GetString(), 0, L'\n');
    // The menu belongs to the document template and is shown by the MDI frame.
    if (auto* type = pContext ? pContext->m_pNewDocTemplate : nullptr; type && type->IsKindOf(RUNTIME_CLASS(CMultiDocTemplate))) {
        const auto* multi = static_cast<const CMultiDocTemplate*>(type);
        pThis->SetHandles(multi->m_hMenuShared, multi->m_hAccelTable);
    }
    const wchar_t* className = pThis->GetIconWndClass(dwDefaultStyle, nIDResource);
    return pThis->Create(className, title.GetString(), dwDefaultStyle | WS_CHILD,
                         RECT{CW_USEDEFAULT, CW_USEDEFAULT, 0, 0},
                         static_cast<CMDIFrameWnd*>(pParentWnd), pContext);
}
// Symbol: ?OnCreate@CMDIChildWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMDIChildWnd* pThis, CREATESTRUCTW* pCreateStruct) { return pThis->OnCreate(pCreateStruct); }
// Symbol: ?OnDestroy@CMDIChildWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIChildWnd__IEAAXXZ(CMDIChildWnd* pThis) {
    if (!pThis) return;
    pThis->UpdateClientEdge();
    impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnMDIActivate@CMDIChildWnd@@IEAAXHPEAVCWnd@@0@Z
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWnd__IEAAXHPEAVCWnd__0_Z(
    CMDIChildWnd* pThis, int bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd) { pThis->OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd); }
// Symbol: ?OnMouseActivate@CMDIChildWnd@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CMDIChildWnd__IEAAHPEAVCWnd__II_Z(
    CMDIChildWnd* pThis, CWnd* pDesktopWnd, UINT nHitTest, UINT message) {
    if (!pThis) return MA_NOACTIVATE;
    const int result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (result == MA_NOACTIVATE || result == MA_NOACTIVATEANDEAT) return result;
    auto* frame = pThis->GetMDIFrame();
    if (!frame) {
        AfxThrowInvalidArgException();
        return result;
    }
    if (frame->MDIGetActive(nullptr) != pThis)
        ::SendMessageW(::GetParent(pThis->m_hWnd), WM_MDIACTIVATE, reinterpret_cast<WPARAM>(pThis->m_hWnd), 0);
    return result;
}
// Symbol: ?OnNcActivate@CMDIChildWnd@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CMDIChildWnd__IEAAHH_Z(CMDIChildWnd* pThis, int bActive) { return pThis->OnNcActivate(bActive); }
// Symbol: ?OnNcCreate@CMDIChildWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CMDIChildWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMDIChildWnd* pThis, CREATESTRUCTW* pCreateStruct) { return pThis->OnNcCreate(pCreateStruct); }
// Symbol: ?OnSize@CMDIChildWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMDIChildWnd__IEAAXIHH_Z(
    CMDIChildWnd* pThis, UINT nType, int cx, int cy) { pThis->OnSize(nType, cx, cy); }
// Symbol: ?OnToolTipText@CMDIChildWnd@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnToolTipText_CMDIChildWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMDIChildWnd* pThis, UINT id, NMHDR* pNMHDR, LRESULT* pResult) {
    (void)pThis;
    (void)id;
    (void)pNMHDR;
    if (pResult) *pResult = 0;
    return FALSE;
}
// Symbol: ?OnUpdateFrameMenu@CMDIChildWnd@@UEAAXHPEAVCWnd@@PEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CMDIChildWnd__UEAAXHPEAVCWnd__PEAUHMENU_____Z(
    CMDIChildWnd* pThis, int bActive, CWnd* pActivateWnd, HMENU hMenuAlt) {
    CMDIFrameWnd* frame = pThis->GetMDIFrame();
    if (!frame) return;
    HMENU menu = hMenuAlt;
    if (!menu && bActive) {
        CDocument* document = pThis->GetActiveDocument();
        menu = document ? document->GetDefaultMenu() : nullptr;
    }
    if (!menu) menu = pThis->m_hMenuShared;
    if (menu && bActive) {
        ::SendMessageW(frame->m_hWndMDIClient, WM_MDISETMENU, reinterpret_cast<WPARAM>(menu),
                       reinterpret_cast<LPARAM>(frame->GetWindowMenuPopup(menu)));
    } else if (menu && !pActivateWnd) {
        // No other child brings a menu.
        ::SendMessageW(frame->m_hWndMDIClient, WM_MDISETMENU,
                       reinterpret_cast<WPARAM>(frame->m_retailPrefix.m_hMenuDefault), 0);
    } else {
        ::SendMessageW(frame->m_hWndMDIClient, WM_MDIREFRESHMENU, 0, 0);
    }
}
// Symbol: ?OnUpdateFrameTitle@CMDIChildWnd@@MEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIChildWnd__MEAAXH_Z(CMDIChildWnd* pThis, int bAddToTitle) {
    if (auto* frame = pThis->GetMDIFrame()) frame->OnUpdateFrameTitle(bAddToTitle);
    if (!(pThis->GetStyle() & FWS_ADDTOTITLE) || !bAddToTitle) return;
    CDocument* document = pThis->GetActiveDocument();
    CString text = document ? CString(document->GetTitle())
                            : *reinterpret_cast<const CString*>(pThis->m_retailTail.m_titleStorage);
    if (pThis->m_retailPrefix.m_nWindow > 0) {
        CString number;
        number.Format(L":%d", pThis->m_retailPrefix.m_nWindow);
        text += number;
    }
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(pThis->m_hWnd, text.GetString());
}
// Symbol: ?OnWindowPosChanging@CMDIChildWnd@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CMDIChildWnd__IEAAXPEAUtagWINDOWPOS___Z(
    CMDIChildWnd* pThis, WINDOWPOS* lpWndPos) {
    if (!pThis || !lpWndPos) return;
    if (!(lpWndPos->flags & SWP_NOSIZE)) {
        // A maximized child follows the client area when its edge changes.
        RECT client{};
        if (pThis->UpdateClientEdge(&client) &&
            (pThis->GetStyle() & WS_MAXIMIZE)) {
            ::AdjustWindowRectEx(&client, pThis->GetStyle(), FALSE, pThis->GetExStyle());
            lpWndPos->x = client.left;
            lpWndPos->y = client.top;
            lpWndPos->cx = client.right - client.left;
            lpWndPos->cy = client.bottom - client.top;
        }
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?PreCreateWindow@CMDIChildWnd@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMDIChildWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    CMDIChildWnd* pThis, CREATESTRUCTW& cs) {
    return impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}
extern "C" void MS_ABI impl__AfxCancelModes__YAXPEAUHWND_____Z(HWND);
// Symbol: ?PreTranslateMessage@CMDIChildWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIChildWnd__UEAAHPEAUtagMSG___Z(
    CMDIChildWnd* pThis, MSG* pMsg) {
    if (!pMsg) AfxThrowInvalidArgException();
    const UINT id = pMsg->message;
    if (id == WM_LBUTTONDOWN || id == WM_NCLBUTTONDOWN) impl__AfxCancelModes__YAXPEAUHWND_____Z(pMsg->hwnd);
    if (pThis->CWnd::PreTranslateMessage(pMsg)) return TRUE;
    COleFrameHook* hook = InPlaceHook(*pThis);
    if (hook && hook->OnPreTranslateMessage(pMsg)) return TRUE;
    if (id < WM_KEYFIRST || id > WM_KEYLAST) return FALSE;
    // The commands go to the frame, which has the menu.
    const HACCEL accelerators = pThis->GetDefaultAccelerator();
    const CMDIFrameWnd* frame = accelerators ? pThis->GetMDIFrame() : nullptr;
    return frame && ::TranslateAcceleratorW(frame->m_hWnd, accelerators, pMsg);
}
// Symbol: ?SetHandles@CMDIChildWnd@@QEAAXPEAUHMENU__@@PEAUHACCEL__@@@Z
extern "C" void MS_ABI impl__SetHandles_CMDIChildWnd__QEAAXPEAUHMENU____PEAUHACCEL_____Z(
    CMDIChildWnd* pThis, HMENU hMenu, HACCEL hAccel) { pThis->SetHandles(hMenu, hAccel); }
// Symbol: ?UpdateClientEdge@CMDIChildWnd@@IEAAHPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__UpdateClientEdge_CMDIChildWnd__IEAAHPEAUtagRECT___Z(
    CMDIChildWnd* pThis, RECT* lpRect) { return pThis->UpdateClientEdge(lpRect); }
void CMDIChildWnd::ActivateFrame(int nCmdShow) {
    CMDIFrameWnd* frame = GetMDIFrame();
    if (!frame) return;
    BOOL maximized = FALSE;
    const DWORD style = GetStyle();
    const bool leavesActive = nCmdShow == SW_HIDE && (style & WS_VISIBLE) && frame->MDIGetActive() == this;
    if (nCmdShow == -1) {
        // The active window hands its maximized state on.
        frame->MDIGetActive(&maximized);
        if (maximized || (style & WS_MAXIMIZE)) nCmdShow = SW_SHOWMAXIMIZED;
        else if (style & WS_MINIMIZE) nCmdShow = SW_SHOWMINIMIZED;
        else if (!(style & WS_VISIBLE)) nCmdShow = SW_SHOWNORMAL;
    }
    BringToTop(nCmdShow);
    if (nCmdShow != -1) {
        ShowWindow(nCmdShow);
        BringToTop(nCmdShow);
    }
    ::SendMessageW(frame->m_hWndMDIClient, WM_MDIREFRESHMENU, 0, 0);
    // A hidden window does not stay the active one.
    if (leavesActive) frame->MDINext();
}
int CMDIChildWnd::DestroyWindow() {
    const HWND window = m_hWnd;
    CMDIFrameWnd* frame = window ? GetMDIFrame() : nullptr;
    if (!frame) return FALSE;
    // The title of the frame changes once, at the end.
    const DWORD style = frame->GetStyle();
    ::SetWindowLongW(frame->m_hWnd, GWL_STYLE, static_cast<LONG>(style & ~FWS_ADDTOTITLE));
    ::SendMessageW(frame->m_hWndMDIClient, WM_MDIDESTROY, reinterpret_cast<WPARAM>(window), 0);
    ::SetWindowLongW(frame->m_hWnd, GWL_STYLE, static_cast<LONG>(style));
    if (::IsWindow(window)) return FALSE;
    frame->OnUpdateFrameTitle(TRUE);
    return TRUE;
}
CMDIFrameWnd* CMDIChildWnd::GetMDIFrame() {
    HWND hWndParent = ::GetParent(m_hWnd);  // MDI client
    if (hWndParent) {
        hWndParent = ::GetParent(hWndParent);  // MDI frame
        CWnd* pWnd = CWnd::FromHandle(hWndParent);
        return dynamic_cast<CMDIFrameWnd*>(pWnd);
    }
    return nullptr;
}
