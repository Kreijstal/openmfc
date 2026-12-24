#include "mfs.h"
static bool Moved(Multi&w){ return w.a.GetParentMiniFrame(TRUE)!=w.f; }
static void Back(Multi&w){ if(!Moved(w))return; Quiet q; MF::last=0; w.b.FloatPane(CRect(820,100,950,300)); w.a.FloatPane(CRect(300,100,600,400)); w.f=(MF*)w.a.GetParentMiniFrame(TRUE); Pump(); SetCursorPos(450,390); w.f->DockPane(&w.b); Pump(); }
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF*g=w.Float(c,CRect(620,320,800,500));
 logging=false; CRect dr; d.GetWindowRect(dr);
 struct{const char*n; DWORD ea,eb;}al[]={{"any any",CBRS_ALIGN_ANY,CBRS_ALIGN_ANY},{"L any",CBRS_ALIGN_LEFT,CBRS_ALIGN_ANY},{"any L",CBRS_ALIGN_ANY,CBRS_ALIGN_LEFT},{"L L",CBRS_ALIGN_LEFT,CBRS_ALIGN_LEFT},{"0 0",0,0},{"0 any",0,CBRS_ALIGN_ANY}};
 for(auto&x:al){ a.EnableDocking(x.ea); b.EnableDocking(x.eb); for(int t=0;t<5;++t){ CPaneContainerManager*m=0; BOOL r; if(t==0)SetCursorPos(840,300),r=w.f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); if(t==1)SetCursorPos(dr.right-4,dr.CenterPoint().y),r=w.f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE); if(t==2)SetCursorPos(794,400),r=g->DockFrame(w.f,DM_MOUSE); if(t==3)SetCursorPos(450,40+590),r=w.f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE); if(t==4)r=w.f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE); printf("%s target %d: r %d moved %d\n",x.n,t,r,Moved(w)); Pump(); a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); Back(w); a.EnableDocking(x.ea); b.EnableDocking(x.eb); } }
 a.EnableDocking(CBRS_ALIGN_ANY); b.EnableDocking(CBRS_ALIGN_ANY); logging=true;
 puts("dockable a=0"); a.dockable=0; SetCursorPos(840,300); printf("%d\n",w.f->SetPreDockState(PDS_DOCK_REGULAR,0,DM_MOUSE)); printf("moved %d\n",Moved(w)); a.dockable=1; Back(w);
 puts("accept b=0, to d"); b.accept=0; SetCursorPos(dr.right-4,dr.CenterPoint().y); printf("%d\n",w.f->SetPreDockState(PDS_DOCK_REGULAR,&d,DM_MOUSE)); printf("moved %d\n",Moved(w)); Back(w); puts("tab"); printf("%d\n",w.f->SetPreDockState(PDS_DOCK_TO_TAB,&d,DM_MOUSE)); printf("moved %d\n",Moved(w)); b.accept=1; w.Show();
 Done(); }
