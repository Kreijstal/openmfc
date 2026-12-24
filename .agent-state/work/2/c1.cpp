#include "pf.h"
struct TB : CMFCToolBar { 
 CSize CalcLayout(DWORD m,int n) override { CSize s=CMFCToolBar::CalcLayout(m,n); L("TB::CalcLayout %x %d -> %d %d",m,n,s.cx,s.cy); return s; }
 CSize CalcFixedLayout(BOOL a,BOOL b) override { CSize s=CMFCToolBar::CalcFixedLayout(a,b); L("TB::CalcFixedLayout %d %d -> %d %d",a,b,s.cx,s.cy); return s; }
 CSize StretchPane(int n,BOOL v) override { L("TB::StretchPane %d %d",n,v); Ind i; CSize s=CMFCToolBar::StretchPane(n,v); L("-> %d %d",s.cx,s.cy); return s; }
 CSize CalcSize(BOOL v) override { CSize s=CMFCToolBar::CalcSize(v); if(0)L("TB::CalcSize %d -> %d %d",v,s.cx,s.cy); return s; }
 CSize CalcAvailableSize(CRect r) override { CSize s=CMFCToolBar::CalcAvailableSize(r); L("TB::CalcAvailableSize"); return s; }
 void AdjustSizeImmediate(BOOL b) override { L("TB::AdjustSizeImmediate"); CMFCToolBar::AdjustSizeImmediate(b);} 
 void GetMinSize(CSize&s) const override { CMFCToolBar::GetMinSize(s); L("TB::GetMinSize %d %d",s.cx,s.cy); }
 BOOL IsResizable() const override { return CMFCToolBar::IsResizable(); }
};
int main(){ MakeMain(); SetCursorPos(1200,900); TB*t=new TB; t->Create(g_main,AFX_DEFAULT_TOOLBAR_STYLE,130); for(int i=0;i<8;++i){ if(i==3) t->InsertSeparator(); { CMFCToolBarButton b(1000+i,-1,L"Button",FALSE,FALSE); b.m_bText=TRUE; b.m_bImage=FALSE; t->InsertButton(b); } } t->SetWindowText(L"Tools"); t->EnableDocking(CBRS_ALIGN_ANY); t->AdjustLayout();
 F*f=Mk(); t->SetParent(f); f->AddPane(t); f->SizeToContent(); f->ShowWindow(SW_SHOWNOACTIVATE); f->R("start"); CRect w; f->GetWindowRect(w); g_log=true;
 for(int side:{1,2,3,4,5,6,7,8}) for(int d:{-60,-25,-3,0,30}) { CRect q=w; if(side==1||side==4||side==7) q.left-=d; if(side==2||side==5||side==8) q.right+=d; if(side>=3&&side<=5) q.top-=d; if(side>=6) q.bottom+=d; CRect in=q; g_log=d==-25; LRESULT r=f->SendMessage(WM_SIZING,side,(LPARAM)&q); g_log=false; printf("side %d d %d %dx%d -> (%d,%d,%d,%d) %dx%d ret %d\n",side,d,in.Width(),in.Height(),q.left-w.left,q.top-w.top,q.right-w.right,q.bottom-w.bottom,q.Width(),q.Height(),(int)r); }
 CRect q=w; q.right-=60; f->SendMessage(WM_SIZING,2,(LPARAM)&q); g_log=true; puts("set"); f->SetWindowPos(0,0,0,q.Width(),q.Height(),SWP_NOMOVE|SWP_NOZORDER); f->R("set"); puts("content"); f->SizeToContent(); f->R("content"); puts("adj"); f->AdjustLayout(); f->R("adj"); printf("sz %d %d\n",f->m_bRolledUp,f->m_bHostsToolbar);
 END; }
