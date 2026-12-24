#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
int main(int, char** v) { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703, 77};
  Bar b; b.Create(f); b.SetIndicators(ids, 3); b.Mv(0, 0, 200, 40);
  int ok1 = 0, ok2 = 0, ok3 = 0, n = 0; for (const wchar_t* face : {L"Tahoma", L"Courier New", L"Arial", L"Marlett"}) for (int s = 1; s < 60; s += 3) { CFont c; c.CreateFont(s & 1 ? s : -s, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0, face); TEXTMETRIC t; { CClientDC d(0); d.SelectObject(&c); d.GetTextMetrics(&t); } b.SendMessage(WM_SETFONT, (WPARAM)c.m_hObject, 0); int y = b.CalcFixedLayout(1, 1).cy - 2 - t.tmHeight; int q = t.tmHeight - t.tmInternalLeading; ++n; ok1 += y == (q - 3) / 2; ok2 += y == q / 2 - 1; ok3 += y == (q + 1) / 3; if (s % 4 == 0 || q < 6) P("(h%d il%d as%d ds%d el%d aw%d: %d) ", t.tmHeight, t.tmInternalLeading, t.tmAscent, t.tmDescent, t.tmExternalLeading, t.tmAveCharWidth, y); }
  P("\n%d %d %d of %d\n", ok1, ok2, ok3, n); b.SendMessage(WM_SETFONT, 0, 0);
  P("== nchit\n"); CRect w; for (int h : {12, 22, 40}) { b.Mv(0, 0, 200, h); b.GetWindowRect(w); for (int box : {-5, 0, 1, 5, 10, 18, 19, 20, 21, 22, 25, 30, 50, 100}) { b.m_cxSizeBox = box; P(" h%d box %d:", h, box); for (int y : {1, 2, 3, h / 2, h - 2, h - 1}) { int x = 0; while (x < 200 && b.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(w.left + x, w.top + y)) != 17) ++x; P(" %d", x); } P("\n"); } }
  TerminateProcess(GetCurrentProcess(), 0); }
