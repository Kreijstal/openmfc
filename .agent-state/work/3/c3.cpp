#include "combo.h"
void Geo(Combo&c,const char*t){ P("%s: w%d h%d combo(%d,%d,%d,%d) btn(%d,%d,%d,%d) rect(%d,%d,%d,%d) text%dx%d hid%d\n",t,c.m_iWidth,c.m_bHorz,c.m_rectCombo.left,c.m_rectCombo.top,c.m_rectCombo.right,c.m_rectCombo.bottom,c.m_rectButton.left,c.m_rectButton.top,c.m_rectButton.right,c.m_rectButton.bottom,c.m_rect.left,c.m_rect.top,c.m_rect.right,c.m_rect.bottom,c.m_sizeText.cx,c.m_sizeText.cy,c.m_bIsHidden); }
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); CClientDC dc(&h); CFont f; f.CreatePointFont(80,L"Tahoma"); 
 for(int lab=0;lab<4;++lab) for(DWORD st:{3,2}) for(int win=0;win<2;++win) { P("=== label %d style %x win %d\n",lab,st,win); Combo c(9,4,st,120); c.m_strText=lab==3?L"":L"My label"; c.m_bText=lab&1; c.m_bTextBelow=lab>>1; c.m_rect.SetRect(10,10,130,32); if(win)c.OnChangeParentWnd(&h); Geo(c,"create"); Trace(c,h); c.log=true; dc.SelectObject(&f);
  for(int hz:{1,0}) for(CSize d:{CSize(23,22),CSize(60,40)}){ gTrace=true; P("calc %d,%d hz%d\n",d.cx,d.cy,hz); SIZE z=c.OnCalculateSize(&dc,d,hz); gTrace=false; Geo(c," "); }
  for(CRect r:{CRect(0,0,120,40),CRect(5,5,125,15),CRect(50,20,60,60),CRect(0,0,0,0)}){ c.OnCalculateSize(&dc,CSize(23,22),1); c.m_rect=r; P("move\n"); gTrace=true; c.OnMove(); gTrace=false; Geo(c," "); P("adjust\n"); gTrace=true; c.AdjustRect(); gTrace=false; Geo(c," "); }
  for(int s:{200,50,0,-7}){ P("size %d\n",s); c.m_rect.SetRect(10,10,130,32); gTrace=true; c.OnSize(s); gTrace=false; Geo(c," "); }
 }
 Done(); }
