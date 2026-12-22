#include "Mfc07MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"

namespace openmfc { namespace detail { namespace mfc07msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Mfc07Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CMFCShadowWnd() { return impl__GetThisMessageMap_CMiniFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCShellListCtrl() { return impl__GetThisMessageMap_CMFCListCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCShellTreeCtrl() { return impl__GetThisMessageMap_CTreeCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCSpinButtonCtrl() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCStandardColorsPropertyPage() { return impl__GetThisMessageMap_CPropertyPage__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCStatusBar() { return impl__GetThisMessageMap_CPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCTabCtrl() { return impl__GetThisMessageMap_CMFCBaseTabCtrl__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMFCTasksPane() { return impl__GetThisMessageMap_CDockablePane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCMFCShadowWnd_msgmap = { gbm_CMFCShadowWnd, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShadowWnd) };
const AFX_MSGMAP classCMFCShellListCtrl_msgmap = { gbm_CMFCShellListCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShellListCtrl) };
const AFX_MSGMAP classCMFCShellTreeCtrl_msgmap = { gbm_CMFCShellTreeCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCShellTreeCtrl) };
const AFX_MSGMAP classCMFCSpinButtonCtrl_msgmap = { gbm_CMFCSpinButtonCtrl, openmfc::message_maps::Entries(openmfc::message_maps::CMFCSpinButtonCtrl) };
const AFX_MSGMAP classCMFCStandardColorsPropertyPage_msgmap = { gbm_CMFCStandardColorsPropertyPage, g_emptyMsgEntries_Mfc07Msgmap };
const AFX_MSGMAP classCMFCStatusBar_msgmap = { gbm_CMFCStatusBar, openmfc::message_maps::Entries(openmfc::message_maps::CMFCStatusBar) };
namespace {
using ThisClass = CMFCTabCtrl;
const AFX_MSGMAP_ENTRY tabCtrlEntries[] = {
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_SIZE()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMFCTabCtrl_msgmap = { gbm_CMFCTabCtrl, tabCtrlEntries };
const AFX_MSGMAP classCMFCTasksPane_msgmap = { gbm_CMFCTasksPane, openmfc::message_maps::Entries(openmfc::message_maps::CMFCTasksPane) };
} } }  // namespace openmfc::detail::mfc07msgmap
