#include "img.h"
int main(){ START for(COLORREF b:{0xff0000,0x563412})for(COLORREF t:{(COLORREF)-1,(COLORREF)0xff00}){ I a; a.SetImageSize(CSize(8,2)); a.AddImage(Mk(8,2,32,0,3,3),TRUE); a.AdaptColors(b,t); D("",a,1);}  DONE }
