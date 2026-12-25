// CMDIFrameWndEx: the main window of an MDI program with docking panes, tabbed documents,
// a menu bar or a ribbon. The docking manager, CFrameImpl and the MDI client area do most
// of the work, this file connects them with the messages and commands of the window.

#define OPENMFC_APPCORE_IMPL

#include "detail/FrameImplSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/MDIClientSupport.h"
#include "detail/PrintPreviewState.h"

#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxwin.h"

#include <cstring>
#include <mutex>
#include <optional>
#include <vector>

// ---- exports of other files ------------------------------------------------

// CWnd, CFrameWnd and CMDIFrameWnd
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" void MS_ABI impl__HtmlHelpW_CWnd__UEAAX_KI_Z(CWnd*, unsigned long long, UINT);
extern "C" void MS_ABI impl__WinHelpW_CWnd__UEAAX_KI_Z(CWnd*, unsigned long long, UINT);
extern "C" void MS_ABI impl__OnSysColorChange_CWnd__IEAAXXZ(CWnd*);
extern "C" void MS_ABI impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(CFrameWnd*, UINT, CWnd*, int);
extern "C" void MS_ABI impl__OnClose_CFrameWnd__IEAAXXZ(CFrameWnd*);
extern "C" int MS_ABI impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(CFrameWnd*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__OnContextHelp_CFrameWnd__QEAAXXZ(CFrameWnd*);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd*);
extern "C" int MS_ABI impl__OnNcActivate_CFrameWnd__IEAAHH_Z(CFrameWnd*, int);
extern "C" int MS_ABI impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z(CFrameWnd*, UINT, RECT*);
extern "C" int MS_ABI impl__OnCmdMsg_CMDIFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CMDIFrameWnd*, UINT, int, void*, AFX_CMDHANDLERINFO*);
extern "C" int MS_ABI impl__OnCommand_CMDIFrameWnd__MEAAH_K_J_Z(CMDIFrameWnd*, WPARAM, LPARAM);
extern "C" void MS_ABI impl__OnDestroy_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd*);
extern "C" HMENU MS_ABI impl__GetWindowMenuPopup_CMDIFrameWnd__UEAAPEAUHMENU____PEAU2__Z(CMDIFrameWnd*, HMENU);
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd*);
extern "C" LRESULT MS_ABI impl__OnMenuChar_CMDIFrameWnd__IEAA_JIIPEAVCMenu___Z(CMDIFrameWnd*, UINT, UINT, CMenu*);
extern "C" void MS_ABI impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z(CMDIFrameWnd*, UINT, int, int);
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z(CMDIFrameWnd*, HMENU);
extern "C" void MS_ABI impl__OnWindowNew_CMDIFrameWnd__IEAAXXZ(CMDIFrameWnd*);
extern "C" int MS_ABI impl__PreCreateWindow_CMDIFrameWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CMDIFrameWnd*, CREATESTRUCTW&);
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIFrameWnd__UEAAHPEAUtagMSG___Z(CMDIFrameWnd*, MSG*);

// CFrameImpl
extern "C" void* MS_ABI impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(void*, CFrameWnd*);
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void*);
extern "C" void MS_ABI impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd*);
extern "C" void MS_ABI impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(CFrameWnd*);
extern "C" void* MS_ABI impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(void*, void*);
extern "C" void MS_ABI impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(void*, void*, UINT);
extern "C" void MS_ABI impl__DeactivateMenu_CFrameImpl__IEAAXXZ(void*);
extern "C" int MS_ABI impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(void*, int, int*);
extern "C" void MS_ABI impl__OnActivateApp_CFrameImpl__IEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCloseFrame_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(void*, MINMAXINFO*);
extern "C" void MS_ABI impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnMenuChar_CFrameImpl__IEAAHI_Z(void*, UINT);
extern "C" void MS_ABI impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnNcActivate_CFrameImpl__IEAAHH_Z(void*, int);
extern "C" int MS_ABI impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(void*, int, NCCALCSIZE_PARAMS*);
extern "C" UINT MS_ABI impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(void*, UINT, long long);
extern "C" int MS_ABI impl__OnNcPaint_CFrameImpl__IEAAHXZ(void*);
extern "C" void MS_ABI impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(void*, void*, CFrameWnd*);
extern "C" void MS_ABI impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(void*, WINDOWPOS*);
extern "C" void MS_ABI impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__UpdateCaption_CFrameImpl__IEAAXXZ(void*);
extern "C" void MS_ABI openmfc_CFrameImpl_SetDefaultResourceID(void*, UINT);
extern "C" void MS_ABI openmfc_CFrameImpl_SetDockManager(void*, CDockingManager*);
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonBar(void*, CMFCRibbonBar*);
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonStatusBar(void*, CWnd*);

// CDockingManager
extern "C" int MS_ABI impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(CDockingManager*, CFrameWnd*);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(CDockingManager*, CBasePane*, int, int, int);
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(CDockingManager*, CBasePane*, CBasePane*, int);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager*, CBasePane*, int, int, int, CBasePane*);
extern "C" void MS_ABI impl__OnClosePopupMenu_CDockingManager__QEAAXXZ(CDockingManager*);
extern "C" void MS_ABI impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(CDockingManager*, CPoint);
extern "C" int MS_ABI impl__ProcessPaneContextMenuCommand_CDockingManager__QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CDockingManager*, UINT, int, void*, void*);
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(CDockingManager*, UINT, WPARAM, LPARAM);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(
    CDockingManager*, int, CPrintPreviewState*);

// CMDIClientAreaWnd
extern "C" void* MS_ABI impl___0CMDIClientAreaWnd__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMDIClientAreaWnd__UEAA_XZ(void*);
extern "C" void MS_ABI impl__EnableMDITabs_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(void*, int, const void*);
extern "C" void MS_ABI impl__EnableMDITabbedGroups_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(void*, int, const void*);
extern "C" int MS_ABI impl__LoadState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(void*, const wchar_t*, UINT);
extern "C" int MS_ABI impl__SaveState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(void*, const wchar_t*, UINT);
extern "C" void MS_ABI impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__MDITabMoveToNextGroup_CMDIClientAreaWnd__QEAAXH_Z(void*, int);
extern "C" void MS_ABI impl__MDITabNewGroup_CMDIClientAreaWnd__QEAAXH_Z(void*, int);

// CMDIChildWndEx and the taskbar
extern "C" int MS_ABI impl__IsRegisteredWithTaskbarTabs_CMDIChildWndEx__QEAAHXZ(CMDIChildWndEx*);
extern "C" void MS_ABI impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(CMDIChildWndEx*, int);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" int MS_ABI impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(void*);

// Menus, toolbars and the ribbon
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ();
extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__AddCommandUsage_CMFCToolBar__SAXI_Z(UINT);
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int);
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(CMFCMenuBar*, int, CWnd*, int);
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCRibbonBar__QEAAXHPEAVCWnd___Z(CMFCRibbonBar*, int, CWnd*);
extern "C" void MS_ABI impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(CMFCRibbonBar*, CWnd*);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void*, UINT);
extern "C" int MS_ABI impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CMFCRibbonBar*, CDC*, const CMFCToolBarMenuButton*, const CRect&);
extern "C" UINT impl__AFX_WM_POSTSETPREVIEWFRAME__3IA;

// Embedded objects
extern "C" void MS_ABI impl__Deactivate_COleClientItem__QEAAXXZ(void*);
extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(void*);

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
void OpenMfcShowWindowsDialog(CMDIFrameWndEx* frame, BOOL help);
extern "C" void MS_ABI impl__OnWindowNew_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx*);
extern "C" void MS_ABI impl__ActiveItemRecalcLayout_CMDIFrameWndEx__QEAAXXZ(CMDIFrameWndEx*);

namespace mdi = openmfc::detail::mdi;
namespace frameimpl = openmfc::detail::frame;

namespace {
// Names from the public headers
constexpr UINT messageIdleUpdate = 0x0363;                          // WM_IDLEUPDATECMDUI
constexpr UINT firstWindowCommand = 0xe130, lastWindowCommand = 0xe13f;  // around ID_WINDOW_NEW
constexpr UINT moreWindowsCommand = 0xff09;                         // the tenth document of the window list
constexpr UINT borderGet = 1, borderSet = 3;                        // CFrameWnd::BorderCmd

long long Pack(unsigned long long point) { return static_cast<long long>(point); }

CPoint PointFrom(unsigned long long packed) {
    return CPoint(static_cast<LONG>(packed), static_cast<LONG>(packed >> 32));
}

template<class Class>
Class* As(CWnd* window) {
    return window && window->IsKindOf(RUNTIME_CLASS(Class)) ? static_cast<Class*>(window) : nullptr;
}

CMDIChildWndEx* Document(HWND window) {
    return As<CMDIChildWndEx>(static_cast<CWnd*>(CWnd::FromHandlePermanent(window)));
}

// The document windows. Working with one of them can destroy others.
std::vector<HWND> Documents(const CMDIFrameWndEx& frame) {
    std::vector<HWND> windows;
    for (HWND window = ::GetWindow(frame.m_hWndMDIClient, GW_CHILD); window; window = ::GetWindow(window, GW_HWNDNEXT))
        if (Document(window)) windows.push_back(window);
    return windows;
}

CString TextOf(HWND window) {
    CString text;
    const int length = ::GetWindowTextLengthW(window);
    ::GetWindowTextW(window, text.GetBuffer(length + 1), length + 1);
    text.ReleaseBuffer();
    return text;
}

}

CDockingManager* openmfc::detail::mfccore::DockingManagerForMdiFrame(CMDIFrameWndEx* frame) {
    return frame ? &frame->m_dockManager : nullptr;
}

void* openmfc::detail::mdi::ExistingClientArea(const CMDIFrameWndEx* frame) {
    return frame ? const_cast<CMDIFrameWndEx*>(frame)->m_wndClientArea : nullptr;
}

// ---- construction ----------------------------------------------------------

CMDIFrameWndEx::CMDIFrameWndEx() : m_dockManager(this) {
    impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(m_frameImpl, this);
    openmfc_CFrameImpl_SetDockManager(m_frameImpl, &m_dockManager);
    impl___0CMDIClientAreaWnd__QEAA_XZ(m_wndClientArea);
}

CMDIFrameWndEx::~CMDIFrameWndEx() {
    impl___1CMDIClientAreaWnd__UEAA_XZ(m_wndClientArea);
    impl___1CFrameImpl__UEAA_XZ(m_frameImpl);
}

CMFCVisualManager* CMDIFrameWndEx::GetVisualManager() const { return CMFCVisualManager::GetInstance(); }

// Symbol: ?CreateObject@CMDIFrameWndEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMDIFrameWndEx__SAPEAVCObject__XZ() {
    return new CMDIFrameWndEx();
}
// Symbol: ?GetThisClass@CMDIFrameWndEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ() {
    return &CMDIFrameWndEx::classCMDIFrameWndEx;
}
// Symbol: ?GetRuntimeClass@CMDIFrameWndEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMDIFrameWndEx__UEBAPEAUCRuntimeClass__XZ(CMDIFrameWndEx* pThis) {
    return pThis ? &CMDIFrameWndEx::classCMDIFrameWndEx : nullptr;
}

// ---- creation and destruction of the window --------------------------------

// Symbol: ?LoadFrame@CMDIFrameWndEx@@UEAAHIKPEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__LoadFrame_CMDIFrameWndEx__UEAAHIKPEAVCWnd__PEAUCCreateContext___Z(
    CMDIFrameWndEx* pThis, UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) {
    if (!pThis) return FALSE;
    openmfc_CFrameImpl_SetDefaultResourceID(pThis->m_frameImpl, nIDResource);
    return pThis->CFrameWnd::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext);
}
// Symbol: ?PreCreateWindow@CMDIFrameWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMDIFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(CMDIFrameWndEx* pThis, CREATESTRUCTW& cs) {
    if (!pThis) return FALSE;
    impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(&pThis->m_dockManager, pThis);
    openmfc_CFrameImpl_SetDockManager(pThis->m_frameImpl, &pThis->m_dockManager);
    impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(pThis->m_frameImpl, &cs);
    return impl__PreCreateWindow_CMDIFrameWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}
// Symbol: ?OnCreate@CMDIFrameWndEx@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMDIFrameWndEx__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMDIFrameWndEx* pThis, CREATESTRUCTW* lpcs) {
    if (!pThis || !lpcs) return -1;
    if (impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, lpcs) == -1) return -1;
    frameimpl::SetBorder(pThis->m_frameImpl, (lpcs->style & WS_BORDER) != 0);
    impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(pThis->m_frameImpl);
    return 0;
}

BOOL CMDIFrameWndEx::OnCreateClient(CREATESTRUCTW* create, CCreateContext*) {
    // Windows lists the documents in the last menu but one, the menu before "Help".
    const HMENU bar = ::GetMenu(m_hWnd);
    const HMENU windows = bar ? ::GetSubMenu(bar, ::GetMenuItemCount(bar) - 2) : nullptr;
    if (!CreateClient(create, windows ? CMenu::FromHandle(windows) : nullptr)) return FALSE;
    return !m_bDoSubclass || mdi::AttachClientArea(m_wndClientArea, m_hWndMDIClient);
}

// Symbol: ?OnCreateClient@CMDIFrameWndEx@@MEAAHPEAUtagCREATESTRUCTW@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__OnCreateClient_CMDIFrameWndEx__MEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CMDIFrameWndEx* pThis, CREATESTRUCTW* lpcs, CCreateContext* pContext) {
    return pThis && pThis->CMDIFrameWndEx::OnCreateClient(lpcs, pContext);
}
// Symbol: ?OnClose@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    if (auto* preview = pThis->m_pPrintPreviewFrame) {
        pThis->m_pPrintPreviewFrame = nullptr;
        ::SendMessageW(preview->m_hWnd, WM_CLOSE, 0, 0);
        return;
    }
    pThis->m_bClosing = TRUE;
    if (auto* item = pThis->GetInPlaceActiveItem()) impl__Deactivate_COleClientItem__QEAAXXZ(item);
    impl__OnCloseFrame_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
    // The frame object can be gone when its window is.
    const HWND window = pThis->m_hWnd;
    impl__OnClose_CFrameWnd__IEAAXXZ(pThis);
    if (::IsWindow(window)) pThis->m_bClosing = FALSE;
}
// Symbol: ?OnDestroy@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    impl__OnDestroy_CMDIFrameWnd__IEAAXXZ(pThis);
}

// ---- docking ---------------------------------------------------------------

// Symbol: ?EnableDocking@CMDIFrameWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableDocking_CMDIFrameWndEx__QEAAHK_Z(CMDIFrameWndEx* pThis, DWORD dwDockStyle) {
    return pThis && pThis->m_dockManager.EnableDocking(dwDockStyle);
}
// Symbol: ?EnableAutoHidePanes@CMDIFrameWndEx@@QEAAHK@Z
extern "C" BOOL MS_ABI impl__EnableAutoHidePanes_CMDIFrameWndEx__QEAAHK_Z(CMDIFrameWndEx* frame, DWORD sides) {
    return frame && impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(&frame->m_dockManager, sides);
}
// Symbol: ?AddDockSite@CMDIFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_CMDIFrameWndEx__QEAAXXZ(CMDIFrameWndEx*) {}
// Symbol: ?AddPane@CMDIFrameWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, int bSelect) {
    if (!pThis || !pBar) return FALSE;
    // A ribbon status bar is also a kind of ribbon.
    if (pBar->IsKindOf(impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ()))
        openmfc_CFrameImpl_SetRibbonStatusBar(pThis->m_frameImpl, pBar);
    else if (auto* ribbon = As<CMFCRibbonBar>(pBar))
        openmfc_CFrameImpl_SetRibbonBar(pThis->m_frameImpl, ribbon);
    return impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(&pThis->m_dockManager, pBar, bSelect, FALSE, FALSE);
}
// Symbol: ?InsertPane@CMDIFrameWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__0H_Z(
    CMDIFrameWndEx* pThis, CBasePane* pControlBar, CBasePane* pTarget, int bAfter) {
    return pThis && impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        &pThis->m_dockManager, pControlBar, pTarget, bAfter);
}
// Symbol: ?RemovePaneFromDockManager@CMDIFrameWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    CMDIFrameWndEx* pThis, CBasePane* pControlBar, int bDestroy, int bAdjustLayout, int bAutoHide, CBasePane* pBarReplacement) {
    if (pThis) impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
        &pThis->m_dockManager, pControlBar, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
}
// Symbol: ?GetPane@CMDIFrameWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" void* MS_ABI impl__GetPane_CMDIFrameWndEx__QEAAPEAVCBasePane__I_Z(
    CMDIFrameWndEx* pThis, unsigned int nID) {
    return pThis ? pThis->m_dockManager.FindPaneByID(nID, TRUE) : nullptr;
}
// Symbol: ?PaneFromPoint@CMDIFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIFrameWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const CMDIFrameWndEx* pThis, unsigned long long point, int nSensitivity, bool bExactBar, CRuntimeClass* pRTCBarType) {
    return pThis ? pThis->m_dockManager.PaneFromPoint(PointFrom(point), nSensitivity, bExactBar, pRTCBarType, FALSE, nullptr) : nullptr;
}
// Symbol: ?PaneFromPoint@CMDIFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CMDIFrameWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const CMDIFrameWndEx* pThis, unsigned long long point, int nSensitivity, unsigned long* pdwAlignment, CRuntimeClass* pRTCBarType) {
    if (!pThis || !pdwAlignment) return nullptr;
    return pThis->m_dockManager.PaneFromPoint(PointFrom(point), nSensitivity, *pdwAlignment, pRTCBarType, nullptr);
}
// Symbol: ?IsPointNearDockSite@CMDIFrameWndEx@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CMDIFrameWndEx__QEBAHVCPoint__AEAKAEAH_Z(
    const CMDIFrameWndEx* frame, CPoint point, DWORD* alignment, BOOL* outerEdge) {
    return impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(
        frame ? &frame->m_dockManager : nullptr, point, alignment, outerEdge);
}
// Symbol: ?DockPane@CMDIFrameWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect) {
    if (pThis) pThis->m_dockManager.DockPane(pBar, nDockBarID, lpRect);
}
// Symbol: ?DockPaneLeftOf@CMDIFrameWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CMDIFrameWndEx__QEAAHPEAVCPane__0_Z(
    CMDIFrameWndEx* pThis, CPane* pBarToDock, CPane* pBar) {
    return pThis && pThis->m_dockManager.DockPaneLeftOf(pBarToDock, pBar);
}
// Symbol: ?ShowPane@CMDIFrameWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_CMDIFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, int bShow, int bDelay, int bActivate) {
    if (pThis && pBar) pBar->ShowPane(bShow, bDelay, bActivate);
}
// Symbol: ?OnShowPanes@CMDIFrameWndEx@@UEAAHH@Z
extern "C" int MS_ABI impl__OnShowPanes_CMDIFrameWndEx__UEAAHH_Z(CMDIFrameWndEx* pThis, int bShow) {
    if (!pThis) return FALSE;
    const BOOL changed = pThis->m_dockManager.ShowPanes(bShow);
    pThis->AdjustDockingLayout(nullptr);
    return changed;
}
// Symbol: ?OnMoveMiniFrame@CMDIFrameWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CMDIFrameWndEx__UEAAHPEAVCWnd___Z(
    CMDIFrameWndEx* pThis, CWnd* pFrame) {
    return pThis && pThis->m_dockManager.OnMoveMiniFrame(pFrame);
}
namespace {
// Negotiates the space for the bars of an object that is edited in this frame.
COleFrameHook* InPlaceHook(const CMDIFrameWndEx& frame) {
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, frame.m_retailMiddle.m_pNotifyHook, sizeof(hook));
    return hook;
}
}

// Symbol: ?AdjustDockingLayout@CMDIFrameWndEx@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CMDIFrameWndEx__UEAAXPEAX_Z(
    CMDIFrameWndEx* pThis, void* pParam) {
    if (!pThis) return;
    pThis->m_dockManager.AdjustDockingLayout(static_cast<HDWP>(pParam));
    if (InPlaceHook(*pThis)) pThis->RecalcLayout(TRUE);    // the bars of the object move as well
}
// The client area moves to the place that the panes leave. It also places its tabs there
// and tells the program about it (OnSizeMDIClient). A client window that the program created
// without this class stays where it is.
// Symbol: ?AdjustClientArea@CMDIFrameWndEx@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustClientArea_CMDIFrameWndEx__UEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    auto* area = reinterpret_cast<CWnd*>(pThis->m_wndClientArea);
    const HWND window = area->m_hWnd;
    if (!::IsWindow(window)) return;
    CRect bounds = EnsureDockingState(&pThis->m_dockManager).clientAreaBounds;
    area->CalcWindowRect(bounds, 0);
    ::SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
}
// Symbol: ?RecalcLayout@CMDIFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CMDIFrameWndEx__UEAAXH_Z(CMDIFrameWndEx* pThis, int bNotify) {
    // The panes that are moved ask for the layout again.
    if (!pThis || pThis->m_retailTail.m_bInRecalcLayout) return;
    pThis->m_retailTail.m_bInRecalcLayout = TRUE;
    pThis->GetInPlaceActiveItem();    // a program that overrides it expects the call with each layout
    if (bNotify && InPlaceHook(*pThis)) impl__ActiveItemRecalcLayout_CMDIFrameWndEx__QEAAXXZ(pThis);
    else pThis->m_dockManager.RecalcLayout(bNotify);
    pThis->m_retailTail.m_bInRecalcLayout = FALSE;
}
// Symbol: ?ActiveItemRecalcLayout@CMDIFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__ActiveItemRecalcLayout_CMDIFrameWndEx__QEAAXXZ(
    CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    if (pThis->GetInPlaceActiveItem())
        if (auto* hook = InPlaceHook(*pThis)) hook->OnRecalcLayout();
    pThis->AdjustClientArea();
}
// Symbol: ?NegotiateBorderSpace@CMDIFrameWndEx@@UEAAHIPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__NegotiateBorderSpace_CMDIFrameWndEx__UEAAHIPEAUtagRECT___Z(
    CMDIFrameWndEx* pThis, unsigned int nBorderCmd, RECT* lpRectBorder) {
    if (!pThis) return TRUE;
    if (nBorderCmd == borderSet)
        return impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z(pThis, nBorderCmd, lpRectBorder);
    if (nBorderCmd != borderGet) return TRUE;
    if (!lpRectBorder) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    *lpRectBorder = EnsureDockingState(&pThis->m_dockManager).clientAreaBounds;
    return TRUE;
}
// Symbol: ?OnExitSizeMove@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnExitSizeMove_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    pThis->m_dockManager.FixupVirtualRects();
    pThis->RecalcLayout(TRUE);
}
// Symbol: ?OnPaneCheck@CMDIFrameWndEx@@IEAAHI@Z
extern "C" int MS_ABI impl__OnPaneCheck_CMDIFrameWndEx__IEAAHI_Z(CMDIFrameWndEx* pThis, unsigned int nID) {
    auto* pane = pThis ? pThis->m_dockManager.FindPaneByID(nID, TRUE) : nullptr;
    if (!pane) return FALSE;
    pane->ShowPane(!(pane->GetStyle() & WS_VISIBLE), FALSE, FALSE);
    return TRUE;
}
// Symbol: ?OnUpdatePaneMenu@CMDIFrameWndEx@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePaneMenu_CMDIFrameWndEx__IEAAXPEAVCCmdUI___Z(CMDIFrameWndEx* pThis, CCmdUI* ui) {
    if (pThis) pThis->OnUpdatePaneMenu(ui);
}

void CMDIFrameWndEx::OnUpdatePaneMenu(CCmdUI* ui) {
    if (!ui) return;
    if (auto* pane = m_dockManager.FindPaneByID(ui->m_nID, TRUE)) ui->SetCheck((pane->GetStyle() & WS_VISIBLE) != 0);
    else ui->ContinueRouting();
}

// ---- panes as documents ----------------------------------------------------

CMDIChildWndEx* CMDIFrameWndEx::ControlBarToTabbedDocument(CDockablePane* pane) {
    if (!pane || !pane->m_hWnd) return nullptr;
    if (auto* document = Document(::GetParent(pane->m_hWnd))) return document;
    const CString title = TextOf(pane->m_hWnd);
    auto* document = new CMDIChildWndEx;    // deletes itself with its window
    frameimpl::Title(document) = title;      // for the captions of a window without CDocument
    if (!document->Create(nullptr, title, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE | FWS_PREFIXTITLE,
            *static_cast<LPCRECT>(CFrameWnd::rectDefault), this)) return nullptr;
    document->AddTabbedPane(pane);
    impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(m_wndClientArea, FALSE);    // the tab shows the icon of the pane
    return document;
}

// Symbol: ?ControlBarToTabbedDocument@CMDIFrameWndEx@@UEAAPEAVCMDIChildWndEx@@PEAVCDockablePane@@@Z
extern "C" CMDIChildWndEx* MS_ABI impl__ControlBarToTabbedDocument_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEAVCDockablePane___Z(
    CMDIFrameWndEx* pThis, CDockablePane* pBar) {
    return pThis ? pThis->CMDIFrameWndEx::ControlBarToTabbedDocument(pBar) : nullptr;
}

namespace {
// The size that a docked pane had before it became a document.
std::optional<CSize> DockedSize(const CDockablePane& pane) {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    const auto state = g_paneCoreState_Mfccore.find(&pane);
    if (state == g_paneCoreState_Mfccore.end() || !state->second.floatRestore) return std::nullopt;
    return CRect(state->second.floatRestore->bounds).Size();
}
}

BOOL CMDIFrameWndEx::TabbedDocumentToControlBar(CMDIChildWndEx* document) {
    auto* pane = document ? document->GetTabbedPane() : nullptr;
    if (!pane) return FALSE;
    const auto size = DockedSize(*pane);
    if (!document->RestoreTabbedPane(TRUE)) return FALSE;
    if (size) ::SetWindowPos(pane->m_hWnd, nullptr, 0, 0, size->cx, size->cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    pane->ShowPane(TRUE, FALSE, FALSE);
    document->DestroyWindow();
    return TRUE;
}

// Symbol: ?TabbedDocumentToControlBar@CMDIFrameWndEx@@UEAAHPEAVCMDIChildWndEx@@@Z
extern "C" int MS_ABI impl__TabbedDocumentToControlBar_CMDIFrameWndEx__UEAAHPEAVCMDIChildWndEx___Z(
    CMDIFrameWndEx* pThis, CMDIChildWndEx* pMDIChildWnd) {
    return pThis && pThis->CMDIFrameWndEx::TabbedDocumentToControlBar(pMDIChildWnd);
}

BOOL CMDIFrameWndEx::CanConvertControlBarToMDIChild() { return m_bCanConvertControlBarToMDIChild; }

// ---- MDI client area and tabs ----------------------------------------------

void CMDIFrameWndEx::EnableMDITabs(BOOL enable, BOOL icons, CMFCBaseTabCtrl::Location location,
    BOOL closeButton, CMFCTabCtrl::Style style, BOOL customTooltips, BOOL activeCloseButton) {
    CMDITabInfo info;
    info.m_bTabIcons = icons;
    info.m_tabLocation = location;
    info.m_bTabCloseButton = closeButton;
    info.m_style = style;
    info.m_bTabCustomTooltips = customTooltips;
    info.m_bActiveTabCloseButton = activeCloseButton;
    impl__EnableMDITabs_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(m_wndClientArea, enable, &info);
}

// Symbol: ?EnableMDITabs@CMDIFrameWndEx@@QEAAXHHW4Location@CMFCBaseTabCtrl@@HW4Style@CMFCTabCtrl@@HH@Z
extern "C" void MS_ABI impl__EnableMDITabs_CMDIFrameWndEx__QEAAXHHW4Location_CMFCBaseTabCtrl__HW4Style_CMFCTabCtrl__HH_Z(
    CMDIFrameWndEx* pThis, int bEnable, int bTabIcons, int tabLocation,
    int bTabCloseButton, int tabStyle, int bTabCustomTooltips,
    int bActiveTabCloseButton) {
    if (pThis) pThis->EnableMDITabs(bEnable, bTabIcons, static_cast<CMFCBaseTabCtrl::Location>(tabLocation),
        bTabCloseButton, static_cast<CMFCTabCtrl::Style>(tabStyle), bTabCustomTooltips, bActiveTabCloseButton);
}

void CMDIFrameWndEx::EnableMDITabbedGroups(BOOL enable, const CMDITabInfo& params) {
    impl__EnableMDITabbedGroups_CMDIClientAreaWnd__QEAAXHAEBVCMDITabInfo___Z(m_wndClientArea, enable, &params);
}

// Symbol: ?EnableMDITabbedGroups@CMDIFrameWndEx@@QEAAXHAEBVCMDITabInfo@@@Z
extern "C" void MS_ABI impl__EnableMDITabbedGroups_CMDIFrameWndEx__QEAAXHAEBVCMDITabInfo___Z(
    CMDIFrameWndEx* pThis, int enable, const CMDITabInfo* params) {
    if (pThis && params) pThis->EnableMDITabbedGroups(enable, *params);
}

BOOL CMDIFrameWndEx::AreMDITabs(int* type) const {
    const int mode = mdi::TabMode(mdi::ExistingClientArea(this));
    if (type) *type = mode;
    return mode != 0;
}

BOOL CMDIFrameWndEx::IsMDITabbedGroup() const {
    constexpr int groups = 2;
    int type = 0;
    return AreMDITabs(&type) && type == groups;
}

CMFCTabCtrl& CMDIFrameWndEx::GetMDITabs() { return mdi::Tabs(m_wndClientArea); }
const CObList& CMDIFrameWndEx::GetMDITabGroups() const { return mdi::Groups(mdi::ExistingClientArea(this)); }

void CMDIFrameWndEx::MDITabNewGroup(BOOL vertical) {
    if (IsMDITabbedGroup()) impl__MDITabNewGroup_CMDIClientAreaWnd__QEAAXH_Z(m_wndClientArea, vertical);
}

void CMDIFrameWndEx::MDITabMoveToNextGroup(BOOL next) {
    if (IsMDITabbedGroup()) impl__MDITabMoveToNextGroup_CMDIClientAreaWnd__QEAAXH_Z(m_wndClientArea, next);
}

// Programs show a menu here. FALSE lets the tabs treat the click themselves.
// Symbol: ?OnShowMDITabContextMenu@CMDIFrameWndEx@@UEAAHVCPoint@@KH@Z
extern "C" int MS_ABI impl__OnShowMDITabContextMenu_CMDIFrameWndEx__UEAAHVCPoint__KH_Z(
    CMDIFrameWndEx*, long long, unsigned long, int) {
    return FALSE;
}

BOOL CMDIFrameWndEx::LoadMDIState(const wchar_t* profile) {
    return ::IsWindow(m_hWndMDIClient) &&
        impl__LoadState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(m_wndClientArea, profile, static_cast<UINT>(m_nFrameID));
}

// Symbol: ?LoadMDIState@CMDIFrameWndEx@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z(
    CMDIFrameWndEx* pThis, const wchar_t* profile) {
    return pThis && pThis->CMDIFrameWndEx::LoadMDIState(profile);
}

BOOL CMDIFrameWndEx::SaveMDIState(const wchar_t* profile) {
    return ::IsWindow(m_hWndMDIClient) &&
        impl__SaveState_CMDIClientAreaWnd__QEAAHPEB_WI_Z(m_wndClientArea, profile, static_cast<UINT>(m_nFrameID));
}

// Symbol: ?SaveMDIState@CMDIFrameWndEx@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__SaveMDIState_CMDIFrameWndEx__UEAAHPEB_W_Z(
    CMDIFrameWndEx* pThis, const wchar_t* profile) {
    return pThis && pThis->CMDIFrameWndEx::SaveMDIState(profile);
}

// LoadMDIState asks for a window for each stored document. CreateDocumentWindow is for the program,
// CreateNewWindow adds another window for a document that has one.
CMDIChildWndEx* CMDIFrameWndEx::CreateDocumentWindow(const wchar_t*, CObject*) {
    return nullptr;
}

// Symbol: ?CreateDocumentWindow@CMDIFrameWndEx@@UEAAPEAVCMDIChildWndEx@@PEB_WPEAVCObject@@@Z
extern "C" CMDIChildWndEx* MS_ABI impl__CreateDocumentWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z(
    CMDIFrameWndEx* pThis, const wchar_t* name, CObject* state) {
    return pThis ? pThis->CMDIFrameWndEx::CreateDocumentWindow(name, state) : nullptr;
}

CMDIChildWndEx* CMDIFrameWndEx::CreateNewWindow(const wchar_t* name, CObject*) {
    if (!AreMDITabs()) {
        auto* app = AfxGetApp();
        return app && name && *name && app->OpenDocumentFile(name, TRUE) ? As<CMDIChildWndEx>(MDIGetActive()) : nullptr;
    }
    // With tabs it is a window for the active document.
    CWnd* previous = MDIGetActive();
    if (!previous || !static_cast<CFrameWnd*>(previous)->GetActiveDocument()) return nullptr;
    impl__OnWindowNew_CMDIFrameWndEx__IEAAXXZ(this);
    CWnd* created = MDIGetActive();
    return created != previous ? As<CMDIChildWndEx>(created) : nullptr;
}

// Symbol: ?CreateNewWindow@CMDIFrameWndEx@@UEAAPEAVCMDIChildWndEx@@PEB_WPEAVCObject@@@Z
extern "C" CMDIChildWndEx* MS_ABI impl__CreateNewWindow_CMDIFrameWndEx__UEAAPEAVCMDIChildWndEx__PEB_WPEAVCObject___Z(
    CMDIFrameWndEx* pThis, const wchar_t* name, CObject* state) {
    return pThis ? pThis->CMDIFrameWndEx::CreateNewWindow(name, state) : nullptr;
}
// Symbol: ?OnWindowNew@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnWindowNew_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (pThis) impl__OnWindowNew_CMDIFrameWnd__IEAAXXZ(pThis);
}

// ---- windows dialog --------------------------------------------------------

// Symbol: ?EnableWindowsDialog@CMDIFrameWndEx@@QEAAXIPEB_WHH@Z
extern "C" void MS_ABI impl__EnableWindowsDialog_CMDIFrameWndEx__QEAAXIPEB_WHH_Z(
    CMDIFrameWndEx* frame, UINT id, const wchar_t* text, int always, int help) {
    if (!text || !id) impl__AfxThrowInvalidArgException__YAXXZ();
    if (!frame) return;
    frame->m_strWindowsDlgMenuText = text;
    frame->m_uiWindowsDlgMenuId = id;
    frame->m_bShowWindowsDlgAlways = always;
    frame->m_bShowWindowsDlgHelpButton = help;
}
// Symbol: ?EnableWindowsDialog@CMDIFrameWndEx@@QEAAXIIHH@Z
extern "C" void MS_ABI impl__EnableWindowsDialog_CMDIFrameWndEx__QEAAXIIHH_Z(
    CMDIFrameWndEx* frame, UINT id, UINT textId, int always, int help) {
    CString text;
    if (!text.LoadStringW(textId)) impl__AfxThrowInvalidArgException__YAXXZ();
    impl__EnableWindowsDialog_CMDIFrameWndEx__QEAAXIPEB_WHH_Z(frame, id, text, always, help);
}
// Symbol: ?ShowWindowsDialog@CMDIFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__ShowWindowsDialog_CMDIFrameWndEx__QEAAXXZ(CMDIFrameWndEx* pThis) {
    if (pThis) OpenMfcShowWindowsDialog(pThis, pThis->m_bShowWindowsDlgHelpButton);
}

// ---- menus and toolbars ----------------------------------------------------

namespace {
bool HasMoreWindowsItem(HMENU menu) {
    return ::GetMenuState(menu, moreWindowsCommand, MF_BYCOMMAND) != UINT(-1);
}

bool HasVisibleRibbon(const CMDIFrameWndEx& frame) {
    const auto* ribbon = frameimpl::GetRibbon(frame.m_frameImpl);
    return ribbon && (ribbon->GetStyle() & WS_VISIBLE);
}

bool IsEditingInPlace(CMDIFrameWndEx& frame) {
    auto* item = frame.GetInPlaceActiveItem();
    return item && impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(item);
}

// The item is added to the menu with the commands for windows, always or when that menu
// cannot list all documents.
void AddWindowsDialogItem(CMDIFrameWndEx& frame, CMFCPopupMenu& popup) {
    if (!frame.m_uiWindowsDlgMenuId || !frame.m_hmenuWindow ||
        !(frame.m_bShowWindowsDlgAlways || HasMoreWindowsItem(frame.m_hmenuWindow))) return;
    bool isWindowMenu = false;
    for (int i = 0; i < popup.GetMenuItemCount() && !isWindowMenu; ++i) {
        const auto* item = popup.GetMenuItem(i);
        isWindowMenu = item && item->m_nID >= firstWindowCommand && item->m_nID <= lastWindowCommand;
    }
    if (isWindowMenu)
        popup.InsertItem(CMFCToolBarMenuButton(frame.m_uiWindowsDlgMenuId, nullptr, -1, frame.m_strWindowsDlgMenuText));
}
}

// Symbol: ?ShowPopupMenu@CMDIFrameWndEx@@IEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__ShowPopupMenu_CMDIFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(CMDIFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    if (!pThis) return FALSE;
    if (pMenuPopup && !impl__m_bCustomizeMode_CMFCToolBar__1HA) AddWindowsDialogItem(*pThis, *pMenuPopup);
    return impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(pThis->m_frameImpl, pMenuPopup, pThis) &&
        pThis->OnShowPopupMenu(pMenuPopup);
}
// Symbol: ?OnShowPopupMenu@CMDIFrameWndEx@@UEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__OnShowPopupMenu_CMDIFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z(
    CMDIFrameWndEx*, CMFCPopupMenu*) {
    return TRUE;
}
// Symbol: ?OnClosePopupMenu@CMDIFrameWndEx@@UEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__OnClosePopupMenu_CMDIFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z(
    CMDIFrameWndEx* pThis, CMFCPopupMenu*) {
    if (pThis) impl__OnClosePopupMenu_CDockingManager__QEAAXXZ(&pThis->m_dockManager);
}
// Symbol: ?OnDrawMenuImage@CMDIFrameWndEx@@UEAAHPEAVCDC@@PEBVCMFCToolBarMenuButton@@AEBVCRect@@@Z
extern "C" int MS_ABI impl__OnDrawMenuImage_CMDIFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CMDIFrameWndEx* pThis, CDC* pDC, const CMFCToolBarMenuButton* pButton,
    const CRect& rectImage) {
    auto* ribbon = pThis ? frameimpl::GetRibbon(pThis->m_frameImpl) : nullptr;
    return ribbon && impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
        ribbon, pDC, pButton, rectImage);
}

BOOL CMDIFrameWndEx::OnShowCustomizePane(CMFCPopupMenu* menu, UINT toolbar) {
    impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(m_frameImpl, menu, toolbar);
    return TRUE;
}

// Symbol: ?OnSetMenu@CMDIFrameWndEx@@MEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__OnSetMenu_CMDIFrameWndEx__MEAAHPEAUHMENU_____Z(CMDIFrameWndEx* pThis, HMENU hMenu) {
    // The menu of an object that is edited in place belongs to the frame window itself.
    if (!pThis || IsEditingInPlace(*pThis)) return FALSE;
    return frameimpl::SetMenu(pThis->m_frameImpl, hMenu, true) || HasVisibleRibbon(*pThis);
}
// Symbol: ?OnUpdateFrameMenu@CMDIFrameWndEx@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CMDIFrameWndEx__UEAAXPEAUHMENU_____Z(CMDIFrameWndEx* pThis, HMENU hMenuAlt) {
    if (pThis) pThis->CMDIFrameWndEx::OnUpdateFrameMenu(hMenuAlt);
}

namespace {
// The menu bar and the ribbon show the buttons of a maximized document.
void ShowDocumentButtons(CMDIFrameWndEx& frame) {
    BOOL maximized = FALSE;
    CWnd* document = frame.MDIGetActive(&maximized);
    if (auto* bar = frameimpl::GetMenuBar(frame.m_frameImpl))
        impl__SetMaximizeMode_CMFCMenuBar__QEAAXHPEAVCWnd__H_Z(bar, maximized, document, TRUE);
    if (auto* ribbon = frameimpl::GetRibbon(frame.m_frameImpl)) {
        impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(ribbon, document);
        impl__SetMaximizeMode_CMFCRibbonBar__QEAAXHPEAVCWnd___Z(ribbon, maximized, document);
    }
}
}

void CMDIFrameWndEx::OnUpdateFrameMenu(HMENU hMenuAlt) {
    impl__OnUpdateFrameMenu_CMDIFrameWnd__UEAAXPEAUHMENU_____Z(this, hMenuAlt);
    if (frameimpl::HasVisibleMenuBar(m_frameImpl) || HasVisibleRibbon(*this))
        SetMenu(IsEditingInPlace(*this) ? CMenu::FromHandle(hMenuAlt) : nullptr);

    ShowDocumentButtons(*this);
}

// Symbol: ?GetWindowMenuPopup@CMDIFrameWndEx@@MEAAPEAUHMENU__@@PEAU2@@Z
extern "C" void* MS_ABI impl__GetWindowMenuPopup_CMDIFrameWndEx__MEAAPEAUHMENU____PEAU2__Z(
    CMDIFrameWndEx* pThis, void* hMenuBar) {
    if (!pThis) return nullptr;
    const HMENU windows = impl__GetWindowMenuPopup_CMDIFrameWnd__UEAAPEAUHMENU____PEAU2__Z(pThis, static_cast<HMENU>(hMenuBar));
    pThis->m_hmenuWindow = windows;
    return windows;
}
// Symbol: ?OnMenuChar@CMDIFrameWndEx@@IEAA_JIIPEAVCMenu@@@Z
extern "C" __int64 MS_ABI impl__OnMenuChar_CMDIFrameWndEx__IEAA_JIIPEAVCMenu___Z(
    CMDIFrameWndEx* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu) {
    if (!pThis) return 0;
    if (impl__OnMenuChar_CFrameImpl__IEAAHI_Z(pThis->m_frameImpl, nChar)) return MAKELRESULT(0, MNC_EXECUTE);
    return impl__OnMenuChar_CMDIFrameWnd__IEAA_JIIPEAVCMenu___Z(pThis, nChar, nFlags, pMenu);
}
// The empty space behind the documents offers the menu of the panes.
// Symbol: ?OnContextMenu@CMDIFrameWndEx@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CMDIFrameWndEx__IEAAXPEAVCWnd__VCPoint___Z(
    CMDIFrameWndEx* pThis, CWnd* pWnd, unsigned long long point) {
    if (!pThis) return;
    if (pWnd && pWnd->m_hWnd && pWnd->m_hWnd == pThis->m_hWndMDIClient)
        impl__OnPaneContextMenu_CDockingManager__QEAAXVCPoint___Z(&pThis->m_dockManager, PointFrom(point));
    else
        impl__Default_CWnd__IEAA_JXZ(pThis);
}
// TRUE lets the toolbar go on and show the menu of the panes.
// Symbol: ?OnToolbarContextMenu@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarContextMenu_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx*, unsigned __int64, __int64) {
    return TRUE;
}
// Symbol: ?OnToolbarCreateNew@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarCreateNew_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64, __int64 lParam) {
    return pThis ? reinterpret_cast<__int64>(impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(
        pThis->m_frameImpl, reinterpret_cast<const wchar_t*>(lParam))) : 0;
}
// Symbol: ?OnToolbarDelete@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarDelete_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64, __int64 lParam) {
    return pThis ? impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(pThis->m_frameImpl, reinterpret_cast<void*>(lParam)) : 0;
}

// ---- commands and input ----------------------------------------------------

// Symbol: ?OnCmdMsg@CMDIFrameWndEx@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CMDIFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CMDIFrameWndEx* pThis, unsigned int nID, int nCode, void* pExtra,
    AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (!pThis) return FALSE;
    return impl__OnCmdMsg_CMDIFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(pThis, nID, nCode, pExtra, pHandlerInfo) ||
        impl__ProcessPaneContextMenuCommand_CDockingManager__QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
            &pThis->m_dockManager, nID, nCode, pExtra, pHandlerInfo);
}
// Symbol: ?OnCommand@CMDIFrameWndEx@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMDIFrameWndEx__MEAAH_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return FALSE;
    if (HIWORD(wParam) == 1) {    // an accelerator
        const UINT id = LOWORD(wParam);
        impl__AddCommandUsage_CMFCToolBar__SAXI_Z(id);
        if (impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(pThis->m_frameImpl, VK_ESCAPE, nullptr)) return TRUE;
        auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
        if (tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, id)) return TRUE;
    }
    return !impl__m_bCustomizeMode_CMFCToolBar__1HA && impl__OnCommand_CMDIFrameWnd__MEAAH_K_J_Z(pThis, wParam, lParam);
}
// Symbol: ?PreTranslateMessage@CMDIFrameWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMDIFrameWndEx__UEAAHPEAUtagMSG___Z(CMDIFrameWndEx* pThis, MSG* pMsg) {
    if (!pThis || !pMsg) return FALSE;
    return frameimpl::HandleFrameInput(pThis->m_frameImpl, *pMsg) ||
        impl__PreTranslateMessage_CMDIFrameWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}
// Symbol: ?OnIdleUpdateCmdUI@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    impl__OnIdleUpdateCmdUI_CMDIFrameWnd__IEAAXXZ(pThis);
    impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(&pThis->m_dockManager, messageIdleUpdate, wParam, lParam);
    return 0;
}

// The first press of F1 or Shift+F1 enters the help mode, and the help for no
// particular topic asks for it again.
// Symbol: ?OnContextHelp@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnContextHelp_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    pThis->m_bContextHelp = TRUE;
    if (!pThis->m_retailMiddle.m_bHelpMode && impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(pThis))
        impl__SetHelpMode_CMFCToolBar__SAXH_Z(TRUE);
    impl__OnContextHelp_CFrameWnd__QEAAXXZ(pThis);
    if (!pThis->m_retailMiddle.m_bHelpMode) impl__SetHelpMode_CMFCToolBar__SAXH_Z(FALSE);
    pThis->m_bContextHelp = FALSE;
}
// Symbol: ?HtmlHelpW@CMDIFrameWndEx@@MEAAX_KI@Z
extern "C" void MS_ABI impl__HtmlHelpW_CMDIFrameWndEx__MEAAX_KI_Z(
    CMDIFrameWndEx* pThis, unsigned __int64 dwData, unsigned int nCmd) {
    if (!pThis) return;
    if (!dwData && pThis->m_bContextHelp) impl__OnContextHelp_CMDIFrameWndEx__IEAAXXZ(pThis);
    else impl__HtmlHelpW_CWnd__UEAAX_KI_Z(pThis, dwData, nCmd);
}
// Symbol: ?WinHelpW@CMDIFrameWndEx@@UEAAX_KI@Z
extern "C" void MS_ABI impl__WinHelpW_CMDIFrameWndEx__UEAAX_KI_Z(CMDIFrameWndEx* pThis, unsigned __int64 dwData, unsigned int nCmd) {
    if (!pThis) return;
    if (!dwData && pThis->m_bContextHelp) impl__OnContextHelp_CMDIFrameWndEx__IEAAXXZ(pThis);
    else impl__WinHelpW_CWnd__UEAAX_KI_Z(pThis, dwData, nCmd);
}

// ---- embedded objects and print preview ------------------------------------

// Symbol: ?GetInPlaceActiveItem@CMDIFrameWndEx@@MEAAPEAVCOleClientItem@@XZ
extern "C" void* MS_ABI impl__GetInPlaceActiveItem_CMDIFrameWndEx__MEAAPEAVCOleClientItem__XZ(
    CMDIFrameWndEx* pThis) {
    auto* active = pThis ? pThis->GetActiveFrame() : nullptr;
    auto* view = active ? active->GetActiveView() : nullptr;
    auto* document = view ? view->GetDocument() : nullptr;
    if (!document || !document->IsKindOf(RUNTIME_CLASS(COleDocument))) return nullptr;
    return static_cast<COleDocument*>(document)->GetInPlaceActiveItem(view);
}

// Symbol: ?OnSetPreviewMode@CMDIFrameWndEx@@UEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__OnSetPreviewMode_CMDIFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z(
    CMDIFrameWndEx* pThis, int bPreview, CPrintPreviewState* pState) {
    if (pThis) pThis->CMDIFrameWndEx::OnSetPreviewMode(bPreview, pState);
}

void CMDIFrameWndEx::OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) {
    mdi::SetTabsVisible(m_wndClientArea, !bPreview);
    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(&m_dockManager, bPreview, pState);
    // The docking manager takes care of the bars, the state keeps those of the caller.
    const DWORD bars = pState ? pState->dwStates : 0;
    CFrameWnd::OnSetPreviewMode(bPreview, pState);
    if (pState) pState->dwStates = bars;
    AdjustDockingLayout(nullptr);
    RecalcLayout(TRUE);
    const auto* ribbon = frameimpl::GetRibbon(m_frameImpl);
    if (ribbon && ribbon->m_bReplaceFrameCaption) ::PostMessageW(m_hWnd, impl__AFX_WM_POSTSETPREVIEWFRAME__3IA, bPreview, 0);
}

// Symbol: ?OnPostPreviewFrame@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPostPreviewFrame_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx*, unsigned __int64, __int64) {
    return 0;
}

// ---- activation, size and appearance ---------------------------------------

// Symbol: ?OnActivate@CMDIFrameWndEx@@IEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_CMDIFrameWndEx__IEAAXIPEAVCWnd__H_Z(
    CMDIFrameWndEx* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized) {
    if (!pThis) return;
    impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(pThis, nState, pWndOther, bMinimized);
    if (nState == WA_CLICKACTIVE) ::UpdateWindow(pThis->m_hWnd);
    if (nState == WA_INACTIVE && !impl__m_bCustomizeMode_CMFCToolBar__1HA)
        impl__DeactivateMenu_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
}
// Symbol: ?OnActivateApp@CMDIFrameWndEx@@IEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CMDIFrameWndEx__IEAAXHK_Z(
    CMDIFrameWndEx* pThis, int bActive, unsigned long) {
    if (!pThis) return;
    pThis->m_dockManager.OnActivateFrame(bActive);
    impl__OnActivateApp_CFrameImpl__IEAAXH_Z(pThis->m_frameImpl, bActive);
}
// Symbol: ?OnSize@CMDIFrameWndEx@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMDIFrameWndEx__IEAAXIHH_Z(CMDIFrameWndEx* pThis, unsigned int nType, int cx, int cy) {
    if (!pThis) return;
    pThis->m_bIsMinimized = nType == SIZE_MINIMIZED;
    if (pThis->m_bClosing) {
        impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
        return;
    }
    const bool ownCaption = frameimpl::HasOwnerDrawnCaption(pThis->m_frameImpl);
    if (ownCaption) {
        CRect bounds;
        ::GetWindowRect(pThis->m_hWnd, bounds);
        CMFCVisualManager::GetInstance()->OnSetWindowRegion(pThis, bounds.Size());
    }
    const bool wasMaximized = pThis->m_bWasMaximized != FALSE;
    if (nType != SIZE_MINIMIZED) {
        // A frame that is maximized or restored lays out its panes as a whole.
        if (nType == SIZE_MAXIMIZED || (wasMaximized && nType == SIZE_RESTORED)) {
            pThis->RecalcLayout(TRUE);
        } else if (!wasMaximized) {
            pThis->AdjustDockingLayout(nullptr);
            pThis->RecalcLayout(TRUE);
        }
        impl__OnSize_CMDIFrameWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
    }
    pThis->m_bWasMaximized = nType == SIZE_MAXIMIZED;
    if (ownCaption) impl__UpdateCaption_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
}
// Symbol: ?OnGetMinMaxInfo@CMDIFrameWndEx@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMDIFrameWndEx__IEAAXPEAUtagMINMAXINFO___Z(
    CMDIFrameWndEx* pThis, MINMAXINFO* lpMMI) {
    if (!pThis || !lpMMI) return;
    if (frameimpl::IsFullScreen(pThis->m_frameImpl)) {
        frameimpl::ApplyFullScreenBounds(pThis->m_frameImpl, lpMMI);
        return;
    }
    impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(pThis->m_frameImpl, lpMMI);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnWindowPosChanged@CMDIFrameWndEx@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CMDIFrameWndEx__IEAAXPEAUtagWINDOWPOS___Z(CMDIFrameWndEx* pThis, WINDOWPOS* lpwp) {
    if (!pThis) return;
    if (lpwp && (lpwp->flags & SWP_FRAMECHANGED)) {
        // Windows also draws the frame anew when a document is maximized or restored.
        if (pThis->m_hWndMDIClient) ShowDocumentButtons(*pThis);
        impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(pThis->m_frameImpl, lpwp);
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnChangeVisualManager@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64, __int64) {
    if (pThis) impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(pThis->m_frameImpl);
    return 0;
}
// Symbol: ?OnCompositionChanged@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnCompositionChanged_CMDIFrameWndEx__IEAAXXZ(
    CMDIFrameWndEx* pThis) {
    if (pThis) impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
}
// Symbol: ?OnSysColorChange@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (!pThis) return;
    impl__OnSysColorChange_CWnd__IEAAXXZ(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(pThis->m_frameImpl);
    ::SetWindowRgn(pThis->m_hWnd, nullptr, TRUE);
}
// Symbol: ?OnPowerBroadcast@CMDIFrameWndEx@@IEAAII_J@Z
extern "C" unsigned int MS_ABI impl__OnPowerBroadcast_CMDIFrameWndEx__IEAAII_J_Z(
    CMDIFrameWndEx* pThis, unsigned int nPowerEvent, __int64) {
    if (!pThis) return 0;
    const auto result = static_cast<UINT>(impl__Default_CWnd__IEAA_JXZ(pThis));
    if (nPowerEvent == PBT_APMRESUMESUSPEND) impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    return result;
}
// Symbol: ?OnSetText@CMDIFrameWndEx@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CMDIFrameWndEx__IEAAHPEB_W_Z(CMDIFrameWndEx* pThis, const wchar_t* lpszText) {
    if (!pThis) return FALSE;
    const auto result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(pThis->m_frameImpl, lpszText);
    return result;
}

// The caption drawn by the visual manager

// Symbol: ?OnNcPaint@CMDIFrameWndEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMDIFrameWndEx__IEAAXXZ(CMDIFrameWndEx* pThis) {
    if (pThis && !impl__OnNcPaint_CFrameImpl__IEAAHXZ(pThis->m_frameImpl)) impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnNcActivate@CMDIFrameWndEx@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CMDIFrameWndEx__IEAAHH_Z(
    CMDIFrameWndEx* pThis, int bActive) {
    if (!pThis || impl__OnNcActivate_CFrameImpl__IEAAHH_Z(pThis->m_frameImpl, bActive)) return TRUE;
    return impl__OnNcActivate_CFrameWnd__IEAAHH_Z(pThis, bActive);
}
// Symbol: ?OnNcCalcSize@CMDIFrameWndEx@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMDIFrameWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMDIFrameWndEx* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (pThis && !impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(pThis->m_frameImpl, bCalcValidRects, lpncsp))
        impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnNcHitTest@CMDIFrameWndEx@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMDIFrameWndEx__IEAA_JVCPoint___Z(
    CMDIFrameWndEx* pThis, unsigned long long point) {
    if (!pThis) return HTNOWHERE;
    const UINT hit = impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(pThis->m_frameImpl, Pack(point));
    return hit != HTNOWHERE ? hit : impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnNcMouseMove@CMDIFrameWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z(
    CMDIFrameWndEx* pThis, unsigned int nHitTest, unsigned long long point) {
    if (!pThis) return;
    impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(pThis->m_frameImpl, nHitTest, Pack(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnMouseMove@CMDIFrameWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMDIFrameWndEx__IEAAXIVCPoint___Z(
    CMDIFrameWndEx* pThis, unsigned int, unsigned long long point) {
    if (!pThis) return;
    impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, Pack(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnLButtonDown@CMDIFrameWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMDIFrameWndEx__IEAAXIVCPoint___Z(
    CMDIFrameWndEx* pThis, unsigned int, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, Pack(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnLButtonUp@CMDIFrameWndEx@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMDIFrameWndEx__IEAAXIVCPoint___Z(
    CMDIFrameWndEx* pThis, unsigned int, unsigned long long point) {
    if (!pThis) return;
    impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, Pack(point));
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// ---- taskbar ---------------------------------------------------------------

// Symbol: ?GetRegisteredWithTaskBarMDIChildCount@CMDIFrameWndEx@@QEAAHXZ
extern "C" int MS_ABI impl__GetRegisteredWithTaskBarMDIChildCount_CMDIFrameWndEx__QEAAHXZ(
    CMDIFrameWndEx* pThis) {
    int count = 0;
    if (!pThis) return 0;
    for (HWND window : Documents(*pThis)) {
        auto* document = Document(window);
        if (document && impl__IsRegisteredWithTaskbarTabs_CMDIChildWndEx__QEAAHXZ(document)) ++count;
    }
    return count;
}
// Symbol: ?RegisterAllMDIChildrenWithTaskbar@CMDIFrameWndEx@@QEAAXH@Z
extern "C" void MS_ABI impl__RegisterAllMDIChildrenWithTaskbar_CMDIFrameWndEx__QEAAXH_Z(CMDIFrameWndEx* pThis, int bRegister) {
    if (!pThis) return;
    for (HWND window : Documents(*pThis)) {
        auto* document = Document(window);
        if (!document) continue;
        if (bRegister) document->RegisterTaskbarTab(nullptr);
        else impl__UnregisterTaskbarTab_CMDIChildWndEx__QEAAXH_Z(document, TRUE);
    }
}
// Symbol: ?OnAfterTaskbarActivate@CMDIFrameWndEx@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnAfterTaskbarActivate_CMDIFrameWndEx__IEAA_J_K_J_Z(
    CMDIFrameWndEx* pThis, unsigned __int64, __int64) {
    if (!pThis) return 0;
    pThis->AdjustDockingLayout(nullptr);
    pThis->RecalcLayout(TRUE);
    ::SetWindowPos(pThis->m_hWnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    return 0;
}
// The tabs ask the panes behind them for their icons.
// Symbol: ?UpdateMDITabbedBarsIcons@CMDIFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateMDITabbedBarsIcons_CMDIFrameWndEx__QEAAXXZ(CMDIFrameWndEx* pThis) {
    if (pThis) impl__UpdateTabs_CMDIClientAreaWnd__QEAAXH_Z(pThis->m_wndClientArea, FALSE);
}
