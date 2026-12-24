#include "pc.h"
void App::Main() {
    SETUP
    puts("-- throws"); x = MakeCont("T", &m, a, b, 0); TRY(x->AddNode(MakeCont("Y", &m, e, 0, 0))); TRY(MakeCont("Y", &m, 0, 0, 0)->AddNode(x)); TRY(MakeCont("Y", &m, 0, 0, 0)->AddNode(0)); TRY(x->FindSubPaneContainer(0, CPaneContainer::BC_FIND_BY_LEFT_BAR)); TRY(MakeCont("Y", 0, 0, 0, 0)->AddPane(a)); TRY(x->AddSubPaneContainer(0, TRUE));  
    puts("-- AddPane"); x = MakeCont("P", &m, 0, b, 0); a->fakeAttach = e; TRY(printf("%s\n", N(x->AddPane(e)))); Tree(x); TRY(printf("%s\n", N(x->AddPane(f)))); Tree(x);  Place();
    x = MakeCont("P", &m, 0, 0, 0); e->mn = CSize(77, 13); TRY(printf("%s\n", N(x->AddPane(e)))); Tree(x); Place(); e->mn = CSize(300, 300);
    x = MakeCont("P", &m, 0, b, 0); TRY(printf("%s\n", N(x->AddPane(e)))); Tree(x); Place();
    x = MakeCont("P", &m, a, 0, 0); TRY(printf("%s\n", N(x->AddPane(e)))); Tree(x); Place();
    x = Full(l, r); l->SetPane(0, TRUE); TRY(printf("%s\n", N(x->AddPane(a)))); Tree(x); Place();
    x = Full(l, r); x->SetPaneContainer(0, TRUE); r->SetPane(0, FALSE); TRY(printf("%s\n", N(x->AddPane(a)))); Tree(x); Place();
    x = Full(l, r); x->SetPaneContainer(0, TRUE);  x->m_pBarLeftTop = a; r->SetPane(0, FALSE); TRY(printf("%s\n", N(x->AddPane(b)))); Tree(x); Place();
    e->mn = CSize(-1, -1);
    puts("-- counts"); x = Full(l, r); printf("nodes %d refs %d\n", x->GetNodeCount(), x->GetTotalReferenceCount()); l->AddRef(); l->AddRef(); r->AddRef(); x->AddRef(); printf("refs %d\n", x->GetTotalReferenceCount()); 
    printf("is left cont %d %d %d\n", x->IsLeftPaneContainer(), l->IsLeftPaneContainer(), r->IsLeftPaneContainer()); printf("isleftpane %d %d %d\n", x->IsLeftPane(a), x->IsLeftPane(e), r->IsLeftPane(e));
    TRY(printf("%d %d %d %d\n", x->IsEmpty(), x->IsLeftPartEmpty(), x->IsRightPartEmpty(), x->IsVisible())); TRY(printf("lpe %d %d\n", x->IsLeftPartEmpty(TRUE), x->IsRightPartEmpty(TRUE)));
    CRect rc; CSize z; x->GetWindowRect(rc); x->GetWindowRect(rc, TRUE); x->GetMinSize(z); x->GetMinSizeRight(z); a->step = 3; printf("step %d\n", x->GetResizeStep()); a->step = -99; printf("horz %d %d %d\n", x->IsPaneDividerHorz(), l->IsPaneDividerHorz(), r->IsPaneDividerHorz());
    e->ShowWindow(SW_HIDE); x->GetWindowRect(rc); x->GetWindowRect(rc, TRUE); x->GetMinSize(z); x->GetMinSizeRight(z); f->ShowWindow(SW_HIDE); x->GetWindowRect(rc); x->GetMinSize(z);  x->GetMinSizeRight(z); TRY(printf("lpe %d %d\n", x->IsLeftPartEmpty(TRUE), x->IsRightPartEmpty(TRUE)));
    x->CheckPaneDividerVisibility(); Tree(x); 
    puts("-- without containers' panes"); x = MakeCont("ROOT", &m, 0, 0, s3); x->SetPaneContainer(MakeCont("LC", &m, 0, 0, 0), TRUE); x->SetPaneContainer(MakeCont("RC", &m, 0, 0, 0), FALSE); 
    TRY(printf("%d %d %d %d\n", x->IsEmpty(), x->IsLeftPartEmpty(), x->IsRightPartEmpty(), x->IsVisible())); TRY(printf("lpe %d %d\n", x->IsLeftPartEmpty(TRUE), x->IsRightPartEmpty(TRUE))); TRY(x->GetMinSize(z)); TRY(x->GetWindowRect(rc)); Place();
    x = MakeCont("ROOT", &m, 0, 0, s3); x->SetPaneContainer(MakeCont("LC", &m, 0, 0, 0), TRUE); TRY(printf("%d %d %d %d\n", x->IsEmpty(), x->IsLeftPartEmpty(), x->IsRightPartEmpty(), x->IsVisible()));
    puts("-- single"); x = MakeCont("ONE", &m, 0, b, s); TRY(x->GetMinSize(z)); TRY(x->GetMinSizeLeft(z));TRY(x->GetMinSizeRight(z)); TRY(x->GetWindowRect(rc)); TRY(x->GetWindowRect(rc, TRUE)); TRY(x->GetResizeStep()); TRY(x->IsVisible()); TRY(x->CheckPaneDividerVisibility()); TRY(x->CalculateRecentSize()); Tree(x);
    x = MakeCont("ONE", &m, 0, b, 0); TRY(x->GetMinSize(z));  TRY(x->GetWindowRect(rc)); TRY(x->CalculateRecentSize()); x = MakeCont("ONE", &m, a, b, 0); TRY(x->GetMinSize(z)); TRY(x->GetWindowRect(rc)); TRY(x->CalculateRecentSize()); TRY(printf("%d\n", x->IsPaneDividerHorz())); TRY(x->CheckPaneDividerVisibility());
    x = MakeCont("ONE", &m, a, 0, s); TRY(x->GetMinSize(z)); TRY(x->GetWindowRect(rc)); TRY(x->CalculateRecentSize());
    puts("-- horizontal"); x = MakeCont("H", &m, e, f, s2); e->mn = CSize(20, 7); f->mn = CSize(60, 9); x->GetMinSize(z); x->CalculateRecentSize(); Tree(x);
    puts("-- recent deep"); x = Full(l, r); x->CalculateRecentSize(); Tree(x); 
}
