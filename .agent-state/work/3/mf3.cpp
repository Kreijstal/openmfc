#include "mk.h"
#define X(e) try{e;}catch(CException*x){P("  THROW %s",CStringA(x->GetRuntimeClass()->m_lpszClassName).GetString()); if(x->IsKindOf(RUNTIME_CLASS(CFileException)))P(" cause %d os %lx",((CFileException*)x)->m_cause,((CFileException*)x)->m_lOsError); if(x->IsKindOf(RUNTIME_CLASS(COleException)))P(" sc %lx",((COleException*)x)->m_sc); P("\n"); x->Delete();}
struct G:F{ BOOL cod(){return m_bCloseOnDelete;} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); CFileException e; ex(e,"init"); BOOL b;
 { LM m,m2; LH h(&m),h2(&m2); G f; P("cod %d\n",f.cod()); f.Open(&m,&e); P("cod %d\n",f.cod()); 
   P("--attach second\n"); X(b=f.Attach(&m2,&h2,0,0,&e)); P("%d refs m %ld %ld m2 %ld %ld\n",b,m.r,m.st.r,m2.r,m2.st.r); 
   P("--attach failing\n"); h.hs=E_FAIL; X(b=f.Attach(&m,&h,0,0,&e)); P("%d refs m %ld %ld m2 %ld %ld st2 %d gm1 %d\n",b,m.r,m.st.r,m2.r,m2.st.r,f.GetStream()==&m2.st,f.GetMoniker()==&m); ex(e,"e"); 
   P("--attach post0\n"); h.hs=S_OK; f.pb=0; X(b=f.Attach(&m,&h,0,0,&e)); P("%d refs m %ld %ld m2 %ld %ld st1 %d\n",b,m.r,m.st.r,m2.r,m2.st.r,f.GetStream()==&m.st); 
   P("--attach throw\n"); f.pb=2; X(b=f.Attach(&m2,&h2,0,0,&e)); P("refs m %ld %ld m2 %ld %ld st2 %d\n",m.r,m.st.r,m2.r,m2.st.r,f.GetStream()==&m2.st); f.pb=1;
   P("--attach no stream\n"); h.m=0; X(b=f.Attach(&m,&h,0,0,&e)); P("%d refs m %ld %ld m2 %ld %ld st %d\n",b,m.r,m.st.r,m2.r,m2.st.r,f.GetStream()!=0); f.Close();
   P("--url null host null\n"); X(P("%d\n",f.Attach((LPCTSTR)0,0,0,0,&e))); ex(e,"e"); X(P("%d\n",f.Attach((LPCTSTR)0,&h,0,0,0))); X(P("%d\n",f.Attach((IMoniker*)0,0,0,0,&e))); ex(e,"e"); }
 { IBindHost*h=F::CreateBindHost(); IMoniker*m; LM k; P("null url %lx\n",h->CreateMoniker(0,0,&m,0)); P("null mk %lx\n",h->MonikerBindToStorage(0,0,0,IID_IStream,(void**)&m)); 
   h->Release();}
 { G f; P("post no stream\n"); b=f.PostBindToStream(&e); P("%d\n",b); ex(e,"e"); b=f.PostBindToStream(0); }
 { LM m; m.st.hcommit=STG_E_MEDIUMFULL; m.log=false; G f; f.Open(&m); P("flush thr\n"); X(f.Flush()); m.st.hcommit=E_FAIL; X(f.Flush()); m.st.hread=E_FAIL; char c; X(f.Read(&c,1)); }
 { LM m; f: G*f=new G; f->Open(&m); P("delete\n"); m.st.hcommit=E_FAIL; delete f; P("refs %ld %ld\n",m.r,m.st.r); }
 { LM m,m2; m2.log=m.log=false; F f; f.Open(&m); m2.bs=E_FAIL; P("reopen fail %d\n",f.Open(&m2,&e)); P("refs %ld %ld %ld gm2 %d\n",m.r,m.st.r,m2.r,f.GetMoniker()==&m2); }
 P("ctx\n"); { CMonikerFile f; P("rt %s base %s size %d schema %x create %d\n",f.GetRuntimeClass()->m_lpszClassName,RUNTIME_CLASS(CMonikerFile)->m_pfnGetBaseClass()->m_lpszClassName,RUNTIME_CLASS(CMonikerFile)->m_nObjectSize,RUNTIME_CLASS(CMonikerFile)->m_wSchema,RUNTIME_CLASS(CMonikerFile)->m_pfnCreateObject!=0); }
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
