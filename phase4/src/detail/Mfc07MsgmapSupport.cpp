#include "Mfc07MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"

extern "C" void MS_ABI impl__OnLButtonDown_CMFCTabCtrl__IEAAXIVCPoint___Z(CMFCTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCTabCtrl__IEAAXIVCPoint___Z(CMFCTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCTabCtrl__IEAAXIVCPoint___Z(CMFCTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnMouseMove_CMFCTabCtrl__IEAAXIVCPoint___Z(CMFCTabCtrl*, UINT, CPoint);
extern "C" void MS_ABI impl__OnCancelMode_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" void MS_ABI impl__OnDestroy_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" int MS_ABI impl__OnCreate_CMFCTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCTabCtrl*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__OnSysColorChange_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" void MS_ABI impl__OnWindowPosChanged_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(CMFCTabCtrl*, WINDOWPOS*);
extern "C" void MS_ABI impl__OnPaint_CMFCTabCtrl__IEAAXXZ(CMFCTabCtrl*);
extern "C" void MS_ABI impl__OnSize_CMFCTabCtrl__IEAAXIHH_Z(CMFCTabCtrl*, UINT, int, int);
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCTabCtrl__IEAAHPEAVCDC___Z(CMFCTabCtrl*, CDC*);
extern "C" void MS_ABI impl__OnHScroll_CMFCTabCtrl__IEAAXIIPEAVCScrollBar___Z(CMFCTabCtrl*, UINT, UINT, CScrollBar*);
extern "C" int MS_ABI impl__OnSetCursor_CMFCTabCtrl__IEAAHPEAVCWnd__II_Z(CMFCTabCtrl*, CWnd*, UINT, UINT);
extern "C" void MS_ABI impl__OnSettingChange_CMFCTabCtrl__IEAAXIPEB_W_Z(CMFCTabCtrl*, UINT, const wchar_t*);
extern "C" void MS_ABI impl__OnSetFocus_CMFCTabCtrl__IEAAXPEAVCWnd___Z(CMFCTabCtrl*, CWnd*);
extern "C" void MS_ABI impl__OnWindowPosChanging_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z(CMFCTabCtrl*, WINDOWPOS*);
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CMFCTabCtrl__IEAA_J_K_J_Z(CMFCTabCtrl*, WPARAM, LPARAM);
namespace openmfc { namespace detail { namespace mfc07msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc07Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCShadowWnd() { return impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCShellListCtrl() { return impl__GetThisMessageMap_CMFCListCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCShellTreeCtrl() { return impl__GetThisMessageMap_CTreeCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCSpinButtonCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCStandardColorsPropertyPage() { return impl__GetThisMessageMap_CPropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCStatusBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCTabCtrl() { return impl__GetThisMessageMap_CMFCBaseTabCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCTasksPane() { return impl__GetThisMessageMap_CDockablePane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCShadowWnd_msgmap = { gbm_CMFCShadowWnd, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShadowWnd) };
const AFX_MSGMAP classCMFCShellListCtrl_msgmap = { gbm_CMFCShellListCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShellListCtrl) };
const AFX_MSGMAP classCMFCShellTreeCtrl_msgmap = { gbm_CMFCShellTreeCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShellTreeCtrl) };
const AFX_MSGMAP classCMFCSpinButtonCtrl_msgmap = { gbm_CMFCSpinButtonCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCSpinButtonCtrl) };
const AFX_MSGMAP classCMFCStandardColorsPropertyPage_msgmap = { gbm_CMFCStandardColorsPropertyPage, g_emptyMsgEntries_Mfc07Msgmap };
const AFX_MSGMAP classCMFCStatusBar_msgmap = { gbm_CMFCStatusBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCStatusBar) };
namespace {
const AFX_MSGMAP_ENTRY CMFCTabCtrlEntries[] = {
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CMFCTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonUp_CMFCTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMFCTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, impl__OnMouseMove_CMFCTabCtrl__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, impl__OnCancelMode_CMFCTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CMFCTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCTabCtrl__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, impl__OnSysColorChange_CMFCTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCTabCtrl__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CMFCTabCtrl__IEAAXIHH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CMFCTabCtrl__IEAAHPEAVCDC___Z)
    OPENMFC_EXPORTED_HANDLER(WM_HSCROLL, 0, 0, 0, AfxSig_SCROLL, impl__OnHScroll_CMFCTabCtrl__IEAAXIIPEAVCScrollBar___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETCURSOR, 0, 0, 0, AfxSig_b_W_uu, impl__OnSetCursor_CMFCTabCtrl__IEAAHPEAVCWnd__II_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CMFCTabCtrl__IEAAXIPEB_W_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMFCTabCtrl__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CMFCTabCtrl__IEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_UPDATETOOLTIPS__3IA), impl__OnUpdateToolTips_CMFCTabCtrl__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCTabCtrl_msgmap = { gbm_CMFCTabCtrl, CMFCTabCtrlEntries };
const AFX_MSGMAP classCMFCTasksPane_msgmap = { gbm_CMFCTasksPane, openmfc::message_maps::Entries(openmfc::message_maps::CMFCTasksPane) };
} } }  // namespace openmfc::detail::mfc07msgmap
