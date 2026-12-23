#include "tab.h"
TheApp app;
int main(){ START; static M m; Watch(&m); char n[199]; const CRect r(20,12,95,30);
 auto&fr=*new Fr; fr.Create(0,L"f",WS_POPUP|WS_VISIBLE,CRect(0,0,300,200)); 
 CImageList&il=*new CImageList; il.Create(16,16,ILC_COLOR32,2,1); il.Add(LoadIcon(0,IDI_APPLICATION)); il.Add(LoadIcon(0,IDI_WARNING));
 Tabs* t[8][2]; for(int s=0;s<8;++s)for(int l=0;l<2;++l){ Tabs&w=*(t[s][l]=&MakeTabs(&fr,s,l)); w.fixed=1; w.area=CRect(17,l?0:12,217,l?30:40); } KnownColors();
 for(int s:{0,1,4,5,6})for(int l=0;l<2;++l){ Tabs&w=*t[s][l]; auto all=[&](const char*what,bool ct=true){ for(int a=0;a<2;++a){ S(FMT("%s s%d l%d act%d",what,s,l,a), m.OnDrawTab(d,r,1,a,&w)); if(ct)S(FMT("ct %s s%d l%d act%d",what,s,l,a), m.OnDrawTabContent(d,r,1,a,&w,RGB(4,4,99))); } };
  w.SetTabBkColor(1,RGB(99,250,9)); all("bk",false); w.SetTabTextColor(1,RGB(88,20,9)); all("text"); w.SetTabTextColor(1,-1); w.SetTabBkColor(1,-1);
  w.SetActiveTabColor(RGB(9,8,250)); w.SetActiveTabTextColor(RGB(250,8,9)); all("acol"); w.SetActiveTabColor(-1); w.SetActiveTabTextColor(-1);
  w.m_iHighlighted=1; all("hot"); w.m_iHighlighted=-1; w.m_iPressed=1; all("pressed"); w.m_iPressed=-1;
  w.m_bIsDlgControl=1; all("dlg"); S(FMT("area dlg s%d l%d",s,l), m.OnEraseTabsArea(d,r,&w)); w.m_bIsDlgControl=0; w.m_bIsMDITab=1; all("mdi"); w.m_bIsMDITab=0;
  w.closebtn=1; w.m_rectCloseButton=CRect(70,14,84,28); for(int i=0;i<4;++i){ w.m_bTabCloseButtonHighlighted=i&1; w.m_bTabCloseButtonPressed=i>>1; all(i==0?"close":i==1?"close hot":i==2?"close push":"close both"); } w.closebtn=0;
  w.m_bLabelNoPrefix=1; S(FMT("noprefix s%d l%d",s,l), m.OnDrawTabContent(d,r,0,0,&w,-1)); w.m_bLabelNoPrefix=0;
  { static HIMAGELIST h=ImageList_Create(16,16,ILC_COLOR32,2,1); if(!ImageList_GetImageCount(h)){ ImageList_AddIcon(h,LoadIcon(0,IDI_APPLICATION)); ImageList_AddIcon(h,LoadIcon(0,IDI_WARNING)); } w.SetImageList(h); } w.SetTabIcon(1,1); all("icon"); w.SetTabIconOnly(1); all("icononly"); w.SetTabIconOnly(1,FALSE); w.SetTabIcon(1,-1); w.SetTabHicon(1,CopyIcon(LoadIcon(0,IDI_ERROR))); all("hicon"); w.SetTabHicon(1,0);
  m.m_bAlwaysFillTab=1; all("always",false); m.m_bAlwaysFillTab=0; m.m_b3DTabWideBorder=0; all("narrow",false); m.m_b3DTabWideBorder=1; }
 DONE }
