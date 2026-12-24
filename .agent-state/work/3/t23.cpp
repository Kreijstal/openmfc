#define LOGL 0
#include "logged.h"
void Run() {
    F = new Frame(1200, 900); F->ShowWindow(SW_SHOW);
    for (int side = 0; side < 2; side++) for (int kind = 0; kind < 2; kind++) for (int how = 0; how < 2; how++) {
        Fx x = New(""); x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, side ? CBRS_ALIGN_BOTTOM : CBRS_ALIGN_TOP);
        if (kind) x.m->InsertPane(x.c, x.a, CBRS_ALIGN_RIGHT);
        BOOL l; auto c = x.m->Man::FindPaneContainer(x.b, l); if (how) c->AddRef(); x.m->RemovePaneFromPaneContainer(x.b); P("%d%d%d %s", side, kind, how, CN(x.m->m_pRootContainer).c_str()); if (how) c->Release(); P(" %s", CN(x.m->m_pRootContainer).c_str()); x.m->ReleaseEmptyPaneContainers(); P(" -> %s sliders %d\n", CN(x.m->m_pRootContainer).c_str(), (int)x.m->m_lstSliders.GetCount()); 
        x.m->RemovePaneFromPaneContainer(x.a); if (kind) x.m->RemovePaneFromPaneContainer(x.c); P("   empty %s", CN(x.m->m_pRootContainer).c_str()); if (how) { c->AddRef(); c->Release(); } P(" %s", CN(x.m->m_pRootContainer).c_str()); x.m->ReleaseEmptyPaneContainers(); P(" -> %s sliders %d\n", CN(x.m->m_pRootContainer).c_str(), (int)x.m->m_lstSliders.GetCount()); }
}
