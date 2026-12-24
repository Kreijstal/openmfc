#include "logged.h"
void Run() {
    F = new Frame; F->ShowWindow(SW_SHOW);
    for (int method = 0; method < 5; method++) { Fx x = New("insert with rect", true); x.m->AddPane(x.a); Defs(x); CRect r(5, 5, 40, 65); P("%d %d\n", method, x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT, r, (AFX_DOCK_METHOD)method)); Defs(x); Tree("r", x.m); }
    { Fx x = New("min sizes"); x.b->useMin = true; x.b->min = CSize(90, 40); x.a->useMin = true; x.a->min = CSize(150, 270); x.m->AddPane(x.a); P("%d\n", x.m->InsertPane(x.c, x.a, CBRS_ALIGN_LEFT)); P("%d\n", x.m->InsertPane(x.b, x.a, CBRS_ALIGN_TOP)); Tree("min", x.m); }
    { Fx x = New("hidden target"); x.a->CWnd::ShowWindow(SW_HIDE); x.m->AddPane(x.a); P("%d\n", x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT)); Tree("h", x.m); P("%d\n", x.m->InsertPane(x.c, x.a, CBRS_ALIGN_LEFT)); Tree("h", x.m); P("%d\n", x.m->InsertPane(x.d, x.c, CBRS_ALIGN_LEFT)); Tree("h", x.m); }
    { Fx x = New("hidden inserted"); x.b->CWnd::ShowWindow(SW_HIDE); x.m->AddPane(x.a); P("%d\n", x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT)); Tree("h", x.m); }
    { Fx x = New("already in / odd alignment"); x.m->AddPane(x.a); P("%d\n", x.m->InsertPane(x.a, x.a, CBRS_ALIGN_LEFT)); Tree("h", x.m); }
    { Fx x = New("odd alignment"); x.m->AddPane(x.a); P("%d\n", x.m->InsertPane(x.b, x.a, 0)); Tree("0", x.m); P("%d\n", x.m->InsertPane(x.c, x.a, CBRS_ALIGN_ANY)); Tree("any", x.m); P("%d\n", x.m->InsertPane(x.d, x.a, CBRS_ALIGN_LEFT | WS_CHILD)); Tree("left|x", x.m); }
    { Fx x = New("list only target"); x.m->AddPaneToList(x.a); Defs(x); Tree("l", x.m); P("%d\n", x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT)); Tree("l", x.m); }
    { Fx x = New("tree only target"); x.m->AddPane(x.a); x.m->m_lstControlBars.RemoveAll(); P("%d\n", x.m->InsertPane(x.b, x.a, CBRS_ALIGN_LEFT)); Tree("l", x.m); }
    { Fx x = New("AddPaneAndPaneDivider", true); x.m->AddPane(x.a); P("%d\n", x.m->AddPaneAndPaneDivider(x.a, x.b, x.m->m_lstControlBars.Find(x.a), CBRS_ALIGN_LEFT)); Tree("l", x.m); 
      P("%d\n", x.m->AddPaneAndPaneDivider(x.a, x.c, nullptr, CBRS_ALIGN_BOTTOM)); Tree("no pos", x.m); P("%d\n", x.m->AddPaneAndPaneDivider(x.e, x.d, nullptr, CBRS_ALIGN_BOTTOM)); Tree("no target", x.m); Defs(x); }
    { Fx x = New("second insert at root child", true); x.m->AddPane(x.a); x.m->InsertPane(x.b, x.a, CBRS_ALIGN_RIGHT); x.m->AddPane(x.c); P("%d\n", x.m->InsertPane(x.d, x.c, CBRS_ALIGN_LEFT)); Tree("l", x.m); }
}
