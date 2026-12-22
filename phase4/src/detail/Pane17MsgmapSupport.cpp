#include "Pane17MsgmapSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxmfc.h"
extern "C" void impl__OnDestroy_CTabbedPane__IEAAXXZ();

namespace openmfc { namespace detail { namespace pane17msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Pane17Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CSmartDockingHighlighterWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CSmartDockingStandaloneGuideWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CTabbedPane() { return impl__GetThisMessageMap_CBaseTabbedPane__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCSmartDockingHighlighterWnd_msgmap = { gbm_CSmartDockingHighlighterWnd, openmfc::message_maps::Entries(openmfc::message_maps::CSmartDockingHighlighterWnd) };
namespace {
using ThisClass = CTabbedPane;
const AFX_MSGMAP_ENTRY tabbedPaneEntries[] = {
    ON_WM_CREATE()
    OPENMFC_EXPORTED_HANDLER(WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, impl__OnDestroy_CTabbedPane__IEAAXXZ)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCTabbedPane_msgmap = { gbm_CTabbedPane, tabbedPaneEntries };
} } }  // namespace openmfc::detail::pane17msgmap
