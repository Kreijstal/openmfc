#include "o3.h"
CWinApp theApp; struct T:CMFCToolBar{ void D(int d){m_bIsDlgControl=d;} };
int main(){ Start(); M3 m; m.Mark(); Setup(m); CFrameWnd*f=new CFrameWnd; f->Create(0,L"x"); T t; t.Create(f); CRect r(10,10,50,40),z(0,0,0,0);
 for(int d=0;d<2;++d){ t.D(d); 
#define G(n,c) printf("dlg%d %s\n",d,n); Guard([&]{ Meta dc; CRect q=r; m.CMFCVisualManager::c; dc.Done(); })
 G("fill",OnFillBarBackground(&dc,&t,r,z)); G("border",OnDrawPaneBorder(&dc,&t,q)); G("grip",OnDrawBarGripper(&dc,r,1,&t)); G("sep",OnDrawSeparator(&dc,&t,r,1)); }
 puts("END"); Quit(); }
