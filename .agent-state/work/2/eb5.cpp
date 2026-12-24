#include "ebx.h"
#include "draw.h"
struct Img:CMFCToolBar{ using CMFCToolBar::m_sizeMenuImage; };
struct CB:Bar{ static void Cust(BOOL b){ CMFCToolBar::SetCustomizeMode(b);} };
struct NE:B{ using B::B; BOOL ed=FALSE; BOOL IsEditable() const override { if(log)P("  v IsEditable"); return ed; } };
int main(){
  Frame* f=Start(); 
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  NE& a=*new NE(5,0,ES_AUTOHSCROLL,90); a.ed=TRUE; a.m_strContents=L"text"; bar.InsertButton(&a); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();
  P("--pixels"); a.m_strText=L"Label"; a.m_bTextBelow=1;
  { CClientDC dc(&bar); dc.SelectObject(&afxGlobalData.fontRegular); a.OnCalculateSize(&dc,CSize(23,22),1); P("ts %d,%d",a.m_sizeText.cx,a.m_sizeText.cy);} 
  for(CRect m:{CRect(10,5,100,43),CRect(20,0,120,60)}) for(CSize ts:{a.m_sizeText,CSize(20,30),CSize(0,0)}) { a.m_rect=m; a.m_sizeText=ts; a.OnMove(); for(CRect rc:{CRect(10,5,100,43),CRect(30,10,70,80),CRect(0,0,20,20)}) { P("m %s ts %d,%d rc %s win %s",R(m),ts.cx,ts.cy,R(rc),R(In(&bar,a.m_pWndEdit->m_hWnd))); Pix("t",[&](CDC*d){a.OnDraw(d,rc,nullptr,1,0,0,1,1);}); } }
  a.m_rect=CRect(10,5,100,43); a.OnCalculateSize(CDC::FromHandle(::GetDC(bar.m_hWnd)),CSize(23,22),1); a.OnMove();
  for(LPCWSTR s:{L"A long label that wraps to several lines",L"A && &B\nC",L"\ttab"}) { a.m_strText=s; Pix("text",[&](CDC*d){a.OnDraw(d,a.m_rect,nullptr,1,0,0,1,1);}); }
  a.m_strText=L"Label"; P("hotcolor"); CMFCToolBar::SetHotTextColor(RGB(200,1,2)); for(int hl=0;hl<2;hl++)for(int he=0;he<2;he++)for(int dis=0;dis<2;dis++)for(int cu=0;cu<2;cu++) for(int ed=0;ed<2;ed++){ a.ed=ed; a.m_bIsHotEdit=he; a.m_nStyle=dis?TBBS_DISABLED:0; std::printf("hl%d he%d dis%d cust%d ed%d",hl,he,dis,cu,ed); Pix("c",[&](CDC*d){a.OnDraw(d,a.m_rect,nullptr,1,cu,hl,1,1);}); }
  CMFCToolBar::SetHotTextColor((COLORREF)-1); a.m_bIsHotEdit=0;a.m_nStyle=0;a.ed=1;
  P("--list"); B n(9,-1,ES_AUTOHSCROLL,90); n.m_strText=L"Label";
  for(LPCWSTR s:{L"",L"Label",L"A rather long label for this box"}) for(int w:{20,60,200,300}) { n.m_strText=s; P("list '%ls' %d",s,w); Pix("l",[&](CDC*d){P("->%d",n.OnDrawOnCustomizeList(d,CRect(3,4,3+w,26),0));}); }
  n.m_strText=L"Label"; n.m_strTextCustom=L"Custom text"; Pix("custom",[&](CDC*d){P("->%d",n.OnDrawOnCustomizeList(d,CRect(3,4,203,26),0));});  n.m_strTextCustom=L"";
  for(CSize m:{CSize(24,24),CSize(8,8)}) { CSize o=Img::m_sizeMenuImage; Img::m_sizeMenuImage=m; Pix("menu size",[&](CDC*d){P("->%d",n.OnDrawOnCustomizeList(d,CRect(3,4,203,26),0));}); Img::m_sizeMenuImage=o; }
  { CMFCToolBarButton b(9,-1,L"Label"); Pix("base",[&](CDC*d){P("->%d",b.OnDrawOnCustomizeList(d,CRect(3,4,203,26),0));}); }
  P("--customize"); a.log=1; P("on"); CB::Cust(TRUE); a.D("cust"); bar.AdjustLayout(); a.D("cust2"); for(int ed=0;ed<2;ed++)for(int d=0;d<2;d++){ a.ed=ed; P("ed%d dis%d",ed,d); a.SetStyle(d?TBBS_DISABLED:0); P("enabled %d",a.m_pWndEdit->IsWindowEnabled()); } P("click %d",a.OnClick(&bar,0)); P("notify %d",a.NotifyCommand(EN_UPDATE)); a.SetContents(L"incust"); CRect u;
   { Bar b2; b2.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,509); auto*x=new NE(5,0); x->log=1; b2.InsertButton(x); x->D("x"); b2.RemoveButton(0); b2.DestroyWindow(); }
   a.D("before off"); CB::Cust(FALSE); a.D("off"); a.SetStyle(0); a.log=0;
  P("--addpage"); { B x(5,0); x.log=1; x.OnAddToCustomizePage(); x.D("x"); x.m_strContents=L"own"; x.m_iWidth=11; x.m_strText=L"own"; a.m_nStyle=TBBS_DISABLED; a.m_dwdItemData=7; a.m_uiMenuResID=99; a.m_iUserImage=3; x.OnAddToCustomizePage(); x.D("x2");
    B y(88,0); y.m_strContents=L"mine"; y.OnAddToCustomizePage(); y.D("y"); 
    Bar* b3=new Bar; b3->Create(f,AFX_DEFAULT_TOOLBAR_STYLE,503); b3->InsertButton(new CMFCToolBarButton(77,0)); b3->InsertButton(new CMFCToolBarEditBoxButton(77,0,ES_AUTOHSCROLL,44)); B q(77,0); Thr("mixed",[&]{q.OnAddToCustomizePage();}); q.D("q"); 
    Bar* b4=new Bar; b4->Create(f,AFX_DEFAULT_TOOLBAR_STYLE,504); b4->InsertButton(new CMFCToolBarButton(78,0)); B r(78,0); Thr("plain",[&]{r.OnAddToCustomizePage();}); r.D("r"); }
  P("--copy odd"); { CMFCToolBarButton p(3,4,L"plain"); B x(5,0); x.D("x"); B y(5,0,ES_AUTOHSCROLL,20); y.CopyFrom(a); y.D("y from windowed"); y.CopyFrom(y); y.D("self"); a.log=1; a.CopyFrom(n); a.D("a target"); a.CopyFrom(y);}
  P("--serialize"); auto Hex=[](CMemFile& m){ ULONGLONG n=m.GetLength(); BYTE* p=m.Detach(); for(ULONGLONG i=0;i<n;i++) std::printf("%02x ",p[i]); P(""); m.Attach(p,(UINT)n); };
  for(LPCWSTR s:{L"",L"cont"}) { B x(5,2,ES_NUMBER,33); x.m_strContents=s; x.m_strText=L"T"; x.m_uiMenuResID=7; x.m_bIsHotEdit=1; x.m_bHorz=0; x.m_rect=CRect(1,2,3,4); CMemFile m; { CArchive ar(&m,CArchive::store); x.Serialize(ar);} Hex(m); 
    B y; y.log=1; Thr("load",[&]{ CArchive ar(&m,CArchive::load); m.SeekToBegin(); y.Serialize(ar);}); y.D("loaded"); 
    m.SeekToBegin(); NE& w=a; w.log=1; Thr("load",[&]{ CArchive ar(&m,CArchive::load); w.Serialize(ar);}); w.D("loaded win"); Pump(); 
    CMemFile mt; CObject* o=0; { CArchive ar(&mt,CArchive::store); ar.WriteObject((CMFCToolBarEditBoxButton*)&x);} Hex(mt); mt.SeekToBegin(); Thr("obj",[&]{ CArchive ar(&mt,CArchive::load); o=ar.ReadObject(nullptr);}); P("obj %s",o?o->GetRuntimeClass()->m_lpszClassName:"-"); delete o; }
  P("schema %x",RUNTIME_CLASS(CMFCToolBarEditBoxButton)->m_wSchema);
  Done();
}
