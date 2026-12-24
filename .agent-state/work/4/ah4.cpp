#include "pch.h"
#include <afxtabbedpane.h>
App app; Frame f; bool lg=true;
struct Site:CAutoHideDockSite{ using CAutoHideDockSite::m_nOffsetLeft; void DockPane(CPane*p,AFX_DOCK_METHOD m,LPCRECT r)override{ P("  DockPane m%d vis %d",m,IsWindowVisible()); if(r)R("",*r); else P(" norect\n"); CAutoHideDockSite::DockPane(p,m,r); P("  after vis %d\n",IsWindowVisible()); } void RepositionPanes(CRect&r)override{ P("  Repos off %d\n",m_nOffsetLeft); CAutoHideDockSite::RepositionPanes(r);} void AdjustDockingLayout()override{ P("  AdjustDockingLayout vis %d\n",IsWindowVisible()); CAutoHideDockSite::AdjustDockingLayout();} };
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100); Site proto;
 for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetNextWindow()) if(w->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))) *(void**)w=*(void**)&proto;
 CDockablePane p[4]; DWORD al[4]={CBRS_LEFT,CBRS_LEFT,CBRS_LEFT,CBRS_TOP}; for(int i=0;i<4;++i){ CString n; n.Format(L"P%d",i); p[i].Create(n,&f,CRect(0,0,120,120),TRUE,100+i,WS_CHILD|WS_VISIBLE|al[i]|CBRS_FLOAT_MULTI); p[i].EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p[i]); } f.RecalcLayout();
 CRect r; f.GetClientRect(r); f.ClientToScreen(r); R("client",r); for(int i=0;i<4;++i){ P("hide %d\n",i); p[i].ToggleAutoHide(); Pump(200); } P("recalc\n"); f.RecalcLayout();
 for(int i=0;i<4;++i){ P("back %d\n",i); p[i].ToggleAutoHide(); Pump(100); } END; }
