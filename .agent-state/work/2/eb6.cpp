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
  static CRect box; 
  auto List=[&](CMFCToolBarButton& b,int w,int h){ CDC d; d.CreateCompatibleDC(nullptr); BITMAPINFO bi{}; bi.bmiHeader={sizeof(BITMAPINFOHEADER),320,-120,1,32}; DWORD* p; HBITMAP bm=CreateDIBSection(0,&bi,0,(void**)&p,0,0); SelectObject(d.m_hDC,bm); SelectObject(d.m_hDC,afxGlobalData.fontRegular.m_hObject); int r=b.OnDrawOnCustomizeList(&d,CRect(3,4,3+w,4+h),0); GdiFlush(); DWORD c=afxGlobalData.clrBarShadow; c=((c&255)<<16)|(c&0xff00)|(c>>16); CRect x(999,999,0,0); for(int i=0;i<320*120;i++) if((p[i]&0xffffff)==c){int X=i%320,Y=i/320; if(X<x.left)x.left=X;if(X>=x.right)x.right=X+1;if(Y<x.top)x.top=Y;if(Y>=x.bottom)x.bottom=Y+1;} DeleteDC(d.Detach()); DeleteObject(bm); std::printf(" w%d h%d ->%d box %s;",w,h,r,x.right?R(x):"-"); };
  for(LPCWSTR s:{L"",L"Label",L"A rather long label for this box"}) { n.m_strText=s; CMFCToolBarButton b(9,-1,s); P("'%ls'",s); for(int w:{5,20,30,33,34,35,36,37,38,40,60,61,62,63,64,65,66,67,68,69,70,100,200,300}) { List(b,w,22); List(n,w,22); P(""); } for(int h:{1,3,4,5,6,50}) List(n,200,h); P(""); }
  for(CSize m:{CSize(24,24),CSize(8,8)}) { CSize o=Img::m_sizeMenuImage; Img::m_sizeMenuImage=m; n.m_strText=L""; CMFCToolBarButton b(9,-1,L""); List(b,200,22);List(n,200,22);P(""); Img::m_sizeMenuImage=o; }
  P("--virt"); { Cp x(5,0); x.OnAddToCustomizePage(); Cp& y=*new Cp(6,0); y.m_strText=L"Label"; y.m_bTextBelow=1; bar.InsertButton(&y); bar.AdjustLayout(); Pix("border",[&](CDC*d){y.OnDraw(d,y.m_rect,nullptr,1,0,0,1,1);}); Pix("border hot",[&](CDC*d){y.m_bIsHotEdit=1; y.OnDraw(d,y.m_rect,nullptr,1,0,0,1,1);}); }
  Done();
}
