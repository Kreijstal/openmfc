#include "combo.h"
void Items(Combo&c,bool win){
 c.log=true;
#define R(x) do{ P("%s -> ",#x); long long v=(long long)(x); P("%lld\n",v); c.Dump(" "); }while(0)
#define S(x) do{ LPCWSTR v=(x); P("%s -> %ls\n",#x,v?v:L"NULL"); }while(0)
 S(c.GetItem()); S(c.GetItem(0)); R(c.GetItemData()); R(c.GetItemData(0)); R(c.SelectItem(0)); R(c.SelectItem(-1)); R(c.SelectItem(L"x")); R(c.SelectItem((DWORD_PTR)5)); R(c.DeleteItem(0)); R(c.FindItem(L""));
 R(c.AddItem(L"beta",5)); R(c.AddItem(L"beta",6)); R(c.AddItem(L"BETA",7)); R(c.AddItem(L"alpha",7)); R(c.AddItem(L"")); R(c.AddSortedItem(L"delta",8)); R(c.AddSortedItem(L"aaa",9)); R(c.AddSortedItem(L"aaa",10)); R(c.AddSortedItem(L"zeta",7)); R(c.AddSortedItem(L"BeTa",11));
 S(c.GetItem()); R(c.GetItemData()); S(c.GetItem(1)); S(c.GetItem(99)); S(c.GetItem(-2)); R(c.GetItemData(99)); R(c.GetItemData(-2));
 R(c.SelectItem(1)); S(c.GetItem()); R(c.GetItemData()); R(c.SelectItem(2,FALSE)); R(c.SelectItem(2,TRUE)); R(c.SelectItem(99)); R(c.SelectItem(-1)); R(c.SelectItem(-1)); S(c.GetItem()); R(c.GetItemData()); R(c.SelectItem(-2)); R(c.SelectItem(L"alpha")); R(c.SelectItem(L"ALPHA")); R(c.SelectItem((DWORD_PTR)7)); R(c.SelectItem((DWORD_PTR)77)); R(c.FindItem(L"alpha")); R(c.FindItem(L"ALPHA")); R(c.FindItem(L"alp"));
 S(c.GetText()); c.SetText(L"beta"); c.Dump("SetText beta"); c.SetText(L"other"); c.Dump("SetText other"); c.SetText(L""); c.Dump("SetText empty"); 
 R(c.SelectItem(3)); R(c.DeleteItem(1)); R(c.DeleteItem(2)); R(c.DeleteItem(99)); R(c.DeleteItem(-1)); R(c.DeleteItem(-5)); R(c.DeleteItem((DWORD_PTR)7)); R(c.DeleteItem((DWORD_PTR)77)); R(c.DeleteItem(L"beta")); R(c.DeleteItem(L"nn"));
 R(c.SelectItem((int)c.GetCount()-1)); R(c.DeleteItem(0)); R(c.DeleteItem((int)c.GetCount()-1)); 
 c.SetDropDownHeight(77); c.Dump("height");
 c.RemoveAllItems(); c.Dump("removeall"); c.RemoveAllItems(); c.Dump("removeall");
 S(c.GetItem()); R(c.AddItem(L"new",3)); R(c.SelectItem(0)); R(c.AddSortedItem(L"a",1));
}
int main(int ac,char**){ Start(); { Combo d; d.Dump("default"); Combo c(9,4,CBS_DROPDOWN,0); c.Dump("ctor"); Combo e(9,4,CBS_DROPDOWNLIST|WS_VISIBLE,77); e.Dump("ctor"); Combo f(9,4,0,-3); f.Dump("ctor"); c.Initialize(); c.Dump("init"); P("flat %d center %d\n",Combo::IsFlatMode(),Combo::IsCenterVert());
 P("--- no window\n"); Items(c,false); }
 Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); h.log=true;
 for(DWORD st:{CBS_DROPDOWNLIST,CBS_DROPDOWN,CBS_DROPDOWNLIST|CBS_SORT}){ P("--- window style %x\n",st); Combo c(9,4,st,120); c.log=true; c.m_rect.SetRect(10,10,130,32); c.OnChangeParentWnd(&h); c.Dump("created"); Items(c,true); }
 Done(); }
