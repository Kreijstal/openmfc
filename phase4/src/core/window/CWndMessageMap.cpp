#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include <commctrl.h>
#include "detail/MessageMapEntries.h"
extern "C" void impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z();
extern "C" void impl__OnEnterIdle_CWnd__IEAAXIPEAV1__Z();
extern "C" void impl__OnHelpInfo_CWnd__IEAAHPEAUtagHELPINFO___Z();
extern "C" void impl__OnActivateTopLevel_CWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnGetObject_CWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnTouchMessage_CWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnTabletQuerySystemGestureStatus_CWnd__IEAA_J_K_J_Z();
extern "C" void impl__OnGesture_CWnd__IEAA_J_K_J_Z();
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
extern "C" void impl__OnDragList_CWnd__IEAA_J_K_J_Z();
namespace openmfc { namespace detail { namespace wincore {
// Handlers here run after any derived message-map entries.
using ThisClass = CWnd;
static const UINT dragListMessage=::RegisterWindowMessageW(DRAGLISTMSGSTRING);
extern const AFX_MSGMAP_ENTRY g_cwndMsgEntries[]={
    OPENMFC_MAP_ENTRY(WM_DEVMODECHANGE, 0, 0, 0, AfxSig_v_v_s, &CWnd::OnDevModeChange)
    OPENMFC_MAP_ENTRY(WM_DISPLAYCHANGE, 0, 0, 0, AfxSig_v_u_ii, &CWnd::OnDisplayChange)
    OPENMFC_MAP_ENTRY(WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, &CWnd::OnSettingChange)
    OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &CWnd::OnSysColorChange)
    OPENMFC_MAP_ENTRY(WM_DRAWITEM, 0, 0, 0, AfxSig_OWNERDRAW, &CWnd::OnDrawItem)
    OPENMFC_MAP_ENTRY(WM_MEASUREITEM, 0, 0, 0, AfxSig_OWNERDRAW, &CWnd::OnMeasureItem)
    OPENMFC_MAP_ENTRY(WM_DELETEITEM, 0, 0, 0, AfxSig_OWNERDRAW, &CWnd::OnDeleteItem)
    OPENMFC_MAP_ENTRY(WM_COMPAREITEM, 0, 0, 0, AfxSig_i_i_s, &CWnd::OnCompareItem)
    OPENMFC_MAP_ENTRY(WM_CHARTOITEM, 0, 0, 0, AfxSig_i_u_W_u, &CWnd::OnCharToItem)
    OPENMFC_MAP_ENTRY(WM_VKEYTOITEM, 0, 0, 0, AfxSig_i_u_W_u, &CWnd::OnVKeyToItem)
    OPENMFC_MAP_ENTRY(WM_PARENTNOTIFY, 0, 0, 0, AfxSig_v_w_l, &CWnd::OnParentNotify)
    ON_WM_HSCROLL()
    ON_WM_VSCROLL()
    ON_WM_SETFOCUS()
    {WM_DESTROY,0,0,0,AfxSig_vv,static_cast<AFX_PMSG>(&CWnd::OnDestroy)},
    {WM_PAINT,0,0,0,AfxSig_vv,static_cast<AFX_PMSG>(&CWnd::OnPaint)},
    {WM_NCDESTROY,0,0,0,AfxSig_vv,static_cast<AFX_PMSG>(&CWnd::OnNcDestroy)},
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORSTATIC, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLOREDIT, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORBTN, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORLISTBOX, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORDLG, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORMSGBOX, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_CTLCOLORSCROLLBAR, 0, 0, 0, AfxSig_l_w_l, impl__OnNTCtlColor_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x19, 0, 0, 0, AfxSig_CTLCOLOR, impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z)
    OPENMFC_EXPORTED_HANDLER(WM_ENTERIDLE, 0, 0, 0, AfxSig_v_u_W, impl__OnEnterIdle_CWnd__IEAAXIPEAV1__Z)
    OPENMFC_EXPORTED_HANDLER(WM_HELP, 0, 0, 0, AfxSig_b_v_HELPINFO, impl__OnHelpInfo_CWnd__IEAAHPEAUtagHELPINFO___Z)
    OPENMFC_EXPORTED_HANDLER(0x36e, 0, 0, 0, AfxSig_l_w_l, impl__OnActivateTopLevel_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&dragListMessage), impl__OnDragList_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_GETOBJECT, 0, 0, 0, AfxSig_l_w_l, impl__OnGetObject_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_TOUCH, 0, 0, 0, AfxSig_l_w_l, impl__OnTouchMessage_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(0x2cc, 0, 0, 0, AfxSig_l_w_l, impl__OnTabletQuerySystemGestureStatus_CWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_GESTURE, 0, 0, 0, AfxSig_l_w_l, impl__OnGesture_CWnd__IEAA_J_K_J_Z)
    {0,0,0,0,AfxSig_end,nullptr}};
struct RootAccess : CCmdTarget { static const AFX_MSGMAP* Root() { return GetThisMessageMap(); } };
const AFX_MSGMAP* AFXAPI gbm_CWnd_base() { return RootAccess::Root(); }
extern const AFX_MSGMAP g_cwndMessageMap={gbm_CWnd_base,g_cwndMsgEntries};
} } }
const AFX_MSGMAP* CWnd::GetThisMessageMap() { return &openmfc::detail::wincore::g_cwndMessageMap; }
// Symbol: ?GetThisMessageMap@CWnd@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ() { return &openmfc::detail::wincore::g_cwndMessageMap; }
// Symbol: ?GetMessageMap@CWnd@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CWnd__MEBAPEBUAFX_MSGMAP__XZ(const void*) { return &openmfc::detail::wincore::g_cwndMessageMap; }
