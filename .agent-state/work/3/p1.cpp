#include "ob.h"
App app;
int main() {
    Init();
    Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500));
    f.EnableDocking(CBRS_ALIGN_ANY);
    P("anim %d\n", CMFCOutlookBarTabCtrl::IsAnimation());
    for (int m = 0; m < 2; ++m) {
        P("---- mode %d\n", m);
        Bar* b = new Bar; DumpBar(*b); b->SetMode2003(m);
        TR(P("=%d\n", b->Create(L"Shortcuts", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE | CBRS_LEFT)));
        DumpBar(*b); auto* t = (Tabs*)b->m_pTabWnd; DumpTabs(t);
        P(" rtc %s e8 %d autodestroy %d noprefix %d id %d cls %s wrap %d hidesingle %d style %lx ex %lx loc %d tbs %d actbtn %d swap %d dlg %d last %d\n", t->m_pDockingBarWrapperRTC ? t->m_pDockingBarWrapperRTC->m_lpszClassName : "-", t->m_bEnableWrapping, t->m_bAutoDestroyWindow, t->m_bLabelNoPrefix, t->GetDlgCtrlID(), t->GetRuntimeClass()->m_lpszClassName, t->m_bEnableWrapping, t->m_bHideSingleTab, t->GetStyle(), t->GetExStyle(), t->m_location, t->m_nTabBorderSize, t->m_bActivateOnBtnUp, t->m_bEnableTabSwap, t->m_bIsDlgControl, t->m_bActivateLastActiveTab);
        CMFCOutlookBarPane* pg = nullptr;
        TR(pg = b->CreateCustomPage(L"One")); DumpBar(*b); DumpTabs(t);
        if (pg) P(" page id=%x style=%lx cbs=%lx align=%lx text=%d owner=%d perm=%d name\n", pg->GetDlgCtrlID(), pg->GetStyle(), pg->GetControlBarStyle(), pg->GetEnabledAlignment(), pg->AreTextLabels(), pg->GetOwner() == b->GetOwner(), pg->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPane)));
        TR(pg = b->CreateCustomPage(L"Two", FALSE, CBRS_ALIGN_LEFT, FALSE)); 
        if (pg) P(" page id=%x style=%lx cbs=%lx align=%lx text=%d owner=%d\n", pg->GetDlgCtrlID(), pg->GetStyle(), pg->GetControlBarStyle(), pg->GetEnabledAlignment(), pg->AreTextLabels(), pg->GetOwner() == b->GetOwner());
        TR(pg = b->CreateCustomPage(L"")); P(" empty %d\n", pg != 0);
        TR(pg = b->CreateCustomPage(L"Three")); DumpBar(*b); DumpTabs(t);
        P("find %x\n", b->FindAvailablePageID());
        for (UINT i : {1u, 0u, 9u}) { TR(P("=%d\n", b->RemoveCustomPage(i, (CMFCOutlookBarTabCtrl*)t))); P(" last err %d\n", 0); DumpBar(*b); DumpTabs(t); P("find %x\n", b->FindAvailablePageID()); }
        TR(b->DestroyWindow());  delete b;
    }
    DONE;
}
