#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
struct B5 : Bar { bool pl = false; LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (pl && m == WM_ERASEBKGND) P("  erase\n"); if (pl && m == WM_PAINT) { CRect r; GetUpdateRect(r, FALSE); P("  paint (%d %d %d %d)\n", r.left, r.top, r.right, r.bottom); } return Bar::WindowProc(m, w, l); } };
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702}; B5 b; b.Create(f); b.SetIndicators(ids, 3); f->ShowWindow(SW_SHOW); MSG m; for (int i = 0; i < 20; ++i) { while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) DispatchMessage(&m); Sleep(5); }
  b.Mv(0, 0, 300, 60); for (int i = 0; i < 3; ++i) { b.SetPaneWidth(i, 50); } b.UpdateWindow(); b.pl = true;
  for (UINT st : {0u, (UINT)SBPS_NOBORDERS, (UINT)SBPS_POPOUT, (UINT)SBPS_DISABLED, (UINT)SBPS_STRETCH, (UINT)(SBPS_NOBORDERS | SBPS_POPOUT)}) for (int ic : {0, 9}) { P("style %x ic %d\n", st, ic); auto& p = b.Data()[1]; p.rect = CRect(20, 10, 90, 40); p.cxIcon = ic; p.nStyle = st; b.InvalidatePaneContent(1); b.SendMessage(WM_TIMER, p.nID); P(" text\n"); b.SetPaneText(1, L"a"); b.SetPaneText(1, L"b"); P(" prog\n"); b.EnablePaneProgressBar(1, 50); b.SetPaneProgress(1, 9); b.EnablePaneProgressBar(1, -1); P(" col\n"); b.SetPaneTextColor(1, st + ic); b.SetPaneBackgroundColor(1, st + ic); P(" style\n"); b.SetPaneStyle(1, st ^ 0x1000); b.SetPaneStyle(1, st ^ SBPS_NOBORDERS); b.SetPaneStyle(1, st); }
  P("tiny\n"); b.Data()[1].rect = CRect(20, 10, 21, 11); b.InvalidatePaneContent(1); b.Data()[1].rect = CRect(0, 0, 0, 0); b.InvalidatePaneContent(1);
  TerminateProcess(GetCurrentProcess(), 0); }
