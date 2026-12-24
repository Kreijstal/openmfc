#include "pc.h"
struct M2 : CPaneContainerManager { using CPaneContainerManager::AddPaneAndPaneContainer; };
void App::Main() { SETUP g_log = false; m.CPaneContainerManager::AddPane(a); x = MakeCont("BR", &m, b, 0, 0); TRY(printf("%d\n", ((M2&)m).AddPaneAndPaneContainer(a, x, 0))); Tree(m.m_pRootContainer); }
