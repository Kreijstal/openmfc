#include "pc.h"
void App::Main() { SETUP g_log = false; const auto L = CPaneContainer::BC_FIND_BY_LEFT_BAR, R = CPaneContainer::BC_FIND_BY_RIGHT_BAR;
 auto T = [&](const char* n, Cont* c, Pane* p, CPaneContainer::BC_FIND_CRITERIA k) { printf("#### %s\n", n); TRY(c->DeletePane(p, k)); Tree(c); Place(); };
 T("ab del a", MakeCont("X", &m, a, b, 0), a, L); T("ab del b", MakeCont("X", &m, a, b, 0), b, R); 
 x = Full(l, r); x->SetPaneDivider(0); x->SetPaneContainer(0, TRUE); x->SetPane(a, TRUE); T("a RC del a", x, a, L); x = Full(l, r); x->SetPaneDivider(0); x->SetPaneContainer(0, FALSE); x->SetPane(e, FALSE); T("LC e del e", x, e, R); 
 T("ab del a, wrong", MakeCont("X", &m, a, b, 0), a, R); T("a0 del b", MakeCont("X", &m, a, 0, 0), b, L); T("ab slider del b", MakeCont("X", &m, a, b, s), b, R); T("aa", MakeCont("X", &m, a, a, s), a, L); }
