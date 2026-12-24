#include "rb.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 for(int k=0;k<3;++k){ Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY); P("k %d\n",k);
  { TB u; CDockablePane dp; CWnd v; if(k==0){ u.Mk(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,3,950); u.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&u); f->RecalcLayout(); }
   if(k==1){ dp.Create(L"dp",f,CRect(0,0,80,80),TRUE,702,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|CBRS_LEFT|CBRS_FLOAT_MULTI); dp.EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&dp); f->RecalcLayout(); } if(k==2){ v.CreateEx(0,L"Static",L"",WS_CHILD|WS_VISIBLE,CRect(0,0,5,5),f,AFX_IDW_PANE_FIRST); f->RecalcLayout(); } P("end\n"); }
  P("dead\n"); f->RecalcLayout(); P("recalc ok\n"); }
 END; }
