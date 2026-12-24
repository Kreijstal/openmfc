#include "plog.h"
#include <afxframewndex.h>
#include <afxmdiframewndex.h>
#include <afxcontrolbars.h>
template<class T> struct O:T{ static const AFX_MSGMAP*G(){return T::GetThisMessageMap();} };
void D(const char*n,const AFX_MSGMAP*m){ P("== %s",n); for(auto*e=m->lpEntries;e->nSig!=AfxSig_end;e++) P("%x %x %x %x sig %llx %d",e->nMessage,e->nCode,e->nID,e->nLastID,e->nMessage==0xc000?0ull:(unsigned long long)e->nSig,e->pfn!=0); }
int main(){ setvbuf(stdout,0,_IONBF,0);
#define X(c) D(#c,O<c>::G());
X(CFrameWnd)X(CMiniFrameWnd)X(CMDIFrameWnd)X(CMDIChildWnd)
 DONE(); }
