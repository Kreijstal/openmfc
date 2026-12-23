#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[299];
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); KnownColors();
 CWnd&w=*new CWnd; w.Create(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(105,105,160,130),&fr,95); fr.UpdateWindow(); w.UpdateWindow();
 for(DWORD ex:{0ul,(DWORD)WS_EX_CLIENTEDGE,(DWORD)WS_EX_STATICEDGE,(DWORD)WS_EX_DLGMODALFRAME}) for(int bd=0;bd<2;++bd){ w.ModifyStyle(WS_BORDER,bd?WS_BORDER:0); w.ModifyStyleEx(WS_EX_CLIENTEDGE|WS_EX_STATICEDGE|WS_EX_DLGMODALFRAME,ex,SWP_FRAMECHANGED); HDC s=GetWindowDC(w); RECT z; GetWindowRect(w,&z); auto show=[&]{ for(int i=0;i<4;++i)printf(" %s",N(GetPixel(s,10,i)).c_str()); printf(" |"); for(int i=0;i<4;++i)printf(" %s",N(GetPixel(s,i,10)).c_str()); printf(" |"); for(int i=1;i<5;++i)printf(" %s",N(GetPixel(s,10,z.bottom-z.top-i)).c_str());printf(" |");for(int i=1;i<5;++i)printf(" %s",N(GetPixel(s,z.right-z.left-i,10)).c_str()); puts(" []"); };
  printf("before %x %d:",ex,bd); show(); CallLog().clear(); m.OnDrawControlBorder(&w); printf("after %x %s:",ex,CallLog().c_str()); show(); ::ReleaseDC(w,s); }
 // menu shadow, manager state, redraw
 for(int rtl=0;rtl<2;++rtl)for(int k=0;k<2;++k){ CBitmap a,b; CClientDC sc(0); m.m_clrMenuShadowBase=k?RGB(200,10,20):-1; S(FMT("shadow rtl%d base%d",rtl,k), m.OnDrawMenuShadow(d,CRect(0,0,60,40),CRect(0,0,0,0),6,100,50,0,0,rtl)); S(FMT("shadow excl rtl%d base%d",rtl,k), m.OnDrawMenuShadow(d,CRect(0,0,60,40),CRect(20,0,40,0),6,100,50,0,0,rtl)); S(FMT("shadow deep rtl%d base%d",rtl,k), m.OnDrawMenuShadow(d,CRect(10,5,50,30),CRect(10,5,30,20),4,20,90,0,0,rtl)); }
 DONE }
