#include <atlbase.h>
#include "pp.h"
struct S2:Site{}; struct P3:Page{ using Page::Page; };
int main(){ Init(); HMODULE m=ResModule(); AfxSetResourceHandle(m); HRSRC r=FindResourceW(m,MAKEINTRESOURCEW(200),(LPCWSTR)RT_DIALOG); HGLOBAL g=LoadResource(m,r); printf("res %p lock %p global %p flags %x\n",g,LockResource(g),GlobalLock(g),GlobalFlags(g)); S2 s; P3 p(200,300); auto*pp=p.I(); puts("a"); CString c; P(c.LoadString(300)); P(pp->SetPageSite(&s)); V(p.SetDialogResource(g)); PROPPAGEINFO i; pp->GetPageInfo(&i); printf("%ld %ld\n",i.size.cx,i.size.cy); g_quiet=true; HWND w=CreateWindowW(L"static",L"Frame",WS_OVERLAPPEDWINDOW,0,0,500,400,0,0,0,0); CRect rr(0,0,9,9); P(pp->Activate(w,rr,0)); END; }
