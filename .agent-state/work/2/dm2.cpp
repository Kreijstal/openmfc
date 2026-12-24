#include "mfs.h"
struct TB:CMFCToolBar{ const char*n; TB(const char*x):n(x){Names()[this]=x;} };
int main(){ World w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; Mgr&m=w.fr.m(); logging=false;
 auto Zone=[&](int x,int y){ DWORD al=0x77; BOOL o=9; BOOL r=m.IsPointNearDockSite(CPoint(x,y),al,o); printf("  %d,%d: %d %lx %d\n",x,y,r,al,o); };
 CRect r; w.fr.GetWindowRect(r); printf("frame %s client %s outer %s\n",R(r).c_str(),R(m.GetClientAreaBounds()).c_str(),R(m.GetOuterEdgeBounds()).c_str());
 puts("near x"); for(int x:{30,38,40,41,45,50,53,54,55,60,64,68,69,70,71,72,80,535,536,540,550,551,555,556,560,800,820,828,829,830,835,840,843,844,845,850,858,860,861,870}) Zone(x,300); puts("near y"); for(int y:{20,30,41,45,60,62,70,75,77,78,80,90,615,618,620,625,630,634,640,645,650,655,660}) Zone(600,y);
 puts("corner"); Zone(56,72); Zone(843,633); Zone(56,633);
 puts("rects"); struct{int x0,y0,x1,y1;}rs[]={{0,0,100,100},{0,0,300,300},{0,0,500,500},{0,0,2000,2000},{500,500,600,700},{100,100,100,100}}; for(auto&q:rs) for(DWORD al:{DWORD(CBRS_ALIGN_LEFT),DWORD(CBRS_ALIGN_RIGHT),DWORD(CBRS_ALIGN_TOP),DWORD(CBRS_ALIGN_BOTTOM),DWORD(0)}){ CRect x(q.x0,q.y0,q.x1,q.y1); BOOL k=m.AdjustRectToClientArea(x,al); printf("  %s %lx: %d %s\n",R((RECT*)&q).c_str(),al,k,R(x).c_str()); }
 puts("alignbyrect"); for(DWORD al:{DWORD(CBRS_ALIGN_LEFT),DWORD(CBRS_ALIGN_RIGHT),DWORD(CBRS_ALIGN_TOP),DWORD(CBRS_ALIGN_BOTTOM),DWORD(0)}) for(int h:{0,1}) for(int z:{0,1}){ CRect x(10,20,40,80); const CRect by(100,200,300,600); m.AlignByRect(by,x,al,h,z); printf("  %lx %d %d %s\n",al,h,z,R(x).c_str()); }
 logging=true; MF*f=w.Float(a,CRect(300,100,600,400)); { Quiet q; b.ShowPane(0,0,0);} CMFCToolBar tb; { Quiet q; tb.Create(&w.fr,AFX_DEFAULT_TOOLBAR_STYLE,501); Names()[&tb]="tb"; tb.EnableDocking(CBRS_ALIGN_ANY); w.fr.DockPane(&tb); Pump(); }
 printf("bypane tb %d a %d c %d\n",m.CDockingManager::FindDockSiteByPane(&tb)==m.CDockingManager::FindDockSite(CBRS_ALIGN_TOP,TRUE),m.CDockingManager::FindDockSiteByPane(&a)!=0,m.CDockingManager::FindDockSiteByPane(&c)!=0);
 auto V=[&]{ printf("  a%d b%d c%d d%d tb%d frame%d\n",(int)!!a.IsWindowVisible(),(int)!!b.IsWindowVisible(),(int)!!c.IsWindowVisible(),(int)!!d.IsWindowVisible(),(int)!!tb.IsWindowVisible(),(int)!!f->IsWindowVisible()); };
 MF::msgs=true; for(BOOL s:{TRUE,FALSE,FALSE,TRUE,TRUE}){ printf("ShowPanes %d\n",s); m.ShowPanes(s); Pump(); V(); printf("  hidden %d ole %d preview %d\n",m.m_bHiddenForOLE,(int)m.m_lstBarsHiddenForOLE.GetCount(),(int)m.m_lstBarsHiddenInPreview.GetCount()); }
 for(BOOL s:{TRUE,TRUE,FALSE,FALSE}){ printf("Preview %d\n",s); CPrintPreviewState st; m.SetPrintPreviewMode(s,&st); Pump(); V(); printf("  mode %d list %d\n",m.IsPrintPreviewValid(),(int)m.m_lstBarsHiddenInPreview.GetCount()); }
 puts("Preview null"); m.SetPrintPreviewMode(TRUE,0); m.SetPrintPreviewMode(FALSE,0); V();
 puts("delay"); f->SetDelayShow(TRUE); f->ShowWindow(SW_HIDE); m.ShowDelayShowMiniFrames(FALSE); printf("vis %d delay %d\n",f->IsWindowVisible(),f->IsDelayShow()); f->SetDelayShow(TRUE); m.ShowDelayShowMiniFrames(TRUE); printf("vis %d delay %d\n",f->IsWindowVisible(),f->IsDelayShow()); m.ShowDelayShowMiniFrames(FALSE); printf("vis %d delay %d\n",f->IsWindowVisible(),f->IsDelayShow());
 puts("hidden mdi"); m.AddHiddenMDITabbedBar(&a); m.AddHiddenMDITabbedBar(&a); m.AddHiddenMDITabbedBar(&b); printf("%d\n",(int)m.m_lstHiddenMDITabbedBars.GetCount()); m.RemoveHiddenMDITabbedBar(&a); printf("%d\n",(int)m.m_lstHiddenMDITabbedBars.GetCount());
 Done(); }
