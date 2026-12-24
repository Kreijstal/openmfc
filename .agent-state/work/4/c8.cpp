#include "rib.h"
TheApp app;
struct RPM:CMFCRibbonPanelMenu{};
int main(){ START; static M m; Watch(&m); char n[299]; const CRect r2(14,15,170,90); COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,600,300)); auto&bar=*new RBar; bar.Create(&fr); 
 auto&cat=*(RCat*)bar.AddCategory(L"First",0,0); auto&cat2=*(RCat*)bar.AddCategory(L"&Second",0,0); auto&cx=*(RCat*)bar.AddContextCategory(L"Tab",L"Context",5,AFX_CategoryColor_Blue,0,0); bar.ShowCategory(2); auto&pa=*(RPanel*)cat.AddPanel(L"Panel",LoadIcon(0,IDI_APPLICATION)); fr.RecalcLayout(); KnownColors();
 for(RCat*k:{&cat,&cat2,&cx}){ static_cast<RTab&>(k->m_Tab).m_rect=CRect(50,2,90,15); S(FMT("category %d",k==&cat?0:k==&cat2?1:2), m.OnDrawRibbonCategory(d,k,r2)); static_cast<RTab&>(k->m_Tab).m_rect=CRect(5,2,90,15); S(FMT("category low %d",k==&cat?0:k==&cat2?1:2), m.OnDrawRibbonCategory(d,k,r2)); static_cast<RTab&>(k->m_Tab).m_rect=CRect(100,2,200,15); S(FMT("category high %d",k==&cat?0:k==&cat2?1:2), m.OnDrawRibbonCategory(d,k,r2)); }
 bar.SetActiveCategory(&cat2); S("category cat2 active", m.OnDrawRibbonCategory(d,&cat2,r2)); S("category 2 active", m.OnDrawRibbonCategory(d,&cat,r2));
 for(int tr:{0,1,30,100}){ bar.m_nTabTruncateRatio=tr; RTab&t=static_cast<RTab&>(cat.m_Tab); t.m_rect=CRect(10,5,60,30); for(int i=0;i<4;++i){ Flags(t,i&1); S(FMT("tab ratio%d hot%d act%d",tr,i&1,i>>1), c=m.OnDrawRibbonCategoryTab(d,&t,i>>1)); } }
 for(int k=0;k<4;++k){ HICON ic=k&1?LoadIcon(0,IDI_WARNING):0; struct D2:RDef{ using CMFCRibbonDefaultPanelButton::m_hIcon; using CMFCRibbonDefaultPanelButton::m_strText; D2(CMFCRibbonPanel*p):RDef(p){} }; D2 b(&pa); b.m_hIcon=ic; b.SetText(k&2?L"Panel name":L""); b.m_pRibbonBar=&bar; b.m_pParent=&cat;
  for(CRect r:{CRect(10,12,40,31),CRect(10,12,70,92),CRect(20,5,80,75)}) for(int i=0;i<8;++i){ Flags(b,i==0?0:i==1?1:i==2?3:i==3?16:i==4?4:i==5?8:i==6?17:32); b.m_rect=r; S(FMT("default icon%d text%d r%d,%d %s",k&1,k>>1,r.right-r.left,r.bottom-r.top,F(i==0?0:i==1?1:i==2?3:i==3?16:i==4?4:i==5?8:i==6?17:32).c_str()), m.OnDrawRibbonDefaultPaneButton(d,&b)); } }
 DONE }
