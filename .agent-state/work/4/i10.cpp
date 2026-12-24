#include "img.h"
static void T(I&a,const char*t,int f,CSize sz=CSize(0,0),int al=255){ CAfxDrawState ds; S s(10,7); a.PrepareDrawImage(ds,sz); int r=a.Draw(&s.dc,1,1,1,f&1,f&2,f&4,0,0,al); if(!f)printf("last %d,%d,%d,%d ",a.GetLastImageRect()); a.EndDrawImage(ds); printf("%s f%d r%d\n",t,f,r); s.Show(1,1); }
static void Mkk(I&a,int d){ a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(8,3,d,0,3); a.AddImage(h,TRUE); DeleteObject(h); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); }
int main(){ START 
 for(int d:{4,24,32}){ I a; Mkk(a,d); printf("## %d\n",d); T(a,"base",0); if(d==4){T(a,"base",7);T(a,"base",3);T(a,"base",6);} if(d==24)T(a,"base",7); a.m_rectSubImage=CRect(1,1,3,3); T(a,"sub",0); if(d<32)T(a,"sub",1); T(a,"sub",2); if(d<32)T(a,"sub",5); if(d==32)T(a,"sub st",0,CSize(6,6)); a.m_rectSubImage.SetRectEmpty(); if(d<32){T(a,"st",0,CSize(8,6));T(a,"st",2,CSize(8,6)); a.SetTransparentColor(-1);T(a,"st-1",2,CSize(8,6)); a.SetTransparentColor(0xc0c0c0); I::m_bIsDrawOnGlass=1; T(a,"glass",0);T(a,"glass99",0,CSize(0,0),99);T(a,"glass",2); I::m_bIsDrawOnGlass=0;}
  }
 DONE }
