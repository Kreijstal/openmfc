#include "combo.h"
#include <afxaccessibility.h>
#define X(x) do{ P("%s:\n",#x); gTrace=true; auto v=(x); gTrace=false; P(" = %lld  sel%d '%ls' hot%d st%x\n",(long long)v,c.m_iSelIndex,(LPCWSTR)c.m_strEdit,c.m_bIsHotEdit,c.m_nStyle); }while(0)
#define V(x) X(((x),0))
void Upd(HWND h){ RECT r; if(GetUpdateRect(h,&r,0)) P("   invalid (%d,%d,%d,%d)\n",r.left,r.top,r.right,r.bottom); ValidateRect(h,0); }
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); Colors(); h.UpdateWindow(); 
 for(int flat:{1,0}) for(DWORD st:{3,2,1}) { P("=== flat%d st%x\n",flat,st); Combo::SetFlatMode(flat); Combo c(9,4,st,120); c.log=true; c.m_rect.SetRect(10,10,130,32); 
  P("-- no window\n"); X(c.OnClick(&h,1)); X(c.HasFocus()); V(c.SetStyle(TBBS_DISABLED)); V(c.SetStyle(0)); V(c.OnGlobalFontsChanged()); V(c.OnAddToCustomizePage()); X(c.NotifyCommand(9)); X(c.NotifyCommand(5)); X(c.NotifyCommand(0));
  { CClientDC dc(&h); dc.SetTextColor(1);dc.SetBkColor(2); HBRUSH b=c.OnCtlColor(&dc,CTLCOLOR_EDIT); P("ctl %d %x %x\n",b==(HBRUSH)afxGlobalData.brWindow.GetSafeHandle()?1:b?2:0,dc.GetTextColor(),dc.GetBkColor()); }
  c.log=false; c.AddItem(L"one",1); c.AddItem(L"two",2); c.OnChangeParentWnd(&h); c.SelectItem(0,0); { CClientDC dc(&h); c.OnCalculateSize(&dc,CSize(23,22),1);c.OnMove(); } c.log=true; Trace(c,h); h.UpdateWindow(); ValidateRect(h,0);
  P("-- window\n"); X(c.HasFocus()); 
  V(c.SetHotEdit(1)); Upd(h); V(c.SetHotEdit(1)); Upd(h); V(c.SetHotEdit(0)); Upd(h); V(c.SetStyle(TBBS_DISABLED)); Upd(h); V(c.SetStyle(TBBS_DISABLED)); V(c.SetStyle(TBBS_CHECKED)); V(c.SetStyle(0)); Upd(h);
  X(c.OnClick(&h,1)); X(c.m_pWndCombo->GetDroppedState()); Upd(h); X(c.OnClick(&h,0)); X(c.m_pWndCombo->GetDroppedState()); X(c.OnClick(0,1)); X(c.m_pWndCombo->GetDroppedState()); V(c.m_pWndCombo->ShowDropDown(0)); X(c.HasFocus()); V(h.SetFocus()); X(c.HasFocus());  Upd(h);
  V(c.OnGlobalFontsChanged()); V(c.OnAddToCustomizePage()); 
  for(UINT t:{CTLCOLOR_EDIT,CTLCOLOR_STATIC,CTLCOLOR_LISTBOX,CTLCOLOR_BTN}) for(int dis:{0,1}) for(int w:{0,1}) { c.m_nStyle=dis?TBBS_DISABLED:0; ::EnableWindow(c.m_pWndCombo->m_hWnd,!w); CClientDC dc(&h); dc.SetTextColor(1);dc.SetBkColor(2);dc.SetBkMode(TRANSPARENT); HBRUSH b=c.OnCtlColor(&dc,t); P("ctl%d dis%d,%d -> %d %x %x mode%d\n",t,dis,w,b==(HBRUSH)afxGlobalData.brWindow.GetSafeHandle()?1:b==(HBRUSH)afxGlobalData.brBtnFace.GetSafeHandle()?3:b?2:0,dc.GetTextColor(),dc.GetBkColor(),dc.GetBkMode()); }
  c.m_nStyle=0; ::EnableWindow(c.m_pWndCombo->m_hWnd,1);
  for(int k=0;k<8;++k){ c.m_strText=k&1?L"Name":L""; if(k==4){c.m_strEdit=L"";} if(k==5)c.m_pWndCombo->SetFocus(); if(k==6){ if(c.m_pWndEdit)c.m_pWndEdit->SetFocus(); c.m_pWndCombo->EnableWindow(0);} CAccessibilityData a; a.m_strAccHelp=L"q"; int r=c.SetACCData(&h,a); P("acc -> %d role%d state%x name'%ls' val'%ls' desc'%ls' keys'%ls' help'%ls' def'%ls' hit%d\n",r,a.m_nAccRole,a.m_bAccState,(LPCWSTR)a.m_strAccName,(LPCWSTR)a.m_strAccValue,(LPCWSTR)a.m_strDescription,(LPCWSTR)a.m_strAccKeys,(LPCWSTR)a.m_strAccHelp,(LPCWSTR)a.m_strAccDefAction,a.m_nAccHit); }
 }
 Done(); }
