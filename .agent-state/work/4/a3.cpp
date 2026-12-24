#include "img.h"
static DWORD One(DWORD px,COLORREF b,COLORREF t){ I a; a.SetImageSize(CSize(1,1)); BITMAPINFO bi{}; bi.bmiHeader={40,1,1,1,24}; BYTE*p; HBITMAP h=CreateDIBSection(0,&bi,0,(void**)&p,0,0); memcpy(p,&px,3); a.AddImage(h,TRUE); a.AdaptColors(b,t); BITMAP m; GetObject(a.m_hbmImageWell,sizeof m,&m); DWORD r=0; memcpy(&r,m.bmBits,3); return r; }
int main(){ START for(int base:{0x80,0x40,0xc0}){ printf("base %x:",base); for(int t=0;t<256;t+=8)printf(" %x>%lx",t,One(0x808080,RGB(base,base,base),RGB(t,t,t))&255); puts(""); } 
 puts("sat"); for(int k=0;k<=0x80;k+=8)printf(" %x>%06lx",k,One(0x0000ff,0xff0000,RGB(0x80-k,0x80-k,k+0x7f))); puts("");for(int k=0;k<=0x80;k+=8)printf(" %x>%06lx",k,One(0xc08040,RGB(0x80-k,0x80-k,k+0x7f),0x8080ff)); puts(""); DONE }
