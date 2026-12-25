#include "dop.h"
DOS_IMPL
App app;
DVTARGETDEVICE* D(const wchar_t*port=L"C:\\port.ps"){ return Dev(L"WINSPOOL",L"TestPrinter",port); }
#define ALL {1,PAGESET_TOLASTPAGE}
struct V2 : View { DECLARE_DYNCREATE(V2) V2(){ pages=2; } };
IMPLEMENT_DYNCREATE(V2,View)
int main(){ Init(); DeleteFileW(L"C:\\prt.ps"); Host h; h.Attach(); View*v=View::last; const LONG L=PAGESET_TOLASTPAGE;
 #define N(x) P("# " #x "\n"); x
 { Cb c; v->pages=6; N(Pr(h,0,D(),Set(1,0,{{2,5}}),&c,1)); N(Pr(h,0,D(),Set(1,1,{{2,2},{5,5}}),&c,8)); v->pages=3; }
 N(Pr(h,0,Dev(L"DISPLAY",nullptr,L"x"),Set(1,1,{ALL}),nullptr,1)); { Cb c; N(Pr(h,0,Dev(L"DISPLAY",nullptr,L"x"),Set(1,1,{ALL}),&c,1)); } h.pr->SetInitialPageNum(3); N(Pr(h,0,nullptr,Set(1,1,{ALL}),nullptr,7)); h.State(); N(Pr(h,0,Dev(L"WINSPOOL",L"NoSuch",nullptr),Set(1,1,{ALL}),nullptr,9)); h.State();
 P("throw\n"); v->thr=true; { Cb c; Pr(h,0,D(),Set(1,1,{ALL}),&c,1); P("cb %lu\n",c.refs); } v->thr=false; h.State();
 g_hook=[&](const char*n){ P("    [cb set %d first %ld ref %ld doc %d]\n",Srv::last->m_pContinueCallback!=0,Srv::last->m_nFirstPage,h.doc->m_dwRef,0); }; { Cb c; N(Pr(h,0,D(),Set(1,1,{{1,1}}),&c,5)); } LONG a,b; CALL(h.pr->GetPageInfo(&a,&b)); g_hook=nullptr;
 { DVTARGETDEVICE*t=D(); PAGESET*s=Set(1,1,{{1,1}}); CALL(h.pr->Print(0,&t,&s,nullptr,nullptr,1,nullptr,nullptr)); LONG n=5; CALL(h.pr->Print(0,&t,&s,nullptr,nullptr,1,&n,nullptr)); P("%ld\n",n); CALL(h.pr->Print(0,nullptr,&s,nullptr,nullptr,1,&n,nullptr)); CALL(h.pr->Print(16,&t,nullptr,nullptr,nullptr,1,&n,nullptr)); }
 { CFrameWnd*f=(CFrameWnd*)v->GetParentFrame(); V2*w=new V2; CCreateContext c; c.m_pCurrentDoc=h.doc; w->Create(nullptr,L"",WS_CHILD,CRect(0,0,10,10),f,77,&c); int n=0; POSITION p=h.doc->GetFirstViewPosition(); while(p){h.doc->GetNextView(p);n++;} P("views %d active %d\n",n,f->GetActiveView()==v); CALL(h.pr->GetPageInfo(&a,&b)); P("%ld\n",b); f->SetActiveView(w); CALL(h.pr->GetPageInfo(&a,&b)); P("%ld\n",b); f->SetActiveView(v); w->DestroyWindow(); }
 P("-- in place\n"); g_quiet=true; h.ov->SetInPlaceSite(&h.ip); h.ov->UIActivate(TRUE); g_quiet=false; CALL(h.pr->GetPageInfo(&a,&b)); P("%ld\n",b); IPF::last->SetActiveView(nullptr); CALL(h.pr->GetPageInfo(&a,&b)); N(Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,5));
 CComPtr<IPrint> pr=h.pr; P("-- closed\n"); h.obj->Close(OLECLOSE_NOSAVE); CALL(pr->GetPageInfo(&a,&b)); N(Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,5));
 DONE; }
