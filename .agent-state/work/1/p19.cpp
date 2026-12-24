#include "dock.h"
App app;
struct F : CFrameWndEx { BOOL OnCommand(WPARAM w, LPARAM l) override { printf("cmd %x %d\n", (int)w, l != 0); return TRUE; } BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* r) override { NMHDR* n = (NMHDR*)l; printf("notify %d\n", n->code); return TRUE; } BOOL OnCmdMsg(UINT n, int c, void* e, AFX_CMDHANDLERINFO* h) override { if (n == 100) printf("cmdmsg %d\n", c); return CFrameWndEx::OnCmdMsg(n, c, e, h); } };
struct TB : CMFCToolBar { BOOL CanBeRestored() const override { return FALSE; } };
int main() { Start(); auto* f = new F; g_frame = f; g_names[f] = "frame"; f->Create(NULL, L"t", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 400)); app.m_pMainWnd = f; f->EnableDocking(CBRS_ALIGN_ANY);
  TB t; t.CreateEx(f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER, CRect(1, 1, 1, 1), 300); t.InsertButton(CMFCToolBarButton(100, -1, L"abc")); t.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&t); f->RecalcLayout();
  CWnd* p = t.GetParent(); printf("parent site %d owner frame %d parentframe %d docksite %d\n", p->IsKindOf(RUNTIME_CLASS(CDockSite)), t.GetOwner() == f, t.GetParentFrame() == f, t.GetParentDockSite() == p);
  p->SendMessage(WM_COMMAND, 100, 0); p->SendMessage(WM_COMMAND, 100, (LPARAM)t.m_hWnd); NMHDR n{t.m_hWnd, 300, 55}; p->SendMessage(WM_NOTIFY, 300, (LPARAM)&n);
  puts("click"); CPoint c = t.GetButton(0)->Rect().CenterPoint(); t.SendMessage(WM_LBUTTONDOWN, 1, MAKELPARAM(c.x, c.y)); t.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(c.x, c.y)); puts("end"); DONE; }
