// CMDIFrameWnd — OpenMFC implementation.
// Sources: frame_font_exports.cpp, wincore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameFontExportsSupport.h"
#include "detail/WincoreSupport.h"
#include "detail/WindowMessageSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxole.h"
#include "openmfc/afxpriv.h"
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);

static constexpr DWORD idleMenu = 0x01;   // CFrameWnd::idleMenu

// Symbol: ?CreateNewChild@CMDIFrameWnd@@QEAAPEAVCMDIChildWnd@@PEAUCRuntimeClass@@IPEAUHMENU__@@PEAUHACCEL__@@@Z
extern "C" CMDIChildWnd* MS_ABI impl__CreateNewChild_CMDIFrameWnd__QEAAPEAVCMDIChildWnd__PEAUCRuntimeClass__IPEAUHMENU____PEAUHACCEL_____Z(
    CMDIFrameWnd* pThis, CRuntimeClass* pClass, UINT nResource, HMENU hMenu, HACCEL hAccel) {
    CObject* object = pClass->CreateObject();
    auto* child = dynamic_cast<CMDIChildWnd*>(object);
    if (!child) {
        delete object;
        return nullptr;
    }
    child->SetHandles(hMenu, hAccel);
    CCreateContext context;
    context.m_pCurrentFrame = pThis;
    if (!child->LoadFrame(nResource, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, nullptr, &context)) return nullptr;
    child->InitialUpdateFrame(nullptr, TRUE);
    return child;
}
// Symbol: ?CreateObject@CMDIFrameWnd@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMDIFrameWnd__SAPEAVCObject__XZ() {
    return CMDIFrameWnd::CreateObject();
}
// Symbol: ?DefWindowProcW@CMDIFrameWnd@@MEAA_JI_K_J@Z
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CMDIFrameWnd__MEAA_JI_K_J_Z(
    CMDIFrameWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam) {
    if (pThis && pThis->m_hWnd) {
        return ::DefFrameProcW(pThis->m_hWnd, pThis->m_hWndMDIClient, message, wParam, lParam);
    }
    return impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(pThis, message, wParam, lParam);
}
// Symbol: ?DelayUpdateFrameMenu@CMDIFrameWnd@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__DelayUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z(CMDIFrameWnd* pThis, HMENU hMenuAlt) {
    // Windows gets the menu at once, only the drawing waits.
    pThis->OnUpdateFrameMenu(hMenuAlt);
    pThis->m_retailTail.m_dwBorderFlags |= idleMenu;
}
// Symbol: ?GetActiveFrame@CMDIFrameWnd@@UEAAPEAVCFrameWnd@@XZ
extern "C" CFrameWnd* MS_ABI impl__GetActiveFrame_CMDIFrameWnd__UEAAPEAVCFrameWnd__XZ(CMDIFrameWnd* pThis) {
    CWnd* pActive = pThis ? pThis->MDIGetActive(nullptr) : nullptr;
    CFrameWnd* pFrame = dynamic_cast<CFrameWnd*>(pActive);
    return pFrame ? pFrame : pThis;
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ();
namespace {
const AFX_MSGMAP messageMapCMDIFrameWnd = {
    impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ, openmfc::message_maps::Entries(openmfc::message_maps::CMDIFrameWnd)
};
}
// Symbol: ?GetMessageMap@CMDIFrameWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMDIFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(
    const CMDIFrameWnd* pThis) {
    (void)pThis;
    return &messageMapCMDIFrameWnd;
}
// Symbol: ?GetRuntimeClass@CMDIFrameWnd@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIFrameWnd__UEBAPEAUCRuntimeClass__XZ(
    const CMDIFrameWnd* pThis) {
    return CMDIFrameWnd::GetThisClass();
}
// Symbol: ?GetThisClass@CMDIFrameWnd@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWnd__SAPEAUCRuntimeClass__XZ() {
    return CMDIFrameWnd::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CMDIFrameWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMDIFrameWnd__KAPEBUAFX_MSGMAP__XZ() {
    return &messageMapCMDIFrameWnd;
}
// Symbol: ?LoadFrame@CMDIFrameWnd@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__LoadFrame_CMDIFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    CMDIFrameWnd* pThis, UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) {
    return impl__LoadFrame_CFrameWnd__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
        pThis, nIDResource, dwDefaultStyle, pParentWnd, pContext);
}
// Symbol: ?OnCmdMsg@CMDIFrameWnd@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CMDIFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CMDIFrameWnd* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    // The active child, with its view and document, comes first.
    if (auto* child = static_cast<CFrameWnd*>(pThis->MDIGetActive(nullptr))) {
        CPushRoutingFrame routing(pThis);
        if (child->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
    }
    return impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
        pThis, nID, nCode, pExtra, pHandlerInfo);
}
// Symbol: ?OnCommand@CMDIFrameWnd@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMDIFrameWnd__MEAAH_K_J_Z(CMDIFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    if (!pThis) return FALSE;
    if (auto* child = pThis->MDIGetActive(nullptr)) {
        if (impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(
                child, child->m_hWnd, WM_COMMAND, wParam, lParam)) return TRUE;
    }
    if (impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(pThis, wParam, lParam)) return TRUE;
    // Windows handles the list of windows and the system menu of a maximized child.
    if ((LOWORD(wParam) & 0xf000) == 0xf000) {
        pThis->DefWindowProcW(WM_COMMAND, wParam, lParam);
        return TRUE;
    }
    return FALSE;
}
// Symbol: ?OnCommandHelp@CMDIFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnCommandHelp_CMDIFrameWnd__IEAA_J_K_J_Z(
    CMDIFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    if (!lParam && pThis->IsTracking()) lParam = 0x10000 /* HID_BASE_COMMAND */ + pThis->GetTrackingID();
    // The active child knows the document and is asked first.
    if (auto* child = pThis->MDIGetActive(nullptr);
        child && impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(child, child->m_hWnd, 0x0365 /* WM_COMMANDHELP */, wParam, lParam))
        return TRUE;
    return pThis->CFrameWnd::OnCommandHelp(wParam, lParam);
}
// Symbol: ?OnCreateClient@CMDIFrameWnd@@UEAAHPEAUtagCREATESTRUCTW@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__OnCreateClient_CMDIFrameWnd__UEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CMDIFrameWnd* pThis, CREATESTRUCTW* pCreateStruct, CCreateContext* pContext) {
    (void)pContext;
    // The Window menu, which lists the documents, stands before the last one.
    const HMENU menu = ::GetMenu(pThis->m_hWnd);
    const HMENU windows = menu ? ::GetSubMenu(menu, ::GetMenuItemCount(menu) - 2) : nullptr;
    return pThis->CreateClient(pCreateStruct, windows ? CMenu::FromHandle(windows) : nullptr);
}
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
// Symbol: ?OnDestroy@CMDIFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd* pThis) {
    if (pThis) impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnIdleUpdateCmdUI@CMDIFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd* pThis) {
    DWORD& idle = pThis->m_retailTail.m_dwBorderFlags;
    if (idle & idleMenu) {
        ::DrawMenuBar(pThis->m_hWnd);
        idle &= ~idleMenu;
    }
    pThis->CFrameWnd::OnIdleUpdateCmdUI();
}
// Symbol: ?OnMDIWindowCmd@CMDIFrameWnd@@IEAAHI@Z
extern "C" int MS_ABI impl__OnMDIWindowCmd_CMDIFrameWnd__IEAAHI_Z(CMDIFrameWnd* pThis, UINT nID) {
    if (!pThis || !pThis->m_hWndMDIClient) return FALSE;
    UINT message = 0;
    WPARAM option = 0;
    switch (nID) {
    case 0xe131: message = WM_MDIICONARRANGE; break;   // ID_WINDOW_ARRANGE
    case 0xe132: message = WM_MDICASCADE; break;
    case 0xe133: message = WM_MDITILE; option = MDITILE_HORIZONTAL; break;
    case 0xe134: message = WM_MDITILE; option = MDITILE_VERTICAL; break;
    default: return FALSE;
    }
    ::SendMessageW(pThis->m_hWndMDIClient, message, option, 0);
    return TRUE;
}
// Symbol: ?OnMenuChar@CMDIFrameWnd@@IEAA_JIIPEAVCMenu@@@Z
extern "C" LRESULT MS_ABI impl__OnMenuChar_CMDIFrameWnd__IEAA_JIIPEAVCMenu___Z(
    CMDIFrameWnd* pThis, UINT nChar, UINT nFlags, CMenu* pMenu) {
    if (!pThis || (pThis->m_retailTail.m_lpfnCloseProc && nChar == L'-')) return 0;
    return pThis->Default();
}
// Symbol: ?OnSize@CMDIFrameWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z(CMDIFrameWnd* pThis, UINT nType, int cx, int cy) {
    // The layout places the client window; the default procedure would cover the bars.
    if (pThis && nType != SIZE_MINIMIZED) pThis->RecalcLayout();
}
// Symbol: ?OnUpdateFrameMenu@CMDIFrameWnd@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z(CMDIFrameWnd* pThis, HMENU hMenuAlt) {
    if (auto* child = static_cast<CMDIChildWnd*>(pThis->MDIGetActive(nullptr))) {
        child->OnUpdateFrameMenu(TRUE, child, hMenuAlt);
        return;
    }
    // Without a document the frame shows its own menu.
    if (!hMenuAlt) hMenuAlt = pThis->m_retailPrefix.m_hMenuDefault;
    ::SendMessageW(pThis->m_hWndMDIClient, WM_MDISETMENU, reinterpret_cast<WPARAM>(hMenuAlt), 0);
}
// Symbol: ?OnUpdateFrameTitle@CMDIFrameWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z(CMDIFrameWnd* pThis, int bAddToTitle) {
    if (!(pThis->GetStyle() & FWS_ADDTOTITLE)) return;
    // An item that is active in place shows its own title.
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, pThis->m_retailMiddle.m_pNotifyHook, sizeof hook);
    if (hook && hook->OnUpdateFrameTitle()) return;
    // Windows itself adds the title of a maximized child.
    auto* child = bAddToTitle ? static_cast<CMDIChildWnd*>(pThis->MDIGetActive(nullptr)) : nullptr;
    if (child && (child->GetStyle() & WS_MAXIMIZE)) child = nullptr;
    CDocument* document = child ? child->GetActiveDocument() : nullptr;
    pThis->UpdateFrameTitleForDocument(document ? document->GetTitle() : nullptr);
}
// Symbol: ?OnUpdateMDIWindowCmd@CMDIFrameWnd@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateMDIWindowCmd_CMDIFrameWnd__IEAAXPEAVCCmdUI___Z(CMDIFrameWnd* pThis, CCmdUI* pCmdUI) {
    if (!pThis || !pCmdUI) return;
    CWnd* pActive = pThis->MDIGetActive(nullptr);
    pCmdUI->Enable(pActive != nullptr);
}
// Symbol: ?OnWindowNew@CMDIFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnWindowNew_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd* pThis) {
    // Opens another window on the document of the active child.
    auto* child = static_cast<CFrameWnd*>(pThis->MDIGetActive());
    CDocument* document = child ? child->GetActiveDocument() : nullptr;
    if (!document) {
        impl__AfxMessageBox__YAHIII_Z(0xf109 /* AFX_IDP_COMMAND_FAILURE */, MB_OK, static_cast<UINT>(-1));
        return;
    }
    CDocTemplate* type = document->GetDocTemplate();
    if (!type) return;
    if (CFrameWnd* frame = type->CreateNewFrame(document, child)) type->InitialUpdateFrame(frame, document);
}
// Symbol: ?PreCreateWindow@CMDIFrameWnd@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMDIFrameWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    CMDIFrameWnd*, CREATESTRUCTW& cs) {
    // The client window brings the edge and shows the document in the title.
    if (!cs.lpszClass) {
        impl__AfxEndDeferRegisterClass__YAHJ_Z(4);
        cs.lpszClass = L"AfxMDIFrame140u";
    }
    return TRUE;
}
extern "C" void MS_ABI impl__AfxCancelModes__YAXPEAUHWND_____Z(HWND);
// Symbol: ?PreTranslateMessage@CMDIFrameWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIFrameWnd__UEAAHPEAUtagMSG___Z(CMDIFrameWnd* pThis, MSG* pMsg) {
    if (!pMsg) AfxThrowInvalidArgException();
    const UINT id = pMsg->message;
    if (id == WM_LBUTTONDOWN || id == WM_NCLBUTTONDOWN) impl__AfxCancelModes__YAXPEAUHWND_____Z(pMsg->hwnd);
    if (pThis->CWnd::PreTranslateMessage(pMsg)) return TRUE;
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, pThis->m_retailMiddle.m_pNotifyHook, sizeof hook);
    if (hook && hook->OnPreTranslateMessage(pMsg)) return TRUE;

    // The active child comes before the frame, and the keys of Windows for
    // child windows (Ctrl+F4, Ctrl+F6) come last.
    if (CWnd* child = pThis->MDIGetActive(nullptr); child && child->PreTranslateMessage(pMsg)) return TRUE;
    if (id < WM_KEYFIRST || id > WM_KEYLAST) return FALSE;
    if (pThis->m_hAccelTable && ::TranslateAcceleratorW(pThis->m_hWnd, pThis->m_hAccelTable, pMsg)) return TRUE;
    return (id == WM_KEYDOWN || id == WM_SYSKEYDOWN) && pThis->m_hWndMDIClient &&
           ::TranslateMDISysAccel(pThis->m_hWndMDIClient, pMsg);
}
// Symbol: ?SetMenuBarState@CMDIFrameWnd@@UEAAHK@Z
extern "C" int MS_ABI impl__SetMenuBarState_CMDIFrameWnd__UEAAHK_Z(CMDIFrameWnd* pThis, DWORD dwState) {
    if (!dwState) AfxThrowInvalidArgException();
    // The menu can go, but the client window alone decides which one comes back.
    return dwState == 2 /* AFX_MBS_HIDDEN */ && pThis->CFrameWnd::SetMenuBarState(dwState);
}
// Symbol: ?SetMenuBarVisibility@CMDIFrameWnd@@UEAAXK@Z
extern "C" void MS_ABI impl__SetMenuBarVisibility_CMDIFrameWnd__UEAAXK_Z(CMDIFrameWnd* pThis, DWORD dwStyle) {
    // The client window changes the menu of the frame, so it cannot come and go.
    if (dwStyle != 1 /* AFX_MBV_KEEPVISIBLE */) AfxThrowInvalidArgException();
    pThis->CFrameWnd::SetMenuBarVisibility(dwStyle);
}
CMDIFrameWnd::CMDIFrameWnd() : m_hWndMDIClient(nullptr) {
}
int CMDIFrameWnd::CreateClient(void* lpCreateStruct, CMenu* pWindowMenu) {
    CLIENTCREATESTRUCT client{};
    client.hWindowMenu = pWindowMenu ? pWindowMenu->m_hMenu : nullptr;
    client.idFirstChild = 0xff00;   // AFX_IDM_FIRST_MDICHILD

    // The scroll bars of the frame belong to the client window.
    DWORD style = WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | MDIS_ALLCHILDSTYLES;
    if (auto* create = static_cast<CREATESTRUCTW*>(lpCreateStruct)) {
        style |= create->style & (WS_HSCROLL | WS_VSCROLL);
        CWnd::ModifyStyle(m_hWnd, WS_HSCROLL | WS_VSCROLL, 0, SWP_FRAMECHANGED);
    }
    m_hWndMDIClient = ::CreateWindowExW(WS_EX_CLIENTEDGE, L"MDICLIENT", nullptr, style, 0, 0, 0, 0, m_hWnd,
        reinterpret_cast<HMENU>(static_cast<UINT_PTR>(AFX_IDW_PANE_FIRST)), AfxGetInstanceHandle(), &client);
    if (!m_hWndMDIClient) return FALSE;
    ::BringWindowToTop(m_hWndMDIClient);
    return TRUE;
}

// The last popup menu that holds a command of the Window menu.
static HMENU FindMdiWindowMenuPopup(HMENU hMenuBar) {
    constexpr UINT first = 0xe130, last = 0xe13f;   // AFX_IDM_WINDOW_FIRST and _LAST
    for (int i = hMenuBar ? ::GetMenuItemCount(hMenuBar) : 0; i-- > 0;) {
        const HMENU popup = ::GetSubMenu(hMenuBar, i);
        for (int item = popup ? ::GetMenuItemCount(popup) : 0; item-- > 0;) {
            const UINT id = ::GetMenuItemID(popup, item);
            if (id >= first && id <= last) return popup;
        }
    }
    return nullptr;
}

HWND CMDIFrameWnd::GetWindowMenuPopup(HMENU hMenuBar) {
    return reinterpret_cast<HWND>(FindMdiWindowMenuPopup(hMenuBar));
}

void CMDIFrameWnd::MDIActivate(CWnd* pWndActivate) {
    if (m_hWndMDIClient && pWndActivate && pWndActivate->m_hWnd) {
        ::SendMessageW(m_hWndMDIClient, WM_MDIACTIVATE, (WPARAM)pWndActivate->m_hWnd, 0);
    }
}
CWnd* CMDIFrameWnd::MDIGetActive(int* pbMaximized) const {
    if (!m_hWndMDIClient) return nullptr;

    BOOL bMaximized = FALSE;
    HWND hWnd = (HWND)::SendMessageW(m_hWndMDIClient, WM_MDIGETACTIVE, 0, (LPARAM)&bMaximized);

    if (pbMaximized) {
        *pbMaximized = bMaximized ? 1 : 0;
    }

    // A window that is being destroyed has lost its frame object already.
    auto* child = hWnd ? static_cast<CWnd*>(CWnd::FromHandlePermanent(hWnd)) : nullptr;
    return child && child->IsKindOf(RUNTIME_CLASS(CMDIChildWnd)) ? child : nullptr;
}
void CMDIFrameWnd::MDIIconArrange() {
    if (m_hWndMDIClient) {
        ::SendMessageW(m_hWndMDIClient, WM_MDIICONARRANGE, 0, 0);
    }
}
void CMDIFrameWnd::MDIMaximize(CWnd* pWnd) {
    if (m_hWndMDIClient && pWnd && pWnd->m_hWnd) {
        ::SendMessageW(m_hWndMDIClient, WM_MDIMAXIMIZE, (WPARAM)pWnd->m_hWnd, 0);
    }
}
void CMDIFrameWnd::MDINext() {
    if (m_hWndMDIClient) {
        ::SendMessageW(m_hWndMDIClient, WM_MDINEXT, 0, 0);
    }
}
void CMDIFrameWnd::MDIRestore(CWnd* pWnd) {
    if (m_hWndMDIClient && pWnd && pWnd->m_hWnd) {
        ::SendMessageW(m_hWndMDIClient, WM_MDIRESTORE, (WPARAM)pWnd->m_hWnd, 0);
    }
}
void CMDIFrameWnd::MDISetMenu(CMenu* pFrameMenu, CMenu* pWindowMenu) {
    if (m_hWndMDIClient) {
        ::SendMessageW(m_hWndMDIClient, WM_MDISETMENU,
                       (WPARAM)(pFrameMenu ? pFrameMenu->m_hMenu : nullptr),
                       (LPARAM)(pWindowMenu ? pWindowMenu->m_hMenu : nullptr));
        ::DrawMenuBar(m_hWnd);
    }
}
void CMDIFrameWnd::MDITile(int nType) {
    if (m_hWndMDIClient) {
        ::SendMessageW(m_hWndMDIClient, WM_MDITILE, nType, 0);
    }
}
void CMDIFrameWnd::MDICascade(int nType) {
    if (m_hWndMDIClient) {
        ::SendMessageW(m_hWndMDIClient, WM_MDICASCADE, nType, 0);
    }
}

// Symbol: ?GetWindowMenuPopup@CMDIFrameWnd@@UEAAPEAUHMENU__@@PEAU2@@Z
extern "C" HMENU MS_ABI impl__GetWindowMenuPopup_CMDIFrameWnd__UEAAPEAUHMENU____PEAU2__Z(
    CMDIFrameWnd* pThis, HMENU hMenuBar) {
    (void)pThis;
    return FindMdiWindowMenuPopup(hMenuBar);
}

