#include "img.h"
int main(){ START for(COLORREF b:{(COLORREF)0xff0000,(COLORREF)0x808080}){ I a; a.SetImageSize(CSize(8,4)); a.AddImage(Mk(8,4,24,0,3),TRUE); a.AdaptColors(b,0x563412); D("",a,1);} double h,s,l; for(COLORREF c:{0xff0000,0x563412,0x0000ff,0x808080}){CDrawingManager::RGBtoHSL(c,&h,&s,&l);printf("%lx %.17g %.17g %.17g\n",c,h,s,l);}
 DONE }
