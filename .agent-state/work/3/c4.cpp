#include "combo.h"
#define V(x) do{ P("%s:\n",#x); gTrace=true; x; gTrace=false; c.Dump(" "); }while(0)
int main(){ Start(); Host h,h2; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); h2.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0);
 for(int flat:{1,0}) for(int cv:{1,0}) for(DWORD st:{3,2,1}) for(int pre=0;pre<3;++pre){ if(pre==2&&cv)continue; P("=== flat %d cv %d style %x pre %d\n",flat,cv,st,pre); Combo::SetFlatMode(flat); Combo::SetCenterVert(cv); 
  Combo c(9,4,st,120); c.m_rect.SetRect(10,10,130,52); if(pre){ c.AddItem(L"a",1); c.AddItem(L"b",2); c.AddSortedItem(L"aa",3); if(pre==1)c.SelectItem(1); else {c.SetText(L"xyz"); } } if(pre==2){ c.m_bText=c.m_bTextBelow=1; c.m_strText=L"Lab"; c.m_bVisible=0; }
  gHost=h; gCombo=gEdit=0; Trace(c,h); c.log=true; gHost=h; V(c.OnChangeParentWnd(&h)); Trace(c,h); P("vis combo %d edit %d\n",c.m_pWndCombo?!!(c.m_pWndCombo->GetStyle()&WS_VISIBLE):-1,c.m_pWndEdit?!!(c.m_pWndEdit->GetStyle()&WS_VISIBLE):-1);
  V(c.OnShow(0)); V(c.OnShow(1)); V(c.OnShow(1)); c.m_bHorz=0; V(c.OnShow(1)); V(c.OnShow(0)); c.m_bHorz=1;
  if(pre==1){ V(c.OnChangeParentWnd(&h)); V(c.OnChangeParentWnd(&h2)); Trace(c,h); V(c.OnChangeParentWnd(0)); }
 }
 Done(); }
