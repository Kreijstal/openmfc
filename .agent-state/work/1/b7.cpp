#include "pc.h"
void App::Main() {
    SETUP
    auto P = [&](const char* name, Pane* p, Pane* q, Div* d) { Place(); return MakeCont(name, &m, p, q, d); };
    const auto LB = CPaneContainer::BC_FIND_BY_LEFT_BAR, RB = CPaneContainer::BC_FIND_BY_RIGHT_BAR;
    #define T(t, ...) printf("#### %s\n", t); TRY(__VA_ARGS__);
    x = P("X", a, b, s); a->ShowWindow(SW_HIDE); T("hidden removed", x->DeletePane(a, LB));
    x = P("X", a, b, s); b->ShowWindow(SW_HIDE); T("other hidden", x->DeletePane(a, LB)); Tree(x);
    x = P("X", a, b, s); a->ShowWindow(SW_HIDE); b->ShowWindow(SW_HIDE); T("both hidden", x->DeletePane(a, LB));
    x = P("X", a, b, 0); T("no div", x->DeletePane(b, RB)); Tree(x);
    x = Full(l, r); x->SetPaneContainer(0, TRUE); x->SetPane(a, TRUE); T("container right", x->DeletePane(a, LB)); Tree(x);
    x = Full(l, r); x->SetPaneContainer(0, FALSE); x->SetPane(e, FALSE); T("container left", x->DeletePane(e, RB)); Tree(x);
    x = Full(l, r); x->SetPaneContainer(0, TRUE); x->SetPane(a, TRUE); e->ShowWindow(SW_HIDE); f->ShowWindow(SW_HIDE); T("hidden container right", x->DeletePane(a, LB)); 
    // last pane of a nested container
    for (int k = 0; k < 6; ++k) { x = Full(l, r); if (k & 4) x->SetPaneDivider(0); Cont* c = k & 1 ? r : l; Pane* rem = k & 1 ? f : b; Pane* first = k & 1 ? e : a; c->SetPane(0, TRUE); printf("#### last %d\n", k); if (k & 2) rem->ShowWindow(SW_HIDE); bool g = g_log; c->DeletePane(rem, RB); Tree(x); }
    s3->m_nWidth = 9; s->m_nWidth = 7; x = Full(l, r); l->SetPane(0, TRUE); T("widths", l->DeletePane(b, RB)); s->m_nWidth = 4; s3->m_nWidth = 6;
    x = Full(l, r); l->SetPane(0, TRUE); x->SetPaneDivider(s2); T("horz parent", l->DeletePane(b, RB)); 
    x = Full(l, r); l->SetPane(0, TRUE); l->SetPaneContainer(MakeCont("DEEP", &m, 0, 0, 0), TRUE); T("empty sub", l->DeletePane(b, RB)); 
    x = Full(l, r); r->SetPane(0, TRUE); r->SetPane(0, FALSE); l->SetPane(0, TRUE); T("other empty", l->DeletePane(b, RB)); 
    puts("-- OnShowPane"); 
    x = P("X", a, b, s); b->ShowWindow(SW_HIDE); T("hide left, right hidden", x->OnShowPane(a, FALSE)); T("hide right", x->OnShowPane(b, FALSE)); Tree(x);
    x = P("X", a, b, 0); T("no div", x->OnShowPane(a, FALSE)); 
    x = Full(l, r); x->SetPaneContainer(0, TRUE); x->SetPane(a, TRUE); T("container right hide", x->OnShowPane(a, FALSE)); T("show", x->OnShowPane(a, TRUE)); Tree(x); 
    Place(); T("foreign hide", x->OnShowPane(e, FALSE)); T("foreign hide", x->OnShowPane(b, FALSE)); T("null", x->OnShowPane(0, FALSE)); T("null l", l->OnShowPane(0, FALSE));
    x = P("X", a, b, s); ::SetWindowPos(b->m_hWnd, 0, 10, 10, 304, 200, SWP_NOZORDER); T("show over", x->OnShowPane(a, TRUE)); Tree(x); 
    x = P("X", 0, b, s); T("one hide", x->OnShowPane(b, FALSE)); x = P("X", a, 0, s); T("one hide", x->OnShowPane(a, FALSE)); 
}
