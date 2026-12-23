#define NOPOS
#include "h.h"
int choose=0, allow=1, after=1;
void Items(HMENU m,int d){ for(int i=0;i<GetMenuItemCount(m);++i){ wchar_t s[200]=L""; MENUITEMINFOW q{sizeof q,MIIM_ID|MIIM_STATE|MIIM_STRING|MIIM_FTYPE|MIIM_SUBMENU}; q.dwTypeData=s;q.cch=200; GetMenuItemInfoW(m,i,TRUE,&q); printf("%*sitem %u '%ls' state %x type %x\n",d,"",q.wID,s,q.fState,q.fType); if(q.hSubMenu) Items(q.hSubMenu,d+2);} }
template<class B> struct M : Log<B> { M(const char*s):Log<B>(s){} BOOL OnBeforeShowPaneMenu(CMenu&m) override { L("%s.OnBeforeShowPaneMenu",this->n); Items(m,4); return allow; } BOOL OnAfterShowPaneMenu(int r) override { L("%s.OnAfterShowPaneMenu %d",this->n,r); return after; } using B::m_recentDockInfo; };
struct MP : M<CPane> { MP(const char*s):M(s){} CSize CalcFixedLayout(BOOL,BOOL h) override { return h?CSize(100,24):CSize(24,100);} BOOL auto1=0,tab1=0; BOOL CanAutoHide() const override { return auto1;} BOOL CanBeTabbedDocument() const override { return tab1;} };
struct DP : M<CDockablePane> { DP(const char*s):M(s){} };
LRESULT CALLBACK Msg(int c,WPARAM w,LPARAM l){ return CallNextHookEx(0,c,w,l); }
void CALLBACK Close(HWND,UINT,UINT_PTR id,DWORD){ CMFCPopupMenu*p=CMFCPopupMenu::GetSafeActivePopupMenu(); if(p){ KillTimer(0,id); CMFCPopupMenuBar*b=p->GetMenuBar(); if(g_log) printf("  popup %d items\n",b->GetCount()); if(choose){ for(int i=0;i<b->GetCount();++i) if((int)b->GetButton(i)->m_nID==choose){ CRect r; b->GetItemRect(i,r); b->ClientToScreen(r);  CPoint c=r.CenterPoint(); b->ScreenToClient(&c); if(b->GetButton(i)->m_nStyle&TBBS_DISABLED){puts("disabled");break;} for(int k=0;k<=i;++k) if(!(b->GetButton(k)->m_nStyle&TBBS_DISABLED)) PostMessage(p->m_hWnd,WM_KEYDOWN,VK_DOWN,0); PostMessage(p->m_hWnd,WM_KEYDOWN,VK_RETURN,0); return; } } p->PostMessage(WM_CLOSE); return; } HWND h=FindWindowW(L"#32768",0); if(h){ KillTimer(0,id); puts("  native menu"); EndMenu(); } }
struct MF : CMDIFrameWndEx { using CMDIFrameWndEx::m_dockManager; int conv=0; BOOL CanConvertControlBarToMDIChild() override { return conv; } }; struct Ch : CMDIChildWndEx {};
template<class P> void Show(P&p,const char*t){ printf("######## %s %s\n",p.n,t); SetTimer(0,0,100,Close); BOOL r=9; T(r=p.OnShowControlBarMenu(CPoint(200,200))) printf("== %d\n",r); for(int i=0;i<12;++i){Pump(); Sleep(20);} }
BEGIN
  g_log=0; CMenu mb; mb.CreateMenu(); CMenu sub; sub.CreatePopupMenu(); sub.AppendMenu(0,1,L"x"); mb.AppendMenu(MF_POPUP,(UINT_PTR)sub.m_hMenu,L"W"); struct Q:MF{ BOOL OnCreateClient(LPCREATESTRUCT c,CCreateContext*) override { return CreateClient(c,NULL); } HMENU m=0; BOOL PreCreateWindow(CREATESTRUCT&c) override { BOOL r=MF::PreCreateWindow(c); c.hMenu=m; return r; } } f; f.m=mb.m_hMenu; puts("a"); f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,700,500)); puts("b"); 
  CMDITabInfo ti; f.EnableMDITabbedGroups(TRUE,ti); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY);
  DP d("d"),e("e"); int id=103; for(DP*p:{&d,&e}) { p->Create(L"Dock",&f,CRect(0,0,200,200),TRUE,id++,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI,AFX_CBRS_REGULAR_TABS,AFX_CBRS_FLOAT|AFX_CBRS_CLOSE|AFX_CBRS_RESIZE|AFX_CBRS_AUTOHIDE); p->EnableDocking(CBRS_ALIGN_ANY); f.DockPane(p);} g_names[(CWnd*)&f]="frame"; f.ShowWindow(SW_SHOW); Pump(); g_log=1;
  app.InitContextMenuManager(); Show(d,"docked"); 
  choose=-104; Show(d,"to autohide"); printf("ah %d\n",d.IsAutoHideMode()); choose=0; Show(d,"in autohide"); choose=-104; Show(d,"back"); printf("ah %d\n",d.IsAutoHideMode());
  d.SetMDITabbed(TRUE); choose=0; Show(d,"flag doc"); d.SetMDITabbed(FALSE);
  g_log=0; f.DockPane(&d); CDockablePane*tb=0; T(e.AttachToTabWnd(&d,DM_STANDARD,TRUE,&tb)) g_log=1; choose=0; Show(d,"tabbed"); Show(e,"tabbed"); choose=-102; Show(e,"tabbed float"); printf("fl %d %d\n",e.IsFloating(),d.IsFloating());
  puts("end"); END; }
