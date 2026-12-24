#include "mfs.h"
int main(int ac,char**){ World w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.Float(a,CRect(300,100,600,400)); MF*g=w.Float(b,CRect(620,100,800,300)); MF*h=w.Float(c,CRect(620,320,800,500)); 
 puts("canbedocked"); d.accept=0; f->CanBeDockedToPane(&d); d.accept=1; a.accept=0; f->CanBeDockedToPane(&d); a.accept=1; a.ShowWindow(SW_HIDE); f->CanBeDockedToPane(&d); a.ShowWindow(SW_SHOWNA);
 puts("f->DockPane(b) far cursor"); SetCursorPos(10,10); f->DockPane(&b); Pump();
 puts("f->DockPane(b) bottom"); SetCursorPos(450,390); f->DockPane(&b); Pump(); Show(f,{&a,&b});
 puts("f->DockFrame(h) far"); SetCursorPos(10,10); f->DockFrame(h,DM_MOUSE); Pump();
 puts("f->DockFrame(h) right of a"); SetCursorPos(590,200); f->DockFrame(h,DM_MOUSE); Pump(); Show(f,{&a,&b,&c}); 
 puts("caption"); SetCursorPos(400,110); f->DockFrame(h,DM_MOUSE); Pump();Show(f,{&a,&b,&c}); 
 puts("standard"); SetCursorPos(400,110); f->DockFrame(h,DM_STANDARD); Pump();Show(f,{&a,&b,&c}); 
 puts("SetPreDockState"); SetCursorPos(590,200); h->SetPreDockState(PDS_DOCK_REGULAR,&a,DM_MOUSE); Pump(); printf("%d %s\n",h->m_preDockStateCurr,W(h->m_pPreDockBar).c_str()); Show(h,{&a,&b,&c});
 h->SetPreDockState(PDS_DOCK_TO_TAB,&a,DM_MOUSE); Pump(); Show(h,{&a,&b,&c}); h->SetPreDockState(PDS_NOTHING,0,DM_MOUSE); Pump(); Show(h,{&a,&b,&c});
 puts("container insert"); { b.SetParent(f); printf("%d\n",f->m_barContainerManager.InsertPane(&b,&a,CBRS_ALIGN_BOTTOM)); } Pump(); Show(f,{&a,&b}); Show(g,{});
 Done(); }
