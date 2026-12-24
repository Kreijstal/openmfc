#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
struct B3 : Bar { LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (log && (m == WM_ERASEBKGND || m == WM_PAINT || m == WM_NCPAINT || m == WM_SIZE || m == WM_TIMER || m == WM_WINDOWPOSCHANGED)) P(" msg %x\n", m); return Bar::WindowProc(m, w, l); } };
static void Show(Bar& b, const char* t) { CRgn r; r.CreateRectRgn(0, 0, 0, 0); int k = GetUpdateRgn(b, r, FALSE); CRect x(0, 0, 0, 0); if (k > 1) r.GetRgnBox(x); BOOL er = FALSE; { MSG m; } P(" %s dirty %d (%d %d %d %d)\n", t, k, x.left, x.top, x.right, x.bottom); BYTE d[4000]; RGNDATA* rd = (RGNDATA*)d; if (k == 3 && GetRegionData(r, 4000, rd)) { RECT* q = (RECT*)rd->Buffer; for (DWORD i = 0; i < rd->rdh.nCount; ++i) P("   (%d %d %d %d)\n", q[i].left, q[i].top, q[i].right, q[i].bottom); } ValidateRect(b, 0); }
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0); vmlog = false;
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703, 77};
  B3 b; b.Create(f); b.SetIndicators(ids, 3); f->ShowWindow(SW_SHOW); b.Mv(0, 200, 400, 24); MSG m; for (int i = 0; i < 30; ++i) { while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) DispatchMessage(&m); Sleep(10); } b.UpdateWindow(); b.log = true; Show(b, "start"); b.Dump("start");
#define T(n, ...) P("* " n "\n"); Try(n, [&] { __VA_ARGS__; }); Show(b, n); b.Dump(n);
  T("si", P("%d\n", b.SetIndicators(ids, 4))); T("si0", P("%d\n", b.SetIndicators(0, 4))); T("sin", P("%d\n", b.SetIndicators(ids, 5))); T("si", b.SetIndicators(ids, 3));
  for (int i : {0, 1}) { P("**** %d\n", i);
    T("text", b.SetPaneText(i, L"some")); T("text same", b.SetPaneText(i, L"some")); T("text noupd", b.SetPaneText(i, L"some2", FALSE)); T("text null", b.SetPaneText(i, 0)); T("text null2", b.SetPaneText(i, 0)); T("text empty", b.SetPaneText(i, L"")); 
    T("tip", b.SetTipText(i, L"tt")); T("width", b.SetPaneWidth(i, 50)); T("width same", b.SetPaneWidth(i, 50)); T("width-", b.SetPaneWidth(i, -5)); T("width0", b.SetPaneWidth(i, 0)); T("width", b.SetPaneWidth(i, 40));
    T("info", b.SetPaneInfo(i, b.GetItemID(i), 0, 40)); T("info same", b.SetPaneInfo(i, b.GetItemID(i), 0, 40)); T("info st", b.SetPaneInfo(i, b.GetItemID(i), SBPS_POPOUT, 40)); T("info id", b.SetPaneInfo(i, 1234, SBPS_POPOUT, 40)); T("info w", b.SetPaneInfo(i, 1234, SBPS_POPOUT, 60)); T("info -", b.SetPaneInfo(i, 1234, SBPS_POPOUT, -60)); T("info stretch", b.SetPaneInfo(i, 1234, SBPS_STRETCH, 10)); T("info stretch w", b.SetPaneInfo(i, 1234, SBPS_STRETCH, 11));
    T("style", b.SetPaneStyle(i, SBPS_NOBORDERS)); T("style same", b.SetPaneStyle(i, SBPS_NOBORDERS)); T("style stretch", b.SetPaneStyle(i, SBPS_STRETCH)); T("style 0", b.SetPaneStyle(i, 0));
    T("tc", b.SetPaneTextColor(i, 1)); T("tc same", b.SetPaneTextColor(i, 1)); T("tc no", b.SetPaneTextColor(i, 2, FALSE)); T("bc", b.SetPaneBackgroundColor(i, 0xff)); T("bc no", b.SetPaneBackgroundColor(i, 0xfe, FALSE));
    T("pb", b.EnablePaneProgressBar(i, 100)); T("pb same", b.EnablePaneProgressBar(i, 100)); T("pp", b.SetPaneProgress(i, 30)); T("pp same", b.SetPaneProgress(i, 30)); T("pp no", b.SetPaneProgress(i, 31, FALSE)); T("pp over", b.SetPaneProgress(i, 131)); T("pb-", b.EnablePaneProgressBar(i, -1)); T("pp off", b.SetPaneProgress(i, 31));
    CBitmap bm; bm.CreateBitmap(20, 9, 1, 1, 0);
    T("icon", b.SetPaneIcon(i, LoadIcon(0, IDI_APPLICATION))); T("icon same", b.SetPaneIcon(i, LoadIcon(0, IDI_APPLICATION))); T("icon no", b.SetPaneIcon(i, LoadIcon(0, IDI_APPLICATION), FALSE)); T("icon 0", b.SetPaneIcon(i, (HICON)0)); T("bmp", b.SetPaneIcon(i, bm)); T("bmp same", b.SetPaneIcon(i, bm)); T("bmp no", b.SetPaneIcon(i, bm, 0, FALSE)); T("bmp0", b.SetPaneIcon(i, (HBITMAP)0)); T("bad", b.SetPaneIcon(i, (HBITMAP)0x12345)); T("badi", b.SetPaneIcon(i, (HICON)0x12345));
    T("inv", b.InvalidatePaneContent(i)); }
  T("inv9", b.InvalidatePaneContent(9)); T("inv-", b.InvalidatePaneContent(-1));
  TerminateProcess(GetCurrentProcess(), 0); }
