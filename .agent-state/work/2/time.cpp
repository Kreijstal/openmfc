#include "tabs.h"
int main() { Start(); auto* f = MakeParent(); f->ShowWindow(SW_HIDE); for (int r = 0; r < 40; ++r) { P t; DWORD a = GetTickCount(), b, c, d, e; 
 t.Create(CMFCTabCtrl::STYLE_3D_ONENOTE, CRect(0, 0, 200, 150), f, 1); b = GetTickCount(); for (int k = 0; k < 6; ++k) t.AddTab(NewPage(t, 10 + k), L"M"); c = GetTickCount(); t.SetActiveTab(3); t.RemoveTab(r % 6); d = GetTickCount(); t.DestroyWindow(); e = GetTickCount(); printf("%lu %lu %lu %lu\n", b - a, c - b, d - c, e - d); } End(); }
