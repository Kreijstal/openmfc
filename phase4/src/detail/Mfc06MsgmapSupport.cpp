#include "Mfc06MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

extern "C" void impl__OnIdleUpdateCmdUI_CMFCPopupMenuBar__IEAA_J_K_J_Z();

namespace openmfc { namespace detail { namespace mfc06msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc06Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCOutlookBarPaneAdapter() { return impl__GetThisMessageMap_CDockablePaneAdapter__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCOutlookBarTabCtrl() { return impl__GetThisMessageMap_CMFCBaseTabCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCOutlookBarToolBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCPopupMenu() { return impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCPopupMenuBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCPreviewCtrlImpl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCPrintPreviewToolBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCReBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCOutlookBarPaneAdapter_msgmap = { gbm_CMFCOutlookBarPaneAdapter, openmfc::message_maps::Entries(openmfc::message_maps::CMFCOutlookBarPaneAdapter) };
const AFX_MSGMAP classCMFCOutlookBarTabCtrl_msgmap = { gbm_CMFCOutlookBarTabCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCOutlookBarTabCtrl) };
const AFX_MSGMAP classCMFCOutlookBarToolBar_msgmap = { gbm_CMFCOutlookBarToolBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCOutlookBarToolBar) };
const AFX_MSGMAP classCMFCPopupMenu_msgmap = { gbm_CMFCPopupMenu, g_emptyMsgEntries_Mfc06Msgmap };
namespace {
// CMFCPopupMenu handles the other messages for its bar.
const AFX_MSGMAP_ENTRY popupMenuBarEntries[] = {
    OPENMFC_EXPORTED_HANDLER(0x363 /* WM_IDLEUPDATECMDUI */, 0, 0, 0, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CMFCPopupMenuBar__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCPopupMenuBar_msgmap = { gbm_CMFCPopupMenuBar, popupMenuBarEntries };
const AFX_MSGMAP classCMFCPreviewCtrlImpl_msgmap = { gbm_CMFCPreviewCtrlImpl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCPreviewCtrlImpl) };
const AFX_MSGMAP classCMFCPrintPreviewToolBar_msgmap = { gbm_CMFCPrintPreviewToolBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCPrintPreviewToolBar) };
const AFX_MSGMAP classCMFCReBar_msgmap = { gbm_CMFCReBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCReBar) };
} } }  // namespace openmfc::detail::mfc06msgmap
