#include "o7.h"
TheApp app; static bool logging=false;
struct FX : CFrameWndEx { LRESULT WindowProc(UINT m,WPARAM w,LPARAM l) override { if(logging)printf("  msg %x %d\n",m,(int)w); return CFrameWndEx::WindowProc(m,w,l); } };
int main(){ START; char n[99]; static M m; Use(&m); auto&f=*new FX; f.Create(0,L"HHH",WS_OVERLAPPEDWINDOW,CRect(20,20,220,160)); auto b=new RBar; b->Create(&f); f.ShowWindow(SW_SHOWNA); 
 for(int k=0;k<3;++k){ if(k==1)f.SetIcon(LoadIcon(0,IDI_ERROR),TRUE); if(k==2)f.SetIcon(LoadIcon(0,IDI_WARNING),FALSE); printf("caption %d\n",k); logging=true; CDC d; d.CreateCompatibleDC(0); m.OnDrawRibbonCaption(&d,b,CRect(0,0,200,30),CRect(0,0,200,30)); logging=false; S(FMT("pic %d",k), m.OnDrawRibbonCaption(d,b,CRect(0,0,80,30),CRect(0,0,80,30))); }
 DONE }
