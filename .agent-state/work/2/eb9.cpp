#include "ebx.h"
#include "draw.h"
struct Img:CMFCToolBar{ using CMFCToolBar::m_sizeMenuImage; };
struct CB:Bar{ static void Cust(BOOL b){ CMFCToolBar::SetCustomizeMode(b);} };
struct NE:B{ using B::B; BOOL ed=FALSE; BOOL IsEditable() const override { if(log)P("  v IsEditable"); return ed; } };
int main(){
  Frame* f=Start(); 
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  NE& a=*new NE(5,0,ES_AUTOHSCROLL,90); a.ed=TRUE; a.m_strContents=L"text"; bar.InsertButton(&a); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();

  struct Cp:B{ using B::B; CPoint o,p; void GetEditBorder(CRect& r) override { B::GetEditBorder(r); r.left+=o.x;r.top+=o.y;r.right+=p.x;r.bottom+=p.y; } };
  Cp& y=*new Cp(6,0); y.m_strText=L"Label"; y.m_bTextBelow=1; bar.InsertButton(&y); bar.AdjustLayout(); P("below %d text %ls",y.m_bTextBelow,(LPCWSTR)y.m_strText); y.m_bTextBelow=1;y.m_strText=L"Label"; a.m_strText=L"Label"; a.m_bTextBelow=1; a.m_sizeText=CSize(29,13); a.m_rect=CRect(10,5,100,43);a.OnMove(); auto T=[&](const char*n,B& y,CRect rc){ P("win %s ts %d,%d",R(In(&bar,y.m_pWndEdit->m_hWnd)),y.m_sizeText.cx,y.m_sizeText.cy); Pix(n,[&](CDC*d){y.OnDraw(d,rc,nullptr,1,0,0,1,1);}); };
  T("a",a,a.m_rect); a.m_rect.bottom=70; a.OnMove(); T("a70",a,a.m_rect); y.m_rect=a.m_rect; y.m_sizeText=a.m_sizeText; y.OnMove(); T("y70",y,y.m_rect); y.m_rect.bottom=43; y.OnMove(); T("y43",y,y.m_rect);
  for(CPoint o:{CPoint(0,0),CPoint(4,0),CPoint(0,4)}) for(CPoint p:{CPoint(0,0),CPoint(4,0),CPoint(0,4),CPoint(0,-9)}) { y.o=o;y.p=p; P("%d,%d %d,%d",o.x,o.y,p.x,p.y); T("border",y,y.m_rect); }
  a.m_strContents=L"zzz"; CMemFile m; { CArchive ar(&m,CArchive::store); a.Serialize(ar);} P("after store '%ls' len %d",(LPCWSTR)a.m_strContents,(int)m.GetLength()); B x(55,0); x.m_strContents=L"qq"; { CArchive ar(&m,CArchive::store); x.Serialize(ar);} P("after store '%ls'",(LPCWSTR)x.m_strContents);
  Done();
}
