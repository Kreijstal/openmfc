#include "p5.h"
struct Base : CDockablePaneAdapter { DECLARE_DYNCREATE(Base) ~Base() { P(" ~base adapter\n"); } }; IMPLEMENT_DYNCREATE(Base, CDockablePaneAdapter)
struct Out : CMFCOutlookBarPaneAdapter { DECLARE_DYNCREATE(Out) ~Out() { P(" ~outlook adapter\n"); } }; IMPLEMENT_DYNCREATE(Out, CMFCOutlookBarPaneAdapter)
int main() { Start();
    for (int k = 0; k < 2; ++k) { Bar* b = Make(0); b->m_pTabWnd->SetDockingBarWrapperRTC(k ? RUNTIME_CLASS(Out) : RUNTIME_CLASS(Base)); CButton w; w.Create(L"W", WS_CHILD, CRect(0,0,10,10), b->m_pTabWnd, 300); ((Tabs*)b->m_pTabWnd)->AddControl(&w, L"W", 0, 1); P("destroy %d\n", k); Kill(b); P("done\n"); }
    { Bar* b = Make(0); b->m_pTabWnd->SetDockingBarWrapperRTC(RUNTIME_CLASS(Out)); CMFCOutlookBarPane* pg = b->CreateCustomPage(L"x"); ((Pg*)pg)->InsertButton(new Btn(4), -1); HWND h = pg->m_hWnd; P("remove\n"); P("=%d\n", b->RemoveCustomPage(0, (CMFCOutlookBarTabCtrl*)b->m_pTabWnd)); P("window %d\n", ::IsWindow(h)); Kill(b); }
    { AFX_MODULE_STATE* st = AfxGetModuleState(); P("null checks\n"); Bar b; P("%d %d\n", b.IsMode2003(), b.GetTabsNum()); }
    DONE; }
