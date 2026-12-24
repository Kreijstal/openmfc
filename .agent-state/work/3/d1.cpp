#include "o3.h"
CWinApp theApp;
struct D3:M3{ // logs overridables called by the painters
 bool log=true;
 void OnFillHighlightedArea(CDC*d,CRect r,CBrush*b,CMFCToolBarButton*p)override{ if(log)printf("  >OnFillHighlightedArea (%d,%d,%d,%d) %s btn %d\n",r.left,r.top,r.right,r.bottom,b?N(BC(b->m_hObject)).c_str():"null",p!=0); bool s=log; log=false; M3::OnFillHighlightedArea(d,r,b,p); log=s; }
};
#define GO(txt,call) do{ printf("%s\n",txt); Guard([&]{ Meta d; m.call; d.Done(); }); }while(0)
int main(){ Start(); D3 m; m.Mark(); Setup(m); CRect r(10,10,40,30), v(10,10,30,50), z(0,0,0,0); if(const char*e=getenv("RC")){ sscanf(e,"%d,%d,%d,%d",&r.left,&r.top,&r.right,&r.bottom); v=CRect(r.left,r.top,r.left+r.Height(),r.top+r.Width()); } AFX_GLOBAL_DATA&g=*GetGlobalData(); printf("handles %d\n",m.m_hThemeWindow!=0); char b[200]; COLORREF c;
 auto T=[&](const char*f,int a=0,int e=0,int h=0,int k=0){ sprintf(b,"%s %d %d %d %d",f,a,e,h,k); return b; };
 CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,300,200,0,0); CMFCToolBar bar; bar.Create(&w); m.log=false; GO("FillHighlighted hl",OnFillHighlightedArea(&d,r,&m.m_brHighlight,0)); GO("dn",OnFillHighlightedArea(&d,r,&m.m_brHighlightDn,0)); GO("checked",OnFillHighlightedArea(&d,r,&m.m_brHighlightChecked,0)); GO("menulight",OnFillHighlightedArea(&d,r,&m.m_brMenuLight,0)); GO("barface",OnFillHighlightedArea(&d,r,&g.brBarFace,0)); GO("null",OnFillHighlightedArea(&d,r,0,0)); m.log=true;
 for(int a=0;a<2;++a){ GO(T("Gripper",a),OnDrawBarGripper(&d,r,a,0)); GO(T("Gripper v",a),OnDrawBarGripper(&d,v,a,0)); }
 for(int a=0;a<2;++a){ GO(T("Separator",a),OnDrawSeparator(&d,&bar,r,a)); }
 GO("FillBar null",OnFillBarBackground(&d,0,r,z)); GO("FillBar null clip",OnFillBarBackground(&d,0,r,v));
 for(int a=0;a<8;++a) GO(T("ComboBorder dis drop hot",a&1,(a>>1)&1,a>>2),OnDrawComboBorder(&d,r,a&1,(a>>1)&1,a>>2,0));
 for(int a=0;a<8;++a) GO(T("ComboDrop dis drop hot",a&1,(a>>1)&1,a>>2),OnDrawComboDropButton(&d,r,a&1,(a>>1)&1,a>>2,0));
 for(int a=0;a<4;++a){ c=0x777; GO(T("OutlookPage hot pressed",a&1,a>>1),OnFillOutlookPageButton(&d,r,a&1,a>>1,c)); printf(" text %s\n",N(c).c_str()); }
 for(int a=0;a<4;++a){ CRect q=r; GO(T("OutlookPageBorder hot pressed",a&1,a>>1),OnDrawOutlookPageButtonBorder(&d,q,a&1,a>>1)); printf(" rect %d %d %d %d\n",q.left,q.top,q.right,q.bottom); }
 GO("OutlookSplitter",OnDrawOutlookBarSplitter(&d,r)); c=0x777; GO("OutlookCaption",OnFillOutlookBarCaption(&d,r,c)); printf(" text %s\n",N(c).c_str());
 CMFCToolBarButton tb; for(int s=0;s<3;++s){ GO(T("BtnInterior",s),OnFillButtonInterior(&d,&tb,r,(M3::AFX_BUTTON_STATE)s)); GO(T("BtnBorder",s),OnDrawButtonBorder(&d,&tb,r,(M3::AFX_BUTTON_STATE)s)); }
 GO("QuickCustomize",OnHighlightQuickCustomizeMenuButton(&d,0,r)); 
 for(int a=0;a<2;++a){ GO(T("CommandsList",a),OnFillCommandsListBackground(&d,r,a)); Guard([&]{ Can k; printf(" ret %s\n",N(m.OnFillCommandsListBackground(&k,r,a)).c_str()); }); }
 for(int s=0;s<3;++s) for(int a=0;a<8;++a) GO(T("Customize state horz cust more",s,a&1,(a>>1)&1,a>>2),DrawCustomizeButton(&d,r,a&1,(M3::AFX_BUTTON_STATE)s,(a>>1)&1,a>>2));
 Guard([&]{ Can k; printf("ShowAllHeight %d %d\n",m.GetShowAllMenuItemsHeight(&k,CSize(20,18)),m.GetShowAllMenuItemsHeight(&k,CSize(20,40))); }); for(int s=0;s<3;++s) GO(T("ShowAll",s),OnDrawShowAllMenuItems(&d,r,(M3::AFX_BUTTON_STATE)s));
 CMFCCaptionBar cb; for(int a=0;a<2;++a){ GO(T("CaptionBarBorder flat",a),OnDrawCaptionBarBorder(&d,&cb,r,0x123456,a)); GO(T("CaptionBarBorder flat none",a),OnDrawCaptionBarBorder(&d,&cb,r,(COLORREF)-1,a)); }
 for(int a=0;a<2;++a) GO(T("TearOff",a),OnDrawTearOffCaption(&d,r,a)); GO("MenuBorder",OnDrawMenuBorder(&d,0,r)); GO("Rarely",OnHighlightRarelyUsedMenuItems(&d,r)); GO("TasksBack",OnFillTasksPaneBackground(&d,r));
 for(int a=0;a<4;++a){ GO(T("GroupInterior",a&1),OnFillTasksGroupInterior(&d,r,a&1)); GO(T("GroupBorder spec notitle",a&1,a>>1),OnDrawTasksGroupAreaBorder(&d,r,a&1,a>>1)); }
 for(int a=0;a<2;++a) GO(T("ScrollButtons",a),OnDrawScrollButtons(&d,r,3,a,a));
 for(UINT s:{0u,(UINT)SBPS_NOBORDERS,(UINT)SBPS_POPOUT,(UINT)SBPS_STRETCH}) for(int x=0;x<2;++x){ B3::SetStatusBarOfficeXPLook(x); GO(T("StatusPane style xplook",s,x),OnDrawStatusBarPaneBorder(&d,0,r,5,s)); } B3::SetStatusBarOfficeXPLook(1);
 GO("SizeBox",OnDrawStatusBarSizeBox(&d,0,r)); GO("StatusProgress",OnDrawStatusBarProgress(&d,0,r,10,4,1,2,3,0)); GO("StatusProgress dest",OnDrawStatusBarProgress(&d,0,r,10,4,1,(COLORREF)-1,3,0)); GO("Header",OnFillHeaderCtrlBackground(0,&d,r));
 for(int a=0;a<2;++a){ printf("PaneCaption %d\n",a); Guard([&]{ Meta d; c=m.OnDrawPaneCaption(&d,0,a,r,r); d.Done(); }); printf(" ret %s\n",N(c).c_str()); }
 GO("PopupBack",OnFillPopupWindowBackground(&d,r)); if(0)puts(""); GO("PopupBorder",OnDrawPopupWindowBorder(&d,r)); Guard([&]{ Meta d; c=m.OnDrawPopupWindowCaption(&d,r,0); d.Done(); }); puts("PopupCaption"); printf(" ret %s\n",N(c).c_str());
 for(int s=0;s<3;++s){ c=0x777; int q; Guard([&]{ Meta d; q=m.OnDrawBrowseButton(&d,r,0,(M3::AFX_BUTTON_STATE)s,c); puts(T("Browse",s)); d.Done(); }); printf(" ret %d text %s\n",q,N(c).c_str()); }
 GO("QATSep",OnDrawRibbonQuickAccessToolBarSeparator(&d,0,r));
 printf("Group %s %s\n",N(m.GetToolbarDisabledColor()).c_str(),N(m.GetHighlightMenuItemColor()).c_str());
 { COLORREF p,q; m.GetSmartDockingBaseGuideColors(p,q); printf("guide %s %s tone %s base %s\n",N(p).c_str(),N(q).c_str(),N(m.GetSmartDockingHighlightToneColor()).c_str(),N(m.GetBaseThemeColor()).c_str()); }
 Quit(); }
