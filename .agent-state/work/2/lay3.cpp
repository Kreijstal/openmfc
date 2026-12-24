#include <vector>
#include <algorithm>
#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {}; static int cap;
struct B2 : Bar { using CMFCStatusBar::CalcInsideRect; using CMFCStatusBar::SetBorders; int bad = 0, total = 0;
  void Check() { ++total; CRect in; GetClientRect(in); CalcInsideRect(in, TRUE); int box = GetStyle() & SBARS_SIZEGRIP ? std::min<int>(cap, in.Height()) : 0; std::vector<CRect> r(m_nCount); int n = m_nCount, need = 0, st = -1;
    auto width = [&](int i) { auto& p = Data()[i]; int w = p.cxText + p.cxIcon + 4; if (p.cxText > 0 && p.cxIcon > 0) w += 4; return w; };
    for (int i = 0; i < n; ++i) { need += width(i) + (i ? 2 : 0); if (st < 0 && Data()[i].nStyle & SBPS_STRETCH) st = i; }
    int extra = in.Width() - box - need; CRect rb(0, 0, 0, 0); if (box) rb.SetRect(in.right - box, in.top, in.right, in.bottom);
    int limit = box ? rb.left : in.right + m_cxRightBorder + 1, x = in.left, last = -99999;
    for (int i = 0; i < n; ++i) { int w = width(i); if (extra > 0 && i == st) w += extra; if (x < limit) r[i].SetRect(x, in.top, last = std::min(x + w, limit), in.bottom); else r[i].SetRect(0, 0, 0, 0); x += w + 2; }
    if (box && last != -99999) rb.OffsetRect(last - rb.left, 0);
    bool ok = box == m_cxSizeBox && rb == m_rectSizeBox; for (int i = 0; i < n; ++i) ok = ok && r[i] == Data()[i].rect;
    if (!ok && ++bad < 5) { P("cl in (%d %d %d %d) model box (%d %d %d %d):", in.left, in.top, in.right, in.bottom, rb.left, rb.top, rb.right, rb.bottom); for (auto& q : r) P(" (%d %d %d %d)", q.left, q.top, q.right, q.bottom); P("\n"); Dump("is"); } } };
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0);
  Frame* fr[2]; fr[1] = new Frame; fr[1]->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); fr[0] = new Frame; fr[0]->Create(0, L"g", WS_POPUP, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703, 0, 0xE701, 0xE702};
  std::mt19937 rnd(7); auto R = [&](int a, int b) { return a + (int)(rnd() % (b - a + 1)); };
  { B2 b; b.Create(fr[1]); NONCLIENTMETRICS m = {sizeof m}; SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof m, &m, 0); auto o = m;
    for (int s : {12, 25}) for (int h : {15, 30}) { m.iScrollWidth = s; m.iScrollHeight = h; SystemParametersInfo(SPI_SETNONCLIENTMETRICS, sizeof m, &m, 0); b.Mv(0, 0, 100 + s, 80); P("cxv %d cxh %d cyh %d cyv %d box %d\n", GetSystemMetrics(SM_CXVSCROLL), GetSystemMetrics(SM_CXHSCROLL), GetSystemMetrics(SM_CYHSCROLL), GetSystemMetrics(SM_CYVSCROLL), b.m_cxSizeBox); } SystemParametersInfo(SPI_SETNONCLIENTMETRICS, sizeof m, &o, 0);
    b.Mv(0, 0, 100, 60); cap = b.m_cxSizeBox; P("cap %d\n", cap); b.DestroyWindow(); }
  DWORD styles[] = {CBRS_BOTTOM, CBRS_TOP, CBRS_BORDER_ANY, CBRS_GRIPPER | CBRS_BOTTOM, CBRS_LEFT, CBRS_RIGHT, 0, CBRS_BORDER_3D | CBRS_BOTTOM};
  for (int g = 0; g < 2; ++g) for (DWORD st : styles) for (DWORD ex : {0ul, (DWORD)WS_EX_LAYOUTRTL}) { B2 b; b.Create(fr[g], WS_CHILD | st); b.ModifyStyleEx(0, ex); for (int k = 0; k < 400; ++k) { int n = R(1, 7); if (!R(0, 5)) { b.SetIndicators(ids, n); if (!R(0, 2)) b.SetBorders(R(0, 9), R(0, 5), R(0, 9), R(0, 5)); }
      for (int i = 0; i < b.m_nCount; ++i) { auto& p = b.Data()[i]; p.cxText = R(0, 3) ? R(0, 60) : 0; p.cxIcon = R(0, 2) ? 0 : R(1, 40); p.nStyle = R(0, 6) ? 0 : SBPS_STRETCH; }
      b.Mv(0, 0, R(0, 400), R(0, 40)); b.RecalcLayout(); b.Check(); } P("g %d style %lx: %d bad of %d\n", g, st, b.bad, b.total); b.DestroyWindow(); }
  TerminateProcess(GetCurrentProcess(), 0); }
