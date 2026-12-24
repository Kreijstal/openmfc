#include "img.h"
struct S{ CDC dc; HBITMAP b; DWORD*p; int w,h; S(int w,int h,DWORD fill=0x406080):w(w),h(h){BITMAPINFO bi{};bi.bmiHeader={40,w,-h,1,32};b=CreateDIBSection(0,&bi,0,(void**)&p,0,0);dc.CreateCompatibleDC(0);SelectObject(dc,b);Fill(fill);} void Fill(DWORD f){GdiFlush();for(int i=0;i<w*h;i++)p[i]=f;} void Show(){GdiFlush();for(int y=0;y<h;y++){printf("   ");for(int x=0;x<w;x++)printf(p[y*w+x]==0x406080?"   ..   ":"%08lx",p[y*w+x]),putchar(' ');puts("");}} };
int main(){ START
 for(int d:{4,24,32}){ I a; Reset(a,d,2,4,3,d==4?1:3); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); S s(6,5); CAfxDrawState ds{}; printf("bpp%d draw w/o prepare %d\n",d,a.Draw(&s.dc,1,1,0)); s.Show(); 
  const char*n[]={"plain","hilite","disabled","indet","shadow","inactive"}; for(int f=0;f<6;f++){ s.Fill(0x406080); a.PrepareDrawImage(ds); int r=a.Draw(&s.dc,1,1,1,f==1,f==2,f==3,f==4,f==5); if(!f){D("in draw",a);printf("ds %d %d %d\n",ds.hbmMono!=0,ds.hbmMonoOld!=0,ds.hbmOldGlyphs!=0);} a.EndDrawImage(ds); printf("bpp%d %s %d\n",d,n[f],r); s.Show(); if(!f||f==4)D("after",a);}
  s.Fill(0x406080);a.PrepareDrawImage(ds,CSize(0,0),TRUE); printf("fade inactive %d\n",a.Draw(&s.dc,1,1,1,0,0,0,0,1)); a.EndDrawImage(ds); s.Show();
  s.Fill(0x406080);a.PrepareDrawImage(ds); printf("alpha 128 %d\n",a.Draw(&s.dc,1,1,1,0,0,0,0,0,128)); a.EndDrawImage(ds); s.Show();
 }
 DONE }
