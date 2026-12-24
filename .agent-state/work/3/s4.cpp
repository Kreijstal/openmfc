#include "combo.h"
struct Bar:CMFCToolBar{ Combo*Add(UINT id,DWORD st,const char*n){ Combo*b=new Combo(id,-1,st,100); b->nm=n; CMFCToolBar::InsertButton(b,-1); return b;} };
int main(){ Start(); Combo::SetFlatMode(0); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); Bar a,b; a.Create(&h,WS_CHILD|WS_VISIBLE|CBRS_TOP,1001); b.Create(&h,WS_CHILD|WS_VISIBLE|CBRS_TOP,1002); a.SetWindowPos(0,0,0,400,40,SWP_NOZORDER); b.SetWindowPos(0,0,50,400,40,SWP_NOZORDER);
 Combo*x=a.Add(100,3,"X"),*y=b.Add(100,2,"Y"),*z=b.Add(100,3,"Z"),*w=a.Add(100,2,"W"),*o=a.Add(101,3,"O"); a.AdjustLayout(); b.AdjustLayout(); Combo*all[]={x,y,z,w,o}; 
 for(auto c:all){ c->AddItem(L"one",1); c->AddItem(L"two",2);} z->RemoveAllItems(); z->AddItem(L"two",5); w->AddItem(L"three",3);
 int i=0; const char*nn[]={"Xc","Yc","Ye","Zc","Wc","We","Oc","a","b"}; HWND hh[]={x->m_pWndCombo->m_hWnd,y->m_pWndCombo->m_hWnd,y->m_pWndEdit->GetSafeHwnd(),z->m_pWndCombo->m_hWnd,w->m_pWndCombo->m_hWnd,w->m_pWndEdit->GetSafeHwnd(),o->m_pWndCombo->m_hWnd,a,b}; for(;i<9;++i)gNames[i]={hh[i],nn[i]}; Trace(*x,h); gCombo=gEdit=0; 
 auto sel=[&]{ for(auto c:all) P(" %s:%d,%d'%ls'",c->nm,c->m_iSelIndex,c->m_pWndCombo->GetCurSel(),(LPCWSTR)c->m_strEdit); P("\n"); };
 for(auto c:{x,y,w}) for(int n:{0,1,2,3,4,5,6,7,8,9,10}) { for(auto q:all){ q->log=false; q->m_pWndCombo->SetCurSel(0); q->m_iSelIndex=0; q->m_strEdit="s"; } c->m_pWndCombo->SetCurSel(c==w?2:1); if(c->m_pWndEdit){ ::SendMessage(c->m_pWndEdit->m_hWnd,WM_SETREDRAW,1,0); }
   for(auto q:all){ q->m_strEdit="s"; q->log=true;} h.UpdateWindow(); h.SetFocus(); P("== %s notify %d\n",c->nm,n); gTrace=1; int r=c->NotifyCommand(n); gTrace=0; P("%d",r); sel(); }
 puts("type"); for(auto q:all)q->m_strEdit="s"; gTrace=1; if(y->m_pWndEdit)y->m_pWndEdit->SetWindowText(L"tw"); gTrace=0; sel(); puts("select"); gTrace=1; y->SelectItem(0); gTrace=0; sel(); puts("settext"); gTrace=1; x->SetText(L"zz"); y->SetText(L"zz"); gTrace=0; sel();
 Done(); }
