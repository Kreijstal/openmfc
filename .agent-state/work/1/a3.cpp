#include "pc.h"
void App::Main() {
    g_names[g_frame] = "FRAME";
    Mgr& m = *MakeMgr("M"); Mgr& m2 = *MakeMgr("M2"); Tree(m.m_pRootContainer); printf("%s\n", N(m.m_pDockSite));
    Pane* a = MakePane("A", 101, CRect(10, 10, 110, 210)); Pane* b = MakePane("B", 102, CRect(114, 10, 314, 210)); Pane* e = MakePane("E", 103, CRect(320, 10, 420, 100)); Pane* f = MakePane("F", 104, CRect(320, 104, 420, 210));
    Div* s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); Div* s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); Div* s3 = MakeDiv("S3", 203, CRect(314, 10, 320, 210), CPaneDivider::SS_VERT);
    g_log = true;
    puts("-- AddPane"); Cont* c = MakeCont("C", &m, 0, 0, 0);
    TRY(printf("%s\n", N(c->AddPane(a)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(b)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(0)))); Tree(c);
    c->SetPane(0, TRUE); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c);
    c->SetPane(a, TRUE); c->SetPane(b, FALSE);
    c->m_pBarLeftTop = 0; c->m_pLeftContainer = MakeCont("CX", &m, f, 0, 0); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c);
    c->m_pLeftContainer = 0; c->SetPane(0, TRUE); c->SetPane(0, FALSE); c->SetPaneDivider(s); 
    puts("-- AddSubPaneContainer"); 
    auto T = [&](const char* n, CDockablePane* p, CDockablePane* q, CDockablePane* r, CDockablePane* t, BOOL right) { printf("** %s\n", n);
        Cont* x = MakeCont("ROOT", &m, p, q, s); Cont* y = MakeCont("NEW", &m2, r, t, s2); TRY(printf("%d\n", x->AddSubPaneContainer(y, right))); Tree(x); };
    T("ab ae right", a, b, a, e, TRUE); T("ab ae left", a, b, a, e, FALSE); T("ab ea right", a, b, e, a, TRUE); T("ab ea left", a, b, e, a, FALSE); T("ab be right", a, b, b, e, TRUE); T("ab eb left", a, b, e, b, FALSE); T("a0 ae", a, 0, a, e, TRUE); T("ab ef", a, b, e, f, TRUE); T("ab a0", a, b, a, 0, TRUE); T("ab 0a", a, b, 0, a, FALSE); T("ab 0a r", a, b, 0, a, TRUE);
    { Cont* x = MakeCont("ROOT", &m, 0, b, s); Cont* l = MakeCont("LEFT", &m, a, e, s2); x->SetPaneContainer(l, TRUE); Cont* y = MakeCont("NEW", &m, e, f, s3); TRY(printf("%d\n", x->AddSubPaneContainer(y, TRUE))); Tree(x); }
    puts("-- AddNode"); 
    auto U = [&](const char* n, CDockablePane* p, CDockablePane* q, CDockablePane* r, CDockablePane* t, int k) { printf("** %s\n", n);
        Cont* x = MakeCont("ROOT", &m, p, q, 0); Cont* y = MakeCont("NEW", &m2, r, t, s2); if (k & 1) x->SetPaneContainer(MakeCont("XL", &m, 0, 0, 0), TRUE); if (k & 2) x->SetPaneContainer(MakeCont("XR", &m, 0, 0, 0), FALSE); TRY(x->AddNode(y)); Tree(x); puts(" new:"); Tree(y); };
    U("00 ef", 0, 0, e, f, 0); U("00 e0", 0, 0, e, 0, 0); U("00 0f", 0, 0, 0, f, 0); U("a0 ef", a, 0, e, f, 0); U("a0 e0", a, 0, e, 0, 0); U("a0 0f", a, 0, 0, f, 0); U("0b ef", 0, b, e, f, 0); U("0b e0", 0, b, e, 0, 0); U("0b 0f", 0, b, 0, f, 0); U("ab ef", a, b, e, f, 0); U("ab e0", a, b, e, 0, 0); U("ab 0f", a, b, 0, f, 0); U("ab 00", a, b, 0, 0, 0);
    U("L00 ef", 0, 0, e, f, 1); U("L0b ef", 0, b, e, f, 1); U("L0b 0f", 0, b, 0, f, 1); U("R00 ef", 0, 0, e, f, 2); U("Ra0 ef", a, 0, e, f, 2); U("LR00 ef", 0, 0, e, f, 3); U("LR00 e0", 0, 0, e, 0, 3); U("LR00 0f", 0, 0, 0, f, 3);
}
