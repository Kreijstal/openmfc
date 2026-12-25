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
  { CMemFile f; CArchive a(&f,CArchive::store); alignas(16) BYTE raw[128]; memset(raw,0xcc,128); auto*p=new(raw) CArchivePropExchange(a); auto*c=(CPropExchange*)p;
    printf("store loading %d async %d version %lx tail %d\n",c->IsLoading(),c->IsAsynchronous(),c->GetVersion(), raw[32]==0xcc); 
    CArchive b(&f,CArchive::load); memset(raw,0xcc,128); p=new(raw) CArchivePropExchange(b); c=(CPropExchange*)p; printf("load loading %d async %d version %lx\n",c->IsLoading(),c->IsAsynchronous(),c->GetVersion()); a.Abort(); b.Abort(); }
  struct T{VARTYPE t; const char*n;}; T ts[]={{VT_EMPTY,"empty"},{VT_NULL,"null"},{VT_I2,"i2"},{VT_I4,"i4"},{VT_R4,"r4"},{VT_R8,"r8"},{VT_CY,"cy"},{VT_DATE,"date"},{VT_DISPATCH,"disp"},{VT_ERROR,"err"},{VT_BOOL,"bool"},{VT_VARIANT,"var"},{VT_UNKNOWN,"unk"},{VT_I1,"i1"},{VT_UI1,"ui1"},{VT_UI2,"ui2"},{VT_UI4,"ui4"},{VT_I8,"i8"},{VT_UI8,"ui8"},{VT_INT,"int"},{VT_UINT,"uint"},{VT_LPWSTR,"lpwstr"},{VT_COLOR,"color"},{VT_BLOB,"blob"},{VT_FILETIME,"filetime"},{VT_CLSID,"clsid"}};
  for(auto&t:ts){ printf("%s\n",t.n); BYTE v[16]; for(int i=0;i<16;i++)v[i]=(BYTE)(i*17+1); BYTE d[16]; memcpy(d,v,16);
    for(int k=0;k<3;k++){ BYTE before[16]; memcpy(before,v,16); auto b=Save([&](CPropExchange*p){ printf("  r %d\n",p->ExchangeProp(L"Name",t.t,v,k==0?nullptr:(k==1?d:d+1))); }); Dump(b); if(memcmp(before,v,16)) puts("CHANGED"); }
    Bytes in; for(int i=0;i<20;i++) in.push_back((BYTE)(0x90+i)); 
    for(int n: {20,8,7,4,3,2,1,0}) for (int k=0;k<2;k++){ in.resize(n); for(int i=0;i<n;i++) in[i]=(BYTE)(0x90+i); BYTE o[16]; memset(o,0xEE,16); Load(in,[&](CPropExchange*p){ printf("  l%d %d\n",n,p->ExchangeProp(L"Name",t.t,o,k?d:nullptr)); }); for(BYTE x:o)printf("%02x",x); puts(""); }
  }
  // bool values
  for(int v:{0,1,2,-1,256,0x10000}){ BOOL b=v; printf("bool %d ",v); Dump(Save([&](CPropExchange*p){ printf("r %d ",p->ExchangeProp(L"",VT_BOOL,&b,nullptr)); })); }
  for(int v:{0,1,2,-1,255}){ Bytes in={(BYTE)v,0,0,0}; BOOL b=77; Load(in,[&](CPropExchange*p){ printf("r %d ",p->ExchangeProp(L"",VT_BOOL,&b,nullptr)); }); printf("%d\n",b);}
  // strings
  std::vector<CString> strs={L"",L"a",L"H\u00e4llo \u20ac \u4e2d",CString(L'x',254),CString(L'x',255),CString(L'y',0xfffe),CString(L'y',0xffff),CString(L'y',0x10001),CString(L"a\0b",3)};
  for(VARTYPE t:{VT_BSTR,VT_LPSTR}) for(auto&s:strs){ CString v=s, ds=s; printf("str %d len %d\n",t,s.GetLength()); 
     auto b=Save([&](CPropExchange*p){ printf("  r %d\n",p->ExchangeProp(L"S",t,&v,t==VT_BSTR?(void*)&ds:(void*)ds.GetString())); }); printf(" size %zu ",b.size()); Bytes h(b.begin(),b.begin()+min(b.size(),(size_t)40)); Dump(h);
     CString o=L"old"; Load(b,[&](CPropExchange*p){ printf("  l %d",p->ExchangeProp(L"S",t,&o,nullptr)); }); printf(" same %d len %d\n",o==v,o.GetLength());
     if(b.size()>2){ b.resize(b.size()-1); o=L"old"; Load(b,[&](CPropExchange*p){ printf("  l %d",p->ExchangeProp(L"S",t,&o,nullptr)); }); printf(" short len %d\n",o.GetLength()); }
  }
  { Bytes b={3,'a',0x80,'c'}; CString o; Load(b,[&](CPropExchange*p){ printf("  ansi %d",p->ExchangeProp(L"S",VT_BSTR,&o,nullptr)); }); for(int i=0;i<o.GetLength();i++) printf(" %x",o[i]); puts(""); }
  // version
  for(DWORD ver:{0u,1u,0x10002u,0xffffffffu}) for(int c=0;c<2;c++){ DWORD l=5; DWORD g=0; Dump(Save([&](CPropExchange*p){ BOOL r=p->ExchangeVersion(l,ver,c); g=p->GetVersion(); printf("ver r %d loaded %lx get %lx ",r,l,g); })); }
  for(int n:{4,2,0}) for(int c=0;c<2;c++){ Bytes b(n,(BYTE)0x21); DWORD l=5; Load(b,[&](CPropExchange*p){ BOOL r=0; try{ r=p->ExchangeVersion(l,0x10000,c);}catch(...){ printf("get %lx ",p->GetVersion()); throw;} printf("ver r %d loaded %lx get %lx ",r,l,p->GetVersion()); }); }
  // blob
  auto mk=[](DWORD cnt,SIZE_T alloc,UINT fl)->HGLOBAL{ HGLOBAL h=GlobalAlloc(fl,alloc); BYTE*p=(BYTE*)GlobalLock(h); for(SIZE_T i=0;i<alloc;i++)p[i]=(BYTE)i; if(alloc>=4) memcpy(p,&cnt,4); GlobalUnlock(h); return h; };
  { struct B{DWORD c; SIZE_T a;}; for(B x: {B{0,4},B{1,5},B{4,8},B{4,64},B{0,64}}) for(int k=0;k<3;k++){ HGLOBAL h=mk(x.c,x.a,GMEM_MOVEABLE),d=k==0?0:k==1?mk(x.c,x.a,GMEM_MOVEABLE):mk(1,16,GMEM_MOVEABLE); printf("blob %lu/%zu ",x.c,x.a); HGLOBAL h0=h; Dump(Save([&](CPropExchange*p){ printf("r %d ",p->ExchangeBlobProp(L"B",&h,d)); })); if(h!=h0) puts("changed"); GlobalFree(h); }
    HGLOBAL h=0; HGLOBAL d=mk(3,7,GMEM_MOVEABLE); Dump(Save([&](CPropExchange*p){ printf("null r %d ",p->ExchangeBlobProp(L"B",&h,0)); })); Dump(Save([&](CPropExchange*p){ printf("null/d r %d ",p->ExchangeBlobProp(L"B",&h,d)); })); 
    for(Bytes b: {Bytes{0,0,0,0},Bytes{2,0,0,0,7,8},Bytes{2,0,0,0,7},Bytes{2,0,0,0},Bytes{2,0},Bytes{},Bytes{9,0,0,0,1,2,3},Bytes{0xff,0xff,0xff,0xff,1},Bytes{0xfb,0xff,0xff,0xff,1},Bytes{0,0,0,0x70,1}}) for(int k=0;k<4;k++){ HGLOBAL h=(k&1)?mk(1,16,GMEM_MOVEABLE):0; printf("in "); Dump(b); Load(b,[&](CPropExchange*p){ printf("  r %d",p->ExchangeBlobProp(L"B",&h,k&2?d:0)); }); printf("  h %d",h!=0); if(h){ SIZE_T s=GlobalSize(h); BYTE*q=(BYTE*)GlobalLock(h); printf(" size %zu flags %x: ",s,GlobalFlags(h)&0xff); for(SIZE_T i=0;i<min(s,(SIZE_T)10);i++)printf("%02x",q[i]); GlobalUnlock(h); GlobalFree(h);} puts(""); } }
  // objects
  for(int cfg=0;cfg<4;cfg++) for(int e=0;e<4;e++) for(int k=0;k<3;k++){ Obj o(cfg&1,cfg&2); if(e==1)o.hrId=E_FAIL; if(e==2)o.hrSave=E_FAIL; if(e==3)o.hrSave=S_FALSE; Obj o2(1,1); IUnknown*u=(IPersistStream*)&o; printf("object cfg %d err %d def %d\n",cfg,e,k);
     Dump(Save([&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,k==0?nullptr:k==1?u:(IPersistStream*)&o2)); })); printf("  refs %ld %ld\n",o.ref,o2.ref); }
  { IUnknown*u=0; Obj o2(1,1); Dump(Save([&](CPropExchange*p){ printf(" null r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,nullptr)); })); Dump(Save([&](CPropExchange*p){ printf(" null r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,(IPersistStream*)&o2)); })); }
  { Obj o(1,1); o.nsave=0; IUnknown*u=(IPersistStream*)&o; Dump(Save([&](CPropExchange*p){ long l=0x55; p->ExchangeProp(L"",VT_I4,&l,0); printf(" mixed r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,nullptr)); p->ExchangeProp(L"",VT_I4,&l,0); })); }
  for(int n:{16,8,0}) for(int k=0;k<3;k++){ Bytes b(n,0); Obj o(1,1),d(1,1); IUnknown*u=k==0?nullptr:(IPersistStream*)&o; printf("load null %d %d\n",n,k); Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,k==2?(IPersistStream*)&d:nullptr)); }); printf("  u %d refs %ld %ld\n",u==0?0:u==(IPersistStream*)&d?2:u==(IPersistStream*)&o?1:3,o.ref,d.ref); }
  { Bytes b(24,0x31); for(int k=0;k<2;k++){ Obj d(1,1); IUnknown*u=0; printf("unknown class\n"); Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,IID_IUnknown,k?(IPersistStream*)&d:0)); }); printf("  u %d refs %ld\n",u!=0,d.ref);} }
  // class factory
  struct Fac: IClassFactory { Obj*o; HRESULT hr=S_OK; STDMETHODIMP QueryInterface(REFIID i,void**p){*p=0; if(i==IID_IUnknown||i==IID_IClassFactory){*p=this;return S_OK;} return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){return 2;} STDMETHODIMP_(ULONG) Release(){return 1;}
    STDMETHODIMP CreateInstance(IUnknown*,REFIID i,void**p){ *p=0; printf("  CreateInstance\n"); if(FAILED(hr)) return hr; return o->QueryInterface(i,p);} STDMETHODIMP LockServer(BOOL){return S_OK;} } fac;
  { Obj o(1,1); fac.o=&o; DWORD ck; CoRegisterClassObject(o.id,&fac,CLSCTX_INPROC_SERVER,REGCLS_MULTIPLEUSE,&ck); 
    for(int cfg=0;cfg<4;cfg++) for(int e=0;e<4;e++) for(int len:{21,24,18}) for(int k=0;k<2;k++){ Obj x(cfg&1,cfg&2); Obj d(1,1); fac.o=&x; fac.hr=S_OK; if(e==1)x.hrLoad=E_FAIL; if(e==2)x.hrLoad=S_FALSE; if(e==3)fac.hr=E_OUTOFMEMORY; Bytes b(len,'q'); memcpy(b.data(),&x.id,16); IUnknown*u=0; printf("load cfg %d e %d len %d def %d\n",cfg,e,len,k);
       Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"O",&u,k?IID_IPersistStreamInit:IID_IUnknown,k?(IPersistStream*)&d:0)); }); printf("  u %d refs %ld %ld\n",u==0?0:u==(IPersistStream*)&x?1:u==(IPersistStreamInit*)&x?2:u==(IPersistStream*)&d?3:4,x.ref,d.ref); }
    CoRevokeClassObject(ck); }
  TerminateProcess(GetCurrentProcess(),0); }
