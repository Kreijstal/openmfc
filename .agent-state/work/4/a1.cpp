#include "img.h"
int main(){ START for(int d:{4,24,32})for(COLORREF b:{(COLORREF)0xff0000,(COLORREF)0x808080,(COLORREF)0x563412,(COLORREF)-1})for(COLORREF t:{(COLORREF)0x00ff00,(COLORREF)0x303080,(COLORREF)0x563412,(COLORREF)-1})for(COLORREF tr:{(COLORREF)-1,(COLORREF)0xffffff}){ I a; Reset(a,d,3,8,8,3,3); a.SetTransparentColor(tr); a.AdaptColors(b,t); printf("%lx %lx",b,t); D("",a);}
 DONE }
