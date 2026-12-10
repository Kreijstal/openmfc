#include "Other11MsgmapSupport.h"

extern "C" int MS_ABI impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z(void*,HELPINFO*);
extern "C" void MS_ABI impl__OnPaint_CCommonDialog__IEAAXXZ(CDialog*);
namespace {
template<class Handler> AFX_PMSG CommonDialogHandler(Handler handler) {
    AFX_PMSG member{};
    static_assert(sizeof(member) == sizeof(handler));
    memcpy(&member,&handler,sizeof(member));
    return member;
}
// Retail CCommonDialog entries at RVA 0x3255f0 (map at 0x3255d8).
const AFX_MSGMAP_ENTRY commonDialogEntries[] = {
    {WM_HELP,0,0,0,AfxSig_bHELPINFO,CommonDialogHandler(&impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z)},
    {WM_PAINT,0,0,0,AfxSig_vv,CommonDialogHandler(&impl__OnPaint_CCommonDialog__IEAAXXZ)},
    {0,0,0,0,AfxSig_end,(AFX_PMSG)0}
};
}
const AFX_MSGMAP* AFXAPI gbm_CDocObjectServer() { return &classCCmdTarget_msgmap; }
namespace openmfc { namespace detail { namespace other11msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Other11Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CCommonDialog() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CCtrlView() { return impl__GetThisMessageMap_CView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CDHtmlDialog() { return impl__GetThisMessageMap_CDialog__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CHtmlEditView() { return impl__GetThisMessageMap_CFormView__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCCmdTarget_msgmap = { nullptr, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCCommonDialog_msgmap = { gbm_CCommonDialog, commonDialogEntries };
const AFX_MSGMAP classCCtrlView_msgmap = { gbm_CCtrlView, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCDHtmlDialog_msgmap = { gbm_CDHtmlDialog, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCDocObjectServer_msgmap = { gbm_CDocObjectServer, g_emptyMsgEntries_Other11Msgmap };
const AFX_MSGMAP classCHtmlEditView_msgmap = { gbm_CHtmlEditView, g_emptyMsgEntries_Other11Msgmap };
} } }  // namespace openmfc::detail::other11msgmap
