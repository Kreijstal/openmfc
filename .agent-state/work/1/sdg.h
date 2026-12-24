#pragma once
#include "sdlog.h"
struct I:CMFCToolBarImages{ static void d(const char*n,CMFCToolBarImages&i0){I&i=(I&)i0;
 printf("   %s n=%d bpp%d gray%d light%d init%d str%d ro%d tmp%d fade%d isg%d 3d%d al%d ap%d sz%dx%d or%dx%d de%dx%d well%d lt%d sh%d tr%06x tro%06x sc%.2f ids%d",n,i.m_iCount,i.m_nBitsPerPixel,i.m_nGrayImageLuminancePercentage,i.m_nLightPercentage,i.m_bInitialized,i.m_bStretch,i.m_bReadOnly,i.m_bIsTemporary,i.m_bFadeInactive,i.m_bIsGray,i.m_bMapTo3DColors,i.m_bAlwaysLight,i.m_bAutoCheckPremlt,i.m_sizeImage.cx,i.m_sizeImage.cy,i.m_sizeImageOriginal.cx,i.m_sizeImageOriginal.cy,i.m_sizeImageDest.cx,i.m_sizeImageDest.cy,!!i.m_hbmImageWell,!!i.m_hbmImageLight,!!i.m_hbmImageShadow,i.m_clrTransparent,i.m_clrTransparentOriginal,i.m_dblScale,(int)i.m_lstOrigResIds.GetCount());
 if(i.m_lstOrigResIds.GetCount())printf(" id%u",i.m_lstOrigResIds.GetHead());
 if(i.m_hbmImageWell){BITMAP b;GetObject(i.m_hbmImageWell,sizeof b,&b);printf(" bm%dx%dx%d",b.bmWidth,b.bmHeight,b.bmBitsPixel);} puts("");}
 static HBITMAP w(CMFCToolBarImages&i){return((I&)i).m_hbmImageWell;} static HBITMAP l(CMFCToolBarImages&i){return((I&)i).m_hbmImageLight;}};
struct WD:CSmartDockingStandaloneGuideWnd{ HBITMAP f(){return m_hbmpFace;} void d(CMFCToolBarImages&a,CMFCToolBarImages&b){ printf("   W face=%s fr%06x def%d hi%d vert%d\n",!m_hbmpFace?"0":m_hbmpFace==I::w(a)?"img":m_hbmpFace==I::l(a)?"light":m_hbmpFace==I::w(b)?"hot":m_hbmpFace==I::l(b)?"hotl":"?",m_clrFrame,m_bIsDefaultImage,m_bIsHighlighted,m_bIsVert); } };
struct S:CSmartDockingStandaloneGuide{ void d(){ printf(" side%d cx%d cy%d hi%d lay%d def%d",m_nSideNo,m_cx,m_cy,m_bHiLited,m_bLayered,m_bIsDefaultImage); if(m_Rgn.m_hObject){CRect r;int t=m_Rgn.GetRgnBox(r);printf(" rg%d ",t);PR("",r);DWORD n=m_Rgn.GetRegionData(0,0);printf(" n%d",n);} if(m_wndBmp.m_hWnd){CRect r;m_wndBmp.GetWindowRect(r);PR(" w",r);printf(" v%d st%08x ex%08x",m_wndBmp.IsWindowVisible(),m_wndBmp.GetStyle(),m_wndBmp.GetExStyle());BYTE a;COLORREF k;DWORD f;if(GetLayeredWindowAttributes(m_wndBmp,&k,&a,&f))printf(" lwa %06x %d %d",k,a,f);HRGN h=CreateRectRgn(0,0,0,0);printf(" wr%d",GetWindowRgn(m_wndBmp,h));DeleteObject(h);}puts("");
   I::d("img",m_Image);I::d("hot",m_ImageHot);((WD&)m_wndBmp).d(m_Image,m_ImageHot); 
   for(auto h:{I::w(m_Image),I::w(m_ImageHot)}) if(h){CDC c;c.CreateCompatibleDC(0);auto o=SelectObject(c,h);printf("   px");for(int p:{0,3,8,14})printf(" %06x",GetPixel(c,p,p+1));SelectObject(c,o);puts("");}}
  using CSmartDockingStandaloneGuide::InitImages; CWnd&W(){return m_wndBmp;} };
struct Gg:CSmartDockingGroupGuide{ using CSmartDockingGroupGuide::Create; using CSmartDockingGroupGuide::DestroyImages; void d(){((S*)this)->d(); LOGPEN a{},b{}; if(m_penFrame.m_hObject)m_penFrame.GetLogPen(&a); if(m_penHighlight.m_hObject)m_penHighlight.GetLogPen(&b); printf("   GG cen%d fr%06x pen%d:%d %d %06x hp%d:%d %d %06x off%d,%d vis%d\n",m_pCentralGroup!=0,m_clrFrame,!!m_penFrame.m_hObject,a.lopnStyle,a.lopnWidth.x,a.lopnColor,!!m_penHighlight.m_hObject,b.lopnStyle,b.lopnWidth.x,b.lopnColor,m_nOffsetX,m_nOffsetY,m_bVisible);} };
#undef DO
#define DO(x) do{printf("> %s\n",#x);Guard([&]{x;});s.d();}while(0)
typedef CSmartDockingStandaloneGuide::SDMarkerPlace P;
HBITMAP Bmp(int w,int h,COLORREF c,COLORREF c2){ CWindowDC d(0);CDC m;m.CreateCompatibleDC(&d);HBITMAP b=CreateCompatibleBitmap(d,w,h);auto o=SelectObject(m,b);m.FillSolidRect(0,0,w,h,RGB(255,0,255));m.FillSolidRect(3,3,w-6,h-6,c);m.FillSolidRect(8,8,w-16,h-16,c2);SelectObject(m,o);return b;}

// a resource-only module with bitmaps 200.. made at run time
inline HMODULE ResModule(){ wchar_t me[MAX_PATH],t[MAX_PATH]; GetModuleFileName(0,me,MAX_PATH); GetTempPath(MAX_PATH,t); wcscat(t,L"omsdres.dll"); 
 extern HBITMAP Bmp(int,int,COLORREF,COLORREF); CopyFile(me,t,FALSE); HANDLE u=BeginUpdateResource(t,TRUE);
 for(int i=0;i<16;++i){ int w=20+i,h=24+(i%3); int st=(w*3+3)&~3; std::vector<BYTE> b(sizeof(BITMAPINFOHEADER)+st*h); auto*q=(BITMAPINFOHEADER*)b.data(); *q={sizeof(*q),w,h,1,24,BI_RGB}; BYTE*p=b.data()+sizeof(*q);
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){ BYTE*c=p+y*st+x*3; COLORREF k= x+y<6?RGB(255,0,255): (x<10?RGB(0,0,160+i*4):RGB(40,90,200)); if(x>14&&y>14)k=RGB(255,255,255); c[0]=GetBValue(k);c[1]=GetGValue(k);c[2]=GetRValue(k);} 
  BOOL ok=UpdateResource(u,RT_BITMAP,MAKEINTRESOURCE(200+i),0,b.data(),(DWORD)b.size()); if(!ok)puts("upd fail"); }
 if(!EndUpdateResource(u,FALSE))puts("end fail"); HMODULE m=LoadLibraryEx(t,0,LOAD_LIBRARY_AS_DATAFILE); HBITMAP x=LoadBitmap(m,MAKEINTRESOURCE(200)); printf("res %d bmp %d\n",m!=0,x!=0); return m; }
