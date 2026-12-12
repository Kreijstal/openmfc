#include "Frame01MsgmapSupport.h"
#include "openmfc/afxmfc.h"

extern "C" void MS_ABI impl__OnClose_CControlFrameWnd__IEAAXXZ(void*);
extern "C" void MS_ABI impl__OnActivate_CControlFrameWnd__IEAAXIPEAVCWnd__H_Z(void*, UINT, void*, int);
namespace {
// Retail CControlFrameWnd message entries at mfc140u RVA 0x33d120.
class ControlFrameMessages : public CWnd {
public:
    void OnClose() { impl__OnClose_CControlFrameWnd__IEAAXXZ(this); }
    void OnActivate(UINT state, CWnd* other, BOOL minimized) {
        impl__OnActivate_CControlFrameWnd__IEAAXIPEAVCWnd__H_Z(this, state, other, minimized);
    }
};
using ThisClass = ControlFrameMessages;
const AFX_MSGMAP_ENTRY controlFrameEntries[] = {
    ON_WM_CLOSE()
    ON_WM_ACTIVATE()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}

namespace openmfc { namespace detail { namespace frame01msgmap {
const AFX_MSGMAP_ENTRY g_emptyMsgEntries_Frame01Msgmap[] = { {0,0,0,0, AfxSig_end, (AFX_PMSG)0} };
const AFX_MSGMAP* AFXAPI gbm_CControlFrameWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CFrameWndEx() { return impl__GetThisMessageMap_CFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIChildWndEx() { return impl__GetThisMessageMap_CMDIChildWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIClientAreaWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDIFrameWndEx() { return impl__GetThisMessageMap_CMDIFrameWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP* AFXAPI gbm_CMDITabProxyWnd() { return impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ(); }
const AFX_MSGMAP classCControlFrameWnd_msgmap = { gbm_CControlFrameWnd, controlFrameEntries };
const AFX_MSGMAP classCFrameWndEx_msgmap = { gbm_CFrameWndEx, g_emptyMsgEntries_Frame01Msgmap };
namespace {
using ThisClass = CMDIChildWndEx;
const AFX_MSGMAP_ENTRY mdiChildEntries[] = {
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_SIZE()
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
}
const AFX_MSGMAP classCMDIChildWndEx_msgmap = { gbm_CMDIChildWndEx, mdiChildEntries };
const AFX_MSGMAP classCMDIClientAreaWnd_msgmap = { gbm_CMDIClientAreaWnd, g_emptyMsgEntries_Frame01Msgmap };
const AFX_MSGMAP classCMDIFrameWndEx_msgmap = { gbm_CMDIFrameWndEx, g_emptyMsgEntries_Frame01Msgmap };
const AFX_MSGMAP classCMDITabProxyWnd_msgmap = { gbm_CMDITabProxyWnd, g_emptyMsgEntries_Frame01Msgmap };
} } }  // namespace openmfc::detail::frame01msgmap
