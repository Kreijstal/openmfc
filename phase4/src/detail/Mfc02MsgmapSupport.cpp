#include "Mfc02MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"
extern "C" void MS_ABI impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(CMFCBaseTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnRButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(CMFCBaseTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(CMFCBaseTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(CMFCBaseTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CMFCBaseTabCtrl__IEAAXIVCPoint___Z(CMFCBaseTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ(CMFCBaseTabCtrl*);
extern "C" void MS_ABI impl__OnDestroy_CMFCBaseTabCtrl__IEAAXXZ(CMFCBaseTabCtrl*);
extern "C" int MS_ABI impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCBaseTabCtrl*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCBaseTabCtrl__IEAAXXZ(CMFCBaseTabCtrl*);
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCBaseTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(CMFCBaseTabCtrl*, WINDOWPOS*);
extern "C" int MS_ABI impl__OnNeedTipText_CMFCBaseTabCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(CMFCBaseTabCtrl*, UINT, NMHDR*, LRESULT*);
extern "C" void impl__OnNcDestroy_CMFCAutoHideBar__IEAAXXZ();

extern const AFX_MSGMAP_ENTRY CMFCAcceleratorKeyAssignCtrlEntries[];   // featurepack/customize/CMFCAcceleratorKeyAssignCtrl.cpp

const AFX_MSGMAP* AFXAPI gbm_CMFCColorButton() { return &classCMFCButton_msgmap; }
namespace openmfc { namespace detail { namespace mfc02msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc02Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCAcceleratorKeyAssignCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCAutoHideBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCBaseTabCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCBaseToolBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCButton() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCCaptionBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCColorBar() { return impl__GetThisMessageMap_CMFCPopupMenuBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCAcceleratorKeyAssignCtrl_msgmap = { gbm_CMFCAcceleratorKeyAssignCtrl, CMFCAcceleratorKeyAssignCtrlEntries };
namespace {
using ThisClass = CMFCAutoHideBar;
const AFX_MSGMAP_ENTRY autoHideBarEntries[] = {
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_PAINT()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONDOWN()
    ON_WM_TIMER()
    OPENMFC_MAP_ENTRY(WM_MOUSELEAVE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnMouseLeave)
    OPENMFC_EXPORTED_HANDLER(WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CMFCAutoHideBar__IEAAXXZ)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCAutoHideBar_msgmap = { gbm_CMFCAutoHideBar, autoHideBarEntries };
namespace {
const AFX_MSGMAP_ENTRY CMFCBaseTabCtrlEntries[] = {
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_RBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CMFCBaseTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCBaseTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCBaseTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCBaseTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCBaseTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCBaseTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCBaseTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMFCBaseTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CMFCBaseTabCtrl__IEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, static_cast<WORD>(TTN_NEEDTEXTW), 0, 0, AfxSigNotify_EX, impl__OnNeedTipText_CMFCBaseTabCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCBaseTabCtrl_msgmap = { gbm_CMFCBaseTabCtrl, CMFCBaseTabCtrlEntries };
const AFX_MSGMAP classCMFCBaseToolBar_msgmap = { gbm_CMFCBaseToolBar, g_emptyMsgEntries_Mfc02Msgmap };
const AFX_MSGMAP classCMFCButton_msgmap = { gbm_CMFCButton, g_emptyMsgEntries_Mfc02Msgmap };
const AFX_MSGMAP classCMFCCaptionBar_msgmap = { gbm_CMFCCaptionBar, g_emptyMsgEntries_Mfc02Msgmap };
const AFX_MSGMAP classCMFCColorBar_msgmap = { gbm_CMFCColorBar, g_emptyMsgEntries_Mfc02Msgmap };
const AFX_MSGMAP classCMFCColorButton_msgmap = { gbm_CMFCColorButton, g_emptyMsgEntries_Mfc02Msgmap };
} } }  // namespace openmfc::detail::mfc02msgmap
