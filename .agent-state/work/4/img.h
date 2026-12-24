#pragma once
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <vector>
struct I : CMFCToolBarImages {
  using B=CMFCToolBarImages; I(BOOL d=FALSE):B(d){}
  using B::CreateMask; using B::CreateDitherBitmap; using B::UpdateCount; using B::UpdateInternalImage; using B::CopyTemp; using B::MapBmpTo3dColors; using B::TransparentBlt;
  using B::m_iCount; using B::m_nBitsPerPixel; using B::m_nGrayImageLuminancePercentage; using B::m_nLightPercentage; using B::m_bInitialized; using B::m_bUserImagesList; using B::m_bModified; using B::m_bStretch; using B::m_bReadOnly; using B::m_bIsTemporary; using B::m_bFadeInactive; using B::m_bIsGray; using B::m_bMapTo3DColors; using B::m_bAlwaysLight; using B::m_bAutoCheckPremlt; using B::m_bCreateMonoDC; using B::m_dcMem; using B::m_sizeImage; using B::m_sizeImageOriginal; using B::m_sizeImageDest; using B::m_rectLastDraw; using B::m_rectSubImage; using B::m_hbmImageWell; using B::m_hbmImageLight; using B::m_hbmImageShadow; using B::m_strUDLPath; using B::m_bmpMem; using B::m_pBmpOriginal; using B::m_clrTransparent; using B::m_clrTransparentOriginal; using B::m_clrImageShadow; using B::m_dblScale; using B::m_lstOrigResIds; using B::m_lstOrigResInstances; using B::m_mapOrigResOffsets; using B::PreMultiplyAlpha;
  BOOL Pre(HBITMAP h){return B::PreMultiplyAlpha(h);}
};
static unsigned Hash(const void*p,size_t n,unsigned h=2166136261u){auto b=(const BYTE*)p;while(n--)h=(h^*b++)*16777619u;return h;}
static void Bmp(const char*t,HBITMAP h,bool px=false){ BITMAP b{}; if(!h){printf(" %s=null",t);return;} DIBSECTION d{}; int n=GetObject(h,sizeof d,&d); b=d.dsBm; printf(" %s=%ldx%ld bpp%d %s%s",t,b.bmWidth,b.bmHeight,b.bmBitsPixel,n==sizeof d?"dib":"ddb",n==sizeof d&&d.dsBmih.biHeight<0?"-td":""); 
  // canonical 32 bit rows
  int w=b.bmWidth,ht=b.bmHeight; std::vector<DWORD> v(w*ht); BITMAPINFO bi{}; bi.bmiHeader={40,w,-ht,1,32}; HDC dc=GetDC(0); GetDIBits(dc,h,0,ht,v.data(),&bi,0); ReleaseDC(0,dc); if(b.bmBitsPixel<32)for(auto&x:v)x&=0xffffff; printf(" #%08x",Hash(v.data(),v.size()*4)); if(px){puts("");for(int y=0;y<ht;y++){printf("   ");for(int x=0;x<w;x++)printf(b.bmBitsPixel<32?"%06lx ":"%08lx ",v[y*w+x]);puts("");}} }
static void D(const char*t,I&i,bool px=false){ printf("%s: n%d bpp%d %ldx%ld",t,i.m_iCount,i.m_nBitsPerPixel,i.m_sizeImage.cx,i.m_sizeImage.cy);
#define F(m,d,n) if(i.m!=d)printf(" " n "%d",(int)i.m);
 F(m_nGrayImageLuminancePercentage,0,"gl")F(m_nLightPercentage,130,"lp")F(m_bInitialized,1,"init")F(m_bUserImagesList,0,"user")F(m_bModified,0,"mod")F(m_bStretch,0,"stretch")F(m_bReadOnly,0,"ro")F(m_bIsTemporary,0,"tmp")F(m_bFadeInactive,0,"fade")F(m_bIsGray,0,"gray")F(m_bMapTo3DColors,1,"map")F(m_bAlwaysLight,0,"alw")F(m_bAutoCheckPremlt,0,"auto")F(m_bCreateMonoDC,1,"mono")
 if(i.m_sizeImageOriginal!=CSize(0,0))printf(" orig%ld,%ld",i.m_sizeImageOriginal.cx,i.m_sizeImageOriginal.cy); if(i.m_sizeImageDest!=CSize(0,0))printf(" dst%ld,%ld",i.m_sizeImageDest.cx,i.m_sizeImageDest.cy);
 CRect r=i.m_rectLastDraw; if(r!=CRect(0,0,0,0))printf(" last%ld,%ld,%ld,%ld",r.left,r.top,r.right,r.bottom); r=i.m_rectSubImage; if(r!=CRect(0,0,0,0))printf(" sub%ld,%ld,%ld,%ld",r.left,r.top,r.right,r.bottom);
 if(i.m_clrTransparent!=-1)printf(" tr%lx",i.m_clrTransparent); if(i.m_clrTransparentOriginal!=-1)printf(" tro%lx",i.m_clrTransparentOriginal); if(i.m_clrImageShadow!=GetSysColor(COLOR_BTNSHADOW))printf(" sh%lx",i.m_clrImageShadow); if(i.m_dblScale!=1)printf(" sc%g",i.m_dblScale);
 if(i.m_lstOrigResIds.GetCount()||i.m_lstOrigResInstances.GetCount()||i.m_mapOrigResOffsets.GetCount())printf(" ids%d inst%d map%d",(int)i.m_lstOrigResIds.GetCount(),(int)i.m_lstOrigResInstances.GetCount(),(int)i.m_mapOrigResOffsets.GetCount()); if(!i.m_strUDLPath.IsEmpty())printf(" udl"); if(i.m_dcMem.m_hDC)printf(" dc"); if(i.m_bmpMem.m_hObject)printf(" bm"); if(i.m_pBmpOriginal)printf(" pbo");
 Bmp("",i.m_hbmImageWell,px);if(i.m_hbmImageLight)Bmp("light",i.m_hbmImageLight,px);if(i.m_hbmImageShadow)Bmp("shadow",i.m_hbmImageShadow,px);puts(""); }
static HBITMAP Mk(int w,int h,int bpp,bool ddb=false,unsigned seed=1,int alpha=0){ // alpha 0: random incl 0;1: all 0;2: all ff;3 premultiplied
  struct{BITMAPINFOHEADER h;RGBQUAD q[256];}bi{}; bi.h={40,w,h,1,(WORD)bpp}; for(int k=0;k<256;k++)bi.q[k]={(BYTE)(k*37),(BYTE)(k*91),(BYTE)(k*151),0}; if(bpp==4){static const COLORREF c[16]={0,0x80,0x8000,0x8080,0x800000,0x800080,0x808000,0xc0c0c0,0x808080,0xff,0xff00,0xffff,0xff0000,0xff00ff,0xffff00,0xffffff};for(int k=0;k<16;k++)bi.q[k]={GetBValue(c[k]),GetGValue(c[k]),GetRValue(c[k]),0};} if(bpp==1){bi.q[0]={0,0,0,0};bi.q[1]={255,255,255,0};}
  void*p=0; HBITMAP b=CreateDIBSection(0,(BITMAPINFO*)&bi,0,&p,0,0); int st=((w*bpp+31)/32)*4; unsigned s=seed; static const DWORD pal[]={0xc0c0c0,0xff00ff,0x808080,0xffffff,0,0x112233,0x0000ff,0xc0dcc0};
  for(int y=0;y<h;y++){BYTE*r=(BYTE*)p+y*st; if(bpp==32)for(int x=0;x<w;x++){s=s*1103515245+12345; DWORD c=((s>>16)&7)==0?pal[(s>>20)&7]:(s>>8)&0xffffff; DWORD a=alpha==1?0:alpha==2?255:(s>>13)&0xff; if(alpha==0&&(a&3)==0)a=0; if(alpha==3){DWORD q=0;for(int k=0;k<24;k+=8)q|=(((c>>k)&255)*a/255)<<k;c=q;} ((DWORD*)r)[x]=c|a<<24;} else if(bpp==24)for(int x=0;x<w;x++){s=s*1103515245+12345; DWORD c=((s>>16)&1)?pal[(s>>20)&7]:(s>>8)&0xffffff; memcpy(r+3*x,&c,3);} else for(int x=0;x<st;x++){s=s*1103515245+12345;r[x]=s>>16;} }
  if(!ddb)return b; HDC dc=GetDC(0); HDC a=CreateCompatibleDC(dc),d=CreateCompatibleDC(dc); HBITMAP n=bpp==1?CreateBitmap(w,h,1,1,0):CreateCompatibleBitmap(dc,w,h); auto o1=SelectObject(a,b),o2=SelectObject(d,n); BitBlt(d,0,0,w,h,a,0,0,SRCCOPY); SelectObject(a,o1);SelectObject(d,o2);DeleteDC(a);DeleteDC(d);ReleaseDC(0,dc);DeleteObject(b);return n; }
static BOOL Reset(I&i,int bpp,int n=3,int w=4,int h=3,unsigned seed=1,int alpha=0){ i.Clear(); i.SetImageSize(CSize(w,h)); HBITMAP b=Mk(w*n,h,bpp,false,seed,alpha); int r=i.AddImage(b,TRUE); DeleteObject(b); return r; }
struct S{ CDC dc; HBITMAP b; DWORD*p; int w,h; S(int w,int h,DWORD fill=0x406080):w(w),h(h){BITMAPINFO bi{};bi.bmiHeader={40,w,-h,1,32};b=CreateDIBSection(0,&bi,0,(void**)&p,0,0);dc.CreateCompatibleDC(0);SelectObject(dc,b);Fill(fill);} void Fill(DWORD f=0x406080){GdiFlush();for(int i=0;i<w*h;i++)p[i]=f;} void Show(int x0=0,int y0=0){GdiFlush();for(int y=y0;y<h;y++){printf("   ");for(int x=x0;x<w;x++)if(p[y*w+x]==0x406080)printf("..");else printf(p[y*w+x]>>24?"%08lx":"%06lx",p[y*w+x]),putchar(' ');puts("");}} unsigned H(){GdiFlush();return Hash(p,w*h*4);} };
#ifndef APPBASE
#define APPBASE CWinApp
#endif
#ifndef APPBODY
#define APPBODY
#endif
struct App:APPBASE{APPBODY} theApp;
#define START setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
#define DONE TerminateProcess(GetCurrentProcess(),0);
