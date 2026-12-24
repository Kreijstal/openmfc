#include "pch.h"
App app; bool lg=false;
struct Row:CDockingPanesRow{ using CDockingPanesRow::m_nExtraAlignment; using CDockingPanesRow::m_nExtraSpace;
 Row(CDockSite*s,int o,int h):CDockingPanesRow(s,o,h){ if(lg)P("  Row(%d,%d)\n",o,h);} 
 void AddPane(CPane*p,AFX_DOCK_METHOD m,LPCRECT r,BOOL l)override{ if(lg){P("  AddPane m%d last%d extra %d/%d",m,l,m_nExtraSpace,m_nExtraAlignment); if(r)R("",*r);else P("\n");} CDockingPanesRow::AddPane(p,m,r,l);} 
 void ArrangePanes(int a,int b)override{ if(lg)P("  Arrange %d %d\n",a,b); CDockingPanesRow::ArrangePanes(a,b);} void ArrangePanes(CPane*p)override{ if(lg)P("  Arrange pane %d\n",p!=0); CDockingPanesRow::ArrangePanes(p);} 
 void RepositionPanes(CRect&r,UINT s,BOOL e,int o)override{ if(lg)P("  row Reposition %u %d %d\n",s,e,o); CDockingPanesRow::RepositionPanes(r,s,e,o);} 
 int Resize(int o)override{ if(lg)P("  Resize %d\n",o); return CDockingPanesRow::Resize(o);} void UpdateVisibleState(BOOL d)override{ if(lg)P("  UpdVis %d\n",d); CDockingPanesRow::UpdateVisibleState(d);} };
struct Site:CAutoHideDockSite{ using CAutoHideDockSite::m_nOffsetLeft; using CAutoHideDockSite::m_nOffsetRight; using CAutoHideDockSite::m_nExtraSpace; using CDockSite::m_lstControlBars;
 DWORD GetCurrentAlignment()const override{ if(lg)P("  GetCurrentAlignment\n"); return CAutoHideDockSite::GetCurrentAlignment(); }
 BOOL IsHorizontal()const override{ if(lg)P("  IsHorizontal\n"); return CAutoHideDockSite::IsHorizontal(); }
 CDockingPanesRow*CreateRow(CDockSite*s,int o,int h)override{ return new Row(s,o,h);} 
 void DockPane(CPane*p,AFX_DOCK_METHOD m,LPCRECT r)override{ if(lg)P("  DockPane\n"); CAutoHideDockSite::DockPane(p,m,r);} 
 void RemovePane(CPane*p,AFX_DOCK_METHOD m)override{ if(lg)P("  RemovePane %d\n",m); CAutoHideDockSite::RemovePane(p,m);} 
 void OnInsertRow(POSITION p)override{ if(lg)P("  OnInsertRow\n"); CAutoHideDockSite::OnInsertRow(p);} void OnRemoveRow(POSITION p,BOOL b)override{ if(lg)P("  OnRemoveRow %d\n",b); CAutoHideDockSite::OnRemoveRow(p,b);} 
 int OnResizeRow(CDockingPanesRow*r,int o)override{ if(lg)P("  OnResizeRow %d\n",o); return CAutoHideDockSite::OnResizeRow(r,o);} 
 void RepositionPanes(CRect&r)override{ if(lg)P("  RepositionPanes %d\n",&r!=0); CAutoHideDockSite::RepositionPanes(r);} void AdjustDockingLayout()override{ if(lg)P("  AdjustDockingLayout\n"); CAutoHideDockSite::AdjustDockingLayout();} void AdjustLayout()override{ if(lg)P("  AdjustLayout\n"); CAutoHideDockSite::AdjustLayout();}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(lg&&(m==WM_SIZE||m==WM_PAINT||m==WM_ERASEBKGND))P("  msg %x\n",m); return CAutoHideDockSite::WindowProc(m,w,l);} void PostNcDestroy()override{} };
struct Bar:CMFCAutoHideBar{ int id=0; void UndockPane(BOOL b)override{P("  bar%d Undock %d\n",id,b);CMFCAutoHideBar::UndockPane(b);} int GetAvailableExpandSize()const override{return CMFCAutoHideBar::GetAvailableExpandSize();} CSize CalcFixedLayout(BOOL s,BOOL h)override{ CSize z=CMFCAutoHideBar::CalcFixedLayout(s,h); if(lg)P("  bar%d Calc %d %d\n",id,s,h); return z;} CSize StretchPane(int l,BOOL v)override{ if(lg)P("  bar%d Stretch %d %d\n",id,l,v); return CMFCAutoHideBar::StretchPane(l,v);} void PostNcDestroy()override{} };
struct Pane:CDockablePane{ int id=0; CMFCAutoHideBar* SetAutoHideMode(BOOL m,DWORD a,CMFCAutoHideBar*b,BOOL t)override{ if(lg)P("  pane%d SetAutoHide %d %x bar%d t%d\n",id,m,a,b!=0,t); return CDockablePane::SetAutoHideMode(m,a,b,t);} void UnSetAutoHideMode(CDockablePane*p)override{ if(lg)P("  pane%d UnSet first %d\n",id,p?((Pane*)p)->id:-1); CDockablePane::UnSetAutoHideMode(p);} };
struct VM:CMFCVisualManager{ void OnFillBarBackground(CDC*d,CBasePane*b,CRect r,CRect c,BOOL n)override{ if(lg&&b->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite))){ P("  Fill %s nc%d mem%d org %d",b->GetRuntimeClass()->m_lpszClassName,n,GetObjectType(*d)==OBJ_MEMDC,d->GetViewportOrg().x); R("",r); R("    clip",c);} CMFCVisualManager::OnFillBarBackground(d,b,r,c,n);} DECLARE_DYNCREATE(VM) }; IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
Frame f;
void Show(Site&s){ Pump(); P(" panes %d rows %d vis %d",(int)s.GetPaneList().GetCount(),(int)s.GetDockSiteRowsList().GetCount(),s.IsWindowVisible()); R("",In(&s,&f)); for(POSITION p=s.GetDockSiteRowsList().GetHeadPosition();p;){auto*r=(Row*)s.GetDockSiteRowsList().GetNext(p); P(" row h%d o%d ex %d/%d\n",r->GetRowHeight(),r->GetRowOffset(),r->m_nExtraSpace,r->m_nExtraAlignment); for(POSITION q=r->GetPaneList().GetHeadPosition();q;){auto*b=(Bar*)r->GetPaneList().GetNext(q); P("  bar%d g%d%d",b->IsKindOf(RUNTIME_CLASS(CMFCAutoHideBar))?b->id:-1,b->m_bFirstInGroup,b->m_bLastInGroup); R("",In(b,&s));}} CRect a(7,7,7,7); s.GetAlignRect(a); if(s.m_hWnd)f.ScreenToClient(a); R(" align",a); }
int main(){ Start(); f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.EnableAutoHidePanes(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); Pump(100); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM));
 { Site e; CRect a(7,7,7,7); e.GetAlignRect(a); R("no window align",a); }
 DWORD al[4]={CBRS_ALIGN_LEFT,CBRS_ALIGN_TOP,CBRS_ALIGN_RIGHT,CBRS_ALIGN_BOTTOM};
 for(int k=0;k<4;++k){ P("==== side %x\n",al[k]); auto*sp=new Site; Site&s=*sp; BOOL v=k&1; P("create %d\n",s.Create(WS_CHILD|WS_VISIBLE|WS_CLIPCHILDREN,v?CRect(100,100,500,120):CRect(100,100,120,400),&f,0)); s.SetPaneAlignment(al[k]); s.SetPaneStyle(s.GetPaneStyle()|al[k]);
  auto*ps=new Pane[4]; auto*bs=new Bar[4]; lg=false; for(int i=0;i<4;++i){ ps[i].id=i; bs[i].id=i; CString n; n.Format(L"P%d",i); ps[i].Create(n,&f,CRect(0,0,120,120),TRUE,300+k*10+i,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI); P("bar create %d\n",bs[i].Create(0,WS_CHILD|WS_VISIBLE|al[k],CRect(0,0,10,10),&f,350+k*10+i,0,0)); bs[i].AddAutoHideWindow(&ps[i],al[k]); bs[i].m_bFirstInGroup=i!=2; bs[i].m_bLastInGroup=i!=1; bs[i].SetPaneAlignment(al[k]); }
  lg=true; CRect rc(5,5,50,60); P("dock0\n"); s.DockPane(&bs[0],DM_RECT,&rc); Show(s); P("dock1\n"); s.DockPane(&bs[1],DM_UNKNOWN,0); Show(s); P("dock2\n"); s.DockPane(&bs[2],DM_MOUSE,&rc); Show(s); P("dock1 again\n"); s.DockPane(&bs[1],DM_RECT,0); Show(s);
  s.SetOffsetLeft(11); s.SetOffsetRight(17); P("repos\n"); CRect q(1,2,30,40); s.CAutoHideDockSite::RepositionPanes(q); R("q",q); Show(s); P("repos null\n"); s.CAutoHideDockSite::RepositionPanes(*(CRect*)0); 
  P("paint\n"); CRect pr(3,5,9,60); s.InvalidateRect(pr,FALSE); s.UpdateWindow(); s.ShowWindow(SW_HIDE); Show(s); s.ShowWindow(SW_SHOW);
  if(k==0){ CDockablePane x; CMFCToolBar*tb=new CMFCToolBar; P("tb %d\n",tb->Create(&s)); P("dock toolbar\n"); s.DockPane(tb,DM_UNKNOWN,0); Show(s); }
  
  P("unset2 (group)\n"); s.UnSetAutoHideMode(&bs[2]); Show(s);  lg=false; s.ShowWindow(SW_HIDE); }
 END; }
