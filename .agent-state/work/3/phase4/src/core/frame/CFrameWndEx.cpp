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
#include "detail/VirtualCall.h"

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


namespace {
constexpr UINT idleUpdateCmdUI = 0x0363;    // WM_IDLEUPDATECMDUI (afxpriv.h)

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
extern "C" int MS_ABI impl__IsHelpKey_CFrameImpl__KAHPEAUtagMSG___Z(MSG* lpMsg);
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
extern "C" int MS_ABI impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(COleClientItem*, const RECT*, const RECT*);
extern "C" void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern "C" unsigned int impl__AFX_WM_POSTSETPREVIEWFRAME__3IA;
extern "C" void MS_ABI impl__UpdateCaption_CFrameImpl__IEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__OnIdleUpdateCmdUI_CFrameWnd__IEAAXXZ(CFrameWnd* pThis);
extern "C" void MS_ABI impl__OnClosePopupMenu_CDockingManager__QEAAXXZ(CDockingManager* manager);
extern "C" int MS_ABI impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(CDockingManager*, CFrameWnd*);
extern "C" void MS_ABI impl__ShowPane_CFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(CFrameWndEx*, CBasePane*, int, int, int);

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
// Symbol: ?OnShowPopupMenu@CFrameWndEx@@UEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__OnShowPopupMenu_CFrameWndEx__UEAAHPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    return !pThis || impl__OnShowPopupMenu_CFrameImpl__IEAAHPEAVCMFCPopupMenu__PEAVCFrameWnd___Z(&pThis->m_Impl, pMenuPopup, pThis);
}
// Symbol: ?OnClosePopupMenu@CFrameWndEx@@UEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__OnClosePopupMenu_CFrameWndEx__UEAAXPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    if (pThis) impl__OnClosePopupMenu_CDockingManager__QEAAXXZ(&pThis->m_dockManager);
}
// Symbol: ?OnShowPanes@CFrameWndEx@@UEAAHH@Z
extern "C" int MS_ABI impl__OnShowPanes_CFrameWndEx__UEAAHH_Z(CFrameWndEx* pThis, int bShow) {
    if (!pThis) return FALSE;
    const BOOL result = pThis->m_dockManager.ShowPanes(bShow);
    pThis->AdjustDockingLayout(nullptr);
    return result;
}
// Symbol: ?OnToolbarCreateNew@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarCreateNew_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    return reinterpret_cast<LRESULT>(impl__CreateNewToolBar_CFrameImpl__IEAAPEBVCMFCToolBar__PEB_W_Z(
        &pThis->m_Impl, reinterpret_cast<const wchar_t*>(lParam)));
}
// Symbol: ?ActiveItemRecalcLayout@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__ActiveItemRecalcLayout_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    if (auto* item = pThis->GetInPlaceActiveItem()) impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(item, nullptr, nullptr);
    pThis->AdjustClientArea();
}
// Symbol: ?AddDockSite@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__AddDockSite_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {

}
// Symbol: ?AdjustClientArea@CFrameWndEx@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustClientArea_CFrameWndEx__MEAAXXZ(CFrameWndEx* pThis) {
    if (pThis) openmfc::detail::mfccore::AdjustDockedFrameClient(&pThis->m_dockManager);
}
// Symbol: ?DockPane@CFrameWndEx@@QEAAXPEAVCBasePane@@IPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__DockPane_CFrameWndEx__QEAAXPEAVCBasePane__IPEBUtagRECT___Z(
    CFrameWndEx* pThis, CBasePane* pBar, unsigned int nDockBarID, const RECT* lpRect) {
    if (pThis && pBar) pThis->m_dockManager.DockPane(pBar, nDockBarID, lpRect);
}
// Symbol: ?DockPaneLeftOf@CFrameWndEx@@QEAAHPEAVCPane@@0@Z
extern "C" int MS_ABI impl__DockPaneLeftOf_CFrameWndEx__QEAAHPEAVCPane__0_Z(
    CFrameWndEx* pThis, CPane* pBarToDock, CPane* pBar) {
    return pThis && impl__DockPaneLeftOf_CDockingManager__QEAAHPEAVCPane__0_Z(&pThis->m_dockManager, pBarToDock, pBar);
}
// Symbol: ?EnableAutoHidePanes@CFrameWndEx@@QEAAHK@Z
extern "C" int MS_ABI impl__EnableAutoHidePanes_CFrameWndEx__QEAAHK_Z(
    CFrameWndEx* pThis, unsigned long dwAlignment) {
    return pThis && impl__EnableAutoHidePanes_CDockingManager__QEAAHK_Z(&pThis->m_dockManager, dwAlignment);
}
// Symbol: ?InsertPane@CFrameWndEx@@QEAAHPEAVCBasePane@@0H@Z
extern "C" int MS_ABI impl__InsertPane_CFrameWndEx__QEAAHPEAVCBasePane__0H_Z(
    CFrameWndEx* pThis, CBasePane* pPane, CBasePane* pTarget, int nInsertAfter) {
    return pThis && pPane && impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
        &pThis->m_dockManager, pPane, pTarget, nInsertAfter);
}
// Symbol: ?AddPane@CFrameWndEx@@QEAAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bSelect) {
    if (!pThis || !pBar) return FALSE;
    // A ribbon status bar is a ribbon bar as well.
    if (pBar->IsKindOf(impl__GetThisClass_CMFCRibbonStatusBar__SAPEAUCRuntimeClass__XZ()))
        openmfc_CFrameImpl_SetRibbonStatusBar(&pThis->m_Impl, pBar);
    else if (pBar->IsKindOf(impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ()))
        openmfc_CFrameImpl_SetRibbonBar(&pThis->m_Impl, static_cast<CMFCRibbonBar*>(pBar));
    return impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
        pThis->GetDockingManager(), pBar, bSelect, FALSE, FALSE);
}
// Symbol: ?GetPane@CFrameWndEx@@QEAAPEAVCBasePane@@I@Z
extern "C" CBasePane* MS_ABI impl__GetPane_CFrameWndEx__QEAAPEAVCBasePane__I_Z(
    CFrameWndEx* pThis, unsigned int nID) {
    return pThis ? pThis->m_dockManager.FindPaneByID(nID, TRUE) : nullptr;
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
    pThis->m_dockManager.AdjustDockingLayout(static_cast<HDWP>(pParam));
    pThis->AdjustClientArea();
}
// Symbol: ?OnExitSizeMove@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnExitSizeMove_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    pThis->m_dockManager.FixupVirtualRects();
    pThis->RecalcLayout(TRUE);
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
        impl__DeactivateMenu_CFrameImpl__IEAAXXZ(&pThis->m_Impl);
}
// Symbol: ?OnActivateApp@CFrameWndEx@@QEAAXHK@Z
extern "C" void MS_ABI impl__OnActivateApp_CFrameWndEx__QEAAXHK_Z(
    CFrameWndEx* pThis, int bActive, unsigned long dwThreadID) {
    (void)dwThreadID;
    if (!pThis) return;
    openmfc::detail::Virtual<24>(impl__OnActivateFrame_CDockingManager__UEAAXH_Z)(pThis->GetDockingManager(), bActive);
    impl__OnActivateApp_CFrameImpl__IEAAXH_Z(&pThis->m_Impl, bActive);
}
// Symbol: ?OnClose@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnClose_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    if (auto* preview = pThis->m_pPrintPreviewFrame) {
        pThis->m_pPrintPreviewFrame = nullptr;
        ::SendMessageW(preview->GetSafeHwnd(), WM_COMMAND, 0xe300, 0);
        return;
    }
    if (auto* active = openmfc::detail::Virtual<117>(impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ)(pThis))
        impl__Deactivate_COleClientItem__QEAAXXZ(active);
    impl__OnCloseFrame_CFrameImpl__IEAAXXZ(&pThis->m_Impl);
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
        if (impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(&pThis->m_Impl, VK_ESCAPE, nullptr)) return TRUE;
        auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
        if (tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, id)) return TRUE;
    }
    return !impl__m_bCustomizeMode_CMFCToolBar__1HA &&
        impl__OnCommand_CFrameWnd__MEAAH_K_J_Z(pThis, wParam, lParam);
}
// Symbol: ?OnCompositionChanged@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnCompositionChanged_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (pThis) impl__OnCompositionChanged_CFrameImpl__IEAAXXZ(&pThis->m_Impl);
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
    impl__Create_CDockingManager__QEAAHPEAVCFrameWnd___Z(&pThis->m_dockManager, pThis);
    pThis->m_Impl.m_pDockManager = &pThis->m_dockManager;
    if (impl__OnCreate_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, pCreateStruct) == -1) return -1;
    pThis->m_Impl.m_bHasBorder = (pCreateStruct->style & WS_BORDER) != 0;
    impl__AddFrame_CFrameImpl__SAXPEAVCFrameWnd___Z(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(&pThis->m_Impl);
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
    auto* ribbon = openmfc::detail::frame::GetRibbon(&pThis->m_Impl);
    return ribbon && impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
        ribbon, pDC, pButton, rectImage);
}
// Symbol: ?OnGetMinMaxInfo@CFrameWndEx@@QEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CFrameWndEx__QEAAXPEAUtagMINMAXINFO___Z(
    CFrameWndEx* pThis, MINMAXINFO* lpMMI) {
    if (!pThis || !lpMMI) return;
    if (openmfc::detail::frame::IsFullScreen(&pThis->m_Impl)) {
        openmfc::detail::frame::ApplyFullScreenBounds(&pThis->m_Impl, lpMMI);
        return;
    }
    impl__OnGetMinMaxInfo_CFrameImpl__IEAAXPEAUtagMINMAXINFO___Z(&pThis->m_Impl, lpMMI);
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?OnChangeVisualManager@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (pThis) impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(&pThis->m_Impl);
    return 0;
}
// Symbol: ?OnIdleUpdateCmdUI@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    impl__OnIdleUpdateCmdUI_CFrameWnd__IEAAXXZ(pThis);
    impl__SendMessageToMiniFrames_CDockingManager__QEAAHI_K_J_Z(&pThis->m_dockManager, idleUpdateCmdUI, wParam, lParam);
    return 0;
}
// Symbol: ?OnLButtonDown@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nFlags, unsigned long long pt) {
    (void)nFlags;
    if (!pThis) return;
    impl__OnLButtonDown_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, static_cast<long long>(pt));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}
// Symbol: ?GetInPlaceActiveItem@CFrameWndEx@@MEAAPEAVCOleClientItem@@XZ
extern "C" COleClientItem* MS_ABI impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ(
    CFrameWndEx* pThis) {
    auto* frame = pThis ? pThis->GetActiveFrame() : nullptr;
    auto* view = frame ? frame->GetActiveView() : nullptr;
    auto* document = view ? view->GetDocument() : nullptr;
    if (!document || !document->IsKindOf(impl__GetThisClass_COleDocument__SAPEAUCRuntimeClass__XZ())) return nullptr;
    return static_cast<COleClientItem*>(
        impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z(static_cast<COleDocument*>(document), view));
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
    auto* pane = openmfc::detail::Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(
        GetDockingManager(), ui->m_nID, TRUE);
    if (pane) ui->SetCheck((pane->GetStyle() & WS_VISIBLE) != 0);
    else ui->ContinueRouting();
}
CFrameWndEx::CFrameWndEx() : m_Impl(this), m_dockManager(this) {}
CFrameWndEx::~CFrameWndEx() = default;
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
    impl__OnLButtonUp_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnMenuChar@CFrameWndEx@@QEAA_JIIPEAVCMenu@@@Z
extern "C" __int64 MS_ABI impl__OnMenuChar_CFrameWndEx__QEAA_JIIPEAVCMenu___Z(
    CFrameWndEx* pThis, unsigned int nChar, unsigned int nFlags, CMenu* pMenu) {
    if (!pThis) return 0;
    if (impl__OnMenuChar_CFrameImpl__IEAAHI_Z(&pThis->m_Impl, nChar)) return 0xffff0002u;
    return impl__OnMenuChar_CFrameWnd__IEAA_JIIPEAVCMenu___Z(pThis, nChar, nFlags, pMenu);
}

// Symbol: ?OnMouseMove@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__OnMouseMove_CFrameImpl__IEAAXVCPoint___Z(&pThis->m_Impl, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnMoveMiniFrame@CFrameWndEx@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OnMoveMiniFrame_CFrameWndEx__UEAAHPEAVCWnd___Z(
    CFrameWndEx* pThis, CWnd* pFrame) {
    return pThis && pThis->m_dockManager.OnMoveMiniFrame(pFrame);
}

// Symbol: ?OnNcActivate@CFrameWndEx@@QEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CFrameWndEx__QEAAHH_Z(CFrameWndEx* pThis, int bActive) {
    if (!pThis || impl__OnNcActivate_CFrameImpl__IEAAHH_Z(&pThis->m_Impl, bActive)) return TRUE;
    return impl__OnNcActivate_CFrameWnd__IEAAHH_Z(pThis, bActive);
}

// Symbol: ?OnNcCalcSize@CFrameWndEx@@QEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CFrameWndEx__QEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CFrameWndEx* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (pThis && !impl__OnNcCalcSize_CFrameImpl__IEAAHHPEAUtagNCCALCSIZE_PARAMS___Z(
            &pThis->m_Impl, bCalcValidRects, lpncsp)) (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcHitTest@CFrameWndEx@@QEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CFrameWndEx__QEAA_JVCPoint___Z(
    CFrameWndEx* pThis, CPoint point) {
    if (!pThis) return 0;
    const auto hit = impl__OnNcHitTest_CFrameImpl__IEAAIVCPoint___Z(&pThis->m_Impl, PackPoint(point));
    return hit ? hit : impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcMouseMove@CFrameWndEx@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CFrameWndEx__QEAAXIVCPoint___Z(
    CFrameWndEx* pThis, unsigned int nHitTest, CPoint point) {
    if (!pThis) return;
    impl__OnNcMouseMove_CFrameImpl__IEAAXIVCPoint___Z(&pThis->m_Impl, nHitTest, PackPoint(point));
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnNcPaint@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (pThis && !impl__OnNcPaint_CFrameImpl__IEAAHXZ(&pThis->m_Impl))
        (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnPaneCheck@CFrameWndEx@@QEAAHI@Z
extern "C" int MS_ABI impl__OnPaneCheck_CFrameWndEx__QEAAHI_Z(
    CFrameWndEx* pThis, unsigned int nID) {
    auto* pane = pThis ? pThis->m_dockManager.FindPaneByID(nID, TRUE) : nullptr;
    if (!pane) return FALSE;
    impl__ShowPane_CFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(pThis, pane, !(pane->GetStyle() & WS_VISIBLE), FALSE, FALSE);
    return TRUE;
}

// Symbol: ?OnPostPreviewFrame@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPostPreviewFrame_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    return 0;
}

// Symbol: ?OnPowerBroadcast@CFrameWndEx@@QEAAII_J@Z
extern "C" unsigned int MS_ABI impl__OnPowerBroadcast_CFrameWndEx__QEAAII_J_Z(
    CFrameWndEx* pThis, unsigned int nPowerEvent, __int64 nEventData) {
    if (!pThis) return 0;
    const auto result = static_cast<UINT>(impl__Default_CWnd__IEAA_JXZ(pThis));
    // The graphics resources may be lost after a sleep.
    if (nPowerEvent == PBT_APMRESUMESUSPEND) impl__Resume_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    return result;
}

// Symbol: ?OnSetMenu@CFrameWndEx@@IEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__OnSetMenu_CFrameWndEx__IEAAHPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenu) {
    return pThis && openmfc::detail::frame::SetMenu(&pThis->m_Impl, hMenu, false);
}

// Symbol: ?OnSetMenu@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetMenu_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    return impl__OnSetMenu_CFrameWndEx__IEAAHPEAUHMENU_____Z(pThis, reinterpret_cast<HMENU>(wParam));
}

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

    impl__SetPrintPreviewMode_CDockingManager__QEAAXHPEAUCPrintPreviewState___Z(&m_dockManager, preview, state);
    int saved = 0;
    if (state) memcpy(&saved, reinterpret_cast<BYTE*>(state) + 0x10, sizeof(saved));
    CFrameWnd::OnSetPreviewMode(preview, state);
    if (state) memcpy(reinterpret_cast<BYTE*>(state) + 0x10, &saved, sizeof(saved));
    openmfc::detail::Virtual<114>(impl__AdjustDockingLayout_CFrameWndEx__UEAAXPEAX_Z)(this, nullptr);
    openmfc::detail::Virtual<96>(impl__RecalcLayout_CFrameWndEx__UEAAXH_Z)(this, TRUE);
    auto* ribbon = openmfc::detail::frame::GetRibbon(&m_Impl);
    if (ribbon && ribbon->m_bReplaceFrameCaption)
        ::PostMessageW(m_hWnd, impl__AFX_WM_POSTSETPREVIEWFRAME__3IA, preview, 0);
}

// Symbol: ?OnSetText@CFrameWndEx@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CFrameWndEx__QEAAHPEB_W_Z(
    CFrameWndEx* pThis, const wchar_t* lpszText) {
    if (!pThis) return FALSE;
    const auto result = static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
    impl__OnSetText_CFrameImpl__IEAAXPEB_W_Z(&pThis->m_Impl, lpszText);
    return result;
}

// Symbol: ?OnSize@CFrameWndEx@@QEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CFrameWndEx__QEAAXIHH_Z(
    CFrameWndEx* pThis, unsigned int nType, int cx, int cy) {
    if (!pThis) return;
    if (openmfc::detail::frame::HasOwnerDrawnCaption(&pThis->m_Impl)) {
        CRect bounds;
        ::GetWindowRect(pThis->m_hWnd, bounds);
        WINDOWPOS resized{pThis->m_hWnd, nullptr, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_FRAMECHANGED};
        impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(&pThis->m_Impl, &resized);
        impl__UpdateCaption_CFrameImpl__IEAAXXZ(&pThis->m_Impl);
    }
    pThis->m_bIsMinimized = nType == SIZE_MINIMIZED;
    impl__OnSize_CFrameWnd__IEAAXIHH_Z(pThis, nType, cx, cy);
    // The borders are different in a maximized window.
    const bool wasMaximized = pThis->m_bWasMaximized != FALSE;
    pThis->m_bWasMaximized = nType == SIZE_MAXIMIZED;
    if (pThis->m_bIsMinimized) return;
    if (pThis->m_bWasMaximized || wasMaximized) pThis->RecalcLayout(TRUE);
    else pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?OnSizing@CFrameWndEx@@QEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CFrameWndEx__QEAAXIPEAUtagRECT___Z(
    CFrameWndEx* pThis, unsigned int nSide, RECT* lpRect) {
    if (!pThis) return;
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->AdjustDockingLayout(nullptr);
}

// Symbol: ?OnSysColorChange@CFrameWndEx@@QEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CFrameWndEx__QEAAXXZ(CFrameWndEx* pThis) {
    if (!pThis) return;
    impl__OnSysColorChange_CWnd__IEAAXXZ(pThis);
    impl__OnChangeVisualManager_CFrameImpl__QEAAXXZ(&pThis->m_Impl);
    HWND hWnd = pThis->GetSafeHwnd();
    if (hWnd) ::SetWindowRgn(hWnd, nullptr, TRUE);
}

// Symbol: ?OnToolbarContextMenu@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarContextMenu_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    return 1;
}

// Symbol: ?OnToolbarDelete@CFrameWndEx@@QEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnToolbarDelete_CFrameWndEx__QEAA_J_K_J_Z(
    CFrameWndEx* pThis, unsigned __int64 wParam, __int64 lParam) {
    return pThis && impl__DeleteToolBar_CFrameImpl__IEAAHPEAVCMFCToolBar___Z(&pThis->m_Impl, reinterpret_cast<void*>(lParam));
}

// Symbol: ?OnUpdateFrameMenu@CFrameWndEx@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__OnUpdateFrameMenu_CFrameWndEx__UEAAXPEAUHMENU_____Z(
    CFrameWndEx* pThis, HMENU hMenuAlt) {
    if (pThis) pThis->CFrameWndEx::OnUpdateFrameMenu(hMenuAlt);
}

void CFrameWndEx::OnUpdateFrameMenu(HMENU hMenuAlt) {
    CFrameWnd::OnUpdateFrameMenu(hMenuAlt);
    if (!openmfc::detail::frame::HasVisibleMenuBar(&m_Impl)) return;
    auto* item = openmfc::detail::Virtual<117>(impl__GetInPlaceActiveItem_CFrameWndEx__MEAAPEAVCOleClientItem__XZ)(this);
    SetMenu(item && impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(item)
        ? CMenu::FromHandle(hMenuAlt) : nullptr);
}

// Symbol: ?OnUpdateFrameTitle@CFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__OnUpdateFrameTitle_CFrameWndEx__UEAAXH_Z(
    CFrameWndEx* pThis, int bAddToTitle) {
    if (!pThis) return;
    const bool repaint = ::IsWindowVisible(pThis->m_hWnd) &&
        openmfc::detail::frame::HasOwnerDrawnCaption(&pThis->m_Impl);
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
        impl__OnWindowPosChanging_CFrameImpl__IEAAXPEAUtagWINDOWPOS___Z(&pThis->m_Impl, lpwndpos);
    (void)impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?PaneFromPoint@CFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@H_NPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CFrameWndEx__QEBAPEAVCBasePane__VCPoint__H_NPEAUCRuntimeClass___Z(
    const CFrameWndEx* pThis, CPoint point, int nSensitivity, bool bExactBar,
    CRuntimeClass* pRTCBarType) {
    return pThis ? pThis->m_dockManager.PaneFromPoint(point, nSensitivity, bExactBar, pRTCBarType, FALSE, nullptr) : nullptr;
}

// Symbol: ?PaneFromPoint@CFrameWndEx@@QEBAPEAVCBasePane@@VCPoint@@HAEAKPEAUCRuntimeClass@@@Z
extern "C" CBasePane* MS_ABI impl__PaneFromPoint_CFrameWndEx__QEBAPEAVCBasePane__VCPoint__HAEAKPEAUCRuntimeClass___Z(
    const CFrameWndEx* pThis, CPoint point, int nSensitivity, unsigned long& dwAlignment,
    CRuntimeClass* pRTCBarType) {
    return pThis ? pThis->m_dockManager.PaneFromPoint(point, nSensitivity, dwAlignment, pRTCBarType, nullptr) : nullptr;
}

// Symbol: ?PreCreateWindow@CFrameWndEx@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CFrameWndEx__MEAAHAEAUtagCREATESTRUCTW___Z(
    CFrameWndEx* pThis, CREATESTRUCTW& cs) {
    if (!pThis) return FALSE;
    pThis->m_Impl.m_pDockManager = &pThis->m_dockManager;
    impl__RestorePosition_CFrameImpl__IEAAXAEAUtagCREATESTRUCTW___Z(&pThis->m_Impl, &cs);
    return impl__PreCreateWindow_CFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}

// Symbol: ?PreTranslateMessage@CFrameWndEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CFrameWndEx__UEAAHPEAUtagMSG___Z(
    CFrameWndEx* pThis, MSG* pMsg) {
    if (!pThis) return FALSE;
    if (pMsg && pMsg->message == WM_KEYDOWN) {
        // The help key works in menus and controls, too.
        BOOL accelerators = TRUE;
        if (!impl__IsHelpKey_CFrameImpl__KAHPEAUtagMSG___Z(pMsg) &&
            impl__ProcessKeyboard_CFrameImpl__IEAAHHPEAH_Z(&pThis->m_Impl, static_cast<int>(pMsg->wParam), &accelerators)) return TRUE;
        if (!accelerators) return FALSE;
    } else if (pMsg && openmfc::detail::frame::HandleFrameInput(&pThis->m_Impl, *pMsg)) {
        return TRUE;
    }
    return impl__PreTranslateMessage_CFrameWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Symbol: ?RecalcLayout@CFrameWndEx@@UEAAXH@Z
extern "C" void MS_ABI impl__RecalcLayout_CFrameWndEx__UEAAXH_Z(CFrameWndEx* pThis, int bNotify) {
    if (!pThis || !pThis->m_hWnd) return;
    pThis->GetInPlaceActiveItem();    // a program that overrides it expects the call with each layout
    pThis->CFrameWnd::RecalcLayout(bNotify);
    pThis->m_dockManager.RecalcLayout(bNotify);
    pThis->AdjustClientArea();
}

// Symbol: ?RemovePaneFromDockManager@CFrameWndEx@@QEAAXPEAVCBasePane@@HHH0@Z
extern "C" void MS_ABI impl__RemovePaneFromDockManager_CFrameWndEx__QEAAXPEAVCBasePane__HHH0_Z(
    CFrameWndEx* pThis, CBasePane* pPane, int bDestroy, int bAdjustLayout,
    int bAutoHide, CBasePane* pBarReplacement) {
    if (pThis && pPane)
        impl__RemovePaneFromDockManager_CDockingManager__QEAAXPEAVCBasePane__HHH0_Z(
            &pThis->m_dockManager, pPane, bDestroy, bAdjustLayout, bAutoHide, pBarReplacement);
}

// Symbol: ?ShowPane@CFrameWndEx@@QEAAXPEAVCBasePane@@HHH@Z
extern "C" void MS_ABI impl__ShowPane_CFrameWndEx__QEAAXPEAVCBasePane__HHH_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bShow, int bDelay, int bActivate) {
    if (!pThis || !pBar) return;
    pBar->ShowPane(bShow, bDelay, bActivate);
    // A program that overrides the layout learns that a toolbar needs space.
    if (bShow && !bDelay && pBar->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) && !pBar->IsKindOf(RUNTIME_CLASS(CMFCMenuBar)))
        pThis->RecalcLayout(TRUE);
}

// Symbol: ?ShowPopupMenu@CFrameWndEx@@IEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__ShowPopupMenu_CFrameWndEx__IEAAHPEAVCMFCPopupMenu___Z(
    CFrameWndEx* pThis, CMFCPopupMenu* pMenuPopup) {
    return !pThis || pThis->OnShowPopupMenu(pMenuPopup);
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
    impl__AddDefaultButtonsToCustomizePane_CFrameImpl__IEAAXPEAVCMFCPopupMenu__I_Z(&m_Impl, menu, toolbar);
    return TRUE;
}
