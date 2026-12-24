#include "tab.h"
#include "looks.h"
TheApp app;
struct P3 : CMFCVisualManagerOffice2003 { void Colors() { m_clrBarGradientDark=RGB(10,20,30); m_clrBarGradientLight=RGB(200,210,220); Names()[RGB(1,2,3)]="m_brFace"; m_brFace.DeleteObject(); m_brFace.CreateSolidBrush(RGB(1,2,3)); m_brTearOffCaption.DeleteObject(); m_brTearOffCaption.CreateSolidBrush(RGB(1,2,4)); Names()[RGB(1,2,4)]="m_brTearOffCaption"; m_brTabBack.DeleteObject(); m_brTabBack.CreateSolidBrush(RGB(1,2,5)); Names()[RGB(1,2,5)]="m_brTabBack";
 #define Q(x,k) m_##x.DeleteObject(); m_##x.CreateSolidBrush(RGB(1,3,k)); Names()[RGB(1,3,k)]=#x;
 Q(brMenuLight,1) Q(brBarBkgnd,2) Q(brGripperHorz,3) Q(brFloatToolBarBorder,4) Q(brHighlight,5) Q(brHighlightDn,6) Q(brHighlightChecked,7) Q(brMenuRarelyUsed,9) } };
struct V25 : CMFCVisualManagerVS2005 { void Colors() { Q(brMenuButtonDroppedDown,20) Q(brMenuItemCheckedHighlight,21) } };
int main(){ START; char n[199]; const CRect r(20,12,95,30); auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(10,20,310,220)); Tabs&w=MakeTabs(&fr,5,0); w.fixed=1; w.area=CRect(17,12,217,40);
 KnownColors(); auto looks=Looks(); for(auto&k:looks){ k.m->OnUpdateSystemColors(); if(k.n[0]!='x')((P3*)k.m)->Colors(); if(k.n[0]=='v')((V25*)k.m)->Colors(); Watch(k.m); }
 auto m=looks[3].m; Use(m); auto all=[&](const char*what){ S(FMT("%s area",what), m->OnEraseTabsArea(d,r,&w)); S(FMT("%s frame",what), m->OnEraseTabsFrame(d,r,&w)); CBrush b; b.CreateSolidBrush(RGB(3,33,3)); S(FMT("%s resize",what), m->OnDrawTabResizeBar(d,&w,0,r,&b,0)); };
 printf("screen %d %d\n",GetSystemMetrics(0),GetSystemMetrics(1));
 all("plain"); w.MoveWindow(15,25,100,90); all("moved"); w.MoveWindow(0,0,240,120); fr.MoveWindow(50,60,400,300); all("frmoved"); app.m_pMainWnd=&fr; all("main"); auto&f2=*new Fr; f2.Create(0,L"f",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(5,7,500,400)); app.m_pMainWnd=&f2; all("main2"); f2.ShowWindow(SW_MINIMIZE); all("main2min"); fr.SetParent(&f2); f2.ShowWindow(SW_RESTORE); all("child"); 
 S("area high", m->OnEraseTabsArea(d,CRect(20,50,95,200),&w)); S("area high0", m->OnEraseTabsArea(d,CRect(-20,-50,95,-20),&w)); w.m_bIsDlgControl=1; all("dlg"); w.m_bIsDlgControl=0; { CMenu mn; mn.CreateMenu(); mn.AppendMenu(0,1,L"x"); f2.SetMenu(&mn); all("menu"); mn.Detach(); }
 app.m_pMainWnd=0;
 for(auto&k:looks){ Use(k.m); if(k.n[0]=='x')continue; for(int s:{0,4,5,6,1}){ Tabs&t=MakeTabs(&fr,s,0); t.fixed=1; t.area=w.area; for(int h=0;h<2;++h){ t.m_iHighlighted=h?1:-1; t.m_iPressed=h?1:-1; CBrush b; b.CreateSolidBrush(RGB(3,33,3)); for(int a=0;a<2;++a)S(FMT("%s hotfill s%d h%d a%d",k.n,s,h,a), k.m->OnFillTab(d,r,&b,1,a,&t)); } } }
 { Use(looks[1].m); Tabs&t=MakeTabs(&fr,0,0); auto img=[&](const char*nm,auto f){ CDC dc; dc.CreateCompatibleDC(0); BITMAPINFO bi={{40,120,-40,1,32}}; void*bits; HBITMAP bm=CreateDIBSection(0,&bi,0,&bits,0,0); dc.SelectObject(CBitmap::FromHandle(bm)); for(int i=0;i<120*40;++i)((DWORD*)bits)[i]=(i*2654435u)&0xffffff; for(int i=0;i<12;++i)((DWORD*)bits)[12*120+20+i]=i*0x141414; auto old=std::vector<DWORD>((DWORD*)bits,(DWORD*)bits+4800); f(&dc); GdiFlush(); printf("%s:",nm); for(int i=0;i<12;++i)printf(" %06x>%06x",(int)old[12*120+20+i],(int)((DWORD*)bits)[12*120+20+i]&0xffffff); unsigned h=0; for(int i=0;i<4800;++i)h=h*31+(((DWORD*)bits)[i]&0xffffff); printf(" %08x\n",h); };
  img("frame",[&](CDC*d){looks[1].m->OnEraseTabsFrame(d,r,&t);}); img("hl",[&](CDC*d){CDrawingManager(*d).HighlightRect(r);}); 
  for(int p:{100,101,102,103,104,105,106,107,108,110,115,120}) img(FMT("hl%d",p),[&](CDC*d){CDrawingManager(*d).HighlightRect(r,p);}); 
 }
 DONE }
