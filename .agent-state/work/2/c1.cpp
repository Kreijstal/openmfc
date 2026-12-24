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
 CRect ins(0,0,100,100); t->CalcInsideRect(ins,TRUE); CRect bo=t->GetBorders(); printf("inside %d %d %d %d borders %d %d %d %d\n",ins.left,ins.top,ins.right,ins.bottom,bo.left,bo.top,bo.right,bo.bottom);
 auto Z=[&](const char*n,int side,CRect q){ CRect in=q; f->SendMessage(WM_SIZING,side,(LPARAM)&q); printf("%s %d (%d,%d,%d,%d) -> (%d,%d,%d,%d)\n",n,side,in.left,in.top,in.right,in.bottom,q.left,q.top,q.right,q.bottom); };
 f->SetWindowPos(0,200,300,0,0,SWP_NOSIZE|SWP_NOZORDER); f->GetWindowRect(w); CRect x=w; x.top+=10; Z("moved shrink top",3,x); x.top+=5; Z("again",3,x); x=w; x.right-=100; Z("shrink right",2,x); x.right-=2; Z("again",2,x); x=w; x.right-=2; x.top-=0; Z("back",2,x); x=w; x.OffsetRect(7,7); Z("offset only",2,x); f->SendMessage(WM_EXITSIZEMOVE); f->SendMessage(WM_ENTERSIZEMOVE); x=w; x.OffsetRect(9,9); x.top+=4; Z("new session",3,x);
 t->SetBorders(10,11,12,13); x=w; x.right-=100; Z("borders",2,x); 
 CRect q=w; q.right-=60; f->SendMessage(WM_SIZING,2,(LPARAM)&q); g_log=true; puts("set"); f->SetWindowPos(0,0,0,q.Width(),q.Height(),SWP_NOMOVE|SWP_NOZORDER); f->R("set"); puts("content"); f->SizeToContent(); f->R("content"); puts("adj"); f->AdjustLayout(); f->R("adj"); printf("sz %d %d\n",f->m_bRolledUp,f->m_bHostsToolbar);
 END; }
