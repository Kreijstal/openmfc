#include "Frame01MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/ViewMessageMap.h"
#include "openmfc/afxmfc.h"

extern "C" UINT impl__AFX_WM_CHANGEVISUALMANAGER__3IA;
extern "C" void MS_ABI impl__OnMDIActivate_CMDIChildWndEx__IEAAXHPEAVCWnd__0_Z(CMDIChildWndEx*, int, CWnd*, CWnd*);
extern "C" void MS_ABI impl__OnSizing_CMDIChildWndEx__IEAAXIPEAUtagRECT___Z(CMDIChildWndEx*, unsigned int, RECT*);
extern "C" void MS_ABI impl__OnWindowPosChanged_CMDIChildWndEx__IEAAXPEAUtagWINDOWPOS___Z(CMDIChildWndEx*, WINDOWPOS*);
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CMDIChildWndEx__IEAAXPEAUtagMINMAXINFO___Z(CMDIChildWndEx*, MINMAXINFO*);
extern "C" void MS_ABI impl__OnNcPaint_CMDIChildWndEx__IEAAXXZ(CMDIChildWndEx*);
extern "C" int MS_ABI impl__OnNcActivate_CMDIChildWndEx__IEAAHH_Z(CMDIChildWndEx*, int);
extern "C" void MS_ABI impl__OnNcMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(CMDIChildWndEx*, unsigned int, long long);
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMDIChildWndEx__IEAA_JVCPoint___Z(CMDIChildWndEx*, long long);
extern "C" void MS_ABI impl__OnNcCalcSize_CMDIChildWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(CMDIChildWndEx*, int, NCCALCSIZE_PARAMS*);
extern "C" void MS_ABI impl__OnLButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(CMDIChildWndEx*, unsigned int, unsigned long long);
extern "C" void MS_ABI impl__OnMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z(CMDIChildWndEx*, unsigned int, unsigned long long);
extern "C" void MS_ABI impl__OnLButtonDown_CMDIChildWndEx__IEAAXIVCPoint___Z(CMDIChildWndEx*, unsigned int, unsigned long long);
extern "C" int MS_ABI impl__OnEraseBkgnd_CMDIChildWndEx__IEAAHPEAVCDC___Z(CMDIChildWndEx*, CDC*);
extern "C" int MS_ABI impl__OnSetText_CMDIChildWndEx__IEAAHPEB_W_Z(CMDIChildWndEx*, const wchar_t*);
extern "C" HICON MS_ABI impl__OnSetIcon_CMDIChildWndEx__IEAAPEAUHICON____HPEAU2__Z(CMDIChildWndEx*, int, HICON);
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMDIChildWndEx__IEAA_J_K_J_Z(CMDIChildWndEx*, unsigned __int64, __int64);
extern "C" void MS_ABI impl__OnStyleChanged_CMDIChildWndEx__IEAAXHPEAUtagSTYLESTRUCT___Z(CMDIChildWndEx*, int, void*);
extern "C" void MS_ABI impl__OnSysCommand_CMDIChildWndEx__IEAAXI_J_Z(CMDIChildWndEx*, unsigned int, __int64);
extern "C" void MS_ABI impl__OnNcRButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z(CMDIChildWndEx*, unsigned int, long long);
extern "C" __int64 MS_ABI impl__OnChangeVisualManager_CMDIChildWndEx__IEAA_J_K_J_Z(CMDIChildWndEx*, unsigned __int64, __int64);
extern "C" int MS_ABI impl__OnEraseBkgnd_CMDIClientAreaWnd__IEAAHPEAVCDC___Z(void*, void*);
extern "C" void MS_ABI impl__OnStyleChanging_CMDIClientAreaWnd__IEAAXHPEAUtagSTYLESTRUCT___Z(void*, int, STYLESTRUCT*);
extern "C" HMENU MS_ABI impl__OnMDISetMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____PEAU2_0_Z(void*, HMENU, HMENU);
extern "C" HMENU MS_ABI impl__OnMDIRefreshMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____XZ(void*);
extern "C" LRESULT OpenMfcMaximizeDocument(void*, WPARAM, LPARAM);    // core/frame/CMDIClientAreaWnd.cpp
extern "C" void MS_ABI impl__OnMDIDestroy_CMDIClientAreaWnd__IEAAXPEAVCWnd___Z(void*, void*);
extern "C" void MS_ABI impl__OnMDINext_CMDIClientAreaWnd__IEAAXPEAVCWnd__H_Z(void*, void*, int);
extern "C" __int64 MS_ABI impl__OnGetDragBounds_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnDragComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnTabGroupMouseMove_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnCancelTabMove_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnMoveTabComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" __int64 MS_ABI impl__OnActiveTabChanged_CMDIClientAreaWnd__IEAA_J_K_J_Z(void*, unsigned __int64, __int64);
extern "C" int MS_ABI impl__OnSendIconicThumbnail_CMDITabProxyWnd__IEAAHHH_Z(void*, int, int);
extern "C" int MS_ABI impl__OnSendIconicLivePreviewBitmap_CMDITabProxyWnd__IEAAHXZ(void*);
extern "C" void MS_ABI impl__OnActivate_CMDITabProxyWnd__IEAAXIPEAVCWnd__H_Z(void*, UINT, CWnd*, int);
extern "C" int MS_ABI impl__OnMouseActivate_CMDITabProxyWnd__IEAAHPEAVCWnd__II_Z(void*, CWnd*, UINT, UINT);
extern "C" void MS_ABI impl__OnSysCommand_CMDITabProxyWnd__IEAAXI_J_Z(void*, UINT, __int64);
extern "C" void MS_ABI impl__OnClose_CMDITabProxyWnd__IEAAXXZ(void*);
extern "C" UINT impl__AFX_WM_GETDRAGBOUNDS__3IA;
extern "C" UINT impl__AFX_WM_ON_DRAGCOMPLETE__3IA;
extern "C" UINT impl__AFX_WM_ON_TABGROUPMOUSEMOVE__3IA;
extern "C" UINT impl__AFX_WM_ON_CANCELTABMOVE__3IA;
extern "C" UINT impl__AFX_WM_ON_MOVETABCOMPLETE__3IA;
extern "C" UINT impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA;

extern "C" void MS_ABI impl__OnClose_CControlFrameWnd__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnActivate_CControlFrameWnd__IEAAXIPEAVCWnd__H_Z(void*, UINT, void*, int);
namespace {
// Retail CControlFrameWnd message entries at mfc140u RVA 0x33d120.
class ControlFrameMessages : public CWnd {
public:
    void OnClose() { impl__OnClose_CControlFrameWnd__IEAAXXZ(this); }
    void OnActivate(UINT state, CWnd* other, BOOL minimized) {
        impl__OnActivate_CControlFrameWnd__IEAAXIPEAVCWnd__H_Z(this, state, other, minimized);
    }
};
using ThisClass = ControlFrameMessages;
const AFX_MSGMAP_ENTRY controlFrameEntries[] = {
    ON_WM_CLOSE()
    ON_WM_ACTIVATE()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}

namespace openmfc { namespace detail { namespace frame01msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Frame01Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CControlFrameWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CFrameWndEx() { return impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIChildWndEx() { return impl__GetThisMessageMap_CMDIChildWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIClientAreaWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIFrameWndEx() { return impl__GetThisMessageMap_CMDIFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDITabProxyWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCControlFrameWnd_msgmap = { gbm_CControlFrameWnd, controlFrameEntries };
const AFX_MSGMAP classCFrameWndEx_msgmap = { gbm_CFrameWndEx, openmfc::message_maps::Entries(openmfc::message_maps::CFrameWndEx) };
namespace {
// The dispatcher passes the window in the first register, so an exported
// handler serves as the entry.
#define EXPORTED_HANDLER(message, signature, handler) \
    {message, 0, 0, 0, signature, openmfc::detail::docview::ViewHandler(&handler)},
using ThisClass = CMDIChildWndEx;
const AFX_MSGMAP_ENTRY mdiChildEntries[] = {
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_SIZE()
    EXPORTED_HANDLER(WM_MDIACTIVATE, AfxSig_MDIACTIVATE, impl__OnMDIActivate_CMDIChildWndEx__IEAAXHPEAVCWnd__0_Z)
    EXPORTED_HANDLER(WM_SIZING, AfxSig_SIZING, impl__OnSizing_CMDIChildWndEx__IEAAXIPEAUtagRECT___Z)
    EXPORTED_HANDLER(WM_WINDOWPOSCHANGED, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanged_CMDIChildWndEx__IEAAXPEAUtagWINDOWPOS___Z)
    EXPORTED_HANDLER(WM_GETMINMAXINFO, AfxSig_v_v_s, impl__OnGetMinMaxInfo_CMDIChildWndEx__IEAAXPEAUtagMINMAXINFO___Z)
    EXPORTED_HANDLER(WM_NCPAINT, AfxSig_v_v_v, impl__OnNcPaint_CMDIChildWndEx__IEAAXXZ)
    EXPORTED_HANDLER(WM_NCACTIVATE, AfxSig_b_b_v, impl__OnNcActivate_CMDIChildWndEx__IEAAHH_Z)
    EXPORTED_HANDLER(WM_NCMOUSEMOVE, AfxSig_v_u_p, impl__OnNcMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z)
    EXPORTED_HANDLER(WM_NCHITTEST, AfxSig_l_p, impl__OnNcHitTest_CMDIChildWndEx__IEAA_JVCPoint___Z)
    EXPORTED_HANDLER(WM_NCCALCSIZE, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMDIChildWndEx__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    EXPORTED_HANDLER(WM_LBUTTONUP, AfxSig_v_u_p, impl__OnLButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z)
    EXPORTED_HANDLER(WM_MOUSEMOVE, AfxSig_v_u_p, impl__OnMouseMove_CMDIChildWndEx__IEAAXIVCPoint___Z)
    EXPORTED_HANDLER(WM_LBUTTONDOWN, AfxSig_v_u_p, impl__OnLButtonDown_CMDIChildWndEx__IEAAXIVCPoint___Z)
    EXPORTED_HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, impl__OnEraseBkgnd_CMDIChildWndEx__IEAAHPEAVCDC___Z)
    EXPORTED_HANDLER(WM_SETTEXT, AfxSig_i_v_S, impl__OnSetText_CMDIChildWndEx__IEAAHPEB_W_Z)
    EXPORTED_HANDLER(WM_SETICON, AfxSig_h_b_h, impl__OnSetIcon_CMDIChildWndEx__IEAAPEAUHICON____HPEAU2__Z)
    EXPORTED_HANDLER(0x0363 /* WM_IDLEUPDATECMDUI */, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CMDIChildWndEx__IEAA_J_K_J_Z)
    EXPORTED_HANDLER(WM_STYLECHANGED, AfxSig_v_w_l, impl__OnStyleChanged_CMDIChildWndEx__IEAAXHPEAUtagSTYLESTRUCT___Z)
    EXPORTED_HANDLER(WM_SYSCOMMAND, AfxSig_v_w_l, impl__OnSysCommand_CMDIChildWndEx__IEAAXI_J_Z)
    EXPORTED_HANDLER(WM_NCRBUTTONUP, AfxSig_v_u_p, impl__OnNcRButtonUp_CMDIChildWndEx__IEAAXIVCPoint___Z)
    {0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_CHANGEVISUALMANAGER__3IA),
        openmfc::detail::docview::ViewHandler(&impl__OnChangeVisualManager_CMDIChildWndEx__IEAA_J_K_J_Z)},
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
const AFX_MSGMAP_ENTRY clientAreaEntries[] = {
    EXPORTED_HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, impl__OnEraseBkgnd_CMDIClientAreaWnd__IEAAHPEAVCDC___Z)
    EXPORTED_HANDLER(WM_STYLECHANGING, AfxSig_v_w_l, impl__OnStyleChanging_CMDIClientAreaWnd__IEAAXHPEAUtagSTYLESTRUCT___Z)
    EXPORTED_HANDLER(WM_MDISETMENU, AfxSig_h_h_h, impl__OnMDISetMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____PEAU2_0_Z)
    EXPORTED_HANDLER(WM_MDIREFRESHMENU, AfxSig_h_v_v, impl__OnMDIRefreshMenu_CMDIClientAreaWnd__IEAAPEAUHMENU____XZ)
    EXPORTED_HANDLER(WM_MDIDESTROY, AfxSig_v_W_v, impl__OnMDIDestroy_CMDIClientAreaWnd__IEAAXPEAVCWnd___Z)
    EXPORTED_HANDLER(WM_MDINEXT, AfxSig_MDINext, impl__OnMDINext_CMDIClientAreaWnd__IEAAXPEAVCWnd__H_Z)
    EXPORTED_HANDLER(WM_MDIMAXIMIZE, AfxSig_l_w_l, OpenMfcMaximizeDocument)
#define REGISTERED_HANDLER(message, handler) \
    {0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&message), openmfc::detail::docview::ViewHandler(&handler)},
    REGISTERED_HANDLER(impl__AFX_WM_GETDRAGBOUNDS__3IA, impl__OnGetDragBounds_CMDIClientAreaWnd__IEAA_J_K_J_Z)
    REGISTERED_HANDLER(impl__AFX_WM_ON_DRAGCOMPLETE__3IA, impl__OnDragComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z)
    REGISTERED_HANDLER(impl__AFX_WM_ON_TABGROUPMOUSEMOVE__3IA, impl__OnTabGroupMouseMove_CMDIClientAreaWnd__IEAA_J_K_J_Z)
    REGISTERED_HANDLER(impl__AFX_WM_ON_CANCELTABMOVE__3IA, impl__OnCancelTabMove_CMDIClientAreaWnd__IEAA_J_K_J_Z)
    REGISTERED_HANDLER(impl__AFX_WM_ON_MOVETABCOMPLETE__3IA, impl__OnMoveTabComplete_CMDIClientAreaWnd__IEAA_J_K_J_Z)
    REGISTERED_HANDLER(impl__AFX_WM_CHANGE_ACTIVE_TAB__3IA, impl__OnActiveTabChanged_CMDIClientAreaWnd__IEAA_J_K_J_Z)
#undef REGISTERED_HANDLER
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
const AFX_MSGMAP_ENTRY tabProxyEntries[] = {
    EXPORTED_HANDLER(0x0323 /* WM_DWMSENDICONICTHUMBNAIL */, AfxSig_b_v_ii, impl__OnSendIconicThumbnail_CMDITabProxyWnd__IEAAHHH_Z)
    EXPORTED_HANDLER(0x0326 /* WM_DWMSENDICONICLIVEPREVIEWBITMAP */, AfxSig_b_v_v, impl__OnSendIconicLivePreviewBitmap_CMDITabProxyWnd__IEAAHXZ)
    EXPORTED_HANDLER(WM_ACTIVATE, AfxSig_ACTIVATE, impl__OnActivate_CMDITabProxyWnd__IEAAXIPEAVCWnd__H_Z)
    EXPORTED_HANDLER(WM_MOUSEACTIVATE, AfxSig_i_W_uu, impl__OnMouseActivate_CMDITabProxyWnd__IEAAHPEAVCWnd__II_Z)
    EXPORTED_HANDLER(WM_SYSCOMMAND, AfxSig_v_w_l, impl__OnSysCommand_CMDITabProxyWnd__IEAAXI_J_Z)
    EXPORTED_HANDLER(WM_CLOSE, AfxSig_v_v_v, impl__OnClose_CMDITabProxyWnd__IEAAXXZ)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
#undef EXPORTED_HANDLER
}
const AFX_MSGMAP classCMDIChildWndEx_msgmap = { gbm_CMDIChildWndEx, mdiChildEntries };
const AFX_MSGMAP classCMDIClientAreaWnd_msgmap = { gbm_CMDIClientAreaWnd, clientAreaEntries };
const AFX_MSGMAP classCMDIFrameWndEx_msgmap = { gbm_CMDIFrameWndEx, openmfc::message_maps::Entries(openmfc::message_maps::CMDIFrameWndEx) };
const AFX_MSGMAP classCMDITabProxyWnd_msgmap = { gbm_CMDITabProxyWnd, tabProxyEntries };
} } }  // namespace openmfc::detail::frame01msgmap
