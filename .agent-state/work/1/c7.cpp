#include "pc.h"
void App::Main() { SETUP g_log = false; for (int k = 0; k < 4; ++k) for (int q = 0; q < 2; ++q) { printf("## %d %d\n", k, q); Cont* n = MakeCont("N", &m, a, b, k & 1 ? s : 0), * j = MakeCont("J", &m, b, e, k & 2 ? s2 : 0); TRY(printf("%d\n", n->AddSubPaneContainer(j, q))); 
  j = MakeCont("J", &m, b, a, k & 2 ? s2 : 0); n = MakeCont("N", &m, a, b, k & 1 ? s : 0); TRY(printf("%d\n", n->AddSubPaneContainer(j, q))); } 
  Cont* n = MakeCont("N", &m, a, b, 0); TRY(printf("%s\n", N(n->FindSubPaneContainer(e, CPaneContainer::BC_FIND_BY_LEFT_BAR)))); 
  puts("mgr unlisted"); m.CPaneContainerManager::AddPane(a); }
