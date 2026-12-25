#include "mk.h"
struct G:F{ int t=0; void Close(){ P("  Close t%d\n",t); if(t==1)AfxThrowFileException(5,7,L"fname"); if(t==2)AfxThrowOleException(E_ABORT); if(t==3)AfxThrowMemoryException(); CMonikerFile::Close(); } };
#define X(e) try{e;}catch(CException*x){P("  THROW %s",CStringA(x->GetRuntimeClass()->m_lpszClassName).GetString()); if(x->IsKindOf(RUNTIME_CLASS(CFileException)))P(" cause %d os %lx %ls",((CFileException*)x)->m_cause,((CFileException*)x)->m_lOsError,(LPCWSTR)((CFileException*)x)->m_strFileName); P("\n"); x->Delete();}
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit(); CFileException e; ex(e,"init"); BOOL b;
 LM m; m.log=m.st.log=false; for(int t=0;t<4;t++)for(int n=0;n<2;n++){ G f; f.Open(&m); f.t=t; b=9; X(b=f.Detach(n?&e:0)); P("%d\n",b); ex(e,"e"); b=9; X(b=f.Open(&m,&e)); P("open %d\n",b); ex(e,"e"); X(b=f.PostBindToStream(&e)); f.t=0; }
 { G f; f.Open(&m); IStream*s=f.COleStreamFile::Detach(); f.t=1; b=9; X(b=f.PostBindToStream(&e)); P("post %d\n",b); ex(e,"e"); }
 P("done\n"); TerminateProcess(GetCurrentProcess(),0); }
