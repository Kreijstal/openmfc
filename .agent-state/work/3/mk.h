#include <initializer_list>
#include <afxwin.h>
#include <afxole.h>
#include <afxdisp.h>
#include <urlmon.h>
#include <stdio.h>
#include <string>
#define P(...) printf(__VA_ARGS__)
inline const char* nm(REFIID i){ static char b[64]; if(i==IID_IUnknown)return"IUnknown"; if(i==IID_IStream)return"IStream"; if(i==IID_IMoniker)return"IMoniker"; if(i==IID_ISequentialStream)return"ISeq"; if(i==__uuidof(IBindHost))return"IBindHost"; if(i==IID_IServiceProvider)return "ISP"; if(i==IID_IBindStatusCallback)return"IBSC"; if(i==IID_IPersistStream)return"IPS"; if(i==IID_IPersist)return"IP"; if(i==IID_IMarshal)return"IMarshal"; sprintf(b,"%08lx-%04x",i.Data1,i.Data2); return b; }
struct LS:IStream{ long r=1; IStream*s; bool log=true; HRESULT hstat=S_OK,hcommit=S_OK,hread=S_OK; LS(){CreateStreamOnHGlobal(0,TRUE,&s);} 
 STDMETHODIMP QueryInterface(REFIID i,void**p){P("   st QI %s\n",nm(i)); if(i==IID_IUnknown||i==IID_IStream||i==IID_ISequentialStream){*p=this;++r;return S_OK;} *p=0;return E_NOINTERFACE;}
 STDMETHODIMP_(ULONG) AddRef(){if(log)P("   st AddRef\n");return ++r;} STDMETHODIMP_(ULONG) Release(){if(log)P("   st Release\n");return --r;}
 STDMETHODIMP Read(void*p,ULONG n,ULONG*g){P("   st Read %lu %d\n",n,g!=0); if(hread)return hread; return s->Read(p,n,g);} STDMETHODIMP Write(const void*p,ULONG n,ULONG*g){P("   st Write %lu\n",n);return s->Write(p,n,g);}
 STDMETHODIMP Seek(LARGE_INTEGER a,DWORD b,ULARGE_INTEGER*c){P("   st Seek %lld %lu\n",a.QuadPart,b);return s->Seek(a,b,c);} STDMETHODIMP SetSize(ULARGE_INTEGER a){P("   st SetSize\n");return s->SetSize(a);}
 STDMETHODIMP CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER*,ULARGE_INTEGER*){return E_NOTIMPL;} STDMETHODIMP Commit(DWORD f){P("   st Commit %lu\n",f);return hcommit;} STDMETHODIMP Revert(){P("   st Revert\n");return S_OK;}
 STDMETHODIMP LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){return E_NOTIMPL;} STDMETHODIMP UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){return E_NOTIMPL;}
 STDMETHODIMP Stat(STATSTG*t,DWORD f){P("   st Stat %lu\n",f); if(hstat)return hstat; HRESULT h=s->Stat(t,f); if(!(f&1)){t->pwcsName=(LPWSTR)CoTaskMemAlloc(20);wcscpy(t->pwcsName,L"nm");} return h;} STDMETHODIMP Clone(IStream**){return E_NOTIMPL;} };
struct LM:IMoniker{ long r=1; LS st; HRESULT bs=S_OK,bo=E_NOTIMPL; bool nostream=false; bool log=true; IBindCtx*seen=0;
 void bc(IBindCtx*c){ P(" ctx %d",c!=0); if(c){ IBindStatusCallback*o=0; IUnknown*u=0; HRESULT h=c->GetObjectParam((LPOLESTR)L"_BSCB_Holder_",&u); P(" bsc %lx",h); if(u)u->Release(); BIND_OPTS b={sizeof b}; c->GetBindOptions(&b); P(" mode %lx flags %lx tick %lu",b.grfMode,b.grfFlags,b.dwTickCountDeadline);} }
 STDMETHODIMP QueryInterface(REFIID i,void**p){P("   mk QI %s\n",nm(i)); if(i==IID_IUnknown||i==IID_IMoniker||i==IID_IPersistStream||i==IID_IPersist){*p=this;++r;return S_OK;} *p=0;return E_NOINTERFACE;}
 STDMETHODIMP_(ULONG) AddRef(){if(log)P("   mk AddRef\n");return ++r;} STDMETHODIMP_(ULONG) Release(){if(log)P("   mk Release\n");return --r;}
 STDMETHODIMP GetClassID(CLSID*){return E_NOTIMPL;} STDMETHODIMP IsDirty(){return S_FALSE;} STDMETHODIMP Load(IStream*){return E_NOTIMPL;} STDMETHODIMP Save(IStream*,BOOL){return E_NOTIMPL;} STDMETHODIMP GetSizeMax(ULARGE_INTEGER*){return E_NOTIMPL;}
 STDMETHODIMP BindToObject(IBindCtx*c,IMoniker*l,REFIID i,void**p){P("   mk BindToObject %s left %d",nm(i),l!=0);bc(c);P(" out %d\n",*p!=0);*p=0;return bo;}
 STDMETHODIMP BindToStorage(IBindCtx*c,IMoniker*l,REFIID i,void**p){P("   mk BindToStorage %s left %d",nm(i),l!=0);bc(c);P(" out %d\n",*p!=0);if(FAILED(bs)){*p=0;return bs;} if(nostream){*p=0;return bs;} *p=&st;++st.r;return bs;}
 STDMETHODIMP Reduce(IBindCtx*,DWORD,IMoniker**,IMoniker**){return E_NOTIMPL;} STDMETHODIMP ComposeWith(IMoniker*,BOOL,IMoniker**){return E_NOTIMPL;} STDMETHODIMP Enum(BOOL,IEnumMoniker**){return E_NOTIMPL;} STDMETHODIMP IsEqual(IMoniker*o){return o==this?S_OK:S_FALSE;} STDMETHODIMP Hash(DWORD*){return E_NOTIMPL;} STDMETHODIMP IsRunning(IBindCtx*,IMoniker*,IMoniker*){return E_NOTIMPL;} STDMETHODIMP GetTimeOfLastChange(IBindCtx*,IMoniker*,FILETIME*){return E_NOTIMPL;} STDMETHODIMP Inverse(IMoniker**){return E_NOTIMPL;} STDMETHODIMP CommonPrefixWith(IMoniker*,IMoniker**){return E_NOTIMPL;} STDMETHODIMP RelativePathTo(IMoniker*,IMoniker**){return E_NOTIMPL;}
 STDMETHODIMP GetDisplayName(IBindCtx*c,IMoniker*l,LPOLESTR*o){P("   mk GetDisplayName ctx %d\n",c!=0);*o=(LPOLESTR)CoTaskMemAlloc(40);wcscpy(*o,L"my:moniker");return S_OK;} STDMETHODIMP ParseDisplayName(IBindCtx*,IMoniker*,LPOLESTR,ULONG*,IMoniker**){return E_NOTIMPL;} STDMETHODIMP IsSystemMoniker(DWORD*d){P("   mk IsSys\n");*d=0;return S_FALSE;} };
struct LH:IBindHost{ long r=1; IMoniker*m; HRESULT hc=S_OK,hs=S_OK; LH(IMoniker*k):m(k){} STDMETHODIMP QueryInterface(REFIID i,void**p){P("   bh QI %s\n",nm(i));*p=0;return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){P("   bh AddRef\n");return ++r;} STDMETHODIMP_(ULONG) Release(){P("   bh Release\n");return --r;}
 STDMETHODIMP CreateMoniker(LPOLESTR n,IBindCtx*b,IMoniker**p,DWORD d){P("   bh CreateMoniker %ls ctx %d res %lu out %d\n",n,b!=0,d,*p!=0); *p=0; if(FAILED(hc))return hc; *p=m; if(m)m->AddRef(); return hc;}
 STDMETHODIMP MonikerBindToStorage(IMoniker*k,IBindCtx*b,IBindStatusCallback*c,REFIID i,void**p){P("   bh BindToStorage mk %d ctx %d bsc %d %s\n",k==m,b!=0,c!=0,nm(i)); *p=0; if(FAILED(hs))return hs; if(!m)return S_OK; LS*s=&((LM*)m)->st; *p=s; s->r++; return hs;}
 STDMETHODIMP MonikerBindToObject(IMoniker*k,IBindCtx*b,IBindStatusCallback*c,REFIID i,void**p){P("   bh BindToObject\n");*p=0;return E_FAIL;} };
struct BSC:IBindStatusCallback{ long r=1; STDMETHODIMP QueryInterface(REFIID i,void**p){P("   bsc QI %s\n",nm(i)); if(i==IID_IUnknown||i==IID_IBindStatusCallback){*p=this;++r;return S_OK;}*p=0;return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){return ++r;} STDMETHODIMP_(ULONG) Release(){return --r;}
 STDMETHODIMP OnStartBinding(DWORD,IBinding*){P("   bsc start\n");return S_OK;} STDMETHODIMP GetPriority(LONG*){return E_NOTIMPL;} STDMETHODIMP OnLowResource(DWORD){return S_OK;} STDMETHODIMP OnProgress(ULONG,ULONG,ULONG,LPCWSTR){return S_OK;} STDMETHODIMP OnStopBinding(HRESULT h,LPCWSTR){P("   bsc stop %lx\n",h);return S_OK;} STDMETHODIMP GetBindInfo(DWORD*,BINDINFO*){return E_NOTIMPL;} STDMETHODIMP OnDataAvailable(DWORD,DWORD,FORMATETC*,STGMEDIUM*){return S_OK;} STDMETHODIMP OnObjectAvailable(REFIID,IUnknown*){return S_OK;} };
struct F:CMonikerFile{ int pb=1; bool cl=true,op=true; using CMonikerFile::Open; using CMonikerFile::Attach; using CMonikerFile::CreateBindContext; using CMonikerFile::CreateBindHost; IMoniker* rawm(){return m_Moniker;} 
 void Close(){if(cl)P("  [Close strm %d mk %d]\n",m_lpStream!=0,GetMoniker()!=0);CMonikerFile::Close();}
 BOOL Open(LPCTSTR u,IBindHost*h,IBindStatusCallback*b,IBindCtx*c,CFileException*e){if(op)P("  [Open5 url %d host %d bsc %d ctx %d err %d]\n",u!=0,h!=0,b!=0,c!=0,e!=0);return CMonikerFile::Open(u,h,b,c,e);}
 BOOL Open(IMoniker*u,IBindHost*h,IBindStatusCallback*b,IBindCtx*c,CFileException*e){if(op)P("  [Open5 mk %d host %d bsc %d ctx %d err %d]\n",u!=0,h!=0,b!=0,c!=0,e!=0);return CMonikerFile::Open(u,h,b,c,e);}
 BOOL Open(LPCTSTR u,CFileException*e){return CMonikerFile::Open(u,e);} BOOL Open(IMoniker*u,CFileException*e=0){return CMonikerFile::Open(u,e);}
 BOOL PostBindToStream(CFileException*e){P("  [Post strm %d mk %d err %d]\n",m_lpStream!=0,GetMoniker()!=0,e!=0); if(pb==0)return FALSE; if(pb==2)AfxThrowFileException(5,7,L"x"); BOOL r=CMonikerFile::PostBindToStream(e); P("  [Post -> %d]\n",r); return r;}
 };
inline void ex(CFileException&e,const char*w){P("%s cause %d os %lx name '%ls'\n",w,e.m_cause,e.m_lOsError,(LPCWSTR)e.m_strFileName); e.m_cause=77;e.m_lOsError=88;e.m_strFileName=L"old";}
