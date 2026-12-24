#include "tbmake.h"
static void Menu(int h){ NONCLIENTMETRICSW n={sizeof n}; SystemParametersInfoW(SPI_GETNONCLIENTMETRICS,sizeof n,&n,0); n.lfMenuFont.lfHeight=h; SystemParametersInfoW(SPI_SETNONCLIENTMETRICS,sizeof n,&n,0); }
int main(int c,char**){ int k=GetEnvironmentVariableW(L"K",0,0)?_wtoi(_wgetenv(L"K")):0; printf("k %d\n",k); if(k==0)Menu(-30); CFrameWnd*f=Init(); if(k==1)Menu(-30); TB*t=new TB; if(k==2)Menu(-30);  t->CreateEx(f); if(k==3)Menu(-30); t->GetToolBarCtrl().SetExtendedStyle(TBSTYLE_EX_DRAWDDARROWS); 
 auto v=Make("D"),b=Make("b"); if(k==4)t->CalcSize(b.data(),1),Menu(-30); printf("cx %d arrow %d\n",GetSystemMetrics(SM_CXMENUCHECK),t->CalcSize(v.data(),1).cx-23);
 Menu(-12); END; }
