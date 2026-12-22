#include "Pane16MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/MultiPaneFrameSupport.h"
extern "C" void impl__OnSize_CPaneDivider__IEAAXIHH_Z();
extern "C" void impl__OnNcDestroy_CPaneDivider__IEAAXXZ();
extern "C" void impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z();
extern "C" void impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z();
extern "C" void impl__OnNcDestroy_CPane__IEAAXXZ();
extern "C" void impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z();
extern "C" void impl__OnChar_CPane__IEAAXIII_Z();
extern "C" void impl__OnDestroy_CPane__IEAAXXZ();
extern "C" void impl__OnStyleChanged_CPane__IEAAXHPEAUtagSTYLESTRUCT___Z();
extern "C" void impl__OnSizing_CMultiPaneFrameWnd__IEAAXIPEAUtagRECT___Z();
extern "C" void impl__OnLButtonDblClk_CMultiPaneFrameWnd__IEAAXIVCPoint___Z();
extern "C" void impl__OnSetFocus_CMultiPaneFrameWnd__IEAAXPEAVCWnd___Z();
extern "C" void impl__OnIdleUpdateCmdUI_CMultiPaneFrameWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnCheckEmptyState_CMultiPaneFrameWnd__IEAA_J_K_J_Z();

extern "C" UINT impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;

const AFX_MSGMAP* AFXAPI gbm_CMultiPaneFrameWnd() { return &classCPaneFrameWnd_msgmap; }
namespace openmfc { namespace detail { namespace pane16msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Pane16Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CPane() { return impl__GetThisMessageMap_CBasePane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPaneDialog() { return impl__GetThisMessageMap_CDockablePane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPaneDivider() { return impl__GetThisMessageMap_CBasePane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPaneFrameWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPaneTrackingWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CSmartDockingGroupGuidesWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }

namespace {
const AFX_MSGMAP_ENTRY paneEntries[] = {
    OPENMFC_MAP_ENTRY(WM_MOUSEMOVE, 0, 0, 0, AfxSig_v_u_p, &CPane::OnDragMouseMove)
    OPENMFC_MAP_ENTRY(WM_LBUTTONUP, 0, 0, 0, AfxSig_v_u_p, &CPane::OnDragButtonUp)
    OPENMFC_MAP_ENTRY(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, &CPane::OnCancelDrag)
    OPENMFC_MAP_ENTRY(WM_CAPTURECHANGED, 0, 0, 0, AfxSig_l_w_l, &CPane::OnDragCaptureChanged)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDOWN, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CPane__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_CONTEXTMENU, 0, 0, 0, AfxSig_v_W_p, impl__OnContextMenu_CPane__IEAAXPEAVCWnd__VCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_CHAR, 0, 0, 0, AfxSig_v_u_uu, impl__OnChar_CPane__IEAAXIII_Z)
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CPane__IEAAXXZ)
    OPENMFC_EXPORTED_HANDLER(WM_STYLECHANGED, 0, 0, 0, AfxSig_v_w_l, impl__OnStyleChanged_CPane__IEAAXHPEAUtagSTYLESTRUCT___Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCPane_msgmap = { gbm_CPane, paneEntries };
const AFX_MSGMAP classCPaneDialog_msgmap = { gbm_CPaneDialog, openmfc::message_maps::Entries(openmfc::message_maps::CPaneDialog) };
namespace {
namespace multi_frame_map {
using ThisClass = CMultiPaneFrameWnd;
const AFX_MSGMAP_ENTRY entries[] = {
    ON_WM_CREATE()
    ON_WM_CLOSE()
    ON_WM_GETMINMAXINFO()
    ON_WM_SIZE()
    OPENMFC_MAP_ENTRY(WM_NCLBUTTONDBLCLK, 0, 0, 0, AfxSig_l_w_l, &ThisClass::OnCaptionDoubleClick)
    OPENMFC_EXPORTED_HANDLER(WM_SIZING, 0, 0, 0, AfxSig_SIZING, impl__OnSizing_CMultiPaneFrameWnd__IEAAXIPEAUtagRECT___Z)
    OPENMFC_EXPORTED_HANDLER(WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_v_u_p, impl__OnLButtonDblClk_CMultiPaneFrameWnd__IEAAXIVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFOCUS, 0, 0, 0, AfxSig_v_W_v, impl__OnSetFocus_CMultiPaneFrameWnd__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(0x363, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CMultiPaneFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA), impl__OnCheckEmptyState_CMultiPaneFrameWnd__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
namespace divider_map {
using ThisClass = CPaneDivider;
const AFX_MSGMAP_ENTRY dividerEntries[] = {
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_ERASEBKGND()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_MESSAGE(WM_CAPTURECHANGED, &ThisClass::OnCaptureChanged)
    ON_WM_MOUSEMOVE()
    ON_WM_PAINT()
    ON_WM_SETCURSOR()
    OPENMFC_MAP_ENTRY(WM_CANCELMODE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnCancelMode)
    OPENMFC_EXPORTED_HANDLER(WM_SIZE, 0, 0, 0, AfxSig_v_u_ii, impl__OnSize_CPaneDivider__IEAAXIHH_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCDESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnNcDestroy_CPaneDivider__IEAAXXZ)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
namespace frame_map {
using ThisClass = CPaneFrameWnd;
const AFX_MSGMAP_ENTRY paneFrameEntries[] = {
    ON_WM_CREATE()
    ON_WM_CLOSE()
    ON_WM_DESTROY()
    ON_WM_GETMINMAXINFO()
    ON_WM_SIZE()
    ON_WM_TIMER()
    ON_WM_MOVING()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_MESSAGE(WM_ENTERSIZEMOVE, &ThisClass::OnEnterSizeMove)
    ON_MESSAGE(WM_EXITSIZEMOVE, &ThisClass::OnExitSizeMove)
    ON_MESSAGE(WM_NCLBUTTONDOWN, &ThisClass::OnCaptionButtonDown)
    ON_MESSAGE(WM_NCCALCSIZE, &ThisClass::OnCaptionNcCalcSize)
    ON_MESSAGE(WM_NCHITTEST, &ThisClass::OnCaptionHitTest)
    ON_MESSAGE(WM_NCMOUSEMOVE, &ThisClass::OnCaptionMouseMove)
    ON_MESSAGE(WM_NCMOUSELEAVE, &ThisClass::OnCaptionMouseLeave)
    ON_MESSAGE(WM_NCPAINT, &ThisClass::OnCaptionPaint)
    ON_MESSAGE(WM_NCACTIVATE, &ThisClass::OnCaptionPaint)
    ON_MESSAGE(WM_KEYDOWN, &ThisClass::OnPaneDragKey)
    ON_MESSAGE(WM_KEYUP, &ThisClass::OnPaneDragKey)
    ON_MESSAGE(WM_CAPTURECHANGED, &ThisClass::OnCaptureChanged)
    ON_MESSAGE(WM_CANCELMODE, &ThisClass::OnCancelPaneDrag)
    OPENMFC_MAP_ENTRY(WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, &ThisClass::OnSettingChange)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, &ThisClass::OnCheckEmptyState)
    ON_REGISTERED_MESSAGE(impl__AFX_WM_UPDATETOOLTIPS__3IA, &ThisClass::OnUpdateToolTips)
    OPENMFC_MAP_ENTRY(WM_NCLBUTTONDBLCLK, 0, 0, 0, AfxSig_l_w_l, &ThisClass::OnCaptionDoubleClick)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
}
const AFX_MSGMAP classCMultiPaneFrameWnd_msgmap = { gbm_CMultiPaneFrameWnd, multi_frame_map::entries };
const AFX_MSGMAP classCPaneDivider_msgmap = { gbm_CPaneDivider, divider_map::dividerEntries };
const AFX_MSGMAP classCPaneFrameWnd_msgmap = { gbm_CPaneFrameWnd, frame_map::paneFrameEntries };
const AFX_MSGMAP classCPaneTrackingWnd_msgmap = { gbm_CPaneTrackingWnd, openmfc::message_maps::Entries(openmfc::message_maps::CPaneTrackingWnd) };
} } }  // namespace openmfc::detail::pane16msgmap
