#include "dv.h"
static LF*f; static LD*d; static LPn*p,*q,*r;
int main(){ Start(); g_log=false; f=MakeFrame(); g_log=true;
 Try("ctor",[]{ LD*x=new LD; x->Dump("fresh"); x->Init(TRUE,f); x->Dump("init"); x->Init(); x->Dump("init2"); delete x; LD*y=new LD(TRUE,f); y->Dump("ctor2"); delete y; });
 CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM);
 Try("ctor rtc",[]{ LD*x=new LD(TRUE,f); x->Dump("def"); delete x; x=new LD(FALSE,f); x->Dump("nondef"); delete x;});
 for(int def=0;def<2;++def) for(DWORD s:{0u,1u,2u,3u,(unsigned)(2|WS_VISIBLE),(unsigned)(1|CBRS_ALIGN_TOP)}){ Try("create",[=]{ LD*x=new LD; x->lm=true; if(def)x->Init(TRUE,f); L("def %d style %lx",def,s); BOOL b=x->CreateEx(0,s,CRect(10,20,50,70),f,77,0); L("=%d",b); x->Dump("created"); x->DestroyWindow(); }); }
 Try("create()",[]{ LD*x=new LD; L("=%d",x->Create(2|WS_VISIBLE,CRect(10,20,14,70),f,77,0)); x->Dump("c"); x->ShowWindow(SW_HIDE); x->Dump("hid"); x->ShowWindow(SW_SHOW);x->Dump("shown"); CSize z=x->CalcFixedLayout(1,1); x->DestroyWindow(); });
 Try("create null parent",[]{ LD*x=new LD; L("=%d",x->Create(2|WS_VISIBLE,CRect(10,20,14,70),0,77,0)); x->Dump("c"); });
 Try("twice",[]{ LD*x=new LD(TRUE,f); L("=%d",x->Create(2|WS_VISIBLE,CRect(10,20,14,70),f,77,0)); x->lm=true; x->SetWindowPos(0,10,20,30,40,SWP_NOZORDER); x->Dump("size"); x->DestroyWindow(); });
 End(); }
