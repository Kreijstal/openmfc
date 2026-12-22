#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif
namespace openmfc { namespace detail { namespace wincore {
// Handlers here run after any derived message-map entries.
using ThisClass = CWnd;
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
