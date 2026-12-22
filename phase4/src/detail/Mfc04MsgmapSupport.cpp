#include "Mfc04MsgmapSupport.h"
#include "detail/MessageMapEntries.h"

namespace openmfc { namespace detail { namespace mfc04msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc04Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCDropDownListBox() { return impl__GetThisMessageMap_CMFCPopupMenu__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCDropDownToolBar() { return impl__GetThisMessageMap_CMFCToolBar__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCEditBrowseCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCFontComboBox() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCHeaderCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCKeyMapDialog() { return impl__GetThisMessageMap_CDialogEx__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCDropDownListBox_msgmap = { gbm_CMFCDropDownListBox, openmfc::message_maps::Entries(openmfc::message_maps::CMFCDropDownListBox) };
const AFX_MSGMAP classCMFCDropDownToolBar_msgmap = { gbm_CMFCDropDownToolBar, g_emptyMsgEntries_Mfc04Msgmap };
const AFX_MSGMAP classCMFCEditBrowseCtrl_msgmap = { gbm_CMFCEditBrowseCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCEditBrowseCtrl) };

const AFX_MSGMAP classCMFCHeaderCtrl_msgmap = { gbm_CMFCHeaderCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCHeaderCtrl) };
const AFX_MSGMAP classCMFCKeyMapDialog_msgmap = { gbm_CMFCKeyMapDialog, openmfc::message_maps::Entries(openmfc::message_maps::CMFCKeyMapDialog) };
} } }  // namespace openmfc::detail::mfc04msgmap
