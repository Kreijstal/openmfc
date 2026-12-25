#include <initializer_list>
#include <afxwin.h>
#include <afxole.h>
#include <afxdisp.h>
#include <afxctl.h>
#include <stdio.h>
#define P(...) printf(__VA_ARGS__)
static const IID IID_My={0x12345678,1,2,{1,2,3,4,5,6,7,8}};
AFX_MODULE_STATE* g_other,*g_main; const char* st(){auto s=AfxGetModuleState();return s==g_other?"other":s==g_main?"main":"?";}
struct Sink:IUnknown{ int id; long r=1; Sink(int i):id(i){}
 STDMETHODIMP QueryInterface(REFIID i,void**p){ P("  sink%d QI %s\n",id,st()); *p=this;AddRef();return S_OK;}
 STDMETHODIMP_(ULONG) AddRef(){ return ++r;} STDMETHODIMP_(ULONG) Release(){P("  sink%d release %s\n",id,st());return --r;} };
DWORD k; Sink*cur; HRESULT g_q=1; CConnectionPoint*g_re;
struct Bare:CConnectionPoint{ REFIID GetIID(){P("  GetIID %s\n",st());return IID_My;} 
 void OnAdvise(BOOL b){P("  OnAdvise %d %s sink ref %ld cookie %lu\n",b,st(),cur?cur->r:-1,k); if(g_re){auto x=g_re;g_re=0; Sink*s=new Sink(50); DWORD kk; HRESULT h=x->m_xConnPt.Advise(s,&kk); P("  nested %lx %lu\n",h,kk);} }
 int GetMaxConnections(){P("  max %s\n",st());return CConnectionPoint::GetMaxConnections();}
 HRESULT QuerySinkInterface(LPUNKNOWN u,void**p){P("  QSI %s out %d\n",st(),*p!=0); if(g_q==1)return CConnectionPoint::QuerySinkInterface(u,p); if(g_q==2){*p=0;return S_OK;} if(g_q==3){*p=u;u->AddRef();return S_FALSE;} if(g_q==4){*p=u; return E_FAIL;} return g_q;}
 LPCONNECTIONPOINTCONTAINER GetContainer(){P("  cont %s\n",st());return (LPCONNECTIONPOINTCONTAINER)&g_q;}
 AFX_MODULE_STATE*ms(){return m_pModuleState;} void n(LPUNKNOWN u){m_pUnkFirstConnection=u;} LPUNKNOWN f(){return m_pUnkFirstConnection;} CPtrArray*& a(){return m_pConnections;} 
 void d(){P("first %d arr %d:",f()?((Sink*)f())->id:0,a()?(int)a()->GetSize():-1); if(a())for(int i=0;i<a()->GetSize();i++)P(" %d",(*a())[i]?((Sink*)(*a())[i])->id:0); P("\n");}
 };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); g_main=AfxGetModuleState(); 
 AFX_MODULE_STATE*o=(AFX_MODULE_STATE*)new AFX_MODULE_STATE(FALSE,AfxWndProc,_MFC_VER); g_other=o; Bare*b; {AFX_MANAGE_STATE(o); b=new Bare;} P("point state %d\n",b->ms()==o);
 { b->m_dwRef=100; Sink s(1); cur=&s; k=7; IConnectionPoint*c=&b->m_xConnPt; P("a %lx\n",c->Advise(&s,&k)); b->d(); IEnumConnections*e; P("enum\n"); c->EnumConnections(&e); P("ref %d\n",b->m_dwRef); CONNECTDATA d; e->Next(1,&d,0); P("cookie %lu\n",d.dwCookie); e->Release(); 
  P("ref %ld\n",s.r); d.pUnk->Release(); GUID g; c->GetConnectionInterface(&g); IConnectionPointContainer*cc; P("cpc %lx\n",c->GetConnectionPointContainer(&cc)); P("%d\n",cc==(void*)&g_q);
  P("CCA with first\n"); b->CreateConnectionArray(); b->d(); 
  auto a0=b->a(); b->CreateConnectionArray(); P("same array %d\n",a0==b->a()); b->d(); if(a0!=b->a()&&!b->a()->GetSize())b->a()=a0;
  P("un %lx\n",c->Unadvise(1)); b->d(); P("GetConn\n"); }
 delete b; 
 { b=new Bare; b->m_dwRef=100; Sink s(1),t(2); cur=&s; IConnectionPoint*c=&b->m_xConnPt; g_q=2; k=7;P("q2 %lx\n",c->Advise(&s,&k)); P("k %lu\n",k); b->d(); g_q=3; k=7;P("q3 %lx\n",c->Advise(&s,&k));P("k %lu\n",k); b->d(); g_q=4; k=7;P("q4 %lx\n",c->Advise(&s,&k)); P("k %lu\n",k);b->d(); g_q=E_ACCESSDENIED;P("q5 %lx\n",c->Advise(&s,&k)); g_q=1; g_re=b; P("re %lx\n",c->Advise(&t,&k)); P("k %lu\n",k); b->d(); cur=&t; g_re=b; for(DWORD i=0;i<5;i++){P("un%lu %lx\n",i,c->Unadvise(i));b->d();} 
  P("destroy\n"); delete b; }
 { b=new Bare; b->m_dwRef=100; Sink s(1); cur=&s; IConnectionPoint*c=&b->m_xConnPt; c->Advise(&s,&k); const CPtrArray*a=b->GetConnections(); P("a %d\n",(int)a->GetSize()); b->d(); a=b->GetConnections(); b->d(); 
   P("un1 %lx\n",c->Unadvise(2)); P("un max %lx\n",c->Unadvise(0xffffffff)); delete b; b=new Bare; a=b->GetConnections(); P("empty GetConnections %d\n",a!=0); b->d(); P("count %d start %p\n",b->GetConnectionCount(),b->GetStartPosition()); c=&b->m_xConnPt; c->Advise(&s,&k); b->d(); P("un big %lx\n",c->Unadvise(0x7fffffff)); }
 { b=new Bare; Sink s(1); cur=&s; b->n(&s); POSITION p; p=(POSITION)-1; P("nx %d",b->GetNextConnection(p)!=0); P(" %p\n",p); b->m_dwRef=9; P("un5 %lx\n",b->m_xConnPt.Unadvise(5)); b->d(); P("un1 %lx\n",b->m_xConnPt.Unadvise(1)); b->d(); }
 { b=new Bare; b->m_dwRef=9; Sink s(1); b->n(&s); IEnumConnections*e; b->m_xConnPt.EnumConnections(&e); b->a()=0; CONNECTDATA d[2]; d[0].dwCookie=5; ULONG g; e->Next(2,d,&g); P("n %lu ck %lu\n",g,d[0].dwCookie); }
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
