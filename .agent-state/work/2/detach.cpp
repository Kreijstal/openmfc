#include "tabs.h"
#define T(x) try { x; } catch (CException* e) { printf(" threw(%s) ", e->GetRuntimeClass()->m_lpszClassName); }
int main() { Start(); auto* f = MakeParent(); f->ShowWindow(SW_HIDE);
  P& t = *new P; t.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 200, 150), f, 1); CWnd* a = NewPage(t, 10); t.AddTab(a, L"A"); CWnd* b = NewPage(t, 11); t.AddTab(b, L"B", -1, FALSE);
  CDockablePane* p = new CDockablePane; p->CWnd::Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &t, 20); t.AddTab(p, L"P"); puts("p"); CDockablePane* q = new CDockablePane; q->CWnd::Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &t, 21); t.AddTab(q, L"Q", -1, FALSE);
  puts("made");  for (int i = 0; i < 4; ++i) T(printf(" %d", t.IsTabDetachable(i))); for (int i = 0; i < 4; ++i) T(printf(" e%d", t.EnableTabDetach(i, TRUE))); for (int i = 0; i < 4; ++i) T(printf(" %d", t.IsTabDetachable(i))); puts("");
  t.AutoDestroyWindow(FALSE); t.RemoveTab(0); printf("vis%d parent%d\n", (a->GetStyle() & WS_VISIBLE) != 0, a->GetParent() == &t); t.RemoveTab(1); printf("pane vis%d parent%d\n", (p->GetStyle() & WS_VISIBLE) != 0, p->GetParent() == &t);
  quiet = false; t.RemoveTab(0); printf("n%d act%d vis%d\n", t.m_iTabsNum, t.m_iActiveTab, (b->GetStyle() & WS_VISIBLE) != 0); t.RemoveTab(0); printf("n%d act%d\n", t.m_iTabsNum, t.m_iActiveTab);
  t.AddTab(a, L"A"); t.AddTab(b, L"B"); printf("act%d a%d b%d\n", t.m_iActiveTab, (a->GetStyle() & WS_VISIBLE) != 0, (b->GetStyle() & WS_VISIBLE) != 0); t.ShowTab(0, FALSE); t.RemoveTab(1); printf("hidden left n%d act%d\n", t.m_iTabsNum, t.m_iActiveTab); t.RemoveAllTabs(); printf("a win%d vis%d act%d\n", ::IsWindow(a->m_hWnd), (a->GetStyle() & WS_VISIBLE) != 0, t.m_iActiveTab);
  T(t.AddTab(nullptr, L"none")); T(t.AddTab(a, (LPCTSTR)nullptr)); T(t.AddTab(a, L"dup")); T(t.InsertTab(b, L"", 1, 3, TRUE)); for (int i = 0; i < t.GetTabsNum(); ++i) { CString s = L"?"; t.GetTabLabel(i, s); printf(" [%ls %d]", (LPCWSTR)s, t.GetTabWnd(i) == a); } puts("");
  End(); }
