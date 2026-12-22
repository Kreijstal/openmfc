#include "Ribbon20MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

namespace openmfc { namespace detail { namespace ribbon20msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Ribbon20Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonRichEditCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonSpinButtonCtrl() { return impl__GetThisMessageMap_CMFCSpinButtonCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCRibbonStatusBar() { return impl__GetThisMessageMap_CMFCRibbonBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCRibbonRichEditCtrl_msgmap = { gbm_CMFCRibbonRichEditCtrl, g_emptyMsgEntries_Ribbon20Msgmap };
const AFX_MSGMAP classCMFCRibbonSpinButtonCtrl_msgmap = { gbm_CMFCRibbonSpinButtonCtrl, g_emptyMsgEntries_Ribbon20Msgmap };
const AFX_MSGMAP classCMFCRibbonStatusBar_msgmap = { gbm_CMFCRibbonStatusBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCRibbonStatusBar) };
} } }  // namespace openmfc::detail::ribbon20msgmap
