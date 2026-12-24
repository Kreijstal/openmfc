#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199]; KnownColors(); HICON ic=LoadIcon(0,IDI_APPLICATION);
 auto box=[&](const DrawFn&f){ Canvas a(200,60),b(200,60); f(&a.dc); GdiFlush(); int L=999,T=999,R=-1,Bo=-1; for(int y=0;y<60;++y)for(int x=0;x<200;++x)if((a.bits[y*200+x]^b.bits[y*200+x])&0xffffff){ L=__min(L,x);T=__min(T,y);R=__max(R,x);Bo=__max(Bo,y);} printf("  pixels %d,%d,%d,%d",L,T,R+1,Bo+1); };
 auto show=[&](const char*w,CWnd&f,bool icons){ auto&bar=*new RBar; bar.Create(&f); if(icons){ f.SetIcon(ic,FALSE); f.SetIcon(ic,TRUE);} KnownColors(); for(LPCTSTR s:{L"f",L"A long title",L"",L"Doc.txt - Application"}){ f.SetWindowText(s); for(int wd:{3,10,20,25,30,34,40,60,90,91,150}){ auto go=[&](CDC*d){CFont*o=d->SelectObject(&GetGlobalData()->fontRegular);m.OnDrawRibbonCaption(d,&bar,CRect(0,0,180,40),CRect(5,5,5+wd,25));d->SelectObject(o);}; std::string t=Records(go); size_t p=t.find("textout"); printf("%s '%ls' w%d: %s ",w,s,wd,p==t.npos?"-":t.substr(p,70).substr(0,t.substr(p,70).find('\n')).c_str()); if(icons)box(go); puts(""); } } };
 auto&f1=*new Fr; f1.Create(0,L"f",WS_POPUP,CRect(0,0,300,200)); show("popup",f1,0); auto&f2=*new Fr; f2.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); show("over",f2,0); 
 auto&f3=*new Fr; f3.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); show("icon",f3,1); auto&f5=*new Fr; f5.Create(0,L"f",WS_CAPTION|WS_MINIMIZEBOX,CRect(0,0,300,200)); show("nosys",f5,1);
 DONE }
