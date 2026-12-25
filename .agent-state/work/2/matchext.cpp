#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>
struct App: CWinApp{} app; struct Doc:CDocument{ DECLARE_DYNCREATE(Doc) }; IMPLEMENT_DYNCREATE(Doc,CDocument)
struct T:CMultiDocTemplate{ CString e; int calls=0; T():CMultiDocTemplate(777,RUNTIME_CLASS(Doc),RUNTIME_CLASS(CMDIChildWnd),RUNTIME_CLASS(CView)){} BOOL GetDocString(CString&s,DocStringIndex i) const override{ s=i==filterExt?e:CString(); printf("%d ",i); return !s.IsEmpty(); } };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); T&t=*new T; for(LPCWSTR e:{L".a",L".a;.bb",L".a; .bb",L"a",L".",L"*.a",L".A",L".a;",L""}){ t.e=e; printf("'%ls': ",e); for(LPCWSTR p:{L"c:\\x.a",L"c:\\x.bb",L"c:\\x.A",L"c:\\x",L"c:\\x.",L"c:\\y.z\\x",L"c:\\q.a\\x",L"c:\\x.a.c"}){ CDocument*d=0; printf("%d ",t.MatchDocType(p,d)); } puts(""); }
 for(LPCWSTR p:{(LPCWSTR)0,L""}){ CDocument*d=(CDocument*)5; try{ int c=t.MatchDocType(p,d); printf("null: %d %d\n",c,d==0);}catch(CException*x){ printf("EXC %s\n",x->GetRuntimeClass()->m_lpszClassName); x->Delete(); } }
 TerminateProcess(GetCurrentProcess(),0); }
