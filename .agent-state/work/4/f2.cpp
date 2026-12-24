#include "rib.h"
#include "xpcol.h"
struct XA:CMFCVisualManagerOfficeXP{using CMFCVisualManagerOfficeXP::OnFillHighlightedArea;};
TheApp app;
int main(){ START; const CRect r(10,12,60,41); char n[299]; auto looks=Looks(); auto k=looks[0]; auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr);
 k.m->OnUpdateSystemColors(); Use(k.m); RBtn b; b.m_rect=r; b.m_bIsHighlighted=1; 
 for(int i=0;i<4;++i){ if(i==1)KnownColors(); if(i==2)((XC*)k.m)->Colors(); if(i==3)Watch(k.m); S(FMT("fill %d",i), k.m->OnFillRibbonButton(d,&b)); CBrush br; br.CreateSolidBrush(5); if(i==0)S(FMT("area %d",i), ((XA*)k.m)->OnFillHighlightedArea(d,r,&br,0)); b.m_pRibbonBar=&bar; S(FMT("bar fill %d",i), k.m->OnFillRibbonButton(d,&b)); b.m_pRibbonBar=0; RPanel pa; RCat cat(&bar); }
 DONE }
