#include "pc.h"
void App::Main() {
    SETUP
    Pane* n = MakePane("NEW", 500, CRect(600, 300, 640, 350)); CSize z;
    auto A = [&](const char* t, Cont* c, CSize mn = CSize(1, 1)) { printf("#### %s\n", t); n->mn = mn; ::SetWindowPos(n->m_hWnd, 0, 600, 300, 40, 50, SWP_NOZORDER | SWP_NOACTIVATE); TRY(printf("ret %s\n", N(c->AddPane(n)))); Tree(c); Place(); };
    auto P = [&](const char* name, Pane* p, Pane* q, Div* d) { Place(); return MakeCont(name, &m, p, q, d); };
    A("0e S2", P("X", 0, f, s2)); A("0e S2 big min", P("X", 0, f, s2), CSize(130, 170)); A("0b S big min", P("X", 0, b, s), CSize(130, 170)); A("0b S min 190", P("X", 0, b, s), CSize(196, 20)); A("0b S min 250", P("X", 0, b, s), CSize(250, 250));
    A("00 S", P("X", 0, 0, s)); A("00 S min", P("X", 0, 0, s), CSize(40, 20));
    x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); A("LC empty", x); x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); l->SetPaneDivider(0); A("LC empty no div", x, CSize(44, 33)); x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); x->SetPaneDivider(s2); A("LC empty horz", x);
    x = P("X", 0, b, s); b->ShowWindow(SW_HIDE); A("hidden b", x); x = P("X", 0, b, s); s->ShowWindow(SW_HIDE); A("hidden slider", x);
    x = Full(l, r); x->SetPaneContainer(0, TRUE); A("0 RC", x);  x = Full(l, r); x->SetPaneContainer(0, TRUE); x->SetPaneDivider(0); A("0 RC no div", x);  x = Full(l, r); x->SetPaneContainer(0, TRUE); x->SetPaneDivider(s2); A("0 RC horz", x); 
    x = Full(l, r); x->SetPaneContainer(0, TRUE); e->ShowWindow(SW_HIDE); f->ShowWindow(SW_HIDE); A("0 hidden RC", x);
    n->fakeAttach = e; A("tab", P("X", a, 0, 0)); n->fakeAttach = 0;
    x = Full(l, r); x->SetPane(b, FALSE); x->m_pRightContainer = 0; l->SetPane(0, TRUE); A("LC{0b} R b", x);
    puts("-- slider width"); s->m_nWidth = 9; x = P("X", a, b, s); x->GetMinSize(z); printf("%d\n", (int)z.cx); x->SetPane(0, TRUE); A("w9", x); s->m_nWidth = 4; 
    n->SetWindowPos(0, 100, 300, 0, 0, SWP_NOZORDER | SWP_HIDEWINDOW, 0); A("hidden new", P("X", 0, b, s));
}
