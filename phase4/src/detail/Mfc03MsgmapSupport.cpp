#include "Mfc03MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ();

namespace openmfc { namespace detail { namespace mfc03msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc03Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCColorDialog() { return impl__GetThisMessageMap_CDialogEx__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCColorPickerCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
// This menu creates its window like a frame, so the handlers of CMFCPopupMenu do not apply.
const AFX_MSGMAP* AFXAPI gbm_CMFCColorPopupMenu() { return impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCColorPropertySheet() { return impl__GetThisMessageMap_CPropertySheet__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCCustomColorsPropertyPage() { return impl__GetThisMessageMap_CPropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCDesktopAlertDialog() { return impl__GetThisMessageMap_CDialogEx__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCDesktopAlertWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCDropDownFrame() { return impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCColorDialog_msgmap = { gbm_CMFCColorDialog, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCColorPickerCtrl_msgmap = { gbm_CMFCColorPickerCtrl, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCColorPopupMenu_msgmap = { gbm_CMFCColorPopupMenu, openmfc::message_maps::Entries(openmfc::message_maps::CMFCColorPopupMenu) };
const AFX_MSGMAP classCMFCColorPropertySheet_msgmap = { gbm_CMFCColorPropertySheet, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCCustomColorsPropertyPage_msgmap = { gbm_CMFCCustomColorsPropertyPage, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCDesktopAlertDialog_msgmap = { gbm_CMFCDesktopAlertDialog, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCDesktopAlertWnd_msgmap = { gbm_CMFCDesktopAlertWnd, g_emptyMsgEntries_Mfc03Msgmap };
const AFX_MSGMAP classCMFCDropDownFrame_msgmap = { gbm_CMFCDropDownFrame, g_emptyMsgEntries_Mfc03Msgmap };
} } }  // namespace openmfc::detail::mfc03msgmap
