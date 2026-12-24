#include "spy.h"
#include <functional>
#include <vector>
#include <afxvisualmanageroffice2003.h>
PROBE_APP
SpyFrame* f;
void End(SpyPopup* p) { g_quiet = true; if (p->m_hWnd) p->SendMessage(WM_CLOSE); Pump(10); g_quiet = false; }
void Hits(SpyPopup* p) { CRect w; p->GetWindowRect(w); std::string s; char b[60]; int last = -9; CRect r = p->m_rectResize; p->ClientToScreen(r); for (int y : {r.top - 1, r.top, r.top + 4, r.bottom - 1, r.bottom, r.bottom + 1}) { last = -9; sprintf(b, " y%+d:", y - r.top); s += b; for (int x = w.left - 1; x <= w.right; ++x) { int h = p->SendMessage(WM_NCHITTEST, 0, MAKELPARAM(x, y)); if (h != last) { sprintf(b, " %d=%d", x - w.left, h); s += b; last = h; } } } Log("hits%s", s.c_str()); }
struct Move { CPoint from; std::vector<CPoint> d; bool esc; HWND w; };
void Raw(DWORD fl) { INPUT in{}; in.type = INPUT_MOUSE; in.mi.dwFlags = fl; ::SendInput(1, &in, sizeof in); }
DWORD WINAPI Mover(void* v) { auto* m = (Move*)v; SetCursorPos(m->from.x, m->from.y); Sleep(60); Raw(MOUSEEVENTF_LEFTDOWN); Sleep(80); for (auto o : m->d) { SetCursorPos(m->from.x + o.x, m->from.y + o.y); Sleep(80); PostMessage(m->w, WM_APP + 1, o.x, o.y); Sleep(30); } if (m->esc) { INPUT in[2]{}; in[0].type = in[1].type = INPUT_KEYBOARD; in[0].ki.wVk = in[1].ki.wVk = VK_ESCAPE; in[1].ki.dwFlags = KEYEVENTF_KEYUP; ::SendInput(2, in, sizeof *in); Sleep(80); } Raw(MOUSEEVENTF_LEFTUP); Sleep(80); PostMessage(f->m_hWnd, WM_APP + 2, 0, 0); return 0; }
struct RP : SpyPopup { RP() : SpyPopup("p") {} LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_APP + 1) { char b[60]; sprintf(b, "at %d,%d", (int)w, (int)l); Geo(b, *this); Log("   tracking %d bar %d was %d has %d capture %d", m_bResizeTracking, SpyBar::of(*GetMenuBar()).m_bResizeTracking, m_bWasResized, m_bHasBeenResized, ::GetCapture() == m_hWnd); return 0; } if (m >= WM_NCMOUSEMOVE && m <= WM_NCMBUTTONDBLCLK && m != WM_NCMOUSEMOVE || m == WM_CAPTURECHANGED || m == WM_SYSCOMMAND || m == WM_ENTERSIZEMOVE || m == WM_EXITSIZEMOVE || m == WM_LBUTTONUP) Log("%04x %x", m, (int)w); return SpyPopup::WindowProc(m, w, l); } };
SpyPopup* New(int x = 100, int y = 100, std::function<void(SpyPopup&)> pre = {}, HMENU m = SampleMenu(1)) { g_quiet = true; auto* p = new RP; if (pre) pre(*p); p->Create(f, x, y, m); Pump(30); g_quiet = false; return p; }
void Drag(SpyPopup* p, CPoint from, std::initializer_list<CPoint> d, bool esc = false) { Move m{from, d, esc, p->m_hWnd}; HWND w = p->m_hWnd; HANDLE t = CreateThread(0, 0, Mover, &m, 0, 0); while (WaitForSingleObject(t, 0) != WAIT_OBJECT_0) Pump(20); Pump(30); if (!IsWindow(w)) { Log("closed"); return; } Geo("released", *p); Log("tracking %d was %d hasbeen %d active %d", p->m_bResizeTracking, p->m_bWasResized, p->HasBeenResized(), CMFCPopupMenu::GetActiveMenu() == p); }
struct Vm2003 : SpyManagerT<CMFCVisualManagerOffice2003> { DECLARE_DYNCREATE(Vm2003) }; IMPLEMENT_DYNCREATE(Vm2003, CMFCVisualManagerOffice2003)
void Run() {
    f = NewFrame(); ::SetCursorPos(900, 700); CMFCVisualManager* vm; (void)vm; SpyManagerT<CMFCVisualManagerOffice2003>::on = false;
    auto one = [](const char* n, SpyPopup* p) { Section(n); g_messages = true; g_quiet = false; };
    auto* p = New(); one("trigger", p); p->TriggerResize(); one("pump", p); Pump(20); one("post", p); p->PostCommand(101); Pump(20); one("updateshadow", p); p->UpdateShadow(); one("updateshadow rect", p); p->UpdateShadow(CRect(0, 0, 10, 10)); p->UpdateShadow(CRect(0, 0, 200, 200)); p->UpdateShadow(CRect(230, 100, 500, 200)); one("all", p); CMFCPopupMenu::UpdateAllShadows(); one("all rect", p); CMFCPopupMenu::UpdateAllShadows(CRect(0, 0, 500, 500)); one("showall", p); p->ShowAllCommands(); one("quick", p); p->SetQuickMode(); Pump(20); Log("quick %d", p->IsQuickCustomize()); End(p);
    g_messages = false; 
    for (int k = 0; k < 6; ++k) { if (k == 4) CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Vm2003)); bool top = k & 1, both = k >= 2; char b[60]; sprintf(b, "press only top %d both %d vm %d", top, both, k >= 4); auto* p = New(100, top ? 1000 : 100, [&](SpyPopup& q) { if (both) q.EnableResize(CSize(60, 50)); else q.EnableVertResize(50); }, k == 3 ? LongMenu(60) : SampleMenu(1)); Section(b); Geo("start", *p); CRect r = p->m_rectResize; p->ClientToScreen(r); Drag(p, CPoint(r.right - 4, r.CenterPoint().y), {}); End(p);
      p = New(100, top ? 1000 : 100, [&](SpyPopup& q) { if (both) q.EnableResize(CSize(60, 50)); else q.EnableVertResize(50); }, k == 3 ? LongMenu(60) : SampleMenu(1)); g_quiet = true; Drag(p, CPoint(r.right - 6, r.top + 1), {CPoint(1, 1)}); g_quiet = false; Geo("moved 1,1 from top+1", *p); End(p); }
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
    Section("no shadow"); CMFCMenuBar::EnableMenuShadows(FALSE); p = New(100, 1000, [&](SpyPopup& q) { q.EnableResize(CSize(60, 50)); }); Geo("start", *p); { CRect r = p->m_rectResize; p->ClientToScreen(r); Drag(p, CPoint(r.right - 4, r.CenterPoint().y), {CPoint(0, -10)}); } End(p);
}
PROBE_MAIN()
