#include "mf.h"
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 CFont f1,f2,f3; f1.CreateFontW(30,0,0,0,400,0,0,0,0,0,0,0,0,L"Arial"); f2.CreateFontW(13,0,0,0,400,0,0,0,0,0,0,0,0,L"Courier New"); f3.CreateFontW(30,0,0,0,700,1,0,0,0,0,0,0,0,L"System");
 const wchar_t* tx[]={L"hello world",L"ab\ncdefg\nh",L"a&bc\tde",L"",L"MMMM iii\r\n",0};
 for(int enh=0;enh<2;++enh)for(int fn=0;fn<3;++fn)for(int al:{0,1,3,7}){ M m; if(enh)m.CreateEnhanced(0,0,0,0);else m.Create(); HDC a=CreateCompatibleDC(0); ::SelectObject(m.m_hDC,f2); m.SetAttribDC(a); ::SelectObject(a,fn==0?f1:fn==1?f2:f3); m.SetTextAlign(al); 
  for(int t=0;t<6;++t)for(int cnt:{-1,0,3,-2})for(UINT fl:{0u,DT_CALCRECT|0u,DT_WORDBREAK|0u,DT_EXPANDTABS|DT_SINGLELINE|DT_BOTTOM|0u,DT_EXTERNALLEADING|0u}){ if((t==5||t==3)&&cnt>0)continue; m.MoveTo(100,100); CRect r(3,4,53,64); int v=-99; wchar_t b[64]={}; if(tx[t])wcscpy(b,tx[t]); printf("e%d f%d a%d t%d c%d fl%x: ",enh,fn,al,t,cnt,fl);
   RUN(v=m.DrawText(tx[t],cnt,r,fl)); POINT p; GetCurrentPositionEx(a,&p); printf("%d r %ld,%ld,%ld,%ld cp %ld,%ld |",v,r.left,r.top,r.right,r.bottom,p.x,p.y); m.MoveTo(100,100); r=CRect(3,4,53,64); v=-99; DRAWTEXTPARAMS tp={sizeof tp,4,5,6,0}; RUN(v=m.DrawTextEx(tx[t]?b:0,cnt,r,fl,&tp)); GetCurrentPositionEx(a,&p); printf("%d r %ld,%ld,%ld,%ld cp %ld,%ld l%u\n",v,r.left,r.top,r.right,r.bottom,p.x,p.y,tp.uiLengthDrawn);
   m.MoveTo(100,100); if(fl==0 && cnt>=0){ v=-99; RUN(v=m.TextOut(5,5,tx[t],cnt)); GetCurrentPositionEx(a,&p); printf("   TO %d cp %ld,%ld",v,p.x,p.y); int dx[]={3,4,5,6,7,8,9,10,11,12,13,14,15}; for(int d=0;d<2;++d){m.MoveTo(100,100); v=-99; RUN(v=m.ExtTextOut(5,5,0,0,tx[t],cnt==-1?(tx[t]?wcslen(tx[t]):0):cnt==-2?0:cnt,d?dx:0)); GetCurrentPositionEx(a,&p); printf(" ETO %d cp %ld,%ld",v,p.x,p.y);} m.MoveTo(100,100); CSize s(-9,-9); int tabs[]={33,70}; RUN(s=m.TabbedTextOut(5,5,tx[t],cnt,2,tabs,9)); GetCurrentPositionEx(a,&p); printf(" TAB %ld,%ld cp %ld,%ld\n",s.cx,s.cy,p.x,p.y); }
  }
  // null rectangle
  int v=-99; RUN(v=m.DrawText(L"abc",3,(LPRECT)0,0)); printf("null rect %d",v); v=-99; wchar_t b[]=L"abc"; RUN(v=m.DrawTextEx(b,3,(LPRECT)0,0,0)); printf(" %d\n",v);
  if(enh)DumpE(m.CloseEnhanced()); else DumpW(m.Close()); DeleteDC(a);} END; }
