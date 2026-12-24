#include "plog2.h"
App app; template<class B> struct Q:L<B>{ void Extra(UINT m,WPARAM,LPARAM)override{ if(m==WM_NCACTIVATE||m==WM_FLOATSTATUS) P("  flags %x",this->m_nFlags);} };

int main(){ INIT(); Q<CFrameWnd> par; par.nm="par"; par.Create(0,L"p",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,400,300)); Q<CFrameWnd> oth; oth.nm="oth"; oth.Create(0,L"o",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,310,400,500)); Q<CMiniFrameWnd> mini,own; mini.nm="mini"; mini.Create(0,L"m",WS_POPUP|WS_CAPTION|MFS_SYNCACTIVE|WS_VISIBLE,CRect(1,1,100,100),&par); own.nm="omini"; own.Create(0,L"m",WS_POPUP|WS_CAPTION|MFS_SYNCACTIVE|WS_VISIBLE,CRect(1,1,100,100),&mini);
 Q<CFrameWnd> kid; kid.nm="kidframe"; kid.Create(0,L"k",WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),&par); L<CFrameWnd> pop; pop.nm="popframe"; pop.Create(0,L"k",WS_POPUP|WS_VISIBLE,CRect(0,0,50,50),&par);
 L<CFrameWnd>*fr[]={&par,&oth,(L<CFrameWnd>*)&mini,&kid,&pop,(L<CFrameWnd>*)&own}; auto q=[&](bool b){par.quiet=oth.quiet=mini.quiet=own.quiet=kid.quiet=pop.quiet=b;};
 for(HWND act:{par.m_hWnd,oth.m_hWnd,mini.m_hWnd}) for(auto*f:fr) for(int fl:{4,8,1,2,0x10,0x20,0x30,0xc,0x5,0x40,0}) for(int st=0;st<2;st++){ q(true); ::EnableWindow(par,TRUE); ::EnableWindow(oth,TRUE); ::EnableWindow(mini,1);::EnableWindow(own,1);::EnableWindow(pop,1); ::ShowWindow(mini,SW_SHOWNA);::ShowWindow(own,SW_SHOWNA);::ShowWindow(pop,SW_SHOWNA); ::SetActiveWindow(act); for(auto*x:fr) { x->m_nFlags&=~WF_STAYACTIVE; if(st) x->m_nFlags|=WF_STAYACTIVE; } q(false);
  P("## act %s on %s fl %x st %d",N(act),N(f),fl,st); f->NotifyFloatingWindows(fl); q(true); P("flags par %x mini %x kid %x pop %x oth %x",par.m_nFlags,mini.m_nFlags,kid.m_nFlags,pop.m_nFlags,oth.m_nFlags); }
 DONE(); }
