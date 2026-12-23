#include "ob.h"
#include "reg.h"
App app;
struct Btn : CMFCOutlookBarPaneButton { int n; Btn(int i) : n(i) {} ~Btn() { P(" ~button %d\n", n); } };
struct Pg : CMFCOutlookBarPane { using CMFCToolBar::InsertButton; };
struct MyAdapter : CMFCOutlookBarPaneAdapter { DECLARE_DYNCREATE(MyAdapter) MyAdapter() { P(" adapter\n"); } ~MyAdapter() { P(" ~adapter\n"); } void PostNcDestroy() override { P(" adapter PostNcDestroy\n"); CMFCOutlookBarPaneAdapter::PostNcDestroy(); } LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_DESTROY || m == WM_NCDESTROY || m == WM_CLOSE) P(" adapter msg %x\n", m); return CMFCOutlookBarPaneAdapter::WindowProc(m, w, l); } };
IMPLEMENT_DYNCREATE(MyAdapter, CMFCOutlookBarPaneAdapter)
int main() {
    Init(); ClearReg();
    Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    for (int m = 0; m < 2; ++m) {
        P("---- mode %d\n", m); ClearReg(); app.SetRegistryBase(L"Base");
        Bar* b = new Bar; b->SetMode2003(m); b->Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE | CBRS_LEFT); f.DockPane(b);
        auto* t = (Tabs*)b->m_pTabWnd; t->SetDockingBarWrapperRTC(RUNTIME_CLASS(MyAdapter));
        CButton w[3]; for (int i = 0; i < 3; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, i, 1); }
        CMFCOutlookBarPane* pg[3]{}; for (int i = 0; i < 3; ++i) { wchar_t s[9]; wsprintf(s, L"P%d", i); pg[i] = b->CreateCustomPage(s, i == 1); if (pg[i]) { ((Pg*)pg[i])->InsertButton(new Btn(i), -1); } }
        t->SetVisiblePageButtons(2);
        TR(P("=%d\n", b->SaveState(L"Prof", 3, 7))); DumpKey(HKEY_CURRENT_USER, Root); ClearReg();
        P("noid %d\n", b->SaveState(L"Prof", 3, (UINT)-1)); DumpKey(HKEY_CURRENT_USER, Root); ClearReg();
        P("noindex %d\n", b->SaveState(L"Prof", -1, (UINT)-1)); DumpKey(HKEY_CURRENT_USER, Root); ClearReg();
        P("noprofile %d\n", b->SaveState(nullptr, -1, (UINT)-1)); DumpKey(HKEY_CURRENT_USER, Root); ClearReg();
        P("hexid %d\n", b->SaveState(L"", 1, 0xabc)); DumpKey(HKEY_CURRENT_USER, Root); ClearReg();
        P("destroy\n"); TR(b->DestroyWindow()); P("delete\n"); delete b;
    }
    DONE;
}
