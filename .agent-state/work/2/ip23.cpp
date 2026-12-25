#define KIND 1
#define HOW 1
#include "ipm.h"
int main(int, char**) {
    Init();
    realDelete = true; { int k = KIND, how = HOW; printf("=== %d %d\n", k, how); Setup* s = new Setup(k); s->item->DoVerb(OLEIVERB_SHOW, s->view); trace.clear(); s->doc->m_bAutoDelete = TRUE; HWND mw = mainFrame->m_hWnd, dw = docFrame ? docFrame->m_hWnd : 0; CFrameWnd* main = mainFrame; if (how == 0) app.m_pMainWnd = 0;
        CFrameWnd* f = how == 1 ? docFrame : main; f->SendMessage(WM_CLOSE); Flush("close"); printf("windows %d %d hook %d srv %ld active %d\n", ::IsWindow(mw), ::IsWindow(dw), ::IsWindow(mw) ? main->m_pNotifyHook != 0 : -1, s->srv.refs, s->srv.active);
        logFrames = false; MSG m; while (::PeekMessage(&m, 0, WM_QUIT, WM_QUIT, PM_REMOVE)) puts("quit"); app.m_pMainWnd = 0; }
    Done();
}
