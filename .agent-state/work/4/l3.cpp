#include "img.h"
#include "res.h"
static HBITMAP Mm(int d){ static DWORD pal[]={0,0x808080,0xc0c0c0,0xffffff,0x123456,0xdfdfdf,0xff0000,0x40c080}; struct{BITMAPINFOHEADER h;RGBQUAD q[256];}bi{}; bi.h={40,8,1,1,(WORD)d}; memcpy(bi.q,pal,32); void*p; HBITMAP h=CreateDIBSection(0,(BITMAPINFO*)&bi,0,&p,0,0); for(int x=0;x<8;x++) if(d==4)((BYTE*)p)[x/2]|=x<<(x&1?0:4); else if(d==8)((BYTE*)p)[x]=x; else if(d==24)memcpy((BYTE*)p+x*3,pal+x,3); else ((DWORD*)p)[x]=pal[x]|(x==6?0x80000000:0xff000000); return h; }
static void G(int f){ srand(1); for(int k=0;k<1;k++); }
int main(){ START I::MapToSysColor(0); auto&g=afxGlobalData; g.clrBtnText=0x010203; g.clrBtnHilite=0x111213; g.clrBtnShadow=0x414243; g.clrBtnFace=0x515253; g.clrBarFace=0x616263;
 Res r; for(int d:{4,8,24,32})r.Add(RT_BITMAP,MAKEINTRESOURCEW(d),Dib(Mm(d))); HMODULE m=r.Load(); for(int d:{4,8,24,32}){ I a; a.SetImageSize(CSize(4,1)); a.Load(d,m); D("load",a,1); }
 for(int d:{4,24,32})for(COLORREF tr:{(COLORREF)-1,(COLORREF)0xc0c0c0})for(int l:{0,50,100,150,-20}){ I a; a.SetImageSize(CSize(4,1)); a.AddImage(Mm(d),TRUE); a.SetTransparentColor(tr); printf("gray %d tr%lx l%d r%d",d,tr,l,a.GrayImages(l)); D("",a,1); }
 for(int d:{4,24,32})for(COLORREF tr:{(COLORREF)-1,(COLORREF)0xc0c0c0})for(COLORREF arg:{(COLORREF)-1,(COLORREF)0}){ I a; a.SetImageSize(CSize(4,1)); a.AddImage(Mm(d),TRUE); a.SetTransparentColor(tr); printf("conv %d tr%lx arg%lx r%d",d,tr,arg,a.ConvertTo32Bits(arg)); D("",a,1); }
 {I a; printf("empty conv %d gray %d\n",a.ConvertTo32Bits(),a.GrayImages(5)); D("",a); a.SetImageSize(CSize(4,1)); a.AddImage(Mm(24),TRUE); a.m_bIsTemporary=1; printf("tmp conv %d gray %d\n",a.ConvertTo32Bits(),a.GrayImages(5)); D("",a);  a.m_bIsTemporary=0;printf("twice %d ",a.GrayImages(120)); D("",a); printf("%d",a.GrayImages(120)); D("",a);}
 DONE }
