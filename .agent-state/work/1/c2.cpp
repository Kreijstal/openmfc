#include "dv2.h"
int main(int c,char**v){ Start(); for(int k=0;k<6;++k){ g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); CPaneDivider::m_pSliderRTC=k&1?RUNTIME_CLASS(LD):RUNTIME_CLASS(CPaneDivider); CPaneDivider::m_pContainerManagerRTC=k&2?RUNTIME_CLASS(LM):0; g_contRTC=k&4?RUNTIME_CLASS(LC):0; 
 p->EnableDocking(CBRS_ALIGN_ANY); p->DockToFrameWindow(CBRS_ALIGN_LEFT);  g_log=true; L("%d: %s %s",k,WRS(p),WRS(Dv(p))); }
 f=MakeFrame(700,500); auto*n=new CDockablePane; n->Create(L"n",f,CRect(0,0,200,300),TRUE,101,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); n->EnableDocking(CBRS_ALIGN_ANY); n->DockToFrameWindow(CBRS_ALIGN_LEFT); L("plain %s %s",WRS(n),WRS(n->GetDefaultPaneDivider())); 
 f->ShowWindow(SW_SHOW); f->RecalcLayout(); L("plain %s",WRS(n));
 End(); }
