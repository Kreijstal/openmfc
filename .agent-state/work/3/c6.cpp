#include "combo.h"
struct Bar:CMFCToolBar{ int rh=0; int GetRowHeight()const override{ return rh; } };
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); 
 Bar b; b.Create(&h,WS_CHILD|WS_VISIBLE|CBRS_TOP); b.SetWindowPos(0,0,0,400,60,SWP_NOZORDER); b.rh=22;
 for(int flat:{1,0}) for(int lab:{0,1,2,3}) { Combo::SetFlatMode(flat); Combo c(9,4,2,120); c.m_rect.SetRect(10,10,130,32); if(lab&1)c.m_bTextBelow=1; if(lab&2)c.m_strText=L"Lab"; c.OnChangeParentWnd(&b); 
  for(int cv:{1,0}) for(int hz:{1,0}) for(int rh:{0,20,21,22,23,24,25,40,53}) for(int rc:{0,10,21,22,23,30,60}){ Combo::SetCenterVert(cv); c.m_bHorz=hz; b.rh=rh; c.m_rect.SetRect(10,100,130,100+rc); c.OnMove(); int t1=c.m_rect.top,b1=c.m_rect.bottom,cm=c.m_rectCombo.top; if((rc==0||(rh==0)||(rh==53&&rc==30)||(t1!=100))) P("%d%d%d%d rh%d rc%d: top%d bot%d combo%d-%d\n",flat,lab,cv,hz,rh,rc,t1,b1,cm,c.m_rectCombo.bottom); }
 }
 Done(); }
