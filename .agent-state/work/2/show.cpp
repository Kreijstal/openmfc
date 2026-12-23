#include "tabs.h"
static void St(P& t) { printf(" act%d last%d [", t.m_iActiveTab, t.m_iLastActiveTab); for (int i = 0; i < t.GetTabsNum(); ++i) { CWnd* w = t.GetTabWnd(i); printf(" %d%s%s", i, t.IsTabVisible(i) ? "" : "-", w && w->m_hWnd && (w->GetStyle() & WS_VISIBLE) ? "*" : ""); } puts(" ]"); }
struct Q : P { int n = 0; BOOL SetActiveTab(int i) override { printf(" SA%d", i); return P::SetActiveTab(i); } void FireChangeActiveTab(int i) override { printf(" FC%d", i); P::FireChangeActiveTab(i); } void AdjustTabs() override { printf(" T"); P::AdjustTabs(); } void OnChangeTabs() override { printf(" OC"); } void RecalcLayout() override { printf(" RL"); P::RecalcLayout(); } void InsertTab(CWnd* w, LPCTSTR s, int a, UINT i, BOOL d) override { printf(" IT%d,%d", a, d); CMFCTabCtrl::InsertTab(w, s, a, i, d); } };
int main() {
    Start(); auto* f = MakeParent(); srand(5);
    for (int style : {0, 7}) for (int lastActive = 0; lastActive < 2; ++lastActive) for (int lastVis = 0; lastVis < 2; ++lastVis) {
        Q t; printf("== style%d lastactive%d lastvisible%d\n", style, lastActive, lastVis); t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 200, 150), f, 1); t.EnableActivateLastActive(lastActive); t.m_bActivateLastVisibleTab = lastVis; t.AutoDestroyWindow(lastVis); if (&t == 0) return 0;
        printf("hl%d\n", t.m_bHighLightTabs);
        for (int i = 0; i < 5; ++i) t.AddTab(NewPage(t, 10 + i), CString((char)('A' + i))); St(t);
        for (int k = 0; k < 110; ++k) { int n = t.GetTabsNum(), i = rand() % (n + 1), a = rand() % (n + 1);
            try { switch (n < 3 ? 6 : rand() % 7) {
                case 0: printf("SetActive %d:", i); t.SetActiveTab(i); break;
                case 1: { BOOL s = rand() % 2, c = rand() % 4 != 0, d = rand() % 2; printf("Show %d %d %d %d:", i, s, c, d); t.ShowTab(i, s, c, d); break; }
                case 2: if (n > 3) { BOOL r = rand() % 4 != 0; CWnd* w = t.GetTabWnd(i); printf("Remove %d %d:", i, r); BOOL ok = t.RemoveTab(i, r); if (w) printf(" ret%d win%d par%d", ok, ::IsWindow(w->m_hWnd), w->m_hWnd && ::GetParent(w->m_hWnd) == t.m_hWnd); } break;
                case 3: if (a == n) a = -1; printf("Move %d %d:", i, a); t.MoveTab(i, a); break;
                case 4: if (i == n || a == n) continue; printf("Swap %d %d:", i, a); t.SwapTabs(i, a); break;
                case 5: { int v = -7; CWnd* w = t.GetFirstVisibleTab(i - 1, v); printf("FirstVis %d -> %d %d;", i - 1, v, w && w == t.GetTabWnd(v)); v = -7; w = t.GetLastVisibleTab(v); printf(" last %d", v); break; }
                default: printf("Insert %d:", a); t.InsertTab(NewPage(t, 40 + k), L"N", a, -1, k % 2);
            } } catch (CException* e) { printf(" threw"); }
            St(t); }
        puts("done"); t.DestroyWindow();
    }
    End();
}
