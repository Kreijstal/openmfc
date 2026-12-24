#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); const CRect r(20,12,75,34), r2(14,15,70,60); char n[199]; COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(0,0,300,200)); 
 const char*sn[]={"3d","flat","shared","scroll","onenote","vs2005","round","roundscroll"}; Tabs* t[8][2]; for(int s=0;s<8;++s)for(int l=0;l<2;++l){ t[s][l]=&MakeTabs(&fr,s,l); t[s][l]->fixed=1; t[s][l]->area=CRect(17,l?0:12,217,l?30:40); } KnownColors();
 for(int s=0;s<8;++s)for(int l=0;l<2;++l){ Tabs&w=*t[s][l]; std::string q=std::string(sn[s])+(l?" top":" bottom");
  S(FMT("area %s",q.c_str()), m.OnEraseTabsArea(d,r,&w));
  { COLORREF v[6]; for(int i=0;i<6;++i)v[i]=i; CBrush*f=0,*b=0; m.GetTabFrameColors(&w,v[0],v[1],v[2],v[3],v[4],v[5],f,b); LOGBRUSH x={},y={}; if(f)f->GetLogBrush(&x); if(b)b->GetLogBrush(&y); printf("colors %s []\n  %s %s %s %s %s %s | %s %s\n",q.c_str(),N(v[0]).c_str(),N(v[1]).c_str(),N(v[2]).c_str(),N(v[3]).c_str(),N(v[4]).c_str(),N(v[5]).c_str(),f?N(x.lbColor).c_str():"null",b?N(y.lbColor).c_str():"null"); }
  S(FMT("frame %s",q.c_str()), printf("ret %d ",m.OnEraseTabsFrame(d,r,&w)));
  for(int i=0;i<3;++i)for(int a=0;a<2;++a){ S(FMT("tab %s %d active%d",q.c_str(),i,a), m.OnDrawTab(d,r,i,a,&w)); CBrush b(RGB(3,33,3)); S(FMT("filltab %s %d active%d",q.c_str(),i,a), m.OnFillTab(d,r,&b,i,a,&w)); 
   S(FMT("content %s %d active%d",q.c_str(),i,a), m.OnDrawTabContent(d,r,i,a,&w,-1)); S(FMT("contentc %s %d active%d",q.c_str(),i,a), m.OnDrawTabContent(d,r,i,a,&w,RGB(9,9,99))); }
  for(int v=0;v<2;++v){ CBrush b(RGB(3,33,3)); CPen p(PS_SOLID,1,RGB(6,66,6)); S(FMT("resize %s vert%d",q.c_str(),v), m.OnDrawTabResizeBar(d,&w,v,r,&b,&p)); }
 }
 DONE }
