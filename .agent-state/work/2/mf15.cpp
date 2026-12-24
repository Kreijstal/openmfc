#include "mfs.h"
int main(){ CString e; e.GetEnvironmentVariable(L"CASE"); int k=_wtoi(e); Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; BOOL r=7; CRect dr; d.GetWindowRect(dr);
 switch(k){
 case 0: a.EnableDocking(CBRS_ALIGN_LEFT); puts("a L, right edge"); SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); break;
 case 1: a.EnableDocking(CBRS_ALIGN_LEFT); puts("a L, d right"); SetCursorPos(dr.right-4,dr.CenterPoint().y); r=f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE); break;
 case 2: b.EnableDocking(CBRS_ALIGN_LEFT); puts("b L, right edge"); SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); break;
 case 3: b.EnableDocking(CBRS_ALIGN_LEFT); puts("b L, d right"); SetCursorPos(dr.right-4,dr.CenterPoint().y); r=f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE); break;
 case 4: a.dockable=0; puts("a not dockable"); SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); break;
 case 5: b.accept=0; puts("b does not accept, d right"); SetCursorPos(dr.right-4,dr.CenterPoint().y); r=f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE); break;
 case 6: b.attach=0; puts("b no attach, tab"); r=f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); break;
 case 7: a.EnableDocking(0); puts("a none, tab"); r=f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); break;
 case 8: puts("tab null"); r=f->SetPreDockState(PDS_DOCK_TO_TAB,0,DM_MOUSE); break;
 case 9: puts("empty"); { Quiet q; f->RemovePane(&a); f->RemovePane(&b);} SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); break;
 case 10: puts("dockframe tab: b no attach"); { MF*g=w.Float(c,CRect(620,320,800,500)); b.attach=0; SetCursorPos(700,330); r=g->DockFrame(f,DM_MOUSE);} break;
 case 11: puts("dockframe tab: c no attach"); { MF*g=w.Float(c,CRect(620,320,800,500)); c.attach=0; SetCursorPos(700,330); r=g->DockFrame(f,DM_MOUSE);} break;
 case 12: puts("dockframe regular: c not accept"); { MF*g=w.Float(c,CRect(620,320,800,500)); c.accept=0; SetCursorPos(794,400); r=g->DockFrame(f,DM_MOUSE);} break;
 case 13: puts("dockframe regular into two"); { MF*g=w.Float(c,CRect(620,320,800,500)); SetCursorPos(450,390); r=f->DockFrame(g,DM_MOUSE);} break;
 case 14: puts("dockframe regular into two with hidden b"); { MF*g=w.Float(c,CRect(620,320,800,500)); b.ShowPane(0,0,0); SetCursorPos(450,390); r=f->DockFrame(g,DM_MOUSE);} break;
 case 15: puts("dockframe source has hidden b"); { MF*g=w.Float(c,CRect(620,320,800,500)); {Quiet q; b.ShowPane(0,0,0);} SetCursorPos(794,400); r=g->DockFrame(f,DM_MOUSE);} break;
 case 16: puts("dockframe self/null"); SetCursorPos(450,390); r=f->DockFrame(f,DM_MOUSE); printf("%d\n",r); r=f->DockFrame(0,DM_MOUSE); break;
 case 17: puts("DockPane docked c at edge"); SetCursorPos(450,390); r=f->DockPane(&c); break;
 case 18: puts("DockPane docked c at caption"); SetCursorPos(450,110); r=f->DockPane(&c); break;
 case 19: puts("DockPane floating c at caption"); w.Float(c,CRect(620,320,800,500)); SetCursorPos(450,110); r=f->DockPane(&c); break;
 case 20: puts("DockPane b (own) at edge"); SetCursorPos(590,150); r=f->DockPane(&b); break;
 case 21: puts("DockPane 0"); SetCursorPos(590,150); r=f->DockPane((CDockablePane*)0); break;
 case 22: puts("mid of a"); w.Float(c,CRect(620,320,800,500)); SetCursorPos(450,190); r=f->DockPane(&c); printf("%d ctrl\n",r); SetCursorPos(450,390); keybd_event(VK_CONTROL,0,0,0); Pump(); r=f->DockPane(&c); keybd_event(VK_CONTROL,0,KEYEVENTF_KEYUP,0); break;
 }
 printf("r %d alive %d\n",r,Alive(f)); logging=false; Pump(); w.Show(); Done(); }
