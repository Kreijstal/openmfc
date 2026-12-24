#define LOGL 0
#include "logged.h"
void Drag(CWnd* s, int dx, int dy) { CRect r; s->GetWindowRect(r); CPoint c = r.CenterPoint(); SetCursorPos(c.x, c.y); CPoint l = c; s->ScreenToClient(&l); s->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(l.x, l.y)); SetCursorPos(c.x + dx, c.y + dy); s->SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(l.x + dx, l.y + dy)); s->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(l.x + dx, l.y + dy)); Flush(); }
void Run() {
    CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(LM); F = new Frame; F->EnableDocking(CBRS_ALIGN_ANY); F->ShowWindow(SW_SHOW); Flush();
    Pane* p[3]; const char* nm[] = {"a", "b", "c"}; for (int i = 0; i < 3; i++) { p[i] = Mk(nm[i], F, 200 + i, CRect(0, 0, 200, 200)); p[i]->EnableDocking(CBRS_ALIGN_ANY); p[i]->SetMinSize(CSize(60, 80)); }
    F->DockPane(p[0]); p[1]->DockToWindow(p[0], CBRS_ALIGN_BOTTOM); Flush(); auto d = p[0]->Def(); auto m = (Man*)((Div*)d)->m_pContainerManager; auto s = (CWnd*)m->m_lstSliders.GetHead();
    auto W = [&](const char* t) { P("%s a %s b %s s %s d %s\n", t, WR(p[0]).c_str(), WR(p[1]).c_str(), WR(s).c_str(), WR(d).c_str()); }; W("start");
    for (int o : {40, -25, 2000, -2000, 100}) { Drag(s, 0, o); W("inner"); } for (int o : {40, -25, -2000, 100}) { Drag(d, o, 0); W("edge"); }
}
