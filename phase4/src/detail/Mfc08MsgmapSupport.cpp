#include "Mfc08MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

namespace openmfc { namespace detail { namespace mfc08msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc08Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCTasksPaneFrameWnd() { return impl__GetThisMessageMap_CPaneFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCTasksPaneToolBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCToolTipCtrl() { return impl__GetThisMessageMap_CToolTipCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCWindowsManagerDialog() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCTasksPaneFrameWnd_msgmap = { gbm_CMFCTasksPaneFrameWnd, openmfc::message_maps::Entries(openmfc::message_maps::CMFCTasksPaneFrameWnd) };
const AFX_MSGMAP classCMFCTasksPaneToolBar_msgmap = { gbm_CMFCTasksPaneToolBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCTasksPaneToolBar) };
const AFX_MSGMAP classCMFCToolTipCtrl_msgmap = { gbm_CMFCToolTipCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCToolTipCtrl) };
const AFX_MSGMAP classCMFCWindowsManagerDialog_msgmap = { gbm_CMFCWindowsManagerDialog, openmfc::message_maps::Entries(openmfc::message_maps::CMFCWindowsManagerDialog) };
} } }  // namespace openmfc::detail::mfc08msgmap
