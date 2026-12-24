#include "img.h"
static void Mkk(I&a,int d){ a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(8,3,d,0,3); a.AddImage(h,TRUE); DeleteObject(h); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); }
int main(){ START 
 {S s(6,4); I::FillDitheredRect(&s.dc,CRect(1,1,5,3)); s.Show(); LOGBRUSH lb; afxGlobalData.brLight.GetLogBrush(&lb); printf("brLight %lx; bpp %d\n",lb.lbColor,afxGlobalData.m_nBitsPerPixel); afxGlobalData.brLight.DeleteObject(); afxGlobalData.brLight.CreateSolidBrush(0xff); I::FillDitheredRect(&s.dc,CRect(1,1,5,3)); s.Show();  afxGlobalData.m_nBitsPerPixel=8; I::FillDitheredRect(&s.dc,CRect(1,1,5,3)); s.Show(); I::FillDitheredRect(&s.dc,CRect(5,3,1,1)); s.Show();  afxGlobalData.m_nBitsPerPixel=32;}
 {S s(6,4); I a; CAfxDrawState ds; Mkk(a,24); a.PrepareDrawImage(ds); a.Draw(&s.dc,0,0,1,1); a.EndDrawImage(ds); puts("draw red?");s.Show();}
 printf("trans32 %d\n",I::Is32BitTransparencySupported()); printf("rtl %d",I::IsRTL()); I::EnableRTL(5); printf(" %d",I::IsRTL()); I::EnableRTL(0); printf(" %d\n",I::IsRTL());
 COLORREF t[]={0,0x80,0x8000,0x8080,0x800000,0x800080,0x808000,0xc0c0c0,0x808080,0xff,0xff00,0xffff,0xff0000,0xff00ff,0xffff00,0xffffff,0x123456,0xdfdfdf,0xf5f5f5,0xa6a6a6,0x646464,0x01c0c0c0,0xffffffff,0xe3e3e3,0xa0a0a0,0x696969,0xf0f0f0,0xb4b4b4};
 for(auto c:t)printf("%lx: sys %lx/%lx alpha %lx from %lx/%lx\n",c,I::MapToSysColor(c),I::MapToSysColor(c,0),I::MapToSysColorAlpha(c),I::MapFromSysColor(c),I::MapFromSysColor(c,0)); for(int i:{15,16,20,18,21,22,17,8,5})printf("sys%d %lx ",i,GetSysColor(i)); puts(""); printf("g %lx %lx %lx %lx %lx\n",afxGlobalData.clrBtnFace,afxGlobalData.clrBtnShadow,afxGlobalData.clrBtnHilite,afxGlobalData.clrBtnDkShadow,afxGlobalData.clrBtnLight);
 // change global data
 afxGlobalData.clrBtnFace=0x112233; afxGlobalData.clrBtnShadow=0x445566;  printf("from global? %lx %lx\n",I::MapToSysColor(0xc0c0c0),I::MapToSysColor(0x808080,0));
 DONE }
