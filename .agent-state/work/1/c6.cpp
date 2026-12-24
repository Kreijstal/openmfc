#include "pc.h"
struct DD : CPaneDivider { using CPaneDivider::m_pContainerManager; };
void App::Main() { g_log = false; g_realTabs = true; Pane* p[3]; const char* nm[] = { "P0", "P1", "P2" };
    for (int i = 0; i < 3; ++i) { p[i] = MakePane(nm[i], 400 + i, CRect(0, 0, 150, 120)); p[i]->EnableDocking(CBRS_ALIGN_ANY); }
    g_frame->DockPane(p[0], AFX_IDW_DOCKBAR_LEFT); p[1]->DockToWindow(p[0], CBRS_ALIGN_BOTTOM); g_frame->RecalcLayout(); g_log = true;
    Mgr* q = (Mgr*)((DD*)p[0]->GetDefaultPaneDivider())->m_pContainerManager; Cont* c = X(q->m_pRootContainer);
    CDockablePane* g = 0; TRY(g = c->AddPane(p[2])); g_log = false; if (g) g_names[g] = "GROUP"; printf("%s tabs %d\n", g ? g->GetRuntimeClass()->m_lpszClassName : "0", g && g->IsKindOf(RUNTIME_CLASS(CBaseTabbedPane)) ? ((CBaseTabbedPane*)g)->GetTabsNum() : -1); for (int i = 0; i < 3; ++i) printf("%d parent %s\n", i, N(p[i]->GetParent()) ); Tree(c);
    printf("bars %d\n", (int)q->m_lstControlBars.GetCount()); }
