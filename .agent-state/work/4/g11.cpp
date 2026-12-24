#include "o7.h"
TheApp app; static bool logging=false;
struct FX : CFrameWndEx { LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(logging)printf("  msg %x %d\n",m,(int)w); return CFrameWndEx::WindowProc(m,w,l); } };
struct W7 : CMFCVisualManagerWindows7 { using CMFCVisualManagerWindows7::m_ActivateFlag; };
int main(){ NODWM START; auto&m=*new F7; Use(&m); m.OnUpdateSystemColors(); m.Fake(); auto&w7=*new W7; w7.OnUpdateSystemColors(); Use(&m);
 for(int k=0;k<4;++k){ auto&f=*new FX; f.Create(0,L"HHH",k==2?WS_CHILD|WS_VISIBLE:WS_OVERLAPPEDWINDOW,CRect(20,20,220,160),k==2?CWnd::GetDesktopWindow():0); if(k==1){auto b=new RBar; b->Create(&f);} if(k!=3)f.ShowWindow(SW_SHOWNA); logging=true; for(int a:{0,0,1}){ printf("2007 frame%d activate %d\n",k,a); int r=m.OnNcActivate(&f,a); printf(" ret %d\n",r); } for(int a:{0,1}){ printf("win7 frame%d activate %d\n",k,a); int r=w7.OnNcActivate(&f,a); printf(" ret %d\n",r); } logging=false; }
 CFrameWnd p; p.Create(0,L"",WS_OVERLAPPEDWINDOW,CRect(0,0,100,100)); printf("plain frame %d %d\n",m.OnNcActivate(&p,0),m.OnNcPaint(&p,CObList(),CRect(0,0,0,0))); CDialog dl; CWnd c; c.CreateEx(0,L"static",L"",WS_POPUP,0,0,50,50,0,0); printf("wnd %d %d\n",m.OnNcActivate(&c,0),m.OnNcPaint(&c,CObList(),CRect(0,0,0,0)));
 { CMFCRibbonBar b; b.Create(&p); printf("ribbon in CFrameWnd %d\n",m.GetRibbonBar(&p)!=0); } 
 DONE }
