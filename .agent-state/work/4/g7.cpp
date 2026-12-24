#include "o7.h"
#include <afxframeimpl.h>
TheApp app;
struct FF : CFrameWndEx { using CFrameWndEx::m_Impl; };
struct FI : CFrameImpl { using CFrameImpl::m_lstCaptionSysButtons; };
int main(){ NODWM START; auto&m=*new F7; Use(&m); m.OnUpdateSystemColors(); m.Fake(); auto&fr=*new FF; fr.Create(0,L"HHH - HHHH",WS_OVERLAPPEDWINDOW,CRect(20,20,220,160)); fr.ShowWindow(SW_SHOWNA); fr.UpdateWindow();
 auto&l=((FI&)fr.m_Impl).m_lstCaptionSysButtons; printf("list %d\n",(int)l.GetCount()); for(POSITION p=l.GetHeadPosition();p;){ auto b=(CMFCCaptionButton*)l.GetNext(p); CRect r=b->GetRect(); printf("hit %x rect %d,%d,%d,%d push%d foc%d hid%d en%d drop%d left%d mini%d\n",b->m_nHit,RC(r),b->m_bPushed,b->m_bFocused,b->m_bHidden,b->m_bEnabled,b->m_bDroppedDown,b->m_bLeftAlign,b->IsMiniFrameButton()); }
 { CWindowDC dc(&fr); Canvas c(200,40); c.dc.BitBlt(0,0,200,40,&dc,0,0,SRCCOPY); puts("own"); Map(CRect(0,0,200,36),[&](int x,int y){return c.bits[y*c.cx+x]&0xffffff;}); }
 DONE }
