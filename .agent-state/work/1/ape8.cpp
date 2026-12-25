#include "ape.h"
#include <random>
CWinApp app;
FONTDESC ds={sizeof(FONTDESC),(LPWSTR)L"MS Shell Dlg",{},700,0,TRUE,FALSE,FALSE};
class Ctl : public COleControl { DECLARE_DYNCREATE(Ctl) public:
 short s=1; long l=2; CString st=L"abc"; BOOL b=TRUE; double d=1.5; HGLOBAL blob=0; CFontHolder font; CPictureHolder pic; CY cy; float f=3; OLE_COLOR col=5; DWORD ver=0x20003; BOOL conv=TRUE; bool ext=true; CString log; LPUNKNOWN unk=nullptr;
 Ctl():font(nullptr){ cy.int64=77; IFont*x=0; ds.cySize.int64=90000; OleCreateFontIndirect(&ds,IID_IFont,(void**)&x); if(x) font.SetFont(x); SetInitialSize(120,60); }
 void DoPropExchange(CPropExchange*p) override { ExchangeVersion(p,ver,conv); if(ext) COleControl::DoPropExchange(p); PX_Short(p,L"s",s,0); PX_Long(p,L"l",l,0); PX_String(p,L"st",st,L"def"); PX_Bool(p,L"b",b,FALSE); PX_Double(p,L"d",d,0.0); PX_Float(p,L"f",f,0.0f); PX_Currency(p,L"cy",cy,cy); PX_Color(p,L"col",col,9); PX_Blob(p,L"blob",blob); PX_Font(p,L"font",font,nullptr); PX_Picture(p,L"pic",pic); PX_IUnknown(p,L"unk",unk,IID_IUnknown); }
 void OnResetState() override { printf("  OnResetState\n"); COleControl::OnResetState(); }
 HRESULT GetClassID(LPCLSID c) override { *c=CLSID{0x11223344,1,2,{1,2,3,4,5,6,7,8}}; return S_OK; } UINT GetUserTypeNameID() override { return 0; } DWORD GetMiscStatus() override { return 0; }
 void Show(const char*n){ int cx,cy2; GetControlSize(&cx,&cy2); printf("%s: s%d l%ld '%S' b%d d%g f%g cy%lld col%lx blob%d font%d pic%d mod%d ver%lx size %dx%d cap '%S'\n",n,s,l,st.GetString(),b,d,f,cy.int64,col,blob?(int)GlobalSize(blob):-1,font.m_pFont!=0,pic.GetType(),(int)IsModified(),0ul,cx,cy2,InternalGetText().GetString()); }
 using COleControl::m_bModified; bool IsModified(){ return m_bModified; }
};
IMPLEMENT_DYNCREATE(Ctl,COleControl)
Bytes Slurp(IStream*s){ STATSTG t; s->Stat(&t,STATFLAG_NONAME); Bytes b((size_t)t.cbSize.QuadPart); LARGE_INTEGER z={}; s->Seek(z,0,0); ULONG n=0; if(b.size()) s->Read(b.data(),(ULONG)b.size(),&n); return b; }
template<class T> CComPtr<T> Q(Ctl*c){ CComPtr<T> p; c->ExternalQueryInterface(&__uuidof(T),(void**)&p); return p; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0); AfxEnableControlContainer();
 for(int m=0;m<4;m++){ Ctl*c=new Ctl; auto pg=Q<IPersistStorage>(c); auto ps=Q<IPersistStreamInit>(c); CComPtr<IStorage> g; StgCreateDocfile(0,STGM_CREATE|STGM_READWRITE|STGM_SHARE_EXCLUSIVE|STGM_DELETEONRELEASE,0,&g);
  CComPtr<IStream> s; CreateStreamOnHGlobal(0,TRUE,&s); if(m&1) ps->Save(s,TRUE); printf("m%d mod %d\n",m,(int)c->IsModified()); 
  if(m&2){ auto cache=Q<IOleCache>(c); FORMATETC f={CF_METAFILEPICT,0,1,-1,TYMED_MFPICT}; DWORD k; printf("cache %08lx\n",cache?cache->Cache(&f,0,&k):-1); printf("dirty %08lx\n",pg->IsDirty()); }
  printf("initnew %08lx mod %d dirty %08lx/%08lx\n",pg->InitNew(g),(int)c->IsModified(),pg->IsDirty(),ps->IsDirty()); printf("again %08lx mod %d\n",pg->InitNew(g),(int)c->IsModified()); printf("null %08lx mod %d dirty %08lx\n",pg->InitNew(nullptr),(int)c->IsModified(),pg->IsDirty()); printf("load null %08lx save null %08lx\n",pg->Load(nullptr),pg->Save(nullptr,FALSE)); c->m_bModified=FALSE; printf("save clean %08lx dirty %08lx\n",pg->Save(g,TRUE),pg->IsDirty()); ps->InitNew(); printf("ps init mod %d\n",(int)c->IsModified());
  CComPtr<IEnumSTATSTG> en; g->EnumElements(0,0,0,&en); STATSTG e; while(en->Next(1,&e,0)==S_OK) printf(" elem '%S' type %lu size %llu\n",e.pwcsName,e.type,e.cbSize.QuadPart); }
 // stream position after failing save/load
 TerminateProcess(GetCurrentProcess(),0); }
