#define NOPOS
#include "ls.h"
struct TB:Log<CMFCToolBar>{ TB(const char*s):Log(s){} BOOL OnUserToolTip(CMFCToolBarButton*,CString&) const override { return FALSE; } void OnUpdateCmdUI(CFrameWnd*,BOOL) override {} BOOL AllowShowOnList() const override {return TRUE;} };
BEGIN
  g_log=0; Frame f; f.Make(); Sites(f); TB a("a"),b("b"); int id=120; for(TB*p:{&a,&b}){ printf("create %d\n",p->CreateEx(&f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER|CBRS_SIZE_DYNAMIC,CRect(1,1,1,1),id++)); for(int i=0;i<4;++i) p->InsertButton(CMFCToolBarButton(1000+i,-1,L"")); p->SetWindowText(L"Bar"); p->EnableDocking(CBRS_ALIGN_ANY); f.DockPane(p); }
  f.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump(); a.Dump("a"); b.Dump("b"); g_log=1; auto*T1=f.Site(0x2000),*R1=f.Site(0x4000);
  puts("## float"); T(printf("%d\n",a.FloatPane(CRect(300,300,500,400),DM_UNKNOWN,true))) Pump(); a.Dump("a"); b.Dump("b"); puts("## recent"); T(a.GetParentMiniFrame(TRUE)->SendMessage(WM_NCLBUTTONDBLCLK,HTCAPTION,MAKELPARAM(330,305))) Pump(); a.Dump("a"); b.Dump("b");
  puts("## right"); T(printf("%d\n",a.DockPane(R1,NULL,DM_RECT))) Pump(); a.Dump("a"); b.Dump("b"); puts("## dbl"); CRect r; a.GetWindowRect(r); SetCursorPos(r.left+4,r.top+4); T(a.SendMessage(WM_LBUTTONDBLCLK,1,MAKELPARAM(4,4))) a.SendMessage(WM_LBUTTONUP,0,MAKELPARAM(4,4)); Pump(); a.Dump("a");
  puts("## hide"); a.ShowPane(FALSE,FALSE,FALSE); a.Dump("a"); a.ShowPane(TRUE,FALSE,FALSE); a.Dump("a"); T(a.SaveState(L"Tb")) T(printf("%d\n",b.LoadState(L"Tb"))) b.Dump("b"); puts("## destroy"); a.DestroyWindow(); b.DestroyWindow(); f.DestroyWindow();
  puts("end"); END; }
