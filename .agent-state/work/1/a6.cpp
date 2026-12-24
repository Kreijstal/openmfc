#include "pc.h"
#define PP(...) puts("## " #__VA_ARGS__); Place(); __VA_ARGS__
#define DEFER(...) puts("[" #__VA_ARGS__ "]"); { HDWP h = ::BeginDeferWindowPos(10); __VA_ARGS__; printf("end %d\n", ::EndDeferWindowPos(h)); }
void App::Main() {
    SETUP
    puts("-- siblings"); PP(x = Full(l, r)); TRY(printf("%d %d %d\n", l->GetAssociatedSiblingPaneIDs(a) == &l->m_lstSavedSiblingBarIDsLeft, l->GetAssociatedSiblingPaneIDs(b) == &l->m_lstSavedSiblingBarIDsRight, l->GetAssociatedSiblingPaneIDs(e) != 0));
    l->m_lstSavedSiblingBarIDsLeft.AddTail(3); TRY(printf("%d %d %d\n", l->GetAssociatedSiblingPaneIDs(a) == &l->m_lstSavedSiblingBarIDsLeft, l->GetAssociatedSiblingPaneIDs(b) == &l->m_lstSavedSiblingBarIDsRight, l->GetAssociatedSiblingPaneIDs(e) != 0));
    { CTabbedPane* t = new CTabbedPane; g_names[t] = "TAB"; t->Create(L"t", g_frame, CRect(10, 400, 200, 500), TRUE, 300, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI); Cont* y = MakeCont("Y", &m, t, b, 0); TRY(printf("%d %d\n", y->GetAssociatedSiblingPaneIDs(t) == &y->m_lstSavedSiblingBarIDsLeft, x->GetAssociatedSiblingPaneIDs(b) != 0)); y->m_pBarLeftTop = b; y->m_pBarRightBottom = t; TRY(printf("%d\n", y->GetAssociatedSiblingPaneIDs(t) == &y->m_lstSavedSiblingBarIDsRight)); }
    puts("-- recent"); Rec(a); a->SetPaneAlignment(CBRS_ALIGN_LEFT); l->StoreRecentDockSiteInfo(a); Rec(a); struct SI : RecI { void go(CPaneContainer* c, CDockablePane* p) { StoreDockInfo(c, p); } }; ((SI&)b->m_recentDockInfo).CRecentDockSiteInfo::StoreDockInfo(l, 0); Rec(b); a->m_nLastPercent = 33; x->CalculateRecentSize(); l->StoreRecentDockSiteInfo(a); Rec(a);
    puts("-- remove right"); PP(x = Full(l, r)); TRY(x->RemovePane(e)); TRY(x->RemovePane(f)); Tree(x); PP(x = Full(l, r)); s2->ShowWindow(SW_HIDE); s->ShowWindow(SW_HIDE); TRY(x->RemovePane(a)); TRY(x->RemovePane(b)); Tree(x);
    puts("-- Move"); PP(x = Full(l, r)); TRY(x->Move(CPoint(100, 120))); Tree(x); PP(x = Full(l, r)); a->ShowWindow(SW_HIDE); TRY(x->Move(CPoint(100, 120))); Tree(x);
    puts("-- MoveWnd"); PP(TRY(x->MoveWnd(a, 7, TRUE))); PP(TRY(x->MoveWnd(a, 7, FALSE))); TRY(x->MoveWnd(0, 7, FALSE)); 
    puts("-- Resize"); CRect rc(50, 60, 500, 400); g_frame->ClientToScreen(rc);
    PP(x = Full(l, r)); DEFER(x->Resize(rc, h, TRUE)); Tree(x); DEFER(x->Resize(rc, h, FALSE)); { HDWP h = 0; TRY(x->Resize(rc, h, FALSE)); }
    PP(l = MakeCont("X", &m, a, b, s)); rc = CRect(20, 20, 420, 220); DEFER(l->Resize(rc, h)); Tree(l); a->mn = CSize(30, 30); b->mn = CSize(150, 40); rc = CRect(20, 20, 220, 40); DEFER(l->Resize(rc, h)); Tree(l); rc = CRect(20, 20, 60, 40); DEFER(l->Resize(rc, h)); Tree(l); 
    PP(a->ShowWindow(SW_HIDE)); rc = CRect(20, 20, 420, 220); DEFER(l->Resize(rc, h)); Tree(l); a->ShowWindow(SW_SHOWNA); DEFER(l->Resize(rc, h)); Tree(l);
    PP(x = MakeCont("X", &m, a, b, 0)); DEFER(TRY(x->Resize(rc, h))); PP(x = MakeCont("X", &m, a, 0, 0)); DEFER(TRY(x->Resize(rc, h))); PP(x = MakeCont("X", &m, 0, 0, 0)); DEFER(TRY(x->Resize(rc, h)));
    PP(l = MakeCont("X", &m, e, f, s2)); e->m_nLastPercent = 25; f->m_nLastPercent = 75; DEFER(l->Resize(rc, h)); Tree(l); CPaneContainer::m_bMaintainPercentage = TRUE; DEFER(l->Resize(rc, h)); Tree(l); CPaneContainer::m_bMaintainPercentage = FALSE; printf("static %d\n", CPaneContainer::m_bRetainInternalSliderPosition); 
}
