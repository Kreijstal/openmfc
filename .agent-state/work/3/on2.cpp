#include "o3.h"
CWinApp theApp;
int main(){ Start(); M3&m=*new M3; CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,400,300,0,0); m.m_clrToolBarGradientDark=0; m.m_clrToolBarGradientLight=RGB(200,100,0); m.m_bIsStandardWinXPTheme=0;
 for(int loc=0;loc<2;++loc){ CMFCTabCtrl tc; tc.Create(CMFCTabCtrl::STYLE_3D_ONENOTE,CRect(0,0,350,200),&w,1,loc?CMFCBaseTabCtrl::LOCATION_TOP:CMFCBaseTabCtrl::LOCATION_BOTTOM); CWnd p; p.Create(0,L"p",WS_CHILD,CRect(0,0,10,10),&tc,10); tc.AddTab(&p,L"",(UINT)-1); tc.RecalcLayout();
 for(int n:{10,14,18,20,21,22,25,30,33,40}){ Can c; m.OnDrawTab(&c,CRect(20,10,110,10+n),0,0,&tc); printf("top%d n%d:",loc,n); for(int y=9;y<=11+n;++y)printf(" %d",GetRValue(c.At(20+n+12,y))); puts(""); } tc.DestroyWindow(); }
 Quit(); }
