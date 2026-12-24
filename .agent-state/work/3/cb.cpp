#include "o3.h"
#include "hook.h"
CWinApp theApp;
int main(){ Start(); M3 m; m.Mark(); Setup(m); for(auto&t:themeNames)hn[t.first]=t.second; if(getenv("HK")){ Hooks(); logCalls=true; } CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,300,200,0,0); w.ShowWindow(SW_SHOWNOACTIVATE);
 for(int i=0;i<31;++i)if(GetSysColor(i)==0xaeaeae)printf("sys %d\n",i);
 for(int k=0;k<4;++k){ CEdit e; e.Create(WS_CHILD|WS_VISIBLE|(k&1?WS_BORDER:0)|(k&2?WS_DISABLED:0),CRect(10,10,60,40),&w,5); if(k==3)e.SetFocus(); { CWindowDC a(&e); a.FillSolidRect(0,0,50,30,RGB(255,0,255)); } m.OnDrawControlBorder(&e); { CWindowDC a(&e); printf("control:"); for(int i=0;i<4;++i)printf(" %s",N(a.GetPixel(i,i)).c_str()); for(int i=1;i<5;++i)printf(" %s",N(a.GetPixel(50-i,30-i)).c_str()); puts(""); } e.DestroyWindow(); }
 COLORREF*g=&GetGlobalData()->clrBtnFace; for(int i=0;i<31;++i){ g[i]=0x10203*(i+1); } CEdit e; e.Create(WS_CHILD|WS_VISIBLE,CRect(10,10,60,40),&w,5); m.OnDrawControlBorder(&e); { CWindowDC a(&e); printf("global %06lx %06lx\n",a.GetPixel(0,0),a.GetPixel(49,29)); } e.DestroyWindow(); puts("END"); Quit(); }
