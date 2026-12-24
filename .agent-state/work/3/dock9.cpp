#include "docklog.h"
#ifndef STYLES
#define STYLES CBRS_SIZE_DYNAMIC
#endif
void All(Bar&a,Bar&b){ bool o=lg; lg=false; a.P("  a"); b.P("  b"); lg=o; }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); SetWindowsHookEx(WH_GETMESSAGE,Hook,0,GetCurrentThreadId());
 for(DWORD st:{STYLES}){ Frame f; F=&f; lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,700,500)); FH=f; app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); printf("######## %lx\n",st);
 Bar a,b; Make(a,f,401,CBRS_TOP|st); a.EnableDocking(CBRS_ALIGN_ANY|(st&CBRS_FLOAT_MULTI)); Make(b,f,400,CBRS_TOP|st); b.EnableDocking(CBRS_ALIGN_ANY|(st&CBRS_FLOAT_MULTI)); f.DockControlBar(&a); f.DockControlBar(&b); f.RecalcLayout(1); Settle(); CDockContext&c=*b.m_pDockContext; All(a,b);
 auto tog=[&](const char*n){ printf("# toggle %s\n",n); lg=true; try{ c.ToggleDocking(); }catch(CException*e){ printf("threw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } lg=false; All(a,b); Dump(c,"  ctx"); };
 auto dr=[&](CPoint p,const char*n){ CPoint s=Cen(b); ::SetCursorPos(s.x,s.y); Settle(); Post(b,{{MV,0,{300,300}},{MV,0,p},{UP,0,p}}); lg=true; printf("# drag %s\n",n); c.StartDrag(s); lg=false; All(a,b); Settle(); };
 tog("1"); tog("2"); tog("3"); dr({300,490},"bottom"); tog("float"); tog("bottom again"); dr({350,300},"float"); tog("dock"); tog("float same"); dr({690,300},"right"); tog("f"); tog("d"); dr({109,250},"left"); tog("f"); tog("d"); dr({160,140},"top, on a"); tog("f"); tog("d"); dr({160,170},"second row"); tog("f"); tog("d"); dr({160,130},"above"); 
 c.m_uMRUDockID=0; tog("f"); c.m_rectMRUDockPos=CRect(150,50,200,76); tog("d no id"); tog("f"); c.m_uMRUDockID=0x999; c.m_rectMRUDockPos=CRect(150,50,200,76); tog("d bad id"); tog("f"); c.m_uMRUDockID=AFX_IDW_DOCKBAR_LEFT; c.m_rectMRUDockPos=CRect(-2,100,24,300); tog("d left set"); c.m_ptMRUFloatPos=CPoint(-20,50); tog("f negative"); tog("d"); c.m_ptMRUFloatPos=CPoint(420,350); c.m_dwMRUFloatStyle=CBRS_ALIGN_LEFT; tog("f left style");tog("d");
 lg=false; f.ShowControlBar(&b,FALSE,FALSE); tog("hidden f"); tog("hidden d"); f.ShowControlBar(&b,TRUE,FALSE); f.RecalcLayout(1); All(a,b); dr({300,300},"float"); if(st&CBRS_FLOAT_MULTI){ CDockContext&ca=*a.m_pDockContext; CPoint s=Cen(a); ::SetCursorPos(s.x,s.y); Settle(); CRect r; b.GetWindowRect(&r); CPoint p(r.left+5,r.bottom-2); Post(a,{{MV,0,{500,200}},{MV,0,p},{UP,0,p}}); puts("# drag a into the frame of b"); lg=true; ca.StartDrag(s); lg=false; Settle(); All(a,b); Dump(ca,"  ctxa"); tog("one of two"); tog("back"); dr({500,200},"out"); }
 a.DestroyWindow(); b.DestroyWindow(); f.DestroyWindow(); Settle(); }
 TerminateProcess(GetCurrentProcess(),0); }
