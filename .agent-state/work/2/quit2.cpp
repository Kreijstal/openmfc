#include <afxwin.h>
#include <cstdio>
#include <afxole.h>
struct App: CWinApp{} app; static void AFXAPI Term(BOOL a,BOOL b){ MSG m; printf("term(%d,%d) quit posted %d ",a,b,PeekMessage(&m,0,WM_QUIT,WM_QUIT,PM_NOREMOVE)); }
static void Take(const char*n){ MSG m; BOOL b=PeekMessage(&m,0,0,0,PM_REMOVE); while(b&&m.message!=WM_QUIT) b=PeekMessage(&m,0,0,0,PM_REMOVE); printf("%s: quit %d code %d fn %d\n",n,b,b?(int)m.wParam:0,app.m_lpfnOleTermOrFreeLib==Term); }
static UINT Th(void*){ AfxGetThread()->m_lpfnOleTermOrFreeLib=Term; AfxPostQuitMessage(4); Take("worker"); AfxGetThread()->m_lpfnOleTermOrFreeLib=0; return 0; }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); app.m_lpfnOleTermOrFreeLib=Term; AfxPostQuitMessage(7); Take("set"); AfxPostQuitMessage(8); Take("again"); app.m_lpfnOleTermOrFreeLib=0; AfxPostQuitMessage(9); Take("none"); auto*t=AfxBeginThread(Th,0,0,0,CREATE_SUSPENDED); t->m_bAutoDelete=FALSE; t->ResumeThread(); WaitForSingleObject(t->m_hThread,5000);
 HANDLE h=CreateThread(0,0,[](void*)->DWORD{ AfxPostQuitMessage(3); MSG m; printf("foreign %d\n",PeekMessage(&m,0,WM_QUIT,WM_QUIT,PM_REMOVE)); return 0;},0,0,0); WaitForSingleObject(h,5000);
 printf("ole %d fn %d\n",AfxOleInit(),app.m_lpfnOleTermOrFreeLib!=0); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"",WS_POPUP,0,0,9,9,0,0); printf("reg %x ",(int)RegisterDragDrop(w,0)); AfxPostQuitMessage(1); Take("ole"); TerminateProcess(GetCurrentProcess(),0); }
