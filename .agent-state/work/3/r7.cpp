#include "rb.h"
#include <afxdlgs.h>
struct R7:RB{ using CMFCReBar::m_pDockSite; using CMFCReBar::m_nID; using CMFCReBar::m_pParentDockBar; using CMFCReBar::m_pDockBarRow; using CMFCReBar::m_bVisible; using CMFCReBar::m_bRecentVisibleState; using CMFCReBar::m_bIsDlgControl; using CMFCReBar::m_bEnableIDChecking; using CMFCReBar::m_cxLeftBorder; using CMFCReBar::m_cyTopBorder; using CMFCReBar::m_cxRightBorder; using CMFCReBar::m_cyBottomBorder; using CMFCReBar::m_sizeMin; using CMFCReBar::m_rectBar; using CMFCReBar::m_dockMode; };
static void M(R7&r,CWnd*p){ P("  site %d id %x dockbar %d row %d vis %d recent %d dlg %d idchk %d borders %d %d %d %d min %d %d mode %d dockmode %d closed %d resizable %d horz %d enabled %lx\n",r.m_pDockSite==0?0:(CWnd*)r.m_pDockSite==p?1:2,r.m_nID,r.m_pParentDockBar!=0,r.m_pDockBarRow!=0,r.m_bVisible,r.m_bRecentVisibleState,r.m_bIsDlgControl,r.m_bEnableIDChecking,r.m_cxLeftBorder,r.m_cyTopBorder,r.m_cxRightBorder,r.m_cyBottomBorder,r.m_sizeMin.cx,r.m_sizeMin.cy,r.m_dockMode,r.GetDockingMode(),r.CanBeClosed(),r.CanBeResized(),r.IsHorizontal()!=0,r.GetEnabledAlignment()); }
struct Pl:CFrameWnd{ void RecalcLayout(BOOL b)override{ if(gLog)P("  [plain Recalc]\n"); CFrameWnd::RecalcLayout(b);} };
struct VM:CMFCVisualManager{ VM():CMFCVisualManager(TRUE){} };
class LVM:public CMFCVisualManagerOffice2003{ DECLARE_DYNCREATE(LVM) public: 
 void OnFillBarBackground(CDC*d,CBasePane*b,CRect r,CRect c,BOOL n)override{ if(gLog)P("  vm.fill %hs %d %d %d %d clip %d %d %d %d nc %d\n",b?b->GetRuntimeClass()->m_lpszClassName:"-",r.left,r.top,r.right,r.bottom,c.left,c.top,c.right,c.bottom,n); CMFCVisualManagerOffice2003::OnFillBarBackground(d,b,r,c,n);} 
 void OnDrawPaneBorder(CDC*d,CBasePane*b,CRect&r)override{ if(gLog)P("  vm.border %hs %d %d %d %d\n",b?b->GetRuntimeClass()->m_lpszClassName:"-",r.left,r.top,r.right,r.bottom); CMFCVisualManagerOffice2003::OnDrawPaneBorder(d,b,r);} 
 void OnDrawBarGripper(CDC*d,CRect r,BOOL h,CBasePane*b)override{ if(gLog)P("  vm.gripper %hs %d %d %d %d h %d\n",b?b->GetRuntimeClass()->m_lpszClassName:"-",r.left,r.top,r.right,r.bottom,h); CMFCVisualManagerOffice2003::OnDrawBarGripper(d,r,h,b);} 
 void FillReBarPane(CDC*d,CBasePane*b,CRect r)override{ if(gLog)P("  vm.fillrebar %hs %d %d %d %d\n",b?b->GetRuntimeClass()->m_lpszClassName:"-",r.left,r.top,r.right,r.bottom); CMFCVisualManagerOffice2003::FillReBarPane(d,b,r);} 
}; IMPLEMENT_DYNCREATE(LVM,CMFCVisualManagerOffice2003)
template<class F> static void Try(const char*t,CWnd*p,F mk){ P("%s: ",t); try{ R7 r; BOOL ok=mk(r); P("%d\n",ok); if(r.m_hWnd){ M(r,p); P("  owner %d parent %d\n",r.GetOwner()==p,r.GetParent()==p); r.DestroyWindow(); } }catch(CException*e){ P("%hs\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 { R7 r; M(r,0); }
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump();
 Pl*p=new Pl; p->Create(0,L"p",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); CWnd in; in.CreateEx(0,L"Static",L"",WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),f,99); CWnd top; top.CreateEx(0,L"Static",L"",WS_POPUP,CRect(0,0,50,50),0,0);
 Try("frame",f,[&](R7&r){ return r.Create(f);}); P("pane %d\n",f->GetPane(AFX_IDW_REBAR)!=0);
 Try("frame twice id",f,[&](R7&r){ return r.Create(f,0,WS_CHILD|CBRS_BOTTOM,55);});
 Try("plain",p,[&](R7&r){ return r.Create(p);}); Try("child wnd",&in,[&](R7&r){ return r.Create(&in);}); Try("popup",&top,[&](R7&r){ return r.Create(&top);});
 { CWnd none; Try("no hwnd",&none,[&](R7&r){ return r.Create(&none);}); }
 CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(LVM));
 for(DWORD st:{(DWORD)CBRS_TOP,(DWORD)CBRS_TOP|CBRS_GRIPPER,(DWORD)CBRS_TOP|CBRS_BORDER_ANY|CBRS_BORDER_3D,(DWORD)CBRS_LEFT|CBRS_GRIPPER}){ P("== nc %lx\n",st); R7 r; r.Create(f,RBS_BANDBORDERS,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|st); TB t; t.Mk(f); r.AddBar(&t); if(1){ for(int b=0;b<2;++b)for(int h=0;h<2;++h){ CSize z=r.CalcFixedLayout(b,h); P("calc %d %d -> %d %d\n",b,h,z.cx,z.cy);} } r.SetWindowPos(0,10,20,200,40,SWP_NOZORDER); Pump(); CRect c; r.GetClientRect(c); CPoint o(0,0); ::ClientToScreen(r.m_hWnd,&o); CRect w; ::GetWindowRect(r.m_hWnd,w); P("client %d %d off %d %d\n",c.right,c.bottom,o.x-w.left,o.y-w.top); gLog=true; r.OnNcPaint(); P("-paint\n"); r.RedrawWindow(0,0,RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW|RDW_FRAME|RDW_ALLCHILDREN); P("-erase\n"); { CClientDC d(&r); P("%d\n",r.OnEraseBkgnd(&d)); } gLog=false; t.DestroyWindow(); r.DestroyWindow(); }
 END; }
