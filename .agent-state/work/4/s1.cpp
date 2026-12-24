#include "img.h"
int main(){ START 
 for(int d:{1,4,8,24,32})for(double k:{2.0,1.5,.5,1.0,.75,0.0,-1.0}){ I a; Reset(a,d,2,4,3,3,3); a.SetTransparentColor(0xffffff); printf("s%d %g r%d",d,k,a.SmoothResize(k)); D("",a,d==24&&k==2||d==32&&k==2||d==32&&k==.5); if(k==2){printf("  again %d",a.SmoothResize(.5)); D("",a); a.SmoothResize(1.5);D("",a);} }
 {I a; a.SetImageSize(CSize(2,2)); HBITMAP h=Mk(2,2,32,0,3,1); BITMAP b; GetObject(h,sizeof b,&b); DWORD v[]={0xff000000,0xffffffff,0xffffffff,0xff000000}; memcpy(b.bmBits,v,16); a.AddImage(h,TRUE); a.SmoothResize(3); D("chk",a,1);}
 {I a; a.SetImageSize(CSize(16,16)); HBITMAP h=Mk(32,16,32,0,3,3); a.AddImage(h,TRUE); for(double s:{1.25,1.6,.4}){I b; a.CopyTo(b); b.SmoothResize(s); D("16",b);}}
 for(int d:{4,24,32})for(COLORREF b:{(COLORREF)0xff0000,(COLORREF)0x808080,(COLORREF)0x563412})for(COLORREF t:{(COLORREF)0x00ff00,(COLORREF)0x303080}){ I a; Reset(a,d,2,4,2,3,3); a.SetTransparentColor(0xffffff); if(b==0xff0000)D("src",a,1); a.AdaptColors(b,t); printf("adapt %d %lx %lx",d,b,t); D("",a,1);}
 DONE }
