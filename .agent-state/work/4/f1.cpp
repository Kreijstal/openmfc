#include "rib.h"
#include "xpcol.h"
TheApp app;
int main(){ START; const CRect r(10,12,60,41); char n[299]; COLORREF c; auto looks=Looks(); looks.pop_back();
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); 
 for(auto&k:looks){ k.m->OnUpdateSystemColors(); } KnownColors(); for(auto&k:looks){ ((XC*)k.m)->Colors(); Watch(k.m); }
 for(auto&k:looks){ Use(k.m); auto&m=*k.m;
 auto show=[&](const char*w,std::string q,DrawFn fn){ c=0x77; char t[299]; sprintf(t,"%s %s %s",k.n,w,q.c_str()); Show(t,fn); if(c!=0x77)printf(" ret %s\n",N(c).c_str()); };
 for(int i=0;i<64;++i){ std::string q=F(i);
  for(int v=0;v<7;++v){ RBtn b; b.m_rect=r; Flags(b,i); b.m_bIsMenuHighlighted=v==2||v==4; b.m_bIsCommandHighlighted=v==1||v==5; if(v){ b.m_bMenuOnBottom=v>3; b.m_rectCommand=v>3?CRect(10,12,60,30):CRect(10,12,45,41); b.m_rectMenu=v>3?CRect(10,30,60,41):CRect(45,12,60,41); } if(v==6){ b.m_bIsDefaultCommand=0; } char w[50];
   sprintf(w,"fill v%d",v); show(w,q,[&](CDC*d){c=m.OnFillRibbonButton(d,&b);}); sprintf(w,"border v%d",v); show(w,q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&b);}); }
  { REdit b; b.m_rect=r; b.m_rectCommand=CRect(20,14,50,39); b.m_rectMenu=CRect(50,14,58,39); Flags(b,i); show("efill",q,[&](CDC*d){c=m.OnFillRibbonButton(d,&b);}); show("eborder",q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&b);}); }
  { RIcon ic; ic.m_rect=r; Flags(ic,i); show("ifill",q,[&](CDC*d){c=m.OnFillRibbonButton(d,&ic);}); show("iborder",q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&ic);}); }
  { RPanel pa; RDef b(&pa); b.m_rect=r; Flags(b,i); show("dfill",q,[&](CDC*d){c=m.OnFillRibbonButton(d,&b);}); show("dborder",q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&b);}); }
  { RCapBtn b(SC_CLOSE); b.m_rect=r; Flags(b,i); show("cfill",q,[&](CDC*d){c=m.OnFillRibbonButton(d,&b);}); show("cborder",q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&b);}); }
  { RPane pn; pn.m_rect=r; Flags(pn,i); show("pane",q,[&](CDC*d){c=m.OnDrawRibbonStatusBarPane(d,0,&pn);}); pn.m_bIsExtended=1; show("panex",q,[&](CDC*d){c=m.OnDrawRibbonStatusBarPane(d,0,&pn);}); show("pfill",q,[&](CDC*d){c=m.OnFillRibbonButton(d,&pn);}); show("pborder",q,[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&pn);}); }
  static RCat cat(&bar); auto&sc=static_cast<RScroll&>(cat.m_ScrollLeft); auto&sr=static_cast<RScroll&>(cat.m_ScrollRight); sr.m_rect=r; Flags(sr,i); show("scrollR",q,[&](CDC*d){m.OnDrawRibbonCategoryScroll(d,&sr);}); sc.m_rect=r; Flags(sc,i); show("scroll",q,[&](CDC*d){m.OnDrawRibbonCategoryScroll(d,&sc);}); }
 }
 DONE }
