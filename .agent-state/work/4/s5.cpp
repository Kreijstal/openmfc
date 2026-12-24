#include "img.h"
int main(){ START for(CSize z:{CSize(10,2),CSize(2,10),CSize(5,5),CSize(3,8),CSize(16,16),CSize(1,1),CSize(7,1)})for(double k:{1.2,.8,1.1,.6,2.0,3.0,4.0,.5,.25}){ I a; a.SetImageSize(z); HBITMAP h=Mk(z.cx*2,z.cy,32,0,3,3); a.AddImage(h,TRUE); printf("%ldx%ld %g r%d",z.cx,z.cy,k,a.SmoothResize(k)); D("",a,1); }
 {I a; a.SetImageSize(CSize(10,1)); a.AddImage(Mk(10,1,32,0,3,3),TRUE); a.SmoothResize(1.2); D("",a,1); I b; b.SetImageSize(CSize(1,1)); b.AddImage(Mk(1,1,32,0,3,3),TRUE); D("",b,1); b.SmoothResize(3); D("",b,1);}
 DONE }
