#include "pch.h"
#include <afxdockingmanager.h>
#include <afxsmartdockingguide.h>
#include "ulw.h"
App app; Frame f;
struct M:CSmartDockingGroupGuidesManager{ using CSmartDockingGroupGuidesManager::m_Wnd; using CSmartDockingGroupGuidesManager::m_bLayered; };
struct W:CSmartDockingGroupGuidesWnd{ using CSmartDockingGroupGuidesWnd::m_pCentralGroup; using CSmartDockingGroupGuidesWnd::m_brBaseBackground; using CSmartDockingGroupGuidesWnd::m_brBaseBorder; 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_PAINT||m==WM_ERASEBKGND||m==WM_CLOSE)P("  msg %x\n",m); LRESULT r=CSmartDockingGroupGuidesWnd::WindowProc(m,w,l); if(m==WM_ERASEBKGND)P("  erase=%d\n",(int)r); return r;} };
COLORREF C(CBrush&b){ LOGBRUSH l={}; b.GetLogBrush(&l); return l.lbColor; }
unsigned Pix(CWnd&h){ CClientDC d(&h); CRect r; h.GetClientRect(r); unsigned x5=5381; for(int y=0;y<r.bottom;++y)for(int x=0;x<r.right;++x)x5=x5*33+d.GetPixel(x,y); P("  px"); for(int k=0;k<r.right;k+=6)P(" %06x",d.GetPixel(k,k)); P("\n  mid"); for(int k=0;k<r.right;k+=6)P(" %06x",d.GetPixel(k,55)); P("\n"); return x5; }
template<class T> void* Vt(){ static T*t=0; return 0; }
int main(){ int cntr=0; Start(); HookULW(); g_full=1; f.Make(); f.ShowWindow(SW_SHOW); Pump(50);
 for(int p=0;p<1;++p) for(CRuntimeClass*vm:{RUNTIME_CLASS(CMFCVisualManager)}){ CMFCVisualManager::SetDefaultManager(vm); CSmartDockingInfo i; if(p){ i.m_clrBaseBackground=0x102030; i.m_clrBaseBorder=0x405060; } CDockingManager::SetSmartDockingParams(i); 
  AFX_SMARTDOCK_THEME th[3]={AFX_SDT_DEFAULT,AFX_SDT_VS2005,AFX_SDT_VS2008}; for(int t=0;t<3;++t){ CDockingManager::SetDockingMode(DT_SMART,th[t]); P("== params %d vm %s theme %d\n",p,vm->m_lpszClassName,t); M*m=new M; W&w=(W&)m->m_Wnd; P(" brushes %x %x central %d\n",C(w.m_brBaseBackground),C(w.m_brBaseBorder),w.m_pCentralGroup==m); m->Create(&f); P(" created wnd %d layered %d ex %x central %d\n",w.m_hWnd!=0,m->m_bLayered,w.m_hWnd?w.GetExStyle():0,w.m_pCentralGroup==m); m->AdjustPos(CRect(200,200,500,500),1); m->Show(TRUE); Pump(60); P(" pixels %08x\n",Pix(w)); P(" update\n"); w.Update(); P(" redraw\n"); w.Invalidate(); Pump(60); P(" pixels %08x\n",Pix(w)); w.SendMessage(WM_CLOSE); P(" alive %d\n",w.m_hWnd!=0); P(" erase %d\n",w.OnEraseBkgnd(0)); m->Destroy(); delete m; } }
 END; }
