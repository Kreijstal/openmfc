#include "tree.h"
unsigned g_s = 7; int rnd(int a, int b) { g_s = g_s * 1103515245 + 12345; return a + (int)((g_s >> 8) % (unsigned)(b - a + 1)); }
void One(CPaneContainerManager& m, CRect o, CRect i, DWORD al, CSize mo, CSize mi) {
    CRect o0 = o, i0 = i, s(1, 2, 3, 4); DWORD st = 77; m.CalcRects(o, i, s, st, al, mo, mi);
    P("%s %s %x (%d,%d)(%d,%d) -> %s %s %s %x\n", R(o0).c_str(), R(i0).c_str(), al, mo.cx, mo.cy, mi.cx, mi.cy, R(o).c_str(), R(i).c_str(), R(s).c_str(), st);
}
void Run() {
    Man m; DWORD A[] = {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM};
    for (DWORD a : A) {
        One(m, CRect(10, 20, 210, 320), CRect(0, 0, 50, 60), a, CSize(0, 0), CSize(0, 0));
        One(m, CRect(10, 20, 210, 320), CRect(0, 0, 150, 160), a, CSize(0, 0), CSize(0, 0));
        One(m, CRect(10, 20, 210, 320), CRect(5, 6, 550, 560), a, CSize(0, 0), CSize(0, 0));
        One(m, CRect(10, 20, 210, 320), CRect(5, 6, 550, 560), a, CSize(120, 170), CSize(0, 0));
        One(m, CRect(10, 20, 210, 320), CRect(0, 0, 50, 60), a, CSize(0, 0), CSize(120, 170));
        One(m, CRect(10, 20, 210, 320), CRect(0, 0, 50, 60), a, CSize(180, 280), CSize(100, 100));
    }
    for (DWORD a : {0ul, 0x3000ul, 0xF000ul, 0x5000ul, 0x1ul}) One(m, CRect(10, 20, 210, 320), CRect(0, 0, 50, 60), a, CSize(20, 20), CSize(10, 10));
    for (int k = 0; k < 400; k++) { CRect o(CPoint(rnd(-50, 50), rnd(-50, 50)), CSize(rnd(0, 300), rnd(0, 300))), i(CPoint(rnd(-50, 50), rnd(-50, 50)), CSize(rnd(0, 400), rnd(0, 400)));
        One(m, o, i, A[rnd(0, 3)], CSize(rnd(0, 200), rnd(0, 200)), CSize(rnd(0, 200), rnd(0, 200))); }
    CPaneDivider::m_nDefaultWidth = 7; One(m, CRect(10, 20, 210, 320), CRect(0, 0, 150, 160), CBRS_ALIGN_TOP, CSize(0, 0), CSize(0, 0));
}
