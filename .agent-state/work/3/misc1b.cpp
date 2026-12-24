#include "o3.h"
#include "hook.h"
CWinApp theApp;
struct L:M3{ DECLARE_DYNCREATE(L)
 bool mod=true; void OnUpdateSystemColors()override{ puts("  > OnUpdateSystemColors"); M3::OnUpdateSystemColors(); puts("  < OnUpdateSystemColors"); }
 void ModifyGlobalColors()override{ AFX_GLOBAL_DATA&g=*GetGlobalData(); printf("  > ModifyGlobalColors face %06lx menulight %06lx dark %06lx std %d th %d\n",g.clrBarFace,m_clrMenuLight,m_clrToolBarGradientDark,m_bIsStandardWinXPTheme,m_WinXPTheme); if(mod)M3::ModifyGlobalColors(); printf("  < face %06lx shadow %06lx hil %06lx dk %06lx light %06lx text %06lx\n",g.clrBarFace,g.clrBarShadow,g.clrBarHilite,g.clrBarDkShadow,g.clrBarLight,g.clrBarText); }
 COLORREF GetWindowColor()const override{ printf("  GetWindowColor\n"); return M3::GetWindowColor(); }
 COLORREF GetBaseThemeColor()override{ puts("  GetBaseThemeColor"); return M3::GetBaseThemeColor(); }
 WinXpTheme GetStandardWindowsTheme()override{ puts("  GetStandardWindowsTheme"); return M3::GetStandardWindowsTheme(); }
 BOOL IsWindowsThemingSupported()const override{ puts("  IsWindowsThemingSupported"); return M3::IsWindowsThemingSupported(); }
};
IMPLEMENT_DYNCREATE(L,CMFCVisualManagerOffice2003)
struct W:CWnd{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m!=WM_GETTEXT&&m!=WM_GETTEXTLENGTH)printf("  msg %x\n",m); return CWnd::WindowProc(m,w,l);} };
int main(){ Start(); AFX_GLOBAL_DATA&g=*GetGlobalData(); puts("ctor"); L*m=new L; printf("depth %d menushadow %d\n",g.m_nBitsPerPixel,m->GetMenuShadowDepth());
 printf("defaults: global %d status %d xp %d\n",B3::IsUseGlobalTheme(),B3::IsStatusBarOfficeXPLook(),B3::IsDefaultWinXPColorsEnabled());
 printf("margins %d %d %d %d %d %d %d %d %d border %d last %d connect %d\n",m->GetTasksPaneHorzMargin(),m->GetTasksPaneVertMargin(),m->GetTasksPaneGroupVertOffset(),m->GetTasksPaneGroupCaptionHeight(),m->GetTasksPaneGroupCaptionHorzOffset(),m->GetTasksPaneGroupCaptionVertOffset(),m->GetTasksPaneTaskHorzOffset(),m->GetTasksPaneIconHorzOffset(),m->GetTasksPaneIconVertOffset(),m->GetPopupMenuBorderSize(),m->m_bDrawLastTabLine,m->m_bConnectMenuToParent);
 printf("flags emboss %d fade %d frameMenu %d flat %d shadowhl %d xpmenus %d owner %d all3d %d\n",m->IsEmbossDisabledImage(),m->IsFadeInactiveImage(),m->IsFrameMenuCheckedItems(),m->IsMenuFlatLook(),m->IsShadowHighlightedImage(),m->IsOfficeXPStyleMenus(),m->IsOwnerDrawCaption(),m->AlwaysHighlight3DTabs());
 W w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,50,50,0,0); W c; c.Create(0,L"c",WS_CHILD,CRect(0,0,5,5),&w,5); theApp.m_pMainWnd=&w;
 for(int i=1;i>=0;--i){ printf("SetUseGlobalTheme %d\n",i); B3::SetUseGlobalTheme(i); printf("SetStatusBarOfficeXPLook %d\n",i); B3::SetStatusBarOfficeXPLook(i); printf("SetDefaultWinXPColors %d\n",i); B3::SetDefaultWinXPColors(i); printf(" now %d %d %d\n",B3::IsUseGlobalTheme(),B3::IsStatusBarOfficeXPLook(),B3::IsDefaultWinXPColorsEnabled()); }
 B3::SetUseGlobalTheme(5); B3::SetStatusBarOfficeXPLook(6); printf("%d %d\n",B3::IsUseGlobalTheme(),B3::IsStatusBarOfficeXPLook()); 
 puts("current by class"); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(L)); printf("inst %d\n",CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(L))); puts("set 1"); B3::SetDefaultWinXPColors(1); puts("same 1"); B3::SetDefaultWinXPColors(1); puts("global"); B3::SetUseGlobalTheme(0); puts("status"); B3::SetStatusBarOfficeXPLook(0);
 puts("other manager"); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)); CMFCVisualManager::GetInstance(); B3::SetDefaultWinXPColors(0); puts("destroy"); CMFCVisualManager::DestroyInstance(); B3::SetDefaultWinXPColors(1); puts("-- no instance end");
 CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(L)); auto*l=(L*)CMFCVisualManager::GetInstance();
 for(int d:{4,8,9,15,16}){ g.m_nBitsPerPixel=d; g.clrBarFace=0x112233; l->theme=l->WinXpTheme_None; printf("depth %d\n",d); l->OnUpdateSystemColors(); printf("  bargrad %06lx %06lx\n",l->m_clrBarGradientDark,l->m_clrBarGradientLight); }
 auto pr=[&](const char*t){ L*q=new L; B3*b=new B3; M3*c=new M3; printf("FRESH %s L %d B3 %d M3 %d inst %d\n",t,(int)q->m_WinXPTheme,(int)((M3*)b)->m_WinXPTheme,(int)c->m_WinXPTheme,CMFCVisualManager::GetInstance()==l); }; g.m_nBitsPerPixel=8; pr("8"); g.m_nBitsPerPixel=32; pr("32"); B3::SetStatusBarOfficeXPLook(1); pr("status"); theApp.m_pMainWnd=0; pr("main"); g.m_nBitsPerPixel=8; pr("8 again"); g.m_nBitsPerPixel=32;
 l->mod=false; l->OnUpdateSystemColors(); l->Dump("no modify");
 Quit(); }
