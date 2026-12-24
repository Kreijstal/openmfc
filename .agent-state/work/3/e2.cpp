#include "combo.h"
#include <afxaccessibility.h>
struct TB:CMFCToolBar{ using CMFCToolBar::m_bCustomizeMode; };
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); CMFCVisualManager::GetInstance(); Colors(); 
 for(DWORD st:{3,2}){ Combo c(9,4,st,120); c.m_rect.SetRect(10,10,130,32);c.AddItem(L"one"); c.OnChangeParentWnd(&h); 
 for(UINT t:{CTLCOLOR_EDIT,CTLCOLOR_STATIC,CTLCOLOR_LISTBOX}) for(int dis:{0,1}) { c.m_nStyle=dis?TBBS_DISABLED:0; CClientDC dc(&h); dc.SetTextColor(1);dc.SetBkColor(2);dc.SetBkMode(TRANSPARENT); HBRUSH b=c.OnCtlColor(&dc,t); P("ctl%d dis%d -> %d %x %x mode%d\n",t,dis,b==(HBRUSH)afxGlobalData.brWindow.GetSafeHandle(),dc.GetTextColor(),dc.GetBkColor(),dc.GetBkMode()); }
 c.log=true; c.m_nStyle=0; P("base SetStyle\n"); c.CMFCToolBarButton::SetStyle(5); P("%x\n",c.m_nStyle); 
 for(int cust:{0,1}) for(UINT id:{9u,0u,(UINT)ID_FILE_SAVE,0xE100u,0xF000u}) for(UINT q:{0u,(UINT)TBBS_DISABLED,0x12345678u}) { TB::m_bCustomizeMode=cust; UINT o=c.m_nID; c.m_nID=id; c.log=false; ::EnableWindow(c.m_pWndCombo->m_hWnd,2-(int)(id&1)); c.SetStyle(q); P("cust%d id%x st%x -> st%x en%d ed%d edit%d\n",cust,id,q,c.m_nStyle,c.m_pWndCombo->IsWindowEnabled(),c.IsEditable(),c.m_pWndEdit?c.m_pWndEdit->IsWindowEnabled():-1); c.m_nID=o; TB::m_bCustomizeMode=0; } c.EnableWindow(1);
 c.log=false; h.SetFocus(); c.m_pWndCombo->ShowWindow(SW_SHOW); c.m_pWndCombo->ShowDropDown(); P("dropped %d focus %d has %d\n",c.m_pWndCombo->GetDroppedState(),GetFocus()==h.m_hWnd,c.HasFocus()); c.m_pWndCombo->ShowDropDown(0); 
 c.m_pWndCombo->SetFocus(); P("combo focus: %d\n",c.HasFocus()); if(c.m_pWndEdit){c.m_pWndEdit->SetFocus();P("edit focus: %d\n",c.HasFocus());} if(HWND e=::GetWindow(c.m_pWndCombo->m_hWnd,GW_CHILD)){ ::SetFocus(e); P("child focus: %d\n",c.HasFocus()); }
 h.SetFocus(); for(UINT s:{0x0u,0x10000u,0x20000u,0x40000u,0x80000u,0xffffffffu}){ c.m_nStyle=s; CAccessibilityData a; a.m_nAccRole=77;a.m_bAccState=88; int r=c.SetACCData(&h,a); P("acc st%x -> %d role%d state%x\n",s,r,a.m_nAccRole,a.m_bAccState); a.Clear(); ((CMFCToolBarButton&)c).CMFCToolBarButton::SetACCData(&h,a); P("   base role%d state%x def'%ls'\n",a.m_nAccRole,a.m_bAccState,(LPCWSTR)a.m_strAccDefAction); } c.m_nStyle=0;
 for(int n:{0,1,3,4,5,6,9}) { c.m_bIsHotEdit=0; h.SetFocus(); c.m_bIsHotEdit=0; c.NotifyCommand(n); P("n%d hot%d focus h%d",n,c.m_bIsHotEdit,GetFocus()==h.m_hWnd); h.SetFocus(); c.m_bIsHotEdit=1; c.NotifyCommand(n); P(" from1 hot%d\n",c.m_bIsHotEdit); }
 }
 Done(); }
