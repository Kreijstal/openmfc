#include "dock.h"
#ifndef SEED0
#define SEED0 1201
#endif
#ifndef STEPS
#define STEPS 60
#endif
#ifndef COUNT
#define COUNT 8
#endif
App app;
static unsigned g_r; static int Rnd(int n) { g_r = g_r * 1103515245u + 12345u; return (g_r >> 16) % n; }
struct RBar : Bar { bool m_noSib = false; BOOL DoesAllowSiblingBars() const override { return !m_noSib; } };
#ifdef ONLY
struct RSite : LogSite { RSite() { char b[9]; static int n = 0; sprintf(b, "s%d", n++); g_names[this] = b; } };
#else
struct RSite : CDockSite {};
#endif
static void Seed(int seed) {
    g_r = seed * 7919u; printf("=== seed %d\n", seed);
    auto* f = MakeFrame(); static const DWORD al[4] = {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_RIGHT};
    std::vector<CDockSite*> sites; for (int i = 0; i < 2; ++i) { auto* s = new RSite; s->Create(al[(seed + i) % 4] | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), f, 0, 0); s->ResizeDockSite(600, 400); sites.push_back(s); }
    std::vector<RBar*> bars; int n = 2 + Rnd(5);
    for (int i = 0; i < n; ++i) { auto* b = new RBar; int cx = 30 + Rnd(10) * 25, cy = 16 + Rnd(4) * 6; b->m_resizable = Rnd(4) == 0; b->m_noSib = Rnd(8) == 0; if (!Rnd(6)) b->m_expand = 40;
        b->Make(f, i + 1, cx, cy, WS_CHILD | (Rnd(6) ? WS_VISIBLE : 0) | CBRS_TOP, AFX_DEFAULT_PANE_STYLE | (b->m_resizable ? AFX_CBRS_RESIZE : 0)); if (!Rnd(8)) b->SetExclusiveRowMode(TRUE); bars.push_back(b); printf("b%d %dx%d nosib %d excl %d res %d exp %d\n", i + 1, cx, cy, b->m_noSib, b->GetExclusiveRowMode(), b->m_resizable, b->m_expand); }
    std::vector<int> at(n, -1);
    for (int st = 0; st < STEPS; ++st) {
        int k = Rnd(n), op = Rnd(15);
#ifdef ONLY
        g_log = st >= STEP - 1 && st <= STEP; if (st > STEP) return;
#endif
 RBar* b = bars[k]; int w = at[k]; char t[200] = "-";
        if (op < 6 || w < 0) {
            if (w >= 0) { b->UndockPane(Rnd(2)); at[k] = -1; sprintf(t, "undock b%d", k + 1); }
            else { static const AFX_DOCK_METHOD ms[] = {DM_MOUSE, DM_DBL_CLICK, DM_SHOW, DM_RECT, DM_STANDARD}; int si = Rnd(2); auto m = ms[Rnd(5)]; CRect r(CPoint(Rnd(620) - 10, Rnd(420) - 10), CSize(b->m_cx, b->m_cy)); bool nr = Rnd(3) == 0; CPoint c(Rnd(600), Rnd(60)); if (Rnd(2)) c = CPoint(c.y, c.x % 400); SetCursorPos(c.x, c.y);
                sprintf(t, "dock b%d s%d m%d %s cur %d,%d", k + 1, si, m, nr ? "null" : R(r), c.x, c.y); printf(" %d %s\n", st, t); b->PrepareToDock(sites[si], m); sites[si]->DockPane(b, m, nr ? nullptr : (LPCRECT)r); at[k] = si; }
        } else switch (op) {
        case 6: { bool sh = !(b->GetStyle() & WS_VISIBLE); BOOL d = Rnd(4) == 0; sprintf(t, "show b%d %d delay %d", k + 1, sh, d); printf(" %d %s\n", st, t); sites[w]->ShowPane(b, sh, d, 0); break; }
        case 7: { CPoint o(Rnd(160) - 80, Rnd(24) - 12); if (Rnd(2)) o = CPoint(o.y, o.x); CRect r; b->GetWindowRect(r); SetCursorPos(r.left + o.x + 5, r.top + o.y + 5); sprintf(t, "move b%d %d,%d", k + 1, o.x, o.y); printf(" %d %s\n", st, t); CBasePane* tg = 0; if (b->IsChangeState(15, &tg) == 0) { CRect q; b->GetWindowRect(q); q.OffsetRect(o); CRect sr; sites[w]->GetWindowRect(sr); sr.InflateRect(2, 2); if (sr.PtInRect(q.CenterPoint())) sites[w]->MovePane(b, 0, o); else strcat(t, " skipped"); } break; }
        case 8: { int cx = 250 + Rnd(8) * 60, cy = 200 + Rnd(5) * 60; sprintf(t, "size %d %d", cx, cy); printf(" %d %s\n", st, t); sites[w]->ResizeDockSite(cx, cy); CRect q; sites[w]->GetClientRect(q); sites[w]->RepositionPanes(q); break; }
        case 9: { auto& l = X(sites[w])->m_lstDockBarRows; if (l.GetCount() > 1) { int a = Rnd(l.GetCount()), c = Rnd(l.GetCount()); sprintf(t, "swap %d %d", a, c); printf(" %d %s\n", st, t); sites[w]->SwapRows((CDockingPanesRow*)l.GetAt(l.FindIndex(a)), (CDockingPanesRow*)l.GetAt(l.FindIndex(c))); } break; }
        case 10: { int o = Rnd(n); if (at[o] < 0) { sprintf(t, "replace b%d by b%d", k + 1, o + 1); printf(" %d %s\n", st, t); bars[o]->PrepareToDock(sites[w], DM_RECT); if (auto* rr = (CDockingPanesRow*)X(b)->m_pDockBarRow; sites[w]->ReplacePane(b, bars[o])) { if (rr) rr->ReplacePane(b, bars[o]); X(bars[o])->m_pDockBarRow = X(b)->m_pDockBarRow; X(bars[o])->m_pParentDockBar = X(b)->m_pParentDockBar; at[o] = w; at[k] = -1; b->ShowWindow(SW_HIDE); b->SetParent(f); X(b)->m_pDockBarRow = 0; X(b)->m_pParentDockBar = 0; } } break; }
        case 11: { int o = Rnd(n); if (at[o] < 0 && o != k) { sprintf(t, "b%d left of b%d", o + 1, k + 1); printf(" %d %s\n", st, t); if (sites[w]->DockPaneLeftOf(bars[o], b)) at[o] = w; } break; }
        case 12: { b->m_cx = 30 + Rnd(10) * 25; sprintf(t, "cx b%d %d", k + 1, b->m_cx); printf(" %d %s\n", st, t); auto* row = (CDockingPanesRow*)X(b)->m_pDockBarRow; if (!row) break; CRect q; b->GetWindowRect(q); CSize z = b->CalcFixedLayout(0, sites[w]->IsHorizontal()); b->CPane::SetWindowPos(0, 0, 0, z.cx, z.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE, 0); row->ArrangePanes(b); break; }
        case 13: { auto* row = (CDockingPanesRow*)X(b)->m_pDockBarRow; if (!row) break; int o = Rnd(20) - 6; sprintf(t, "resize row of b%d %d", k + 1, o); printf(" %d %s\n", st, t); printf("  %d\n", sites[w]->OnResizeRow(row, o)); break; }
        case 14: { auto* row = (CDockingPanesRow*)X(b)->m_pDockBarRow; if (!row) break; int e = Rnd(4) * 30; DWORD a = Rnd(2) ? (sites[w]->IsHorizontal() ? CBRS_ALIGN_LEFT : CBRS_ALIGN_TOP) : (sites[w]->IsHorizontal() ? CBRS_ALIGN_RIGHT : CBRS_ALIGN_BOTTOM); sprintf(t, "extra b%d %d %x", k + 1, e, a); printf(" %d %s\n", st, t); row->SetExtra(e, (AFX_ROW_ALIGNMENT)Rnd(2)); row->ArrangePanes(b); break; }
        }
        printf(" %d %s\n", st, t); for (auto* s : sites) Dump(s, "site");
    }
    for (auto* b : bars) { b->ShowWindow(SW_HIDE); b->SetParent(nullptr); }
    f->ShowWindow(SW_HIDE); 
}
int main(int argc, char** argv) { Start(); for (int i = SEED0; i < SEED0 + COUNT; ++i) Seed(i); DONE; }
