#include "pc.h"
void App::Main() {
    SETUP
    auto E = [&](Cont* c) { c->m_pBarLeftTop = c->m_pBarRightBottom = 0; };
    Cont *ll, *rr, *y; auto Mk = [&] { static int n = 0; printf("#### %d\n", n++); s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); y = Full(ll, rr); x = MakeCont("TOP", &m, 0, 0, 0); x->SetPaneContainer(y, FALSE); m.m_pRootContainer = x; };
    auto D = [&] { printf("ll disp %d ref %d linked %d\n", ll->m_bDisposed, (int)ll->m_dwRefCount, y->m_pLeftContainer == ll); };
    Mk(); TRY(ll->FreeReleasedPaneContainer()); D(); 
    Mk(); ll->AddRef(); TRY(ll->FreeReleasedPaneContainer()); D(); 
    Mk(); E(ll); ll->AddRef(); TRY(ll->FreeReleasedPaneContainer()); D();  TRY(ll->ReleaseEmptyPaneContainer()); D();
    Mk(); ll->AddRef(); TRY(ll->Release()); D(); 
    Mk(); ll->AddRef(); E(ll); TRY(ll->Release()); D(); 
    Mk(); TRY(ll->Release()); D(); 
    Mk(); E(ll); TRY(ll->Release()); D(); printf("again %d\n", (int)ll->Release()); D();
    Mk(); ll->SetPane(0, TRUE); TRY(ll->ReleaseEmptyPaneContainer()); D(); 
    Mk(); ll->SetPane(0, FALSE); ll->SetPaneContainer(MakeCont("DEEP", &m, 0, 0, 0), FALSE); ll->m_pBarLeftTop = 0; TRY(ll->ReleaseEmptyPaneContainer()); D(); 
    Mk(); ll->SetPane(0, FALSE); ll->SetPaneContainer(MakeCont("DEEP", &m, 0, 0, 0), FALSE); ll->m_pBarLeftTop = 0; ((Cont*)ll->m_pRightContainer)->AddRef(); TRY(ll->ReleaseEmptyPaneContainer()); D(); 
    Mk(); TRY(x->ReleaseEmptyPaneContainer()); E(ll); ll->m_dwRefCount = -1;  TRY(x->ReleaseEmptyPaneContainer()); D();
    Mk(); E(ll); ll->m_pContainerManager = 0; TRY(ll->ReleaseEmptyPaneContainer()); D();
    Mk(); E(ll); ll->SetParentPaneContainer(0); TRY(ll->ReleaseEmptyPaneContainer()); D(); TRY(ll->FreeReleasedPaneContainer()); D();
    Mk(); E(ll); m.m_pRootContainer = ll; TRY(ll->ReleaseEmptyPaneContainer()); D();
    y = MakeCont("LONE", 0, 0, 0, 0); TRY(y->ReleaseEmptyPaneContainer()); TRY(y->FreeReleasedPaneContainer()); 
    puts("move flags"); struct W : CWnd { LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_WINDOWPOSCHANGING) { WINDOWPOS* p = (WINDOWPOS*)l; printf("pos %d,%d %dx%d %x\n", p->x, p->y, p->cx, p->cy, p->flags); } return CWnd::WindowProc(m, w, l); } } w; w.CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(10, 20, 40, 60), g_frame, 5); 
    x->MoveWnd(&w, 7, TRUE); x->MoveWnd(&w, 7, FALSE); x->MoveWnd(&w, 0, FALSE);
    x = MakeCont("NM", 0, 0, 0, 0); TRY(x->MoveWnd(&w, -5, TRUE)); x = MakeCont("NM", 0, a, b, s); TRY(x->Move(CPoint(100, 100))); HDWP h = 0; TRY(x->Resize(CRect(0, 0, 300, 300), h)); TRY(x->OnShowPane(a, FALSE)); TRY(x->DeletePane(a, CPaneContainer::BC_FIND_BY_LEFT_BAR)); TRY(x->StretchPaneContainer(5, FALSE, TRUE, TRUE, h)); TRY(x->OnMoveInternalPaneDivider(5, h));  TRY(x->ResizePartOfPaneContainer(5, TRUE, h)); TRY(x->RemoveNonValidPanes());
}
