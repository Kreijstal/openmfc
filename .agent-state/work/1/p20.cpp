#include "dock.h"
App app;
struct F : CFrameWndEx { BOOL OnCommand(WPARAM w, LPARAM l) override { printf("  F cmd %x\n", (int)w); return TRUE; } BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { puts("  F notify"); return TRUE; } };
struct P : Bar { BOOL OnCommand(WPARAM w, LPARAM l) override { printf("  P cmd %x\n", (int)w); return CPane::OnCommand(w, l); } BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { puts("  P notify"); return CPane::OnNotify(w, l, r); } };
struct S : CDockSite { BOOL OnCommand(WPARAM w, LPARAM l) override { printf("  S cmd %x\n", (int)w); return CDockSite::OnCommand(w, l); } BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { puts("  S notify"); return CDockSite::OnNotify(w, l, r); } };
struct O : CWnd { BOOL OnCommand(WPARAM w, LPARAM l) override { printf("  O cmd %x\n", (int)w); return TRUE; } };
int main() { Start(); auto* f = new F; g_frame = f; f->Create(NULL, L"t", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 400)); auto* s = new S; s->Create(CBRS_ALIGN_TOP | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), f, 0, 0); P p; p.Make(f, 9, 50, 20); O o; o.CreateEx(0, L"Static", L"", WS_POPUP, CRect(0, 0, 5, 5), 0, 0);
 auto T = [&](const char* t) { printf("%s: owner f %d s %d p %d own-set %d\n", t, p.GetOwner() == f, p.GetOwner() == (CWnd*)s, s->GetOwner() == f, p.m_hWndOwner != 0); for (CWnd* w : {(CWnd*)&p, (CWnd*)s}) { NMHDR n{w->m_hWnd, 5, 7}; puts(" to"); w->SendMessage(WM_COMMAND, 77, 0); w->SendMessage(WM_COMMAND, 78, (LPARAM)w->m_hWnd); w->SendMessage(WM_NOTIFY, 5, (LPARAM)&n); } };
 T("free"); p.DockPane(s, 0, DM_STANDARD); T("docked"); s->SetOwner(&o); p.SetOwner(&o); T("owner"); p.SetOwner(0); p.UndockPane(FALSE); T("undocked"); DONE; }
