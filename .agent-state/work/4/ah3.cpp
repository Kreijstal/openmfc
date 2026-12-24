#include "pch.h"
#include <afxtabbedpane.h>
App app; Frame f; bool lg=false;
struct Pane:CDockablePane{ int id=0; CMFCAutoHideBar* SetAutoHideMode(BOOL m,DWORD a,CMFCAutoHideBar*b,BOOL t)override{ if(lg)P("  pane%d SetAutoHide %d %x bar%d t%d\n",id,m,a,b!=0,t); return CDockablePane::SetAutoHideMode(m,a,b,t);} void UnSetAutoHideMode(CDockablePane*p)override{ if(lg)P("  pane%d UnSet first %d\n",id,p?((Pane*)p)->id:-1); CDockablePane::UnSetAutoHideMode(p);} };
void Bars(){ f.RecalcLayout(); Pump(200); for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetNextWindow()) if(w->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))){ auto*s=(CAutoHideDockSite*)w; if(s->GetPaneList().IsEmpty())continue; R(" site",In(s,&f)); for(POSITION q=((CDockingPanesRow*)s->GetDockSiteRowsList().GetHead())->GetPaneList().GetHeadPosition();q;){ auto*b=(CMFCAutoHideBar*)((CDockingPanesRow*)s->GetDockSiteRowsList().GetHead())->GetPaneList().GetNext(q); P("  bar pane%d f%d l%d a%d cnt %d",((Pane*)b->GetFirstAHWindow())->id,b->m_bFirstInGroup,b->m_bLastInGroup,b->m_bActiveInGroup,b->GetVisibleCount()); R("",In(b,s)); } } }
CAutoHideDockSite*S(){ for(CWnd*w=f.GetWindow(GW_CHILD);w;w=w->GetNextWindow()) if(w->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))&&((CPane*)w)->GetCurrentAlignment()==CBRS_ALIGN_LEFT) return (CAutoHideDockSite*)w; return 0; }
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100);
 Pane p[5]; for(int i=0;i<5;++i){ CString n; n.Format(L"P%d",i); p[i].id=i; p[i].Create(n,&f,CRect(0,0,120,120),TRUE,100+i,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); p[i].EnableDocking(CBRS_ALIGN_ANY); }
 f.DockPane(&p[0]); CDockablePane*t=0; p[1].AttachToTabWnd(&p[0],DM_SHOW,TRUE,&t); p[2].AttachToTabWnd(&p[0],DM_SHOW,TRUE,&t); f.DockPane(&p[3]); f.DockPane(&p[4]); f.RecalcLayout(); Pump(100); P("tab %s\n",t->GetRuntimeClass()->m_lpszClassName);
 lg=true; P("hide tab\n"); t->ToggleAutoHide(); Bars(); P("hide 3\n"); p[3].ToggleAutoHide(); Bars(); P("hide 4\n"); p[4].ToggleAutoHide(); Bars();
 auto*row=(CDockingPanesRow*)S()->GetDockSiteRowsList().GetHead(); 
 P("unset second of the group\n"); { POSITION q=row->GetPaneList().GetHeadPosition(); row->GetPaneList().GetNext(q); S()->UnSetAutoHideMode((CMFCAutoHideBar*)row->GetPaneList().GetAt(q)); } Bars(); for(auto&x:p)P(" p%d ah%d tabbed%d\n",x.id,x.IsAutoHideMode(),x.IsTabbed());
 P("unset next\n"); if(!S()->GetPaneList().IsEmpty()){ S()->UnSetAutoHideMode((CMFCAutoHideBar*)((CDockingPanesRow*)S()->GetDockSiteRowsList().GetHead())->GetPaneList().GetHead()); } Bars(); for(auto&x:p)P(" p%d ah%d tabbed%d\n",x.id,x.IsAutoHideMode(),x.IsTabbed());
 END; }
