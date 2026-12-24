#include "ebx.h"
#include "draw.h"
struct Img:CMFCToolBar{ using CMFCToolBar::m_sizeMenuImage; };
struct CB:Bar{ static void Cust(BOOL b){ CMFCToolBar::SetCustomizeMode(b);} };
struct NE:B{ using B::B; BOOL ed=FALSE; BOOL IsEditable() const override { if(log)P("  v IsEditable"); return ed; } };
int main(){
  Frame* f=Start(); 
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  NE& a=*new NE(5,0,ES_AUTOHSCROLL,90); a.ed=TRUE; a.m_strContents=L"text"; bar.InsertButton(&a); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();
  B n(9,-1,ES_AUTOHSCROLL,90); n.m_strText=L"Label";
  P("--copy odd"); { CMFCToolBarButton p(3,4,L"plain"); B x(5,0); x.D("x"); B y(5,0,ES_AUTOHSCROLL,20); y.CopyFrom(a); y.D("y from windowed"); y.CopyFrom(y); y.D("self"); a.log=1; a.CopyFrom(n); a.D("a target"); a.CopyFrom(y);}
  P("--serialize"); auto Hex=[](CMemFile& m){ ULONGLONG n=m.GetLength(); BYTE* p=m.Detach(); for(ULONGLONG i=0;i<n;i++) std::printf("%02x ",p[i]); P(""); m.Attach(p,(UINT)n); };
  for(LPCWSTR s:{L"",L"cont"}) { B x(5,2,ES_NUMBER,33); x.m_strContents=s; x.m_strText=L"T"; x.m_uiMenuResID=7; x.m_bIsHotEdit=1; x.m_bHorz=0; x.m_rect=CRect(1,2,3,4); CMemFile m; { CArchive ar(&m,CArchive::store); x.Serialize(ar);} Hex(m); 
    B y; y.log=1; Thr("load",[&]{ CArchive ar(&m,CArchive::load); m.SeekToBegin(); y.Serialize(ar);}); y.D("loaded"); 
    m.SeekToBegin(); NE& w=a; w.log=1; Thr("load",[&]{ CArchive ar(&m,CArchive::load); w.Serialize(ar);}); w.D("loaded win"); Pump(); 
    CMemFile mt; CObject* o=0; { CArchive ar(&mt,CArchive::store); ar.WriteObject((CMFCToolBarEditBoxButton*)&x);} Hex(mt); mt.SeekToBegin(); Thr("obj",[&]{ CArchive ar(&mt,CArchive::load); o=ar.ReadObject(nullptr);}); P("obj %s",o?o->GetRuntimeClass()->m_lpszClassName:"-"); delete o; }
  P("schema %x",RUNTIME_CLASS(CMFCToolBarEditBoxButton)->m_wSchema);
  Done();
}
