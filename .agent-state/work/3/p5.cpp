#include "p5.h"
int main() {
    Start();
    for (int m = 0; m < 2; ++m) {
        P("---- mode %d\n", m); ClearReg();
        Bar* b = Make(m); auto* t = (Tabs*)b->m_pTabWnd;
        CButton w; w.Create(L"W", WS_CHILD, CRect(0,0,10,10), t, 300); t->AddControl(&w, L"W", 0, 1);
        CMFCOutlookBarPane* pg[3]{}; for (int i = 0; i < 3; ++i) { wchar_t s[9]; wsprintf(s, L"P%d", i); pg[i] = b->CreateCustomPage(s, i == 1, CBRS_ALIGN_LEFT, i != 2); if (pg[i]) { ((Pg*)pg[i])->InsertButton(new Btn(i), -1); wsprintf(s, L"Title%d", i); if (i) pg[i]->SetWindowText(s); } }
        t->SetVisiblePageButtons(5); Pages(b);
        TR(P("=%d\n", b->SaveState(nullptr, 3, 7))); DumpKey(HKEY_CURRENT_USER, (std::wstring(Root) + L"\\p\\MFCOutlookBars").c_str()); DumpTabs(t);
        P("load again\n"); TR(P("=%d\n", b->LoadState(nullptr, 3, 7))); DumpTabs(t); Pages(b); P("next id %x\n", b->FindAvailablePageID());
        P("destroy\n"); Kill(b);
        b = Make(m); t = (Tabs*)b->m_pTabWnd; P("load into empty, free %x\n", b->FindAvailablePageID()); TR(P("=%d\n", b->LoadState(nullptr, 3, 7))); DumpTabs(t); Pages(b); DumpBar(*b); P("next id %x\n", b->FindAvailablePageID());
        P("add %d\n", b->CreateCustomPage(L"new") != 0); Pages(b); Kill(b);
        b = Make(m); t = (Tabs*)b->m_pTabWnd; P("load nothing\n"); TR(P("=%d\n", b->LoadState(nullptr, 9, 9))); DumpTabs(t); Pages(b); Kill(b);
    }
    DONE;
}
