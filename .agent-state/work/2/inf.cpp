#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {}; struct B : Bar { int n = 0; void RecalcLayout() override { ++n; CMFCStatusBar::RecalcLayout(); } };
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702};
  B b; b.Create(f); b.SetIndicators(ids, 3); b.Mv(0, 0, 400, 22);
  for (int tx : {0, 1, 20}) for (int ic : {0, 1, 16}) for (int w : {-1, 0, 3, 4, 5, 9, 24, 28, 44}) { P("tx %d ic %d rect w %d:", tx, ic, w); for (int cx = -5; cx < 60; ++cx) { auto& p = b.Data()[1]; p.cxText = tx; p.cxIcon = ic; p.rect = w < 0 ? CRect(0, 0, 0, 0) : CRect(30, 2, 30 + w, 22); b.n = 0; b.SetPaneInfo(1, p.nID, p.nStyle, cx); if (!b.n) P(" %d", cx); } P("\n"); }
  for (DWORD s : {0x8200, 0x9200, 0xf200, 0x8a00, 0x8f00, 0x2200, 0x1200, 0x4200, 0x4a00, 0x8280, 0x2a00, 0x2800, 0xb800, 0x8800, 0xa200, 0xc200, 0x1400, 0x4100, 0x5500, 0x8210}) { Bar q; q.CreateEx(f, 0, WS_CHILD | s); P("%lx -> %lx\n", s, q.m_dwStyle); q.DestroyWindow(); }
  BYTE am[128], xm[128]; memset(am, 0, 128); memset(xm, 0xff, 128); HICON mono = CreateIcon(0, 32, 16, 1, 1, am, xm); for (int k = 0; k < 3; ++k) { b.SetPaneIcon(1, k ? (HICON)0x1234 : LoadIcon(0, IDI_APPLICATION)); { volatile char junk[3000]; memset((char*)junk, 0x11 * (k + 1), 3000); } b.SetPaneIcon(1, mono); P("mono %d %d %d\n", b.Data()[1].cxIcon, b.Data()[1].cyIcon, b.Data()[1].hImage != 0); }
  TerminateProcess(GetCurrentProcess(), 0); }
