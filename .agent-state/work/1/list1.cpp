#include "res.h"
CWinApp app;
static unsigned seed; static unsigned R(unsigned n){ seed=seed*1103515245+12345; return (seed>>16)%n; }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); RegAll(); AfxEnableControlContainer(); HINSTANCE old=AfxGetResourceHandle(); g_quiet=true;
 for(int it=0;it<14;it++){ seed=it+5; Tmpl t(true,WS_POPUP|WS_VISIBLE|WS_CAPTION); Init in; int n=3+R(6); printf("%d:",it); bool dup=it>8; for(int i=0;i<n;i++){ int id=dup?100+R(3):R(9)==0?0xffff:100+i; if(R(2)){ int k=(int[]){0,1,3,11}[R(4)]; t.add(DLGCTL(k,id,WS_TABSTOP,R(50),R(50),20,10)); in.rec(id,WM_OCC_INITNEW,{}); printf(" %s%d",K[k].name,id); } else { t.add(R(3)?W(L"edit",id,WS_TABSTOP):WA(0x80,id,BS_AUTORADIOBUTTON)); printf(" w%d",id);} } puts(""); in.w(0); HINSTANCE h=MakeRes(t.b,in.b); AfxSetResourceHandle(h); RDlg d; printf("  created %d",d.Create(MAKEINTRESOURCE(1))); AfxSetResourceHandle(old); if(d.m_hWnd){ d.List("made"); 
   CWnd extra; extra.CreateControl(Cls(0),nullptr,WS_CHILD|WS_VISIBLE,CRect(0,0,5,5),&d,300); CEdit e2; e2.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,5,5),&d,301); d.List("later"); _AFX_OCC_DIALOG_INFO z={}; if(d.m_pCtrlCont){ BOOL b=d.m_pCtrlCont->FillListSitesOrWnds(&z); printf("  empty %d",b); d.List("refill"); b=d.m_pCtrlCont->FillListSitesOrWnds(nullptr); printf("  null %d",b); d.List("null"); } extra.DestroyWindow(); d.List("less"); d.DestroyWindow(); } }
 END; }
