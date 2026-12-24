#include "combo.h"
#define V(x) do{ P("%s:\n",#x); gTrace=1; x; gTrace=0; CString t; if(win)c.m_pWndCombo->GetWindowText(t); P("  sel%d '%ls' W'%ls'\n",c.m_iSelIndex,(LPCWSTR)c.m_strEdit,(LPCWSTR)t); }while(0)
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,700,300,0,0); 
 for(int flat:{1,0}) for(DWORD st:{3,2,1}) for(int win:{1,0}){ P("== flat%d st%d win%d\n",flat,st,win); Combo::SetFlatMode(flat); Combo c(9,-1,st,70); c.m_rect.SetRect(10,10,80,30); if(win)c.OnChangeParentWnd(&h); Trace(c,h); V(c.SetText(L"t1")); V(c.AddItem(L"one",1)); V(c.AddItem(L"two",2)); V(c.SetText(L"t2")); V(c.SetText(L"two")); V(c.SetText(L"t3")); V(c.SelectItem(0)); V(c.SelectItem(1,0)); V(c.SelectItem(-1)); V(c.DeleteItem(1)); if(win&&st!=3){ V(c.m_pWndCombo->SetWindowText(L"typ")); V(c.NotifyCommand(5)); } V(c.RemoveAllItems()); }
 Done(); }
