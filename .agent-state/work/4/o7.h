#pragma once
#include "rib.h"
#include "looks.h"
#include <dwmapi.h>
#pragma comment(lib,"dwmapi")
static HRESULT __stdcall NoDwm(BOOL*p){ *p=FALSE; return S_OK; }
#define NODWM LoadLibraryA("dwmapi.dll"); Patch(GetModuleHandleA("dwmapi.dll"),"DwmIsCompositionEnabled",(void*)NoDwm);
struct R7 : CMFCControlRenderer { using CMFCControlRenderer::m_Bitmap; using CMFCControlRenderer::m_Params; };
#define REND(X) X(m_SysBtnBack[0]) X(m_SysBtnBack[1]) X(m_ctrlMainBorder) X(m_ctrlMDIChildBorder) X(m_ctrlMainBorderCaption)
#define IMGS(X) X(m_SysBtnClose[0]) X(m_SysBtnClose[1]) X(m_SysBtnRestore[0]) X(m_SysBtnRestore[1]) X(m_SysBtnMaximize[0]) X(m_SysBtnMaximize[1]) X(m_SysBtnMinimize[0]) X(m_SysBtnMinimize[1])
#define COLS(X) X(m_clrAppCaptionActiveStart) X(m_clrAppCaptionActiveFinish) X(m_clrAppCaptionInactiveStart) X(m_clrAppCaptionInactiveFinish) X(m_clrAppCaptionActiveText) X(m_clrAppCaptionInactiveText) X(m_clrAppCaptionActiveTitleText) X(m_clrAppCaptionInactiveTitleText)
struct O7 : CMFCVisualManagerOffice2007 { using T=CMFCVisualManagerOffice2007; using T::IsWindowActive; using T::m_ActivateFlag; using T::DrawNcBtn; using T::DrawNcText; using T::DrawNcCaption; using T::m_AppCaptionFont; using T::m_szNcBtnSize; using T::m_bNcTextCenter; using T::m_bLoaded; using T::GetSystemBorders;
 using T::m_SysBtnBack; using T::m_ctrlMainBorder; using T::m_ctrlMDIChildBorder; using T::m_ctrlMainBorderCaption; using T::m_SysBtnClose; using T::m_SysBtnRestore; using T::m_SysBtnMaximize; using T::m_SysBtnMinimize; 
 void ShowParts(){
#define X(p) { auto&r=(R7&)p; BITMAP b={}; GetObject(r.m_Bitmap.GetImageWell(),sizeof b,&b); auto&i=r.m_Params; printf("%s valid %d count %d imgs %d bmp %dx%dx%d size %d,%d rect %d,%d,%d,%d corners %d,%d,%d,%d sides %d,%d,%d,%d inter %d,%d,%d,%d transp %x\n",#p,p.IsValid(),r.m_Bitmap.GetCount(),p.GetImageCount(),(int)b.bmWidth,(int)b.bmHeight,b.bmBitsPixel,(int)r.m_Bitmap.GetImageSize().cx,(int)r.m_Bitmap.GetImageSize().cy,RC(i.m_rectImage),RC(i.m_rectCorners),RC(i.m_rectSides),RC(i.m_rectInter),(int)i.m_clrTransparent); }
 REND(X)
#undef X
#define X(p) { BITMAP b={}; GetObject(p.GetImageWell(),sizeof b,&b); printf("%s count %d bmp %dx%dx%d size %d,%d transp %x\n",#p,p.GetCount(),(int)b.bmWidth,(int)b.bmHeight,b.bmBitsPixel,(int)p.GetImageSize().cx,(int)p.GetImageSize().cy,(int)p.GetTransparentColor()); }
 IMGS(X)
#undef X
#define X(p) printf("%s %06x\n",#p,(int)p);
 COLS(X)
#undef X
 printf("ncbtn %d,%d %d,%d center %d loaded %d\n",(int)m_szNcBtnSize[0].cx,(int)m_szNcBtnSize[0].cy,(int)m_szNcBtnSize[1].cx,(int)m_szNcBtnSize[1].cy,m_bNcTextCenter,m_bLoaded); LOGFONT l; m_AppCaptionFont.GetLogFont(&l); printf("font %d %d %S\n",(int)l.lfHeight,(int)l.lfWeight,l.lfFaceName); NONCLIENTMETRICS nm={sizeof nm}; SystemParametersInfo(SPI_GETNONCLIENTMETRICS,sizeof nm,&nm,0); printf("system caption %d %d %S\n",(int)nm.lfCaptionFont.lfHeight,(int)nm.lfCaptionFont.lfWeight,nm.lfCaptionFont.lfFaceName);
 for(int k=0;k<2;++k){ CSize z=GetSystemBorders(k); printf("borders%d %d,%d\n",k,(int)z.cx,(int)z.cy); }
 } };
// A style of plain colours: every picture tells its part, its number and the area.
inline std::vector<std::string>& PartNames(){ static std::vector<std::string> v; return v; }
inline HBITMAP Strip(int part,CSize s,int cells,bool across,CRect c){ int w=across?s.cx*cells:s.cx,h=across?s.cy:s.cy*cells; BITMAPINFO bi={{40,w,-h,1,32}}; DWORD*p; HBITMAP b=CreateDIBSection(0,&bi,0,(void**)&p,0,0); for(int y=0;y<h;++y)for(int x=0;x<w;++x){ int lx=x%s.cx,ly=y%s.cy,cell=across?x/s.cx:y/s.cy; int zx=lx<c.left?0:lx>=s.cx-c.right?2:1,zy=ly<c.top?0:ly>=s.cy-c.bottom?2:1; p[y*w+x]=0xff000000|((part+1)*8+cell)<<16|(zx*40+9)<<8|(zy*40+7); } return b; }
inline std::string PartName(DWORD c){ int r=(c>>16)&255,g=(c>>8)&255,b=c&255; char t[80]; if(r>=8&&(g%40)==9&&(b%40)==7&&(r>>3)-1<(int)PartNames().size()){ sprintf(t,"%s#%d%c%c",PartNames()[(r>>3)-1].c_str(),r&7,"LCR"[g/40],"TMB"[b/40]); return t; } sprintf(t,"%06x",(int)c&0xffffff); return t; }
struct F7 : O7 { void Fake(){ int part=0; auto rend=[&](CMFCControlRenderer&c,const char*n,CSize s,CRect cor,CRect sides,CRect inter,int cells,bool across){ auto&r=(R7&)c; r.CleanUp(); PartNames().push_back(n); r.m_Params.m_rectImage=CRect(CPoint(0,0),s); r.m_Params.m_rectCorners=cor; r.m_Params.m_rectSides=sides; r.m_Params.m_rectInter=inter; r.m_Params.m_clrTransparent=0xff000000; r.m_Bitmap.SetImageSize(across?s:s); r.m_Bitmap.SetTransparentColor((COLORREF)-1); r.m_Bitmap.AddImage(Strip(part++,s,cells,across,cor),TRUE); };
 auto img=[&](CMFCToolBarImages&i,const char*n,CSize s){ PartNames().push_back(n); i.Clear(); i.SetImageSize(s); i.SetTransparentColor((COLORREF)-1); i.AddImage(Strip(part++,s,5,GetModuleHandleA("openmfc.dll")!=0,CRect(1,1,1,1)),TRUE); };
 for(int k=0;k<2;++k) rend(m_SysBtnBack[k],k?"back1":"back0",CSize(17,16),CRect(2,2,2,2),CRect(2,2,2,2),CRect(2,2,15,14),2,true);
 rend(m_ctrlMainBorder,"border",CSize(35,23),CRect(17,0,17,22),CRect(17,0,17,17),CRect(17,0,18,1),2,true); rend(m_ctrlMDIChildBorder,"mdiborder",CSize(35,23),CRect(17,0,17,22),CRect(17,0,17,17),CRect(17,0,18,1),2,true); rend(m_ctrlMainBorderCaption,"caption",CSize(35,31),CRect(5,9,5,3),CRect(5,9,5,3),CRect(5,9,30,28),2,true);
 for(int k=0;k<2;++k){ CSize s=k?CSize(13,12):CSize(17,16); img(m_SysBtnClose[k],k?"close1":"close0",s); img(m_SysBtnRestore[k],k?"restore1":"restore0",s); img(m_SysBtnMaximize[k],k?"max1":"max0",s); img(m_SysBtnMinimize[k],k?"min1":"min0",s); }
 int i=0;
#define X(p) p=RGB(3+i*9,200-i*5,4); { char t[20]; sprintf(t,"%06x",(int)(GetRValue(p)<<16|GetGValue(p)<<8|GetBValue(p))); ColorNames()[t]=#p+2; } ++i;
 COLS(X)
#undef X
 m_szNcBtnSize[0]=CSize(23,23); m_szNcBtnSize[1]=CSize(16,16); m_bNcTextCenter=1; m_bLoaded=1; if(!m_AppCaptionFont.m_hObject){ NONCLIENTMETRICS nm={sizeof nm}; SystemParametersInfo(SPI_GETNONCLIENTMETRICS,sizeof nm,&nm,0); m_AppCaptionFont.CreateFontIndirect(&nm.lfCaptionFont); } }
 static std::map<std::string,std::string>& ColorNames(){ static std::map<std::string,std::string> m; return m; } };
template<class G> void Map(CRect r,G get){ std::string last; int from=0; auto flush=[&](int y){ if(!last.empty()){ if(from+1==y)printf("  %d:%s\n",from,last.c_str()); else printf("  %d-%d:%s\n",from,y-1,last.c_str()); } }; for(int y=r.top;y<=r.bottom;++y){ std::string s; if(y<r.bottom){ std::string p; int n=0; for(int x=r.left;x<r.right;++x){ std::string q=PartName(get(x,y)); auto&cn=F7::ColorNames(); if(cn.count(q))q=cn[q]; if(q!=p){ char t[120]; sprintf(t," %d=%s",x,q.c_str()); s+=t; p=q; if(++n>40){ s+=" ..."; break; } } } } if(s!=last||y==r.bottom){ flush(y); last=s; from=y; } } }
template<class F> void Pic(const char*name,CRect r,F f){ printf("%s\n",name); Canvas c(r.right+3,r.bottom+3); for(int i=0;i<c.cx*c.cy;++i)c.bits[i]=0x111111; f(&c.dc); GdiFlush(); Map(CRect(0,0,c.cx,c.cy),[&](int x,int y){return c.bits[y*c.cx+x]&0xffffff;}); }
