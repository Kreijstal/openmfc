#define WHAT RealRun();
void RealRun();
#include "p5.cpp"
void In2(DWORD fl,int x,int y,const char*t){ CPoint p(x,y); F->ClientToScreen(&p); printf(" >> %s\n",t); SetCursorPos(p.x,p.y); if(fl) mouse_event(fl,0,0,0,0); for(int i=0;i<6;++i){ Sleep(10); T(Pump()) } S(t); }
void RD(int mode){ printf("######## real mode %d\n",mode); int l=g_log; g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); A->SetDockingMode((AFX_DOCK_TYPE)mode); g_log=l; F->BringWindowToTop(); CRect r; A->GetWindowRect(r); F->ScreenToClient(r); int x=r.left+4,y=r.top+10;
 In2(0,x,y,"hover"); In2(MOUSEEVENTF_LEFTDOWN,x,y,"down"); In2(0,x+30,y+1,"row"); In2(0,x+37,y+52,"off"); In2(0,x+200,y+200,"out"); In2(0,x+210,y+220,"out2"); In2(0,x+20,10,"back to top"); In2(0,x+40,12,"on top"); In2(0,5,300,"to left");  In2(0,5,310,"to left2"); In2(MOUSEEVENTF_LEFTUP,5,310,"up"); g_log=0; F->DockPane(A,AFX_IDW_DOCKBAR_TOP); g_log=l; }
void RealRun(){ RD(1); RD(2); }
