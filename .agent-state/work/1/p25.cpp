#include "dock.h"
App app;
int main() { Start(); MakeFrame(); int id = 1;
  for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT}) for (int hs : {0, 1}) for (int from : {0, 1, 2}) for (int alone : {2, 3, 4, 5, 6, 7}) { CString last; int start = 0;
   auto flush = [&](int to) { if (!last.IsEmpty()) printf("al %x h %d from %d alone %d %d..%d: %ls\n", al, hs, from, alone, start, to, (LPCWSTR)last); };
   for (int dy = -46; dy <= 46; ++dy) {
    static const int H[3][3] = {{20, 20, 20}, {16, 34, 16}, {34, 16, 28}}; auto* s = new CDockSite; s->Create(al | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), g_frame, 0, 0); s->ResizeDockSite(600, 400); std::vector<Bar*> b; bool v = al & CBRS_ALIGN_LEFT;
    for (int i = 0; i < 3; ++i) { auto* q = new Bar; q->Make(g_frame, id++, 55, H[hs][i]); if (alone == 4 && i == from || alone == 5 && i != from) q->SetExclusiveRowMode(TRUE); q->PrepareToDock(s, DM_STANDARD); s->DockPane(q, DM_STANDARD, 0); b.push_back(q); }
    if (alone == 2 || alone == 3 || alone > 5) { auto* q = new Bar; q->Make(g_frame, id++, 55, H[hs][from] + (alone == 2 ? 14 : alone == 6 ? -8 : 0)); q->PrepareToDock(s, DM_MOUSE); CRect r; b[from]->GetWindowRect(r); SetCursorPos(r.left + 3, r.top + 3); r.OffsetRect(v ? 0 : 200, v ? 200 : 0); s->DockPane(q, DM_MOUSE, r); b.push_back(q); }
    if (alone == 3) s->ShowPane(b[3], 0, 0, 0); if (alone == 7) s->ShowPane(b[from], 0, 0, 0); auto* row0 = X(b[from])->m_pDockBarRow; CPoint o(4, dy); if (v) o = CPoint(dy, 4); SetCursorPos(300, 200); bool leave = 0; { CBasePane* t = 0; leave = b[from]->IsChangeState(15, &t) != 0; }
    if (!leave) s->MovePane(b[from], 0, o); CString t; if (leave) t = L"leaves"; else { auto& l = X(s)->m_lstDockBarRows; for (POSITION p = l.GetHeadPosition(); p;) { auto* r = X((CDockingPanesRow*)l.GetNext(p)); t += L"["; for (POSITION q = r->m_lstControlBars.GetHeadPosition(); q;) { int k = ((CPane*)r->m_lstControlBars.GetNext(q))->GetDlgCtrlID(); for (int i = 0; i < (int)b.size(); ++i) if (b[i]->GetDlgCtrlID() == k) t.AppendFormat(L"%d", i); } t += L"]"; } CRect r = Local(b[from], s); if (v ? r.top : r.left) t += L" moved"; }
    if (t != last) { flush(dy - 1); start = dy; last = t; } for (auto* q : b) q->DestroyWindow(); s->DestroyWindow(); } flush(46); }
  puts("end"); DONE; }
