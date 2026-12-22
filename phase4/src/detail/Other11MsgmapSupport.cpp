#include "Other11MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

extern const AFX_MSGMAP_ENTRY CDHtmlDialogEntries[];
extern const AFX_MSGMAP_ENTRY CHtmlEditViewEntries[];

const AFX_MSGMAP* AFXAPI gbm_CDocObjectServer() { return &classCCmdTarget_msgmap; }
namespace openmfc { namespace detail { namespace other11msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Other11Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CCommonDialog() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CCtrlView() { return impl__GetThisMessageMap_CView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CDHtmlDialog() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CHtmlEditView() { return impl__GetThisMessageMap_CFormView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCCmdTarget_msgmap = { nullptr, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCCommonDialog_msgmap = { gbm_CCommonDialog, openmfc::message_maps::Entries(openmfc::message_maps::CCommonDialog) };
extern const AFX_MSGMAP_ENTRY CCtrlViewEntries[];
const AFX_MSGMAP classCCtrlView_msgmap = { gbm_CCtrlView, CCtrlViewEntries };
const AFX_MSGMAP classCDHtmlDialog_msgmap = { gbm_CDHtmlDialog, CDHtmlDialogEntries };
const AFX_MSGMAP classCDocObjectServer_msgmap = { gbm_CDocObjectServer, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCHtmlEditView_msgmap = { gbm_CHtmlEditView, CHtmlEditViewEntries };
} } }  // namespace openmfc::detail::other11msgmap
