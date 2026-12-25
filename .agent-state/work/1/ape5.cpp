#include "ape.h"
CWinApp app;
const CLSID oldFont={0xFB8F0823,0x0164,0x101B,{0x84,0xED,0x08,0x00,0x2B,0x2E,0xC7,0x13}}, oldPict={0xFB8F0824,0x0164,0x101B,{0x84,0xED,0x08,0x00,0x2B,0x2E,0xC7,0x13}}, own={0x11223344,0x5566,0x7788,{1,2,3,4,5,6,7,8}};
struct Obj : IPersistStream, IPersistStreamInit { LONG ref=0; HRESULT load=S_OK; bool ps=true;
 STDMETHODIMP QueryInterface(REFIID i,void**o){ *o=0; const char*n="?"; if(i==IID_IUnknown){n="Unk";*o=(IPersistStream*)this;} else if(i==IID_IPersistStream){n="PS"; if(ps)*o=(IPersistStream*)this;} else if(i==IID_IPersistStreamInit){n="PSI"; *o=(IPersistStreamInit*)this;} else if(i==IID_IFont){n="IFont";*o=this;} else if(i==IID_IPicture){n="IPicture";*o=(IPersistStream*)this;} else if(i==IID_IFontDisp)n="IFontDisp"; else if(i==IID_IDispatch)n="IDispatch"; printf("  QI %s\n",n); if(!*o)return E_NOINTERFACE; ref++; return S_OK; }
 STDMETHODIMP_(ULONG) AddRef(){printf("  AddRef\n");return ++ref;} STDMETHODIMP_(ULONG) Release(){return --ref;}
 STDMETHODIMP GetClassID(CLSID*){return E_FAIL;} STDMETHODIMP IsDirty(){return S_OK;} STDMETHODIMP Save(IStream*,BOOL){return S_OK;} STDMETHODIMP GetSizeMax(ULARGE_INTEGER*){return E_NOTIMPL;} STDMETHODIMP InitNew(){return S_OK;}
 STDMETHODIMP Load(IStream*s){ BYTE b[5]; ULONG n; s->Read(b,5,&n); printf("  Load %lu\n",n); return load; } };
struct Fac: IClassFactory { Obj*o; const char*name; STDMETHODIMP QueryInterface(REFIID i,void**p){*p=0; if(i==IID_IUnknown||i==IID_IClassFactory){*p=this;return S_OK;} return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){return 2;} STDMETHODIMP_(ULONG) Release(){return 1;}
 STDMETHODIMP CreateInstance(IUnknown*,REFIID i,void**p){ *p=0; printf("  CreateInstance %s\n",name); return o->QueryInterface(i,p);} STDMETHODIMP LockServer(BOOL){return S_OK;} };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 const CLSID*ids[]={&CLSID_StdFont,&oldFont,&CLSID_StdPicture,&oldPict,&own}; const char*n[]={"StdFont","oldFont","StdPicture","oldPict","own"}; Fac f[5]; DWORD ck;
 for(int i=0;i<5;i++){ f[i].name=n[i]; printf("reg %08lx\n",CoRegisterClassObject(*ids[i],&f[i],CLSCTX_INPROC_SERVER,REGCLS_MULTIPLEUSE,&ck)); }
 FONTDESC ds={sizeof ds,(LPWSTR)L"MS Shell Dlg"}; ds.cySize.int64=120000; ds.sWeight=400; ds.sCharset=1;
 for(int i=0;i<5;i++) for(int v=0;v<3;v++) for(int what=0;what<4;what++){ Obj o; o.load=v==1?E_FAIL:S_OK; o.ps=v!=2; f[i].o=&o; Bytes b(30,0); memcpy(&b[1],ids[i],16); printf("# %s v%d %s\n",n[i],v,what==0?"font":what==1?"IFont":what==2?"IPicture":"IUnknown");
   IUnknown*u=0; { CFontHolder h(nullptr); Load(b,[&](CPropExchange*p){ printf("  r %d\n",what==0?p->ExchangeFontProp(L"F",h,&ds,nullptr):p->ExchangePersistentProp(L"O",&u,what==1?IID_IFont:what==2?IID_IPicture:IID_IUnknown,nullptr)); }); printf("  h %d u %d ours %d ref %ld\n",h.m_pFont!=0,u!=0,(void*)h.m_pFont==(IPersistStream*)&o||(void*)u==(IPersistStream*)&o,o.ref); if((void*)h.m_pFont==(IPersistStream*)&o)h.m_pFont=0; } }
 TerminateProcess(GetCurrentProcess(),0); }
