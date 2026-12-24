#include "tab.h"
#include "looks.h"
TheApp app;
struct P3 : CMFCVisualManagerVS2008 { template<class F> void Each(F f) { 
#define C(m) f(#m, [&]{ m ^= 0x7f3f5f; });
 C(m_clrBarGradientDark) C(m_clrBarGradientLight) C(m_clrToolBarGradientDark) C(m_clrToolBarGradientLight) C(m_clrToolbarDisabled) C(m_clrToolBarGradientVertLight) C(m_clrToolBarGradientVertDark) C(m_clrHighlightMenuItem) C(m_clrHighlightGradientLight) C(m_clrHighlightGradientDark) C(m_clrHighlightDnGradientLight) C(m_clrHighlightDnGradientDark) C(m_clrHighlightCheckedGradientLight) C(m_clrHighlightCheckedGradientDark) C(m_clrGripper) C(m_clrCaptionBarGradientLight) C(m_clrCaptionBarGradientDark) C(m_colorActiveTabBorder) C(m_clrGripper) C(m_clrSeparator) C(m_clrPaneBorder) C(m_clrMenuBorder) C(m_clrMenuItemBorder) C(m_clrInactiveTabText) f("m_bOSColors",[&]{m_bOSColors^=1;}); f("theme",[&]{m_CurrAppTheme=(WinXpTheme)(m_CurrAppTheme^1);}); f("xptheme",[&]{m_WinXPTheme=(WinXpTheme)(m_WinXPTheme^1);});
 } void Dark(COLORREF c){m_clrBarGradientDark=c;} };
template<class F> void Img(const char*nm,F f){ CDC dc; dc.CreateCompatibleDC(0); BITMAPINFO bi={{40,120,-40,1,32}}; void*bits; HBITMAP bm=CreateDIBSection(0,&bi,0,&bits,0,0); dc.SelectObject(CBitmap::FromHandle(bm)); DWORD*p=(DWORD*)bits; for(int i=0;i<4800;++i)p[i]=0x123456; f(&dc); GdiFlush(); printf("%s\n",nm); for(int y=11;y<31;++y){ printf("  %d:",y); for(int x=19;x<97;++x) if(x==19||(p[y*120+x]&0xffffff)!=(p[y*120+x-1]&0xffffff)) printf(" %d=%06x",x,(int)p[y*120+x]&0xffffff); puts(""); } }
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(10,20,310,220)); Tabs&w=MakeTabs(&fr,5,0); w.fixed=1; w.area=CRect(17,12,217,40);
 KnownColors(); auto looks=Looks(); for(auto&k:looks){ k.m->OnUpdateSystemColors(); } auto m=(P3*)looks[3].m; Use(m); auto col=[&]{ CDC dc; dc.CreateCompatibleDC(0); CBitmap b; b.CreateBitmap(100,40,1,32,0); dc.SelectObject(&b); m->OnEraseTabsFrame(&dc,r,&w); return dc.GetPixel(40,20); };
 COLORREF c0=col(); printf("base %06x\n",(int)c0);
 m->Each([&](const char*nm,auto f){ f(); COLORREF c=col(); if(c!=c0)printf("%s -> %06x\n",nm,(int)c); f(); });
 AFX_GLOBAL_DATA& g=*GetGlobalData();
#define X(m) { auto o=g.m; g.m^=0x7f3f5f; COLORREF c=col(); if(c!=c0)printf(#m " %06x->%06x -> %06x\n",(int)o,(int)g.m,(int)c); g.m=o; }
 GCOLORS(X)
#undef X
#define X(m) { LOGBRUSH l; g.m.GetLogBrush(&l); g.m.DeleteObject(); g.m.CreateSolidBrush(l.lbColor^0x7f3f5f); COLORREF c=col(); if(c!=c0)printf(#m " -> %06x\n",(int)c); g.m.DeleteObject(); g.m.CreateSolidBrush(l.lbColor); }
 GBRUSH(X)
#undef X
 for(int bk=0;bk<2;++bk)for(int i=0;i<3;++i){ w.SetTabBkColor(i,bk?RGB(99,250,9):-1); printf("tab%d own%d %06x\n",i,bk,(int)col()); w.SetTabBkColor(i,-1);} w.SetActiveTab(2); printf("act2 %06x\n",(int)col());
 { Tabs&t=MakeTabs(&fr,0,0); t.fixed=1; t.area=w.area; auto H=[&](auto f){ CDC dc; dc.CreateCompatibleDC(0); BITMAPINFO bi={{40,120,-40,1,32}}; void*bits; HBITMAP bm=CreateDIBSection(0,&bi,0,&bits,0,0); dc.SelectObject(CBitmap::FromHandle(bm)); memset(bits,0,19200); f(&dc); GdiFlush(); unsigned h=0; for(int i=0;i<4800;++i)h=h*31+(((DWORD*)bits)[i]&0xffffff); return h; };
 m->Dark(RGB(200,210,220)); unsigned h=H([&](CDC*d){m->OnEraseTabsFrame(d,r,&t);}); for(int an=0;an<360;an+=5) for(int sw=0;sw<2;++sw) for(COLORREF c:{RGB(255,255,255),CDrawingManager::PixelAlpha(RGB(200,210,220),130)}) if(H([&](CDC*d){ COLORREF k=RGB(200,210,220); CDrawingManager(*d).FillGradient2(r,sw?c:k,sw?k:c,an); })==h) printf("angle %d swap %d %06x\n",an,sw,(int)c); }
 { AFX_GLOBAL_DATA& g=*GetGlobalData();
#define Y(m) { auto o=g.m; g.m^=0x7f3f5f; COLORREF c=col(); if(c!=c0)printf(#m " %06x->%06x -> %06x\n",(int)o,(int)g.m,(int)c); g.m=o; }
 for(int k=0;k<31;++k){ COLORREF o=GetSysColor(k), v=o^0x7f3f5f; SetSysColors(1,&k,&v); COLORREF c=col(); SetSysColors(1,&k,&o); if(c!=c0)printf("sys %d %06x -> %06x\n",k,(int)o,(int)c); }
 for(int k=0;k<31;++k){ COLORREF o=GetSysColor(k), v=o^0x7f3f5f; SetSysColors(1,&k,&v); g.UpdateSysColors(); m->OnUpdateSystemColors(); COLORREF c=col(); SetSysColors(1,&k,&o); if(c!=c0)printf("upd %d %06x -> %06x\n",k,(int)o,(int)c); } }
 CWnd inner; inner.Create(0,L"",WS_CHILD|WS_VISIBLE,CRect(30,40,280,180),&fr,99); CFrameWnd f2; f2.Create(0,L"",WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(7,9,200,120),&inner); CWnd in3; in3.Create(0,L"",WS_CHILD|WS_VISIBLE|WS_BORDER,CRect(3,4,200,120),&f2,99); w.SetParent(&inner); S("inner", m->OnEraseTabsArea(d,r,&w)); w.SetParent(&in3);  S("in3", m->OnEraseTabsArea(d,r,&w)); S("null", m->OnEraseTabsArea(d,r,0)); S("nullf", printf("%d ",m->OnEraseTabsFrame(d,r,0)));
 DONE }
