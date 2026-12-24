#define LOGL 0
#include "logged.h"
void Run() {
    F = new Frame(1200, 900); F->ShowWindow(SW_SHOW);
    for (int parentLeft = 0; parentLeft < 2; parentLeft++) for (int side = 0; side < 2; side++) for (int kind = 0; kind < 2; kind++) for (int parentHalf = 0; parentHalf < 3; parentHalf++) for (int how = 0; how < 2; how++) {
        Fx x = New("", false); g_log = 0; x.m->AddPane(x.e); auto* outer = x.e; 
        x.m->InsertPane(x.a, x.e, parentLeft ? CBRS_ALIGN_LEFT : CBRS_ALIGN_RIGHT);   // a beside e
        x.m->InsertPane(x.b, x.a, side ? CBRS_ALIGN_BOTTOM : CBRS_ALIGN_TOP);         // node of a and b
        if (kind) x.m->InsertPane(x.c, x.a, CBRS_ALIGN_RIGHT);
        if (parentHalf == 1) x.m->RemovePaneFromPaneContainer(x.e);
        if (parentHalf == 2) { x.m->InsertPane(x.d, x.e, CBRS_ALIGN_TOP); }
        BOOL l; auto c = x.m->Man::FindPaneContainer(x.b, l); if (how) c->AddRef(); std::string s0 = CN(x.m->m_pRootContainer); x.m->RemovePaneFromPaneContainer(x.b); std::string s1 = CN(x.m->m_pRootContainer); if (how) c->Release(); std::string s2 = CN(x.m->m_pRootContainer); x.m->ReleaseEmptyPaneContainers(); std::string s3 = CN(x.m->m_pRootContainer); x.m->ReleaseEmptyPaneContainers();
        P("%d%d%d%d%d %s -> %s -> %s -> %s -> %s\n", parentLeft, side, kind, parentHalf, how, s0.c_str(), s1.c_str(), s2.c_str(), s3.c_str(), CN(x.m->m_pRootContainer).c_str());
        for (Pane* p : {x.a, x.b, x.c, x.d, x.e}) p->DestroyWindow(); }
}
