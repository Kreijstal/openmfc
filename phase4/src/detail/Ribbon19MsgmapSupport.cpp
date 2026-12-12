#include "Ribbon19MsgmapSupport.h"
extern "C" void impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(void*);
extern "C" void impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ(void*);
namespace {
struct RibbonKeyTipMessages:CWnd {
 void Paint() {impl__OnPaint_CMFCRibbonKeyTip__IEAAXXZ(this);}
 void Destroy() {impl__OnDestroy_CMFCRibbonKeyTip__IEAAXXZ(this);}
};
const AFX_MSGMAP_ENTRY keyTipEntries[]={
 {WM_PAINT,0,0,0,AfxSig_vv,static_cast<AFX_PMSG>(&RibbonKeyTipMessages::Paint)},
 {WM_DESTROY,0,0,0,AfxSig_vv,static_cast<AFX_PMSG>(&RibbonKeyTipMessages::Destroy)},
 {0,0,0,0,AfxSig_end,(AFX_PMSG)0}
};
}

const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonMiniToolBar() { return &classCMFCRibbonPanelMenu_msgmap; }
namespace openmfc { namespace detail { namespace ribbon19msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Ribbon19Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonCommandsListBox() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonCustomizePropertyPage() { return impl__GetThisMessageMap_CMFCPropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonKeyTip() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonKeyboardCustomizeDialog() { return impl__GetThisMessageMap_CDialogEx__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonPanelMenu() { return impl__GetThisMessageMap_CMFCPopupMenu__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonPanelMenuBar() { return impl__GetThisMessageMap_CMFCPopupMenuBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCRibbonBar_msgmap = { gbm_CMFCRibbonBar, g_emptyMsgEntries_Ribbon19Msgmap };
const AFX_MSGMAP classCMFCRibbonCommandsListBox_msgmap = { gbm_CMFCRibbonCommandsListBox, g_emptyMsgEntries_Ribbon19Msgmap };
extern const AFX_MSGMAP_ENTRY CMFCRibbonCustomizePropertyPageEntries[];
const AFX_MSGMAP classCMFCRibbonCustomizePropertyPage_msgmap = { gbm_CMFCRibbonCustomizePropertyPage, CMFCRibbonCustomizePropertyPageEntries };
const AFX_MSGMAP classCMFCRibbonKeyTip_msgmap = { gbm_CMFCRibbonKeyTip, keyTipEntries };
extern const AFX_MSGMAP_ENTRY CMFCRibbonKeyboardCustomizeDialogEntries[];
const AFX_MSGMAP classCMFCRibbonKeyboardCustomizeDialog_msgmap = { gbm_CMFCRibbonKeyboardCustomizeDialog, CMFCRibbonKeyboardCustomizeDialogEntries };
const AFX_MSGMAP classCMFCRibbonMiniToolBar_msgmap = { gbm_CMFCRibbonMiniToolBar, g_emptyMsgEntries_Ribbon19Msgmap };
const AFX_MSGMAP classCMFCRibbonPanelMenu_msgmap = { gbm_CMFCRibbonPanelMenu, g_emptyMsgEntries_Ribbon19Msgmap };
const AFX_MSGMAP classCMFCRibbonPanelMenuBar_msgmap = { gbm_CMFCRibbonPanelMenuBar, g_emptyMsgEntries_Ribbon19Msgmap };
} } }  // namespace openmfc::detail::ribbon19msgmap
