#include <afxctl.h>
#include <afxole.h>
#include <afxcoll.h>
#include <cstdio>
#include <initializer_list>
CWinApp app;
static void* watch; static int ret=1; static CMapStringToString feed;
struct Rec:CPropExchange{ Rec(BOOL l,BOOL a=FALSE){m_bLoading=l;m_bAsync=a;m_dwVersion=0x1234;} using CPropExchange::m_dwVersion;
 BOOL ExchangeProp(LPCTSTR n,VARTYPE vt,void*v,const void*d) override { printf("  prop %ls vt %04x v%d d:",n?n:L"(null)",vt,v==watch); if(!d) printf("none"); else switch(vt){ case VT_BSTR: printf("cstr %ls",(LPCTSTR)*(const CString*)d); break; case VT_LPSTR: printf("lpstr %ls",(LPCTSTR)d); break; case VT_I2:printf("%04x",*(WORD*)d);break; case VT_I4:case VT_R4: case 0x8003: case VT_BOOL: printf("%08lx",*(DWORD*)d);break; default: printf("%016llx",*(ULONGLONG*)d);} 
  CString s; if(feed.Lookup(n,s)){ printf(" feed"); switch(vt){ case VT_BSTR:case VT_LPSTR:*(CString*)v=s;break; case VT_R4:*(float*)v=(float)_wtof(s);break; case VT_R8:*(double*)v=_wtof(s);break; case VT_BOOL:*(BOOL*)v=_wtoi(s);break; case VT_I2:*(short*)v=_wtoi(s);break; case VT_I4:*(long*)v=_wtoi(s);break; default: printf("?");} puts(""); return 1;} else if(m_bLoading&&!feed.IsEmpty()&&d){ if(vt==VT_BOOL||vt==VT_R4||vt==VT_I4) memcpy(v,d,4); else if(vt==VT_BSTR) *(CString*)v=*(CString*)d; else if(vt==VT_LPSTR) *(CString*)v=(LPCTSTR)d; else memcpy(v,d,vt==VT_I2?2:8);} 
  printf("\n"); return ret; }
 BOOL ExchangeBlobProp(LPCTSTR n,HGLOBAL*b,HGLOBAL d) override { printf("  blob %ls v%d d%p\n",n?n:L"(null)",b==watch,d); return ret; }
 BOOL ExchangeFontProp(LPCTSTR n,CFontHolder&f,const FONTDESC*d,LPFONTDISP a) override { printf("  font %ls v%d d%p a%p\n",n,&f==watch,d,a); return ret; }
 BOOL ExchangePersistentProp(LPCTSTR n,LPUNKNOWN*p,REFIID i,LPUNKNOWN d) override { printf("  pers %ls v%d iid %08lx d%p\n",n,(void*)p==watch,i.Data1,d); if(getenv("X")) *p=nullptr; return ret; } };
struct FF:CFontHolder{ using CFontHolder::m_pFont; FF():CFontHolder(nullptr){} };
static void F(FF&f){ if(!f.m_pFont){puts("  font none");return;} BSTR n; CY c; BOOL b,i,u,s; short w,cs; f.m_pFont->get_Name(&n);f.m_pFont->get_Size(&c);f.m_pFont->get_Bold(&b);f.m_pFont->get_Italic(&i);f.m_pFont->get_Underline(&u);f.m_pFont->get_Strikethrough(&s);f.m_pFont->get_Weight(&w);f.m_pFont->get_Charset(&cs); printf("  font %ls %lld b%d i%d u%d s%d w%d cs%d\n",n,c.int64,b,i,u,s,w,cs); }
template<class A>static void ex(const char*n,A&&a){ (void)n; try{ a(); }catch(CException*e){ printf("%s throws %s\n",n,e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
#define T(...) do{ printf("%s\n",#__VA_ARGS__); ex("",[&]{ printf("  = %d\n",(__VA_ARGS__)); }); }while(0)

static bool openResult=true;
struct D:CDataPathProperty{ D(COleControl*c):CDataPathProperty(c){} D(LPCTSTR p,COleControl*c):CDataPathProperty(p,c){}
 BOOL Open(COleControl*c,CFileException*e)override{ printf("  open(ctl %d,e%d)\n",c!=nullptr,e!=nullptr); return CDataPathProperty::Open(c,e);} BOOL Open(LPCTSTR p,COleControl*c,CFileException*e)override{ printf("  open(%ls,ctl %d,e%d)\n",p,c!=nullptr,e!=nullptr); return openResult;} BOOL Open(LPCTSTR p,CFileException*e)override{ printf("  open(%ls,e%d)\n",p,e!=nullptr); return openResult;} BOOL Open(CFileException*e)override{ printf("  open(e%d) path %ls ctl %d\n",e!=nullptr,(LPCTSTR)GetPath(),GetControl()!=nullptr); return openResult; }
 void ResetData()override{ puts("  reset"); } void Close()override{ puts("  close"); } void OnLowResource()override{puts("  low");} };
struct Site:IOleClientSite{ STDMETHODIMP QueryInterface(REFIID i,void**p){printf("  site QI %08lx\n",i.Data1); *p=nullptr; if(i==IID_IUnknown||i==IID_IOleClientSite){*p=this;return S_OK;} return E_NOINTERFACE;} STDMETHODIMP_(ULONG)AddRef(){return 2;} STDMETHODIMP_(ULONG)Release(){return 1;} STDMETHODIMP SaveObject(){return S_OK;} STDMETHODIMP GetMoniker(DWORD,DWORD,LPMONIKER*m){puts("  getmon");*m=0;return E_FAIL;} STDMETHODIMP GetContainer(LPOLECONTAINER*m){puts("  getcont");*m=0;return E_FAIL;} STDMETHODIMP ShowObject(){return S_OK;} STDMETHODIMP OnShowWindow(BOOL){return S_OK;} STDMETHODIMP RequestNewObjectLayout(){return S_OK;} } site;
struct Ctl:COleControl{ using COleControl::m_bDataPathPropertiesLoaded; using COleControl::m_dwDataPathVersionToReport; using COleControl::m_pClientSite; using COleControl::m_dwVersionLoaded; using COleControl::m_lReadyState; Ctl(){ SetInitialSize(1,1);} UINT GetUserTypeNameID()override{return 0;} DWORD GetMiscStatus()override{return 0;} HRESULT GetClassID(LPCLSID p)override{*p=CLSID_NULL;return S_OK;} ~Ctl(){} void DoPropExchange(CPropExchange*p)override{ printf("  DoPropExchange load%d async%d ver %lx\n",p->IsLoading(),p->IsAsynchronous(),p->GetVersion()); } };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit(); 
 for(int hc=0;hc<3;hc++) for(int L=0;L<2;L++) for(int A=0;A<2;A++) for(int k=0;k<4;k++) for(int dv=0;dv<3;dv++){ Ctl*c=hc?new Ctl:nullptr; if(hc==2) c->m_pClientSite=&site; D d(L"start",c); Rec q(L,A); q.m_dwVersion=0x30004; ret=k!=1; feed.RemoveAll(); if(k==2) feed[L"P"]=L"new"; if(k==3){feed[L"P"]=L"start"; } openResult=k!=3; feed[L"zz"]=L"";
  if(c){c->m_dwDataPathVersionToReport=0x77; c->m_bDataPathPropertiesLoaded=7;}
  printf("ctl %d load %d async %d k %d dv %d\n",hc,L,A,k,dv); CString df=L"dstr"; ex("e",[&]{int z=dv==0?PX_DataPath(&q,L"P",d):dv==1?PX_DataPath(&q,L"P",d,L"dlit"):PX_DataPath(&q,L"P",d,df); printf("  = %d path %ls",z,(LPCTSTR)d.GetPath());}); if(c) printf(" ver %lx loaded %d rs %ld",c->m_dwDataPathVersionToReport,c->m_bDataPathPropertiesLoaded,c->m_lReadyState); puts(""); if(c){ c->m_pClientSite=nullptr; } }
 TerminateProcess(GetCurrentProcess(),0); }
