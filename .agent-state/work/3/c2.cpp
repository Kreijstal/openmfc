#include "combo.h"
#define X(x) do{ P("%s:\n",#x); gTrace=true; auto v=(x); gTrace=false; P(" = %lld  sel%d '%ls'\n",(long long)v,c.m_iSelIndex,(LPCWSTR)c.m_strEdit); }while(0)
#define V(x) do{ P("%s:\n",#x); gTrace=true; x; gTrace=false; P(" sel%d '%ls'\n",c.m_iSelIndex,(LPCWSTR)c.m_strEdit); }while(0)
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0);
 for(DWORD st:{CBS_DROPDOWNLIST,CBS_DROPDOWN}){ P("--- window style %x\n",st); Combo c(9,4,st,120); c.log=true; c.m_rect.SetRect(10,10,130,32); c.OnChangeParentWnd(&h); Trace(c,h);
 X(c.AddItem(L"beta",5)); X(c.AddItem(L"beta",6)); X(c.AddItem(L"alpha",7)); X(c.AddItem(L"")); X(c.AddSortedItem(L"delta",8)); X((long long)c.GetItem()!=0); X(c.GetItemData()); X(c.GetItemData(1)); X(c.SelectItem(1)); X(c.SelectItem(2,FALSE)); X(c.SelectItem(0,FALSE)); X(c.SelectItem(-1)); X(c.SelectItem(-1)); X(c.SelectItem(-2)); X(c.SelectItem(0)); X(c.SelectItem(-2)); X(c.SelectItem(L"alpha")); X(c.SelectItem((DWORD_PTR)5)); 
 V(c.SetText(L"alpha")); V(c.SetText(L"other")); V(c.SetText(L"other")); V(c.SetText(L"")); X(c.DeleteItem(3)); X(c.DeleteItem(1)); X(c.DeleteItem(9)); V(c.RemoveAllItems()); V(c.SetText(L"zz")); V(c.SetText(L"")); V(c.SetDropDownHeight(99)); V(c.EnableWindow(0)); V(c.EnableWindow(1)); 
 for(int n:{0,1,2,3,4,5,6,7,8,9,10,11,1000}){ c.log=false; c.RemoveAllItems(); c.AddItem(L"one"); c.AddItem(L"two"); c.m_pWndCombo->SetCurSel(0); c.m_strEdit=L"old"; c.m_iSelIndex=1; if(c.m_pWndEdit)::SendMessage(c.m_pWndEdit->m_hWnd,WM_SETTEXT,0,(LPARAM)L"typed"); c.m_strEdit=L"old"; c.log=true; P("%d ",n); X(c.NotifyCommand(n)); }
 }
 Done(); }
