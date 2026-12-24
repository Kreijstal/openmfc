#include "pf.h"
struct FB : F { CRect br{1,2,3,4}; void CalcBorderSize(CRect& r) const override { r=br; } };
int main(){ MakeMain();
  puts("--parents"); g_log=true;
  { F* g=new F; TRY(printf("null parent %d\n",g->Create(L"T",WS_POPUP,CRect(1,2,103,204),0))); if(g->m_hWnd){ g->M("np"); g->R("np"); g->DestroyWindow(); } 
    CWnd* w=new CWnd; w->Create(0,L"",WS_CHILD,CRect(0,0,10,10),g_main,3); F* k=new F; TRY(printf("child parent %d\n",k->Create(L"T",WS_POPUP,CRect(1,2,103,204),w))); if(k->m_hWnd) {k->M("cp");k->DestroyWindow();}
    CWnd dead; F* d=new F; TRY(printf("dead parent %d\n",d->Create(L"T",WS_POPUP,CRect(1,2,103,204),&dead)));
    F* e=new F; TRY(printf("empty rect %d\n",e->Create(L"T",WS_POPUP,CRect(0,0,0,0),g_main))); e->R("empty"); e->M("e"); e->DestroyWindow();
    F* c=new F; TRY(printf("child style %d\n",c->Create(L"T",WS_CHILD,CRect(0,0,50,50),g_main))); printf("hwnd %d le %d\n",c->m_hWnd!=0,GetLastError()); 
    F* c2=new F; TRY(printf("dm set\n")); c2->SetDockingManager(&g_main->DM()); c2->Create(0,WS_POPUP,CRect(0,0,50,50),g_main); c2->M("dm"); printf("frames in dm %d\n",(int)g_main->DM().GetMiniFrames().GetCount()); c2->DestroyWindow(); }
  g_log=false;
  puts("--geometry");
  for(DWORD st: {(DWORD)WS_POPUP,(DWORD)(WS_POPUP|WS_CAPTION|WS_THICKFRAME)}) for(DWORD ex: {0u,(unsigned)WS_EX_LAYOUTRTL,(unsigned)WS_EX_TOOLWINDOW}) for(int ch: {-1,0,30}) { FB* g=new FB; g->capHeight=ch; g->CreateEx(ex,L"T",st,CRect(50,60,250,210),g_main); g->R("g"); CRect c; g->GetCaptionRect(c); printf("  cap %d %d %d %d\n",c.left,c.top,c.right,c.bottom); g->SetCaptionButtons(3); PaneX* p=MakePane(100); g->AddPane(p); g->AddButton(9); g->AddButton(20); g->Btns(); g->ArrangeCaptionButtons(); g->Btns(); g->DestroyWindow(); }
  puts("--buttons");
  F* f=new F; f->Create(L"T",WS_POPUP,CRect(50,60,250,210),g_main); g_log=true;
  for(UINT id: {9u,20u,0u,1u,8u,21u,23u,24u,25u,26u,27u,30u,1000u,20u}) { f->AddButton(id); f->Btns(); } f->M("many");
  printf("width %d\n",f->GetCaptionButtonTotalWidth());
  f->ShowButton(9,FALSE); f->Btns(); f->ShowButton(9,TRUE); f->Btns(); f->ShowButton(777,TRUE); f->ArrangeCaptionButtons(); f->Btns();
  f->RemoveButton(20); f->Btns(); f->RemoveButton(777); f->ReplaceButton(9,8); f->Btns(); f->ReplaceButton(777,3); f->Btns(); printf("find %d %d\n",f->FindButton(8u)!=0,f->FindButton(777u)!=0);
  for(int x=0;x<200;x+=9) { auto* b=f->FindButton(CPoint(x,10)); printf("%d ",b?b->m_nHit:-1);} puts(""); for(int x=40;x<255;x+=9) { auto* b=f->FindButton(CPoint(x,70)); printf("%d ",b?b->m_nHit:-1);} puts("");
  f->m_nHit=8; f->m_nHot=8; f->RemoveButton(8); f->M("rem hit"); f->RemoveAllCaptionButtons(); f->Btns(); f->M("removed all");
  puts("--captionbuttons");
  for(int host=0;host<4;++host) for(DWORD d: {0u,1u,2u,4u,8u,16u,3u,31u,0xffffu}) { F* g=new F; g_log=false; g->Create(L"T",WS_POPUP,CRect(50,60,250,210),g_main); PaneX* p=0; CMFCToolBar* t=0; 
     if(host==1||host==2){ p=MakePane(100); if(host==2) p->SetControlBarStyle(AFX_CBRS_FLOAT|AFX_CBRS_AUTO_ROLLUP); g->AddPane(p); } if(host==3){ t=new CMFCToolBar; t->Create(g_main); g->AddPane(t);} 
     g_log=true; printf("host %d d %x\n",host,d); g->SetCaptionButtons(d); g_log=false; printf(" flags %x rollT %d",g->m_dwCaptionButtons,g->m_nRollTimerID); g->Btns(); g->DestroyWindow(); }
  END; }
