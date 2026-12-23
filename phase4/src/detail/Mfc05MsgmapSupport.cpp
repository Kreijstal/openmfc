#include "Mfc05MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

extern "C" void impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z();
extern "C" void impl__OnPaint_CMFCOutlookBar__IEAAXXZ();

namespace openmfc { namespace detail { namespace mfc05msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc05Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCLinkCtrl() { return impl__GetThisMessageMap_CMFCButton__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCListCtrl() { return impl__GetThisMessageMap_CListCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCMaskedEdit() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCMenuBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCMenuButton() { return impl__GetThisMessageMap_CMFCButton__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCMousePropertyPage() { return impl__GetThisMessageMap_CPropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCOutlookBar() { return impl__GetThisMessageMap_CBaseTabbedPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCOutlookBarPane() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCLinkCtrl_msgmap = { gbm_CMFCLinkCtrl, g_emptyMsgEntries_Mfc05Msgmap };
const AFX_MSGMAP classCMFCListCtrl_msgmap = { gbm_CMFCListCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCListCtrl) };
const AFX_MSGMAP classCMFCMaskedEdit_msgmap = { gbm_CMFCMaskedEdit, openmfc::message_maps::Entries(openmfc::message_maps::CMFCMaskedEdit) };
const AFX_MSGMAP classCMFCMenuBar_msgmap = { gbm_CMFCMenuBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCMenuBar) };
const AFX_MSGMAP classCMFCMenuButton_msgmap = { gbm_CMFCMenuButton, g_emptyMsgEntries_Mfc05Msgmap };
const AFX_MSGMAP classCMFCMousePropertyPage_msgmap = { gbm_CMFCMousePropertyPage, openmfc::message_maps::Entries(openmfc::message_maps::CMFCMousePropertyPage) };
namespace {
const AFX_MSGMAP_ENTRY outlookBarEntries[] = {
    OPENMFC_EXPORTED_HANDLER(WM_CREATE, 0, 0, 0, AfxSig_i_v_s, impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z)
    OPENMFC_EXPORTED_HANDLER(WM_PAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnPaint_CMFCOutlookBar__IEAAXXZ)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCOutlookBar_msgmap = { gbm_CMFCOutlookBar, outlookBarEntries };
const AFX_MSGMAP classCMFCOutlookBarPane_msgmap = { gbm_CMFCOutlookBarPane, g_emptyMsgEntries_Mfc05Msgmap };
} } }  // namespace openmfc::detail::mfc05msgmap
