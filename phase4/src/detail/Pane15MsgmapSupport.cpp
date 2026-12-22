#include "Pane15MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"
extern "C" void impl__OnPaint_CDockablePane__IEAAXXZ();
extern "C" void impl__OnClose_CDockablePane__IEAAXXZ();
extern "C" void impl__OnRButtonDown_CDockablePane__IEAAXIVCPoint___Z();
extern "C" void impl__OnSettingChange_CDockablePane__IEAAXIPEB_W_Z();
extern "C" void impl__OnContextMenu_CDockablePane__IEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnSetFocus_CDockablePane__IEAAXPEAVCWnd___Z();
extern "C" void impl__OnSetText_CDockablePane__IEAAHPEB_W_Z();
extern "C" void impl__OnNeedTipText_CDockablePane__IEAAHIPEAUtagNMHDR__PEA_J_Z();
extern "C" void impl__OnUpdateToolTips_CDockablePane__IEAA_J_K_J_Z();
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern "C" void impl__OnNcDestroy_CBaseTabbedPane__IEAAXXZ();
extern "C" void impl__OnEraseBkgnd_CBaseTabbedPane__IEAAHPEAVCDC___Z();
extern "C" void impl__OnSetFocus_CBaseTabbedPane__IEAAXPEAVCWnd___Z();
extern "C" void impl__OnChangeActiveTab_CBaseTabbedPane__IEAA_J_K_J_Z();
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;

const AFX_MSGMAP* AFXAPI gbm_CAutoHideDockSite() { return &classCDockSite_msgmap; }
const AFX_MSGMAP* AFXAPI gbm_CBaseTabbedPane() { return &classCDockablePane_msgmap; }
const AFX_MSGMAP* AFXAPI gbm_CDockSite() { return &classCBasePane_msgmap; }
const AFX_MSGMAP* AFXAPI gbm_CDockablePaneAdapter() { return &classCDockablePane_msgmap; }
const AFX_MSGMAP* AFXAPI gbm_CDummyDockablePane() { return &classCDockablePane_msgmap; }
namespace openmfc { namespace detail { namespace pane15msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Pane15Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CBasePane() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CDockablePane() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCAutoHideDockSite_msgmap = { gbm_CAutoHideDockSite, openmfc::message_maps::Entries(openmfc::message_maps::CAutoHideDockSite) };
const AFX_MSGMAP classCBasePane_msgmap = { gbm_CBasePane, openmfc::message_maps::Entries(openmfc::message_maps::CBasePane) };
namespace {
const AFX_MSGMAP_ENTRY baseTabbedPaneEntries[] = {
    OPENMFC_MAP_ENTRY(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, &CBaseTabbedPane::OnSize)
    OPENMFC_EXPORTED_HANDLER(WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CBaseTabbedPane__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CBaseTabbedPane__IEAAHPEAVCDC___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CBaseTabbedPane__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA), impl__OnChangeActiveTab_CBaseTabbedPane__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCBaseTabbedPane_msgmap = { gbm_CBaseTabbedPane, baseTabbedPaneEntries };
const AFX_MSGMAP classCDockSite_msgmap = { gbm_CDockSite, openmfc::message_maps::Entries(openmfc::message_maps::CDockSite) };
namespace {
using ThisClass = CDockablePane;
const AFX_MSGMAP_ENTRY dockablePaneEntries[] = {
    ON_WM_TIMER()
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_NCCALCSIZE()
    ON_WM_NCHITTEST()
    OPENMFC_MAP_ENTRY(WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnNcPaint)
    OPENMFC_MAP_ENTRY(WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, &ThisClass::OnNcMouseMove)
    OPENMFC_MAP_ENTRY(WM_NCLBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, &ThisClass::OnNcLButtonDown)
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_MOUSEMOVE()
    OPENMFC_MAP_ENTRY(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnCancelMode)
    ON_MESSAGE(WM_CAPTURECHANGED, &ThisClass::OnCaptureChanged)
    OPENMFC_EXPORTED_HANDLER(WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CDockablePane__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_CLOSE, 0, 0, 0, AfxSig_v_v_v, impl__OnClose_CDockablePane__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_RBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnRButtonDown_CDockablePane__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, impl__OnSettingChange_CDockablePane__IEAAXIPEB_W_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CDockablePane__IEAAXPEAVCWnd__VCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CDockablePane__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETTEXT, 0, 0, 0, AfxSig_i_v_S, impl__OnSetText_CDockablePane__IEAAHPEB_W_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, 0xfdee, 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CDockablePane__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_UPDATETOOLTIPS__3IA), impl__OnUpdateToolTips_CDockablePane__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCDockablePane_msgmap = { gbm_CDockablePane, dockablePaneEntries };
const AFX_MSGMAP classCDockablePaneAdapter_msgmap = { gbm_CDockablePaneAdapter, openmfc::message_maps::Entries(openmfc::message_maps::CDockablePaneAdapter) };
const AFX_MSGMAP classCDummyDockablePane_msgmap = { gbm_CDummyDockablePane, openmfc::message_maps::Entries(openmfc::message_maps::CDummyDockablePane) };
} } }  // namespace openmfc::detail::pane15msgmap
