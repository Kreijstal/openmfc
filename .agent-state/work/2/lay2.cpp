#include "vm.h"
CWinApp app; struct Frame : CFrameWndEx {};
static void Rects(Bar& b) { P("box %d (%d %d %d %d) |", b.m_cxSizeBox, b.m_rectSizeBox.left, b.m_rectSizeBox.top, b.m_rectSizeBox.right, b.m_rectSizeBox.bottom); for (int i = 0; i < b.m_nCount; ++i) { CRect r = b.Data()[i].rect; P(" (%d %d)", r.left, r.right); } P("\n"); }
int main() { setvbuf(stdout, 0, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, GetCommandLine(), 0);
  auto f = new Frame; f->Create(0, L"f", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 300)); auto g = new Frame; g->Create(0, L"g", WS_POPUP, CRect(0, 0, 500, 300)); UINT ids[] = {0, 0xE701, 0xE702, 0xE703, 0, 0xE701};
  auto set = [&](Bar& b, std::initializer_list<int> w, std::initializer_list<int> ic, UINT mask, int cx) { int i = 0; for (int x : w) { b.Data()[i].cxText = x; b.Data()[i].nStyle = mask >> i & 1 ? SBPS_STRETCH : 0; ++i; } i = 0; for (int x : ic) b.Data()[i++].cxIcon = x; b.Mv(0, 0, cx, 21); b.Mv(0, 0, cx, 22); P("mask %x cx %d ", mask, cx); Rects(b); };
  for (Frame* p : {g, f}) { Bar b; b.Create(p); b.SetIndicators(ids, 4);
    for (int m = 0; m < 16; ++m) set(b, {20, 21, 22, 23}, {0, 0, 0, 0}, m, 300);
    P("icons\n"); set(b, {20, 21, 22, 23}, {5, 16, 32, 1}, 0, 300); set(b, {20, 21, 22, 23}, {5, 16, 32, 1}, 2, 300);  set(b, {0, 0, 22, 23}, {5, 16, 32, 1}, 0, 300);
    P("fit\n"); for (int cx = 104; cx < 125; ++cx) set(b, {20, 21, 22, 23}, {0, 0, 0, 0}, 2, cx); for (int cx : {0,1,2,3,4,5,6,7,8, 9, 10, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34}) set(b, {20, 21, 22, 23}, {0, 0, 0, 0}, 0, cx);
    for (int s : {8, 12, 24}) { CFont n; n.CreatePointFont(s * 10, L"Tahoma"); b.SendMessage(WM_SETFONT, (WPARAM)n.m_hObject, 0); P("font %d ", s); b.Dump("f"); set(b, {20, 21, 22, 23}, {0, 0, 0, 0}, 1, 300); b.Mv(0,0, 200, 60); Rects(b); P("getfont %d cur %d\n", b.GetFont()->m_hObject == n.m_hObject, b.GetCurrentFont() == n.m_hObject); }
    b.DestroyWindow(); }
  TerminateProcess(GetCurrentProcess(), 0); }
