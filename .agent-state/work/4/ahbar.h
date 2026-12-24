extern bool lb;
struct Bar:CMFCAutoHideBar{ DECLARE_DYNCREATE(Bar)
 HDWP SetWindowPos(const CWnd*a,int x,int y,int cx,int cy,UINT fl,HDWP h)override{ if(lb)P("     bar SetWindowPos %d,%d %dx%d %x\n",x,y,cx,cy,fl); return CMFCAutoHideBar::SetWindowPos(a,x,y,cx,cy,fl,h);} 
 CSize CalcFixedLayout(BOOL a,BOOL b)override{ CSize z=CMFCAutoHideBar::CalcFixedLayout(a,b); if(lb)P("     bar Calc %d %d = %d %d\n",a,b,z.cx,z.cy); return z;} CSize StretchPane(int l,BOOL v)override{ if(lb)P("     bar Stretch %d\n",l); return CMFCAutoHideBar::StretchPane(l,v);} int StretchPaneDeferWndPos(int s,HDWP&h)override{ if(lb)P("     bar StretchDefer %d\n",s); return CMFCAutoHideBar::StretchPaneDeferWndPos(s,h);} 
 CSize MovePane(CRect r,BOOL f,HDWP&h)override{ if(lb)R("     bar MovePane",r); return CMFCAutoHideBar::MovePane(r,f,h);} BOOL IsVisible()const override{ return CMFCAutoHideBar::IsVisible(); } void OnAfterChangeParent(CWnd*w)override{ if(lb)P("     bar AfterChangeParent\n"); CMFCAutoHideBar::OnAfterChangeParent(w);} };
IMPLEMENT_DYNCREATE(Bar,CMFCAutoHideBar)
bool lb=false;
