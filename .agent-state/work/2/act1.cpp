#include "plog2.h"
App app; struct V:CView{ const char*nm; void OnDraw(CDC*)override{} DECLARE_DYNCREATE(V) V(){nm="view";} void OnActivateView(BOOL a,CView*p,CView*q)override{P("%s OnActivateView %d %s %s",nm,a,p==this?"this":p?"other":"null",q==this?"this":q?"other":"null"); Nest n; CView::OnActivateView(a,p,q);} void OnActivateFrame(UINT s,CFrameWnd*f)override{P("%s OnActivateFrame %u %s",nm,s,N(f)); Nest n; CView::OnActivateFrame(s,f);} void PostNcDestroy()override{} }; IMPLEMENT_DYNCREATE(V,CView)
template<class B> struct Q:L<B>{ using B::m_nFlags; void Extra(UINT m,WPARAM,LPARAM)override{ if(m==WM_NCACTIVATE||m==WM_FLOATSTATUS||m==WM_ACTIVATE) P("  flags %x",this->m_nFlags);}  };
int main(){ INIT(); Q<CFrameWnd> par; par.nm="par"; par.Create(0,L"p",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); Q<CFrameWnd> oth; oth.nm="oth"; oth.Create(0,L"o",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,310,400,500)); Q<CMiniFrameWnd> mini,plain; mini.nm="mini"; mini.Create(0,L"m",WS_POPUP|WS_CAPTION|MFS_SYNCACTIVE|WS_VISIBLE,CRect(1,1,100,100),&par); plain.nm="plain"; plain.Create(0,L"m",WS_POPUP|WS_CAPTION|WS_VISIBLE,CRect(1,1,100,100),&par);
 par.defs=oth.defs=mini.defs=plain.defs=true; V v; v.Create(0,0,WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),&par,AFX_IDW_PANE_FIRST); names[v]="view"; par.SetActiveView(&v,FALSE);
 auto q=[&](bool b){par.quiet=oth.quiet=mini.quiet=plain.quiet=b;}; HWND w[]={par,oth,mini,plain};
 for(int main=0;main<2;main++){ app.m_pMainWnd=main?&par:0; for(HWND a:w)for(HWND b:w) if(a!=b){ ::SetActiveWindow(a); q(false); P("## main %d %s -> %s",main,N(a),N(b)); ::SetActiveWindow(b); q(true); P("flags %x focus %s",par.m_nFlags,N(::GetFocus())); } }
 P("## minimize"); ::SetActiveWindow(par); q(false); par.ShowWindow(SW_MINIMIZE); P("## act min"); ::SetActiveWindow(par); P("## restore"); par.ShowWindow(SW_RESTORE); q(true);
 par.SetActiveView(0); P("no view"); ::SetActiveWindow(oth); q(false); ::SetActiveWindow(par); 
 DONE(); }
