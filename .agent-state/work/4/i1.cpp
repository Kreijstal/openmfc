#include "img.h"
int main(){ START
 { I a; D("ctor",a); I b(TRUE); printf("%d %d %d\n",b.m_bInitialized,b.m_iCount,b.m_nBitsPerPixel); b.Initialize(); D("init",b); a.CommonInit(TRUE); D("common",a);}
 for(int bpp:{1,4,8,24,32}) for(int ddb=0;ddb<2;ddb++) for(int set=0;set<2;set++){ printf("-- bpp%d ddb%d set%d\n",bpp,ddb,set); I a; a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(12,3,bpp,ddb,7); printf("ret %d\n",a.AddImage(h,set)); D("a",a); printf("ret %d\n",a.AddImage(h,set)); D("b",a); for(int b2:{24,32,4}){HBITMAP g=Mk(8,3,b2,0,9); printf("add%d ret %d\n",b2,a.AddImage(g,set)); D("c",a);DeleteObject(g);} DeleteObject(h);}
 puts("odd sizes"); for(CSize s:{CSize(4,9),CSize(4,3),CSize(3,3),CSize(5,3),CSize(7,3),CSize(4,2),CSize(4,4),CSize(8,9),CSize(12,1)}) for(int bpp:{24,32}){ I a; a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(s.cx,s.cy,bpp); printf("%ldx%ld ret %d\n",s.cx,s.cy,a.AddImage(h,TRUE)); D("  1",a); HBITMAP g=Mk(8,3,bpp,0,5); printf(" ret %d\n",a.AddImage(g,TRUE)); D("  2",a); printf(" ret %d\n",a.AddImage(h,TRUE)); D("  3",a);}
 {I a; printf("null %d\n",a.AddImage((HBITMAP)0,TRUE)); D("null",a);}
 {I a; HBITMAP h=Mk(32,15,24); printf("%d\n",a.AddImage(h)); D("default",a);  a.SetImageSize(CSize(8,15),TRUE); D("sz",a); a.SetImageSize(CSize(0,0),TRUE); D("sz0",a); a.SetImageSize(CSize(5,5),TRUE);D("sz5",a);a.SetImageSize(CSize(64,64),TRUE);D("sz64",a); a.SetImageSize(CSize(8,15)); a.SetSingleImage(); D("single",a); a.Clear(); D("clear",a); a.SetSingleImage(); D("single",a);}
 DONE }
