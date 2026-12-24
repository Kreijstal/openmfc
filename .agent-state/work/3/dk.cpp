#include "o3.h"
#include <afxdropdowntoolbar.h>
CWinApp theApp;
struct D5:M3{}; struct FT:CMFCToolBar{ int fake=-1; BOOL IsDocked()const override{ printf("  >IsDocked\n"); return fake<0?CMFCToolBar::IsDocked():fake; } BOOL IsHorizontal()const override{ printf("  >IsHorizontal\n"); return CMFCToolBar::IsHorizontal(); } BOOL IsFloating()const override{ printf("  >IsFloating\n"); return fake<0?CMFCToolBar::IsFloating():!fake; } };
int main(){ Start(); D5 m; m.Mark(); Setup(m); struct FF:CFrameWndEx{ void PostNcDestroy()override{} } f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,300)); FT a; a.Create(&f); CMFCDropDownToolBar dd; dd.Create(&f); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,300,200,0,0); CMFCToolBar c; c.Create(&w); FT u; FT fk; fk.fake=1; fk.Create(&f); FT fl; fl.fake=0; fl.Create(&f); FT dk; dk.Create(&f,AFX_DEFAULT_TOOLBAR_STYLE,99); f.EnableDocking(CBRS_ALIGN_ANY); dk.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&dk); m.Mark();
 struct{const char*n;CMFCToolBar*b;}B[]={{"in frame",&a},{"dropdown",&dd},{"in popup",&c},{"unmade",&u},{"fake docked",&fk},{"fake floating",&fl},{"docked",&dk}};
 for(auto&x:B){ printf("%s docked %d floating %d site %d style %lx\n",x.n,x.b->IsDocked(),x.b->IsFloating(),x.b->GetParentDockSite()!=0,x.b->GetPaneStyle()); for(int nc=0;nc<2;++nc){ printf("fill %s nc%d\n",x.n,nc); Guard([&]{ Meta d; m.OnFillBarBackground(&d,x.b,CRect(0,0,50,30),CRect(0,0,50,30),nc); d.Done(); }); } }
 puts("END"); Quit(); }
