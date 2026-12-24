#define SEEDS 34,35,36
#define TOT 200
#ifndef SEEDS
#define SEEDS 1,2,3,4
#endif
#define STEPS 14
#define Lin LinOld
#include "fz.h"
#undef Lin
void Lin(Frame&f,Pane*ps,int n){ for(int i=0;i<n;++i){ Pane&p=ps[i]; if(p.IsAutoHideMode()){printf("  %S-auto[%lx]",(LPCWSTR)p.nm,p.GetCurrentAlignment()>>12);continue;} printf(" [%lx%s%s]",p.GetCurrentAlignment()>>12,p.IsVisible()?"v":"",p.IsDocked()?"d":""); CRect r=InF(f,p); BOOL v=(p.GetStyle()&WS_VISIBLE)!=0; CWnd*g=p.GetParentTabbedPane(); CPaneFrameWnd*m=p.GetParentMiniFrame(); printf("  %S%s%s%s%s%s",(LPCWSTR)p.nm,v?"":"-",p.IsTabbed()?"t":"",m?"f":"",p.IsAutoHideMode()?"a":"",m&&!(m->GetStyle()&WS_VISIBLE)?"!":""); if(v&&!m)PR("",r); if(g){r=InF(f,*g);printf("%S%s",(LPCWSTR)NameOf(g),(g->GetStyle()&WS_VISIBLE)?"":"-");if(!m)PR("",r);} if(m){CRect q;m->GetWindowRect(q);PR("@",q);if(v){r=InF(*m,p);PR("",r);}} } CRect c=InF(f,*f.GetDlgItem(AFX_IDW_PANE_FIRST)); PR("  view",c); puts(""); }
int wmain(){ Frame f0; Init(f0); const DWORD al[]={CBRS_ALIGN_LEFT,CBRS_ALIGN_RIGHT,CBRS_ALIGN_TOP,CBRS_ALIGN_BOTTOM}; const char*an="LRTB";
 for(int s0:{SEEDS}){ printf("##### seed %d\n",s0); sd=s0*7919+1; f0.ShowWindow(SW_HIDE); Frame&f=*new Frame; f.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(20,20,820,620)); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); CWnd*v=new CWnd; v->CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD|WS_VISIBLE,CRect(0,0,1,1),&f,AFX_IDW_PANE_FIRST); f.RecalcLayout(); Pane*p=new Pane[4]; const wchar_t*nn[]={L"A",L"B",L"C",L"E"}; for(int i=0;i<4;++i)p[i].Make(&f,nn[i],100+i,CBRS_LEFT,CSize(120+i*10,90+i*10)); for(int i=0;i<4;++i)f.DockPane(&p[i]); Pump(); Lin(f,p,4);
  for(int k=0;k<STEPS;++k){ Pane&x=p[R(4)]; Pane&y=p[R(4)]; int op=R(TOT); int a=R(4); if(x.IsTabbed()&&(op<75||op>=100&&op<125))op=125; if((x.IsAutoHideMode()&&op<160&&(op<75||op>=92))||(y.IsAutoHideMode()&&(op>=15&&op<45||op>=100&&op<125||op>=155&&op<160)))op=98; int w=100+R(300),h=80+R(200); printf("%d.%d ",s0,k); Guard([&]{
    if(op>=100&&op<125){ printf("%S attach %S\n",(LPCWSTR)x.nm,(LPCWSTR)y.nm); if(&x!=&y&&!(x.IsTabbed()&&x.GetParentTabbedPane()==y.GetParentTabbedPane())){ if(!x.IsFloating())x.FloatPane(CRect(CPoint(200+w/3,100+h/3),CSize(w,h))); CDockablePane*t=0; CDockablePane*r=x.AttachToTabWnd(&y,DM_SHOW,TRUE,&t); printf(" =%d %d",r!=0,t!=0);} }
    else if(op>=125&&op<135){ CBaseTabbedPane*g=x.GetParentTabbedPane(); printf("detach %S\n",(LPCWSTR)x.nm); if(g)printf(" =%d",g->DetachPane(&x)); }
    else if(op>=135&&op<145){ CBaseTabbedPane*g=x.GetParentTabbedPane(); printf("group %S side %c\n",(LPCWSTR)x.nm,an[a]); if(g)printf(" =%d",g->DockToFrameWindow(al[a])); }
    else if(op>=145&&op<150){ CBaseTabbedPane*g=x.GetParentTabbedPane(); printf("group %S float\n",(LPCWSTR)x.nm); if(g&&!g->IsFloating())printf(" =%d",((CPane*)g)->FloatPane(CRect(CPoint(200+w/3,100+h/3),CSize(w,h)))); }
    else if(op>=150&&op<155){ CBaseTabbedPane*g=x.GetParentTabbedPane(); printf("group %S recent\n",(LPCWSTR)x.nm); if(g&&g->IsFloating())printf(" =%d",g->DockToRecentPos()); }
    else if(op>=155&&op<160){ CBaseTabbedPane*g=x.GetParentTabbedPane(); printf("group %S to %S %c\n",(LPCWSTR)x.nm,(LPCWSTR)y.nm,an[a]); CDockablePane*t=y.GetParentTabbedPane()?(CDockablePane*)y.GetParentTabbedPane():&y; if(g&&t!=g&&!y.GetParentMiniFrame())printf(" =%d",g->DockToWindow(t,al[a])); }
    else if(op<15){ printf("%S to side %c\n",(LPCWSTR)x.nm,an[a]); int r=x.DockToFrameWindow(al[a]); printf(" =%d",r);} 
    else if(op<45){ printf("%S to %S %c\n",(LPCWSTR)x.nm,(LPCWSTR)y.nm,an[a]); if(&x!=&y&&!y.IsFloating()){int r=x.DockToWindow(&y,al[a]);printf(" =%d",r);} }
    else if(op<60){ printf("%S float\n",(LPCWSTR)x.nm); if(!x.IsFloating()){int r=x.FloatPane(CRect(CPoint(200+w/3,100+h/3),CSize(w,h)));printf(" =%d",r);} }
    else if(op<75){ printf("%S recent\n",(LPCWSTR)x.nm); if(x.IsFloating()){int r=x.DockToRecentPos();printf(" =%d",r);} }
    else if(op<92){ BOOL v=!x.IsVisible(); printf("%S show %d\n",(LPCWSTR)x.nm,v); x.ShowPane(v,FALSE,FALSE); }
    else if(op<96){ printf("size %d %d\n",600+w,400+h); f.SetWindowPos(0,0,0,600+w,400+h,SWP_NOMOVE|SWP_NOZORDER); }
    else if(op>=160){ CDockablePane*t=x.GetParentTabbedPane()?(CDockablePane*)x.GetParentTabbedPane():&x; BOOL on=!t->IsAutoHideMode(); printf("%S%s autohide %d\n",(LPCWSTR)x.nm,t==&x?"":" group",on); if(!x.GetParentMiniFrame()&&t->IsVisible()&&t->CanAutoHide()||!on){ if(op&1)t->ToggleAutoHide(); else t->SetAutoHideMode(on,t->GetCurrentAlignment()); puts(" ok"); } }
    else if(op<200){ }
    else { puts("recalc"); f.RecalcLayout(); } }); f.RecalcLayout(); Pump(); Lin(f,p,4); }
  f.ShowWindow(SW_HIDE); }
 puts("done"); TerminateProcess(GetCurrentProcess(),0); }
