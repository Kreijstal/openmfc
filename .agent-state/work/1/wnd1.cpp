#include <afxwin.h>
#include <afxext.h>
CWinApp app; bool on=false;
struct T:CWnd{ const char*n; T(const char*x):n(x){} void PostNcDestroy()override{} void BeginModalState()override{CWnd::BeginModalState();} 
 LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(on&&(m==WM_ACTIVATE||m==WM_ENABLE||m==WM_SETFOCUS||m==WM_KILLFOCUS||m==WM_WINDOWPOSCHANGING||m==WM_SHOWWINDOW||m==WM_CANCELMODE)) printf(" %s %x %d\n",n,m,m==WM_ACTIVATE?(int)LOWORD(w):0); return CWnd::WindowProc(m,w,l);} 
 void Enable(bool e){ if(e)CWnd::EndModalState(); else CWnd::BeginModalState(); } };
struct SV:CScrollView{ void OnDraw(CDC*)override{} void PostNcDestroy()override{} using CView::OnScroll; };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 T a("a"),b("b"),c("c"),p("p"),n("null"); LPCTSTR cl=AfxRegisterWndClass(0);
 a.CreateEx(0,cl,L"a",WS_OVERLAPPEDWINDOW|WS_VISIBLE,0,0,200,100,(HWND)0,(HMENU)0); b.CreateEx(0,cl,L"b",WS_OVERLAPPEDWINDOW|WS_VISIBLE,50,0,200,100,(HWND)0,(HMENU)0);
 c.CreateEx(0,cl,L"c",WS_CHILD|WS_VISIBLE,0,0,50,50,a,(HMENU)1); p.CreateEx(0,cl,L"p",WS_POPUP|WS_VISIBLE,0,0,50,50,a,(HMENU)0);
 auto st=[&](const char*s){ HWND f=GetForegroundWindow(),x=GetActiveWindow(); auto nm=[&](HWND h){return h==a.m_hWnd?"a":h==b.m_hWnd?"b":h==c.m_hWnd?"c":h==p.m_hWnd?"p":h?"?":"0";}; printf("%s: fg %s act %s focus %s\n",s,nm(f),nm(x),nm(GetFocus())); };
 auto reset=[&](HWND h){ on=false; SetForegroundWindow(h); SetActiveWindow(h); SetFocus(h); on=true; };
 T*all[]={&a,&b,&c,&p}; for(T*from:all) for(T*w:all){ reset(from==&c?a.m_hWnd:from->m_hWnd); if(from==&c)c.SetFocus(); printf("== %s calls, %s active\n",w->n,from->n); w->ActivateTopParent(); st("after"); }
 reset(b); puts("== disabled"); a.EnableWindow(0); c.ActivateTopParent(); st("after"); p.ActivateTopParent(); st("after"); a.EnableWindow(); 
 reset(b); puts("== hidden"); a.ShowWindow(SW_HIDE); c.ActivateTopParent(); st("after"); on=false; a.ShowWindow(SW_SHOW); reset(b); puts("== iconic"); a.ShowWindow(SW_MINIMIZE); SetActiveWindow(b); c.ActivateTopParent(); st("after"); a.ShowWindow(SW_RESTORE);
 T d("d"),q("q"),e("e"); d.CreateEx(0,cl,L"d",WS_CHILD|WS_VISIBLE,0,0,30,30,p,(HMENU)1); q.CreateEx(0,cl,L"q",WS_POPUP|WS_VISIBLE,0,0,50,50,p,(HMENU)0); e.CreateEx(0,cl,L"e",WS_CHILD|WS_VISIBLE,0,0,20,20,d,(HMENU)1);
 T*more[]={&a,&b,&p,&q}; T*call[]={&a,&c,&d,&e,&q,&p}; for(T*from:more) for(T*w:call){ reset(from->m_hWnd); printf("== %s calls, %s active: ",w->n,from->n); on=false; w->ActivateTopParent(); HWND h=GetForegroundWindow(); printf("%s\n",h==a.m_hWnd?"a":h==b.m_hWnd?"b":h==p.m_hWnd?"p":h==q.m_hWnd?"q":"?"); }
 e.DestroyWindow();d.DestroyWindow();q.DestroyWindow();
 puts("== modal"); on=true; a.Enable(false); printf("en %d\n",a.IsWindowEnabled()); a.Enable(false); a.Enable(true); printf("en %d\n",a.IsWindowEnabled()); on=false;
 for(T*w:all) if(w!=&a) w->DestroyWindow(); a.DestroyWindow();
 CFrameWnd f; f.Create(0,L"f"); { SV v; CCreateContext cc; v.Create(0,0,WS_CHILD,CRect(0,0,100,100),&f,1,&cc); printf("%d %d\n",v.CView::OnScroll(0,0,TRUE),v.CView::OnScroll(0x101,5,FALSE)); v.SetScrollSizes(MM_TEXT,CSize(1000,2000)); v.ScrollToPosition(CPoint(33,44)); CPoint q=v.GetDeviceScrollPosition(); printf("%d %d\n",q.x,q.y); v.SetScrollSizes(MM_LOMETRIC,CSize(3000,3000)); v.ScrollToPosition(CPoint(100,-200)); q=v.GetDeviceScrollPosition(); printf("%d %d\n",q.x>0,q.y>0); v.DestroyWindow(); }
 puts("nowindow"); n.ActivateTopParent(); puts("ok");
 TerminateProcess(GetCurrentProcess(),0); }
