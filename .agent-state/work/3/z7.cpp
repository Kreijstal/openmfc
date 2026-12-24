#include "combo.h"
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,700,300,0,0); 
 for(int flat:{1,0}) for(int st:{3,2}) for(int f=0;f<32;++f){ Combo::SetFlatMode(flat); Combo c(9,-1,st,70); c.m_rect.SetRect(10,10,80,30); c.OnChangeParentWnd(&h); c.m_bIsHidden=f&1; c.m_bVisible=!(f&2); if(f&4)c.m_pWndCombo->ShowWindow(SW_HIDE); if(f&8)c.m_pWndCombo->EnableWindow(0); if(f&16)c.m_rectCombo.SetRectEmpty(); c.m_rect.SetRect(20,20,80,30); c.OnMove(); CRect r; c.m_pWndCombo->GetWindowRect(r); P("flat%d st%d hid%d vis%d shown%d en%d empty%d -> %d..%d wnd %d btn%d\n",flat,st,f&1,!(f&2),!(f&4),!(f&8),f>>4,c.m_rectCombo.left,c.m_rectCombo.right,r.left,c.m_rectButton.left); }
 Done(); }
