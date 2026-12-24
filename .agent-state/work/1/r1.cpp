#include "pc.h"
void App::Main() {
    SETUP
    g_log = false; HDWP h = 0; srand(5); auto Rn = [](int n) { return rand() % n; };
    x = MakeCont("X", &m, a, b, s);
    for (int i = 0; i < 260; ++i) {
        int wa = Rn(300) + 1, wb = Rn(300) + 1, sw = Rn(3) ? 4 : Rn(12), ma = Rn(2) ? 1 : Rn(200), mb = Rn(2) ? 1 : Rn(200), W = Rn(700), fl = i < 160 ? 0 : Rn(4); s->m_nWidth = sw; a->mn = CSize(ma, 1); b->mn = CSize(mb, 1);
        CPaneContainer::m_bMaintainPercentage = fl & 1; CPaneContainer::m_bRetainInternalSliderPosition = fl >> 1;
        ::MoveWindow(a->m_hWnd, 0, 0, wa, 50, FALSE); ::MoveWindow(b->m_hWnd, wa + sw, 0, wb, 50, FALSE); ::MoveWindow(s->m_hWnd, wa, 0, sw, 50, FALSE);
        x->Resize(CRect(0, 0, W, 50), h);
        printf("%d %d %d %d %d %d %d -> %d %d %d %d pct %d %d\n", wa, wb, sw, ma, mb, W, fl, WR(a).Width(), (int)(WR(b).left - g_org.x), WR(b).Width(), (int)(WR(s).left - g_org.x), a->m_nLastPercent, b->m_nLastPercent); }
}
