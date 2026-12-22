// CFrameWndEx — OpenMFC implementation.
// Sources: cbarcore.cpp, global_core-frames-1_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MfccoreSupport.h"

#include "detail/FrameImplSupport.h"
#include "detail/CMFCCaptionBarSupport.h"

#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// ---- sibling impl_ exports (defined in other phase4/src/*.cpp) ----
// CDockingManager (mfccore.cpp / thunks.cpp)
extern "C" void MS_ABI impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CDockingManager* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect);
extern "C" int MS_ABI impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(
    CDockingManager* pThis, CPane* pBarToDock, CPane* pBar);
extern "C" int MS_ABI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager* pThis, CBasePane* pPane, CBasePane* pTarget, int nInsertAfter);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int bCanFloat, int bSelect, int bSkipLayout);
extern "C" CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
    CDockingManager* pThis, unsigned int nID, int bSearchMiniFrames);
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
    CDockingManager* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout,
    int bAutoHide, CBasePane* pBarReplacement);
extern "C" void MS_ABI impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z(
    CDockingManager* pThis, void* pParam);
extern "C" void MS_ABI impl__FixupVirtualRects_CDockingManager__UEAAXXZ(CDockingManager* pThis);
// CFrameWnd (frame_font_exports.cpp / thunks.cpp)
extern "C" int MS_ABI impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CFrameWnd* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
extern "C" int MS_ABI impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(
    CFrameWnd* pThis, WPARAM wParam, LPARAM lParam);
extern "C" void MS_ABI impl__OnContextHelp_CFrameWnd__QEAAXXZ(CFrameWnd* pThis);
extern "C" int MS_ABI impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    CFrameWnd* pThis, CREATESTRUCTW* pCreateStruct);
extern "C" void MS_ABI impl__OnDestroy_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" void MS_ABI impl__OnClose_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" void MS_ABI impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(
    CFrameWnd* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized);
extern "C" void* MS_ABI impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ(CFrameWnd* pThis);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ();
extern "C" CDocument* MS_ABI impl__GetDocument_CView__UEBAPEAVCDocument__XZ(const CView* pThis);
extern "C" void* MS_ABI impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z(
    COleDocument* pThis, CWnd* pWnd);
// CWnd (global_core-windows_impl.cpp)
extern "C" void MS_ABI impl__HtmlHelpW_CWnd__UEAAX_KI_Z(
    CWnd* pThis, unsigned long long data, unsigned int command);
extern "C" void MS_ABI impl__WinHelpW_CWnd__UEAAX_KI_Z(
    CWnd* pThis, unsigned long long data, unsigned int command);
// CWnd (core/window/Thunks.cpp, core/window/CWnd.cpp)
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(
    CWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam);
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);
extern "C" void MS_ABI impl__OnSysColorChange_CWnd__IEAAXXZ(CWnd* pThis);
// CFrameWnd (core/frame/Thunks.cpp, core/frame/CFrameWnd.cpp)
extern "C" int MS_ABI impl__OnNcActivate_CFrameWnd__IEAAHH_Z(CFrameWnd* pThis, int bActive);
extern "C" __int64 MS_ABI impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z(
    CFrameWnd* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu);
extern "C" void MS_ABI impl__OnSize_CFrameWnd__IEAAXIHH_Z(
    CFrameWnd* pThis, unsigned int nType, int cx, int cy);
extern "C" void MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CFrameWnd__UEAAXPEAUHMENU_____Z(
    CFrameWnd* pThis, HMENU hMenuAlt);
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bAddToTitle);
extern "C" int MS_ABI impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z(
    CFrameWnd* pThis, unsigned int nBorderCmd, RECT* lpRectBorder);
extern "C" void MS_ABI impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(
    CDockingManager*, int, CPrintPreviewState*);
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWnd* pThis, CREATESTRUCTW& cs);
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(
    CFrameWnd* pThis, MSG* pMsg);
// CDockingManager (featurepack/docking/CDockingManager.cpp)
extern "C" void MS_ABI impl__OnActivateFrame_CDockingManager__UEAAXH_Z(
    CDockingManager* pThis, int bActivate);
extern "C" int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(
    CDockingManager* pThis, CWnd* pFrame);
extern "C" int MS_ABI impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
    CDockingManager* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
// CBasePane (featurepack/docking/CBasePane.cpp)
extern "C" void MS_ABI impl__ShowPane_CBasePane__UEAAXHHH_Z(
    CBasePane* pThis, int bShow, int bDelay, int bActivate);
extern "C" int MS_ABI impl__ShowPanes_CDockingManager__UEAAHH_Z(
    CDockingManager* pThis, int bShow);

// CFrameImpl exports (core/frame/CFrameImpl.cpp). The definitions were checked
// before use; CFrameImpl's fields are side-table-backed, so this stable token
// need not point at a native CFrameImpl byte layout.
extern "C" void* MS_ABI impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(
    void* pThis, CFrameWnd* pFrame);
extern "C" void MS_ABI impl___1CFrameImpl__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(
    void* pThis, const wchar_t* lpszName);
extern "C" int MS_ABI impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(
    void* pThis, void* pToolBar);
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(
    void* pThis, void* pPopupMenu, CFrameWnd* pFrame);
extern "C" void MS_ABI impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(void* pThis);
extern "C" void MS_ABI openmfc_CFrameImpl_SetDockManager(
    void* pFrameImpl, CDockingManager* pDockManager);

// ---- forward declarations for thunks defined later in THIS file ----
extern "C" void MS_ABI impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(
    CFrameWndEx* pThis, void* pParam);
extern "C" void MS_ABI impl__AdjustClientArea_CFrameWndEx__MEAAXXZ(CFrameWndEx* pThis);
extern "C" void MS_ABI impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(CFrameWndEx* pThis, int bNotify);
extern "C" int MS_ABI impl__OnSetMenu_CFrameWndEx__IEAAHPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenu);

// EVERY RVA IN THIS FILE IS AN mfc140u.dll RVA -- the image this project
// clones -- resolved through the symbol->ordinal->RVA join described in the
// header of phase4/src/core/ole/COleControl.cpp.  (mfc140.dll, the ANSI twin,
// has the same bodies at different addresses; for the functions that live in
// the CFrameWndEx region its RVAs ran exactly 0x1d0 BELOW the mfc140u ones in
// every case compared here (that offset is a local observation, not a rule --
// the DLL-wide folded bodies such as 0x27d0 do not follow it).  A wave that
// disassembled
// mfc140 rewrote a dozen citations here and declared the original mfc140u
// addresses "wrong"; they were not, and they have been restored.)
//
// The CFrameWndEx vtable was read out of retail mfc140u .rdata at 0x2e9708;
// the byte offsets quoted below refer to it:
//   +0x248 CWnd::DefWindowProcW  +0x300 RecalcLayout(BOOL)
//   +0x390 AdjustDockingLayout   +0x3a0 AdjustClientArea
//   +0x3a8 GetInPlaceActiveItem  +0x3b0 OnShowPopupMenu  +0x3f0 OnShowPanes
// The CDockingManager vtable is at 0x2e6120:
//   +0x28/+0x30 PaneFromPoint  +0x58 FindPaneByID  +0x70 FixupVirtualRects
//   +0x78 RecalcLayout  +0x80 AdjustDockingLayout  +0x88 OnMoveMiniFrame
//   +0xb0 ShowPanes  +0xc0 OnActivateFrame
//
// Derived frame storage matches the SDK, including its inline
// GetDockingManager(), GetMenuBar() and full-screen helper.
static_assert(sizeof(CFrameWnd) == 0x1d8);
static_assert(offsetof(CFrameWndEx, m_frameImpl) == 0x1f0);
static_assert(offsetof(CFrameWndEx, m_dockManager) == 0x380);
static_assert(offsetof(CFrameWndEx, m_pPrintPreviewFrame) == 0x6e8);
static_assert(sizeof(CFrameWndEx) == 0x6f0);

namespace {
void* CFrameWndExImplToken(CFrameWndEx* frame) {
    return frame ? frame->m_frameImpl : nullptr;
}

long long PackPoint(CPoint point) {
    long long value;
    static_assert(sizeof(value) == sizeof(point));
    std::memcpy(&value, &point, sizeof(value));
    return value;
}
}

extern "C" void MS_ABI impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnNcActivate_CFrameImpl__IEAAHH_Z(void*, int);
extern "C" int MS_ABI impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(void*, int, NCCALCSIZE_PARAMS*);
extern "C" UINT MS_ABI impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(void*, long long);
extern "C" int MS_ABI impl__OnMenuChar_CFrameImpl__IEAAHI_Z(void*, UINT);
extern "C" int MS_ABI impl__OnNcPaint_CFrameImpl__IEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(void* pThis, unsigned int nHitTest, long long point);
extern "C" void MS_ABI impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(void* pThis, const wchar_t* lpszText);
extern "C" void MS_ABI impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(void* pThis, WINDOWPOS* lpwp);
extern "C" void MS_ABI impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(void* pThis, CREATESTRUCTW* pcs);
extern "C" void MS_ABI impl__OnActivateApp_CFrameImpl__IEAAXH_Z(void* pThis, int bActive);
extern "C" void MS_ABI impl__DeactivateMenu_CFrameImpl__IEAAXXZ(void* pThis);
extern "C" int MS_ABI impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(void* pThis, int nKey, int* pnAccelIndex);
extern "C" void MS_ABI impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(void* pFrame);
extern "C" void MS_ABI impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(void* pFrame);
extern "C" void MS_ABI impl__OnCloseFrame_CFrameImpl__IEAAXXZ(void* pThis);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CMFCRibbonBar*, CDC*, const CMFCToolBarMenuButton*, const CRect&);
extern "C" int MS_ABI impl__ProcessPaneContextMenuCommand_CDockingManager__QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CDockingManager* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd* pThis);
extern "C" void MS_ABI impl__SetHelpMode_CMFCToolBar__SAXH_Z(int bHelpMode);
extern "C" int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__Deactivate_COleClientItem__QEAAXXZ(void* pItem);
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonBar(void* pFrameImpl, CMFCRibbonBar* pRibbonBar);
extern "C" void MS_ABI openmfc_CFrameImpl_SetRibbonStatusBar(void* pFrameImpl, CWnd* pRibbonStatusBar);
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(void*, MINMAXINFO*);
extern "C" void MS_ABI impl__AddCommandUsage_CMFCToolBar__SAXI_Z(UINT);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" int MS_ABI impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void*, UINT);
extern "C" COleClientItem* MS_ABI impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(CFrameWndEx*);

extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(void*);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" unsigned int impl__AFX_WM_POSTSETPREVIEWFRAME__3IA;

// Symbol: ?CreateObject@CFrameWndEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CFrameWndEx__SAPEAVCObject__XZ() {
    return new CFrameWndEx();
}
// Symbol: ?GetThisClass@CFrameWndEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ() {
    return &CFrameWndEx::classCFrameWndEx;
}
// Symbol: ?GetRuntimeClass@CFrameWndEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFrameWndEx__UEBAPEAUCRuntimeClass__XZ(CFrameWndEx* pThis) {
    return pThis ? &CFrameWndEx::classCFrameWndEx : nullptr;
}
// CFrameWndEx::OnShowPopupMenu(CMFCPopupMenu*) -- retail body at RVA 0x687d0
// (it is a distinct export in mfc140u; only in the ANSI twin is it ICF-folded
// onto CMDIFrameWndEx's, and the CFrameWndEx vtable at 0x2e9708 slot +0x3b0
// holds this address either way).  Transcribed:
//     if (afxGlobalData /*0x3c1620*/ not yet initialised)
//         AFX_GLOBAL_DATA::Initialize(&afxGlobalData);   // 0x6a790
//     if (afxGlobalData.<flag at +0x278, i.e. 0x3c1898> && pMenuPopup != NULL)
//         ::NotifyWinEvent(EVENT_SYSTEM_MENUPOPUPSTART /*6*/,
//                          pMenuPopup->m_hWnd /*popup+0x40*/, 0, 0);
//                          // USER32 IAT slot 0x2c7210
//     return TRUE;
// DEVIATION: the accessibility gate lives in AFX_GLOBAL_DATA, which OpenMFC
// does not model, so the notification is instead gated on the popup actually
// having a window.  Everything else matches.
// Symbol: ?OnShowPopupMenu@CFrameWndEx@@UEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    (void)pThis;
    if (pMenuPopup) {
        HWND hWnd = pMenuPopup->GetSafeHwnd();
        if (hWnd) ::NotifyWinEvent(EVENT_SYSTEM_MENUPOPUPSTART, hWnd, 0, 0);
    }
    return TRUE;
}
// CFrameWndEx::OnClosePopupMenu(CMFCPopupMenu*) -- retail (RVA 0x675d0):
//     if (afxGlobalData /*0x3c1620*/ not yet initialised)
//         AFX_GLOBAL_DATA::Initialize(&afxGlobalData);
//     if (afxGlobalData.<flag at +0x278, i.e. 0x3c1898> && pMenuPopup != NULL) {
//         CMFCPopupMenu* pParent = pMenuPopup->GetParentPopupMenu();   // 0xb7550
//         UINT ev = EVENT_SYSTEM_MENUPOPUPEND;                         // 7
//         if (pMenuPopup->[+0x19ac] == 0 && pParent == NULL &&
//             pMenuPopup->[+0x228] != NULL)
//             ev = EVENT_SYSTEM_MENUEND;                               // 5
//         ::NotifyWinEvent(ev, pMenuPopup->m_hWnd, 0, 0);
//     }
//     if (CMFCPopupMenu::m_pActivePopupMenu /*0x3be288*/ == pMenuPopup)
//         CMFCPopupMenu::m_pActivePopupMenu = NULL;
//     this->[+0x6c8] = 0;
// DEVIATION: the accessibility gate is gated on the popup having a window
// instead (see OnShowPopupMenu).  The EVENT_SYSTEM_MENUEND sub-case cannot be
// selected here: it needs pMenuPopup+0x19ac and +0x228, which the simplified
// CMFCPopupMenu does not carry, so EVENT_SYSTEM_MENUPOPUPEND is always sent.
// The active-popup global and the frame slot at this+0x6c8 are not modelled.
// Symbol: ?OnClosePopupMenu@CFrameWndEx@@UEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__OnClosePopupMenu_CFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    (void)pThis;
    if (!pMenuPopup) return;
    HWND hWnd = pMenuPopup->GetSafeHwnd();
    if (hWnd) ::NotifyWinEvent(EVENT_SYSTEM_MENUPOPUPEND, hWnd, 0, 0);
}
// CFrameWndEx::OnShowPanes(BOOL) -- retail (RVA 0x68510), transcribed exactly:
//     BOOL b = m_dockManager.ShowPanes(bShow);   // vtable +0xb0 on this+0x380
//     AdjustDockingLayout(NULL);                 // own vtable +0x390, edx = 0
//     return b;
// Symbol: ?OnShowPanes@CFrameWndEx@@UEAAHH@Z
extern "C" int MS_ABI impl__OnShowPanes_CFrameWndEx__UEAAHH_Z(CFrameWndEx* pThis, int bShow) {
    if (!pThis) return FALSE;
    const int bResult = impl__ShowPanes_CDockingManager__UEAAHH_Z(
        pThis->GetDockingManager(), bShow);
    impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(pThis, nullptr);
    return bResult;
}
// CFrameWndEx::OnToolbarCreateNew(WPARAM, LPARAM) -- retail entry RVA 0x67910
// (mfc140u): a null lParam throws; otherwise the name is passed to
// CFrameImpl::CreateNewToolBar (entry RVA 0x629f0, mfc140u). CFrameImpl is
// constructed against the opaque +0x1f0 token in this file's CFrameWndEx ctor.
// DEVIATION: the OpenMFC helper returns NULL when no toolbar ID is available;
// it does not display retail's resource-backed error message.
// Symbol: ?OnToolbarCreateNew@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarCreateNew_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    if (!pThis) return 0;
    const wchar_t* lpszName = reinterpret_cast<const wchar_t*>(
        static_cast<std::uintptr_t>(lParam));
    void* pToolBar = impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(
        CFrameWndExImplToken(pThis), lpszName);
    return static_cast<__int64>(reinterpret_cast<std::uintptr_t>(pToolBar));
}
// CFrameWndEx::ActiveItemRecalcLayout() -- retail (RVA 0x68370), transcribed
// in full (it is fourteen instructions):
//     COleClientItem* pItem = GetInPlaceActiveItem();   // own vtable +0x3a8
//     if (pItem && pItem->[+0xa8]) pItem->[+0xa8]->vtable[+0xb0]();
//     AdjustClientArea();                               // own vtable +0x3a0
// The client-area adjustment uses the Feature Pack bounds after docking layout.
// Symbol: ?ActiveItemRecalcLayout@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__ActiveItemRecalcLayout_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    auto* active = impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(pThis);
    if (active && active->m_retailTail.m_pInPlaceFrame)
        active->m_retailTail.m_pInPlaceFrame->OnRecalcLayout();
    impl__AdjustClientArea_CFrameWndEx__MEAAXXZ(pThis);
}
// Retail mfc140u RVA 0x27d0 returns immediately.
// Symbol: ?AddDockSite@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    (void)pThis;
}
// Symbol: ?AdjustClientArea@CFrameWndEx@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustClientArea_CFrameWndEx__MEAAXXZ(CFrameWndEx* pThis) {
    if (pThis) openmfc::detail::mfccore::AdjustDockedFrameClient(pThis->GetDockingManager());
}
// CFrameWndEx::DockPane(CBasePane*, UINT, LPCRECT) — retail (RVA 0x67dc0):
//     add $0x380,%rcx; jmp CDockingManager::DockPane
// Symbol: ?DockPane@CFrameWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CFrameWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CFrameWndEx* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect) {
    if (!pThis) return;
    impl__DockPane_CDockingManager__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
        pThis->GetDockingManager(), pBar, nDockBarID, lpRect);
}
// CFrameWndEx::DockPaneLeftOf(CPane*, CPane*) — retail (RVA 0x67970):
//     add $0x380,%rcx; jmp CDockingManager::DockPaneLeftOf
// Symbol: ?DockPaneLeftOf@CFrameWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CFrameWndEx__QEAAHPEAVCPane__0_Z(
    CFrameWndEx* pThis, CPane* pBarToDock, CPane* pBar) {
    if (!pThis) return FALSE;
    return impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(
        pThis->GetDockingManager(), pBarToDock, pBar);
}
// CFrameWndEx::EnableAutoHidePanes(DWORD) — retail (RVA 0x68020):
//     add $0x380,%rcx; jmp CDockingManager::EnableAutoHidePanes
// Symbol: ?EnableAutoHidePanes@CFrameWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableAutoHidePanes_CFrameWndEx__QEAAHK_Z(
    CFrameWndEx* pThis, unsigned long dwAlignment) {
    if (!pThis) return FALSE;
    return impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(
        pThis->GetDockingManager(), dwAlignment);
}
// CFrameWndEx::InsertPane(CBasePane*, CBasePane*, int) — retail (RVA 0x67da0):
//     add $0x380,%rcx; jmp CDockingManager::InsertPane
// Symbol: ?InsertPane@CFrameWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CFrameWndEx__QEAAHPEAVCBasePane__0H_Z(
    CFrameWndEx* pThis, CBasePane* pPane, CBasePane* pTarget, int nInsertAfter) {
    if (!pThis) return FALSE;
    return impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        pThis->GetDockingManager(), pPane, pTarget, nInsertAfter);
}
// Symbol: ?AddPane@CFrameWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bSelect) {
    if (!pThis || !pBar) return FALSE;
    if (pBar->IsKindOf(impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ())) {
        openmfc_CFrameImpl_SetRibbonBar(pThis->m_frameImpl, static_cast<CMFCRibbonBar*>(pBar));
    }
    if (pBar->IsKindOf(impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ())) {
        openmfc_CFrameImpl_SetRibbonStatusBar(pThis->m_frameImpl, pBar);
    }
    return impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
        pThis->GetDockingManager(), pBar, bSelect, FALSE, FALSE);
}
// CFrameWndEx::GetPane(UINT nID) — retail (RVA 0x68030):
//     add $0x380,%rcx; r8d=1; CDockingManager::GetPane(nID, TRUE)
// CDockingManager::GetPane(nID, TRUE) is FindPaneByID(nID, TRUE) in MFC.
// Symbol: ?GetPane@CFrameWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" CBasePane* MS_ABI impl__GetPane_CFrameWndEx__QEAAPEAVCBasePane__I_Z(
    CFrameWndEx* pThis, unsigned int nID) {
    if (!pThis) return nullptr;
    return impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
        pThis->GetDockingManager(), nID, TRUE);
}
// Symbol: ?IsPointNearDockSite@CFrameWndEx@@QEBAHVCPoint@@AEAKAEAH@Z
extern "C" BOOL MS_ABI impl__IsPointNearDockSite_CFrameWndEx__QEBAHVCPoint__AEAKAEAH_Z(
    const CFrameWndEx* frame, CPoint point, DWORD& alignment, BOOL& outerEdge) {
    auto* manager = frame ? const_cast<CFrameWndEx*>(frame)->GetDockingManager() : nullptr;
    return impl__IsPointNearDockSite_CDockingManager__QEBAHVCPoint__AEAKAEAH_Z(manager, point, &alignment, &outerEdge);
}
// Symbol: ?AdjustDockingLayout@CFrameWndEx@@UEAAXPEAX@Z
extern "C" void MS_ABI impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(
    CFrameWndEx* pThis, void* pParam) {
    if (!pThis) return;
    impl__AdjustDockingLayout_CDockingManager__UEAAXPEAX_Z(
        pThis->GetDockingManager(), pParam);
}
// CFrameWndEx::OnExitSizeMove() -- retail (RVA 0x68730), transcribed in full
// (it is nine instructions):
//     RecalcLayout(TRUE);                 // own vtable +0x300, edx = 1
//     m_dockManager.FixupVirtualRects();  // tail jmp, CDM vtable +0x70
// CORRECTION: the second call used to be CDockingManager::RecalcLayout (CDM
// vtable +0x78).  Slot +0x70 of the CDockingManager vtable at .rdata 0x2e6120
// is ?FixupVirtualRects@CDockingManager@@UEAAXXZ (0x48290), not RecalcLayout;
// and the first call is the CFrameWndEx override, not CFrameWnd's.  Both are
// corrected here, and both callees have real OpenMFC bodies.
// Symbol: ?OnExitSizeMove@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnExitSizeMove_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(pThis, TRUE);
    CDockingManager* pDock = pThis->GetDockingManager();
    if (pDock) impl__FixupVirtualRects_CDockingManager__UEAAXXZ(pDock);
}
// Symbol: ?DelayUpdateFrameMenu@CFrameWndEx@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__DelayUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenuAlt) {
    if (!pThis) return;
    pThis->OnUpdateFrameMenu(hMenuAlt);
    pThis->CFrameWnd::DelayUpdateFrameMenu(hMenuAlt);
}
// Symbol: ?OnActivate@CFrameWndEx@@QEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_CFrameWndEx__QEAAXIPEAVCWnd__H_Z(
    CFrameWndEx* pThis, unsigned int nState, CWnd* pWndOther, int bMinimized) {
    if (!pThis) return;
    impl__OnActivate_CFrameWnd__IEAAXIPEAVCWnd__H_Z(pThis, nState, pWndOther, bMinimized);
    if (nState == WA_CLICKACTIVE) ::UpdateWindow(pThis->GetSafeHwnd());
    if (nState == WA_INACTIVE && !impl__m_bCustomizeMode_CMFCToolBar__1HA)
        impl__DeactivateMenu_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
}
// Symbol: ?OnActivateApp@CFrameWndEx@@QEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CFrameWndEx__QEAAXHK_Z(
    CFrameWndEx* pThis, int bActive, unsigned long dwThreadID) {
    (void)dwThreadID;
    if (!pThis) return;
    impl__OnActivateFrame_CDockingManager__UEAAXH_Z(pThis->GetDockingManager(), bActive);
    impl__OnActivateApp_CFrameImpl__IEAAXH_Z(pThis->m_frameImpl, bActive);
}
// Symbol: ?OnClose@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnClose_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    if (auto* preview = pThis->m_pPrintPreviewFrame) {
        pThis->m_pPrintPreviewFrame = nullptr;
        ::SendMessageW(preview->GetSafeHwnd(), WM_COMMAND, 0xe300, 0);
        return;
    }
    if (auto* active = impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(pThis))
        impl__Deactivate_COleClientItem__QEAAXXZ(active);
    impl__OnCloseFrame_CFrameImpl__IEAAXXZ(pThis->m_frameImpl);
    impl__OnClose_CFrameWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnCmdMsg@CFrameWndEx@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CFrameWndEx__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CFrameWndEx* pThis, UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (!pThis) return FALSE;
    if (impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
            pThis, nID, nCode, pExtra, pHandlerInfo)) return TRUE;
    return impl__ProcessPaneContextMenuCommand_CDockingManager__QEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
        pThis->GetDockingManager(), nID, nCode, pExtra, pHandlerInfo);
}
// Symbol: ?OnCommand@CFrameWndEx@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CFrameWndEx__MEAAH_K_J_Z(
    CFrameWndEx* pThis, WPARAM wParam, LPARAM lParam) {
    if (!pThis) return FALSE;
    if (HIWORD(wParam) == 1) {
        const UINT id = LOWORD(wParam);
        impl__AddCommandUsage_CMFCToolBar__SAXI_Z(id);
        if (impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(pThis->m_frameImpl, VK_ESCAPE, nullptr)) return TRUE;
        auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
        if (tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, id)) return TRUE;
    }
    return !impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(pThis, wParam, lParam);
}
// CFrameWndEx::OnCompositionChanged() -- retail entry RVA 0x68b80 (mfc140u)
// adds 0x1f0 to this and tail-jumps to CFrameImpl::OnCompositionChanged
// (entry RVA 0x66ca0, mfc140u). OpenMFC resets the cached DWM-composition
// check through its implemented AFX_GLOBAL_DATA thunk; the visual-manager
// follow-up remains the partial side-table implementation in CFrameImpl.cpp.
// Symbol: ?OnCompositionChanged@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnCompositionChanged_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(CFrameWndExImplToken(pThis));
}
// Symbol: ?OnContextHelp@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnContextHelp_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    pThis->m_bContextHelp = TRUE;
    if (!pThis->m_retailMiddle.m_bHelpMode && impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(pThis))
        impl__SetHelpMode_CMFCToolBar__SAXH_Z(TRUE);
    impl__OnContextHelp_CFrameWnd__QEAAXXZ(pThis);
    if (!pThis->m_retailMiddle.m_bHelpMode) impl__SetHelpMode_CMFCToolBar__SAXH_Z(FALSE);
    pThis->m_bContextHelp = FALSE;
}
// Symbol: ?OnCreate@CFrameWndEx@@QEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CFrameWndEx__QEAAHPEAUtagCREATESTRUCTW___Z(
    CFrameWndEx* pThis, CREATESTRUCTW* pCreateStruct) {
    if (!pThis || !pCreateStruct) return -1;
    if (impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, pCreateStruct) == -1) return -1;
    openmfc::detail::frame::SetBorder(pThis->m_frameImpl, (pCreateStruct->style & WS_BORDER) != 0);
    impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(pThis->m_frameImpl);
    return 0;
}
// Symbol: ?OnDestroy@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    impl__RemoveFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    impl__OnDestroy_CFrameWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnDrawMenuImage@CFrameWndEx@@UEAAHPEAVCDC@@PEBVCMFCToolBarMenuButton@@AEBVCRect@@@Z
extern "C" int MS_ABI impl__OnDrawMenuImage_CFrameWndEx__UEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CFrameWndEx* pThis, CDC* pDC, const CMFCToolBarMenuButton* pButton, const CRect& rectImage) {
    auto* ribbon = openmfc::detail::frame::GetRibbon(CFrameWndExImplToken(pThis));
    return ribbon && impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
        ribbon, pDC, pButton, rectImage);
}
// Symbol: ?OnGetMinMaxInfo@CFrameWndEx@@QEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFrameWndEx__QEAAXPEAUtagMINMAXINFO___Z(
    CFrameWndEx* pThis, MINMAXINFO* lpMMI) {
    if (!pThis || !lpMMI) return;
    if (openmfc::detail::frame::IsFullScreen(pThis->m_frameImpl)) {
        openmfc::detail::frame::ApplyFullScreenBounds(pThis->m_frameImpl, lpMMI);
        return;
    }
    impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(pThis->m_frameImpl, lpMMI);
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// CFrameWndEx::OnChangeVisualManager(WPARAM, LPARAM) -- retail entry RVA 0x689e0
// (mfc140u) calls CFrameImpl::OnChangeVisualManager on this+0x1f0 (entry RVA
// 0x668d0, mfc140u), then returns 0. OpenMFC's helper is explicitly partial:
// it refreshes side-table state and redraws the frame/menu bar, not retail's
// ribbon relayout, window-region, style, and final positioning work.
// Symbol: ?OnChangeVisualManager@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    (void)lParam;
    if (pThis) {
        impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(CFrameWndExImplToken(pThis));
    }
    return 0;
}
// CFrameWndEx::OnIdleUpdateCmdUI(WPARAM, LPARAM) -- retail entry is RVA 0x68560.
// Transcribed exactly:
//     m_dockManager.SendMessageToMiniFrames(WM_IDLEUPDATECMDUI /*0x363*/, 0, 0);
//     return 0;
// 0x18004d2a0 is ?SendMessageToMiniFrames@CDockingManager@@QEAAHI_K_J@Z, which
// OpenMFC implements for real, so this is a full transcription.
// Symbol: ?OnIdleUpdateCmdUI@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    (void)lParam;
    if (!pThis) return 0;
    CDockingManager* pDock = pThis->GetDockingManager();
    if (pDock) {
        impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(
            pDock, 0x0363 /* WM_IDLEUPDATECMDUI */, 0, 0);
    }
    return 0;
}
// Symbol: ?OnLButtonDown@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nFlags, unsigned long long pt) {
    (void)nFlags;
    if (!pThis) return;
    impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, static_cast<long long>(pt));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// CFrameWndEx::GetInPlaceActiveItem() -- retail body at RVA 0x67a50 (mfc140u):
//     CFrameWnd* pFrame = GetActiveFrame();          // own vtable +0x2f0
//     if (!pFrame) return NULL;
//     CView* pView = pFrame->[+0x170];               // CFrameWnd::m_pViewActive
//     if (!pView) return NULL;
//     if (pView->IsKindOf(RUNTIME_CLASS(CPreviewViewEx))) return NULL;
//     CDocument* pDoc = pView->[+0xe8];              // CView::m_pDocument
//     if (!pDoc) return NULL;
//     if (!pDoc->IsKindOf(RUNTIME_CLASS(COleDocument))) return NULL;
//     return ((COleDocument*)pDoc)->GetInPlaceActiveItem(pView);  // vtable +0x230
// The runtime classes are available through their GetThisClass thunks. The frame
// and view offsets are pinned in phase4/src/core/runtime/CommandRouting.cpp
// (m_pViewActive +0x170 and m_pDocument +0xe8). OpenMFC reproduces this chain
// via existing thunks. DEVIATION: the final call uses the COleDocument thunk
// directly rather than virtual dispatch, and that thunk cannot associate the
// active item with this specific view because retail-only COleClientItem::m_pView
// (+0x98) is not modeled; it may return another active item from the document.
// Symbol: ?GetInPlaceActiveItem@CFrameWndEx@@MEAAPEAVCOleClientItem@@XZ
extern "C" COleClientItem* MS_ABI impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(
    CFrameWndEx* pThis) {
    if (!pThis) return nullptr;
    CFrameWnd* pFrame = static_cast<CFrameWnd*>(
        impl__GetActiveFrame_CFrameWnd__UEAAPEAV1_XZ(pThis));
    if (!pFrame) return nullptr;
    CView* pView = static_cast<CView*>(pFrame->m_pViewActive);
    if (!pView || impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                      pView, impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    CDocument* pDoc = impl__GetDocument_CView__UEBAPEAVCDocument__XZ(pView);
    if (!pDoc || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                     pDoc, impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) {
        return nullptr;
    }
    return static_cast<COleClientItem*>(
        impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z(
            static_cast<COleDocument*>(pDoc), pView));
}
// Symbol: ?NegotiateBorderSpace@CFrameWndEx@@UEAAHIPEAUtagRECT@@@Z
extern "C" int MS_ABI impl__NegotiateBorderSpace_CFrameWndEx__UEAAHIPEAUtagRECT___Z(
    CFrameWndEx* pThis, unsigned int nBorderCmd, RECT* lpRectBorder) {
    if (!pThis) return TRUE;
    if (nBorderCmd == 1) {
        impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z(pThis, 1, lpRectBorder);
        if (!lpRectBorder) {
            impl__AfxThrowInvalidArgException__YAXXZ();
            return FALSE;
        }
        *lpRectBorder = EnsureDockingState(pThis->GetDockingManager()).clientAreaBounds;
        return TRUE;
    }
    if (nBorderCmd == 3) {
        return impl__NegotiateBorderSpace_CFrameWnd__UEAAHIPEAUtagRECT___Z(
            pThis, 3, lpRectBorder);
    }
    return TRUE;
}
// Symbol: ?HtmlHelpW@CFrameWndEx@@MEAAX_KI@Z
extern "C" void MS_ABI impl__HtmlHelpW_CFrameWndEx__MEAAX_KI_Z(
    CFrameWndEx* pThis, unsigned __int64 data, unsigned int command) {
    if (!pThis) return;
    if (!data && pThis->m_bContextHelp) impl__OnContextHelp_CFrameWndEx__QEAAXXZ(pThis);
    else impl__HtmlHelpW_CWnd__UEAAX_KI_Z(pThis, data, command);
}
// Symbol: ?OnUpdatePaneMenu@CFrameWndEx@@QEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePaneMenu_CFrameWndEx__QEAAXPEAVCCmdUI___Z(
    CFrameWndEx* pThis, CCmdUI* ui) {
    if (pThis) pThis->OnUpdatePaneMenu(ui);
}

void CFrameWndEx::OnUpdatePaneMenu(CCmdUI* ui) {
    if (!ui) return;
    auto* pane = impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
        GetDockingManager(), ui->m_nID, TRUE);
    if (pane) ui->SetCheck((pane->GetStyle() & WS_VISIBLE) != 0);
    else ui->ContinueRouting();
}
CFrameWndEx::CFrameWndEx() : m_dockManager(this) {
    impl___0CFrameImpl__QEAA_PEAVCFrameWnd___Z(m_frameImpl, this);
    openmfc_CFrameImpl_SetDockManager(m_frameImpl, &m_dockManager);
}
CFrameWndEx::~CFrameWndEx() {
    impl___1CFrameImpl__UEAA_XZ(m_frameImpl);
}
BOOL CFrameWndEx::Create(const wchar_t* lpszClassName, const wchar_t* lpszWindowName, DWORD dwStyle,
                          const RECT& rect, CWnd* pParentWnd, const wchar_t* lpszMenuName,
                          DWORD dwExStyle, CCreateContext* pContext) {
    return CFrameWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect,
                             pParentWnd, lpszMenuName, dwExStyle, pContext);
}
BOOL CFrameWndEx::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) {
    return CFrameWnd::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext);
}
CMFCVisualManager* CFrameWndEx::GetVisualManager() const { return CMFCVisualManager::GetInstance(); }
CDockingManager* CFrameWndEx::GetDockingManager() { return &m_dockManager; }
BOOL CFrameWndEx::EnableDocking(DWORD dwDockStyle) {
    CDockingManager* pDockManager = GetDockingManager();
    return pDockManager && pDockManager->EnableDocking(dwDockStyle);
}
// Symbol: ?OnLButtonUp@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnMenuChar@CFrameWndEx@@QEAA_JIIPEAVCMenu@@@Z
extern "C" __int64 MS_ABI impl__OnMenuChar_CFrameWndEx__QEAA_JIIPEAVCMenu___Z(
    CFrameWndEx* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu) {
    if (!pThis) return 0;
    if (impl__OnMenuChar_CFrameImpl__IEAAHI_Z(pThis->m_frameImpl, nChar)) return 0xffff0002u;
    return impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z(pThis, nChar, nFlags, pMenu);
}

// Symbol: ?OnMouseMove@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(pThis->m_frameImpl, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CFrameWndEx::OnMoveMiniFrame(CWnd*) -- retail (RVA 0x67ff0) is a four
// instruction tail jump, transcribed exactly:
//     add $0x380,%rcx ; jmp *(vtable +0x88)
// i.e. return m_dockManager.OnMoveMiniFrame(pFrame).
// Symbol: ?OnMoveMiniFrame@CFrameWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CFrameWndEx__UEAAHPEAVCWnd___Z(
    CFrameWndEx* pThis, CWnd* pFrame) {
    if (!pThis) return FALSE;
    CDockingManager* pDock = pThis->GetDockingManager();
    if (!pDock) return FALSE;
    return impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(pDock, pFrame);
}

// Symbol: ?OnNcActivate@CFrameWndEx@@QEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CFrameWndEx__QEAAHH_Z(CFrameWndEx* pThis, int bActive) {
    if (!pThis || impl__OnNcActivate_CFrameImpl__IEAAHH_Z(pThis->m_frameImpl, bActive)) return TRUE;
    return impl__OnNcActivate_CFrameWnd__IEAAHH_Z(pThis, bActive);
}

// Symbol: ?OnNcCalcSize@CFrameWndEx@@QEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CFrameWndEx__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CFrameWndEx* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (pThis && !impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(
            pThis->m_frameImpl, bCalcValidRects, lpncsp)) (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcHitTest@CFrameWndEx@@QEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CFrameWndEx__QEAA_JVCPoint___Z(
    CFrameWndEx* pThis, CPoint point) {
    if (!pThis) return 0;
    const auto hit = impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(pThis->m_frameImpl, PackPoint(point));
    return hit ? hit : impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcMouseMove@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nHitTest, CPoint point) {
    if (!pThis) return;
    impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(pThis->m_frameImpl, nHitTest, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcPaint@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (pThis && !impl__OnNcPaint_CFrameImpl__IEAAHXZ(pThis->m_frameImpl))
        (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CFrameWndEx::OnPaneCheck(UINT) -- retail (RVA 0x680f0), transcribed in full:
//     CBasePane* pBar = m_dockManager.FindPaneByID(nID, TRUE);  // vtable +0x58
//     if (!pBar) return FALSE;
//     pBar->ShowPane((pBar->GetStyle() & WS_VISIBLE) == 0, FALSE, FALSE);
//                                                    // CBasePane vtable +0x458
//     return TRUE;
// Symbol: ?OnPaneCheck@CFrameWndEx@@QEAAHI@Z
extern "C" int MS_ABI impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z(
    CFrameWndEx* pThis, unsigned int nID) {
    if (!pThis) return FALSE;
    CDockingManager* pDock = pThis->GetDockingManager();
    if (!pDock) return FALSE;
    CBasePane* pBar = impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(
        pDock, nID, TRUE);
    if (!pBar) return FALSE;
    const int bShow = (impl__GetStyle_CWnd__QEBAKXZ(pBar) & WS_VISIBLE) == 0;
    impl__ShowPane_CBasePane__UEAAXHHH_Z(pBar, bShow, FALSE, FALSE);
    return TRUE;
}

// CFrameWndEx::OnPostPreviewFrame(WPARAM, LPARAM) -- ordinal 10798 has RVA
// 0x71e0 in mfc140u's export address table; disassembly at that entry is
// `xor eax,eax; ret` (also named AddRef@COleUILinkInfo in the RVA map). This is
// an intentional retail no-op.
// Symbol: ?OnPostPreviewFrame@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPostPreviewFrame_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)pThis;
    (void)wParam;
    (void)lParam;
    return 0;
}

// CFrameWndEx::OnPowerBroadcast(UINT, LPARAM) -- retail RVA 0x68d40.  The
// symbol->RVA map for mfc140u lists exactly two names at that address,
// ?OnPowerBroadcast@CMDIFrameWndEx@@IEAAII_J@Z and this one, so the ICF fold is
// established by the map itself and this IS the body:
//     LRESULT lRes = CWnd::Default();               // 0x18028ac80
//     if (nPowerEvent == PBT_APMRESUMESUSPEND /*7*/) {
//         if (afxGlobalData /*0x3c1620*/ not yet initialised)
//             AFX_GLOBAL_DATA::Initialize(&afxGlobalData);   // 0x6a790
//         afxGlobalData.Resume();                   // 0x18006c7c0
//     }
//     return (UINT) lRes;
// (An earlier wave reported this export as having "no distinct RVA" and treated
// the body as inferred from the sibling; it is neither missing nor inferred.)
// The Default() dispatch is reproduced. OpenMFC's afxGlobalData export is a
// 720-byte raw singleton blob, and its Initialize and Resume thunks have bodies;
// Initialize does not set the initialized flag itself, so this mirrors the
// one-time initialization guard before invoking Resume for event 7.
// Symbol: ?OnPowerBroadcast@CFrameWndEx@@QEAAII_J@Z
extern "C" unsigned int MS_ABI impl__OnPowerBroadcast_CFrameWndEx__QEAAII_J_Z(
    CFrameWndEx* pThis, unsigned int nPowerEvent, __int64 nEventData) {
    (void)nEventData;
    if (!pThis) return 0;
    const __int64 result = impl__Default_CWnd__IEAA_JXZ(pThis);
    if (nPowerEvent == PBT_APMRESUMESUSPEND) {
        unsigned char* globalData = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
        int* initialized = reinterpret_cast<int*>(globalData);
        if (*initialized == 0) {
            impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(globalData);
            *initialized = 1;
        }
        (void)impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(globalData);
    }
    return static_cast<unsigned int>(result);
}

// Symbol: ?OnSetMenu@CFrameWndEx@@IEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__OnSetMenu_CFrameWndEx__IEAAHPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenu) {
    return pThis && openmfc::detail::frame::SetMenu(pThis->m_frameImpl, hMenu, false);
}

// CFrameWndEx::OnSetMenu(WPARAM, LPARAM) [message handler] -- retail
// (RVA 0x67070), transcribed exactly:
//     OnSetMenu((HMENU) wParam);                          // 0x1800670b0
//     return DefWindowProc(0x230 /*WM_MDISETMENU*/, 0, lParam);  // vtable +0x248
// (Slot +0x248 of the CFrameWndEx vtable at 0x2e9708 is CWnd::DefWindowProcW.)
// Symbol: ?OnSetMenu@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetMenu_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    impl__OnSetMenu_CFrameWndEx__IEAAHPEAUHMENU_____Z(
        pThis, reinterpret_cast<HMENU>(static_cast<uintptr_t>(wParam)));
    return static_cast<__int64>(impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(
        pThis, 0x0230 /* WM_MDISETMENU */, 0, static_cast<LPARAM>(lParam)));
}

// CFrameWndEx::OnSetPreviewMode(BOOL, CPrintPreviewState*) -- retail
// (RVA 0x68430):
//     CFrameWnd* pTop = g_pTopLevelFrame /*0x3be1b8*/ ? : GetTopLevelFrame();
//                                                               // 0x18028e490
//     if (pTop && pTop->IsKindOf(RUNTIME_CLASS(CFrameWndEx) /*0x2e9210*/))
//         pTop->[+0x6e8] = bPreview ? this : NULL;
//     m_dockManager.SetPrintPreviewMode(bPreview, pState);      // 0x18004d080
//     int nSaved = pState->[+0x10];
//     CFrameWnd::OnSetPreviewMode(bPreview, pState);            // 0x18029fe10
//     pState->[+0x10] = nSaved;
//     AdjustDockingLayout(NULL);                                // vtable +0x390
//     RecalcLayout(TRUE);                                       // vtable +0x300
//     if (m_pRibbonBar /*this+0x370*/ && m_pRibbonBar->[+0x468])
//         ::PostMessageW(m_hWnd, AFX_WM_POSTSETPREVIEWFRAME /*0x3c1618*/,
//                        bPreview, 0);            // USER32 IAT slot 0x2c72b0
// Symbol: ?OnSetPreviewMode@CFrameWndEx@@UEAAXHPEAUCPrintPreviewState@@@Z
extern "C" void MS_ABI impl__OnSetPreviewMode_CFrameWndEx__UEAAXHPEAUCPrintPreviewState___Z(
    CFrameWndEx* pThis, int bPreview, CPrintPreviewState* pState) {
    if (pThis) pThis->CFrameWndEx::OnSetPreviewMode(bPreview, pState);
}

void CFrameWndEx::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state) {
    auto* top = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!top) top = GetTopLevelFrame();
    if (top && top->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))
        static_cast<CFrameWndEx*>(top)->m_pPrintPreviewFrame = preview ? this : nullptr;

    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(GetDockingManager(), preview, state);
    int saved = 0;
    if (state) memcpy(&saved, reinterpret_cast<BYTE*>(state) + 0x10, sizeof(saved));
    CFrameWnd::OnSetPreviewMode(preview, state);
    if (state) memcpy(reinterpret_cast<BYTE*>(state) + 0x10, &saved, sizeof(saved));
    impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(this, nullptr);
    impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(this, TRUE);
    auto* ribbon = openmfc::detail::frame::GetRibbon(m_frameImpl);
    if (ribbon && ribbon->m_bReplaceFrameCaption)
        ::PostMessageW(m_hWnd, impl__AFX_WM_POSTSETPREVIEWFRAME__3IA, preview, 0);
}

// Symbol: ?OnSetText@CFrameWndEx@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CFrameWndEx__QEAAHPEB_W_Z(
    CFrameWndEx* pThis, const wchar_t* lpszText) {
    if (!pThis) return FALSE;
    const auto result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(pThis->m_frameImpl, lpszText);
    return result;
}

// CFrameWndEx::OnSize(UINT, int, int) -- retail (RVA 0x68590):
//     this->[+0x1e4] = (nType == SIZE_MINIMIZED);
//     if (m_Impl.[+0x180] != NULL ||
//         (CMFCVisualManager::GetInstance()->vtable[+0x3f8]() &&
//          this->[+0x220] == 0)) {
//         ::GetWindowRect(m_hWnd, &rc);
//         m_Impl.OnWindowPosChanging(<WINDOWPOS built from rc>);  // 0x1800652b0
//     }
//     m_Impl.UpdateCaption();                                   // 0x180065ee0
//     m_dockManager.OnActivateFrame(this->[+0x1e4] == 0);       // vtable +0xc0
//     if (this->[+0x1e4] == 0 && nType != SIZE_MAXIMIZED && this->[+0x1e0] == 0) {
//         this->[+0x390] = 1;
//         CFrameWnd::OnSize(nType, cx, cy);                     // 0x1802a0450
//         AdjustDockingLayout(NULL);                            // vtable +0x390
//         this->[+0x390] = 0;
//     } else {
//         CFrameWnd::OnSize(nType, cx, cy);
//         if (nType == SIZE_MAXIMIZED ||
//             (nType == SIZE_RESTORED && this->[+0x1e0] != 0))
//             RecalcLayout(TRUE);                               // vtable +0x300
//         this->[+0x1e0] = (nType == SIZE_MAXIMIZED);
//     }
// Reproduced: the docking-manager activation notice, the base OnSize, and the
// AdjustDockingLayout / RecalcLayout follow-ups.
// DEVIATION: this+0x1e0 ("the frame was maximized last time") is not a modelled
// member, so it reads as 0 here.  The visible consequence is that a
// SIZE_RESTORED that follows a maximize takes the first branch (AdjustDocking-
// Layout) instead of retail's second one (RecalcLayout(TRUE)).  The CFrameImpl
// caption work is dropped as everywhere else in this file.
// Symbol: ?OnSize@CFrameWndEx@@QEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CFrameWndEx__QEAAXIHH_Z(
    CFrameWndEx* pThis, unsigned int nType, int cx, int cy) {
    if (!pThis) return;
    const int bMinimized = (nType == SIZE_MINIMIZED);
    CDockingManager* pDock = pThis->GetDockingManager();
    if (pDock) impl__OnActivateFrame_CDockingManager__UEAAXH_Z(pDock, !bMinimized);
    impl__OnSize_CFrameWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
    if (!bMinimized && nType != SIZE_MAXIMIZED) {
        impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(pThis, nullptr);
    } else if (nType == SIZE_MAXIMIZED) {
        impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(pThis, TRUE);
    }
}

// CFrameWndEx::OnSizing(UINT, LPRECT) -- retail (RVA 0x68150), transcribed in
// full (it is nine instructions):
//     CWnd::Default();             // 0x18028ac80
//     AdjustDockingLayout(NULL);   // tail call through own vtable +0x390, edx=0
// Symbol: ?OnSizing@CFrameWndEx@@QEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CFrameWndEx__QEAAXIPEAUtagRECT___Z(
    CFrameWndEx* pThis, unsigned int nSide, RECT* lpRect) {
    (void)nSide;
    (void)lpRect;
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(pThis, nullptr);
}

// Symbol: ?OnSysColorChange@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    impl__OnSysColorChange_CWnd__IEAAXXZ(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(pThis->m_frameImpl);
    HWND hWnd = pThis->GetSafeHwnd();
    if (hWnd) ::SetWindowRgn(hWnd, nullptr, TRUE);
}

// CFrameWndEx::OnToolbarContextMenu(WPARAM, LPARAM) -- retail RVA 0x3a60.  That
// address is the DLL-wide `mov $0x1,%eax ; ret` body, shared by 101 exports
// through identical-code folding, so the retail handler takes no action and
// returns 1 -- the "handled, do not show the default toolbar context menu"
// answer.  Complete transcription.
// CORRECTION: this body used to `return 0`, on the strength of a claim that the
// export "has no RVA in the map and no ICF-folded twin".  It resolves fine
// against mfc140u, and 0 is the wrong answer -- returning 0 tells the caller the
// message was not handled.
// Symbol: ?OnToolbarContextMenu@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarContextMenu_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)pThis;
    (void)wParam;
    (void)lParam;
    return 1;
}

// CFrameWndEx::OnToolbarDelete(WPARAM, LPARAM) -- retail entry RVA 0x67940
// (mfc140u): a null lParam throws; otherwise it returns the result of
// CFrameImpl::DeleteToolBar (entry RVA 0x63520, mfc140u) on m_Impl at +0x1f0.
// DEVIATION: the OpenMFC helper does not dispatch an own CDockSite's derived
// RemovePane override, as documented at its definition in CFrameImpl.cpp.
// Symbol: ?OnToolbarDelete@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarDelete_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    (void)wParam;
    if (!pThis) return 0;
    if (lParam == 0) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return 0;
    }
    return impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(
        CFrameWndExImplToken(pThis),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(lParam)));
}

// Symbol: ?OnUpdateFrameMenu@CFrameWndEx@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenuAlt) {
    if (pThis) pThis->CFrameWndEx::OnUpdateFrameMenu(hMenuAlt);
}

void CFrameWndEx::OnUpdateFrameMenu(HMENU hMenuAlt) {
    CFrameWnd::OnUpdateFrameMenu(hMenuAlt);
    if (!openmfc::detail::frame::HasVisibleMenuBar(m_frameImpl)) return;
    auto* item = impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(this);
    SetMenu(item && impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(item)
        ? CMenu::FromHandle(hMenuAlt) : nullptr);
}

// Symbol: ?OnUpdateFrameTitle@CFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CFrameWndEx__UEAAXH_Z(
    CFrameWndEx* pThis, int bAddToTitle) {
    if (!pThis) return;
    const bool repaint = ::IsWindowVisible(pThis->m_hWnd) &&
        openmfc::detail::frame::HasOwnerDrawnCaption(pThis->m_frameImpl);
    auto caption = [pThis]() {
        std::wstring text(pThis->GetWindowTextLengthW() + 1, L'\0');
        text.resize(pThis->GetWindowTextW(text.data(), static_cast<int>(text.size())));
        return text;
    };
    const auto oldTitle = repaint ? caption() : std::wstring();
    impl__OnUpdateFrameTitle_CFrameWnd__UEAAXH_Z(pThis, bAddToTitle);
    if (repaint && caption() != oldTitle) ::SendMessageW(pThis->m_hWnd, WM_NCPAINT, 0, 0);
}

// Symbol: ?OnWindowPosChanged@CFrameWndEx@@QEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanged_CFrameWndEx__QEAAXPEAUtagWINDOWPOS___Z(
    CFrameWndEx* pThis, WINDOWPOS* lpwndpos) {
    if (!pThis) return;
    if (lpwndpos && (lpwndpos->flags & SWP_FRAMECHANGED))
        impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(pThis->m_frameImpl, lpwndpos);
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CFrameWndEx::PaneFromPoint(CPoint, int, bool, CRuntimeClass*) const -- retail
// (RVA 0x67dd0), transcribed exactly:
//     return m_dockManager.PaneFromPoint(point, nSensitivity, bExactBar,
//                                        pRTCBarType, FALSE, NULL);
// (CDockingManager vtable +0x30; the 6th and 7th argument slots are both
// zeroed on the stack before the call.)
// Symbol: ?PaneFromPoint@CFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CFrameWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const CFrameWndEx* pThis, CPoint point, int nSensitivity, bool bExactBar,
    CRuntimeClass* pRTCBarType) {
    if (!pThis) return nullptr;
    CDockingManager* pDock = const_cast<CFrameWndEx*>(pThis)->GetDockingManager();
    if (!pDock) return nullptr;
    return impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass__HPEBV2__Z(
        pDock, point, nSensitivity, bExactBar ? 1 : 0, pRTCBarType, FALSE, nullptr);
}

// CFrameWndEx::PaneFromPoint(CPoint, int, DWORD&, CRuntimeClass*) const -- retail
// (RVA 0x67e10), transcribed exactly:
//     return m_dockManager.PaneFromPoint(point, nSensitivity, dwAlignment,
//                                        pRTCBarType, NULL);
// (CDockingManager vtable +0x28; the 6th argument slot is zeroed on the stack.)
// Symbol: ?PaneFromPoint@CFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CFrameWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const CFrameWndEx* pThis, CPoint point, int nSensitivity, unsigned long& dwAlignment,
    CRuntimeClass* pRTCBarType) {
    if (!pThis) return nullptr;
    CDockingManager* pDock = const_cast<CFrameWndEx*>(pThis)->GetDockingManager();
    if (!pDock) return nullptr;
    return impl__PaneFromPoint_CDockingManager__UEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass__PEBV2__Z(
        pDock, point, nSensitivity, &dwAlignment, pRTCBarType, nullptr);
}

// Symbol: ?PreCreateWindow@CFrameWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWndEx* pThis, CREATESTRUCTW& cs) {
    if (!pThis) return FALSE;
    openmfc_CFrameImpl_SetDockManager(pThis->m_frameImpl, pThis->GetDockingManager());
    impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(pThis->m_frameImpl, &cs);
    return impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}

// CFrameWndEx::PreTranslateMessage(MSG*) -- retail (RVA 0x67100) is a large
// switch on pMsg->message.  Its arms reach the CFrameImpl handlers
// (ProcessKeyboard 0x63710, ProcessMouseClick 0x63a10, ProcessMouseMove
// 0x64110, ProcessMouseWheel 0x64210, OnShowPopupMenu 0x64300, IsHelpKey
// 0x64850), the ribbon bar at this+0x370 (CMFCRibbonBar::OnSysKeyDown 0xe3580 /
// OnSysKeyUp 0xe3710), CFullScreenImpl::RestoreState (0x69830),
// CSmartDockingManager::CauseCancelMode (0x132390),
// CMFCToolBar::RedrawUnderlines (0x15b970) and the accessibility bookkeeping
// around afxGlobalData -- and, for every message the switch does not claim and
// as the fall-through of the claimed ones, the base
// CFrameWnd::PreTranslateMessage (0x18029ceb0).  Only that base delegation is
// reproduced: CFrameImpl and the ribbon bar are not modelled, so no arm that
// depends on them can be entered.  (The callee list above was read off the
// call/jmp targets of the whole function; it is not a claim that every arm was
// individually traced.)
// Symbol: ?PreTranslateMessage@CFrameWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWndEx__UEAAHPEAUtagMSG___Z(
    CFrameWndEx* pThis, MSG* pMsg) {
    if (!pThis) return FALSE;
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// CFrameWndEx::RecalcLayout(BOOL) -- retail (RVA 0x68180):
//     if (this->[+0x1a0] != 0) return;                 // re-entrancy guard
//     int nWas = this->[+0x220];   // read as 0x30(this+0x1f0): +0x220 on the
//                                  // frame IS m_Impl+0x30, same 4 bytes
//     this->[+0x1a0] = 1;  this->[+0x220] = 0;
//     COleClientItem* pItem = GetInPlaceActiveItem();  // own vtable +0x3a8
//     if (pItem && pItem->[+0xa8] && pItem->[+0x90] == 4) {
//         this->[+0x220] = 1;
//         this->[+0x224] = (GetStyle() & WS_CAPTION /*0xc00000*/) != 0;
//     }
//     if (this->[+0x1e4] == 0) {                       // not minimized
//         if (m_dockManager.[+0x208] == 0 && this->[+0x120] == 0) {
//             m_dockManager.RecalcLayout(bNotify);     // CDM vtable +0x78
//         } else if (m_pViewActive /*this+0x170*/ is a CPreviewViewEx) {
//             m_dockManager.RecalcLayout(bNotify);
//             m_pViewActive->SetWindowPos(NULL, this->[+0x548], this->[+0x54c],
//                                         w, h, SWP_NOZORDER|SWP_NOACTIVATE);
//             goto done;                               // no AdjustClientArea
//         } else if (bNotify && this->[+0x120] != 0) {
//             ActiveItemRecalcLayout();                // 0x180068370
//             goto done;
//         } else {
//             this->[+0x1a0] = 0;
//             CFrameWnd::RecalcLayout(bNotify);        // 0x1802a0200
//         }
//         AdjustClientArea();                          // own vtable +0x3a0
//     }
// done:
//     this->[+0x1a0] = 0;
//     if (nWas != this->[+0x220]) { ModifyStyle adds or removes WS_CAPTION;
//         m_Impl.OnChangeVisualManager(); SetWindowPos(...SWP_FRAMECHANGED...); }
// Almost every discriminator here (the guard at +0x1a0, the in-place item at
// +0x120, the dock-site count at CDockingManager+0x208, the preview view, the
// in-place-caption bookkeeping at +0x220/+0x224) is an unmodelled member.
// DEVIATION, deliberately: OpenMFC calls BOTH CDockingManager::RecalcLayout and
// CFrameWnd::RecalcLayout, where retail picks exactly one branch.  Retail can
// take the docking-manager-only branch because its CDockingManager lays the
// whole frame out; OpenMFC's does not -- its control bars and status bar are
// positioned by CFrameWnd::RecalcLayout -- so dropping the base call would
// leave a CFrameWndEx frame with no layout at all.
// Symbol: ?RecalcLayout@CFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(CFrameWndEx* pThis, int bNotify) {
    if (!pThis) return;
    CDockingManager* pDock = pThis->GetDockingManager();
    if (pDock) pDock->RecalcLayout();
    impl__RecalcLayout_CFrameWnd__UEAAXH_Z(pThis, bNotify);
    impl__AdjustClientArea_CFrameWndEx__MEAAXXZ(pThis);
}

// CFrameWndEx::RemovePaneFromDockManager(CBasePane*, BOOL, BOOL, BOOL, CBasePane*) --
// RVA 0x67db0 (mfc140u) adds 0x380 to this and tail-jumps to the docking-manager
// operation with the original five arguments. OpenMFC stores the manager via an
// accessor rather than inline at that retail offset, so route through it. DEVIATION:
// GetDockingManager() lazily creates the manager, and OpenMFC's manager thunk
// currently ignores the policy/replacement arguments after receiving them.
// Symbol: ?RemovePaneFromDockManager@CFrameWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    CFrameWndEx* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout,
    int bAutoHide, CBasePane* pBarReplacement) {
    if (!pThis) return;
    impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
        pThis->GetDockingManager(), pPane, bDestroy, bAdjustLayout, bAutoHide,
        pBarReplacement);
}

// CFrameWndEx::ShowPane(CBasePane*, BOOL, BOOL, BOOL) -- the shared retail body
// at RVA 0x68050 (mfc140u) calls the pane's vtable slot +0x458 with all three
// BOOL arguments; this pointer is unused. Use OpenMFC's verified base-pane
// thunk; it matches the built-in CDockablePane forwarder but does not dispatch
// client-side overrides as retail does. The base thunk also currently ignores
// bDelay/bActivate. The null guard is a safety deviation (retail dereferences pBar).
// Symbol: ?ShowPane@CFrameWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_CFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bShow, int bDelay, int bActivate) {
    if (!pBar) return;
    impl__ShowPane_CBasePane__UEAAXHHH_Z(pBar, bShow, bDelay, bActivate);
    // The space of a caption bar goes to the client area, and comes back.
    if (pThis && !bDelay && pBar->IsKindOf(RUNTIME_CLASS(CMFCCaptionBar)))
        impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z(pThis, nullptr);
}

// CFrameWndEx::ShowPopupMenu(CMFCPopupMenu*) -- retail entry RVA 0x67570
// (mfc140u): call CFrameImpl::OnShowPopupMenu on this+0x1f0 (entry RVA
// 0x64300, mfc140u) and return FALSE if it rejects; a nonzero dword at popup
// +0x1670 returns TRUE; otherwise call the frame's OnShowPopupMenu virtual at
// vtable byte offset +0x3b0. OpenMFC's own CMFCPopupMenu allocation is only
// 0x238 bytes, so reading +0x1670 would be out of bounds; this implementation
// omits that gate and safely invokes the frame handler instead.
// Symbol: ?ShowPopupMenu@CFrameWndEx@@IEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__ShowPopupMenu_CFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    if (!pThis) return FALSE;
    if (!impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(
            CFrameWndExImplToken(pThis), pMenuPopup, pThis)) {
        return FALSE;
    }
    return impl__OnShowPopupMenu_CFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z(pThis, pMenuPopup);
}

// Symbol: ?WinHelpW@CFrameWndEx@@UEAAX_KI@Z
extern "C" void MS_ABI impl__WinHelpW_CFrameWndEx__UEAAX_KI_Z(
    CFrameWndEx* pThis, unsigned __int64 dwData, unsigned int nCmd) {
    if (!pThis) return;
    if (!dwData && pThis->m_bContextHelp) impl__OnContextHelp_CFrameWndEx__QEAAXXZ(pThis);
    else impl__WinHelpW_CWnd__UEAAX_KI_Z(pThis, dwData, nCmd);
}

extern "C" void MS_ABI impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(void*, void*, unsigned int);
BOOL CFrameWndEx::OnShowCustomizePane(CMFCPopupMenu* menu, UINT toolbar) {
    impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(CFrameWndExImplToken(this), menu, toolbar);
    return TRUE;
}
