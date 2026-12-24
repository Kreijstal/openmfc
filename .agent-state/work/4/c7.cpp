#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199]; KnownColors(); HICON ic=LoadIcon(0,IDI_APPLICATION);
 auto box=[&](const DrawFn&f){ Canvas a(200,99),b(200,99); f(&a.dc); GdiFlush(); int L=999,T=999,R=-1,Bo=-1; for(int y=0;y<99;++y)for(int x=0;x<200;++x)if((a.bits[y*200+x]^b.bits[y*200+x])&0xffffff){ L=__min(L,x);T=__min(T,y);R=__max(R,x);Bo=__max(Bo,y);} printf("  pixels %d,%d,%d,%d",L,T,R+1,Bo+1); };
 auto one=[&](const char*w,CWnd&f,CRect cap,CRect tx){ static std::map<CWnd*,RBar*> bars; auto&bp=bars[&f]; if(!bp){ bp=new RBar; bp->Create(&f); KnownColors(); } f.SetWindowText(L"f"); auto go=[&](CDC*d){m.OnDrawRibbonCaption(d,bp,cap,tx);}; std::string t=Records(go); size_t p=t.find("textout"); printf("%s cap %d,%d,%d,%d text %d,%d,%d,%d: %s ",w,RC(cap),RC(tx),p==t.npos?"-":t.substr(p,70).substr(0,t.substr(p,70).find('\n')).c_str()); f.SetWindowText(L""); box(go); puts(""); };
 struct{DWORD st,ex;}v[]={{WS_POPUP,0},{WS_POPUP|WS_SYSMENU,0},{WS_POPUP|WS_BORDER,0},{WS_POPUP|WS_CAPTION,0},{WS_POPUP|WS_CAPTION|WS_SYSMENU,0},{WS_OVERLAPPEDWINDOW,WS_EX_DLGMODALFRAME},{WS_OVERLAPPEDWINDOW,WS_EX_TOOLWINDOW},{WS_POPUP|WS_DLGFRAME,0},{WS_POPUP|WS_THICKFRAME,0},{WS_OVERLAPPEDWINDOW,0}};
 auto&f=*new Fr; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); f.SetIcon(ic,FALSE); f.SetIcon(ic,TRUE); for(int h=8;h<40;h+=(h<30?1:4)) one("h",f,CRect(7,0,180,h),CRect(30,15,130,25)); one("h",f,CRect(7,0,180,30),CRect(5,15,130,25)); one("h",f,CRect(20,0,180,30),CRect(5,15,130,25));
 DONE }
