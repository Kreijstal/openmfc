#include "rib.h"
#include <uxtheme.h>
#include <vssym32.h>
TheApp app;
struct T:M{ using CMFCBaseVisualManager::m_hThemeToolTip; using CMFCBaseVisualManager::m_hThemeWindow; };
int main(){ START; static M m; Watch(&m); char n[199]; const CRect r(10,12,40,31); COLORREF c,a,b; KnownColors(); HANDLE h=((T&)m).m_hThemeToolTip;
 for(int p=0;p<7;++p)for(int s=0;s<3;++s)for(int i:{TMT_BORDERCOLOR,TMT_FILLCOLOR,TMT_TEXTCOLOR,TMT_EDGELIGHTCOLOR,TMT_EDGEHIGHLIGHTCOLOR,TMT_EDGESHADOWCOLOR,TMT_EDGEDKSHADOWCOLOR,TMT_EDGEFILLCOLOR,TMT_BORDERCOLORHINT,TMT_FILLCOLORHINT,TMT_TEXTBORDERCOLOR,TMT_GLOWCOLOR}) if(!GetThemeColor(h,p,s,i,&c)) printf("%d.%d.%d=%06x ",p,s,i,c); puts("");
 a=1;b=2; Records([&](CDC*d){m.OnFillToolTip(d,0,r,a,b);}); printf("fill colours %06x %06x\n",a,b);
 S("raw", CBrush q(HS_DIAGCROSS,RGB(1,1,1)); m.OnDrawCheckBoxEx(d,r,2,0,0,1));
 auto show=[&](const char*w,CWnd&f){ auto&bar=*new RBar; bar.Create(&f); KnownColors(); for(int k=0;k<8;++k){ f.ShowWindow(k&1?SW_SHOWNA:SW_HIDE); bar.ShowWindow(k&2?SW_SHOWNA:SW_HIDE); f.SetWindowText(k&4?L"A long title":L"f"); CallLog().clear(); std::string t=Records([&](CDC*d){m.OnDrawRibbonCaption(d,&bar,CRect(0,0,90,30),CRect(5,5,85,25));}); size_t p=t.find("textout"); printf("%s vis%d barvis%d long%d: %s |%s\n",w,k&1,k>>1&1,k>>2,p==t.npos?"-":t.substr(p,60).substr(0,t.substr(p,60).find('\n')).c_str(),CallLog().c_str()); } };
 auto&f1=*new Fr; f1.Create(0,L"f",WS_POPUP,CRect(0,0,300,200)); show("popup",f1); auto&f2=*new Fr; f2.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); show("overlapped",f2); DONE }
