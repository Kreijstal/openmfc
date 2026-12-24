#include "common.h"
App app; bool on=false;
struct Bar : CMFCBaseToolBar { using CMFCBaseToolBar::OnAfterStretch; using CMFCBaseToolBar::OnShowControlBarMenu; bool dockedSay=false; int dk=0;
 CSize CalcFixedLayout(BOOL a,BOOL b) override { return CSize(80,30); }
 CSize CalcSize(BOOL a) override { return CSize(80,30); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m==WM_PAINT&&on){ RECT r; BOOL k=::GetUpdateRect(m_hWnd,&r,0); P(" bar%d paint %d %s",GetDlgCtrlID(),k,Rc(r)); } return CMFCBaseToolBar::WindowProc(m,w,l);} };
template<class T> const char* N(T*w){ return w? w->GetRuntimeClass()->m_lpszClassName:"-"; }
LRESULT CALLBACK Hook(int c,WPARAM w,LPARAM l){ CWPSTRUCT*s=(CWPSTRUCT*)l; if(on&&s->message!=WM_GETICON) P(" %s msg %x %llx",N(CWnd::FromHandlePermanent(s->hwnd)),s->message,(unsigned long long)s->wParam&0xffff); return CallNextHookEx(0,c,w,l); }
int main(){ Start(); SetWindowsHookEx(WH_CALLWNDPROC,Hook,0,GetCurrentThreadId());
 Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.RecalcLayout();
 Bar* bs[4]; int k=0; for(auto&b:bs){ b=new Bar; b->CPane::Create(0,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,CRect(0,0,80,30),&f,100+k++); b->SetPaneStyle(CBRS_ALIGN_TOP|CBRS_TOOLTIPS|CBRS_SIZE_DYNAMIC); b->EnableDocking(CBRS_ALIGN_ANY); if(k<4)f.DockPane(b); }
 bs[3]->SetWindowPos(0,100,200,80,30,SWP_NOZORDER);
 Pump();
 auto go=[&](const char*t,Bar*b){ Pump(); P("%s docked %d floating %d row %d site %d parent %s",t,b->IsDocked(),b->IsFloating(),b->GetDockSiteRow()!=0,b->GetParentDockSite()!=0,N(b->GetParent())); on=true; b->OnAfterStretch(0); on=false; b->OnAfterStretch(9); RECT r; P(" pending %d",GetUpdateRect(b->m_hWnd,&r,0)); on=true; b->OnAfterStretch(5); P(" -parent"); b->OnAfterChangeParent(&f); b->OnAfterChangeParent(bs[1]->GetParent()); P(" menu %d",b->OnShowControlBarMenu(CPoint(3,3))); on=false; };
 go("docked",bs[0]); go("undocked",bs[3]);
 bs[0]->ShowWindow(SW_HIDE); go("docked hidden",bs[0]); bs[0]->ShowWindow(SW_SHOW);
 bs[1]->FloatPane(CRect(300,300,400,340)); go("floating",bs[1]); go("docked again",bs[0]);
 bs[2]->SetPaneAlignment(CBRS_ALIGN_LEFT); go("docked2",bs[2]);
 bs[3]->SetPaneStyle(CBRS_ALIGN_LEFT|CBRS_SIZE_DYNAMIC); go("undocked left",bs[3]); bs[3]->SetPaneStyle(CBRS_ALIGN_TOP|CBRS_FLOATING); go("undocked floating style",bs[3]);
 Stop(); }
