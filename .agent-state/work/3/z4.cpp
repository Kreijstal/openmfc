#include "combo.h"
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,700,300,0,0); CClientDC dc(&h); auto V=[](CWnd*w){return w?!!(w->GetStyle()&WS_VISIBLE):-1;};
 for(int flat:{1,0}) for(DWORD st:{3,2}) for(int f=0;f<16;++f) for(int op=0;op<4;++op){ Combo::SetFlatMode(flat); Combo c(9,-1,st,70); c.m_rect.SetRect(10,10,80,30); c.OnChangeParentWnd(&h); int v=f&1; c.m_pWndCombo->ShowWindow(v?SW_SHOWNA:SW_HIDE); if(c.m_pWndEdit)c.m_pWndEdit->ShowWindow(v?SW_SHOWNA:SW_HIDE); c.m_bIsHidden=f>>1&1; c.m_bVisible=!(f>>2&1); c.m_bHorz=!(f>>3&1); 
  if(op==0)c.OnCalculateSize(&dc,CSize(23,22),1); if(op==1)c.OnCalculateSize(&dc,CSize(23,22),0); if(op==2)c.OnShow(1); if(op==3)c.OnShow(0); P("flat%d st%d was%d hid%d vis%d hz%d op%d -> %d %d rc%d\n",flat,st,v,c.m_bIsHidden,c.m_bVisible,!(f>>3&1),op,V(c.m_pWndCombo),V(c.m_pWndEdit),c.m_rectCombo.right); }
 Done(); }
