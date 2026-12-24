#include "pc.h"
void App::Main() {
    Mgr m; g_names[&m] = "M"; Mgr m2; g_names[&m2] = "M2"; 
    Pane* a = MakePane("A", 101, CRect(10, 10, 110, 210)); Pane* b = MakePane("B", 102, CRect(114, 10, 314, 210)); Pane* e = MakePane("E", 103, CRect(320, 10, 420, 100)); Pane* f = MakePane("F", 104, CRect(320, 104, 420, 210));
    Div* s = MakeDiv("S", 201, CRect(110, 10, 114, 210), CPaneDivider::SS_VERT); Div* s2 = MakeDiv("S2", 202, CRect(320, 100, 420, 104), CPaneDivider::SS_HORZ); Div* s3 = MakeDiv("S3", 203, CRect(314, 10, 320, 210), CPaneDivider::SS_VERT);
    g_log = true;
    puts("-- AddPane"); Cont* c = MakeCont("C", &m, 0, 0, 0);
    TRY(printf("%s\n", N(c->AddPane(a)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(b)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(0)))); Tree(c);
    c->SetPane(0, TRUE); Tree(c); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c); TRY(printf("%s\n", N(c->AddPane(e)))); Tree(c);
    c->SetPane(a, TRUE); c->SetPane(b, FALSE); Tree(c); c->SetPaneDivider(s);
    puts("-- SetPaneContainer"); Cont* d = MakeCont("D", &m2, e, f, s2); 
    Cont* root = MakeCont("R", &m, 0, 0, s3); TRY(root->SetPaneContainer(c, TRUE)); TRY(root->SetPaneContainer(d, FALSE)); Tree(root); TRY(root->SetPaneContainer(0, FALSE)); Tree(root); printf("d parent %s\n", N(d->GetParentPaneContainer()));
    TRY(root->SetPane(b, FALSE)); Tree(root); TRY(root->SetPane(a, TRUE)); Tree(root); TRY(root->SetPaneContainer(d, TRUE)); Tree(root);
    root->m_pBarLeftTop = root->m_pBarRightBottom = 0; root->m_pLeftContainer = root->m_pRightContainer = 0; d->SetParentPaneContainer(0); c->SetParentPaneContainer(0); d->m_pContainerManager = &m2;
    puts("-- AddSubPaneContainer");
    TRY(printf("%d\n", root->AddSubPaneContainer(c, TRUE))); Tree(root); 
    TRY(printf("%d\n", root->AddSubPaneContainer(d, TRUE))); Tree(root);
    Cont* x = MakeCont("X", &m, 0, 0, 0); TRY(printf("%d\n", root->AddSubPaneContainer(x, FALSE))); Tree(root);
    root->m_pBarLeftTop = root->m_pBarRightBottom = 0; root->m_pLeftContainer = root->m_pRightContainer = 0; d->SetParentPaneContainer(0); c->SetParentPaneContainer(0); 
    TRY(printf("%d\n", root->AddSubPaneContainer(c, FALSE))); Tree(root); TRY(printf("%d\n", root->AddSubPaneContainer(d, FALSE))); Tree(root);
    root->m_pBarLeftTop = root->m_pBarRightBottom = 0; root->m_pLeftContainer = root->m_pRightContainer = 0; d->SetParentPaneContainer(0); c->SetParentPaneContainer(0); 
    root->SetPane(a, TRUE); c->SetPane(0, TRUE); TRY(printf("%d\n", root->AddSubPaneContainer(c, TRUE))); Tree(root);
    puts("-- AddSub to node with bars"); Cont* q = MakeCont("Q", &m, a, b, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, TRUE))); Tree(q); d->SetParentPaneContainer(0); 
    q = MakeCont("Q2", &m, a, b, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, FALSE))); Tree(q);
    q = MakeCont("Q3", &m, a, 0, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, FALSE))); Tree(q);
    q = MakeCont("Q4", &m, 0, b, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, TRUE))); Tree(q);
    q = MakeCont("Q5", &m, 0, 0, s); TRY(printf("%d\n", q->AddSubPaneContainer(0, TRUE))); Tree(q);
    q = MakeCont("Q6", &m, a, 0, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, TRUE))); Tree(q);
    q = MakeCont("Q7", &m, 0, b, s); TRY(printf("%d\n", q->AddSubPaneContainer(d, FALSE))); Tree(q);
    puts("-- AddNode"); q = MakeCont("N", &m, 0, 0, 0); d->SetParentPaneContainer(0);
    TRY(q->AddNode(d)); Tree(q); TRY(q->AddNode(c)); Tree(q); TRY(q->AddNode(x)); Tree(q); TRY(q->AddNode(0));
    q = MakeCont("N2", &m, a, 0, 0); TRY(q->AddNode(x)); Tree(q);  q = MakeCont("N3", &m, a, b, 0); TRY(q->AddNode(x)); Tree(q); q = MakeCont("N4", &m, 0, b, 0); TRY(q->AddNode(x)); Tree(q);
}
