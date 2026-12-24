#include "rib.h"
#include "looks.h"
#include <dwmapi.h>
#pragma comment(lib,"dwmapi")
TheApp app;
static HRESULT __stdcall NoDwm(BOOL*p){ *p=FALSE; return S_OK; }
struct O7 : CMFCVisualManagerOffice2007 { using CMFCVisualManagerOffice2007::IsWindowActive; using CMFCVisualManagerOffice2007::m_ActivateFlag; };
struct W7 : CMFCVisualManagerWindows7 { using CMFCVisualManagerWindows7::IsWindowActive; using CMFCVisualManagerWindows7::m_ActivateFlag; };
template<class T> void Go(T&m, const char*k){ Use(&m); m.OnUpdateSystemColors(); printf("%s owner %d\n",k,m.IsOwnerDrawCaption());
 for(int f=0;f<6;++f){ auto&fr=*new Fr; fr.Create(0,L"title",f==4?WS_POPUP:WS_OVERLAPPEDWINDOW,CRect(20,20,420,320)); CMFCRibbonBar*bar=0; if(f){ bar=f==3?new CMFCRibbonBar(FALSE):new RBar; bar->Create(&fr); if(f==2)bar->ShowWindow(SW_HIDE); } if(f!=5)fr.ShowWindow(SW_SHOWNA);
  printf(" frame%d bar %d present %d active %d flags %d\n",f,m.GetRibbonBar(&fr)==bar,m.IsRibbonPresent(&fr),m.IsWindowActive(&fr),(int)m.m_ActivateFlag.GetCount());
  for(int a:{0,1,0}){ int r=m.OnNcActivate(&fr,a); BOOL v=9; BOOL p=9; BOOL has=m.m_ActivateFlag.Lookup(fr.m_hWnd,p); printf("  activate%d ret %d active %d map %d %d\n",a,r,m.IsWindowActive(&fr),has,p); }
  CObList l; printf("  ncpaint %d region %d\n",m.OnNcPaint(&fr,l,CRect(0,0,0,0)),m.OnSetWindowRegion(&fr,CSize(400,300))); CRgn g; g.CreateRectRgn(0,0,0,0); int t=fr.GetWindowRgn(g); CRect b(0,0,0,0); if(t)g.GetRgnBox(b); printf("  rgn %d %d,%d,%d,%d\n",t,RC(b)); fflush(stdout); }
 CWnd plain; plain.Create(0,L"",WS_CHILD,CRect(0,0,9,9),CWnd::GetDesktopWindow(),1); printf(" plain bar %d present %d act %d active %d\n",m.GetRibbonBar(&plain)!=0,m.IsRibbonPresent(&plain),m.OnNcActivate(&plain,1),m.IsWindowActive(&plain));
}
int main(){ LoadLibraryA("dwmapi.dll"); Patch(GetModuleHandleA("dwmapi.dll"),"DwmIsCompositionEnabled",(void*)NoDwm); START; BOOL q=7; DwmIsCompositionEnabled(&q); printf("direct %d\n",q); printf("dwm %d\n",GetGlobalData()->IsDwmCompositionEnabled()); int s=0; static O7 none; Go(none,"2007 unloaded"); s=CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_LunaBlue); printf("SetStyle %d\n",s); auto&o=*new O7; Go(o,"2007"); auto&w=*new W7; Go(w,"win7"); DONE }
