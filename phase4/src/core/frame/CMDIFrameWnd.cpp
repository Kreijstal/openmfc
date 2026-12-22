// CMDIFrameWnd — OpenMFC implementation.
// Sources: frame_font_exports.cpp, wincore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameFontExportsSupport.h"
#include "detail/WincoreSupport.h"
#include "detail/WindowMessageSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxpriv.h"
extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);

// Symbol: ?CreateNewChild@CMDIFrameWnd@@QEAAPEAVCMDIChildWnd@@PEAUCRuntimeClass@@IPEAUHMENU__@@PEAUHACCEL__@@@Z
extern "C" CMDIChildWnd* MS_ABI impl__CreateNewChild_CMDIFrameWnd__QEAAPEAVCMDIChildWnd__PEAUCRuntimeClass__IPEAUHMENU____PEAUHACCEL_____Z(
    CMDIFrameWnd* pThis, CRuntimeClass* pClass, UINT nResource, HMENU hMenu, HACCEL hAccel) {
    (void)nResource;
    (void)hMenu;
    (void)hAccel;
    if (!pThis) return nullptr;
    CObject* pObject = pClass && pClass->m_pfnCreateObject ? pClass->m_pfnCreateObject() : CMDIChildWnd::CreateObject();
    CMDIChildWnd* pChild = dynamic_cast<CMDIChildWnd*>(pObject);
    if (!pChild) {
        delete pObject;
        pChild = new CMDIChildWnd();
    }
    RECT rect = {CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT};
    if (!pChild->Create(nullptr, L"", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, rect, pThis, nullptr)) {
        delete pChild;
        return nullptr;
    }
    return pChild;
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
    if (pThis) {
        pThis->CFrameWnd::DelayUpdateFrameMenu(hMenuAlt);
    }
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
    // The window list of the menu belongs to the client window.
    if (HIWORD(wParam) == 0 && LOWORD(wParam) >= 0xff00 && pThis->m_hWndMDIClient) {
        pThis->DefWindowProcW(WM_COMMAND, wParam, lParam);
        return TRUE;
    }
    return FALSE;
}
// mfc140u 0x2a65c0 offers the command to the active MDI child first.
// CFrameWnd handles every non-zero context, including the application call.
// Symbol: ?OnCommandHelp@CMDIFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnCommandHelp_CMDIFrameWnd__IEAA_J_K_J_Z(
    CMDIFrameWnd* pThis, WPARAM wParam, LPARAM lParam) {
    if (!pThis) return FALSE;
    if (!lParam && pThis->IsTracking()) lParam = 0x10000u + pThis->GetTrackingID();
    if (auto* child = pThis->MDIGetActive(nullptr)) {
        if (impl__AfxCallWndProc__YA_JPEAVCWnd__PEAUHWND____I_K_J_Z(
                child, child->m_hWnd, 0x365 /* WM_COMMANDHELP */, wParam, lParam)) return TRUE;
    }
    return pThis->CFrameWnd::OnCommandHelp(wParam, lParam) != 0;
}
// Symbol: ?OnCreateClient@CMDIFrameWnd@@UEAAHPEAUtagCREATESTRUCTW@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__OnCreateClient_CMDIFrameWnd__UEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CMDIFrameWnd* pThis, CREATESTRUCTW* pCreateStruct, CCreateContext* pContext) {
    (void)pContext;
    // The Window menu lists the documents.
    CMenu* menu = pThis->GetMenu();
    const auto windows = menu ? reinterpret_cast<HMENU>(pThis->GetWindowMenuPopup(menu->m_hMenu)) : nullptr;
    return pThis->CreateClient(pCreateStruct, windows ? CMenu::FromHandle(windows) : nullptr);
}
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
// Symbol: ?OnDestroy@CMDIFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd* pThis) {
    if (pThis) impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnIdleUpdateCmdUI@CMDIFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd* pThis) {
    if (pThis) pThis->CFrameWnd::OnIdleUpdateCmdUI();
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
    ::SendMessageW(pThis->m_hWndMDIClient, WM_MDISETMENU, reinterpret_cast<WPARAM>(hMenuAlt),
                   reinterpret_cast<LPARAM>(pThis->GetWindowMenuPopup(hMenuAlt)));
}
// Symbol: ?OnUpdateFrameTitle@CMDIFrameWnd@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CMDIFrameWnd__UEAAXH_Z(CMDIFrameWnd* pThis, int bAddToTitle) {
    if (!(pThis->GetStyle() & FWS_ADDTOTITLE)) return;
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
    if (!pThis) return;
    auto* child = static_cast<CFrameWnd*>(pThis->MDIGetActive());
    CDocument* document = child ? child->GetActiveDocument() : nullptr;
    CDocTemplate* type = document ? document->GetDocTemplate() : nullptr;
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
// Symbol: ?PreTranslateMessage@CMDIFrameWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIFrameWnd__UEAAHPEAUtagMSG___Z(CMDIFrameWnd* pThis, MSG* pMsg) {
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
// Symbol: ?SetMenuBarState@CMDIFrameWnd@@UEAAHK@Z
extern "C" int MS_ABI impl__SetMenuBarState_CMDIFrameWnd__UEAAHK_Z(CMDIFrameWnd* pThis, DWORD dwState) {
    return pThis ? pThis->CFrameWnd::SetMenuBarState(dwState) : FALSE;
}
// Symbol: ?SetMenuBarVisibility@CMDIFrameWnd@@UEAAXK@Z
extern "C" void MS_ABI impl__SetMenuBarVisibility_CMDIFrameWnd__UEAAXK_Z(CMDIFrameWnd* pThis, DWORD dwStyle) {
    if (pThis) pThis->CFrameWnd::SetMenuBarVisibility(dwStyle);
}
CMDIFrameWnd::CMDIFrameWnd() : m_hWndMDIClient(nullptr) {
}
int CMDIFrameWnd::CreateClient(void* lpCreateStruct, CMenu* pWindowMenu) {
    (void)lpCreateStruct;

    if (!m_hWnd) return FALSE;

    CLIENTCREATESTRUCT ccs = {};
    ccs.hWindowMenu = pWindowMenu ? pWindowMenu->m_hMenu : nullptr;
    ccs.idFirstChild = 0xFF00;  // First MDI child ID

    m_hWndMDIClient = ::CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"MDICLIENT",
        nullptr,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | MDIS_ALLCHILDSTYLES,
        0, 0, 0, 0,
        m_hWnd,
        reinterpret_cast<HMENU>(static_cast<UINT_PTR>(0xe900 /* AFX_IDW_PANE_FIRST */)),
        AfxGetInstanceHandle(),
        &ccs
    );

    return m_hWndMDIClient != nullptr;
}
// Retail CMDIFrameWnd::GetWindowMenuPopup entry RVA 0x2a7780 (mfc140u):
// search top-level menu positions from last to first, returning the first submenu
// containing an item ID in [0xE130, 0xE13F].
static HMENU FindMdiWindowMenuPopup(HMENU hMenuBar) {
    if (!hMenuBar) return nullptr;

    int nTopLevel = ::GetMenuItemCount(hMenuBar);
    while (nTopLevel > 0) {
        HMENU hSubMenu = ::GetSubMenu(hMenuBar, --nTopLevel);
        if (!hSubMenu) continue;

        int nItems = ::GetMenuItemCount(hSubMenu);
        for (int i = 0; i < nItems; ++i) {
            UINT nID = ::GetMenuItemID(hSubMenu, i);
            if (nID >= 0xE130 && nID <= 0xE13F) return hSubMenu;
        }
    }
    return nullptr;
}
// Preserve this pre-existing source-helper behavior: it recognizes a submenu
// containing the first MDI-child command (0xFF00). The retail-transcribed helper
// used by the exported thunk scans backward for an ID in [0xE130, 0xE13F].
HWND CMDIFrameWnd::GetWindowMenuPopup(HMENU hMenuBar) {
    if (!hMenuBar) return nullptr;

    int nCount = ::GetMenuItemCount(hMenuBar);
    for (int i = 0; i < nCount; i++) {
        HMENU hSubMenu = ::GetSubMenu(hMenuBar, i);
        if (hSubMenu && ::GetMenuState(hSubMenu, 0xFF00, MF_BYCOMMAND) != (UINT)-1) {
            return (HWND)(UINT_PTR)hSubMenu;
        }
    }
    return nullptr;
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

