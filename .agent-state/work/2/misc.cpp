#include "tabs.h"
static CArray<int, int>& Arr(std::initializer_list<int> l) { static CArray<int, int> a; a.RemoveAll(); for (int i : l) a.Add(i); return a; }
static void St(P& t) { printf(" act%d off%d first%d hsw%d idx[", t.m_iActiveTab, t.m_nTabsHorzOffset, t.m_nFirstVisibleTab, t.m_nHorzScrollWidth); for (int i = 0; i < t.m_arTabIndices.GetSize(); ++i) printf(" %d", t.m_arTabIndices[i]); printf(" ] "); for (int i = 0; i < t.GetTabsNum(); ++i) { CString s; t.GetTabLabel(i, s); CRect r; t.GetTabRect(i, r); printf(" %ls@%ld", (LPCWSTR)s, r.left); } CMFCTabButton* b[] = {&t.m_btnScrollLeft, &t.m_btnScrollRight, &t.m_btnScrollFirst, &t.m_btnScrollLast}; printf(" e"); for (auto* x : b) printf("%d", x->m_hWnd ? x->IsWindowEnabled() : 9); puts(""); }
struct Foc : CStatic { DECLARE_MESSAGE_MAP() void OnSetFocus(CWnd* w) { printf(" pagefocus"); CStatic::OnSetFocus(w); } }; BEGIN_MESSAGE_MAP(Foc, CStatic) ON_WM_SETFOCUS() END_MESSAGE_MAP()
#define TRY(x) try { x; } catch (CException* e) { printf(" threw %s", e->GetRuntimeClass()->m_lpszClassName); }
int main() {
    Start(); auto* f = MakeParent();
    const wchar_t* names[] = {L"One", L"A longer label", L"X", L"Fo&ur", L"Number five", L"6", L"Seventh tab", L"Eight"};
    for (int style : {0, 4}) for (int mdi = 0; mdi < 2; ++mdi) { puts("order"); P& t = *new P; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 250, 150), f, 1); for (int i = 0; i < 4; ++i) t.AddTab(NewPage(t, 10 + i), names[i]); t.m_bIsMDITab = mdi; t.SetActiveTab(1); int r = -9;
        TRY(r = t.SetTabsOrder(Arr({2, 0, 1, 3}))); printf("r%d", r); St(t); TRY(t.MoveTab(0, 2)); St(t); TRY(t.MoveTab(3, -1)); St(t); TRY(t.SwapTabs(0, 1)); St(t); TRY(r = t.SetTabsOrder(Arr({2, 0, 1}))); printf("r%d", r); St(t); 
        t.InsertTab(NewPage(t, 30), L"new", 1, -1, TRUE); St(t); t.RemoveTab(0); St(t); t.DestroyWindow(); }
    for (int style : {1, 2, 3, 4, 5, 7}) { printf("scroll style%d\n", style); P& t = *new P; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 250, 150), f, 1); for (int i = 0; i < 8; ++i) t.AddTab(NewPage(t, 10 + i), names[i]); St(t);
        CMFCTabButton* b[] = {&t.m_btnScrollLeft, &t.m_btnScrollRight, &t.m_btnScrollFirst, &t.m_btnScrollLast}; const char* n[] = {"left", "right", "first", "last"};
        for (int k : {1, 1, 1, 0, 0, 1, 3, 1, 0, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0}) if (b[k]->m_hWnd) { LRESULT r = ::SendMessage(t.m_hWnd, WM_COMMAND, MAKEWPARAM(0, 0), (LPARAM)b[k]->m_hWnd); printf("%s r%d", n[k], (int)r); St(t); }
        t.SetWindowPos(0, 0, 0, 400, 150, SWP_NOZORDER); St(t); t.EnableTabDocumentsMenu(); St(t); t.SetActiveTab(6); St(t); t.EnableTabDocumentsMenu(FALSE); St(t); t.DestroyWindow(); }
    for (int style : {0, 1}) { printf("focus/drag style%d\n", style); P& t = *new P; t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 250, 150), f, 1, CMFCBaseTabCtrl::LOCATION_TOP); t.SetFocus(); printf("focus self%d\n", ::GetFocus() == t.m_hWnd);
        for (int i = 0; i < 4; ++i) { auto* w = new Foc; w->Create(names[i], WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &t, 10 + i); t.AddTab(w, names[i], -1, i != 2); } t.SetFocus(); printf(" focus page%d\n", ::GetFocus() == t.GetTabWnd(0)->m_hWnd); t.ShowTab(2, FALSE);
        quiet = false; COleDataObject o; for (int i = 0; i < 4; ++i) { CRect r; t.GetTabRect(i, r); printf("over %d", i); DROPEFFECT e = t.OnDragOver(&o, MK_LBUTTON, r.CenterPoint()); printf(" -> %lu", e); e = t.OnDragEnter(&o, 0, r.CenterPoint()); printf(" enter %lu act%d\n", e, t.m_iActiveTab); } printf("outside %lu\n", t.OnDragOver(&o, 0, CPoint(100, 100))); quiet = true;
        t.SetFocus(); CWnd* w = t.GetTabWnd(t.GetActiveTab()); printf(" focus page%d; ", w && ::GetFocus() == w->m_hWnd);
        for (long start = -1; start < 6; ++start) for (int dir = 0; dir < 11; ++dir) { VARIANT v{}, e{}; v.vt = VT_I4; v.lVal = start; e.vt = VT_EMPTY; e.lVal = 77; HRESULT h = t.accNavigate(dir, v, &e); printf("%ld/%d:%x,%d,%ld ", start, dir, h, e.vt, e.lVal); } puts(""); VARIANT v{}, e{}; v.vt = VT_EMPTY; e.lVal = 77; HRESULT h = t.accNavigate(5, v, &e); printf("empty %x %d %ld; ", h, e.vt, e.lVal); v.vt = VT_I2; v.lVal = 1; h = t.accNavigate(5, v, &e); printf("i2 %x %d %ld\n", h, e.vt, e.lVal);
        t.DestroyWindow(); }
    End();
}
