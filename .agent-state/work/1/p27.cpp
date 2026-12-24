#include "dock.h"
App app;
struct M : CDockSite { using CDockSite::OnContextMenu; using CDockSite::CalcWindowRect; };
int main() { Start(); auto* f = MakeFrame(); int id = 1;
  for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_RIGHT}) { auto* s = new LogSite; g_names[s] = "s"; s->Create(al | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), f, 0, 0); s->ResizeDockSite(600, 400);
    for (DWORD bs : {(DWORD)0, (DWORD)CBRS_ALIGN_TOP, (DWORD)CBRS_ALIGN_LEFT, (DWORD)CBRS_ALIGN_ANY, (DWORD)CBRS_FLOAT_MULTI}) { Bar b; b.Make(f, id++, 50, 20); b.EnableDocking(bs); printf("%x %x accept %d\n", al, bs, s->CanAcceptPane(&b)); }
    CBasePane plain; printf("plain %d null", s->CanAcceptPane(&plain)); __try { [&] { printf(" %d\n", s->CanAcceptPane(0)); }(); } __except (1) { puts(" fault"); }
    CDockablePane d; d.Create(L"d", f, CRect(0, 0, 50, 50), TRUE, id++, WS_CHILD | CBRS_LEFT); d.EnableDocking(CBRS_ALIGN_ANY); printf("dockable %d\n", s->CanAcceptPane(&d)); printf("site %d\n", s->CanAcceptPane(s));
    for (UINT a : {0u, 1u, 2u}) { CRect r(3, 4, 50, 60); ((M*)s)->CalcWindowRect(r, a); printf("calc %d %s\n", a, R(r)); }
    for (BOOL vis : {1, 0}) { CRect dock(10, 20, 500, 350); CRect out(1, 2, 3, 4); DO(s->AlignDockSite(dock, out, vis)); printf("align %s %s\n", R(out), R(Local(s, f))); }
    DO(((M*)s)->OnContextMenu(s, CPoint(5, 6))); DO(s->SendMessage(WM_CONTEXTMENU, (WPARAM)s->m_hWnd, MAKELPARAM(-1, -1)));
    printf("id %x drag %d find %d last %d ix %d\n", s->GetDockSiteID(), s->IsDragMode(), s->FindPaneByID(5) != 0, s->IsLastRow(0), s->FindRowIndex(0)); s->DestroyWindow(); }
  DONE; }
