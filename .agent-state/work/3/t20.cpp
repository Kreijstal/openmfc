#define LOGL 0
#include "logged.h"
void Run() {
    CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(LM); F = new Frame; F->EnableDocking(CBRS_ALIGN_ANY); F->ShowWindow(SW_SHOW); Flush();
    Pane* p[3]; const char* nm[] = {"a", "b", "c"}; for (int i = 0; i < 3; i++) { p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 140, 150)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    F->DockPane(p[0]); g_log = 2; P("same value\n"); auto d = p[0]->Def(); p[0]->SetDefaultPaneDivider(d->m_hWnd); P("still %d count %d\n", p[0]->Def() == d, ((Man*)((Div*)d)->m_pContainerManager)->GetPaneCount());
    g_log = 0; int r = p[1]->DockToWindow(p[0], CBRS_ALIGN_BOTTOM); P("dock %d def %d\n", r, p[1]->Def() == d);
}
