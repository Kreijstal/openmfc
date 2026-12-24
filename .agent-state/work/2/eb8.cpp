#include "ebx.h"
#include "draw.h"
struct Img:CMFCToolBar{ using CMFCToolBar::m_sizeMenuImage; };
struct CB:Bar{ static void Cust(BOOL b){ CMFCToolBar::SetCustomizeMode(b);} };
struct NE:B{ using B::B; BOOL ed=FALSE; BOOL IsEditable() const override { if(log)P("  v IsEditable"); return ed; } };
int main(){
  Frame* f=Start(); 
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  NE& a=*new NE(5,0,ES_AUTOHSCROLL,90); a.ed=TRUE; a.m_strContents=L"text"; bar.InsertButton(&a); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();

  CMFCToolBar::SetHotTextColor((COLORREF)-1);
  P("--listbox"); B n(9,-1,ES_AUTOHSCROLL,90); struct Cp:B{ using B::B; void CopyFrom(const CMFCToolBarButton& s) override { P("  v CopyFrom"); B::CopyFrom(s);} void GetEditBorder(CRect& r) override { B::GetEditBorder(r); r.OffsetRect(3,4);} };
  n.m_strText=L"";for(int w:{20,30,34,36,37,38,40}) { P("w%d",w); Emf([&](CDC*d){ n.OnDrawOnCustomizeList(d,CRect(0,0,w,22),0); }); }
  Cp& y=*new Cp(6,0); y.m_strText=L"Label"; y.m_bTextBelow=1; bar.InsertButton(&y); bar.AdjustLayout(); y.m_rect=CRect(10,5,100,70); y.m_sizeText=CSize(29,13); y.OnMove(); Pix("border",[&](CDC*d){y.OnDraw(d,y.m_rect,nullptr,1,0,0,1,1);}); Pix("border hot",[&](CDC*d){y.m_bIsHotEdit=1; y.OnDraw(d,y.m_rect,nullptr,1,0,0,1,1);});
  Done();
}
