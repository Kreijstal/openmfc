#include "spy.h"
PROBE_APP
SpyFrame* f;
void Run() { f = NewFrame(); g_messages = false; for (int n : {38, 42, 46}) { printf("n %d\n", n); HMENU m = SampleMenu(0); AppendMenuW(m, MF_POPUP, (UINT_PTR)LongMenu(n), L"Long"); printf("menu %p count %d state %x sub %p\n", m, GetMenuItemCount(m), GetMenuState(m, 6, MF_BYPOSITION), GetSubMenu(m, 6)); auto* p = new SpyPopup("p"); printf("count %d\n", GetMenuItemCount(m)); p->Create(f, 100, 500, m); Pump(20); auto* b = (DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, p->GetMenuBar()->GetButton(6))); BOOL r = b->OpenPopupMenu(p->GetMenuBar()); printf("open %d popup %p id %d cmds %d\n", r, b->GetPopupMenu(), b->m_nID, (int)b->GetCommands().GetCount()); Pump(30); Log("p alive %d", IsWindow(p->m_hWnd)); p->SendMessage(WM_CLOSE); Pump(10); } }
PROBE_MAIN()
