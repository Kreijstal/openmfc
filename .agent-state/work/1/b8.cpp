#include "pc.h"
void App::Main() {
    SETUP
    auto P = [&](const char* name, Pane* p, Pane* q, Div* d) { Place(); return MakeCont(name, &m, p, q, d); }; HDWP h = 0;
    auto G = [&](Cont* c, int n, BOOL hz, BOOL lf, BOOL mv) { g_log = false; printf("n %d hz %d left %d mv %d, avail %d/%d: ", n, hz, lf, mv, (int)a->avail.cx, (int)b->avail.cx); int q = c->StretchPaneContainer(n, hz, lf, mv, h); printf("ret %d A %s B %s S %s\n", q, R(WR(a)).c_str(), R(WR(b)).c_str(), R(WR(s)).c_str()); g_log = true; };
    for (int n : { 11, -11 }) for (int lf : { 0, 1 }) for (int L : { 0, 3, 5, 6, 7, 11, 20, -3, -11 }) for (int Q : { 0, 3, 6, 11, 20, -11 }) { a->avail = CSize(L, 0); b->avail = CSize(Q, 0); G(P("X", a, b, s), n, TRUE, lf, TRUE); }
    a->avail = CSize(-1, -1); b->avail = CSize(-1, -1);
    puts("-- statics");
    for (int k = 0; k < 4; ++k) { CPaneContainer::m_bRetainInternalSliderPosition = k & 1; CPaneContainer::m_bMaintainPercentage = k >> 1; printf("## retain %d maintain %d\n", k & 1, k >> 1);
        for (int n : { 10, -10 }) for (int lf : { 0, 1 }) for (int mv : { 0, 1 }) { G(P("X", a, b, s), n, TRUE, lf, mv); G(P("X", a, b, s), n, FALSE, lf, mv); }
        for (int w : { 500, 200, 100 }) { x = P("X", a, b, s); a->m_nLastPercent = 60; b->m_nLastPercent = 40; g_log = false; x->Resize(CRect(10, 10, 10 + w, 210), h); printf("resize %d A %s B %s S %s pct %d %d\n", w, R(WR(a)).c_str(), R(WR(b)).c_str(), R(WR(s)).c_str(), a->m_nLastPercent, b->m_nLastPercent); g_log = true; }
        x = P("X", a, b, s); a->m_nLastPercent = 60; b->m_nLastPercent = 40; x->CalculateRecentSize(); Tree(x); x = P("X", a, b, s); x->OnMoveInternalPaneDivider(5, h); x = P("X", a, b, s); a->ShowWindow(SW_HIDE); x->OnShowPane(a, FALSE); a->ShowWindow(SW_SHOWNA); x->OnShowPane(a, TRUE); Tree(x); }
    CPaneContainer::m_bRetainInternalSliderPosition = CPaneContainer::m_bMaintainPercentage = 0;
    puts("-- parent hidden sibling"); x = Full(l, r); l->SetPane(0, TRUE); e->ShowWindow(SW_HIDE); f->ShowWindow(SW_HIDE); TRY(l->DeletePane(b, CPaneContainer::BC_FIND_BY_RIGHT_BAR));
}
