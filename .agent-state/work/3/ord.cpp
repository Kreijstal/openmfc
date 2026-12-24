#include "o3.h"
#include "hook.h"
CWinApp theApp;
struct L:M3{ 
 void ModifyGlobalColors()override{ AFX_GLOBAL_DATA&g=*GetGlobalData(); auto P=[&](const char*t){ printf("  %s face %06lx sh %06lx hi %06lx dk %06lx li %06lx br %06lx text %06lx | bar %06lx %06lx tool %06lx %06lx cust %06lx %06lx base %06lx\n",t,g.clrBarFace,g.clrBarShadow,g.clrBarHilite,g.clrBarDkShadow,g.clrBarLight,BC(g.brBarFace.m_hObject),g.clrBarText,m_clrBarGradientDark,m_clrBarGradientLight,m_clrToolBarGradientDark,m_clrToolBarGradientLight,m_clrCustomizeButtonGradientDark,m_clrCustomizeButtonGradientLight,m_clrMenuShadowBase); }; P("> Modify"); M3::ModifyGlobalColors(); P("< Modify"); }
 COLORREF GetWindowColor()const override{ printf("  GetWindowColor\n"); return M3::GetWindowColor(); }
 COLORREF GetBaseThemeColor()override{ puts("  GetBaseThemeColor"); return M3::GetBaseThemeColor(); }
};
int main(){ Start(); srand(3); { M3 m0; hn[m0.m_hThemeWindow]="Window"; hn[m0.m_hThemeButton]="Button"; } L m; Hooks(); AFX_GLOBAL_DATA&g=*GetGlobalData(); auto Rc=[]{ return RGB(rand()&255,rand()&255,rand()&255); }; for(auto&x:inSys)x=Rc(); for(auto&x:inTheme)x=Rc(); logCalls=true;
 for(int d:{32,8})for(int t:{0,1,2,3}){ m.theme=(M3::WinXpTheme)t; g.m_nBitsPerPixel=d; g.clrBarFace=1; g.clrBarShadow=2; g.clrBarHilite=3; g.clrBarDkShadow=4; g.clrBarLight=5; printf("== %d bit theme %d\n",d,t); m.OnUpdateSystemColors(); }
 g.m_nBitsPerPixel=32; puts("direct modify"); for(int s:{0,1})for(int t:{-1,0,1,2,3}){ m.m_WinXPTheme=(M3::WinXpTheme)t; m.m_bIsStandardWinXPTheme=s; printf("std %d theme %d\n",s,t); g.clrBarFace=1; g.clrBarShadow=2; g.clrBarHilite=3; g.clrBarDkShadow=4; g.clrBarLight=5; m.ModifyGlobalColors(); printf(" base %06lx\n",m.GetBaseThemeColor()); }
 for(HTHEME h:{(HTHEME)0,m.m_hThemeWindow}){} Quit(); }
