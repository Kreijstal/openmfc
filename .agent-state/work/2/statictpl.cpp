#include <afxwin.h>
#include <cstdio>
struct App: CWinApp{} app; struct Doc:CDocument{ DECLARE_DYNCREATE(Doc) }; IMPLEMENT_DYNCREATE(Doc,CDocument)
struct T:CMultiDocTemplate{ T():CMultiDocTemplate(777,RUNTIME_CLASS(Doc),RUNTIME_CLASS(CMDIChildWnd),RUNTIME_CLASS(CView)){} void LoadTemplate() override{ printf("load "); CMultiDocTemplate::LoadTemplate(); } ~T(){ printf("~T "); } };
static void St(const char*n){ int c=0; for(POSITION p=app.GetFirstDocTemplatePosition();p;++c) app.GetNextDocTemplate(p); printf("%s: app mgr %d count %d\n",n,app.m_pDocManager!=0,c); }
T global; 
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); St("start"); printf("auto %d\n",global.m_bAutoDelete); T*b=new T; printf("before init auto %d ",b->m_bAutoDelete); St("b"); app.InitApplication(); St("init"); T*c=new T; printf("after init auto %d ",c->m_bAutoDelete); St("c"); app.AddDocTemplate(c); St("added"); app.AddDocTemplate(0); St("null"); app.InitApplication(); St("init again"); delete app.m_pDocManager; app.m_pDocManager=0; puts("deleted"); St("end"); TerminateProcess(GetCurrentProcess(),0); }
