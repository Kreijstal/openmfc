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
  if(r) D("T",r,GlobalSize(r)); else puts("");
    _AFX_OCC_DIALOG_INFO inf; memset(&inf,0xcc,sizeof inf); const DLGTEMPLATE*pr=m.PreCreateDialog(&inf,t.p()); printf("pre orig%d new%d ole%d items%u:",pr==t.p(),inf.m_pNewTemplate!=nullptr,inf.m_ppOleDlgItems!=nullptr,inf.m_cItems); if(inf.m_cItems<20&&inf.m_pItemInfo) for(unsigned i=0;i<inf.m_cItems;i++) printf(" %u/%d",inf.m_pItemInfo[i].nId,inf.m_pItemInfo[i].bAutoRadioButton);
    if(inf.m_ppOleDlgItems) for(int i=0;i<n+1;i++) printf(" %d",(INT_PTR)inf.m_ppOleDlgItems[i]==-1?-1:inf.m_ppOleDlgItems[i]?(int)((BYTE*)inf.m_ppOleDlgItems[i]-t.b.data()):0);
    if(inf.m_pNewTemplate) D(" N",inf.m_pNewTemplate,GlobalSize(inf.m_pNewTemplate)); printf(" newret%d",pr==inf.m_pNewTemplate);
    m.PostCreateDialog(&inf); printf(" post %d %d %d %u",inf.m_pNewTemplate!=0,inf.m_ppOleDlgItems!=0,inf.m_pItemInfo!=0,inf.m_cItems); puts(""); }
 // classes
 static const wchar_t*names[]={L"{8856F961-340A-11D0-A96B-00C04FD705A2}",L"{",L"{x",L"StdFont",L"StdFont.1",L"BUTTON",L"Button",L"button",L"No.Such",L"Forms.CheckBox.1",L"",L"a{",L"BUTTONX",L"static"};
 for(int e=0;e<2;e++) for(auto*nm:names) for(DWORD st:std::vector<DWORD>{0ul,2ul,4ul,9ul,0x19ul,0x209ul,0x1fUL}){ Tmpl t(e,WS_POPUP); Item x{}; x.cls=nm; x.style=st|WS_CHILD; x.id=5; t.add(x); x.cls=L"{8856F961-340A-11D0-A96B-00C04FD705A2}"; t.add(x); DLGITEMTEMPLATE*p[5]={}; m.SplitDialogTemplate(t.p(),p); _AFX_OCC_DIALOG_INFO inf; m.PreCreateDialog(&inf,t.p()); printf("ex%d %ls %lx: ole%d auto%d\n",e,nm,st,p[0]!=0,inf.m_pItemInfo?inf.m_pItemInfo[0].bAutoRadioButton:-7); m.PostCreateDialog(&inf); }
 for(WORD o=0x80;o<0x87;o++) for(DWORD st=0;st<0x24;st++){ Tmpl t(1,WS_POPUP); Item x{}; x.ord=o; x.style=st|WS_CHILD; x.id=5; t.add(x); x.ord=0; x.cls=L"{8856F961-340A-11D0-A96B-00C04FD705A2}"; t.add(x); _AFX_OCC_DIALOG_INFO inf; m.PreCreateDialog(&inf,t.p()); if(inf.m_pItemInfo&&inf.m_pItemInfo[0].bAutoRadioButton) printf("atom %x style %lx auto %d\n",o,st,inf.m_pItemInfo[0].bAutoRadioButton); }
 { _AFX_OCC_DIALOG_INFO z{}; m.PostCreateDialog(&z); puts("post zero ok"); }
 TerminateProcess(GetCurrentProcess(),0); }
