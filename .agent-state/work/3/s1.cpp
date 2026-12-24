#include "combo.h"
#define X(x) do{ P("%s -> ",#x); try{ P("%lld\n",(long long)(x)); }catch(CException*e){ P("throw %s\n",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }while(0)
#define S(x) do{ LPCWSTR v=(x); P("%s -> %ls\n",#x,v?v:L"NULL"); }while(0)
struct CB2:Combo{ DECLARE_SERIAL(CB2) public: CB2(){} CB2(UINT i,int m,DWORD s,int w):Combo(i,m,s,w){} };
IMPLEMENT_SERIAL(CB2,Combo,1)
struct Bar:CMFCToolBar{ CB2*Add(UINT id,DWORD st){ CB2 b(id,-1,st,100); InsertButton(b); return (CB2*)GetButton(GetCount()-1);} };
void St(){ X(CB2::GetCountAll(100)); X(CB2::GetCurSelAll(100)); S(CB2::GetItemAll(100)); S(CB2::GetItemAll(100,1)); S(CB2::GetItemAll(100,9)); X(CB2::GetItemDataAll(100)); X(CB2::GetItemDataAll(100,1)); X(CB2::GetItemDataAll(100,9)); X(CB2::GetItemDataPtrAll(100,1)); X(CB2::GetItemDataPtrAll(100)); S(CB2::GetTextAll(100)); }
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); 
 P("no bars\n"); X((INT_PTR)CB2::GetByCmd(100)); X((INT_PTR)CB2::GetByCmd(100,1)); St(); X(CB2::SelectItemAll(100,0)); X(CB2::SelectItemAll(100,L"a")); X(CB2::SelectItemAll(100,(DWORD_PTR)2));
 Bar a,b,n; a.Create(&h,WS_CHILD|WS_VISIBLE|CBRS_TOP,1001); b.Create(&h,WS_CHILD|WS_VISIBLE|CBRS_TOP,1002); a.SetWindowPos(0,0,0,400,40,SWP_NOZORDER); b.SetWindowPos(0,0,50,400,40,SWP_NOZORDER);
 CMFCToolBarButton pl(100,-1,L"plain"); a.InsertButton(pl); CB2*a1=a.Add(101,3); P("only plain\n"); X((INT_PTR)CB2::GetByCmd(100)); X(CB2::SelectItemAll(100,0)); X(CB2::GetCurSelAll(100));
 CB2*a2=a.Add(100,3),*b1=b.Add(100,2),*b2=b.Add(100,3); a.AdjustLayout(); b.AdjustLayout(); a2->m_dwdItemData=1;
 a.RemoveButton(0); P("empty combos\n"); St(); 
 int k=0; for(CB2*c:{a2,b1,b2}){ ++k; for(int i=0;i<k+1;++i){ CString s; s.Format(L"i%d",i); c->AddItem(s,10*k+i);} c->SelectItem(0,0); }
 auto who=[&](CMFCToolBarComboBoxButton*c){ P("  -> %s\n",c==a1?"a1":c==a2?"a2":c==b1?"b1":c==b2?"b2":c?"?":"null"); };
 who(CB2::GetByCmd(100)); who(CB2::GetByCmd(100,1)); who(CB2::GetByCmd(101)); who(CB2::GetByCmd(0)); who(CB2::GetByCmd((UINT)-1)); b2->m_pWndCombo->ShowWindow(SW_SHOW); ::SetFocus(b2->m_pWndCombo->m_hWnd); P("focus b2 %d\n",::GetFocus()==b2->m_pWndCombo->m_hWnd); who(CB2::GetByCmd(100,1)); who(CB2::GetByCmd(100,0)); who(CB2::GetByCmd(101,1)); h.SetFocus();
 St(); auto sel=[&]{ P("  a2 %d '%ls' b1 %d '%ls' b2 %d '%ls'\n",a2->m_iSelIndex,(LPCWSTR)a2->m_strEdit,b1->m_iSelIndex,(LPCWSTR)b1->m_strEdit,b2->m_iSelIndex,(LPCWSTR)b2->m_strEdit); }; sel(); for(CB2*c:{a2,b1,b2})c->log=true;
 X(CB2::SelectItemAll(100,1)); sel(); X(CB2::SelectItemAll(100,2)); sel(); X(CB2::SelectItemAll(100,3)); sel(); X(CB2::SelectItemAll(100,-1)); sel(); X(CB2::SelectItemAll(100,-1)); sel(); X(CB2::SelectItemAll(100,L"i1")); sel(); X(CB2::SelectItemAll(100,L"i3")); sel(); X(CB2::SelectItemAll(100,L"nn")); sel(); X(CB2::SelectItemAll(100,(DWORD_PTR)20)); sel(); X(CB2::SelectItemAll(100,(DWORD_PTR)99)); sel(); try{ X(CB2::SelectItemAll(100,(LPCWSTR)NULL)); }catch(CException*e){ puts("throw"); e->Delete(); } sel();
 St(); { CMFCToolBarButton q(100,-1,L"plain"); b.InsertButton(q); P("plain last\n"); for(CB2*c:{a2,b1,b2})c->log=false; X((INT_PTR)CB2::GetByCmd(100)); sel(); X(CB2::SelectItemAll(100,1)); sel(); X(CB2::SelectItemAll(100,L"i0")); sel(); X(CB2::GetCountAll(100)); X((INT_PTR)CB2::GetByCmd(100,1)); }
 Done(); }
