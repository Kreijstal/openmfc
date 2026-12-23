#include "vmrec.h"
TheApp app;
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31), r2(14,15,70,60); char n[199]; COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); KnownColors(); AFX_GLOBAL_DATA& g=*GetGlobalData();
 for(int k=0;k<3;++k) for(int i=0;i<16;++i) S(FMT("resize %d,%d,%d,%d %x",k?14:10,12,k==1?30:40,k==2?60:31,i), m.OnDrawMenuResizeBar(d,CRect(k?14:10,12,k==1?30:40,k==2?60:31),i));
 for(int i=0;i<16;++i) S(FMT("menuscroll down%d hot%d press%d dis%d",B(i,0),B(i,1),B(i,2),B(i,3)), m.OnDrawMenuScrollButton(d,r,B(i,0),B(i,1),B(i,2),B(i,3)));
 auto&btn=*new CMFCToolBarButton(1,-1,L"x"); 
 for(int f=0;f<2;++f)for(LONG s:{0L,(LONG)TBBS_CHECKED,(LONG)TBBS_PRESSED,(LONG)TBBS_DISABLED,(LONG)TBBS_CHECKBOX,(LONG)(TBBS_CHECKED|TBBS_PRESSED),(LONG)(TBBS_CHECKED|TBBS_DISABLED),(LONG)TBBS_INDETERMINATE})for(int i=0;i<3;++i){ m.m_bEnableToolbarButtonFill=f; btn.m_nStyle=s; S(FMT("btnfill en%d style%x state%d",f,s,i), m.OnFillButtonInterior(d,&btn,r,(M::AFX_BUTTON_STATE)i)); S(FMT("btnborder en%d style%x state%d",f,s,i), m.OnDrawButtonBorder(d,&btn,r,(M::AFX_BUTTON_STATE)i)); }
 m.m_bEnableToolbarButtonFill=TRUE; btn.m_nStyle=0;
 for(int i=0;i<6;++i) S(FMT("btnsep state%d horz%d",i/2,i&1), m.OnDrawButtonSeparator(d,&btn,r,(M::AFX_BUTTON_STATE)(i/2),i&1));
 auto&mbtn=*new CMFCToolBarMenuButton(1,0,-1,L"x");
 c=5; S("hilmenu", m.OnHighlightMenuItem(d,&mbtn,r,c)); puts(N(c).c_str()); printf("hilmenutext %s\n",N(m.GetHighlightedMenuItemTextColor(&mbtn)).c_str()); mbtn.m_nStyle|=TBBS_DISABLED; printf("hilmenutext dis %s\n",N(m.GetHighlightedMenuItemTextColor(&mbtn)).c_str());
 for(int i=0;i<4;++i)printf("menuitemtext hot%d dis%d %s\n",i&1,i>>1,N(m.GetMenuItemTextColor(&mbtn,i&1,i>>1)).c_str());
 S("rarely", m.OnHighlightRarelyUsedMenuItems(d,r));
 for(int i=0;i<4;++i) S(FMT("menucheck hot%d radio%d",i&1,i>>1), m.OnDrawMenuCheck(d,&mbtn,r,i&1,i>>1));
 for(int i=0;i<4;++i) S(FMT("menuitembtn hot%d dis%d",i&1,i>>1), m.OnDrawMenuItemButton(d,&mbtn,r,i&1,i>>1));
 for(int i=0;i<3;++i) S(FMT("menuimgrect %d",i), m.OnFillMenuImageRect(d,&btn,r,(M::AFX_BUTTON_STATE)i));
 for(LONG s:{0L,(LONG)TBBS_CHECKED,(LONG)TBBS_PRESSED,(LONG)TBBS_DISABLED})for(int i=0;i<3;++i){ btn.m_nStyle=s; printf("btntext %x %d %s\n",s,i,N(m.GetToolbarButtonTextColor(&btn,(M::AFX_BUTTON_STATE)i)).c_str()); }
 auto&ob=*new CMFCOutlookBarPaneButton; for(int i=0;i<3;++i)printf("btntext outlook %d %s\n",i,N(m.GetToolbarButtonTextColor(&ob,(M::AFX_BUTTON_STATE)i)).c_str());
 for(int i=0;i<3;++i){ S(FMT("btnfill outlook %d",i), m.OnFillButtonInterior(d,&ob,r,(M::AFX_BUTTON_STATE)i)); S(FMT("btnborder outlook %d",i), m.OnDrawButtonBorder(d,&ob,r,(M::AFX_BUTTON_STATE)i)); }
 printf("tbhigh %s tbdis %s\n",N(m.GetToolbarHighlightColor()).c_str(),N(m.GetToolbarDisabledTextColor()).c_str());
 auto&cb=*new CMFCCaptionBar; cb.Create(WS_CHILD|WS_VISIBLE,&fr,88); KnownColors();
 for(int f=0;f<2;++f){ cb.SetFlatBorder(f); for(int j=0;j<2;++j){ cb.m_clrBarText=j?RGB(9,99,99):-1; cb.m_clrBarBackground=j?RGB(8,88,99):-1; cb.m_clrBarBorder=j?RGB(7,77,99):-1; printf("capbar text %s\n",N(m.GetCaptionBarTextColor(&cb)).c_str());
  S(FMT("capbar info"), m.OnDrawCaptionBarInfoArea(d,&cb,r)); for(int b=0;b<2;++b)for(int q=0;q<2;++q) S(FMT("capbar border flat%d clr%d",b,q), m.OnDrawCaptionBarBorder(d,&cb,r,q?RGB(5,55,5):-1,b));
  for(int i=0;i<32;++i){ c=1; S(FMT("capbtn fill flat%d col%d press%d hot%d dis%d arrow%d sys%d",f,j,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4)), c=m.OnFillCaptionBarButton(d,&cb,r,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4))); printf(" -> %s\n",N(c).c_str());
   S(FMT("capbtn border flat%d col%d press%d hot%d dis%d arrow%d sys%d",f,j,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4)), m.OnDrawCaptionBarButtonBorder(d,&cb,r,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4))); } } }
 for(int i=0;i<4;++i){ c=7; S(FMT("outpage fill hot%d press%d",i&1,i>>1), c=7;m.OnFillOutlookPageButton(d,r,i&1,i>>1,c)); printf(" -> %s\n",N(c).c_str()); CRect q=r; S(FMT("outpage border hot%d press%d",i&1,i>>1), q=r;m.OnDrawOutlookPageButtonBorder(d,q,i&1,i>>1)); printf(" -> %d,%d,%d,%d\n",RC(q)); }
 S("outsplit", m.OnDrawOutlookBarSplitter(d,r)); c=7; S("outcaption", m.OnFillOutlookBarCaption(d,r,c)); puts(N(c).c_str());
 for(int i=0;i<2;++i){ S(FMT("cmdlist %d",i), c=m.OnFillCommandsListBackground(d,r,i)); puts(N(c).c_str()); S(FMT("menuarrow cust %d",i), m.OnDrawMenuArrowOnCustomizeList(d,r,i)); }
 DONE }
