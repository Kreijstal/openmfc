#include "ape.h"
CWinApp app;
const CLSID own={0x11223344,0x5566,0x7788,{1,2,3,4,5,6,7,8}};
struct Fac: IClassFactory { int n=0; STDMETHODIMP QueryInterface(REFIID i,void**p){*p=0; if(i==IID_IUnknown||i==IID_IClassFactory){*p=this;return S_OK;} return E_NOINTERFACE;} STDMETHODIMP_(ULONG) AddRef(){return 2;} STDMETHODIMP_(ULONG) Release(){return 1;}
 STDMETHODIMP CreateInstance(IUnknown*,REFIID i,void**p){ *p=0; n++; return hr;} HRESULT hr=E_FAIL; STDMETHODIMP LockServer(BOOL){return S_OK;} };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 Bytes b(30,0); memcpy(&b[1],&own,16);
 for(HRESULT hr:{E_FAIL,E_NOINTERFACE,REGDB_E_CLASSNOTREG,CLASS_E_NOAGGREGATION}) for(DWORD c:{1,2,4,5,16}){ Fac f; f.hr=hr; DWORD ck=0; HRESULT r=CoRegisterClassObject(own,&f,c,REGCLS_MULTIPLEUSE,&ck); IUnknown*u=0; printf("ctx %lu reg %08lx\n",c,r);
   if(c!=4||1){ Load(b,[&](CPropExchange*p){ p->ExchangePersistentProp(L"O",&u,IID_IUnknown,nullptr); }); printf(" object %d\n",f.n); f.n=0; CFontHolder h(nullptr); Load(b,[&](CPropExchange*p){ p->ExchangeFontProp(L"O",h,nullptr,nullptr); }); printf(" font %d\n",f.n); f.n=0; 
     for(DWORD x:{1,2,4,3,5,7,21,23}){ f.n=0; void*q=0; HRESULT z=CoCreateInstance(own,0,x,IID_IUnknown,&q); printf(" %lu:%d/%08lx",x,f.n,z);} puts(""); } CoRevokeClassObject(ck); }
 TerminateProcess(GetCurrentProcess(),0); }
