#include "mfs.h"
struct NC:MF{ DECLARE_DYNCREATE(NC) public: BOOL OnCloseMiniFrame()override{P("NC.OnClose");return FALSE;} }; IMPLEMENT_DYNCREATE(NC,MF)
int main(int ac,char**av){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::msgs=true;
 puts("remaining hidden"); { Quiet q; b.ShowPane(0,0,0); Pump(); } b.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE|AFX_CBRS_AUTO_ROLLUP); f->OnSetRollUpTimer(); printf("%u\n",f->m_nRollTimerID); f->RemovePane(&a,FALSE,TRUE); printf("nodelay %d\n",f->m_bNoDelayedDestroy); Pump(); w.Show(); 
 puts("AddPane a (second)"); f->AddPane(&a); Pump(); w.Show();
 puts("InsertPane a after b"); printf("%d\n",f->InsertPane(&a,&b,TRUE)); Pump(); w.Show();
 puts("InsertPane again"); printf("%d\n",f->InsertPane(&a,&b,TRUE)); puts("Insert before"); printf("%d\n",f->InsertPane(&a,&b,FALSE)); printf("0 %d\n",f->InsertPane(&a,0,FALSE)); Pump(); printf("count %d\n",f->GetPaneCount());
 { Quiet q; b.ShowPane(1,0,0); Pump();} f->InsertPane(&a,&b,TRUE); f->OnPaneRecalcLayout(); w.Show();
 puts("NC"); { Quiet q; c.SetMiniFrameRTC(RUNTIME_CLASS(NC)); c.FloatPane(CRect(620,320,800,500)); Pump(); } MF*g=(MF*)c.GetParentMiniFrame(); g->SendMessage(WM_CLOSE); ::Show(g,{&c}); g->CloseMiniFrame(); ::Show(g,{&c});
 puts("empty frame"); MF*e=new MF; e->CloseMiniFrame(); e->OnPaneRecalcLayout(); e->CheckGripperVisibility(); e->OnSetRollUpTimer(); e->OnKillRollUpTimer(); e->SaveRecentFloatingState(); e->AdjustPaneFrames(); e->RemoveNonValidPanes(); e->OnDockToRecentPos(); e->ConvertToTabbedDocument(); printf("cap '%ls' %d %d attached %d\n",(LPCWSTR)e->GetCaptionText(),e->GetPaneCount(),e->GetVisiblePaneCount(),0); 
 printf("can %d\n",e->CanBeDockedToPane(&a)); { CBasePane*p=e->PaneFromPoint(CPoint(1,1),5,1); }
 puts("empty created"); e->Create(L"e",WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME,CRect(10,10,200,200),&w.fr); e->OnPaneRecalcLayout(); Pump(); puts("size"); e->SetWindowPos(0,0,0,150,150,SWP_NOMOVE|SWP_NOZORDER); MINMAXINFO m{}; m.ptMinTrackSize={7,7}; e->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("min %ld %ld\n",m.ptMinTrackSize.x,m.ptMinTrackSize.y); puts("focus"); e->SendMessage(WM_SETFOCUS); puts("dbl"); e->SendMessage(WM_LBUTTONDBLCLK); puts("checkempty"); printf("%ld\n",(long)e->SendMessage(AFX_WM_CHECKEMPTYMINIFRAME)); printf("alive %d\n",Alive(e));
 Done(); }
