#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
struct T : Bar { BOOL SetPaneText(int n, LPCTSTR s, BOOL b = TRUE) override { P(" t%d", n); return Bar::SetPaneText(n, s, b); } };
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702}; T b; b.Create(f); b.SetIndicators(ids, 3); b.Mv(0, 0, 300, 20);
  auto tm = [&](const char* t) { P(" %s:", t); for (UINT_PTR i = 0; i < 0x20000; ++i) if (KillTimer(b, i)) P(" %llx", (long long)i); P("\n"); }; auto an = [&](int i, int rate = 9000) { HIMAGELIST l = ImageList_Create(9, 8, ILC_COLOR32, 3, 1); CBitmap c; c.CreateBitmap(18, 8, 1, 32, 0); ImageList_Add(l, c, 0); b.SetPaneAnimation(i, l, rate); ImageList_Destroy(l); };
  an(1); b.SetPaneInfo(1, 5, 0, 20); tm("id change"); an(1); b.SetPaneInfo(1, 6, 0, 20); b.SetPaneIcon(1, (HICON)0); tm("id change, removed"); an(2); b.SetPaneInfo(2, 5, 0, 20); b.SetIndicators(ids, 3); tm("id change, indicators"); an(1); b.SetIndicators(ids, 3); tm("indicators");
  b.SetTipText(0, L"tip"); b.SetPaneText(0, L"zero"); b.EnablePaneDoubleClick(); b.SendMessage(WM_SETFONT, (WPARAM)GetStockObject(SYSTEM_FONT)); b.SetDrawExtendedArea(); b.DestroyWindow(); b.Dump("destroyed"); P("%d\n", b.Create(f)); b.Dump("again"); P("font %d\n", b.GetFont()->m_hObject == GetStockObject(SYSTEM_FONT)); b.DestroyWindow();
  { T c; c.SetPaneText(0, L""); Try("si", [&] { c.SetIndicators(ids, 3); }); c.SetTipText(1, L"x"); P("create %d\n", c.Create(f)); c.Dump("panes before the window"); c.Mv(0, 0, 200, 20); c.Dump("sized"); c.DestroyWindow(); }
  P("allow %d %d\n", b.DoesAllowDynInsertBefore(), b.CanFloat()); { CSize s = b.CalcFixedLayout(1, 1); P("%d\n", s.cy); }
  P("class %s size %d\n", b.GetRuntimeClass()->m_lpszClassName, b.GetRuntimeClass()->m_nObjectSize);
  TerminateProcess(GetCurrentProcess(), 0); }
