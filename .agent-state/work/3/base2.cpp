#include "common.h"
App app; bool on=false;
struct Bar : CMFCBaseToolBar {
 using CPane::m_pData; using CPane::m_rectVirtual; using CPane::m_nMRUWidth; using CPane::m_rectDragImmediate; using CPane::m_recentDockInfo;
 using CMFCBaseToolBar::OnAfterStretch; using CPane::m_nCount;
 void RecalcLayout() override { if(on)P(" RecalcLayout"); CMFCBaseToolBar::RecalcLayout(); }
 void AdjustLayout() override { if(on)P(" AdjustLayout"); CMFCBaseToolBar::AdjustLayout(); }
 void AdjustDockingLayout(HDWP h) override { if(on)P(" AdjustDockingLayout"); CMFCBaseToolBar::AdjustDockingLayout(h); }
 BOOL IsDocked() const override { if(on)P(" IsDocked"); return CMFCBaseToolBar::IsDocked(); }
 BOOL IsHorizontal() const override { if(on)P(" IsHorizontal"); return CMFCBaseToolBar::IsHorizontal(); }
 CSize StretchPane(int n, BOOL v) override { if(on)P(" StretchPane %d %d",n,v); return CMFCBaseToolBar::StretchPane(n,v); }
 CSize CalcFixedLayout(BOOL a,BOOL b) override { if(on)P(" CalcFixedLayout %d %d",a,b); return a?CSize(80,30):CSize(30,80); }
 void UpdateVirtualRect2(){ }
 void SetDragMode(BOOL b) override { if(on)P(" SetDragMode"); CMFCBaseToolBar::SetDragMode(b);}
 CSize CalcSize(BOOL v) override { if(on)P(" CalcSize %d",v); return v?CSize(30,80):CSize(80,30);}
 int GetAvailableExpandSize() const override { if(on)P(" GAES"); return CMFCBaseToolBar::GetAvailableExpandSize(); }
 void GetPaneName(CString&s) const override { if(on)P(" GetPaneName"); CMFCBaseToolBar::GetPaneName(s);}
 void SetPaneAlignment(DWORD d) override { if(on)P(" SetPaneAlignment %x",d); CMFCBaseToolBar::SetPaneAlignment(d);}
 DWORD GetCurrentAlignment() const override { if(on)P(" GetCurrentAlignment"); return CMFCBaseToolBar::GetCurrentAlignment();}
 BOOL IsFloating() const { if(on)P(" IsFloating"); return CMFCBaseToolBar::IsFloating(); }
 CSize CalcFixed(){return CSize(80,30);}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(on){ printf(" msg %x %llx",m,(m==WM_WINDOWPOSCHANGING||m==WM_SIZE)?w:0ull); if(m==WM_WINDOWPOSCHANGING||m==WM_WINDOWPOSCHANGED){WINDOWPOS*p=(WINDOWPOS*)l;printf(" %d %d %d %d f%x after%d",p->x,p->y,p->cx,p->cy,p->flags,p->hwndInsertAfter!=0);} puts(""); } return CMFCBaseToolBar::WindowProc(m,w,l);}
};
int main(){ Start();

 Frame& f=*new Frame; f.Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=&f; f.EnableDocking(CBRS_ALIGN_ANY); f.RecalcLayout();
 Bar* bs[2]; int k=0; for(auto&b:bs){ b=new Bar; P("c %d",b->CPane::Create(0,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_GRIPPER,CRect(0,0,80,30),&f,100+k++)); P("p %d",b->m_hWnd!=0); b->SetPaneStyle(CBRS_ALIGN_TOP|CBRS_TOOLTIPS|CBRS_SIZE_DYNAMIC); b->EnableDocking(CBRS_ALIGN_ANY); f.DockPane(b); P("docked %d",b->GetParent()!=0); }
 Bar& b=*bs[0]; auto show=[&](const char*t){ CRect r; b.GetWindowRect(r); P("%s at %s virt %s mru %d drag %s parent %s",t,Rc(r),Rc(b.m_rectVirtual),b.m_nMRUWidth,Rc(b.m_rectDragImmediate),b.GetParent()->GetRuntimeClass()->m_lpszClassName); };
 auto test=[&](const char*t){ show(t); Snap s((CPane*)&b,sizeof(CPane)); Snap d((CPane*)bs[1],sizeof(CPane));
  for(int n: {0,1,-5,77}) { on=true; P("OnAfterStretch %d",n); b.OnAfterStretch(n); on=false; s.Diff("m"); d.Diff("other"); show(""); }
  for(CWnd* w: {(CWnd*)0,(CWnd*)&f,(CWnd*)b.GetParent(),(CWnd*)bs[1]->GetParent()}) for(int k=0;k<2;++k){ on=true; P("OnAfterChangeParent %d",k); if(k) b.CPane::OnAfterChangeParent(w); else b.OnAfterChangeParent(w); on=false; s.Diff("m"); d.Diff("other"); show(""); } };
 test("docked"); 
 b.FloatPane(CRect(300,300,400,340)); Pump(); test("floating"); show("end");
 Stop(); }
