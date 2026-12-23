#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[299]; const CRect r(10,12,40,31), r2(14,15,70,60); COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); auto&stat=*new RStatus; stat.Create(&fr); fr.SetWindowText(L"Doc - App"); 
 auto&cat=*(RCat*)bar.AddCategory(L"First",0,0); auto&cat2=*(RCat*)bar.AddCategory(L"&Second",0,0); auto&cx=*(RCat*)bar.AddContextCategory(L"Tab",L"Context",5,AFX_CategoryColor_Blue,0,0); bar.ShowCategory(2); 
 auto&pa=*(RPanel*)cat.AddPanel(L"Panel"); auto&pb=*(RPanel*)cat2.AddPanel(L"Panel2"); KnownColors(); AFX_GLOBAL_DATA&g=*GetGlobalData();
 S("tabsframe", c=m.OnDrawRibbonTabsFrame(d,&bar,r)); puts(N(c).c_str()); S("category", m.OnDrawRibbonCategory(d,&cat,r2));
 S("caption", m.OnDrawRibbonCaption(d,&bar,r2,r)); bar.m_dwHideFlags=1; S("tabsframe hidden", c=m.OnDrawRibbonTabsFrame(d,&bar,r)); bar.m_dwHideFlags=0; S("caption hidden", m.OnDrawRibbonCaption(d,&bar,r2,r));
 S("category hidden", m.OnDrawRibbonCategory(d,&cat,r2));
 for(int i=0;i<4;++i){ pa.m_bIsHighlighted=i&1; pa.m_bMenuMode=i>>1; S(FMT("panel hot%d menu%d",i&1,i>>1), c=m.OnDrawRibbonPanel(d,&pa,r2,CRect(20,50,60,58))); puts(N(c).c_str()); S(FMT("panelcap hot%d menu%d",i&1,i>>1), m.OnDrawRibbonPanelCaption(d,&pa,r2)); } S("panel nocap", c=m.OnDrawRibbonPanel(d,&pa,r2,CRect(0,0,0,0)));
 for(int k=0;k<3;++k){ RCat&ct=k==0?cat:k==1?cat2:cx; auto&t=static_cast<RTab&>(ct.m_Tab); t.m_rect=r2; for(int i=0;i<64;++i){ if(i&0x18)continue; Flags(t,i); for(int a=0;a<2;++a){ S(FMT("tab%d active%d %s",k,a,F(i).c_str()), c=m.OnDrawRibbonCategoryTab(d,&t,a)); printf(" -> %s\n",N(c).c_str()); } } Flags(t,0); }
 for(int col=0;col<9;++col){ RCtx x((AFX_RibbonCategoryColor)col); x.m_rect=r2; x.m_pRibbonBar=&bar; S(FMT("ctxcap %d",col), c=m.OnDrawRibbonCategoryCaption(d,&x)); puts(N(c).c_str()); }
 for(int i=0;i<64;++i){ RBtn b; b.m_rect=r; Flags(b,i); b.m_pRibbonBar=&bar; b.m_rectCommand=CRect(10,12,30,31); b.m_rectMenu=CRect(30,12,40,31); for(int k=0;k<4;++k){ b.m_bIsMenuHighlighted=k&1; b.m_bIsCommandHighlighted=k>>1; S(FMT("split fill menuhot%d cmdhot%d %s",k&1,k>>1,F(i).c_str()), c=m.OnFillRibbonButton(d,&b)); if(c!=-1)puts(N(c).c_str()); S(FMT("split border menuhot%d cmdhot%d %s",k&1,k>>1,F(i).c_str()), m.OnDrawRibbonButtonBorder(d,&b)); } }
 for(int i=0;i<64;++i){ RDef b(&pa); b.m_rect=r; Flags(b,i); b.m_pRibbonBar=&bar; b.m_pParent=&cat; S(FMT("default %s",F(i).c_str()), m.OnDrawRibbonDefaultPaneButton(d,&b)); }
 for(int f=0;f<6;++f)for(int i=0;i<16;++i){ RBtn b; b.m_rect=r; Flags(b,i); b.m_pRibbonBar=&bar; b.m_bQuickAccessMode=f==1; b.m_bFloatyMode=f==2; b.m_bIsDefaultMenuLook=f==3; b.m_bForceDrawBorder=f==4; b.m_bShowGroupBorder=f==5; S(FMT("mode%d fill %s",f,F(i).c_str()), c=m.OnFillRibbonButton(d,&b)); if(c!=-1)puts(N(c).c_str()); S(FMT("mode%d border %s",f,F(i).c_str()), m.OnDrawRibbonButtonBorder(d,&b)); }
 for(int i=0;i<16;++i){ REdit b; b.m_rect=r; b.m_rectCommand=CRect(12,14,30,29); b.m_rectMenu=CRect(30,14,38,29); Flags(b,i); b.m_pRibbonBar=&bar; S(FMT("edit fill %s",F(i).c_str()), c=m.OnFillRibbonButton(d,&b)); if(c!=-1)puts(N(c).c_str()); S(FMT("edit border %s",F(i).c_str()), m.OnDrawRibbonButtonBorder(d,&b)); }
 for(int e=0;e<2;++e)for(int i=0;i<16;++i){ RPane b(e); b.m_rect=r; Flags(b,i); S(FMT("statpane ext%d %s",e,F(i).c_str()), c=m.OnDrawRibbonStatusBarPane(d,&stat,&b)); if(c!=-1)puts(N(c).c_str()); }
 DONE }
