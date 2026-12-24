#include "tb1.cpp"
int wmain(){ Frame f; Init(f); LPn a,b,c; a.Make(&f,L"A",100);b.Make(&f,L"B",101);c.Make(&f,L"C",102); b.minW=31; c.minW=44; TG&g=*new TG; 
 puts("== no window"); { CSize z(7,8); Guard([&]{g.GetMinSize(z);}); printf("min %d %d\n",z.cx,z.cy); Guard([&]{printf("cf %d icon %p\n",g.CanFloat(),g.GetPaneIcon(0));}); Guard([&]{g.FillDefaultTabsOrderArray();}); int n=5; Guard([&]{printf("fv %d\n",g.GetFirstVisibleTab(n)!=0);}); printf("n%d\n",n); Guard([&]{printf("find %d %d\n",g.FindPaneByID(100)!=0,g.FindBarByTabNumber(0)!=0);}); Guard([&]{printf("add %d\n",g.AddTab(&a));}); Guard([&]{printf("rem %d det %d show %d flt %d\n",g.RemovePane(&a),g.DetachPane(&a),g.ShowTab(&a,1,0,0),g.FloatTab(&a,0,DM_SHOW));}); Guard([&]{g.StoreRecentDockSiteInfo();}); Guard([&]{g.RecalcLayout();g.ApplyRestoredTabInfo();}); }
 printf("create %d\n",g.Create(L"grp",&f,CRect(10,10,210,190),TRUE,200,WS_CHILD|WS_VISIBLE|CBRS_LEFT|CBRS_FLOAT_MULTI)); g.st();
 S(printf("%p %p\n",g.GetPaneIcon(0),g.GetPaneIcon(1)));
 S(printf("=%d\n",g.AddTab(&a))); S(printf("=%d\n",g.AddTab(&b,TRUE,FALSE,FALSE))); S(printf("=%d\n",g.AddTab(&c,FALSE,TRUE)));
 S(printf("=%d\n",g.AddTab(&a))); S(printf("=%d\n",g.AddTab(0)));
 S(printf("%p %p\n",g.GetPaneIcon(0),g.GetPaneIcon(1)));
 S(g.GetDefaultTabsOrder();for(int i=0;i<g.m_arDefaultTabsOrder.GetSize();++i)printf("%d ",g.m_arDefaultTabsOrder[i]));
 S(g.m_pTabWnd->SetActiveTab(1)); S(printf("%p\n",g.GetPaneIcon(0))); S(g.EnableSetCaptionTextToTabName(TRUE)); S(g.m_pTabWnd->SetActiveTab(0)); S(g.EnableSetCaptionTextToTabName(FALSE));S(g.m_pTabWnd->SetActiveTab(1)); 
 S(printf("=%d\n",g.ShowTab(&c,1,0,0))); S(printf("=%d\n",g.ShowTab(&c,0,1,1))); S(printf("=%d\n",g.ShowTab(&c,1,0,1))); S(printf("=%d\n",g.ShowTab(&f,1,0,1))); S(printf("=%d\n",g.ShowTab(0,1,0,1)));
 S(g.SetFocus()); S(f.SetFocus()); a.cf=FALSE; S(printf("cf %d\n",g.CanFloat())); a.cf=TRUE;
 { int n=9; CWnd*w=g.GetFirstVisibleTab(n); printf("fv %S %d\n",(LPCWSTR)NameOf(w),n); }
 S(printf("%S %S %S\n",(LPCWSTR)NameOf(g.FindPaneByID(101)),(LPCWSTR)NameOf(g.FindBarByTabNumber(1)),(LPCWSTR)NameOf(g.FindBarByTabNumber(5))));
 S(g.SendMessage(AFX_WM_CHANGE_ACTIVE_TAB,0,0)); S(g.SendMessage(AFX_WM_CHANGE_ACTIVE_TAB,2,(LPARAM)g.m_pTabWnd)); S(printf("er %d\n",(int)g.SendMessage(WM_ERASEBKGND,(WPARAM)::GetDC(g)))); S(g.CWnd::SetWindowPos(0,5,5,300,250,SWP_NOZORDER));
 S(printf("=%d\n",g.DetachPane(&b,TRUE))); S(printf("=%d\n",g.RemovePane(&b))); S(printf("=%d\n",g.AddTab(&b))); S(printf("=%d\n",g.DetachPane(&b))); S(printf("=%d\n",g.RemovePane(&b))); S(printf("=%d\n",g.RemovePane(&a))); printf("A parent f %d vis %d\n",a.GetParent()==&f,a.IsVisible()); S(printf("=%d\n",g.RemovePane(&c))); 
 for(Pane*p:{(Pane*)&a,(Pane*)&b,(Pane*)&c}){CRect r=InF(f,*p);printf("%S par %s vis %d tb%d",(LPCWSTR)p->nm,p->GetParent()->GetRuntimeClass()->m_lpszClassName,p->IsVisible(),p->IsTabbed());PR("",r);puts("");}
 S(g.DestroyWindow()); puts("done"); TerminateProcess(GetCurrentProcess(),0); }
