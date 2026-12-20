// Release x64 message maps for views and scroll views.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewMessageMap.h"

extern "C" {
void AFXAPI impl__OnPaint_CView__IEAAXXZ(CView*);
int AFXAPI impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z(CView*, CWnd*, UINT, UINT);
int AFXAPI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW*);
void AFXAPI impl__OnDestroy_CView__IEAAXXZ(CView*);
BOOL AFXAPI impl__OnSplitCmd_CView__IEAAHI_Z(CView*, UINT);
BOOL AFXAPI impl__OnNextPaneCmd_CView__IEAAHI_Z(CView*, UINT);
void AFXAPI impl__OnUpdateSplitCmd_CView__IEAAXPEAVCCmdUI___Z(CView*, CCmdUI*);
void AFXAPI impl__OnUpdateNextPaneMenu_CView__IEAAXPEAVCCmdUI___Z(CView*, CCmdUI*);
LRESULT AFXAPI impl__OnPrintClient_CView__IEAA_JPEAVCDC__I_Z(CView*, CDC*, UINT);
LRESULT AFXAPI impl__HandleMButtonDown_CScrollView__QEAA_J_K_J_Z(CScrollView*, WPARAM, LPARAM);
}

namespace {
using openmfc::detail::docview::ViewHandler;
constexpr UINT split = 0xe135, nextPane = 0xe150, previousPane = 0xe151;
void InitialUpdate(CView* view) { view->OnInitialUpdate(); }
const AFX_MSGMAP_ENTRY viewEntries[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_vv, ViewHandler(&impl__OnPaint_CView__IEAAXXZ)},
    {WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_iWww, ViewHandler(&impl__OnMouseActivate_CView__IEAAHPEAVCWnd__II_Z)},
    {WM_CREATE, 0, 0, 0, AfxSig_is, ViewHandler(&impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z)},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, ViewHandler(&impl__OnDestroy_CView__IEAAXXZ)},
    {WM_COMMAND, 0, split, split, AfxSigCmd_EX, ViewHandler(&impl__OnSplitCmd_CView__IEAAHI_Z)},
    {WM_COMMAND, UINT_MAX, split, split, AfxSigCmdUI, ViewHandler(&impl__OnUpdateSplitCmd_CView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, UINT_MAX, nextPane, nextPane, AfxSigCmdUI, ViewHandler(&impl__OnUpdateNextPaneMenu_CView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, 0, nextPane, nextPane, AfxSigCmd_EX, ViewHandler(&impl__OnNextPaneCmd_CView__IEAAHI_Z)},
    {WM_COMMAND, UINT_MAX, previousPane, previousPane, AfxSigCmdUI, ViewHandler(&impl__OnUpdateNextPaneMenu_CView__IEAAXPEAVCCmdUI___Z)},
    {WM_COMMAND, 0, previousPane, previousPane, AfxSigCmd_EX, ViewHandler(&impl__OnNextPaneCmd_CView__IEAAHI_Z)},
    {0x364, 0, 0, 0, AfxSig_vv, ViewHandler(&InitialUpdate)},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, ViewHandler(&impl__OnPrintClient_CView__IEAA_JPEAVCDC__I_Z)},
    {}
};
const AFX_MSGMAP_ENTRY scrollEntries[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, ViewHandler(&CScrollView::OnSize)},
    {WM_HSCROLL, 0, 0, 0, AfxSig_SCROLL, ViewHandler(&CScrollView::OnHScroll)},
    {WM_VSCROLL, 0, 0, 0, AfxSig_SCROLL, ViewHandler(&CScrollView::OnVScroll)},
    {WM_MOUSEWHEEL, 0, 0, 0, AfxSig_MOUSEWHEEL, ViewHandler(&CScrollView::OnMouseWheel)},
    {WM_MBUTTONDOWN, 0, 0, 0, AfxSig_lwl, ViewHandler(&impl__HandleMButtonDown_CScrollView__QEAA_J_K_J_Z)},
    {WM_PRINTCLIENT, 0, 0, 0, AfxSig_l_D_u, ViewHandler(&CScrollView::OnPrintClient)},
    {}
};
}

// Symbol: ?GetMessageMap@CView@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* AFXAPI impl__GetMessageMap_CView__MEBAPEBUAFX_MSGMAP__XZ(const CView*) { return CView::GetThisMessageMap(); }
// Symbol: ?GetThisMessageMap@CView@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* AFXAPI impl__GetThisMessageMap_CView__KAPEBUAFX_MSGMAP__XZ() { return CView::GetThisMessageMap(); }
const AFX_MSGMAP* CView::GetThisMessageMap() {
    static const AFX_MSGMAP map={&CWnd::GetThisMessageMap,viewEntries};
    return &map;
}
const AFX_MSGMAP* CView::GetMessageMap() const { return CView::GetThisMessageMap(); }
// Symbol: ?GetMessageMap@CScrollView@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* AFXAPI impl__GetMessageMap_CScrollView__MEBAPEBUAFX_MSGMAP__XZ(const CScrollView*) { return CScrollView::GetThisMessageMap(); }
// Symbol: ?GetThisMessageMap@CScrollView@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* AFXAPI impl__GetThisMessageMap_CScrollView__KAPEBUAFX_MSGMAP__XZ() { return CScrollView::GetThisMessageMap(); }
const AFX_MSGMAP* CScrollView::GetThisMessageMap() {
    static const AFX_MSGMAP map={&CView::GetThisMessageMap,scrollEntries};
    return &map;
}
const AFX_MSGMAP* CScrollView::GetMessageMap() const { return CScrollView::GetThisMessageMap(); }
