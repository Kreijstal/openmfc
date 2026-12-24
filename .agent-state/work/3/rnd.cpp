#include "o3.h"
#include "hook.h"
CWinApp theApp;
struct B:M3{ int mode=0; COLORREF base=0; COLORREF GetBaseThemeColor()override{ COLORREF r=M3::GetBaseThemeColor(); return mode==1?base:r; } COLORREF GetWindowColor()const override{ return mode==2?base:M3::GetWindowColor(); } void ModifyGlobalColors()override{ if(mode!=3)M3::ModifyGlobalColors(); } };
int main(){ Start(); srand(11); auto Rc=[]{ return RGB(rand()&255,rand()&255,rand()&255); }; { M3 m0; } B m; AFX_GLOBAL_DATA&g=*GetGlobalData(); Hooks(); int hk[]={103823,203823,1803821,203822,153823};
 for(int k=0;k<1500;++k){ for(auto&x:inSys)x=Rc(); int kind=rand()%4; for(auto&x:inTheme){ x=Rc(); if(kind==1)x|=0xc0c0c0; if(kind==2)x&=0x3f3f3f; if(kind==3)x=(x&255)*0x10101; } for(int h:hk)inHint[h]=Rc(); m.theme=(M3::WinXpTheme)(rand()%5-1); m.mode=rand()%6; m.base=Rc();
#define X(n) g.n=Rc();
 GCOL(X)
#undef X
 g.m_nBitsPerPixel=rand()%9?32:8; g.m_bIsBlackHighContrast=rand()%11==0; g.m_bIsWhiteHighContrast=rand()%11==0; m.OnUpdateSystemColors(); unsigned h=0; bool full=getenv("K")&&atoi(getenv("K"))==k; auto add=[&](COLORREF c){ h=h*16777619^c; if(full)printf("   %06lx\n",c); };
 auto sum=[&]{ h=0;
#define X(n) full?(void)printf(#n):void(); add(m.n);
 PALETTE(X) X(m_clrGripper)
#undef X
#define X(n) full?(void)printf(#n):void(); add(BC(m.n.m_hObject));
 BRUSHES(X)
#undef X
#define X(n) full?(void)printf(#n):void(); add(PC(m.n.m_hObject));
 PENS(X)
#undef X
#define X(n) full?(void)printf("g." #n):void(); add(g.n);
 GCOL(X)
#undef X
 add(BC(g.brBarFace.m_hObject)); add(m.GetBaseThemeColor()); add(m.GetSmartDockingHighlightToneColor()); }; sum(); printf("%d th%d std%d mode%d bpp%d %d%d %08x\n",k,m.m_WinXPTheme,m.m_bIsStandardWinXPTheme,m.mode,g.m_nBitsPerPixel,g.m_bIsBlackHighContrast,g.m_bIsWhiteHighContrast,h); }
 Quit(); }
