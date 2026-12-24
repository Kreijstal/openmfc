#include "mfs.h"
int main(){ CString e; e.GetEnvironmentVariable(L"CASE"); int k=_wtoi(e); Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; BOOL x=7;
 switch(k){ 
 case 0: puts("std, tab state on docked d"); f->m_preDockStateCurr=PDS_DOCK_TO_TAB; f->m_pPreDockBar=&d; { CRect r; d.GetWindowRect(r); SetCursorPos(r.CenterPoint().x,r.top+6);} f->DockPaneStandard(x); break;
 case 1: puts("std, regular on docked d"); f->m_preDockStateCurr=PDS_DOCK_REGULAR; f->m_pPreDockBar=&d; { CRect r; d.GetWindowRect(r); SetCursorPos(r.right-4,r.CenterPoint().y);} f->DockPaneStandard(x); break;
 case 2: { MF*g=w.Float(c,CRect(620,320,800,500)); puts("std, floating c caption"); f->m_preDockStateCurr=PDS_DOCK_TO_TAB; f->m_pPreDockBar=&c; SetCursorPos(700,330); f->DockPaneStandard(x); break; }
 case 3: { MF*g=w.Float(c,CRect(620,320,800,500)); puts("std, floating c edge"); f->m_preDockStateCurr=PDS_DOCK_REGULAR; f->m_pPreDockBar=&c; SetCursorPos(794,400); f->DockPaneStandard(x); break; }
 case 4: { MF*g=w.Float(c,CRect(620,320,800,500)); puts("drag over c edge, OnMoveMiniFrame"); SetCursorPos(794,400); printf("%d\n",w.fr.m().OnMoveMiniFrame(f)); printf("state %d %s last %s\n",f->m_preDockStateCurr,W(f->m_pPreDockBar).c_str(),W(w.fr.m().m_pLastTargetBar).c_str()); Pump(); if(Alive(f)){ puts("standard"); f->DockPaneStandard(x);} break; }
 case 5: { puts("OnMoveMiniFrame far"); SetCursorPos(5,5); printf("%d\n",w.fr.m().OnMoveMiniFrame(f)); puts("frame edge"); SetCursorPos(840,300); printf("%d\n",w.fr.m().OnMoveMiniFrame(f)); Pump(); break; }
 case 6: { puts("OnMoveMiniFrame d edge"); CRect r; d.GetWindowRect(r); SetCursorPos(r.right-4,r.CenterPoint().y); printf("%d\n",w.fr.m().OnMoveMiniFrame(f)); Pump(); break; }
 case 7: { puts("OnMoveMiniFrame d caption"); CRect r; d.GetWindowRect(r); SetCursorPos(r.CenterPoint().x,r.top+6); printf("%d\n",w.fr.m().OnMoveMiniFrame(f)); Pump(); break; }
 }
 printf("docked %d alive %d\n",x,Alive(f)); logging=false; Pump(); w.Show(); Done(); }
