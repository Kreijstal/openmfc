#include "pc.h"
void App::Main() {
    Mgr m; g_names[&m] = "M"; 
    Pane* a = MakePane("A", 101, CRect(10, 10, 110, 210)); Pane* b = MakePane("B", 102, CRect(114, 10, 314, 210));
    Div* s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT);
    printf("div width %d style %x\n", s->GetWidth(), s->m_dwDividerStyle);
    Cont c0; g_names[&c0] = "C0"; Tree(&c0);
    printf("empty %d %d %d vis %d nodes %d ref %d\n", c0.IsEmpty(), c0.IsLeftPartEmpty(), c0.IsRightPartEmpty(), c0.IsVisible(), c0.GetNodeCount(), c0.GetTotalReferenceCount());
    g_log = true;
    CRect r(1, 2, 3, 4); TRY(c0.GetWindowRect(r)); TRY(c0.GetWindowRect(r, TRUE)); CSize z(5, 6); TRY(c0.GetMinSize(z)); printf("%d %d\n", (int)z.cx, (int)z.cy); z = CSize(5, 6); TRY(c0.GetMinSizeLeft(z)); printf("%d %d\n", (int)z.cx, (int)z.cy);
    TRY(printf("step %d\n", c0.GetResizeStep())); TRY(printf("horz %d\n", c0.IsPaneDividerHorz()));
    Cont* c = MakeCont("C", &m, a, b, s); Tree(c);
    printf("empty %d %d %d vis %d nodes %d ref %d\n", c->IsEmpty(), c->IsLeftPartEmpty(), c->IsRightPartEmpty(), c->IsVisible(), c->GetNodeCount(), c->GetTotalReferenceCount());
    printf("lpe %d\n", c->IsLeftPartEmpty(TRUE));  printf("rpe %d\n", c->IsRightPartEmpty(TRUE));
    printf("is left %d %d %d\n", c->IsLeftPane(a), c->IsLeftPane(b), c->IsLeftPane(0)); printf("cont left %d\n", c->IsLeftPaneContainer());
    TRY(c->GetWindowRect(r)); c->GetWindowRect(r, TRUE); c->GetMinSize(z); c->GetMinSizeLeft(z); c->GetMinSizeRight(z); printf("step %d\n", c->GetResizeStep());
    a->mn = CSize(30, 40); b->mn = CSize(50, 20); c->GetMinSize(z);
    a->step = 4; b->step = 6; printf("step %d\n", c->GetResizeStep()); a->step = -1; printf("step %d\n", c->GetResizeStep()); b->step = 0;  printf("step %d\n", c->GetResizeStep()); a->step = 0; b->step = -1; printf("step %d\n", c->GetResizeStep());
    puts("-- hidden a"); a->ShowWindow(SW_HIDE); a->step = 4; b->step = 6;
    printf("vis %d\n", c->IsVisible()); TRY(c->GetWindowRect(r)); c->GetWindowRect(r, TRUE); c->GetMinSize(z); c->GetMinSizeLeft(z); printf("step %d\n", c->GetResizeStep()); printf("lpe %d %d\n", c->IsLeftPartEmpty(TRUE), c->IsRightPartEmpty(TRUE));
    puts("-- hidden both"); b->ShowWindow(SW_HIDE); r = CRect(1, 2, 3, 4);
    printf("vis %d\n", c->IsVisible()); TRY(c->GetWindowRect(r)); c->GetWindowRect(r, TRUE); z = CSize(5, 6); c->GetMinSize(z); z = CSize(5, 6); c->GetMinSizeLeft(z); printf("step %d\n", c->GetResizeStep());
    puts("-- slider only"); s->ShowWindow(SW_SHOW); c->CheckPaneDividerVisibility(); Tree(c); a->ShowWindow(SW_SHOW); c->CheckPaneDividerVisibility(); Tree(c); b->ShowWindow(SW_SHOW); c->CheckPaneDividerVisibility(); Tree(c);
    puts("-- hide by IsVisible"); a->vis = 0; c->CheckPaneDividerVisibility(); printf("vis %d\n", c->IsVisible()); TRY(c->GetWindowRect(r)); a->vis = -1;
    puts("-- recent"); c->CalculateRecentSize(); Tree(c); a->ShowWindow(SW_HIDE); c->CalculateRecentSize(); Tree(c); a->ShowWindow(SW_SHOW);
    puts("-- find"); 
    #define F(o, k) N(c->FindSubPaneContainer(o, (CPaneContainer::BC_FIND_CRITERIA)k))
    TRY(F(a, -1)); TRY(F(a, 4)); TRY(F(0, 0));
    for (int k = 0; k < 4; ++k) TRY(printf("%d: %s %s %s %s\n", k, F(a, k), F(b, k), F(s, k), F(c, k)));
    TRY(printf("%s\n", F(0, 1))); TRY(printf("%s\n", F(0, 3)));
    puts("-- ref"); c->AddRef(); c->AddRef(); printf("%d %d\n", (int)c->GetRefCount(), c->GetTotalReferenceCount()); printf("rel %d\n", (int)c->Release()); printf("rel %d\n", (int)c->Release()); Tree(c); printf("rel %d\n", (int)c->Release()); Tree(c);
    c0.AddRef(); printf("rel empty %d\n", (int)c0.Release()); Tree(&c0);
    Cont* cc = MakeCont("CC", 0, 0, 0, 0); cc->AddRef(); printf("rel empty %d\n", (int)cc->Release()); Tree(cc);
}
