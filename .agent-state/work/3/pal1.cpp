#include "o3.h"
CWinApp theApp;
int main(){ Start(); AFX_GLOBAL_DATA&g=*GetGlobalData(); 
 { M3 m; printf("themed %d window %d asked %d depth %d margins\n",IsThemeActive(),m.IsWindowsThemingSupported(),m.asked,g.m_nBitsPerPixel); wchar_t a[300]=L"",b[300]=L""; GetCurrentThemeName(a,300,b,300,0,0); printf("%ls %ls\n",a,b);
 m.Dump("ctor");
 for(int t=-1;t<4;++t){ m.theme=(M3::WinXpTheme)t; m.asked=0; m.OnUpdateSystemColors(); printf("asked %d\n",m.asked); char s[20]; sprintf(s,"theme %d",t); m.Dump(s);} }
 Quit(); }
