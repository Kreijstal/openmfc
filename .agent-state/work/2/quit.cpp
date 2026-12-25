#include <afxwin.h>
#include <afxole.h>
#include <cstdio>
struct App: CWinApp{} app;
static void D(const char*n,const void*o,const void*b,size_t s){ for(size_t i=0;i+4<=s;i+=4) if(memcmp((char*)o+i,(char*)b+i,4)) printf("%s changes at %d of %d\n",n,(int)i,(int)s); }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_OVERLAPPEDWINDOW,0,0,100,100,0,0); app.m_pMainWnd=&w; app.m_pActiveWnd=&w;
 for(int ole=0;ole<2;++ole){ if(ole) AfxOleInit(); auto*t=AfxGetThreadState(); auto*m=AfxGetModuleState(); static char a[sizeof(CWinApp)],b[sizeof(_AFX_THREAD_STATE)],c[sizeof(AFX_MODULE_STATE)]; memcpy(a,&app,sizeof a); memcpy(b,t,sizeof b); memcpy(c,m,sizeof c); AfxPostQuitMessage(3); D("app",&app,a,sizeof a); D("thread",t,b,sizeof b); D("module",m,c,sizeof c);
 printf("main %d active %d\n",app.m_pMainWnd==&w,app.m_pActiveWnd==&w); int n=app.CWinThread::Run(); printf("run %d main %d\n",n,app.m_pMainWnd==&w); }
 TerminateProcess(GetCurrentProcess(),0); }
