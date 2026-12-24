#include "pc.h"
#define PP(...) puts("## " #__VA_ARGS__); Place(); __VA_ARGS__
void App::Main() {
    SETUP
    puts("-- RemovePane"); x = Full(l, r); TRY(x->RemovePane(a)); Tree(x); TRY(x->RemovePane(b)); Tree(x); TRY(x->RemovePane(f)); Tree(x); TRY(x->RemovePane(e)); Tree(x); TRY(x->RemovePane(0));
    PP(x = MakeCont("X", &m, a, b, s)); TRY(x->RemovePane(b)); Tree(x); TRY(x->RemovePane(e)); TRY(x->RemovePane(a)); Tree(x);
    puts("-- DeletePane"); PP(x = Full(l, r)); TRY(x->DeletePane(a, CPaneContainer::BC_FIND_BY_LEFT_BAR)); Tree(x); TRY(x->DeletePane(b, CPaneContainer::BC_FIND_BY_LEFT_BAR)); Tree(x); TRY(x->DeletePane(b, CPaneContainer::BC_FIND_BY_RIGHT_BAR)); Tree(x);
    PP(x = MakeCont("X", &m, a, b, s)); TRY(x->DeletePane(a, (CPaneContainer::BC_FIND_CRITERIA)2)); TRY(x->DeletePane(a, CPaneContainer::BC_FIND_BY_RIGHT_BAR)); Tree(x); TRY(x->DeletePane(0, CPaneContainer::BC_FIND_BY_LEFT_BAR)); TRY(x->DeletePane(a, CPaneContainer::BC_FIND_BY_LEFT_BAR)); Tree(x);
    puts("-- OnShowPane"); PP(x = Full(l, r)); a->ShowWindow(SW_HIDE); TRY(x->OnShowPane(a, FALSE)); Tree(x); b->ShowWindow(SW_HIDE); TRY(x->OnShowPane(b, FALSE)); Tree(x); b->ShowWindow(SW_SHOW); TRY(x->OnShowPane(b, TRUE)); Tree(x); TRY(l->OnShowPane(a, TRUE)); a->ShowWindow(SW_SHOW); TRY(l->OnShowPane(a, TRUE)); Tree(x); TRY(l->OnShowPane(e, TRUE)); TRY(l->OnShowPane(0, TRUE)); TRY(l->OnShowPane(a, FALSE)); Tree(x);
    puts("-- CheckPaneDividerVisibility deep"); PP(x = Full(l, r)); a->ShowWindow(SW_HIDE); TRY(x->CheckPaneDividerVisibility()); Tree(x);
    puts("-- StoreRecent"); PP(x = Full(l, r)); TRY(x->StoreRecentDockSiteInfo(a)); TRY(l->StoreRecentDockSiteInfo(a)); TRY(l->StoreRecentDockSiteInfo(b)); TRY(l->StoreRecentDockSiteInfo(e)); TRY(l->StoreRecentDockSiteInfo(0));
    auto Rec = [](Pane* p) { struct I : CRecentDockSiteInfo { using CRecentDockSiteInfo::m_recentMiniFrameInfo; using CRecentDockSiteInfo::m_recentSliderInfo; }; struct Q : CRecentPaneContainerInfo { using CRecentPaneContainerInfo::m_rectDockedRect; using CRecentPaneContainerInfo::m_nRecentPercent; using CRecentPaneContainerInfo::m_bIsRecentLeftBar; using CRecentPaneContainerInfo::m_pRecentBarContainer; using CRecentPaneContainerInfo::m_pRecentContainerOfTabWnd; using CRecentPaneContainerInfo::m_lstRecentListOfBars; };
        Q* q = (Q*)&((I&)p->m_recentDockInfo).m_recentSliderInfo; printf("%s recent %s pct %d left %d cont %s tab %s list %d\n", N(p), R(q->m_rectDockedRect).c_str(), q->m_nRecentPercent, q->m_bIsRecentLeftBar, N(q->m_pRecentBarContainer), N(q->m_pRecentContainerOfTabWnd), (int)q->m_lstRecentListOfBars.GetCount()); };
    Rec(a); Rec(b); Rec(e); Tree(x);
    puts("-- SetUpByID"); x = Full(l, r); TRY(printf("%d\n", x->SetUpByID(101, a))); x->SetPane(0, TRUE); l->m_nSavedLeftBarID = 900; l->m_nSavedRightBarID = 901; r->m_nSavedLeftBarID = 902; r->m_nSavedRightBarID = 903; Tree(x);
    TRY(printf("%d\n", x->SetUpByID(900, e))); Tree(x); TRY(printf("%d\n", x->SetUpByID(903, a))); Tree(x); TRY(printf("%d\n", x->SetUpByID(-1, a))); Tree(x);  TRY(printf("%d\n", x->SetUpByID(903, 0))); Tree(x);
    PP(x = Full(l, r)); l->m_nSavedLeftBarID = 900; l->m_nSavedRightBarID = 900; TRY(printf("%d\n", x->SetUpByID(900, e))); Tree(x);
    puts("-- siblings"); PP(x = Full(l, r)); 
    auto Sib = [&](Pane* p) { CList<UINT, UINT>* q = x->GetAssociatedSiblingPaneIDs(p); printf("%d %s\n", q != 0, q == &l->m_lstSavedSiblingBarIDsLeft ? "ll" : q == &l->m_lstSavedSiblingBarIDsRight ? "lr" : q == &r->m_lstSavedSiblingBarIDsLeft ? "rl" : q == &r->m_lstSavedSiblingBarIDsRight ? "rr" : "?"); };
    TRY(Sib(a)); TRY(Sib(b)); TRY(Sib(e)); TRY(Sib(f)); TRY(Sib(0)); l->m_lstSavedSiblingBarIDsLeft.AddTail(7); r->m_lstSavedSiblingBarIDsRight.AddTail(8); r->m_lstSavedSiblingBarIDsRight.AddTail(9); TRY(Sib(a)); TRY(Sib(b)); TRY(Sib(f)); Tree(x); 
    puts("-- FindTabbedPane"); TRY(printf("%s\n", N(x->FindTabbedPane(7)))); TRY(printf("%s\n", N(x->FindTabbedPane(9)))); TRY(printf("%s\n", N(x->FindTabbedPane(101)))); TRY(printf("%s\n", N(x->FindTabbedPane(-1)))); r->SetPane(0, FALSE); TRY(printf("%s\n", N(x->FindTabbedPane(9))));
    puts("-- SetPaneContainerManager"); PP(x = Full(l, r)); x->SetPaneContainerManager(&m2, FALSE); Tree(x); x->SetPaneContainerManager(0, TRUE); Tree(x);
}
