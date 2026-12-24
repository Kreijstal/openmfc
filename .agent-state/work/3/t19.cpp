#define LOGL 0
#include "logged.h"
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW);
    { Fx x = New("AddPaneAndPaneContainer"); x.m->AddPane(x.a); auto c = new CPaneContainer(x.m, x.b); P("0: %d\n", x.m->AddPaneAndPaneContainer(x.a, c, 0)); Tree("0", x.m); }
    { Fx x = New("AddPaneAndPaneContainer"); x.m->AddPane(x.a); auto c = new CPaneContainer(x.m, x.b); P("any: %d\n", x.m->AddPaneAndPaneContainer(x.a, c, CBRS_ALIGN_ANY)); Tree("any", x.m); }
    { Fx x = New("AddPaneAndPaneContainer"); x.m->AddPane(x.a); auto c = new CPaneContainer(x.m, x.b); P("right: %d\n", x.m->AddPaneAndPaneContainer(x.a, c, CBRS_ALIGN_RIGHT)); Tree("right", x.m); P("missing: %d\n", x.m->AddPaneAndPaneContainer(x.d, new CPaneContainer(x.m, x.c), CBRS_ALIGN_LEFT)); Tree("missing", x.m); }
}
