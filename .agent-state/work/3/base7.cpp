#include "common.h"
#include "detour.h"
App app; bool on=false; Detour*d1,*d2,*d3,*d4,*d5;
BOOL WINAPI Gcr(HWND w,RECT*r){ BOOL k=ORIG(d1,GetClientRect(w,r)); if(on)printf(" GetClientRect%s",Rc(*r)); return k; }
BOOL WINAPI Gwr(HWND w,RECT*r){ BOOL k=ORIG(d2,GetWindowRect(w,r)); if(on)printf(" GetWindowRect%s",Rc(*r)); return k; }
BOOL WINAPI Vis(HWND w){ BOOL k=ORIG(d3,IsWindowVisible(w)); if(on)printf(" IsWindowVisible"); return k; }
LONG WINAPI Gwl(HWND w,int i){ LONG k=ORIG(d4,GetWindowLongW(w,i)); if(on)printf(" GetWindowLong %d",i); return k; }
struct Bar : CMFCBaseToolBar { using CMFCBaseToolBar::OnAfterStretch; using CPane::m_rectVirtual; using CPane::m_rectDragImmediate; int paints=0; bool nc=false,calc=false; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(m==WM_PAINT)++paints; if(nc&&m==WM_NCCALCSIZE) return 0; return CMFCBaseToolBar::WindowProc(m,w,l);} CSize CalcFixedLayout(BOOL a,BOOL b) override { return calc?CSize(80,30):CMFCBaseToolBar::CalcFixedLayout(a,b); } CSize CalcSize(BOOL a) override { return calc?CSize(80,30):CMFCBaseToolBar::CalcSize(a); } };
int main(){ Start(); Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=&f; 
 d1=new Detour(L"user32","GetClientRect",Gcr); d2=new Detour(L"user32","GetWindowRect",Gwr); d3=new Detour(L"user32","IsWindowVisible",Vis); d4=new Detour(L"user32","GetWindowLongW",Gwl);
 for(int k=0;k<8;++k) { Bar&b=*new Bar; b.nc=k&1; b.calc=k&2; b.CPane::Create(0,WS_CHILD|WS_VISIBLE|CBRS_TOP|((k&4)?CBRS_GRIPPER:0),CRect(0,0,80,30),&f,100+k); for(CSize z: {CSize(80,30),CSize(80,90),CSize(81,30),CSize(20,30)}) { b.SetWindowPos(&CWnd::wndTop,100,200,z.cx,z.cy,SWP_SHOWWINDOW|SWP_FRAMECHANGED); b.UpdateWindow(); for(int n: {0,3}) { b.paints=0; CRect r; b.GetClientRect(r); printf("nc %d calc %d grip %d size %d %d client %d %d virt %s n %d:",k&1,(k>>1)&1,k>>2,z.cx,z.cy,r.right,r.bottom,Rc(b.m_rectVirtual),n); on=true; b.OnAfterStretch(n); on=false; P(" -> %d",b.paints); } } b.DestroyWindow(); }
 Stop(); }
