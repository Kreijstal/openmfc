#include "sp.h"
App app;
struct Bar : CMFCToolBar { using CMFCToolBar::InsertButton; };
Frame* F; void W(const char*t,HWND h){ if(!h){P(" %s none",t);return;} RECT r; GetWindowRect(h,&r); char n[60]; GetClassNameA(h,n,60); CWnd*p=CWnd::FromHandlePermanent(::GetParent(h)); if(p)p->ScreenToClient(&r); P(" %s %s %s style %x ex %x id %d vis %d en %d font %d parent %s",t,n,Rc(r),GetWindowLong(h,GWL_STYLE),GetWindowLong(h,GWL_EXSTYLE),GetDlgCtrlID(h),IsWindowVisible(h),IsWindowEnabled(h),SendMessage(h,WM_GETFONT,0,0)!=0,p?p->GetRuntimeClass()->m_lpszClassName:"?"); }
void D(Sp&s){ bool o=on; on=false; P(" min %d max %d w %d style %x horz %d chg %d hot %d menu %d contents '%ls' rect %s",s.m_nMin,s.m_nMax,s.m_iWidth,s.m_dwStyle,s.m_bHorz,s.m_bChangingText,s.m_bIsHotEdit,s.m_uiMenuResID,(LPCWSTR)s.m_strContents,Rc(s.m_rect)); W("edit",s.m_pWndEdit->GetSafeHwnd()); W("spin",s.m_wndSpin.m_hWnd); if(s.m_wndSpin.m_hWnd){ int a,b; s.m_wndSpin.GetRange32(a,b); CWnd*c=s.m_wndSpin.GetBuddy(); P(" range %d %d buddy %d pos %d base %d",a,b,c&&c==s.m_pWndEdit,s.m_wndSpin.GetPos32(),s.m_wndSpin.GetBase()); } on=o; }
int main(){ Start(); 
 { Sp a; P("default id %d",a.m_nID); D(a); } { Sp a(7,2); P("id %d",a.m_nID); D(a); int x=1,y=2; a.GetRange(x,y); P("%d %d",x,y); a.SetRange(3,9); a.GetRange(x,y); P("%d %d",x,y); a.SetRange(9,3); D(a); a.Init(); D(a); a.SetRange(-2147483647-1,2147483647); D(a); 
   Sp b(8,1,0,33); b.SetRange(5,6); b.CopyFrom(a); D(b); CMFCToolBarEditBoxButton e(9,1); b.CopyFrom(e); D(b);
   P("a"); a.OnMove(); P("b");
 CMFCToolBarSpinEditBoxButton* o=(CMFCToolBarSpinEditBoxButton*)RUNTIME_CLASS(CMFCToolBarSpinEditBoxButton)->CreateObject(); o->GetRange(x,y); P("dyn %d %d",x,y); delete o; }
 F=new Frame; F->Create(0,L"x",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(50,50,650,450)); app.m_pMainWnd=F; SetCursorPos(700,700);
 Bar bar; bar.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,501); Sp* p=new Sp(5,3,ES_AUTOHSCROLL,80); p->SetRange(2,20); on=true; P("insert"); bar.InsertButton(p); D(*p); P("layout"); bar.AdjustLayout(); D(*p); Pump(); D(*p);
 CToolTipCtrl tip; tip.Create(F); CString s=L"tip text"; P("tooltip %d",p->OnUpdateToolTip(&bar,3,tip,s)); P("tools %d",tip.GetToolCount()); for(int i=0;i<tip.GetToolCount();++i){ wchar_t b[90]={}; TOOLINFO ti={sizeof ti}; ti.lpszText=b; tip.SendMessage(TTM_ENUMTOOLS,i,(LPARAM)&ti); P(" tool flags %x id %s wnd %s text '%ls' rect %s",ti.uFlags,(HWND)ti.uId==p->m_pWndEdit->m_hWnd?"edit":(HWND)ti.uId==p->m_wndSpin.m_hWnd?"spin":"other",ti.hwnd==bar.m_hWnd?"bar":ti.hwnd==p->m_wndSpin.m_hWnd?"spin":ti.hwnd==p->m_pWndEdit->m_hWnd?"edit":"other",b,Rc(ti.rect)); }
 CRect r(10,10,60,40); p->GetEditBorder(r); 
 P("range"); p->SetRange(4,8); D(*p); p->SetRange(8,4); D(*p); p->SetRange(-70000,100000); D(*p); p->SetRange(0,50);
 P("contents"); p->SetContents(L"12"); D(*p); p->m_wndSpin.SendMessage(UDM_SETPOS32,0,7); D(*p); p->m_wndSpin.SendMessage(WM_KEYDOWN,VK_UP,0); D(*p);
 CAccessibilityData d; P("acc %d '%ls' '%ls' role %d state %x",p->SetACCData(&bar,d),(LPCWSTR)d.m_strAccValue,(LPCWSTR)d.m_strAccName,d.m_nAccRole,d.m_bAccState);
 P("hide"); p->OnShow(FALSE); D(*p); P("show"); p->OnShow(TRUE); D(*p); P("OnShowEditbox"); p->OnShowEditbox(FALSE); D(*p); p->OnShowEditbox(TRUE); D(*p); 
 P("enable"); p->EnableWindow(FALSE); D(*p); p->EnableWindow(TRUE); P("size"); p->OnSize(120); D(*p); P("vertical"); p->m_bHorz=FALSE; p->OnMove(); D(*p); p->m_bHorz=TRUE; p->OnMove(); 
 P("rect"); p->SetRect(CRect(20,3,150,30)); D(*p); p->SetRect(CRect(20,3,30,30)); D(*p); p->SetRect(CRect(0,0,0,0)); D(*p); p->SetRect(CRect(20,3,150,30));
 P("style"); p->SetStyle(TBBS_DISABLED); D(*p); p->SetStyle(0); D(*p); P("fonts"); p->OnGlobalFontsChanged(); D(*p); P("parent 0"); p->OnChangeParentWnd(0); D(*p); P("parent"); p->OnChangeParentWnd(&bar); D(*p); P("same parent"); p->OnChangeParentWnd(&bar); D(*p); Bar b2; b2.Create(F,AFX_DEFAULT_TOOLBAR_STYLE,502); P("other parent"); p->OnChangeParentWnd(&b2); D(*p); p->OnChangeParentWnd(&bar);
 P("text label"); p->m_bText=TRUE; p->m_strText=L"Label"; bar.AdjustLayout(); D(*p); p->m_bTextBelow=TRUE; bar.AdjustLayout(); D(*p);
 P("CreateEdit again"); { HWND os=p->m_wndSpin.m_hWnd; CEdit* e=p->CreateEdit(&bar,CRect(5,5,80,25)); P(" returned %d same spin %d member %d",e!=0,os==p->m_wndSpin.m_hWnd,e==p->m_pWndEdit); D(*p); if(e)W("new",e->GetSafeHwnd()); }
 P("delete"); bar.RemoveAllButtons(); Stop(); }
