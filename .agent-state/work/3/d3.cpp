#include "o3.h"
#include <afxtoolbarmenubutton.h>
#include <afxcustomizebutton.h>
CWinApp theApp;
struct D3:M3{ bool log=true;
 void OnFillHighlightedArea(CDC*d,CRect r,CBrush*b,CMFCToolBarButton*p)override{ if(log)printf("  >OnFillHighlightedArea (%d,%d,%d,%d) %s btn %d\n",r.left,r.top,r.right,r.bottom,b?N(BC(b->m_hObject)).c_str():"null",p!=0); M3::OnFillHighlightedArea(d,r,b,p); }
};
struct MB:CMFCToolBarMenuButton{ BOOL open=0; BOOL IsDroppedDown()const override{return open;} void Put(CWnd*p,CRect r){ m_pWndParent=p; SetRect(r);} };
struct TB:CMFCToolBarButton{ void Put(CWnd*p){ m_pWndParent=p; } };
struct Pop:CMFCPopupMenu{ using CMFCPopupMenu::m_DropDirection; using CMFCPopupMenu::m_pParentBtn; };
int main(){ Start(); D3 m; AFX_GLOBAL_DATA&g=*GetGlobalData(); m.Mark(); Setup(m); CRect r(10,10,40,30); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,300,200,0,0); CMFCToolBar bar; bar.Create(&w); CMFCMenuBar mbar; mbar.Create(&w); CMFCPopupMenuBar pbar; pbar.Create(&w); CMFCColorBar cbar;
 struct{const char*n;CWnd*p;}ps[]={{"bar",&bar},{"menubar",&mbar},{"popup",&pbar},{"null",0}}; UINT st[]={0,TBBS_CHECKED,TBBS_PRESSED,TBBS_DISABLED,TBBS_CHECKED|TBBS_DISABLED,TBBS_CHECKED|TBBS_PRESSED,TBBS_BREAK};
 for(auto&p:ps)for(int kind=0;kind<3;++kind)for(UINT s:st)for(int a=0;a<3;++a){ TB t; t.Put(p.p); t.m_nStyle=s; MB b; b.Put(p.p,r); b.m_nStyle=s; b.open=kind==2; CMFCToolBarButton*x=kind?(CMFCToolBarButton*)&b:&t;
  printf("%s kind%d style %x state %d\n",p.n,kind,s,a); Guard([&]{ Meta d; m.OnFillButtonInterior(&d,x,r,(M3::AFX_BUTTON_STATE)a); d.Done(); }); puts("  --"); Guard([&]{ Meta d; m.OnDrawButtonBorder(&d,x,r,(M3::AFX_BUTTON_STATE)a); d.Done(); }); }
 puts("null button"); Guard([&]{ Meta d; m.OnFillButtonInterior(&d,0,r,(M3::AFX_BUTTON_STATE)2); m.OnDrawButtonBorder(&d,0,r,(M3::AFX_BUTTON_STATE)1); d.Done(); });
 { CMFCCustomizeButton c; puts("customize button"); Guard([&]{ Meta d; m.OnFillButtonInterior(&d,&c,r,(M3::AFX_BUTTON_STATE)2); m.OnDrawButtonBorder(&d,&c,r,(M3::AFX_BUTTON_STATE)1); d.Done(); }); }
 { Pop&pop=*new Pop; pop.CreateEx(0,L"STATIC",L"",WS_POPUP,CRect(100,100,300,260),&w,0); CPoint a(0,0),b0(0,0); pop.ClientToScreen(&a); bar.ClientToScreen(&b0); CRect pl[]={{10,-20,30,0},{-1,-20,61,0},{10,50,30,70},{-20,10,0,30},{60,10,80,30},{10,-20,30,-1}}; for(int k=0;k<6;++k)for(int dir=0;dir<5;++dir){ MB b; CRect q=pl[k]; q.OffsetRect(a-b0); b.Put(&bar,q); pop.m_pParentBtn=&b; pop.m_DropDirection=(CMFCPopupMenu::DROP_DIRECTION)dir; printf("menuborder dir%d place%d\n",dir,k); Guard([&]{ Meta d; m.OnDrawMenuBorder(&d,&pop,CRect(0,0,60,50)); d.Done(); }); pop.m_pParentBtn=0; } puts("menuborder nobtn"); Guard([&]{ Meta d; m.OnDrawMenuBorder(&d,&pop,CRect(0,0,60,50)); d.Done(); }); }
 for(int a=0;a<3;++a){ printf("showall %d\n",a); Guard([&]{ Can c; m.OnDrawShowAllMenuItems(&c,r,(M3::AFX_BUTTON_STATE)a); c.Show(); }); }
 puts("sizebox"); Guard([&]{ Can c; m.OnDrawStatusBarSizeBox(&c,0,CRect(10,10,40,30)); c.Show(); });
 for(int big=0;big<2;++big)for(CRect q:{CRect(3,4,17,40),CRect(2,3,60,18),CRect(5,5,18,18)})for(int h=0;h<2;++h){ CMFCToolBar::SetLargeIcons(big); printf("customize big%d horz%d (%d,%d,%d,%d)\n",big,h,q.left,q.top,q.right,q.bottom); Guard([&]{ Meta d; m.DrawCustomizeButton(&d,q,h,M3::ButtonsIsRegular,1,1); d.Done(); }); printf("grip big%d\n",big); Guard([&]{ Meta d; m.OnDrawBarGripper(&d,q,h,&bar); d.Done(); }); printf("tear big%d\n",big); Guard([&]{ Meta d; m.OnDrawTearOffCaption(&d,q,h); d.Done(); }); printf("splitter big%d\n",big); Guard([&]{ Meta d; m.OnDrawOutlookBarSplitter(&d,q); d.Done(); }); }
 CMFCToolBar::SetLargeIcons(0); for(int a=0;a<2;++a){ printf("rarely rtl%d\n",a); g.m_bIsRTL=a; Guard([&]{ Meta d; m.OnHighlightRarelyUsedMenuItems(&d,r); d.Done(); }); printf("cmdlist rtl%d\n",a); Guard([&]{ Meta d; m.OnFillCommandsListBackground(&d,r,0); d.Done(); }); }
 { Can k; printf("showallheight %d %d\n",m.GetShowAllMenuItemsHeight(&k,CSize(3,3)),m.GetShowAllMenuItemsHeight(&k,CSize(20,40))); }
 for(int kind=0;kind<2;++kind){ TB t; MB b; CMFCToolBarButton*x=kind?(CMFCToolBarButton*)&b:&t; const char*bn[]={"hl","dn","ch","ml","bk"}; CBrush*bs[]={&m.m_brHighlight,&m.m_brHighlightDn,&m.m_brHighlightChecked,&m.m_brMenuLight,&m.m_brBarBkgnd}; for(int i=0;i<5;++i)for(int o=0;o<2;++o){ b.open=o; for(int h=0;h<2;++h){ t.Put(h?0:&bar); printf("area kind%d %s open%d h%d\n",kind,bn[i],o,h); Guard([&]{ Meta d; m.OnFillHighlightedArea(&d,r,bs[i],x); d.Done(); }); } } }
 Quit(); }
