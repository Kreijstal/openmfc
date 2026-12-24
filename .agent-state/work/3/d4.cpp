#include "o3.h"
CWinApp theApp;
struct D3:M3{ bool log=true;
 void OnFillTab(CDC*d,CRect r,CBrush*b,int i,BOOL a,const CMFCBaseTabCtrl*t)override{ if(log)printf("  >FillTab (%d,%d,%d,%d) %s %d %d\n",r.left,r.top,r.right,r.bottom,b?N(BC(b->m_hObject)).c_str():"null",i,a); M3::OnFillTab(d,r,b,i,a,t); }
 void OnDrawTabContent(CDC*d,CRect r,int i,BOOL a,const CMFCBaseTabCtrl*t,COLORREF c)override{ if(log)printf("  >TabContent (%d,%d,%d,%d) %d %d %s\n",r.left,r.top,r.right,r.bottom,i,a,N(c).c_str()); M3::OnDrawTabContent(d,r,i,a,t,c); }
 void OnFillHighlightedArea(CDC*d,CRect r,CBrush*b,CMFCToolBarButton*p)override{ if(log)printf("  >OnFillHighlightedArea (%d,%d,%d,%d) %s\n",r.left,r.top,r.right,r.bottom,b?N(BC(b->m_hObject)).c_str():"null"); M3::OnFillHighlightedArea(d,r,b,p); }
 void OnEraseTabsArea(CDC*d,CRect r,const CMFCBaseTabCtrl*t)override{ if(log)printf("  >EraseTabsArea (%d,%d,%d,%d)\n",r.left,r.top,r.right,r.bottom); M3::OnEraseTabsArea(d,r,t); }
};
struct TC:CMFCTabCtrl{ void D(BOOL b){ m_bIsDlgControl=b; } }; struct BT:CMFCButton{ void S(BOOL p,BOOL h){ m_bPushed=p; m_bHighlighted=h; } };
int main(){ Start(); D3*pm=new D3; D3&m=*pm; AFX_GLOBAL_DATA&g=*GetGlobalData(); CWnd w; w.CreateEx(0,AfxRegisterWndClass(0),L"x",WS_POPUP,0,0,400,300,0,0);
 struct{const char*n;CMFCTabCtrl::Style s;}st[]={{"3d",CMFCTabCtrl::STYLE_3D},{"flat",CMFCTabCtrl::STYLE_FLAT},{"onenote",CMFCTabCtrl::STYLE_3D_ONENOTE},{"vs2005",CMFCTabCtrl::STYLE_3D_VS2005},{"rounded",CMFCTabCtrl::STYLE_3D_ROUNDED}}; char t[160]; const char*part=getenv("PART"); int P=part?atoi(part):0;
 for(auto&s:st)for(int loc=0;loc<2;++loc){ TC tc; tc.Create(s.s,CRect(0,0,350,200),&w,1,loc?CMFCBaseTabCtrl::LOCATION_TOP:CMFCBaseTabCtrl::LOCATION_BOTTOM); CWnd p[3]; for(int i=0;i<3;++i){ p[i].Create(0,L"p",WS_CHILD,CRect(0,0,10,10),&tc,10+i); tc.AddTab(&p[i],i==1?L"Second":L"Tab",(UINT)-1); } tc.SetActiveTab(1); tc.RecalcLayout(); m.log=false; if(P==0&&!themeLog){ } { static int done; if(!done++){ m.Mark(); Setup(m); } } m.log=true; CRect ta; tc.GetTabsRect(ta);
  printf("## %s top%d area %d %d %d %d\n",s.n,loc,ta.left,ta.top,ta.right,ta.bottom);
  for(int dl=0;dl<2;++dl)for(int own=0;own<2;++own){ tc.D(dl); tc.SetTabBkColor(1,own?RGB(40,140,200):(COLORREF)-1); tc.SetTabBkColor(2,own?RGB(140,40,100):(COLORREF)-1); CRect r(20,10,90,31);
   if(P==0){ for(int i=0;i<3;++i)for(int a=0;a<2;++a){ sprintf(t,"%s top%d dlg%d own%d tab%d active%d",s.n,loc,dl,own,i,a); printf("draw %s\n",t); Guard([&]{ Meta d; m.OnDrawTab(&d,r,i,a,&tc); d.Done(); }); printf("fill %s\n",t); CBrush b(RGB(9,9,9)); m.log=false; Guard([&]{ Meta d; m.OnFillTab(&d,r,&b,i,a,&tc); d.Done(); }); m.log=true; } }
   else { sprintf(t,"%s top%d dlg%d own%d",s.n,loc,dl,own); printf("area %s\n",t); Guard([&]{ Meta d; m.OnEraseTabsArea(&d,r,&tc); d.Done(); }); printf("frame %s\n",t); Guard([&]{ Meta d; int q=m.OnEraseTabsFrame(&d,r,&tc); d.Done(); printf("  ret %d\n",q); }); 
    { COLORREF c[6]={}; CBrush*b1=0,*b2=0; m.GetTabFrameColors(&tc,c[0],c[1],c[2],c[3],c[4],c[5],b1,b2); printf("colors %s: %s %s %s %s %s %s | %s %s\n",t,N(c[0]).c_str(),N(c[1]).c_str(),N(c[2]).c_str(),N(c[3]).c_str(),N(c[4]).c_str(),N(c[5]).c_str(),b1?N(BC(b1->m_hObject)).c_str():"null",b2?N(BC(b2->m_hObject)).c_str():"null"); }
    BT b; b.Create(L"",WS_CHILD,CRect(100,ta.top+2,116,ta.top+16),&tc,99); for(int f=0;f<4;++f){ b.S(f&1,f>>1); printf("button %s pushed%d hot%d\n",t,f&1,f>>1); Guard([&]{ Meta d; m.OnEraseTabsButton(&d,r,&b,&tc); d.Done(); }); printf("btnborder %s pushed%d hot%d\n",t,f&1,f>>1); Guard([&]{ Meta d; CRect q=r; m.OnDrawTabsButtonBorder(&d,q,&b,0,&tc); d.Done(); printf("  %d %d %d %d\n",q.left,q.top,q.right,q.bottom); }); } b.DestroyWindow(); }
  } tc.DestroyWindow(); }
 puts("END"); Quit(); }
