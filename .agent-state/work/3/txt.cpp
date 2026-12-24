#include "o3.h"
CWinApp theApp;
struct PW:CMFCDesktopAlertWnd{ void S(int s){m_bSmallCaption=s;} };
int main(){ Start(); M3 m; m.Mark(); Setup(m); srand(5); Can c; for(int i=0;i<400;++i){ int v[]={rand()%256,rand()%256,rand()%256}; if(i&1)for(int&x:v)x=126+rand()%7; m.m_clrHighlightMenuItem=RGB(v[0],v[1],v[2]); if(i%5==0){ m.m_clrHighlight=m.m_clrHighlightMenuItem; m.m_clrHighlightMenuItem=(COLORREF)-1; } printf("%d %d %d: %s\n",v[0],v[1],v[2],N(m.OnFillCommandsListBackground(&c,CRect(0,0,9,9),1)).c_str()); }
 PW w; struct F:CFrameWnd{ void PostNcDestroy()override{} } f; f.Create(0,L"x"); for(int s=0;s<2;++s)for(auto r:{CRect(0,0,100,20),CRect(3,4,60,11),CRect(5,5,20,8),CRect(9,1,140,40)}){ w.S(s); printf("cap small%d (%d,%d,%d,%d)\n",s,r.left,r.top,r.right,r.bottom); COLORREF q=0; Guard([&]{ Meta d; q=m.OnDrawPopupWindowCaption(&d,r,&w); d.Done(); }); printf(" ret %s\n",N(q).c_str()); }
 CMFCRibbonStatusBar*rs=0; for(int k=0;k<9;++k){ m.OnUpdateSystemColors(); }
 puts("END"); Quit(); }
