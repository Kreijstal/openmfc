#include "rib.h"
#include "xpcol.h"
TheApp app;
struct W7 : CMFCVisualManagerWindows7 { void DrawNcBtn(CDC*d,const CRect&r,UINT b,AFX_BUTTON_STATE s,BOOL sm,BOOL a,BOOL mdi) override { char t[99]; sprintf(t," NCBTN(%d,%d,%d,%d %x st%d small%d act%d mdi%d)",RC(r),b,s,sm,a,mdi); CallLog()+=t; } };
int main(){ START; const CRect r(10,12,60,41); char n[299]; COLORREF c=0; auto&m=*new W7; Use(&m); m.OnUpdateSystemColors(); auto&fr=*new Fr; fr.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,300,200)); auto&bar=*new RBar; bar.Create(&fr); KnownColors();
 for(int i=0;i<64;++i){ if(i&40)continue; std::string q=F(i);
  for(int v=0;v<3;++v){ RBtn b; b.m_rect=r; b.m_pRibbonBar=&bar; Flags(b,i); b.m_bIsMenuHighlighted=v==2; b.m_bIsCommandHighlighted=v==1; if(v){ b.m_rectCommand=CRect(10,12,45,41); b.m_rectMenu=CRect(45,12,60,41); } S(FMT("fill v%d %s",v,q.c_str()), c=m.OnFillRibbonButton(d,&b)); printf(" ret %s\n",N(c).c_str()); }
  for(UINT s:{(UINT)SC_CLOSE,(UINT)SC_MINIMIZE,(UINT)SC_RESTORE,(UINT)SC_MAXIMIZE,5u})for(int k=0;k<2;++k){ RCapBtn b(s,k?fr.m_hWnd:0); b.m_rect=r; b.m_pRibbonBar=&bar; Flags(b,i); S(FMT("cap id%x mdi%d %s",s,k,q.c_str()), m.OnDrawRibbonCaptionButton(d,&b)); } }
 DONE }
