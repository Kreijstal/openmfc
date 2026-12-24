#include "pc.h"
void App::Main() { SETUP x = Full(l, r); Cont* root = MakeCont("TOP", &m, 0, 0, 0); root->SetPaneContainer(x, TRUE); m.m_pRootContainer = root; for (Pane* q : { a, b, e, f }) m.m_lstControlBars.AddTail(q); for (Div* q : { s, s2, s3 }) m.m_lstSliders.AddTail(q);
    a->ShowWindow(SW_HIDE); TRY(printf("%d\n", m.OnShowPane(a, FALSE))); Tree(root); a->ShowWindow(SW_SHOWNA); TRY(printf("%d\n", m.OnShowPane(a, TRUE))); Tree(root);
    puts("two in one"); Place(); b->ShowWindow(SW_HIDE); a->ShowWindow(SW_HIDE); TRY(printf("%d\n", m.OnShowPane(b, FALSE))); Tree(root);
    puts("real attach"); g_realTabs = true; Place(); a->EnableDocking(CBRS_ALIGN_ANY); b->EnableDocking(CBRS_ALIGN_ANY); Cont* t = MakeCont("T", &m, a, 0, 0); g_log = false; CDockablePane* g = 0; TRY(g = t->AddPane(b)); printf("%s same %d\n", g ? g->GetRuntimeClass()->m_lpszClassName : "0", g == t->m_pBarLeftTop); }
