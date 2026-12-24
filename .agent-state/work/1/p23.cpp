#include "dock.h"
App app;
#ifndef AL
#define AL CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT
#endif
int main() { Start(); MakeFrame(); int id = 1;
  for (DWORD al : {AL}) for (int hs : {0, 1, 2}) for (int from : {0, 1, 2}) for (int alone : {1, 0}) for (int dx : {-6, 6}) for (int dy = -45; dy <= 45; dy += 9) {
    static const int H[3][3] = {{20, 20, 20}, {16, 34, 16}, {34, 16, 28}}; auto* s = new CDockSite; s->Create(al | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), g_frame, 0, 0); s->ResizeDockSite(600, 400); std::vector<Bar*> b; bool v = al & CBRS_ALIGN_LEFT; CRect sr;
    for (int i = 0; i < 3; ++i) { auto* q = new Bar; q->Make(g_frame, id++, 55, H[hs][i]); q->PrepareToDock(s, DM_STANDARD); s->DockPane(q, DM_STANDARD, 0); b.push_back(q); }
    if (!alone) { auto* q = new Bar; q->Make(g_frame, id++, 55, H[hs][from]); q->PrepareToDock(s, DM_MOUSE); CRect r; b[from]->GetWindowRect(r); SetCursorPos(r.left + 3, r.top + 3); r.OffsetRect(v ? 0 : 200, v ? 200 : 0); s->DockPane(q, DM_MOUSE, r); b.push_back(q); }
    CPoint o(dx, dy); if (v) o = CPoint(dy, dx); CRect r; b[from]->GetWindowRect(r); SetCursorPos(r.left + 3 + o.x, r.top + 3 + o.y); s->MovePane(b[from], 0, o); printf("al %x h %d from %d alone %d %d,%d:", al, hs, from, alone, o.x, o.y);
    s->GetWindowRect(sr); for (auto* q : b) if (IsWindow(q->m_hWnd)) printf(" %s", R(Local(q, s))); printf(" %d,%d\n", sr.Width(), sr.Height()); for (auto* q : b) q->DestroyWindow(); s->DestroyWindow(); }
  puts("end"); DONE; }
