#include "pf.h"
int main(){ MakeMain(); PaneX*p=MakePane(100); PaneX*q=MakePane(101); F*f=MkP(p); CMFCToolBar t; t.Create(g_main);
 auto T=[&](const char*n){ printf("%s: before %d ",n,f->m_nRollTimerID!=0); f->OnKillRollUpTimer(); printf("after %d btn %x\n",f->m_nRollTimerID!=0,f->m_dwCaptionButtons); f->KillRollupTimer(); };
 p->SetControlBarStyle(AFX_CBRS_FLOAT|AFX_CBRS_AUTO_ROLLUP); f->SetRollUpTimer(); T("auto pane");
 f->SetRollUpTimer(); p->SetControlBarStyle(AFX_CBRS_FLOAT); T("plain pane");
 f->SetRollUpTimer(); f->m_hEmbeddedBar=0; T("no pane");
 f->SetRollUpTimer(); f->m_hEmbeddedBar=t.m_hWnd; T("toolbar"); 
 t.SetControlBarStyle(AFX_CBRS_AUTO_ROLLUP); f->SetRollUpTimer(); T("auto toolbar");
 f->m_hEmbeddedBar=(HWND)0x1234; f->SetRollUpTimer(); T("bad handle");
 f->m_hEmbeddedBar=p->m_hWnd; p->SetControlBarStyle(AFX_CBRS_FLOAT|AFX_CBRS_AUTO_ROLLUP); f->SetRollUpTimer(); p->ShowWindow(SW_HIDE); T("hidden auto");
 p->ShowWindow(SW_SHOW); f->SetRollUpTimer(); printf("rt %d\n",f->m_nRollTimerID!=0); f->RemovePane(p,0,0); printf("removed %d\n",f->m_nRollTimerID!=0);
 END; }
