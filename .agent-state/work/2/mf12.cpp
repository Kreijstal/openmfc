#include "mfs.h"
static MF*Two(Multi&w,Pane&p,Pane&q){ return w.f; }
static void Case(const char*t,AFX_PREDOCK_STATE s,int target,AFX_DOCK_METHOD m,POINT p,bool standard=false){ printf("=== %s\n",t); }
int main(int ac,char**av){ // each case needs a new world, so the case is an argument of the environment
 CString e; e.GetEnvironmentVariable(L"CASE"); int k=_wtoi(e); Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF*g=0; if(k>=1&&k<=4) g=w.Float(c,CRect(620,320,800,500)); BOOL r=9;
 if(k==9) { b.ShowWindow(SW_HIDE); }
 switch(k){
 case 0: puts("regular onto docked d, right edge"); { CRect x; d.GetWindowRect(x); SetCursorPos(x.right-4,x.CenterPoint().y);} r=f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE); break;
 case 1: puts("tab onto floating c"); SetCursorPos(700,330); r=f->SetPreDockState(PDS_DOCK_TO_TAB,&c,DM_MOUSE); break;
 case 2: puts("regular onto floating c"); SetCursorPos(794,400); r=f->SetPreDockState(PDS_DOCK_REGULAR,&c,DM_MOUSE); break;
 case 3: puts("g.DockFrame(f)"); SetCursorPos(794,400); r=g->DockFrame(f,DM_MOUSE); break;
 case 4: puts("g.DockFrame(f) caption"); SetCursorPos(700,330); r=g->DockFrame(f,DM_MOUSE); break;
 case 5: puts("frame edge"); SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); break;
 case 6: puts("frame edge std"); SetCursorPos(840,300); r=f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_STANDARD); break;
 case 7: puts("tab onto docked d"); SetCursorPos(200,80); r=f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); break;
 case 8: puts("tab onto docked d, not attachable"); d.attach=0; r=f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); break;
 case 9: puts("hidden b, tab onto docked d"); r=f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); break;
 case 10: puts("standard frame edge"); SetCursorPos(840,300); { BOOL x=7; f->DockPaneStandard(x);} break;
 case 11: puts("standard docked d"); { CRect x; d.GetWindowRect(x); SetCursorPos(x.right-4,x.CenterPoint().y);} { BOOL x=7; f->DockPaneStandard(x);} break;
 case 12: puts("standard far"); SetCursorPos(5,5); { BOOL x=7; f->DockPaneStandard(x);} break;
 case 13: puts("standard caption of floating c"); g=w.Float(c,CRect(620,320,800,500)); SetCursorPos(700,330); { BOOL x=7; f->DockPaneStandard(x);} break;
 case 14: puts("standard edge of floating c"); g=w.Float(c,CRect(620,320,800,500)); SetCursorPos(794,400); { BOOL x=7; f->DockPaneStandard(x);} break;
 case 15: puts("DockPane(&)"); SetCursorPos(840,300); { BOOL x=7; f->CMultiPaneFrameWnd::CPaneFrameWnd::DockPane(x); printf("%d\n",x);} break;
 case 16: puts("DockPane(&) standard"); CDockingManager::SetDockingMode(DT_STANDARD); SetCursorPos(840,300); { BOOL x=7; f->CMultiPaneFrameWnd::CPaneFrameWnd::DockPane(x); printf("%d\n",x);} break;
 case 17: puts("standard dockframe"); g=w.Float(c,CRect(620,320,800,500)); SetCursorPos(794,400); r=g->DockFrame(f,DM_STANDARD); break;
 case 18: puts("standard caption of plain docked d"); { CRect x; d.GetWindowRect(x); SetCursorPos(x.CenterPoint().x,x.top+6);} { BOOL x=7; f->DockPaneStandard(x);} break;
 }
 printf("r %d\n",r); SetCursorPos(5,5); Pump(); printf("alive %d\n",Alive(f)); if(Alive(f)) printf("state %d bar %s\n",f->m_preDockStateCurr,W(f->m_pPreDockBar).c_str()); w.Show(); if(g&&Alive(g)) ::Show(g,{});
 Done(); }
