#include "dock.h"
App app;
int main() { Start(); MakeFrame(); int id = 1;
  for (int H : {8}) for (int h : {16, 20, 31}) for (int off : {0, 4}) for (int alone : {1, 0}) { CString last; int start = 0; auto flush = [&](int to) { if (!last.IsEmpty()) printf("row %d pane %d off %d alone %d %d..%d: %ls\n", H, h, off, alone, start, to, (LPCWSTR)last); };
   for (int dy = 0; dy <= 1; ++dy) { auto* s = new CDockSite; s->Create(CBRS_ALIGN_TOP | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), g_frame, 0, 0); s->ResizeDockSite(600, 400); std::vector<Bar*> b;
    for (int i = 0; i < 3; ++i) { auto* q = new Bar; q->Make(g_frame, id++, 55, i == 1 ? h : 40); q->PrepareToDock(s, DM_STANDARD); s->DockPane(q, DM_STANDARD, 0); b.push_back(q); }
    if (!alone) { auto* q = new Bar; q->Make(g_frame, id++, 55, h); s->DockPaneLeftOf(q, b[1]); b.push_back(q); }
    auto* r = (CDockingPanesRow*)X(b[1])->m_pDockBarRow; X(s)->ResizeDockSiteByOffset(s->OnResizeRow(r, H - X(r)->m_nRowHeight), FALSE); CRect q = Local(b[1], s); b[1]->CWnd::SetWindowPos(0, q.left, q.top + off, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (dy == 0) printf("bar at %s\n", R(Local(b[1], s)));
    CBasePane* t0 = 0; CString t; if (b[1]->IsChangeState(15, &t0)) t = L"leaves"; else { s->MovePane(b[1], 0, CPoint(4, dy)); printf("after %s\n", R(Local(b[1], s))); auto& l = X(s)->m_lstDockBarRows; for (POSITION p = l.GetHeadPosition(); p;) { auto* r = X((CDockingPanesRow*)l.GetNext(p)); t += L"["; for (POSITION q = r->m_lstControlBars.GetHeadPosition(); q;) { int k = ((CPane*)r->m_lstControlBars.GetNext(q))->GetDlgCtrlID(); for (int i = 0; i < (int)b.size(); ++i) if (b[i]->GetDlgCtrlID() == k) t.AppendFormat(L"%d", i); } t += L"]"; } CRect z = Local(b[1], s); if (z.left != q.left) t += L" moved"; }
    if (t != last) { flush(dy - 1); start = dy; last = t; } for (auto* q : b) q->DestroyWindow(); s->DestroyWindow(); } flush(34); }
  puts("end"); DONE; }
