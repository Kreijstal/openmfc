#include "pc.h"
#define PP(...) puts("## " #__VA_ARGS__); Place(); __VA_ARGS__
#define DEFER(...) puts("[" #__VA_ARGS__ "]"); { HDWP h = ::BeginDeferWindowPos(10); TRY(__VA_ARGS__); printf("end %d\n", ::EndDeferWindowPos(h)); }
void App::Main() {
    SETUP
    printf("widths %d %d %d default %d\n", s->m_nWidth, s2->m_nWidth, s3->m_nWidth, CPaneDivider::m_nDefaultWidth);
    a->mn = CSize(20, 20); b->mn = CSize(30, 30); e->mn = CSize(40, 40); f->mn = CSize(50, 50);
    auto Q = [&](CPaneContainer::BC_FIND_CRITERIA) {}; 
    for (int off : { 10, -10, 90, -90, 300, -300 }) for (int k = 0; k < 8; ++k) { Place(); l = MakeCont("X", &m, a, b, s); printf("## off %d horz %d left %d move %d\n", off, k & 1, (k >> 1) & 1, k >> 2); HDWP h = ::BeginDeferWindowPos(10); l->StretchPaneContainer(off, k & 1, (k >> 1) & 1, k >> 2, h); ::EndDeferWindowPos(h); Tree(l); }
}
