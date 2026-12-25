#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include "res.h"
struct App: CWinAppEx{} app;
struct Doc:CDocument{ DECLARE_DYNCREATE(Doc) }; IMPLEMENT_DYNCREATE(Doc,CDocument)
struct T:CMultiDocTemplate{ using CMultiDocTemplate::m_strDocStrings; T(int i):CMultiDocTemplate(i,RUNTIME_CLASS(Doc),RUNTIME_CLASS(CMDIChildWnd),RUNTIME_CLASS(CView)){} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); TestResources r; T*t=new T(101); printf("ctor %d ",t->m_strDocStrings.GetLength()); CString s; s.LoadString(101); printf("direct %d ",s.GetLength()); t->LoadTemplate(); printf("load %d menu %d ",t->m_strDocStrings.GetLength(),t->m_hMenuShared!=0); for(int i=0;i<7;++i){ CString q=L"unset"; BOOL b=t->GetDocString(q,(CDocTemplate::DocStringIndex)i); printf("%d:%d '%ls' ",i,b,(LPCWSTR)q); } CString q; printf("sub %d '%ls'",AfxExtractSubString(q,t->m_strDocStrings,2),(LPCWSTR)q); puts(""); TerminateProcess(GetCurrentProcess(),0); }
