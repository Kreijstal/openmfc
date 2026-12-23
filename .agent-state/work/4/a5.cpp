#include "vmrec.h"
TheApp app;
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31), r2(14,15,70,60); char n[199]; COLORREF c;
 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); KnownColors(); AFX_GLOBAL_DATA& g=*GetGlobalData();
 S("mdi", printf("ret %d ",m.OnEraseMDIClientArea(d,r)));
 for(int i=0;i<2;++i) S(FMT("miniborder %d",i), m.OnDrawMiniFrameBorder(d,0,r2,CRect(i+3,i+1,2,1)));
 for(int i=0;i<2;++i) S(FMT("floatborder %d",i), m.OnDrawFloatingToolbarBorder(d,0,r2,CRect(i+3,i+1,2,1)));
 S("header fill", m.OnFillHeaderCtrlBackground(0,d,r));
 for(int i=0;i<4;++i){ CRect q=r; S(FMT("header border press%d hot%d",i&1,i>>1), q=r;m.OnDrawHeaderCtrlBorder(0,d,q,i&1,i>>1)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); }
 for(int i=0;i<2;++i){ CRect q=r; S(FMT("header arrow up%d",i), q=r;m.OnDrawHeaderCtrlSortArrow(0,d,q,i)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); }
 for(int i=0;i<4;++i) S(FMT("dosort up%d dlg%d",i&1,i>>1), m.DoDrawHeaderSortArrow(d,r,i&1,i>>1));
 S("dosort small", m.DoDrawHeaderSortArrow(d,CRect(5,5,12,9),1,1)); S("dosort big", m.DoDrawHeaderSortArrow(d,r2,0,1));
 for(int i=0;i<4;++i){ S(FMT("propsheet hot%d sel%d",i&1,i>>1), c=m.OnDrawPropertySheetListItem(d,0,r,i&1,i>>1)); puts(N(c).c_str()); }
 S("tasksback", m.OnFillTasksPaneBackground(d,r)); for(int i=0;i<4;++i){ S(FMT("tasks interior %d",i), m.OnFillTasksGroupInterior(d,r,i&1)); S(FMT("tasks border special%d notitle%d",i&1,i>>1), m.OnDrawTasksGroupAreaBorder(d,r,i&1,i>>1)); }
 for(int i=0;i<32;++i) S(FMT("scrollbtn border%d image%d hot%d",i&3,B(i,2)?CMenuImages::IdArrowUp:CMenuImages::IdArrowDown,B(i,3)), m.OnDrawScrollButtons(d,r,i&3,B(i,2)?CMenuImages::IdArrowUp:CMenuImages::IdArrowDown,B(i,3)));
 S("toolbox", m.OnDrawToolBoxFrame(d,r)); for(int i=0;i<2;++i) S(FMT("divider autohide%d",i), m.OnDrawPaneDivider(d,0,r,i));
 for(int i=0;i<4;++i) S(FMT("expbox open%d big%d",i&1,i>>1), m.OnDrawExpandingBox(d,i>>1?r2:CRect(5,6,14,15),i&1,RGB(4,44,4)));
 S("split border", m.OnDrawSplitterBorder(d,0,r)); { CRect q=r; S("split box", q=r;m.OnDrawSplitterBox(d,0,q)); printf("%d,%d,%d,%d\n",RC(q)); } S("split fill", m.OnFillSplitterBackground(d,0,r));
 for(int i=0;i<8;++i) S(FMT("checkbox hot%d chk%d en%d",B(i,0),B(i,1),B(i,2)), m.OnDrawCheckBox(d,r,B(i,0),B(i,1),B(i,2)));
 for(int i=0;i<32;++i) S(FMT("checkboxex state%d hot%d press%d en%d",i&3,B(i,2),B(i,3),B(i,4)), m.OnDrawCheckBoxEx(d,r,i&3,B(i,2),B(i,3),B(i,4)));
 for(DWORD a:{(DWORD)CBRS_ALIGN_TOP,(DWORD)CBRS_ALIGN_LEFT,(DWORD)CBRS_ALIGN_BOTTOM,(DWORD)CBRS_ALIGN_RIGHT}){ struct H:CMFCAutoHideButton{}; auto&h=*new H; auto&dp=*new CDockablePane; auto&tb=*new CMFCAutoHideBar; h.Create(&tb,&dp,a); 
  S(FMT("autohide fill %x",a), m.OnFillAutoHideButtonBackground(d,r,&h)); S(FMT("autohide border %x",a), m.OnDrawAutoHideButtonBorder(d,r,CRect(2,3,1,4),&h)); printf("autohide text %s\n",N(m.GetAutoHideButtonTextColor(&h)).c_str()); }
 S("autohide border null", m.OnDrawAutoHideButtonBorder(d,r,CRect(2,3,1,4),0)); S("autohide border zero", m.OnDrawAutoHideButtonBorder(d,r,CRect(0,3,0,0),0));
 for(int i=0;i<3;++i){ c=3; S(FMT("browse %d",i), c=3;printf("ret %d ",m.OnDrawBrowseButton(d,r,0,(M::AFX_BUTTON_STATE)i,c))); puts(N(c).c_str()); }
 for(int o=0;o<2;++o)for(int i=0;i<32;++i) S(FMT("spin %x horz%d",i,o), m.OnDrawSpinButtons(d,r,i,o,0));
 { COLORREF a=1,b=2; m.GetSmartDockingBaseGuideColors(a,b); printf("smart %s %s %s\n",N(a).c_str(),N(b).c_str(),N(m.GetSmartDockingHighlightToneColor()).c_str()); }
 S("popup back", m.OnFillPopupWindowBackground(d,r)); S("popup border", m.OnDrawPopupWindowBorder(d,r)); S("popup caption", c=m.OnDrawPopupWindowCaption(d,r,0)); puts(N(c).c_str());
 S("popup erase", m.OnErasePopupWindowButton(d,r,0));
 for(int i=0;i<8;++i){ struct P:CMFCDesktopAlertWndButton{ void Set(int i){ m_bHighlighted=i&1; m_bPushed=i>>1&1; m_bIsCloseButton=i>>2&1; } }; auto&b=*new P; b.Set(i); S(FMT("popup btn hot%d push%d close%d",B(i,0),B(i,1),B(i,2)), m.OnDrawPopupWindowButtonBorder(d,r,&b)); S(FMT("popup erase hot%d push%d close%d",B(i,0),B(i,1),B(i,2)), m.OnErasePopupWindowButton(d,r,&b)); }
 for(int i=0;i<4;++i){ CSize z=m.GetNcBtnSize(i); printf("ncbtn %d,%d\n",(int)z.cx,(int)z.cy);} printf("sys %d %d %d %d\n",GetSystemMetrics(SM_CXSIZE),GetSystemMetrics(SM_CYSIZE),GetSystemMetrics(SM_CXSMSIZE),GetSystemMetrics(SM_CYSMSIZE));
 printf("setrgn %d ncact %d ncpaint %d\n",m.OnSetWindowRegion(&fr,CSize(20,20)),m.OnNcActivate(&fr,1),m.OnNcPaint(&fr,CObList(),CRect(0,0,9,9)));
 for(int i=0;i<3;++i) printf("showall %d\n",m.GetShowAllMenuItemsHeight(0,CSize(i*5,i*7))); for(int i=0;i<3;++i) S(FMT("showall %d",i), m.OnDrawShowAllMenuItems(d,r,(M::AFX_BUTTON_STATE)i));
 { CMFCToolTipInfo ti; ti.m_bBoldLabel=77; for(UINT t:{0u,1u,(UINT)AFX_TOOLTIP_TYPE_RIBBON,(UINT)-1}) printf("tipinfo %d %d\n",m.GetToolTipInfo(ti,t),ti.m_bBoldLabel); COLORREF a=1,b=2; S("tip fill", m.OnFillToolTip(d,0,r,a,b)); printf("%s %s\n",N(a).c_str(),N(b).c_str()); }
 g.fontRegular.DeleteObject(); for(int i=0;i<2;++i) S("glass", printf("ret %d ",m.DrawTextOnGlass(d,L"Hello",r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE,i*8,i?RGB(5,5,5):-1)));
 DONE }
