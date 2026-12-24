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
 CSize CalcFixedLayout(BOOL a,BOOL b) override { if(on)P(" CalcFixedLayout %d %d",a,b); return CMFCBaseToolBar::CalcFixedLayout(a,b); }
 void UpdateVirtualRect2(){ }
 void SetDragMode(BOOL b) override { if(on)P(" SetDragMode"); CMFCBaseToolBar::SetDragMode(b);}
 CSize CalcSize(BOOL v) override { if(on)P(" CalcSize %d",v); return CMFCBaseToolBar::CalcSize(v);}
 int GetAvailableExpandSize() const override { if(on)P(" GAES"); return CMFCBaseToolBar::GetAvailableExpandSize(); }
 void GetPaneName(CString&s) const override { if(on)P(" GetPaneName"); CMFCBaseToolBar::GetPaneName(s);}
 void SetPaneAlignment(DWORD d) override { if(on)P(" SetPaneAlignment %x",d); CMFCBaseToolBar::SetPaneAlignment(d);}
 DWORD GetCurrentAlignment() const override { if(on)P(" GetCurrentAlignment"); return CMFCBaseToolBar::GetCurrentAlignment();}
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(on){ printf(" msg %x %llx",m,(m==WM_WINDOWPOSCHANGING||m==WM_SIZE)?w:0ull); if(m==WM_WINDOWPOSCHANGING||m==WM_WINDOWPOSCHANGED){WINDOWPOS*p=(WINDOWPOS*)l;printf(" %d %d %d %d f%x after%d",p->x,p->y,p->cx,p->cy,p->flags,p->hwndInsertAfter!=0);} puts(""); } return CMFCBaseToolBar::WindowProc(m,w,l);}
};
int main(){ Start();
 { Bar b; b.m_pData=0; }
 // is m_pData freed, and by which allocator
 { void* p=malloc(1000); HANDLE h=(HANDLE)_get_heap_handle(); Bar* b=new Bar; b->m_pData=p; b->m_nCount=3; b->~Bar(); P("(before free %d)",0);P("size after destroy %d",(int)HeapSize(h,0,p)==1000); 
   P("m_pData cleared %d", b->m_pData==0); }
 { struct Pn:CPane{Pn(){} ~Pn(){} using CPane::m_pData;}; void* p=malloc(1000); HANDLE h=(HANDLE)_get_heap_handle(); P("live %d",(int)HeapSize(h,0,p)==1000); Pn* b=new Pn; b->m_pData=p; b->~Pn(); P("CPane: size kept %d",(int)HeapSize(h,0,p)==1000);  }
 Frame f; f.Create(0,L"x",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400));P("frame"); CFrameWnd g; g.Create(0,L"y",WS_OVERLAPPEDWINDOW,CRect(0,0,500,400));
 Bar b; P("create %d",b.CPane::Create(0,WS_CHILD|WS_VISIBLE|CBRS_TOP,CRect(10,20,110,50),&f,100));
 Snap s((CPane*)&b,sizeof(CPane)); on=true;
 for(int n: {0,1,-5,77,2000}) { P("OnAfterStretch %d",n); b.OnAfterStretch(n); s.Diff("m"); CRect r; b.GetWindowRect(r); f.ScreenToClient(r); P(" at %s virt %s",Rc(r),Rc(b.m_rectVirtual)); }
 for(CWnd* w: {(CWnd*)0,(CWnd*)&f,(CWnd*)&g}) { P("OnAfterChangeParent %d",w==0?0:w==&f?1:2); b.OnAfterChangeParent(w); s.Diff("m"); }
 on=false; Bar n; Snap t((CPane*)&n,sizeof(CPane)); on=true; P("no window"); n.OnAfterStretch(5); t.Diff("s"); n.OnAfterChangeParent(0); n.OnAfterChangeParent(&f); t.Diff("p");
 on=false; f.ShowWindow(SW_SHOW); b.SetParent(&g); Pump(); on=true; P("shown, other parent"); b.OnAfterChangeParent(&f); s.Diff("m"); b.OnAfterStretch(33); s.Diff("m"); Pump();
 Stop(); }
