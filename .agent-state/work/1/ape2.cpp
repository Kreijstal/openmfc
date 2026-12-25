#include "ape.h"
CWinApp app;
struct Obj : IPersistStream, IPersistStreamInit {
  LONG ref=1; bool stream,init; HRESULT hrId=S_OK,hrSave=S_OK,hrLoad=S_OK; int nsave=5; CLSID id={0x11223344,0x5566,0x7788,{1,2,3,4,5,6,7,8}};
  Obj(bool s,bool i):stream(s),init(i){}
  STDMETHODIMP QueryInterface(REFIID i,void**o){ *o=0; const char*n="?"; 
    if(i==IID_IUnknown){*o=(IPersistStream*)this;n="IUnknown";} else if(i==IID_IPersistStream){n="IPersistStream"; if(stream)*o=(IPersistStream*)this;}
    else if(i==IID_IPersistStreamInit){n="IPersistStreamInit"; if(init)*o=(IPersistStreamInit*)this;} else if(i==IID_IPersist) n="IPersist"; else if(i==IID_IPersistStorage) n="IPersistStorage"; else if(i==IID_IPersistPropertyBag) n="IPersistPropertyBag"; else if(i==IID_IPicture) n="IPicture"; else if(i==IID_IDataObject) n="IDataObject"; else if (i==IID_IFont) n="IFont";
    printf("  QI %s\n",n); if(!*o) return E_NOINTERFACE; AddRef(); return S_OK; }
  STDMETHODIMP_(ULONG) AddRef(){return ++ref;} STDMETHODIMP_(ULONG) Release(){return --ref;}
  STDMETHODIMP GetClassID(CLSID*c){ printf("  GetClassID\n"); if(SUCCEEDED(hrId)) *c=id; return hrId; }
  STDMETHODIMP IsDirty(){ printf("  IsDirty\n"); return S_FALSE; }
  STDMETHODIMP Load(IStream*s){ printf("  Load\n"); BYTE b[5]; ULONG n=0; HRESULT h=s->Read(b,5,&n); printf("   read %08lx %lu %.*s\n",h,n,(int)n,b); return hrLoad; }
  STDMETHODIMP Save(IStream*s,BOOL c){ ULONG n=0; HRESULT h=s->Write("hello",nsave,&n); printf("  Save clear %d %08lx %lu\n",c,h,n); return hrSave; }
  STDMETHODIMP GetSizeMax(ULARGE_INTEGER*n){ printf("  GetSizeMax\n"); n->QuadPart=5; return S_OK; }
  STDMETHODIMP InitNew(){ printf("  InitNew\n"); return S_OK; }
};
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(nullptr);
  for(int fl:{0,1,0x80,0xfe,0xff}) for(int n:{17,8,1,0}) for(int k=0;k<3;k++){ Bytes b(n,0); if(n) b[0]=(BYTE)fl; Obj o(1,1),d(1,1); IUnknown*u=k==0?nullptr:(IPersistStream*)&o; printf("load null %x %d %d\n",fl,n,k); Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,k==2?(IPersistStream*)&d:nullptr)); }); printf("  u %d refs %ld %ld\n",u==0?0:u==(IPersistStream*)&d?2:u==(IPersistStream*)&o?1:3,o.ref,d.ref); }
  { Bytes b(24,0x31); b[0]=0; for(int k=0;k<2;k++){ Obj d(1,1); IUnknown*u=0; printf("unknown class\n"); Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,k?(IPersistStream*)&d:0)); }); printf("  u %d refs %ld\n",u!=0,d.ref);} }
  // class factory
  struct Fac: IClassFactory { Obj*o; HRESULT hr=S_OK; STDMETHODIMP QueryInterface(REFIID i,void**p){*p=0; if(i==IID_IUnknown||i==IID_IClassFactory){*p=this;return S_OK;} return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){return 2;} STDMETHODIMP_(ULONG) Release(){return 1;}
    STDMETHODIMP CreateInstance(IUnknown*,REFIID i,void**p){ *p=0; printf("  CreateInstance\n"); if(FAILED(hr)) return hr; return o->QueryInterface(i,p);} STDMETHODIMP LockServer(BOOL){return S_OK;} } fac;
  { Obj o(1,1); fac.o=&o; DWORD ck; for(DWORD c:{CLSCTX_INPROC_SERVER,CLSCTX_INPROC_SERVER|CLSCTX_LOCAL_SERVER}){ printf("reg %08lx\n",CoRegisterClassObject(o.id,&fac,c,REGCLS_MULTIPLEUSE,&ck)); IUnknown*t=0; printf("cci %08lx\n",CoCreateInstance(o.id,0,CLSCTX_INPROC_SERVER,IID_IUnknown,(void**)&t));  printf("cci %08lx\n",CoCreateInstance(o.id,0,CLSCTX_INPROC_SERVER|CLSCTX_LOCAL_SERVER,IID_IUnknown,(void**)&t));} 
    for(int cfg=0;cfg<4;cfg++) for(int e=0;e<4;e++) for(int len:{21,24,18}) for(int k=0;k<2;k++) if(e==0||len==21){ Obj x(cfg&1,cfg&2); Obj d(1,1); fac.o=&x; fac.hr=S_OK; if(e==1)x.hrLoad=E_FAIL; if(e==2)x.hrLoad=S_FALSE; if(e==3)fac.hr=E_OUTOFMEMORY; Bytes b(len+1,'q'); b[0]=0; memcpy(b.data()+1,&x.id,16); IUnknown*u=0; printf("load cfg %d e %d len %d def %d\n",cfg,e,len,k);
       Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,k?IID_IPersistStreamInit:IID_IUnknown,k?(IPersistStream*)&d:0)); }); printf("  u %d refs %ld %ld\n",u==0?0:u==(IPersistStream*)&x?1:u==(IPersistStreamInit*)&x?2:u==(IPersistStream*)&d?3:4,x.ref,d.ref); }
    CoRevokeClassObject(ck); }
  TerminateProcess(GetCurrentProcess(),0); }
