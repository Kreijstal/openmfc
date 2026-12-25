#include <initializer_list>
#include <afxwin.h>
#include <afxole.h>
#include <afxdisp.h>
#include <afxctl.h>
#include <stdio.h>
#define P(...) printf(__VA_ARGS__)
static const IID IID_My={0x12345678,1,2,{1,2,3,4,5,6,7,8}};
struct Sink:IDispatch{ int id; long r=1; bool disp; bool mine; Sink(int i,bool d=true,bool m=false):id(i),disp(d),mine(m){}
 STDMETHODIMP QueryInterface(REFIID i,void**p){ const char*n=i==IID_IUnknown?"unk":i==IID_IDispatch?"disp":i==IID_My?"my":"?"; bool ok=i==IID_IUnknown||(disp&&i==IID_IDispatch)||(mine&&i==IID_My); P("  sink%d QI %s %d\n",id,n,ok); if(ok){*p=this;AddRef();return S_OK;} *p=0; return E_NOINTERFACE;}
 STDMETHODIMP_(ULONG) AddRef(){ return ++r;} STDMETHODIMP_(ULONG) Release(){return --r;}
 STDMETHODIMP GetTypeInfoCount(UINT*){return E_NOTIMPL;} STDMETHODIMP GetTypeInfo(UINT,LCID,ITypeInfo**){return E_NOTIMPL;} STDMETHODIMP GetIDsOfNames(REFIID,LPOLESTR*,UINT,LCID,DISPID*){return E_NOTIMPL;}
 STDMETHODIMP Invoke(DISPID,REFIID,LCID,WORD,DISPPARAMS*,VARIANT*,EXCEPINFO*,UINT*){return E_NOTIMPL;} };
static int g_max=-1; static bool g_log=true, g_throwAdv=false, g_throwMax=false;
class T:public CCmdTarget{ public: T(){EnableConnections();EnableAutomation();} 
 void OnFinalRelease(){P("  final\n");}
 BEGIN_CONNECTION_PART(T,Ev)
  CONNECTION_IID(IID_My)
  void OnAdvise(BOOL b){ if(g_log)P("  OnAdvise %d count %d state %d\n",b,GetConnectionCount(),AfxGetModuleState()==m_pModuleState); if(g_throwAdv)AfxThrowMemoryException();}
  int GetMaxConnections(){ if(g_log)P("  GetMax\n"); if(g_throwMax)AfxThrowOleException(E_ABORT); return g_max<-1?CConnectionPoint::GetMaxConnections():g_max;}
  void dump(){ P("  off %d first %d arr %d count %d pos %p:",m_nOffset!=0,m_pUnkFirstConnection!=0,m_pConnections?(int)m_pConnections->GetSize():-1,GetConnectionCount(),(void*)GetStartPosition());
    POSITION p=GetStartPosition(); int n=0; while(p&&n++<20){ LPUNKNOWN u=GetNextConnection(p); P(" %d(%p)",u?((Sink*)u)->id:-1,(void*)p);} P("\n"); }
  size_t off(){return m_nOffset;}
 END_CONNECTION_PART(Ev)
 DECLARE_CONNECTION_MAP()
 DECLARE_INTERFACE_MAP()
 DECLARE_DISPATCH_MAP()
};
BEGIN_DISPATCH_MAP(T,CCmdTarget)
END_DISPATCH_MAP()
BEGIN_CONNECTION_MAP(T,CCmdTarget)
 CONNECTION_PART(T,IID_My,Ev)
END_CONNECTION_MAP()
BEGIN_INTERFACE_MAP(T,CCmdTarget)
 INTERFACE_PART(T,IID_IConnectionPointContainer,ConnPtContainer)
END_INTERFACE_MAP()
struct Bare:CConnectionPoint{ REFIID GetIID(){return IID_My;} size_t o(){return m_nOffset;} void d(){P("bare %d %d %d ref %d\n",(int)m_nOffset,m_pUnkFirstConnection!=0,m_pConnections!=0,m_dwRef);} 
  void n(LPUNKNOWN u){m_pUnkFirstConnection=u;} CPtrArray*& a(){return m_pConnections;} };
void en(IConnectionPoint*c){ IEnumConnections*e=(IEnumConnections*)1; HRESULT h=c->EnumConnections(&e); P("enum %lx %d\n",h,e!=0); if(!e)return; CONNECTDATA d[3]={}; ULONG g=99; 
 while((h=e->Next(2,d,&g)),true){ P(" next %lx %lu:",h,g); for(ULONG i=0;i<g&&i<3;i++){P(" sink%d cookie %s",((Sink*)d[i].pUnk)->id, d[i].dwCookie==(DWORD)(DWORD_PTR)d[i].pUnk?"ptr":"other"); if(d[i].dwCookie<100)P("(%lu)",d[i].dwCookie); d[i].pUnk->Release();} P("\n"); if(h||!g)break; g=99;}
 e->Reset(); P(" skip %lx",e->Skip(1)); d[0].pUnk=0; h=e->Next(1,d,0); P(" next1 %lx %d",h,d[0].pUnk?((Sink*)d[0].pUnk)->id:-1); if(!h)d[0].pUnk->Release(); IEnumConnections*k=0; h=e->Clone(&k); P(" clone %lx",h); if(k){h=k->Next(1,d,&g);P(" cn %lx",h); if(!h){P(" %d",((Sink*)d[0].pUnk)->id);d[0].pUnk->Release();} P(" rel %lu",k->Release());} P(" rel %lu\n",e->Release()); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 { Bare b; b.d(); P("max %d start %p container\n",b.GetMaxConnections(),b.GetStartPosition()); IConnectionPointContainer*c=b.GetContainer(); P("cont %d\n",c!=0); 
   IConnectionPoint*ip=&b.m_xConnPt; GUID g; P("iid %lx",ip->GetConnectionInterface(&g)); P(" %d\n",g==IID_My); }
 T*t=new T; IConnectionPoint*c=&t->m_xEv.m_xConnPt; P("offset ok %d\n",t->m_xEv.off()==offsetof(T,m_xEv));
 IUnknown*q; HRESULT h; 
 const IID* ids[]={&IID_IUnknown,&IID_IConnectionPoint,&IID_IDispatch,&IID_IConnectionPointContainer,&IID_My,&IID_IProvideClassInfo}; for(auto i:ids){ q=(IUnknown*)5; h=c->QueryInterface(*i,(void**)&q); P("QI %lx same %d p %d ref %d\n",h,q==(IUnknown*)c,q==(IUnknown*)5?5:q!=0,(int)t->m_dwRef); if(SUCCEEDED(h)&&q)q->Release(); }

 {ULONG a=c->AddRef(),r=c->Release();P("addref %lu rel %lu\n",a,r);} {IUnknown*u=0; h=t->ExternalQueryInterface(&IID_IConnectionPointContainer,(void**)&u); P("own %lx %d gi %d\n",h,u!=0,t->GetInterface(&IID_IConnectionPointContainer)!=0); if(u)u->Release(); P("getcont %d ref %d\n",t->m_xEv.GetContainer()!=0,(int)t->m_dwRef); t->m_dwRef=1;}
 IConnectionPointContainer*cc=0; h=c->GetConnectionPointContainer(&cc); P("cpc %lx %d ref %d\n",h,cc!=0,(int)t->m_dwRef); 
 IConnectionPoint*f=0; if(cc){h=cc->FindConnectionPoint(IID_My,&f); P("find %lx same %d ref %d\n",h,f==c,(int)t->m_dwRef); if(f)f->Release(); cc->Release();}
 
 for(int m:{-1,0,1,2,-5}){ g_max=m; P("max=%d\n",m); Sink s1(1),s2(2),s3(3,true,true),s4(4,false,false),s5(5,false,true); Sink*ss[]={&s1,&s2,&s3,&s4,&s5,&s1}; DWORD k[6]; int i=0; t->m_xEv.dump(); en(c);
  for(auto s:ss){ k[i]=77; h=c->Advise(s,&k[i]); P(" advise%d %lx cookie %s",s->id,h,k[i]==(DWORD)(DWORD_PTR)s?"ptr":"no"); if(k[i]<100)P("=%lu",k[i]); P(" ref %ld\n",s->r); t->m_xEv.dump(); i++; }
  en(c);
  int ord[]={2,0,0,5,1,4,3}; for(int o:ord){ h=c->Unadvise(k[o]); P(" unadvise k%d %lx ref %ld\n",o,h,ss[o]->r); t->m_xEv.dump(); if(o==5)en(c);}
  h=c->Unadvise(k[4]); h=c->Unadvise(k[3]);h=c->Unadvise(0);P(" un0 %lx\n",h);
 }
 g_max=-1; Sink s(9,true,true); DWORD k=5; h=c->Advise(0,&k); P("adv null %lx %lu\n",h,k);  t->m_xEv.dump(); h=c->Unadvise((DWORD)(DWORD_PTR)&s);P("un %lx\n",h); t->m_xEv.dump(); h=c->Unadvise(1);P("un %lx\n",h);

 g_throwAdv=true; k=5; h=7; try{h=c->Advise(&s,&k);}catch(CException*e){P("esc\n");e->Delete();} P("throw adv %lx %d ref %ld\n",h,k==(DWORD)(DWORD_PTR)&s,s.r); t->m_xEv.dump(); h=7;try{h=c->Unadvise(1);}catch(CException*e){P("esc\n");e->Delete();} P("un %lx ref %ld\n",h,s.r); t->m_xEv.dump(); g_throwAdv=false; h=c->Unadvise(1);P("un again %lx\n",h);h=c->Unadvise(2);
 g_throwMax=true;  try{h=c->Advise(&s,&k); P("throw max %lx ref %ld\n",h,s.r);}catch(CException*e){P("escaped %s\n",CStringA(e->GetRuntimeClass()->m_lpszClassName).GetString());e->Delete();} g_throwMax=false; t->m_xEv.dump();
 // arrays
 { const CPtrArray*a=t->m_xEv.GetConnections(); P("GetConnections %d %d\n",a!=0,a?(int)a->GetSize():-1); t->m_xEv.dump(); }
 { Bare*b=new Bare; Sink x(11,1,1),y(12,1,1),z(13,1,1); IConnectionPoint*bp=&b->m_xConnPt; bp->Advise(&x,&k); const CPtrArray*a=b->GetConnections(); P("GC %d size %d count %d first\n",a!=0,a?(int)a->GetSize():-1,b->GetConnectionCount()); b->d(); if(a)for(int i=0;i<a->GetSize();i++)P(" [%d]=%d\n",i,(*a)[i]==(void*)&x); bp->Advise(&y,&k); bp->Advise(&z,&k); b->d(); a=b->GetConnections(); P("GC size %d\n",(int)a->GetSize()); P("refs %ld %ld %ld\n",x.r,y.r,z.r);
   POSITION p=0; if(0)b->GetNextConnection(p); p=(POSITION)2; { try{ LPUNKNOWN u=b->GetNextConnection(p); P("next(2) %d -> %p\n",u?((Sink*)u)->id:-1,(void*)p);}catch(CException*e){P("ex\n");e->Delete();}} for(INT_PTR v:{(INT_PTR)0,(INT_PTR)3,(INT_PTR)4,(INT_PTR)-1,(INT_PTR)100}){ p=(POSITION)v; try{ LPUNKNOWN u=b->GetNextConnection(p); P("next(%d) %d -> %p\n",(int)v,u?((Sink*)u)->id:-1,(void*)p);}catch(CException*e){P("next(%d) ex %s\n",(int)v,CStringA(e->GetRuntimeClass()->m_lpszClassName).GetString());e->Delete();}}
   delete b; P("refs %ld %ld %ld\n",x.r,y.r,z.r); }
 { Bare*b=new Bare; b->CreateConnectionArray(); b->d(); P("count %d arr %d start %p\n",b->GetConnectionCount(),(int)b->a()->GetSize(),(void*)b->GetStartPosition()); Sink x(1,1,1),y(2,1,1); b->a()->Add(&x); b->a()->Add(0); b->a()->Add(&y); P("count %d start %p\n",b->GetConnectionCount(),(void*)b->GetStartPosition()); POSITION p=b->GetStartPosition(); int n=0; while(p&&n++<9){LPUNKNOWN u=b->GetNextConnection(p);P(" %d(%p)",u?((Sink*)u)->id:-1,(void*)p);} P("\n"); en(&b->m_xConnPt); b->a()->SetAt(0,0); P("count %d start %p\n",b->GetConnectionCount(),(void*)b->GetStartPosition()); p=b->GetStartPosition(); n=0; while(p&&n++<9){LPUNKNOWN u=b->GetNextConnection(p);P(" %d(%p)",u?((Sink*)u)->id:-1,(void*)p);} P("\n"); y.r++; Sink z(3,1,1); b->m_xConnPt.Advise(&z,&k); P("arr %d:",(int)b->a()->GetSize()); for(int i=0;i<b->a()->GetSize();i++)P(" %d",(*b->a())[i]?((Sink*)(*b->a())[i])->id:0); P("\n"); delete b; P("y %ld z %ld\n",y.r,z.r);}
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
