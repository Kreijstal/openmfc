#include "mk.h"
#define X(e) try{e;}catch(CException*x){P("  THROW %s",CStringA(x->GetRuntimeClass()->m_lpszClassName).GetString()); if(x->IsKindOf(RUNTIME_CLASS(CFileException)))P(" cause %d os %lx",((CFileException*)x)->m_cause,((CFileException*)x)->m_lOsError); if(x->IsKindOf(RUNTIME_CLASS(COleException)))P(" sc %lx",((COleException*)x)->m_sc); P("\n"); x->Delete();}
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); P("size %d\n",(int)sizeof(CMonikerFile));
 CFileException e; ex(e,"init");
 { LM m; F f; P("open mk\n"); BOOL b=f.Open(&m,&e); P("%d gm %d refs %ld %ld\n",b,f.GetMoniker()==&m,m.r,m.st.r); ex(e,"e"); P("name '%ls' path '%ls' hfile %d\n",(LPCWSTR)f.GetFileName(),(LPCWSTR)f.GetFilePath(),f.m_hFile==CFile::hFileNull); f.Write("abc",3); P("flush\n"); X(f.Flush()); P("len\n"); P("%llu\n",f.GetLength()); P("open again\n"); LM m2; b=f.Open(&m2,&e); P("%d refs %ld %ld m2 %ld\n",b,m.r,m.st.r,m2.r); ex(e,"e"); P("detach\n"); b=f.Detach(&e); P("%d mk %d st %d m2 %ld %ld\n",b,f.GetMoniker()!=0,f.GetStream()!=0,m2.r,m2.st.r); ex(e,"e"); P("detach2\n"); b=f.Detach(&e); P("%d\n",b); ex(e,"e"); P("close\n"); X(f.Close()); P("fl\n"); X(f.Flush()); P("ab\n"); X(f.Abort());  P("dtor\n"); }
 { LM m; { F f; f.Open(&m); P("dtor open\n"); } P("refs %ld %ld\n",m.r,m.st.r); }
 { LM m; F f; f.Open(&m); m.st.hcommit=STG_E_MEDIUMFULL; P("flush err\n"); X(f.Flush()); P("detach err\n"); BOOL b=1; X(b=f.Detach(&e)); P("%d %d %d refs %ld %ld\n",b,f.GetStream()!=0,f.GetMoniker()!=0,m.r,m.st.r); ex(e,"e"); X(f.Close()); }
 { LM m; F f; f.Open(&m); m.st.hcommit=STG_E_MEDIUMFULL; X(P("detach0 %d\n",f.Detach(0))); }
 { LM m; F f; f.Open(&m); P("abort\n"); X(f.Abort()); P("%d %d\n",f.GetStream()!=0,f.GetMoniker()!=0); }
 HRESULT hs[]={E_FAIL,MK_E_NOSTORAGE,STG_E_FILENOTFOUND,STG_E_ACCESSDENIED,E_OUTOFMEMORY,INET_E_OBJECT_NOT_FOUND,INET_E_DOWNLOAD_FAILURE,E_NOINTERFACE,HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND),HRESULT_FROM_WIN32(12007),MK_E_EXCEEDEDDEADLINE,DISP_E_EXCEPTION,STG_E_SHAREVIOLATION,E_ACCESSDENIED,HRESULT_FROM_WIN32(ERROR_DISK_FULL),STG_E_MEDIUMFULL,STG_E_TOOMANYOPENFILES,STG_E_PATHNOTFOUND,E_PENDING,S_FALSE,MK_S_ASYNCHRONOUS};
 for(HRESULT h:hs){ LM m; m.log=false; m.bs=h; F f; f.cl=f.op=false; P("bind %lx\n",h); BOOL b=f.Open(&m,&e); P("%d refs %ld %ld gm %d st %d\n",b,m.r,m.st.r,f.GetMoniker()!=0,f.GetStream()!=0); ex(e,"e"); }
 { LM m; m.nostream=true; F f; P("nostream\n"); BOOL b=f.Open(&m,&e); P("%d refs %ld\n",b,m.r); ex(e,"e"); m.bs=MK_S_ASYNCHRONOUS; b=f.Open(&m,&e); P("%d refs %ld\n",b,m.r); ex(e,"e");}
 { LM m; F f; f.pb=0; P("post0\n"); BOOL b=f.Open(&m,&e); P("%d refs %ld %ld gm %d st %d\n",b,m.r,m.st.r,f.GetMoniker()!=0,f.GetStream()!=0); ex(e,"e"); f.pb=2; X(b=f.Open(&m,&e)); P("refs %ld %ld gm %d st %d\n",m.r,m.st.r,f.GetMoniker()!=0,f.GetStream()!=0); }
 { F f; P("bs null err\n"); LM m; m.bs=E_FAIL; X(P("%d\n",f.Open(&m,(CFileException*)0))); }
 { F f; P("null moniker\n"); X(P("%d\n",f.Open((IMoniker*)0,&e))); ex(e,"e"); }
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
