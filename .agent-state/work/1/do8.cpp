#include "dop.h"
DOS_IMPL
App app;
DVTARGETDEVICE* D(const wchar_t*port=L"C:\\port.ps"){ return Dev(L"WINSPOOL",L"TestPrinter",port); }
struct V : View { DECLARE_DYNCREATE(V) int mode=0;
 void X(const char*n,CDC*d,CPrintInfo*i){ T("%s printing %d attrib %d rect %S map %d org %d obj %d cur %u user %d class %s",n,d->IsPrinting(),d->m_hAttribDC==d->m_hDC,R(i->m_rectDraw).GetString(),d->GetMapMode(),(int)d->GetViewportOrg().x,GetObjectType(d->m_hDC),i->m_nCurPage,i->m_lpUserData!=0,d->GetRuntimeClass()->m_lpszClassName); }
 void OnBeginPrinting(CDC*d,CPrintInfo*i) override { X("Begin",d,i); i->m_lpUserData=this; if(mode==1){ i->m_nCurPage=2; } if(mode==2) i->SetMaxPage(2); if(mode==3) i->SetMinPage(2); if(mode==4) i->m_bContinuePrinting=FALSE; if(mode==5){ i->m_pPD->m_pd.nFromPage=2; i->m_pPD->m_pd.nToPage=2; } }
 void OnEndPrinting(CDC*d,CPrintInfo*i) override { X("End",d,i); }
 void OnPrepareDC(CDC*d,CPrintInfo*i) override { X("PrepareDC",d,i); d->SetMapMode(MM_LOMETRIC); CView::OnPrepareDC(d,i); if(mode==6&&i->m_nCurPage==1) i->m_nCurPage=2; }
 void OnPrint(CDC*d,CPrintInfo*i) override { X("Print",d,i); if(mode==7) i->m_bContinuePrinting=FALSE; if(mode==8) i->m_nCurPage=5; if(mode==9) i->SetMaxPage(1); if(mode==10) throw 5; } };
IMPLEMENT_DYNCREATE(V,View)
int main(){ Init(); DeleteFileW(L"C:\\prt.ps");
 struct H2:Host{}; g_quiet=true; Host h; h.Attach(); g_quiet=false; View*o=View::last; CFrameWnd*f=(CFrameWnd*)o->GetParentFrame(); V*v=new V; { CCreateContext c; c.m_pCurrentDoc=nullptr; v->Create(nullptr,L"",WS_CHILD,CRect(0,0,9,9),f,55,nullptr); h.doc->AddView(v); h.doc->RemoveView(o); f->SetActiveView(v); h.doc->AddView(o); }
 for(int m=0;m<=9;m++){ v->mode=m; P("mode %d\n",m); Pr(h,0,D(),Set(1,1,{{1,PAGESET_TOLASTPAGE}}),nullptr,1); }
 v->mode=0; h.doc->SetTitle(L"A very long title that has more than thirty one characters"); Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1); h.doc->SetTitle(L""); Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1); h.doc->SetPathName(L"C:\\some\\file.xyz",FALSE); Pr(h,0,D(),Set(1,1,{{1,1}}),nullptr,1);
 P("-- helpers\n"); CPrintInfo i; HDC m=CreateCompatibleDC(0); CDC*dc=CDC::FromHandle(m); auto*s=Srv::last; i.m_bPreview=TRUE; i.m_nCurPage=1; s->DoBeginPrinting(v,dc,&i); s->DoPrepareDC(v,dc,&i); s->DoPrint(v,dc,&i); s->DoEndPrinting(v,dc,&i); P("%d\n",s->DoPreparePrinting(v,&i)); DONE; }
