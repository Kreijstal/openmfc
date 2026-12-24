#include "rb.h"
static void Raw(CPane&p,const char*t){ P("%s: canbe %d docked %d dockbar %d float %d inmini %d recent %d\n",t,0,p.IsDocked(),p.GetParentDockSite()!=0,p.IsFloating(),p.IsInFloatingMultiPaneFrameWnd(),0); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 RB r; r.Create(f); TB t1; t1.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,4,900); t1.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&t1); Raw(t1,"t1"); P("pane found %d\n",f->GetPane(900)!=0); 
 r.AddBar(&t1); Raw(t1,"t1 in rebar"); TS("t1",t1); P("pane found %d\n",f->GetPane(900)!=0);
 TB t2; t2.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_BOTTOM|CBRS_TOOLTIPS|CBRS_FLYBY|CBRS_SIZE_DYNAMIC|CBRS_BORDER_ANY,3,901); TS("t2 before",t2);  r.AddBar(&t2,0,0,RBBS_GRIPPERALWAYS|RBBS_HIDDEN); TS("t2 after",t2); Bands(r); 
 CToolBar ct; ct.CreateEx(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_BORDER_ANY,CRect(0,0,0,0),903); { static const UINT ids[]={11,12,0,13}; ct.SetButtons(ids,4); } P("ct style %lx\n",ct.GetBarStyle()); P("add ctoolbar %d\n",r.AddBar(&ct)); P("ct style %lx\n",ct.GetBarStyle()); Bands(r); Style("undocked",r); 
 r.EnableDocking(CBRS_ALIGN_ANY); gLog=true; f->DockPane(&r); gLog=false; Style("docked",r); Raw(r,"r"); Pump(); Style("docked",r); Bands(r);
 for(DWORD a:{(DWORD)CBRS_ALIGN_BOTTOM,(DWORD)CBRS_ALIGN_LEFT,(DWORD)CBRS_ALIGN_TOP}){ P("--align %lx\n",a); gLog=true; r.SetPaneAlignment(a); gLog=false; Style("align",r); Pump(); TS("t1",t1); }
 for(DWORD a:{(DWORD)CBRS_ALIGN_BOTTOM,(DWORD)CBRS_ALIGN_LEFT,(DWORD)CBRS_ALIGN_TOP}){ P("--setstyle %lx\n",a); r.SetPaneStyle((r.GetPaneStyle()&~CBRS_ALIGN_ANY)|a); r.SetPaneAlignment(a); Style("align",r);} 
 gLog=true; f->SetWindowPos(0,0,0,600,300,SWP_NOMOVE|SWP_NOZORDER); gLog=false; Style("resized",r); P("show band 1\n"); gLog=true; P("%d\n",r.GetReBarCtrl().ShowBand(1,TRUE)); gLog=false; Style("r",r); Bands(r); TS("t2",t2); P("hide band 0\n"); gLog=true; P("%d\n",r.GetReBarCtrl().ShowBand(0,FALSE)); gLog=false; Style("r",r); Bands(r); TS("t1",t1); P("showband msg9 %ld\n",(long)r.SendMessage(RB_SHOWBAND,9,1));
 P("t2 hide\n"); gLog=true; t2.ShowPane(FALSE,FALSE,FALSE); gLog=false; Style("r",r); Bands(r); gLog=true; f->ShowPane(&t2,TRUE,FALSE,FALSE); gLog=false; Bands(r);
 P("delete band\n"); r.GetReBarCtrl().DeleteBand(0); Style("r",r); TS("t1",t1); r.GetReBarCtrl().DeleteBand(1); TS("t2",t2); r.GetReBarCtrl().DeleteBand(0); Style("r",r);
 END; }
