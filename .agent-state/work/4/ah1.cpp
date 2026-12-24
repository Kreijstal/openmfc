#include "pch.h"
App app;
struct Site:CAutoHideDockSite{ using CAutoHideDockSite::m_nOffsetLeft; using CAutoHideDockSite::m_nOffsetRight; using CAutoHideDockSite::m_nExtraSpace; using CDockSite::m_nDockBarID; };
Frame f;
void Dump(const char*t){ P("-- %s\n",t); f.RecalcLayout(); Pump();
 for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetNextWindow()) if(w->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))){ Site*s=(Site*)w; P(" site %x vis %d off %d %d rows %d panes %d id %x",s->GetCurrentAlignment(),s->IsWindowVisible(),s->m_nOffsetLeft,s->m_nOffsetRight,(int)s->GetDockSiteRowsList().GetCount(),(int)s->GetPaneList().GetCount(),s->m_nDockBarID); R("",In(s,&f)); CRect a; s->GetAlignRect(a); f.ScreenToClient(a); R("   align",a);
  for(POSITION p=s->GetDockSiteRowsList().GetHeadPosition();p;){ auto*r=(CDockingPanesRow*)s->GetDockSiteRowsList().GetNext(p); CRect x;r->GetClientRect(x); P("   row h %d off %d extra %d vis %d panes %d",r->GetRowHeight(),r->GetRowOffset(),r->GetExtraSpace(),r->IsVisible(),r->GetPaneCount()); R("",x); for(POSITION q=r->GetPaneList().GetHeadPosition();q;){ auto*b=(CPane*)r->GetPaneList().GetNext(q); P("     %s vis %d first %d last %d act %d",b->GetRuntimeClass()->m_lpszClassName,b->IsWindowVisible(),b->m_bFirstInGroup,b->m_bLastInGroup,b->m_bActiveInGroup); R("",In(b,s)); CRect v; b->GetVirtualRect(v); s->ScreenToClient(v); R("       virt",v); } } } }
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Dump("empty");
 DWORD al[5]={CBRS_LEFT,CBRS_LEFT,CBRS_RIGHT,CBRS_TOP,CBRS_BOTTOM}; CDockablePane p[5];
 for(int i=0;i<5;++i){ CString n; n.Format(L"P%d",i); p[i].Create(n,&f,CRect(0,0,120,120),TRUE,100+i,WS_CHILD|WS_VISIBLE|al[i]|CBRS_FLOAT_MULTI); p[i].EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&p[i]); }
 Dump("docked"); for(int i=0;i<5;++i){ p[i].ToggleAutoHide(); Pump(300); CString s; s.Format(L"toggle %d",i); Dump(CStringA(s)); }
 // odd arguments
 Site*l=0; for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetNextWindow()) if(w->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))&&((CPane*)w)->GetCurrentAlignment()==CBRS_ALIGN_LEFT) l=(Site*)w;
 P("extra %d\n",Site::m_nExtraSpace); CMFCToolBar tb; CMFCAutoHideBar ab; P("accept %d %d %d %d menu %d\n",l->CanAcceptPane(&tb),l->CanAcceptPane(&ab),l->CanAcceptPane(&p[0]),l->CanAcceptPane(l),l->AllowShowOnPaneMenu());
 l->SetOffsetLeft(30); l->SetOffsetRight(50); CRect dummy(1,2,3,4); l->RepositionPanes(dummy); R("dummy",dummy); { CRect a; l->GetAlignRect(a); f.ScreenToClient(a); R("align",a);} 
 auto*row=(CDockingPanesRow*)l->GetDockSiteRowsList().GetHead(); for(POSITION q=row->GetPaneList().GetHeadPosition();q;){ auto*b=(CPane*)row->GetPaneList().GetNext(q); R(" bar",In(b,l)); }
 { auto*b=(CMFCAutoHideBar*)row->GetPaneList().GetHead(); l->UnSetAutoHideMode(b); Pump(200); Dump("unset head"); }
 for(int i=0;i<5;++i) P("p%d ah %d docked %d vis %d\n",i,p[i].IsAutoHideMode(),p[i].IsDocked(),p[i].IsWindowVisible());
 for(int i=0;i<5;++i) if(p[i].IsAutoHideMode()) p[i].ToggleAutoHide(); Pump(200); Dump("all back"); END; }
