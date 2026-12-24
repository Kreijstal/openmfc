#include "o3.h"
#include "hook.h"
CWinApp theApp; static int calls=0;
static HRESULT WINAPI Nm(LPWSTR f,int n,LPWSTR c,int nc,LPWSTR s,int ns){ ++calls; if(f)lstrcpynW(f,L"C:\\Windows\\Resources\\Themes\\luna\\luna.msstyles",n); if(c)lstrcpynW(c,L"NormalColor",nc); if(s)lstrcpynW(s,L"NormalSize",ns); return S_OK; }
static int wt=0,wtc=0; static HWND wth; static HTHEME WINAPI GWT(HWND h){ ++wtc; wth=h; return (HTHEME)(INT_PTR)(wt?0x1234:0); }
struct W:CWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ printf("  msg %x\n",m); return CWnd::WindowProc(m,w,l);} };
int main(){ Start(); AFX_GLOBAL_DATA&g=*GetGlobalData(); HookFn(L"uxtheme","GetCurrentThemeName",(void*)Nm); W w; CWnd nw; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,50,50,0,0);
 HookFn(L"uxtheme","GetWindowTheme",(void*)GWT); for(wt=0;wt<2;++wt) for(int main=0;main<2;++main)for(int gl=0;gl<2;++gl)for(int d=0;d<2;++d){ theApp.m_pMainWnd=main?&nw:0; wtc=0; wth=0; M3::m_bUseGlobalTheme=gl; M3::m_bDefaultWinXPColors=d; calls=0; M3*c=new M3; printf("wt%d calls %d main? %d ",wt,wtc,wth==w.m_hWnd); printf("main%d global%d default%d ctor theme %d std %d calls %d handle %d dark %06lx",main,gl,d,(int)c->m_WinXPTheme,c->m_bIsStandardWinXPTheme,calls,c->m_hThemeWindow!=0,c->m_clrToolBarGradientDark); c->useOwn=false; calls=0; c->OnUpdateSystemColors(); printf(" | update %d std %d calls %d handle %d dark %06lx\n",(int)c->m_WinXPTheme,c->m_bIsStandardWinXPTheme,calls,c->m_hThemeWindow!=0,c->m_clrToolBarGradientDark); }
 puts("END"); Quit(); }
