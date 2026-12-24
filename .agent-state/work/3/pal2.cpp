#include "o3.h"
CWinApp theApp;
int main(){ Start(); M3 m; for(int d=0;d<2;++d) for(int t=-1;t<4;++t){ m.SetDefaultWinXPColors(d); m.theme=(M3::WinXpTheme)t; OutputDebugStringA("=====\n"); printf("=== default %d theme %d\n",d,t); fflush(stdout); IsThemeActive(); m.OnUpdateSystemColors(); m.Handles(); if(!d){ char s[20]; sprintf(s,"nodefault theme %d",t); m.Dump(s);} } puts("=== end"); Quit(); }
