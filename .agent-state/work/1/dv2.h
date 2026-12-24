#include "dv.h"
static LF*f; static LPn*p,*q,*r,*x; static HWND hd;
static LD* Dv(CDockablePane*p){ return (LD*)p->GetDefaultPaneDivider(); }
static LD* Inner(int n){ for(auto&e:g_names) if(e.second=="D"+std::to_string(n)) return (LD*)e.first; return 0; }
static void SS(const char*t){ L("== %s",t); Show(); }
static void Rtc(){ CPaneDivider::m_pContainerManagerRTC=RUNTIME_CLASS(LM); CPaneDivider::m_pSliderRTC=RUNTIME_CLASS(LD); g_contRTC=RUNTIME_CLASS(LC); }
static HWND TrackWnd(){ HWND h=0; HWND res=0; while((h=::FindWindowEx(0,h,0,0))){ DWORD pid; ::GetWindowThreadProcessId(h,&pid); if(pid!=GetCurrentProcessId()||!::IsWindowVisible(h)) continue; CWnd*w=CWnd::FromHandlePermanent(h); if(w&&w!=f&&!w->IsKindOf(RUNTIME_CLASS(CFrameWnd))&&strcmp(w->GetRuntimeClass()->m_lpszClassName,"CPaneFrameWnd")&&strcmp(w->GetRuntimeClass()->m_lpszClassName,"CMultiPaneFrameWnd")) res=h; } return res; }
static void Tr(const char*t){ HWND h=TrackWnd(); if(!h){L("%s: no track wnd",t);return;} CRect a; ::GetWindowRect(h,&a); f->ScreenToClient(&a); wchar_t c[80]; ::GetClassName(h,c,80); CWnd*w=CWnd::FromHandlePermanent(h); L("%s: track %s style %lx ex %lx rtc %s own %s",t,RS(a).c_str(),::GetWindowLong(h,GWL_STYLE),::GetWindowLong(h,GWL_EXSTYLE),w->GetRuntimeClass()->m_lpszClassName,N(CWnd::FromHandlePermanent(::GetWindow(h,GW_OWNER))).c_str()); BYTE al=0;DWORD fl=0;COLORREF k=0; if(::GetLayeredWindowAttributes(h,&k,&al,&fl))L("   layered %lx %d %lx",k,al,fl); }
static void MouseAt(LD*d,UINT m,int x,int y){ CPoint c(x,y); d->ClientToScreen(&c); ::SetCursorPos(c.x,c.y); d->SendMessage(m,m==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(x,y)); }
