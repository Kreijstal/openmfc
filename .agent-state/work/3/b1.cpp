#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <set>
CWinApp app;
struct M:CMenuImages{ using CMenuImages::Initialize; using CMenuImages::CreateCopy; static CMFCToolBarImages*L(int i){ CMFCToolBarImages*a[]={&m_ImagesBlack,&m_ImagesGray,&m_ImagesLtGray,&m_ImagesWhite,&m_ImagesDkGray,&m_ImagesBlack2}; return a[i]; } };
struct T:CMFCToolBarImages{ using CMFCToolBarImages::m_clrTransparent; using CMFCToolBarImages::m_clrTransparentOriginal;using CMFCToolBarImages::m_sizeImageOriginal; using CMFCToolBarImages::m_lstOrigResIds; using CMFCToolBarImages::m_bMapTo3DColors; using CMFCToolBarImages::m_bAlwaysLight; using CMFCToolBarImages::m_nLightPercentage; using CMFCToolBarImages::m_bAutoCheckPremlt; using CMFCToolBarImages::m_bCreateMonoDC; using CMFCToolBarImages::m_bInitialized;};
struct Cv{ HDC d; HBITMAP b; DWORD*p; int w=120,h=120; DWORD bg; Cv(DWORD c=0x00FF00){ BITMAPINFO i{}; i.bmiHeader.biSize=40;i.bmiHeader.biWidth=w;i.bmiHeader.biHeight=-h;i.bmiHeader.biPlanes=1;i.bmiHeader.biBitCount=32; b=CreateDIBSection(0,&i,0,(void**)&p,0,0); d=CreateCompatibleDC(0); SelectObject(d,b); fill(c);} void fill(DWORD c){ GdiFlush(); bg=c; for(int i=0;i<w*h;++i)p[i]=c; } ~Cv(){DeleteDC(d);DeleteObject(b);}
 void show(const char*t){ GdiFlush(); int l=999,T=999,r=-1,B=-1; std::set<DWORD> s; for(int y=0;y<h;++y)for(int x=0;x<w;++x){ DWORD v=p[y*w+x]&0xffffff; if(v!=(bg&0xffffff)){ s.insert(v); if(x<l)l=x;if(x>r)r=x;if(y<T)T=y;if(y>B)B=y; } } printf("%s [%d %d %d %d] colors %d first %06lx last %06lx\n",t,l,T,r,B,(int)s.size(),s.empty()?0:*s.begin(),s.empty()?0:*s.rbegin()); } };
static void St(const char*n){ printf("-- %s\n",n); for(int i=0;i<6;++i){ T&t=*(T*)M::L(i); CSize s=t.GetImageSize(),o=t.GetImageSize(TRUE); BITMAP b{}; HBITMAP w=t.GetImageWell(); if(w)GetObject(w,sizeof b,&b); printf(" %d: n %d size %d %d dest %d %d orig %d %d bits %d valid %d trans %lx/%lx scale %g res %d map3d %d light %d %d premul %d mono %d init %d bmp %d %d %d\n",i,t.GetCount(),s.cx,s.cy,o.cx,o.cy,t.m_sizeImageOriginal.cx,t.m_sizeImageOriginal.cy,t.GetBitsPerPixel(),t.IsValid(),t.m_clrTransparent,t.m_clrTransparentOriginal,t.GetScale(),(int)t.m_lstOrigResIds.GetCount(),t.m_bMapTo3DColors,t.m_bAlwaysLight,t.m_nLightPercentage,t.m_bAutoCheckPremlt,t.m_bCreateMonoDC,t.m_bInitialized,b.bmWidth,b.bmHeight,b.bmBitsPixel);} }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 St("start"); printf("icons32 %d bits %d scale %g\n",GetGlobalData()->Is32BitIcons(),GetGlobalData()->m_nBitsPerPixel,GetGlobalData()->GetRibbonImageScale());
 CSize s=CMenuImages::Size(); printf("size %d %d\n",s.cx,s.cy); St("after size");
 Cv c; CDC d; d.Attach(c.d);
 for(int bi=0;bi<2;++bi){ CMenuImages::CleanUp(); if(bi)St("cleanup"); GetGlobalData()->m_bUseBuiltIn32BitIcons=bi?0:1; printf("icons32 %d init %d\n",GetGlobalData()->Is32BitIcons(),M::Initialize()); St("list");
  for(int i=-1;i<=36;++i){ char t[40]; sprintf(t,"img %d",i); c.fill(0x00ff00); CMenuImages::Draw(&d,(CMenuImages::IMAGES_IDS)i,CPoint(20,20)); c.show(t); }
  for(int st=-1;st<7;++st){ char t[40]; sprintf(t,"state %d",st); c.fill(0x00ff00); CMenuImages::Draw(&d,CMenuImages::IdMaximize,CPoint(20,20),(CMenuImages::IMAGE_STATE)st); c.show(t); }
 }
 fflush(stdout); TerminateProcess(GetCurrentProcess(),0);}
