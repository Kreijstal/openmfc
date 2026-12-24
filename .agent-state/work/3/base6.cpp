#include "common.h"
#include "detour.h"
extern bool on; Detour *d1,*d2,*d3,*d4,*d5,*d6; char R0[60]; const char* RR(const RECT*r){ return r?Rc(*r):"null"; }
BOOL WINAPI Red(HWND w,const RECT*r,HRGN g,UINT f){ if(on)printf(" RedrawWindow(%s rgn %d flags %x)",RR(r),g!=0,f); return ORIG(d1,RedrawWindow(w,r,g,f)); }
BOOL WINAPI Inv(HWND w,const RECT*r,BOOL e){ if(on)printf(" InvalidateRect(%s %d)",RR(r),e); return ORIG(d2,InvalidateRect(w,r,e)); }
BOOL WINAPI Upd(HWND w){ if(on)printf(" UpdateWindow"); return ORIG(d3,UpdateWindow(w)); }
LRESULT WINAPI Snd(HWND w,UINT m,WPARAM a,LPARAM b){ if(on)printf(" SendMessage(%x)",m); return ORIG(d4,SendMessageW(w,m,a,b)); }
BOOL WINAPI Gwr(HWND w,RECT*r){ BOOL k=ORIG(d5,GetWindowRect(w,r)); if(on)printf(" GetWindowRect%s",Rc(*r)); return k; }
App app; bool on=false; int force=-1;
struct Bar : CMFCBaseToolBar { using CMFCBaseToolBar::OnAfterStretch; using CPane::m_cxLeftBorder; using CPane::m_rectVirtual; int paints=0; CSize CalcFixedLayout(BOOL a,BOOL b) override { return CSize(80,30); } CSize CalcSize(BOOL a) override { return CSize(80,30); }
 DWORD GetPaneStyle() const override { if(on) printf(" GetPaneStyle"); return CMFCBaseToolBar::GetPaneStyle(); } BOOL IsHorizontal() const override { if(on) printf(" IsHorizontal"); return CMFCBaseToolBar::IsHorizontal(); } BOOL IsFloating() const override { if(on) printf(" IsFloating"); return CMFCBaseToolBar::IsFloating(); } BOOL IsDocked() const override { if(on) printf(" IsDocked"); return CMFCBaseToolBar::IsDocked(); }
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(on)printf(" %x",m); if(m==WM_PAINT){++paints; if(on){ CRect r,c; ::GetUpdateRect(m_hWnd,r,0); GetClientRect(c); printf("[%s of %s]",Rc(r),Rc(c)); } } return CMFCBaseToolBar::WindowProc(m,w,l);} };
int main(){ Start(); Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); int id=100;
 d1=new Detour(L"user32","RedrawWindow",Red); d2=new Detour(L"user32","InvalidateRect",Inv); d3=new Detour(L"user32","UpdateWindow",Upd); d4=new Detour(L"user32","SendMessageW",Snd); d5=new Detour(L"user32","GetWindowRect",Gwr);
 for(int g=0;g<2;++g) for(int v=0;v<2;++v) for(force=0;force<1;++force) { Bar&b=*new Bar; b.CPane::Create(0,WS_CHILD|WS_VISIBLE|(v?CBRS_LEFT:CBRS_TOP)|(g?CBRS_GRIPPER:0),CRect(0,0,80,30),&f,id++); b.SetWindowPos(&CWnd::wndTop,100,200,80,90,SWP_SHOWWINDOW); MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)) DispatchMessage(&m); if(force&1) b.SetPaneStyle(b.CMFCBaseToolBar::GetPaneStyle()^CBRS_GRIPPER); if(force&2) b.ModifyStyle(b.GetStyle()&WS_DLGFRAME,WS_DLGFRAME&~b.GetStyle(),SWP_FRAMECHANGED); b.UpdateWindow(); printf("[pane style %x ws %x] ",b.CMFCBaseToolBar::GetPaneStyle(),b.GetStyle());
  for(int n: {0,5,-5}) { b.paints=0; printf("grip %d vert %d force %d n %d:",g,v,force,n); on=true; b.OnAfterStretch(n); on=false; P(" -> %d",b.paints);} b.DestroyWindow(); }
 Stop(); }
