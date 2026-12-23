#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31), r2(14,15,70,60); char n[199]; COLORREF c,e,f;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); KnownColors();
#define RET(x) puts(N(x).c_str())
 S("tabsframe", c=m.OnDrawRibbonTabsFrame(d,&bar,r)); RET(c); S("category", m.OnDrawRibbonCategory(d,0,r));
 S("caption", m.OnDrawRibbonCaption(d,&bar,r2,r));
 S("panelcaption", m.OnDrawRibbonPanelCaption(d,0,r)); S("group", c=m.OnDrawRibbonButtonsGroup(d,0,r)); RET(c);
 { auto&g=*new CMFCRibbonButtonsGroup; S("group2", c=m.OnDrawRibbonButtonsGroup(d,&g,r)); RET(c); }
 for(int i=0;i<8;++i) S(FMT("image dis%d press%d hot%d",B(i,0),B(i,1),B(i,2)), m.OnDrawDefaultRibbonImage(d,r,B(i,0),B(i,1),B(i,2)));
 S("image big", m.OnDrawDefaultRibbonImage(d,CRect(5,6,37,38),0,0,0));
 S("mainframe", m.OnDrawRibbonMainPanelFrame(d,0,r)); S("menuframe", m.OnFillRibbonMenuFrame(d,0,r)); S("recent", m.OnDrawRibbonRecentFilesFrame(d,0,r)); S("label", m.OnDrawRibbonLabel(d,0,r)); S("galborder", m.OnDrawRibbonGalleryBorder(d,0,r));
 for(int i=-2;i<16;++i) printf("catcolor %d %s\n",i,N(m.RibbonCategoryColorToRGB((AFX_RibbonCategoryColor)i)).c_str());
 for(int i=0;i<8;++i){ c=1;e=2; m.GetRibbonSliderColors(0,B(i,0),B(i,1),B(i,2),c,e); printf("slidercolors hot%d press%d dis%d %s %s\n",B(i,0),B(i,1),B(i,2),N(c).c_str(),N(e).c_str()); }
 for(int i=0;i<16;++i) S(FMT("zoom out%d hot%d press%d dis%d",B(i,0),B(i,1),B(i,2),B(i,3)), m.OnDrawRibbonSliderZoomButton(d,0,r,B(i,0),B(i,1),B(i,2),B(i,3)));
 S("channel", m.OnDrawRibbonSliderChannel(d,0,r)); for(int i=0;i<8;++i) S(FMT("thumb hot%d press%d dis%d",B(i,0),B(i,1),B(i,2)), m.OnDrawRibbonSliderThumb(d,0,r,B(i,0),B(i,1),B(i,2)));
 for(int i=0;i<2;++i) S(FMT("progress inf%d",i), m.OnDrawRibbonProgressBar(d,0,r2,CRect(16,17,40,58),i)); S("progress empty", m.OnDrawRibbonProgressBar(d,0,r2,CRect(0,0,0,0),0));
 S("qatpopup", m.OnFillRibbonQuickAccessToolBarPopup(d,0,r)); S("qatsep", m.OnDrawRibbonQuickAccessToolBarSeparator(d,0,r));
 S("keytip", m.OnDrawRibbonKeyTip(d,0,r,L"&Q")); { RBtn b; for(int i=0;i<64;i+=4){ Flags(b,i); S(FMT("keytip %s",F(i).c_str()), m.OnDrawRibbonKeyTip(d,&b,r,L"q")); } }
 { auto&k=*new CMFCRibbonCheckBox(4,L"c"); for(int i=0;i<4;++i) S(FMT("cbonlist sel%d hot%d",i&1,i>>1), m.OnDrawRibbonCheckBoxOnList(d,&k,r,i&1,i>>1)); }
 printf("link %s status %s\n",N(m.GetRibbonHyperlinkTextColor(0)).c_str(),N(m.GetRibbonStatusBarTextColor(0)).c_str());
 for(int i=0;i<8;++i) printf("editbk hot%d panehot%d dis%d %s\n",B(i,0),B(i,1),B(i,2),N(m.GetRibbonEditBackgroundColor(0,B(i,0),B(i,1),B(i,2))).c_str());
 for(int i=0;i<8;++i){ c=1;e=2;f=3; S(FMT("fill edit hot%d panehot%d dis%d",B(i,0),B(i,1),B(i,2)), m.OnFillRibbonEdit(d,0,r,B(i,0),B(i,1),B(i,2),c,e,f)); printf("%s %s %s\n",N(c).c_str(),N(e).c_str(),N(f).c_str()); }
 for(int i=0;i<32;++i) S(FMT("colorbox top%d bottom%d hot%d chk%d dis%d",B(i,0),B(i,1),B(i,2),B(i,3),B(i,4)), m.OnDrawRibbonColorPaletteBox(d,0,0,RGB(7,77,7),r,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4))); S("colorbox -1", m.OnDrawRibbonColorPaletteBox(d,0,0,-1,r,1,1,0,0,0));
 { RBtn b; b.m_rect=r; for(int i=0;i<4;++i) S(FMT("indicator sel%d hot%d",i&1,i>>1), m.OnDrawRibbonDefaultPaneButtonIndicator(d,&b,CRect(12,20,30,28),i&1,i>>1)); S("checkframe", m.OnDrawRibbonMenuCheckFrame(d,&b,r)); }
 S("appbutton", m.OnDrawRibbonApplicationButton(d,0));
 DONE }
