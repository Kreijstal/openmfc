#include "img.h"
#include "res.h"
int main(){ START I::MapToSysColor(0); 
 Res r; int id=100; for(int d:{1,4,8,24,32}){ r.Add(RT_BITMAP,MAKEINTRESOURCEW(id),Dib(Mk(12,3,d,0,3))); r.Add(RT_BITMAP,MAKEINTRESOURCEW(id+1),Dib(Mk(8,3,d,0,4,2))); id+=10; }
 r.Add(RT_BITMAP,L"NAMED",Dib(Mk(8,3,24,0,9))); r.Add(L"PNG",MAKEINTRESOURCEW(200),Png(Mk(8,3,24,0,9))); r.Add(L"PNG",MAKEINTRESOURCEW(201),Png(Mk(8,3,32,0,9,2)));r.Add(L"PNG",MAKEINTRESOURCEW(202),Png(Mk(8,3,32,0,9,0)));r.Add(RT_BITMAP,MAKEINTRESOURCEW(203),Dib(Mk(4,3,24,0,9)));r.Add(L"PNG",MAKEINTRESOURCEW(203),Png(Mk(8,3,24,0,9)));r.Add(RT_BITMAP,MAKEINTRESOURCEW(204),Dib(Mk(32,16,24,0,9)));r.Add(RT_BITMAP,MAKEINTRESOURCEW(205),Dib(Mk(4,9,24,0,9)));
 HMODULE m=r.Load(); printf("mod %d\n",m!=0);
 for(int i:{100,110,120,130,140,141,200,201,202,203,204,205,999}) for(int map:{1,0}){ I a; a.SetImageSize(CSize(4,3)); a.SetMapTo3DColors(map); printf("%d map%d r%d",i,map,a.Load(i,m)); D("",a); }
 { I a; a.SetImageSize(CSize(4,3)); printf("named %d",a.LoadStr(_T("NAMED"),m)); D("",a); printf("0 %d",a.Load((UINT)0,m)); D("",a); printf("null %d",a.LoadStr(0,m)); D("",a);}
 { I a; a.SetImageSize(CSize(4,3)); for(int i:{130,131,140,130,110,999,200}){ printf("add %d r%d off%d",i,a.Load(i,m,TRUE),a.GetResourceOffset(i)); D("",a);} printf("noadd %d",a.Load(131,m)); D("",a); printf("off %d %d\n",a.GetResourceOffset(130),a.GetResourceOffset(131)); printf("named add %d",a.LoadStr(_T("NAMED"),m,TRUE)); D("",a); a.m_bUserImagesList=1; printf("user %d",a.Load(130,m,TRUE)); D("",a); a.m_bIsTemporary=1; printf("tmp %d",a.Load(130,m)); D("",a); }
 { I a; printf("default size %d",a.Load(204,m)); D("",a); I b; b.SetImageSize(CSize(4,3)); b.SetPreMultiplyAutoCheck(); printf("auto %d",b.Load(141,m)); D("",b);  }
 I::EnableRTL(); for(int i:{130,140,200,202}){ I a; a.SetImageSize(CSize(4,3)); printf("rtl %d %d",i,a.Load(i,m)); D("",a); a.Load(131,m,TRUE); D("+",a); a.OnSysColorChange(); D("sys",a);} I::EnableRTL(0);
 for(int i:{110,130,140,200}){ I a; a.SetImageSize(CSize(4,3)); a.SetTransparentColor(0xc0c0c0); a.Load(i,m); D("sys?",a); afxGlobalData.clrBtnFace=0x112233; a.OnSysColorChange(); D("face",a); a.GrayImages(50); D("gray",a); a.OnSysColorChange(); D("gray sys",a); a.Load(131,m,TRUE); a.OnSysColorChange(); D("+",a); afxGlobalData.clrBtnFace=0xf5f5f5; a.SmoothResize(2); D("x2",a); a.OnSysColorChange(); D("x2 sys",a); a.Load(131,m,TRUE); D("x2 +",a);}
 { I a; a.SetImageSize(CSize(4,3)); a.Load(130,m,TRUE); HBITMAP h=Mk(4,3,24); a.AddImage(h); D("u",a); a.OnSysColorChange(); D("sys",a); a.Clear(); D("clr",a);} 
 DONE }
