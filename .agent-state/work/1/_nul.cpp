#include "dop.h"
DOS_IMPL
App app;
int main(){ Init(); Host h; h.Attach(); IOleDocumentView*v; LONG n; PAGESET*s=0; auto*t=Dev(L"DISPLAY",0,0); auto*o=&Srv::last->m_xOleObject;
 CALL(h.od->GetDocMiscStatus(nullptr)); CALL(h.od->EnumViews(nullptr,nullptr)); CALL(h.od->CreateView(&h.ip,nullptr,0,nullptr)); CALL(h.ov->GetInPlaceSite(nullptr)); CALL(h.ov->GetDocument(nullptr)); CALL(h.ov->SetRect(nullptr)); CALL(h.ov->GetRect(nullptr)); CALL(h.ov->Clone(nullptr,nullptr)); CALL(h.ov->SetRectComplex(0,0,0,0)); CALL(h.ov->SaveViewState(nullptr)); CALL(h.ov->ApplyViewState(nullptr)); CALL(h.pr->GetPageInfo(0,0)); CALL(h.pr->Print(0,0,0,0,0,0,0,0)); CALL(h.pr->Print(0,&t,&s,0,0,1,&n,0));
 CALL(o->GetClientSite(0)); CALL(o->SetHostNames(0,0)); CALL(o->GetMoniker(1,3,0)); CALL(o->GetClipboardData(0,0)); CALL(o->EnumVerbs(0)); CALL(o->GetUserClassID(0)); CALL(o->GetUserType(1,0)); CALL(o->GetExtent(1,0)); CALL(o->Advise(0,0)); CALL(o->EnumAdvise(0)); CALL(o->GetMiscStatus(1,0));
 h.ov->SetInPlaceSite(&h.ip); g_quiet=true; h.ov->UIActivate(TRUE); g_quiet=false; BYTE raw[80]; auto*x=(OLECMDTEXT*)raw; for(ULONG b:{0,1,5,12}){ memset(raw,0xcc,80); x->cmdtextf=1; x->cwBuf=b; OLECMD c={2,0}; CALL(h.ct->QueryStatus(&kGroup,1,&c,x)); P("buf %lu act %lu %04x %04x last %04x\n",b,x->cwActual,x->rgwz[0],x->rgwz[b?b-1:0],x->rgwz[b]); }
 h.ov->CloseView(0); CComPtr<IPrint> p=h.pr; h.doc->InternalAddRef(); h.obj->Close(OLECLOSE_NOSAVE); LONG a; CALL(p->GetPageInfo(&a,&n)); CALL(p->Print(0,&t,&s,0,0,1,&n,0)); CALL(h.ov->UIActivate(TRUE)); DONE; }
