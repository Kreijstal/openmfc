#include "combo.h"
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); CMFCVisualManager::GetInstance(); CMFCToolBarImages im; Colors(); P("hot %x\n",CMFCToolBar::GetHotTextColor());
 int prev=-1; 
 for(int flat:{1,0}) for(DWORD st:{3,2,1}) for(int win:{1,0}) for(int lab:{0,1}) for(int hz:{1,0}) for(int cust:{0,1}) for(int hot:{0,1}) for(int dis:{0,1}) for(int brd:{0,1}){ 
  if((cust||brd==0||!hz)&&(st!=2||lab==0&&hz)) continue; if(hz==0&&lab) continue;
  Combo::SetFlatMode(flat); Combo c(9,-1,st,120); c.m_rect.SetRect(10,10,130,32); if(lab){c.m_bText=c.m_bTextBelow=1;c.m_strText=L"L&ab";} c.AddItem(L"first",1); c.AddItem(L"second",2); if(win)c.OnChangeParentWnd(&h); c.SelectItem(0,0); 
  { CClientDC dc(&h); dc.SelectObject(&afxGlobalData.fontRegular); c.OnCalculateSize(&dc,CSize(23,22),hz); } c.m_rect.bottom=c.m_rect.top+45; c.OnMove(); if(dis)c.m_nStyle|=TBBS_DISABLED;
  P("== flat%d st%d win%d lab%d hz%d cust%d hot%d dis%d brd%d\n",flat,st,win,lab,hz,cust,hot,dis,brd); c.log=true;
  Record([&](CDC&d){ d.SelectObject(&afxGlobalData.fontRegular); d.SetBkMode(TRANSPARENT); c.OnDraw(&d,c.m_rect,&im,hz,cust,hot,brd,TRUE); }); }
 Done(); }
