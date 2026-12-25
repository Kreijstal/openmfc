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
 using COleControl::m_bModified; using COleControl::QueryDefHandler; bool IsModified(){ return m_bModified; }
};
IMPLEMENT_DYNCREATE(Ctl,COleControl)
Bytes Slurp(IStream*s){ STATSTG t; s->Stat(&t,STATFLAG_NONAME); Bytes b((size_t)t.cbSize.QuadPart); LARGE_INTEGER z={}; s->Seek(z,0,0); ULONG n=0; if(b.size()) s->Read(b.data(),(ULONG)b.size(),&n); return b; }
template<class T> CComPtr<T> Q(Ctl*c){ CComPtr<T> p; c->ExternalQueryInterface(&__uuidof(T),(void**)&p); return p; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0); AfxEnableControlContainer();
 Ctl*c=new Ctl; struct{const IID*i;const char*n;} t[]={{&IID_IDataObject,"IDataObject"},{&IID_IPersistStorage,"IPersistStorage"},{&IID_IViewObject,"IViewObject"},{&IID_IViewObject2,"IViewObject2"},{&IID_IOleCache,"IOleCache"},{&IID_IOleCache2,"IOleCache2"},{&IID_IOleCacheControl,"IOleCacheControl"}};
 for(auto&x:t){ printf("%s %d refs %ld\n",x.n,c->QueryDefHandler(*x.i)!=nullptr,c->m_dwRef); }

 auto ps=Q<IPersistStreamInit>(c); struct Bad: IStream{ int left; int n=0; LONGLONG pos=0; STDMETHODIMP QueryInterface(REFIID,void**p){*p=this;return S_OK;} STDMETHODIMP_(ULONG)AddRef(){return 2;} STDMETHODIMP_(ULONG)Release(){return 1;} STDMETHODIMP Read(void*p,ULONG k,ULONG*r){ printf("  read %lu\n",k); if(left<=0) return E_ACCESSDENIED; memset(p,0,k); if(r)*r=k; left-=k; return S_OK;} STDMETHODIMP Write(const void*,ULONG k,ULONG*r){ printf("  write %lu\n",k); if(r)*r=0; if(left<(int)k) return STG_E_MEDIUMFULL; left-=k; if(r)*r=k; return S_OK;} STDMETHODIMP Seek(LARGE_INTEGER m,DWORD o,ULARGE_INTEGER*r){ printf("  seek %lld %lu\n",m.QuadPart,o); if(r)r->QuadPart=0; return S_OK;} STDMETHODIMP SetSize(ULARGE_INTEGER){puts("  setsize");return S_OK;} STDMETHODIMP CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER*,ULARGE_INTEGER*){return E_FAIL;} STDMETHODIMP Commit(DWORD){puts("  commit");return S_OK;} STDMETHODIMP Revert(){return S_OK;} STDMETHODIMP LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){return S_OK;} STDMETHODIMP UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){return S_OK;} STDMETHODIMP Stat(STATSTG*t,DWORD){puts("  stat"); memset(t,0,sizeof*t); return S_OK;} STDMETHODIMP Clone(IStream**){return E_FAIL;} };
 for(int l:{0,10,100000}){ Bad b; b.left=l; printf("save %d\n",l); printf(" %08lx mod %d\n",ps->Save(&b,TRUE),(int)c->IsModified()); b.left=l; printf("load %d\n",l); Ctl*k=new Ctl; printf(" %08lx\n",Q<IPersistStreamInit>(k)->Load(&b)); }
 TerminateProcess(GetCurrentProcess(),0); }
