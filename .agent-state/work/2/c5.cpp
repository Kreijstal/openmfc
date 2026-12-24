#include "pf.h"
struct MF : CMultiPaneFrameWnd { DECLARE_SERIAL(MF) public: using CPaneFrameWnd::m_hEmbeddedBar; using CPaneFrameWnd::m_bCaptured;
 BOOL DockFrame(CPaneFrameWnd*f,AFX_DOCK_METHOD m) override { L("MF::DockFrame m%d",m); Ind i; BOOL b=CMultiPaneFrameWnd::DockFrame(f,m); L("-> %d",b); return b; }
 BOOL DockPane(CDockablePane*p) override { L("MF::DockPane(pane)"); return CMultiPaneFrameWnd::DockPane(p);} 
 CDockablePane* DockPane(BOOL&b) override { L("MF::DockPane"); Ind i; auto r=CPaneFrameWnd::DockPane(b); L("-> %d %d",r!=0,b); return r; }
 CDockablePane* DockPaneStandard(BOOL&b) override { L("MF::DockPaneStandard"); Ind i; auto r=CMultiPaneFrameWnd::DockPaneStandard(b); L("-> %d %d",r!=0,b); return r; }
 BOOL SetPreDockState(AFX_PREDOCK_STATE s,CBasePane*p,AFX_DOCK_METHOD m) override { L("MF::SetPreDockState %d %d %d",s,p!=0,m); Ind i; BOOL r=CMultiPaneFrameWnd::SetPreDockState(s,p,m); L("-> %d",r); return r; }
 BOOL OnBeforeDock() override { L("MF::OnBeforeDock"); Ind i; BOOL r=CMultiPaneFrameWnd::OnBeforeDock(); L("-> %d",r); return r; }
}; IMPLEMENT_SERIAL(MF,CMultiPaneFrameWnd,1)
PaneX* Fl(int id,CRect r){ PaneX*m=new PaneX; m->CDockablePane::Create(L"Multi",g_main,CRect(0,0,r.Width(),r.Height()),TRUE,id,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI,AFX_CBRS_REGULAR_TABS,AFX_CBRS_FLOAT|AFX_CBRS_CLOSE|AFX_CBRS_RESIZE); m->SetMiniFrameRTC(RUNTIME_CLASS(MF)); m->EnableDocking(CBRS_ALIGN_ANY); m->FloatPane(r); return m; }
int main(){ MakeMain(); SetCursorPos(1200,900); PaneX*a=Fl(300,CRect(50,60,250,210)); Pump(100); MF*f=(MF*)a->GetParentMiniFrame(); HWND h=*f; f->SetForegroundWindow(); Pump(200); printf("fg %d hit %d %d btns wfp %d\n",GetForegroundWindow()==h,(int)SendMessage(h,WM_NCHITTEST,0,MAKELPARAM(100,72)),(int)f->HitTest(CPoint(100,72),TRUE),WindowFromPoint(CPoint(100,72))==h);
 SetCursorPos(100,72); SendMessage(h,WM_LBUTTONDOWN,1,MAKELPARAM(46,-10)); printf("captured %d real %d\n",f->m_bCaptured,GetCapture()==h); SetCursorPos(300,300); SendMessage(h,WM_MOUSEMOVE,1,MAKELPARAM(246,220)); SendMessage(h,WM_LBUTTONUP,0,MAKELPARAM(246,220)); WR("f",h);
 Mouse(250+30,72); CRect r; f->GetWindowRect(r); Mouse(r.left+50,r.top+12); Mouse(r.left+50,r.top+12,LD); printf("captured %d\n",f->m_bCaptured); Mouse(r.left+70,r.top+42,LU); WR("f",h);
 END; }
