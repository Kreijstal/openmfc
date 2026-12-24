#include "pf.h"
// real drags of frames that FloatPane made
void Drag(CPoint a,CPoint b,int rest=0){  if(HWND h=::GetAncestor(WindowFromPoint(a),GA_ROOT)){ SetForegroundWindow(h); Pump(120); }  Mouse(a.x,a.y); Pump(600); Mouse(a.x,a.y,LD); Mouse((a.x*3+b.x)/4,(a.y*3+b.y)/4); Mouse((a.x+b.x*3)/4,(a.y+b.y*3)/4); Mouse(b.x,b.y); if(rest) Pump(rest); if(GetAsyncKeyState(VK_LBUTTON)<0) mouse_event(LU,0,0,0,0); Pump(80); }
void St(const char*t,PaneX*p){ CPaneFrameWnd*f=p->GetParentMiniFrame(); CRect r; p->GetWindowRect(r); printf("%s: float%d docked%d tab%d ali%x (%d,%d,%d,%d) vis%d frames %d map %d cap %d",t,p->IsFloating(),p->IsDocked(),p->IsTabbed(),p->GetCurrentAlignment()&CBRS_ALIGN_ANY,r.left,r.top,r.right,r.bottom,p->IsWindowVisible(),(int)g_main->DM().GetMiniFrames().GetCount(),(int)F::m_mapFloatingBars.GetCount(),GetCapture()!=0); if(f){ f->GetWindowRect(r); printf(" frame (%d,%d,%d,%d)",r.left,r.top,r.right,r.bottom);} puts(""); }
int main(){ MakeMain(); Mouse(1200,900); g_main->SetForegroundWindow(); Pump(50); 
 for(int mode:{2,1}) { CDockingManager::SetDockingMode((AFX_DOCK_TYPE)mode); printf("=== mode %d\n",mode); PaneX*p=MakePane(100+mode); g_main->DockPane(p); g_main->RecalcLayout(); Pump(20); St("docked",p); p->FloatPane(CRect(40,50,240,200)); Pump(50); St("floated",p); CRect f;
 #define CAP (p->GetParentMiniFrame()->GetWindowRect(f), CPoint(f.left+60,f.top+12))
 Drag(CAP,CPoint(600,450)); St("moved",p); Drag(CAP,CPoint(200,90)); St("moved out",p); Drag(CAP,CPoint(310,450),500); St("dropped left",p);
 if(!p->IsFloating()) { p->FloatPane(CRect(40,50,240,200)); Pump(50); } CPoint c=CAP; Mouse(c.x,c.y); Pump(600); Mouse(c.x,c.y,LD); Mouse(c.x,c.y,LU); Mouse(c.x,c.y,LD); Mouse(c.x,c.y,LU); Pump(50); St("double click",p); 
 if(!p->IsFloating()) { p->FloatPane(CRect(40,50,240,200)); Pump(50); } St("again",p); Drag(CAP,CPoint(890,450),500); St("dropped right",p); if(!p->IsFloating()) p->FloatPane(CRect(40,50,240,200)); p->GetParentMiniFrame()->GetWindowRect(f); Mouse(f.right-12,f.top+14); Mouse(f.right-9,f.top+14,LD); Mouse(f.right-9,f.top+14,LU); St("closed",p); p->DestroyWindow(); }
 END; }
