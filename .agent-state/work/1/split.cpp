#include "tmpl.h"
CWinApp app;
struct Mgr:COccManager{};
static void D(const char*n,const void*p,size_t k){ printf("%s %zu:",n,k); for(size_t i=0;i<k;i++) printf("%02x",((const BYTE*)p)[i]); puts(""); }
static unsigned seed; static unsigned R(unsigned n){ seed=seed*1103515245+12345; return (seed>>16)%n; }
static size_t Size(const DLGTEMPLATE*t);
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit(); Mgr m; AfxEnableControlContainer(&m);
 static const wchar_t*cls[]={L"{8856F961-340A-11D0-A96B-00C04FD705A2}",L"BUTTON",L"edit",L"{",L"",L"No.Such.Prog",L"StdFont",L"{8856F961-340A-11D0-A96B-00C04FD705A2}",L"{bad}"};
 for(int it=0;it<300;it++){ seed=it+1; Tmpl t(it&1,WS_POPUP,R(2)); int n=R(7); for(int i=0;i<n;i++){ Item x{}; int c=R(12); if(c<9) x.cls=cls[c]; else {x.ord=0x80+R(6);} static const wchar_t ordt[]={0xffff,77,0}; x.text=R(4)==0?ordt:R(2)?L"abc":L""; x.style=WS_CHILD|WS_VISIBLE|(R(3)==0?BS_AUTORADIOBUTTON:R(16))|(R(2)?WS_TABSTOP:0); x.x=R(100);x.cx=5;x.id=R(3)?100+R(9):R(2)?0xffff:0x12345; x.help=R(9); x.ex=R(3); x.extra=R(4)==0?2+2*R(4):0; t.add(x); }
  auto before=t.b; std::vector<DLGITEMTEMPLATE*> p(n+3,(DLGITEMTEMPLATE*)0x77); DLGTEMPLATE*r=m.SplitDialogTemplate(t.p(),p.data()); printf("%d n%d same%d null%d|",it,n,r==t.p(),!r); for(int i=0;i<n+3;i++) { auto*q=(BYTE*)p[i]; if(!q||q==(BYTE*)0x77||q==(BYTE*)-1) printf(" %d",(int)(INT_PTR)q); else printf(" +%d",(int)(q-t.b.data())); } printf(" chg%d ",before!=t.b);
  if(r){ int cnt=t.ex?((WORD*)r)[8]:r->cdit; printf("cnt %d ",cnt); 
    // walk own copy
    _AFX_OCC_DIALOG_INFO inf; memset(&inf,0xcc,sizeof inf); const DLGTEMPLATE*pr=m.PreCreateDialog(&inf,t.p()); printf("pre orig%d new%d items%u:",pr==t.p(),inf.m_pNewTemplate!=nullptr,inf.m_cItems); if(inf.m_cItems<20&&inf.m_pItemInfo) for(unsigned i=0;i<inf.m_cItems;i++) printf(" %u/%d",inf.m_pItemInfo[i].nId,inf.m_pItemInfo[i].bAutoRadioButton); 
    size_t sz=_msize(r); 
    if(inf.m_pNewTemplate) printf(" sz %zu eq%d newret%d",GlobalSize(r),1,pr==inf.m_pNewTemplate);
    m.PostCreateDialog(&inf); printf(" post %d %d %d %u",inf.m_pNewTemplate!=0,inf.m_ppOleDlgItems!=0,inf.m_pItemInfo!=0,inf.m_cItems); puts("");
    }else puts(""); }
 TerminateProcess(GetCurrentProcess(),0); }
