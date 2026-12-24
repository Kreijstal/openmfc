#define OPENMFC_APPCORE_IMPL
#include "detail/CommandRoutingSupport.h"

extern "C" int MS_ABI impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CCmdTarget*,UINT,int,void*,void*);

// Symbol: ?GetRoutingFrame@CCmdTarget@@IEAAPEAVCFrameWnd@@XZ
extern "C" void* MS_ABI impl__GetRoutingFrame_CCmdTarget__IEAAPEAVCFrameWnd__XZ(CCmdTarget*) {
    return AfxGetThreadState()->m_pRoutingFrame;
}
// Symbol: ?GetRoutingFrame_@CCmdTarget@@KAPEAVCFrameWnd@@XZ
extern "C" void* MS_ABI impl__GetRoutingFrame__CCmdTarget__KAPEAVCFrameWnd__XZ() {
    return AfxGetThreadState()->m_pRoutingFrame;
}
// Symbol: ?GetRoutingView@CCmdTarget@@IEAAPEAVCView@@XZ
extern "C" void* MS_ABI impl__GetRoutingView_CCmdTarget__IEAAPEAVCView__XZ(CCmdTarget*) {
    return AfxGetThreadState()->m_pRoutingView;
}
// Symbol: ?GetRoutingView_@CCmdTarget@@KAPEAVCView@@XZ
extern "C" void* MS_ABI impl__GetRoutingView__CCmdTarget__KAPEAVCView__XZ() {
    return AfxGetThreadState()->m_pRoutingView;
}

// Symbol: ?OnCmdMsg@CFrameWnd@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CFrameWnd* frame,UINT id,int code,void* extra,AFX_CMDHANDLERINFO* info) {
    const CPushRoutingFrame routing(frame);
    auto* view = frame->GetActiveView();
    if (view && view->OnCmdMsg(id, code, extra, info)) return TRUE;
    if (impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(frame, id, code, extra, info)) return TRUE;
    auto* application = AfxGetApp();
    return application && application->OnCmdMsg(id, code, extra, info);
}

// Symbol: ?OnCmdMsg@CView@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CView* view,UINT id,int code,void* extra,AFX_CMDHANDLERINFO* info) {
    if (impl__OnCmdMsg_CCmdTarget__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(view, id, code, extra, info)) return TRUE;
    auto* document = view->GetDocument();
    if (!document) return FALSE;
    const CPushRoutingView routing(view);        // the document can ask who sent the command
    return document->OnCmdMsg(id, code, extra, info);
}

CFrameWnd* CCmdTarget::GetRoutingFrame() { return static_cast<CFrameWnd*>(impl__GetRoutingFrame__CCmdTarget__KAPEAVCFrameWnd__XZ()); }
CFrameWnd* CCmdTarget::GetRoutingFrame_() { return static_cast<CFrameWnd*>(impl__GetRoutingFrame__CCmdTarget__KAPEAVCFrameWnd__XZ()); }
CView* CCmdTarget::GetRoutingView() { return static_cast<CView*>(impl__GetRoutingView__CCmdTarget__KAPEAVCView__XZ()); }
CView* CCmdTarget::GetRoutingView_() { return static_cast<CView*>(impl__GetRoutingView__CCmdTarget__KAPEAVCView__XZ()); }
int CFrameWnd::OnCmdMsg(UINT id,int code,void* extra,AFX_CMDHANDLERINFO* info) {
    return impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this,id,code,extra,static_cast<AFX_CMDHANDLERINFO*>(info));
}
int CView::OnCmdMsg(UINT id,int code,void* extra,AFX_CMDHANDLERINFO* info) {
    return impl__OnCmdMsg_CView__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this,id,code,extra,static_cast<AFX_CMDHANDLERINFO*>(info));
}
