#include "sb.h"
static int gR; static LRESULT CALLBACK FakeHit(HWND h,UINT m,WPARAM w,LPARAM l){ return m==WM_NCHITTEST?gR:CallWindowProcW(gS2,h,m,w,l); }
int main(){ CFrameWnd*f=Init(); f->ShowWindow(SW_SHOW); for(int grip:{0,1}){ SB s; s.CreateEx(f,grip?SBARS_SIZEGRIP:0,WS_CHILD|WS_VISIBLE|CBRS_BOTTOM,1); if(!grip)s.ModifyStyle(SBARS_SIZEGRIP,0); f->RecalcLayout(); s.Hook(); s.m_pfnSuper=FakeHit; CRect r; s.GetWindowRect(r); for(int x:{r.left+5,r.right-20,r.right-3}){ for(gR=-2;gR<24;++gR)printf("%d ",(int)s.SendMessage(WM_NCHITTEST,0,MAKELONG(x,r.bottom-3))); puts(""); } } END; }
