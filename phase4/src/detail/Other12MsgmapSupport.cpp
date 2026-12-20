#include "Other12MsgmapSupport.h"

const AFX_MSGMAP* AFXAPI gbm_CPreviewViewEx() { return &classCPreviewView_msgmap; }
namespace openmfc { namespace detail { namespace other12msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Other12Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CHtmlView() { return impl__GetThisMessageMap_CFormView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_COutlookOptionsDlg() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPreviewView() { return impl__GetThisMessageMap_CScrollView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CPrintDialogEx() { return impl__GetThisMessageMap_CCommonDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CReBar() { return impl__GetThisMessageMap_CControlBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CRichEditView() { return impl__GetThisMessageMap_CCtrlView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CScreenWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCHtmlView_msgmap = { gbm_CHtmlView, g_emptyMsgEntries_Other12Msgmap };
const AFX_MSGMAP classCOutlookOptionsDlg_msgmap = { gbm_COutlookOptionsDlg, g_emptyMsgEntries_Other12Msgmap };
const AFX_MSGMAP classCPreviewView_msgmap = { gbm_CPreviewView, g_emptyMsgEntries_Other12Msgmap };
const AFX_MSGMAP classCPreviewViewEx_msgmap = { gbm_CPreviewViewEx, g_emptyMsgEntries_Other12Msgmap };
static const AFX_MSGMAP_ENTRY printEntries[] = {
    ON_MESSAGE(WM_INITDIALOG, static_cast<LRESULT (CDialog::*)(WPARAM, LPARAM)>(&CPrintDialogEx::HandleInitDialog))
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
const AFX_MSGMAP classCPrintDialogEx_msgmap = { gbm_CPrintDialogEx, printEntries };
const AFX_MSGMAP classCReBar_msgmap = { gbm_CReBar, g_emptyMsgEntries_Other12Msgmap };
const AFX_MSGMAP classCRichEditView_msgmap = { gbm_CRichEditView, g_emptyMsgEntries_Other12Msgmap };
const AFX_MSGMAP classCScreenWnd_msgmap = { gbm_CScreenWnd, g_emptyMsgEntries_Other12Msgmap };
} } }  // namespace openmfc::detail::other12msgmap
