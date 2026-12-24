#include "o3.h"
#include <afxribbonpanelmenu.h>
#include <afxautohidedocksite.h>
#include <afxrebar.h>
#include <afxdropdowntoolbar.h>
struct Ap:CWinAppEx{ void K(){ SetRegistryKey(L"OpenMFC office2003 probes"); InitKeyboardManager(); InitContextMenuManager(); } } theApp;
struct D3:M3{ bool log=true;
 void OnFillHighlightedArea(CDC*d,CRect r,CBrush*b,CMFCToolBarButton*p)override{ if(log)printf("  >OnFillHighlightedArea (%d,%d,%d,%d) %s btn %d\n",r.left,r.top,r.right,r.bottom,b?N(BC(b->m_hObject)).c_str():"null",p!=0); M3::OnFillHighlightedArea(d,r,b,p); }
 void OnFillBarBackground(CDC*d,CBasePane*b,CRect a,CRect c,BOOL n)override{ if(log)printf("  >OnFillBarBackground %s (%d,%d,%d,%d) (%d,%d,%d,%d) %d\n",b?CString(b->GetRuntimeClass()->m_lpszClassName).GetString()?b->GetRuntimeClass()->m_lpszClassName:"":"null",a.left,a.top,a.right,a.bottom,c.left,c.top,c.right,c.bottom,n); M3::OnFillBarBackground(d,b,a,c,n); }
 BOOL IsToolbarRoundShape(CMFCToolBar*b)override{ if(log)puts("  >Round"); return M3::IsToolbarRoundShape(b); }
};
template<class T> struct Dlg:T{ void D(BOOL b){ this->m_bIsDlgControl=b; } };
struct Fr:CFrameWndEx{ void PostNcDestroy()override{} };
int main(){ Start(); theApp.K(); D3*pm=new D3; D3&m=*pm; AFX_GLOBAL_DATA&g=*GetGlobalData(); Fr f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,600,400)); puts("b"); theApp.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY);
 Dlg<CMFCToolBar> t1,t2,t3; Dlg<CMFCMenuBar> mb; Dlg<CMFCStatusBar> sb; Dlg<CDockablePane> dp; Dlg<CMFCTasksPane> tp; Dlg<CMFCCaptionBar> cb; Dlg<CMFCReBar> rb; Dlg<CMFCColorBar> col; Dlg<CMFCPopupMenuBar> pb; Dlg<CMFCRibbonPanelMenuBar> rp; Dlg<CMFCRibbonBar> rib; Dlg<CMFCRibbonStatusBar> rsb; Dlg<CMFCDropDownToolBar> dd; Dlg<CAutoHideDockSite> ah; Dlg<CDockSite> ds; Dlg<CMFCOutlookBar> ob;
 puts("c"); DWORD st=WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER|CBRS_SIZE_DYNAMIC;
 printf("c %d",t1.Create(&f,st,101)); printf(" %d",t2.Create(&f,st,102)); printf(" %d",t3.Create(&f,st,103)); mb.Create(&f,st,104); sb.Create(&f); dp.Create(L"dp",&f,CRect(0,0,100,100),TRUE,105,WS_CHILD|WS_VISIBLE|CBRS_LEFT); tp.Create(L"tp",&f,CRect(0,0,100,100),TRUE,106,WS_CHILD|WS_VISIBLE|CBRS_LEFT); cb.Create(WS_CHILD|WS_VISIBLE,&f,107,30); rb.Create(&f); pb.Create(&f); 
 dd.Create(&f,st,109); rsb.Create(&f); ob.Create(L"ob",&f,CRect(0,0,100,100),110,WS_CHILD|WS_VISIBLE|CBRS_LEFT);
 for(CMFCToolBar*t:{(CMFCToolBar*)&t1,(CMFCToolBar*)&t2,(CMFCToolBar*)&t3})for(int i=0;i<4;++i)t->InsertButton(CMFCToolBarButton(200+i,-1,L"btn"));
 t1.EnableDocking(CBRS_ALIGN_ANY); t2.EnableDocking(CBRS_ALIGN_ANY); t3.EnableDocking(CBRS_ALIGN_ANY); mb.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&mb); f.DockPane(&t1); f.DockPane(&t2,AFX_IDW_DOCKBAR_LEFT); t3.FloatPane(CRect(300,300,400,350)); f.ShowWindow(SW_SHOWNOACTIVATE); f.RecalcLayout(); puts("");
 MSG ms; while(PeekMessage(&ms,0,0,0,PM_REMOVE)){ TranslateMessage(&ms); DispatchMessage(&ms); }
 m.log=false; if(getenv("OFFSET")){ dp.SetWindowPos(0,40,30,80,70,SWP_NOZORDER); ob.SetWindowPos(0,70,50,80,70,SWP_NOZORDER); cb.SetWindowPos(0,33,90,80,30,SWP_NOZORDER); t1.SetWindowPos(0,60,3,90,26,SWP_NOZORDER); m.log=true; } printf("handles %d\n",m.m_hThemeWindow!=0); m.Mark(); Setup(m);
 struct{const char*n;CBasePane*p;CWnd*w;}bars[]={{"toolbar top",&t1},{"toolbar left",&t2},{"toolbar float",&t3},{"menubar",&mb},{"statusbar",&sb},{"dockable",&dp},{"tasks",&tp},{"caption",&cb},{"rebar",&rb},{"colorbar",&col},{"popupbar",&pb},{"panelbar",&rp},{"ribbon",&rib},{"ribstatus",&rsb},{"dropdown",&dd},{"autohidesite",&ah},{"docksite",&ds},{"docksite top",(CBasePane*)t1.GetParentDockSite()},{"outlook",&ob}};
 CRect z(0,0,0,0);
 for(auto&b:bars){ if(!b.p){ printf("%s null\n",b.n); continue; } CRect w(0,0,0,0); if(b.p->m_hWnd)b.p->GetWindowRect(w); CRect c(0,0,std::min<int>(w.Width(),100),std::min<int>(w.Height(),60)); if(c.IsRectEmpty())c=CRect(0,0,50,30);
  printf("## %s hwnd %d horz %d float %d (%d,%d)\n",b.n,b.p->m_hWnd!=0,b.p->IsHorizontal(),b.p->IsFloating(),w.Width(),w.Height());
  for(int nc=0;nc<2;++nc){ printf("%s fill nc%d\n",b.n,nc); Guard([&]{ Meta d; m.OnFillBarBackground(&d,b.p,c,z,nc); d.Done(); }); }
  printf("%s fill clip\n",b.n); Guard([&]{ Meta d; m.OnFillBarBackground(&d,b.p,c,CRect(5,6,20,17),0); d.Done(); });
  printf("%s border\n",b.n); Guard([&]{ Meta d; CRect q=c; m.OnDrawPaneBorder(&d,b.p,q); d.Done(); printf("  rect %d %d %d %d style %lx\n",q.left,q.top,q.right,q.bottom,b.p->GetPaneStyle()); });
  for(int h=0;h<2;++h){ CRect q=h?CRect(2,3,9,25):CRect(2,3,25,10); printf("%s gripper %d\n",b.n,h); Guard([&]{ Meta d; m.OnDrawBarGripper(&d,q,h,b.p); d.Done(); }); printf("%s sep %d\n",b.n,h); Guard([&]{ Meta d; m.OnDrawSeparator(&d,b.p,q,h); d.Done(); }); }
  if(b.p->IsKindOf(RUNTIME_CLASS(CMFCToolBar))) printf("%s round %d\n",b.n,m.IsToolbarRoundShape((CMFCToolBar*)b.p));
 }
 printf("round null\n"); Guard([&]{ printf(" %d\n",m.IsToolbarRoundShape(0)); });
 t1.D(1); mb.D(1); pb.D(1); sb.D(1); for(auto&b:bars)if(b.p==&t1||b.p==&mb||b.p==&pb||b.p==&sb){ CRect c(0,0,50,30); printf("dlg %s fill\n",b.n); Guard([&]{ Meta d; m.OnFillBarBackground(&d,b.p,c,z,0); d.Done(); }); printf("dlg %s border\n",b.n); Guard([&]{ Meta d; CRect q=c; m.OnDrawPaneBorder(&d,b.p,q); d.Done(); }); printf("dlg %s grip\n",b.n); Guard([&]{ Meta d; m.OnDrawBarGripper(&d,CRect(2,3,9,25),1,b.p); d.Done(); }); printf("dlg %s sep\n",b.n); Guard([&]{ Meta d; m.OnDrawSeparator(&d,b.p,CRect(2,3,9,25),1); d.Done(); }); }
 puts("END"); Quit(); }
