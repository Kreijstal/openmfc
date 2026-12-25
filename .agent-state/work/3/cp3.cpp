#include <initializer_list>
#include <afxwin.h>
#include <afxole.h>
#include <afxdisp.h>
#include <afxctl.h>
#include <stdio.h>
#define P(...) printf(__VA_ARGS__)
struct Outer:IUnknown{ long r=1; IUnknown*in=0; STDMETHODIMP QueryInterface(REFIID i,void**p){P("  outer QI %d ",i==IID_IConnectionPointContainer); HRESULT h=in->QueryInterface(i,p); P("%lx\n",h); return h;} STDMETHODIMP_(ULONG) AddRef(){P("  outer addref\n");return ++r;} STDMETHODIMP_(ULONG) Release(){P("  outer release\n");return --r;} };
int g_max=-1;
struct Sink:IUnknown{ long r=1; STDMETHODIMP QueryInterface(REFIID i,void**p){*p=this;AddRef();return S_OK;} STDMETHODIMP_(ULONG) AddRef(){return ++r;} STDMETHODIMP_(ULONG) Release(){return --r;} };
class T:public CCmdTarget{ public: T(LPUNKNOWN o){m_pOuterUnknown=o; EnableConnections();EnableAggregation();}  void OnFinalRelease(){P("  final\n");}
 LPUNKNOWN inner(){return (LPUNKNOWN)&m_xInnerUnknown;}
 BEGIN_CONNECTION_PART(T,Ev)
  CONNECTION_IID(IID_IPropertyNotifySink)
  int GetMaxConnections(){return g_max;}
 END_CONNECTION_PART(Ev)
 DECLARE_CONNECTION_MAP()
 DECLARE_INTERFACE_MAP()
};
BEGIN_INTERFACE_MAP(T,CCmdTarget)
 INTERFACE_PART(T,IID_IConnectionPointContainer,ConnPtContainer)
END_INTERFACE_MAP()
BEGIN_CONNECTION_MAP(T,CCmdTarget)
 CONNECTION_PART(T,IID_IPropertyNotifySink,Ev)
END_CONNECTION_MAP()
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Outer o; T*t=new T(&o); P("ref %d\n",t->m_dwRef); o.in=t->GetControllingUnknown(); P("ctl outer %d\n",o.in==&o); o.in=t->inner(); P("inner %d\n",o.in!=0); 
 IConnectionPoint&x=t->m_xEv.m_xConnPt; if(o.in){ P("getcontainer\n"); auto c=t->m_xEv.GetContainer(); P("%d\n",c!=0); IConnectionPointContainer*cc=0; P("gcpc\n"); P("%lx\n",x.GetConnectionPointContainer(&cc)); P("addref\n"); x.AddRef(); P("release\n"); x.Release(); P("QI\n"); void*p; x.QueryInterface(IID_IConnectionPoint,&p); P("enum\n"); IEnumConnections*e; x.EnumConnections(&e); P("ref %d outer %ld\n",t->m_dwRef,o.r); P("rel\n"); e->Release(); }
 Sink a,b,c; DWORD k;  x.Advise(&a,&k); x.Advise(&b,&k); g_max=1; P("over limit %lx\n",x.Advise(&c,&k)); g_max=2; P("at limit %lx\n",x.Advise(&c,&k));g_max=0; P("0 limit %lx\n",x.Advise(&c,&k));
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
