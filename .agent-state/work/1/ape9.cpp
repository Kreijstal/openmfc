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

CComPtr<IStorage> Stg(){ CComPtr<IStorage> g; StgCreateDocfile(0,STGM_CREATE|STGM_READWRITE|STGM_SHARE_EXCLUSIVE|STGM_DELETEONRELEASE,0,&g); return g; }
ULONG Refs(IUnknown*g){ g->AddRef(); return g->Release(); }
void List(IStorage*g){ CComPtr<IEnumSTATSTG> en; g->EnumElements(0,0,0,&en); STATSTG e; while(en->Next(1,&e,0)==S_OK) printf(" [%S %llu]",e.pwcsName,e.cbSize.QuadPart); puts(""); }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0); AfxEnableControlContainer();
 const char*scripts[]={"DDD","ID","NDD","NNDD","NnDD","NSD","ND_SDSD","_DSDSDSD","NCDSDCD","NcD","NHDND","SD","sDsD","_sD","_SDCD","LD","_LD","_LDSDcD","_NSDCDcDHD","kD_SD","kNSCDcD","kNsCDcDSD","NHSD","HD","cD","CD","_NtDtD"};
 for(auto sc:scripts){ Ctl*c=new Ctl; auto pg=Q<IPersistStorage>(c); auto ps=Q<IPersistStreamInit>(c); auto g=Stg(), g2=Stg(); { Ctl*q=new Ctl; Q<IPersistStorage>(q)->Save(g2,FALSE); } printf("== %s (refs %lu)\n",sc,Refs(g));
  for(const char*p=sc;*p;p++){ HRESULT hr=99; switch(*p){ case 'D':hr=pg->IsDirty();break; case 'I':hr=ps->InitNew();break; case 'N':hr=pg->InitNew(g);break; case 'n':hr=pg->InitNew(nullptr);break; case 'S':hr=pg->Save(g,TRUE);break; case 's':hr=pg->Save(g,FALSE);break; case 'C':hr=pg->SaveCompleted(g);break; case 'c':hr=pg->SaveCompleted(nullptr);break; case 'H':hr=pg->HandsOffStorage();break; case 'L':hr=pg->Load(g2);break; case '_':c->m_bModified=FALSE;break; case 't':hr=ps->Save(g?nullptr:nullptr,TRUE);break; case 'k':{auto cache=Q<IOleCache>(c); FORMATETC f={CF_METAFILEPICT,0,1,-1,TYMED_MFPICT}; DWORD k; hr=cache->Cache(&f,0,&k);break;} }
   printf(" %c %08lx mod%d refs %lu %lu",*p,hr,(int)c->IsModified(),Refs(g),Refs(g2)); List(g); } }
 TerminateProcess(GetCurrentProcess(),0); }
