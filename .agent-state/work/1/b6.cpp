#include "pc.h"
void App::Main() {
    SETUP
    Pane* n = MakePane("NEW", 500, CRect(600, 300, 640, 350)); CSize z;
    auto A = [&](const char* t, Cont* c, CSize mn = CSize(1, 1)) { printf("#### %s\n", t); n->mn = mn; ::SetWindowPos(n->m_hWnd, 0, 600, 300, 40, 50, SWP_NOZORDER | SWP_NOACTIVATE); TRY(printf("ret %s\n", N(c->AddPane(n)))); Tree(c); Place(); };
    auto P = [&](const char* name, Pane* p, Pane* q, Div* d) { Place(); return MakeCont(name, &m, p, q, d); };
    auto Pos = [&](CWnd* w, int x, int y, int cx, int cy) { ::SetWindowPos(w->m_hWnd, 0, x, y, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE); };
    x = P("X", 0, b, s); Pos(b, -20, -5, 11, 10); A("small neg", x); A("small neg min 40", (Pos(b, -20, -5, 11, 10), x->m_pBarLeftTop = 0, x), CSize(40, 40)); x = P("X", 0, f, s2); Pos(f, -20, -5, 11, 10); A("small neg horz", x); 
    x = P("X", 0, b, 0); Pos(b, -20, -5, 11, 10); A("small neg no div", x); x = P("X", 0, b, 0); Pos(b, 20, 5, 0, 10); A("zero width no div", x); x = P("X", 0, b, 0); Pos(b, 20, 5, 10, 0); A("zero height no div", x, CSize(5, 50)); x = P("X", 0, b, s); Pos(b, 20, 5, 10, 0); A("zero height", x, CSize(5, 50));
    x = Full(l, r); l->SetPane(0, TRUE); b->ShowWindow(SW_HIDE); A("LC hidden b", x);  x = Full(l, r); l->SetPane(0, TRUE); b->ShowWindow(SW_HIDE); l->SetPaneDivider(0); A("LC hidden b no div", x);
    x = Full(l, r); r->SetPane(0, TRUE); r->SetPane(0, FALSE); A("RC empty direct", r);  x = Full(l, r); r->SetPane(0, TRUE); A("RC half direct", r);
    x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); r->SetPane(0, TRUE); r->SetPane(0, FALSE); A("both empty", x);  x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); x->SetPaneDivider(0); A("LC empty no parent div", x); x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); A("LC empty min", x, CSize(130, 230));
    x = Full(l, r); l->SetPane(0, TRUE); l->SetPane(0, FALSE); l->SetPaneContainer(MakeCont("DEEP", &m, 0, 0, 0), TRUE); A("deep empty", x);
}
