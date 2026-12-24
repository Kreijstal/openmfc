#include "o7.h"
TheApp app;
int main(){ NODWM START; char n[199]; auto&m=*new F7; Use(&m); m.OnUpdateSystemColors(); m.Fake();  CObList none;
 for(int k:{SM_CXFRAME,SM_CXFIXEDFRAME,SM_CXBORDER,SM_CXEDGE,92,SM_CYCAPTION,SM_CXSMICON}) printf("sm%d=%d ",k,GetSystemMetrics(k)); puts("");
 for(int i=0;i<128;++i){ DWORD s=WS_POPUP; if(B(i,0))s|=WS_BORDER; if(B(i,1))s|=WS_DLGFRAME; if(B(i,2))s|=WS_SYSMENU; if(B(i,3))s|=WS_THICKFRAME; if(B(i,4))s|=WS_MINIMIZEBOX; if(B(i,5))s|=WS_MAXIMIZEBOX; if(B(i,6))s|=WS_MAXIMIZE; Canvas c(205,35); m.DrawNcCaption(&c.dc,CRect(0,0,200,30),s,0,L"HHH",L"",0,0,1,0,none); GdiFlush(); int x0=99,y0=99; for(int y=0;y<30;++y)for(int x=0;x<200;++x)if(F7::ColorNames().count(PartName(c.bits[y*c.cx+x]&0xffffff))){ x0=(std::min)(x0,x); y0=(std::min)(y0,y); } printf("bord%d dlg%d sys%d thick%d min%d max%d maximized%d: %d,%d\n",B(i,0),B(i,1),B(i,2),B(i,3),B(i,4),B(i,5),B(i,6),x0,y0); }
 DONE }
