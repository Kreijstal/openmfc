#include "vmrec.h"
TheApp app;
typedef CMFCVisualManager V;
#define PB
int main(){ START; static M m; Watch(&m); const CRect r(10,12,40,31); const CRect r2(14,15,70,60);
 char n[99]; AFX_GLOBAL_DATA& g=*GetGlobalData();

 auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&tb=*new CMFCToolBar; tb.Create(&fr); auto&sb=*new CMFCStatusBar; sb.Create(&fr); auto&mb=*new CMFCMenuBar; mb.Create(&fr); auto&dp=*new CDockablePane; dp.Create(L"p",&fr,CRect(0,0,50,50),TRUE,77,WS_CHILD); auto&pm=*new CMFCPopupMenuBar; pm.Create(&fr); auto&tb2=*new CMFCToolBar; tb2.Create(&fr,WS_CHILD|CBRS_BORDER_ANY); auto&tb3=*new CMFCToolBar; tb3.Create(&fr,WS_CHILD|CBRS_BORDER_TOP|CBRS_BORDER_LEFT|CBRS_BORDER_3D); auto&tb4=*new CMFCToolBar; tb4.Create(&fr,WS_CHILD|CBRS_BORDER_BOTTOM|CBRS_BORDER_RIGHT);auto&tb5=*new CMFCToolBar; tb5.Create(&fr,WS_CHILD|CBRS_BORDER_ANY|CBRS_TOP);auto&tb6=*new CMFCToolBar; tb6.Create(&fr,WS_CHILD|CBRS_BORDER_ANY|CBRS_LEFT);
 KnownColors();
 struct {const char*n; CBasePane*p;} bars[]={{"toolbar",&tb},{"statusbar",&sb},{"menubar",&mb},{"pane",&dp},{"popup",&pm},{"b any",&tb2},{"b3d tl",&tb3},{"br",&tb4},{"any top",&tb5},{"any left",&tb6}};
#ifdef PB
 for(DWORD x:{0x0u,0x40000000u}) for(int a=0;a<0x10000;a+=0x1000)for(int i=0;i<64;++i){ DWORD st=a|(i&15)*0x100|(i&16?CBRS_BORDER_3D:0)|(i&32?CBRS_FLOATING:0); tb.SetPaneStyle(st); CRect q=r; S(FMT("paneborder %x",tb.GetPaneStyle()), q=r;m.OnDrawPaneBorder(d,&tb,q)); if(q!=r)printf("%d,%d,%d,%d\n",RC(q)); if(x)break; }
#endif
 S("menuborder", m.OnDrawMenuBorder(d,0,r));
 S("gripper h", m.OnDrawBarGripper(d,r,TRUE,&tb)); S("gripper v", m.OnDrawBarGripper(d,r,FALSE,&tb));
 S("sep h", m.OnDrawSeparator(d,&tb,r,TRUE)); S("sep v", m.OnDrawSeparator(d,&tb,r,FALSE));
 COLORREF c=0; S("menulabel", c=m.OnDrawMenuLabel(d,r)); puts(N(c).c_str());
 for(int i=0;i<2;++i){ sprintf(n,"panecaption %d",i); S(n, c=m.OnDrawPaneCaption(d,&dp,i,r2,r)); puts(N(c).c_str()); }
 for(int i=0;i<2;++i){ m.m_bActiveCaptions=FALSE; sprintf(n,"panecaption noactive %d",i); S(n, c=m.OnDrawPaneCaption(d,&dp,i,r2,r)); puts(N(c).c_str()); m.m_bActiveCaptions=TRUE; }
 const UINT sc[]={SC_CLOSE,SC_MINIMIZE,SC_RESTORE,SC_MAXIMIZE}; const UINT st[]={0,ODS_SELECTED,ODS_DISABLED,ODS_GRAYED,ODS_INACTIVE,0xffff};
 for(UINT x:sc)for(UINT y:st)for(int h=0;h<2;++h){ if(y>1||h)continue; sprintf(n,"menusys %x %x %d",x,y,h); S(n,m.OnDrawMenuSystemButton(d,r,x,y,h)); }
 for(UINT y:{0u,(UINT)SBPS_NOBORDERS,(UINT)SBPS_POPOUT,(UINT)(SBPS_NOBORDERS|SBPS_POPOUT)}){ sprintf(n,"sbpane %x",y); S(n,m.OnDrawStatusBarPaneBorder(d,0,r,0,y)); }
 for(int t=0;t<2;++t){ S("sbprogress", m.OnDrawStatusBarProgress(d,0,r2,10,4,RGB(1,1,1),t?CLR_INVALID:RGB(200,2,2),RGB(3,3,3),TRUE)); }
 S("sbprogress full", m.OnDrawStatusBarProgress(d,0,r2,10,14,RGB(1,1,1),-1,RGB(3,3,3),TRUE)); S("sbprogress notext", m.OnDrawStatusBarProgress(d,0,r2,10,4,RGB(1,1,1),-1,RGB(3,3,3),FALSE)); S("sbprogress zero", m.OnDrawStatusBarProgress(d,0,r2,0,4,RGB(1,1,1),-1,RGB(3,3,3),TRUE));
 S("sizebox", m.OnDrawStatusBarSizeBox(d,0,r));
 for(int i=0;i<8;++i){ sprintf(n,"combodrop dis%d drop%d hot%d",B(i,0),B(i,1),B(i,2)); S(n,m.OnDrawComboDropButton(d,r,B(i,0),B(i,1),B(i,2),0)); }
 for(int i=0;i<8;++i){ sprintf(n,"comboborder dis%d drop%d hot%d",B(i,0),B(i,1),B(i,2)); S(n,m.OnDrawComboBorder(d,r,B(i,0),B(i,1),B(i,2),0)); }
 for(int i=0;i<4;++i){ sprintf(n,"editborder dis%d hot%d",B(i,0),B(i,1)); S(n,m.OnDrawEditBorder(d,r,B(i,0),B(i,1),0)); }
 for(int i=0;i<2;++i){ sprintf(n,"tearoff %d",i); S(n,m.OnDrawTearOffCaption(d,r,i)); }
 DONE }
