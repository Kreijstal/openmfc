#include "p5.h"
#include <afxvisualmanagerofficexp.h>
struct VM : CMFCVisualManager { DECLARE_DYNCREATE(VM)
  void OnFillBarBackground(CDC* d, CBasePane* p, CRect a, CRect b, BOOL nc) override { if (p && p->IsKindOf(RUNTIME_CLASS(CMFCOutlookBar))) P(" fill %s %s %s nc%d\n", p->GetRuntimeClass()->m_lpszClassName, R(a).c_str(), R(b).c_str(), nc); CMFCVisualManager::OnFillBarBackground(d, p, a, b, nc); } };
IMPLEMENT_DYNCREATE(VM, CMFCVisualManager)
struct Pn : CDockablePane { void PostNcDestroy() override {} };
static void Tab(Bar* b) { DumpTabs(b->m_pTabWnd); Pages(b); }
int main() {
    Start();
    { Bar* b = Make(0); auto* t = (CMFCOutlookBarTabCtrl*)b->m_pTabWnd; P("empty\n"); TR(P("=%d\n", b->RemoveCustomPage(0, t)));
      b->CreateCustomPage(L"a"); b->CreateCustomPage(L"b"); b->SetMode2003(TRUE); P("2003 with pages\n"); TR(P("=%d\n", b->RemoveCustomPage(0, t))); P(" new %d\n", b->CreateCustomPage(L"c") != 0); b->SetMode2003(FALSE); Tab(b);
      Bar* c = Make(0, 901); c->CreateCustomPage(L"x"); c->CreateCustomPage(L"y"); auto* u = (CMFCOutlookBarTabCtrl*)c->m_pTabWnd; P("other\n"); TR(P("=%d\n", b->RemoveCustomPage(0, u))); Tab(b); Tab(c); Kill(c); P("free %x\n", b->FindAvailablePageID());
      CMFCOutlookBarTabCtrl* st = new CMFCOutlookBarTabCtrl; st->Create(CRect(0, 0, 100, 200), fr, 8); auto* pg = (CMFCOutlookBarPane*)b->m_lstCustomPages.GetHead(); P("standalone\n"); st->AddTab(pg, L"moved", UINT(-1), TRUE); P(" n %d dw %d\n", st->GetTabsNum(), st->IsAutoDestroyWindow()); P("=%d\n", b->RemoveCustomPage(0, st)); P(" n %d dw %d\n", st->GetTabsNum(), st->IsAutoDestroyWindow()); Pages(b); st->DestroyWindow(); delete st;
      P("free %x\n", b->FindAvailablePageID()); Kill(b); P("free %x\n", b->FindAvailablePageID()); }
    { Bar* b = Make(0); int n = 0; for (int i = 0; i < 105; ++i) if (b->CreateCustomPage(L"p", FALSE)) ++n; P("many %d free %x\n", n, b->FindAvailablePageID()); b->RemoveCustomPage(3, (CMFCOutlookBarTabCtrl*)b->m_pTabWnd); P("free %x\n", b->FindAvailablePageID()); for (int i = 0; i < 99; ++i) b->RemoveCustomPage(0, (CMFCOutlookBarTabCtrl*)b->m_pTabWnd); P("free %x n %d l %d\n", b->FindAvailablePageID(), b->m_pTabWnd->GetTabsNum(), (int)b->m_lstCustomPages.GetCount()); Kill(b); }
    { Bar* b = Make(0); b->CreateCustomPage(L"a"); CMFCOutlookBarPane* pg = b->CreateCustomPage(L"b"); b->m_pTabWnd->RemoveTab(1); P("removed by program\n"); Tab(b); P(" %d free %x\n", b->RemoveCustomPage(1, (CMFCOutlookBarTabCtrl*)b->m_pTabWnd), b->FindAvailablePageID()); Tab(b); Kill(b); }
    { CMFCOutlookBar x; P("remove without window\n"); }
    for (int m = 0; m < 2; ++m) { int cb = 0; P("---- accept/float mode %d cbs %x\n", m, cb); Bar* b = Make(m); b->SetControlBarStyle(cb); Pn d; d.Create(L"dock", fr, CRect(0, 0, 100, 100), TRUE, 950, WS_CHILD | WS_VISIBLE | CBRS_LEFT); Pn* e = new Pn; e->Create(L"outl", fr, CRect(0, 0, 100, 100), TRUE, 951, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI, AFX_CBRS_OUTLOOK_TABS); CMFCToolBar tb; tb.Create(fr); CMFCOutlookBarPane op; op.Create(fr); Bar* b2 = Make(m, 902); CMFCOutlookBarPaneAdapter ad;
      ad.Create(L"ad", fr, CRect(0, 0, 100, 100), TRUE, 952, WS_CHILD | WS_VISIBLE | CBRS_LEFT);
      struct { const wchar_t* n; CBasePane* p; } a[] = {{L"dockable", &d}, {L"outlook", e}, {L"toolbar", &tb}, {L"page", &op}, {L"bar", b2}, {L"self", b}, {L"adapter", &ad}, {L"tabbed", new CTabbedPane}};
      for (auto& x : a) { P(" %S\n", x.n); trace = true; int r = b->CanAcceptPane(x.p); trace = false; P("  accept %d (base %d, docked %d) bar on pane %d\n", r, b->CDockablePane::CanAcceptPane(x.p), x.p->m_hWnd ? x.p->IsDocked() : -1, x.p->CanAcceptPane(b)); }
      b->SetControlBarStyle(0xf); for (auto& x : a) P(" %S %d", x.n, b->CanAcceptPane(x.p)); P("\n"); e->SetControlBarStyle(0x4f); d.SetControlBarStyle(0x4f); for (auto& x : a) P(" %S %d", x.n, b->CanAcceptPane(x.p)); P("\n");
      Kill(b2); d.DestroyWindow(); e->DestroyWindow(); tb.DestroyWindow(); op.DestroyWindow(); ad.CWnd::DestroyWindow(); Kill(b); }
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM));
    { Bar* b = Make(0); b->CreateCustomPage(L"a"); P("paint\n"); b->Invalidate(); TR(b->UpdateWindow()); CRect small1(1, 1, 5, 5); b->InvalidateRect(small1); TR(b->UpdateWindow()); b->ModifyStyle(WS_CLIPCHILDREN, 0); b->Invalidate(); TR(b->UpdateWindow());
      CFont ft; ft.CreatePointFont(90, L"Arial"); P("font\n"); b->UpdateWindow(); TH(b->SetButtonsFont(&ft, FALSE)); P(" %d dirty %d\n", b->GetButtonsFont() == &ft, b->GetUpdateRect(0)); TH(b->SetButtonsFont(&ft)); P(" %d dirty %d\n", b->GetButtonsFont() == &ft, b->GetUpdateRect(0)); b->ValidateRect(0); TH(b->SetButtonsFont(nullptr)); P(" %d\n", b->GetButtonsFont() == 0); Kill(b); Bar q; TR(q.SetButtonsFont(&ft)); P(" %d\n", q.GetButtonsFont() == &ft); }
    P("set mode after create\n"); { Bar* b = Make(0); b->SetMode2003(TRUE); P("%d\n", b->IsMode2003()); Tab(b); b->SetMode2003(5); P("%d\n", b->IsMode2003()); b->SetMode2003(FALSE); b->SetMode2003(); P("%d\n", b->IsMode2003()); b->SetMode2003(FALSE); b->CreateCustomPage(L"a"); b->SetMode2003(TRUE); P("%d\n", b->IsMode2003()); Tab(b); b->RemoveCustomPage(0, (CMFCOutlookBarTabCtrl*)b->m_pTabWnd); b->SetMode2003(TRUE); P("%d\n", b->IsMode2003()); Kill(b); }
    DONE;
}
