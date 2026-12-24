#include "o3.h"
CWinApp theApp;
struct TB:CMFCRibbonBaseElement{ AFX_RibbonCategoryColor color=AFX_CategoryColor_None; BOOL trunc=0; int full=0; CSize GetRegularSize(CDC*)override{return CSize(0,0);} void OnDraw(CDC*)override{} void P(CRect r){SetRect(r);} void RB(CMFCRibbonBar*b){m_pRibbonBar=b;} void* RBg(){return m_pRibbonBar;} using CMFCRibbonBaseElement::m_pParent; };
struct Bar:CMFCRibbonBar{ void Hide(DWORD f){m_dwHideFlags=f;} void Trunc(int r){m_nTabTruncateRatio=r;} };
struct M:M3{ COLORREF RibbonCategoryColorToRGB(AFX_RibbonCategoryColor c)override{ printf(" color %d\n",(int)c); return M3::RibbonCategoryColorToRGB(c);} };
int main(){ Start(); M m; m.Mark(); Setup(m); Bar a,b; auto*ca=a.AddContextCategory(L"C",L"T",20,AFX_CategoryColor_Red,0,0); TB t; t.P(CRect(10,10,40,30)); t.color=AFX_CategoryColor_Green; a.Trunc(50); b.Trunc(100);
 auto show=[&](const char*n){ printf("%s: parent=%d bar=%d top=%d member=%d\n",n,t.GetParentCategory()==ca,t.GetParentRibbonBar()==&a?1:t.GetParentRibbonBar()==&b?2:t.GetParentRibbonBar()!=0?9:0,t.GetTopLevelRibbonBar()==&a?1:t.GetTopLevelRibbonBar()==&b?2:0,t.RBg()==&a?1:t.RBg()==&b?2:0);
  Guard([&]{ Can c; COLORREF r=m.OnDrawRibbonCategoryTab(&c,(CMFCRibbonTab*)&t,1); printf(" line %s ret %s\n",N(c.At(39,20)).c_str(),N(r).c_str()); }); };
 t.SetParentCategory(ca); show("category"); t.RB(&b); show("other bar"); t.SetParentCategory(0); show("no category"); t.RB(0); show("nothing"); t.RB(&a); t.SetParentCategory(ca); a.Hide(1); show("hidden"); a.Hide(2); show("hidden 2"); a.Hide(3); show("hidden 3"); puts("END"); Quit(); }
