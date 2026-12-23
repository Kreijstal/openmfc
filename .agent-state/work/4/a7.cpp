#include "rib.h"
TheApp app;
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31), r2(14,15,70,60); char n[199]; COLORREF c,e,f;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); KnownColors();
 { auto&l=*new CMFCRibbonLinkCtrl(3,L"l",L"k"); struct RL:CMFCRibbonLinkCtrl{using CMFCRibbonLinkCtrl::m_bIsHighlighted;using CMFCRibbonLinkCtrl::m_bIsDisabled;}; for(int i=0;i<4;++i){ static_cast<RL&>(l).m_bIsHighlighted=i&1; static_cast<RL&>(l).m_bIsDisabled=i>>1; printf("link hot%d dis%d %s\n",i&1,i>>1,N(m.GetRibbonHyperlinkTextColor(&l)).c_str()); } } printf("status %s\n",N(m.GetRibbonStatusBarTextColor(0)).c_str());
 for(int i=0;i<8;++i) printf("editbk hot%d panehot%d dis%d %s\n",B(i,0),B(i,1),B(i,2),N(m.GetRibbonEditBackgroundColor(0,B(i,0),B(i,1),B(i,2))).c_str());
 for(int i=0;i<8;++i){ c=1;e=2;f=3; S(FMT("fill edit hot%d panehot%d dis%d",B(i,0),B(i,1),B(i,2)), m.OnFillRibbonEdit(d,0,r,B(i,0),B(i,1),B(i,2),c,e,f)); printf("%s %s %s\n",N(c).c_str(),N(e).c_str(),N(f).c_str()); }
 for(int i=0;i<32;++i) S(FMT("colorbox top%d bottom%d hot%d chk%d dis%d",B(i,0),B(i,1),B(i,2),B(i,3),B(i,4)), m.OnDrawRibbonColorPaletteBox(d,0,0,RGB(7,77,7),r,B(i,0),B(i,1),B(i,2),B(i,3),B(i,4))); S("colorbox -1", m.OnDrawRibbonColorPaletteBox(d,0,0,-1,r,1,1,0,0,0));
 { RBtn b; b.m_rect=r; for(int i=0;i<4;++i) S(FMT("indicator sel%d hot%d",i&1,i>>1), m.OnDrawRibbonDefaultPaneButtonIndicator(d,&b,CRect(12,20,30,28),i&1,i>>1)); S("checkframe", m.OnDrawRibbonMenuCheckFrame(d,&b,r)); }

 S("plain", d->DrawText(L"Hello",5,CRect(5,5,90,60),0)); S("plain sel", CFont*o=d->SelectObject(&GetGlobalData()->fontRegular);d->SetBkMode(1);d->DrawText(L"Hello",5,CRect(5,5,90,60),DT_SINGLELINE|DT_VCENTER);d->SelectObject(o));
 for(int i=0;i<64;++i){ RBtn b; b.m_rect=r; Flags(b,i); std::string q=F(i); auto show=[&](const char*w,DrawFn fn){ c=0x77; Show(FMT("%s %s",w,q.c_str()),fn); if(c!=0x77)printf(" ret %s\n",N(c).c_str()); };
  show("defbtn",[&](CDC*d){m.OnDrawRibbonDefaultPaneButton(d,&b);}); show("defctx",[&](CDC*d){m.OnDrawRibbonDefaultPaneButtonContext(d,&b);}); show("fill",[&](CDC*d){c=m.OnFillRibbonButton(d,&b);}); show("border",[&](CDC*d){m.OnDrawRibbonButtonBorder(d,&b);}); show("mainfill",[&](CDC*d){c=m.OnFillRibbonMainPanelButton(d,&b);}); show("mainborder",[&](CDC*d){m.OnDrawRibbonMainPanelButtonBorder(d,&b);}); show("app",[&](CDC*d){m.OnDrawRibbonApplicationButton(d,&b);});
  RIcon ic; ic.m_rect=r; Flags(ic,i); show("galbtn",[&](CDC*d){m.OnDrawRibbonGalleryButton(d,&ic);});
  RPane pn; pn.m_rect=r; Flags(pn,i); show("pane",[&](CDC*d){c=m.OnDrawRibbonStatusBarPane(d,0,&pn);});
  static RCat cat(&bar); auto&sc=static_cast<RScroll&>(cat.m_ScrollLeft); auto&sr=static_cast<RScroll&>(cat.m_ScrollRight); sr.m_rect=r; Flags(sr,i); show("scrollR",[&](CDC*d){m.OnDrawRibbonCategoryScroll(d,&sr);}); sc.m_rect=r; Flags(sc,i); show("scroll",[&](CDC*d){m.OnDrawRibbonCategoryScroll(d,&sc);});
  RCapBtn cb(SC_CLOSE); cb.m_rect=r; Flags(cb,i); show("capbtn",[&](CDC*d){m.OnDrawRibbonCaptionButton(d,&cb);});
  RPanel pa; RLaunch la; la.m_rect=r; Flags(la,i); show("launch",[&](CDC*d){m.OnDrawRibbonLaunchButton(d,&la,&pa);}); }
 for(UINT s:{SC_CLOSE,SC_MINIMIZE,SC_RESTORE,SC_MAXIMIZE,0})for(int k=0;k<2;++k){ RCapBtn cb(s,k?fr.m_hWnd:0); cb.m_rect=r; S(FMT("capbtn cmd %x mdi%d",s,k), m.OnDrawRibbonCaptionButton(d,&cb)); }
 DONE }
