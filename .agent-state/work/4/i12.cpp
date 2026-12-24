#include "img.h"
#include <cmath>
int main(){ START I::MapToSysColor(0); auto&g=afxGlobalData; g.clrBtnText=0x010203; g.clrBtnHilite=0x111213; g.clrBtnLight=0x212223; g.clrBtnDkShadow=0x313233; g.clrBtnShadow=0x414243; g.clrBtnFace=0x515253; g.clrBarFace=0x616263;g.clrBarText=0x717273;
 for(COLORREF c:{0,0x808080,0xc0c0c0,0xdfdfdf,0xffffff,0x515253,0x414243,0x535251,0x010203,0x111213,0x434241,0x01c0c0c0,0x01808080,(int)0xffc0c0c0})printf("%lx: %lx/%lx a %lx f %lx/%lx\n",c,I::MapToSysColor(c),I::MapToSysColor(c,0),I::MapToSysColorAlpha(c),I::MapFromSysColor(c),I::MapFromSysColor(c,0));
 for(int f:{0x000000,0x5080f0,0xc0c0c0}){ g.clrBtnFace=f; printf("face %x\n",f); for(int c=0;c<256;c+=(f==0x5080f0?5:16))printf("%02x:%06lx ",c,I::MapToSysColorAlpha(RGB(c,c,c))); puts(""); }
 int lim[3][2]={}; for(int r=0;r<256;r+=5)for(int a=-40;a<=40;a++)for(int b=-40;b<=40;b+=1){int q=r+a,z=r+b; if(q<0||z<0||q>255||z>255)continue; COLORREF c=RGB(r,q,z); if(I::MapToSysColorAlpha(c)!=c){lim[0][0]=__min(lim[0][0],a);lim[0][1]=__max(lim[0][1],a);lim[1][0]=__min(lim[1][0],b);lim[1][1]=__max(lim[1][1],b);lim[2][0]=__min(lim[2][0],a-b);lim[2][1]=__max(lim[2][1],a-b);}}
 printf("g-r %d..%d b-r %d..%d g-b %d..%d\n",lim[0][0],lim[0][1],lim[1][0],lim[1][1],lim[2][0],lim[2][1]);
 DONE }
