#include "Other13MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

const AFX_MSGMAP* AFXAPI gbm_CSplitterWndEx() { return &classCSplitterWnd_msgmap; }
namespace openmfc { namespace detail { namespace other13msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Other13Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CSplitButton() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CSplitterWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CStatusBar() { return impl__GetThisMessageMap_CControlBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CTabView() { return impl__GetThisMessageMap_CView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CToolBarCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CVSListBox() { return impl__GetThisMessageMap_CVSListBoxBase__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCSplitButton_msgmap = { gbm_CSplitButton, openmfc::message_maps::Entries(openmfc::message_maps::CSplitButton) };
const AFX_MSGMAP classCSplitterWnd_msgmap = { gbm_CSplitterWnd, openmfc::message_maps::Entries(openmfc::message_maps::CSplitterWnd) };
const AFX_MSGMAP classCSplitterWndEx_msgmap = { gbm_CSplitterWndEx, g_emptyMsgEntries_Other13Msgmap };
const AFX_MSGMAP classCStatusBar_msgmap = { gbm_CStatusBar, openmfc::message_maps::Entries(openmfc::message_maps::CStatusBar) };
extern const AFX_MSGMAP_ENTRY CTabViewEntries[];
const AFX_MSGMAP classCTabView_msgmap = { gbm_CTabView, CTabViewEntries };
const AFX_MSGMAP classCToolBarCtrl_msgmap = { gbm_CToolBarCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CToolBarCtrl) };
const AFX_MSGMAP classCVSListBox_msgmap = { gbm_CVSListBox, g_emptyMsgEntries_Other13Msgmap };
} } }  // namespace openmfc::detail::other13msgmap
