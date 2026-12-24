#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>
#include <cstdio>
#include <string>
#include <functional>
#include <initializer_list>
CWinApp app; bool lg=true; int depth=0;
#define LOG(...) do{ if(lg){ printf("%*s",depth*2,""); printf(__VA_ARGS__); puts(""); } }while(0)
#define R4(r) (int)(r).left,(int)(r).top,(int)(r).right,(int)(r).bottom
struct Frame; Frame*F; struct Bar; HWND FH;
int Id(CWnd*w){ return w?w->GetDlgCtrlID():-1; }
void Dump(CDockContext&c,const char*n){ printf("%s: last %d,%d rect %d,%d,%d,%d size %d,%d dither %d | dragH %d,%d,%d,%d dragV %d,%d,%d,%d frmH %d,%d,%d,%d frmV %d,%d,%d,%d\n   site %d dock %lx over %lx style %lx flip %d force %d dc %d drag %d hit %d | mru id %x rect %d,%d,%d,%d fst %lx fpos %d,%d\n",n,c.m_ptLast.x,c.m_ptLast.y,R4(c.m_rectLast),c.m_sizeLast.cx,c.m_sizeLast.cy,c.m_bDitherLast,R4(c.m_rectDragHorz),R4(c.m_rectDragVert),R4(c.m_rectFrameDragHorz),R4(c.m_rectFrameDragVert),c.m_pDockSite!=0,c.m_dwDockStyle,c.m_dwOverDockStyle,c.m_dwStyle,c.m_bFlip,c.m_bForceFrame,c.m_pDC!=0,c.m_bDragging,c.m_nHitTest,c.m_uMRUDockID,R4(c.m_rectMRUDockPos),c.m_dwMRUFloatStyle,c.m_ptMRUFloatPos.x,c.m_ptMRUFloatPos.y); }
struct Bar:CToolBar{
 CSize CalcDynamicLayout(int n,DWORD m)override{ CSize z=CToolBar::CalcDynamicLayout(n,m); LOG("dyn %d %x = %d,%d",n,m,z.cx,z.cy); return z; }
 CSize CalcFixedLayout(BOOL s,BOOL h)override{ CSize z=CToolBar::CalcFixedLayout(s,h); LOG("fix %d %d = %d,%d",s,h,z.cx,z.cy); return z; }
 void OnBarStyleChange(DWORD a,DWORD b)override{ LOG("barstyle %lx %lx",a,b); CToolBar::OnBarStyleChange(a,b); }
 void DelayShow(BOOL b)override{ LOG("delayshow %d",b); CToolBar::DelayShow(b); }
 void P(const char*n){ CRect r; GetWindowRect(&r); CRect f=r; ::MapWindowPoints(0,FH,(POINT*)&f,2); CFrameWnd*p=GetParentFrame(); CRect q; p->GetWindowRect(&q); printf("%s: at %d,%d,%d,%d floating %d dockbar %x style %lx vis %d mru %u parent style %lx",n,R4(f),IsFloating(),m_pDockBar?m_pDockBar->GetDlgCtrlID():0,m_dwStyle,IsWindowVisible(),m_nMRUWidth,m_pDockBar?m_pDockBar->m_dwStyle:0); if(p->m_hWnd!=FH)printf(" mini %d,%d,%d,%d ws %lx",R4(q),p->GetStyle()); puts(""); }
};
struct Frame:CFrameWnd{ void PostNcDestroy()override{} void RecalcLayout(BOOL b)override{ LOG("recalc %d",b); ++depth; CFrameWnd::RecalcLayout(b); --depth; }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ return CFrameWnd::WindowProc(m,w,l);} };
void Pump(){ MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)){ TranslateMessage(&m); DispatchMessage(&m);} }
void Make(Bar&b,Frame&f,int id,DWORD st,int n=5){ bool o=lg; lg=false; b.CreateEx(&f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|st,CRect(0,0,0,0),id); UINT ids[]={100,101,0,102,103,104,0,105,106,107}; CBitmap bm; bm.CreateBitmap(16*8,15,1,4,0); b.SetBitmap((HBITMAP)bm.Detach()); b.SetButtons(ids,n); b.SetWindowText(L"bar"); lg=o; }
CDockContext*HC; bool brief=false;
void Short(CDockContext&c,const char*n){ printf("  %s last %d,%d rect %d,%d,%d,%d size %d,%d dith %d over %lx style %lx flip %d force %d drag %d hit %d dc %d H %d,%d,%d,%d V %d,%d,%d,%d fH %d,%d,%d,%d fV %d,%d,%d,%d\n",n,c.m_ptLast.x,c.m_ptLast.y,R4(c.m_rectLast),c.m_sizeLast.cx,c.m_sizeLast.cy,c.m_bDitherLast,c.m_dwOverDockStyle,c.m_dwStyle,c.m_bFlip,c.m_bForceFrame,c.m_bDragging,c.m_nHitTest,c.m_pDC!=0,R4(c.m_rectDragHorz),R4(c.m_rectDragVert),R4(c.m_rectFrameDragHorz),R4(c.m_rectFrameDragVert)); }
LRESULT CALLBACK Hook(int c,WPARAM w,LPARAM l){ MSG*m=(MSG*)l; if(c==HC_ACTION&&w==PM_REMOVE&&HC&&(m->message==WM_MOUSEMOVE||m->message==WM_KEYDOWN||m->message==WM_KEYUP||m->message==WM_LBUTTONUP||m->message==WM_RBUTTONDOWN)){ Short(*HC,"at"); printf("  > %x %x pt %d,%d cap %d\n",m->message,(int)m->wParam,(int)m->pt.x,(int)m->pt.y,::GetCapture()?::GetDlgCtrlID(::GetCapture()):0); } return CallNextHookEx(0,c,w,l); }
struct Ev{ UINT m; WPARAM w; CPoint p; }; const UINT MV=WM_MOUSEMOVE,KD=WM_KEYDOWN,KU=WM_KEYUP,UP=WM_LBUTTONUP;
void Post(HWND t,std::initializer_list<Ev> e){ for(auto&x:e){ if(x.m==MV||x.m==UP)::SetCursorPos(x.p.x,x.p.y); ::PostMessage(t,x.m,x.w,0); } }
void Settle(){ bool o=lg; lg=false; HC=0; for(int i=0;i<3;++i){ Pump(); Sleep(1);} lg=o; }
CPoint Cen(CWnd&w){ CRect r; w.GetWindowRect(&r); return CPoint(r.left+3,r.top+12); }
void DragFrom(Bar&b,CPoint s,std::initializer_list<Ev> e,const char*n){ Settle(); printf("## %s from %d,%d\n",n,s.x,s.y); ::SetCursorPos(s.x,s.y); Settle(); HWND t=b; Post(t,e); HC=b.m_pDockContext; b.m_pDockContext->StartDrag(s); HC=0; Dump(*b.m_pDockContext,"end"); lg=false; F->RecalcLayout(1); lg=true; b.P("bar"); Settle(); b.P("settled"); }
