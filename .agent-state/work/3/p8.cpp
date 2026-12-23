#include "p5.h"
static const char* Cls(CWnd* w) { return w ? w->GetRuntimeClass()->m_lpszClassName : "-"; }
static std::string Chain(CWnd* w) { std::string s; for (HWND h = w->m_hWnd; h; h = ::GetAncestor(h, GA_PARENT)) { if (h == ::GetDesktopWindow()) break; CWnd* p = CWnd::FromHandlePermanent(h); s += std::string(p ? Cls(p) : "?") + "<"; } return s; }
static void Raw2(std::vector<DWORD> v, UINT extra = 0) { Raw(v.data(), v.size() * 4 - extra); }
static void Str(std::vector<BYTE>& v, const wchar_t* s) { BYTE h[] = {0xff, 0xfe, 0xff, (BYTE)wcslen(s)}; v.insert(v.end(), h, h + 4); v.insert(v.end(), (BYTE*)s, (BYTE*)s + wcslen(s) * 2); }
static void Int(std::vector<BYTE>& v, DWORD d) { v.insert(v.end(), (BYTE*)&d, (BYTE*)&d + 4); }
int main() {
    Start(); { Bar q; q.SetMode2003(5); P("mode %d\n", q.IsMode2003()); q.SetMode2003(0); q.SetMode2003(); P("mode %d\n", q.IsMode2003()); CRect a(1,2,3,4), b(5,6,7,8); P("no window\n"); }
    P("load data\n");
    { struct L { const char* n; std::vector<BYTE> d; }; std::vector<L> ls; std::vector<BYTE> v; auto add = [&](const char* n) { ls.push_back({n, v}); v.clear(); };
      Int(v, 0); add("zero only"); Int(v, 0); Int(v, 3); add("no pages"); Int(v, 0); Int(v, -7); add("negative buttons");
      Int(v, 1); Int(v, 0xf010); Str(v, L"P10"); Int(v, 2); add("one page"); Int(v, 2); Int(v, 0xf020); Str(v, L"same"); Int(v, 0xf020); Str(v, L"same2"); Int(v, 4); add("twice"); Int(v, 3); Int(v, 0xf030); Str(v, L"A"); add("too few");
      Int(v, -1); Int(v, 0xf031); Str(v, L"A"); add("negative count"); v.push_back(1); add("short"); Int(v, 1); Int(v, 0xf032); Str(v, L"B"); add("no buttons"); Int(v, 1); Int(v, 0xf033); add("no name"); Int(v, 1); Int(v, 0xf063); Str(v, L"last"); Int(v, 1); Int(v, 9); add("last and rest");
      for (auto& l : ls) for (int m = 0; m < 2; ++m) { P("---- %s mode %d\n", l.n, m); Raw(l.d.data(), l.d.size()); Bar* b = Make(m); CButton w; w.Create(L"W", WS_CHILD, CRect(0,0,10,10), b->m_pTabWnd, 300); ((Tabs*)b->m_pTabWnd)->AddControl(&w, L"W", 0, 1); b->m_pTabWnd->UpdateWindow(); TR(P("=%d\n", b->LoadState(nullptr, -1, (UINT)-1))); DumpTabs(b->m_pTabWnd); Pages(b); P("free %x\n", b->FindAvailablePageID()); Kill(b); }
      for (UINT p = 0xf000; p < 0xf064; ++p) {} }
    P("tab area\n"); ClearReg();
    for (int m = 0; m < 2; ++m) { P("---- mode %d\n", m); Bar* b = Make(m); CButton w[3]; for (int i = 0; i < 3; ++i) { w[i].Create(L"W", WS_CHILD, CRect(0,0,10,10), b->m_pTabWnd, 300 + i); ((Tabs*)b->m_pTabWnd)->AddControl(&w[i], L"W", 0, 1); } b->m_pTabWnd->SetActiveTab(1);
      auto* old = b->m_pTabWnd; CRect p, q; TR(b->GetTabArea(p, q)); b->ScreenToClient(p); b->ScreenToClient(q); P(" %s %s\n", R(p).c_str(), R(q).c_str()); b->m_pTabWnd = nullptr; p = q = CRect(1, 2, 3, 4); P(" null: "); b->GetTabArea(p, q); P("%s %s\n", R(p).c_str(), R(q).c_str()); b->m_pTabWnd = old;
      CRect br; b->GetWindowRect(br);
      for (int grip : {0, 1}) for (int cb : {4, 0xf}) { b->SetControlBarStyle(cb); b->EnableGripper(grip); for (int s : {0, 5, 20, 100, -7}) { P(" grip %d cbs %x sens %d:", grip, cb, s); for (int x : {-3, 50, 196, 200}) { int last = -99; P(" x%d", x); for (int y = -40; y < 640; ++y) { int r = b->GetDockingStatus(CPoint(br.left + x, br.top + y), s); if (r != last) P("[%d:%d]", y, r); last = r; } } P("\n"); } }
      for (int cb : {4, 0xf}) { b->SetControlBarStyle(cb); for (CPoint q : {CPoint(100, 200), CPoint(100, 10), CPoint(100, 450), CPoint(-3, 100), CPoint(-100, 100)}) { P(" hits cb%x %d,%d:", cb, (int)q.x, (int)q.y); for (int h = -3; h < 25; ++h) { b->forceHit = h; P(" %d", b->GetDockingStatus(br.TopLeft() + q, 5)); } P("\n"); } } b->forceHit = -99;
      b->EnableGripper(0); b->SetControlBarStyle(4);
      TR(P("%d\n", b->GetDockingStatus(br.CenterPoint(), 5))); TR(P("%d\n", b->GetDockingStatus(br.TopLeft() + CPoint(100, 5), 5))); TR(P("%d\n", b->GetDockingStatus(br.TopLeft() - CPoint(100, 5), 5)));
      Kill(b); }
    DONE;
}
