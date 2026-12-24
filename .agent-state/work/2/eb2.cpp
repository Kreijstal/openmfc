#include "ebx.h"
int main(){
  Frame* f=Start();
  Bar bar; bar.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,501); 
  B& a=*new B(5,0,ES_AUTOHSCROLL,90); a.m_strContents=L"text"; bar.InsertButton(&a); bar.AdjustLayout(); f->DockPane(&bar); f->RecalcLayout(); Pump();
  f->log=true;
  a.log=1;
  P("same contents, other window text"); a.m_bChangingText=1; a.m_pWndEdit->SetWindowText(L"other"); a.m_bChangingText=0; a.m_strContents=L"abc"; a.SetContents(L"abc"); a.D("x");
  P("other contents same window text"); a.m_strContents=L"zzz"; a.SetContents(L"other"); a.D("x");
  P("empty"); a.SetContents(L""); a.D("x");
  P("equal upd"); P("%d",a.NotifyCommand(EN_UPDATE));
  P("wm_command direct"); for(int c:{EN_SETFOCUS,EN_KILLFOCUS,EN_CHANGE,EN_UPDATE,EN_MAXTEXT,0,EN_HSCROLL}) { a.m_strContents=L"q"; P("-> %lx",(long)bar.SendMessage(WM_COMMAND,MAKEWPARAM(5,c),(LPARAM)a.m_pWndEdit->m_hWnd)); }
  P("type"); a.m_pWndEdit->SetFocus(); Pump(); P("foc hot %d",a.m_bIsHotEdit); a.m_pWndEdit->SendMessage(WM_CHAR,'a',1); Pump(); a.m_pWndEdit->SendMessage(WM_KEYDOWN,VK_RETURN,1); a.D("typed"); P("enter"); a.m_pWndEdit->SendMessage(WM_CHAR,VK_RETURN,1); 
  { MSG m{a.m_pWndEdit->m_hWnd,WM_KEYDOWN,VK_RETURN,1}; P("pretr %d",a.m_pWndEdit->PreTranslateMessage(&m)); P("bar pretr %d",((CWnd&)bar).PreTranslateMessage(&m)); }
  f->SetFocus(); Pump();
  P("class %s",a.m_pWndEdit->GetRuntimeClass()->m_lpszClassName);
  // sync
  Bar bar2; bar2.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,502); B& b=*new B(5,0,ES_AUTOHSCROLL,70); bar2.InsertButton(&b); bar2.InsertButton(new CMFCToolBarButton(5,1)); bar2.AdjustLayout(); f->DockPane(&bar2);
  B& z=*new B(5,0,ES_AUTOHSCROLL,50); bar2.InsertButton(&z); B& y=*new B(6,0,ES_AUTOHSCROLL,50); bar2.InsertButton(&y); bar2.AdjustLayout();
  a.log=b.log=0; f->log=0;
  P("sync by typing a"); a.log=b.log=1; f->log=1; a.m_pWndEdit->SetWindowText(L"sync"); a.D("a"); b.D("b"); z.D("z");y.D("y");
  P("sync by setcontents b"); b.SetContents(L"two"); a.D("a"); b.D("b"); z.D("z");
  P("getbycmd a%d b%d z%d null%d",B::GetByCmd(5)==&a,B::GetByCmd(5)==&b,B::GetByCmd(5)==&z,B::GetByCmd(99)==0);
  P("all '%ls' '%ls' '%ls'",(LPCWSTR)B::GetContentsAll(5),(LPCWSTR)B::GetContentsAll(6),(LPCWSTR)B::GetContentsAll(99));
  P("setall"); P("%d",B::SetContentsAll(5,L"every")); a.D("a");b.D("b");z.D("z"); P("setall none %d",B::SetContentsAll(99,L"every")); 
  a.m_strContents=L"mem"; P("getall mem '%ls'",(LPCWSTR)B::GetContentsAll(5)); a.m_bChangingText=1; a.m_pWndEdit->SetWindowText(L"win"); a.m_bChangingText=0; P("getall win '%ls' mem '%ls'",(LPCWSTR)B::GetContentsAll(5),(LPCWSTR)a.m_strContents);
  P("setall again"); P("%d",B::SetContentsAll(5,L"every"));
  a.log=b.log=0; f->log=0;
  // plain button first
  { Bar b3; b3.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,503); b3.InsertButton(new CMFCToolBarButton(77,0)); auto* e=new B(77,0); b3.InsertButton(e); P("bycmd mixed %d set %d get '%ls'",B::GetByCmd(77)==e,B::SetContentsAll(77,L"m"),(LPCWSTR)B::GetContentsAll(77)); b3.DestroyWindow(); 
   Bar b4; b4.Create(f,AFX_DEFAULT_TOOLBAR_STYLE,504); b4.InsertButton(new CMFCToolBarButton(78,0)); P("bycmd plain only %d set %d get '%ls'",B::GetByCmd(78)==0,B::SetContentsAll(78,L"m"),(LPCWSTR)B::GetContentsAll(78)); b4.DestroyWindow(); }
  // Geometry
  P("geometry"); a.m_bTextBelow=1; a.m_strText=L"L"; for(CSize s:{CSize(40,13),CSize(40,0),CSize(40,20),CSize(20,7),CSize(0,0),CSize(90,16)}) for(CRect r:{CRect(10,5,100,27),CRect(10,5,100,45),CRect(10,5,100,60)}) for(int h=0;h<2;h++) { a.m_rect=r; a.m_sizeText=s; a.m_bHorz=h; a.OnShow(FALSE); CRect i0=a.GetInvalidateRect(); a.OnMove(); a.OnShow(TRUE); CRect i1=a.GetInvalidateRect(); P("ts %d,%d rc %s h%d hid %s vis %s win %s shown %d",s.cx,s.cy,R(r),h,R(i0),R(i1),R(In(&bar,a.m_pWndEdit->m_hWnd)),a.IsWindowVisible()); }
  a.m_strText=L""; a.m_sizeText=CSize(40,13); P("no text inv %s",R(a.GetInvalidateRect())); a.m_bHorz=1; P("no text inv %s",R(a.GetInvalidateRect())); a.m_strText=L"L"; a.m_bTextBelow=0; P("not below inv %s",R(a.GetInvalidateRect()));
  { CClientDC dc(f); B x(5,0); x.m_bTextBelow=1; x.m_strText=L"Label text"; for(int w=55;w<80;w++){ x.m_iWidth=w; SIZE s=x.OnCalculateSize(&dc,CSize(23,22),1); std::printf("%d:%d,%d,%d,%d ",w,s.cx,s.cy,x.m_sizeText.cx,x.m_sizeText.cy);} CRect r(0,0,100,100); dc.DrawText(L"Label text",r,DT_CALCRECT); P("\nreal %s",R(r)); x.m_strText=L"";x.m_iWidth=100; x.OnCalculateSize(&dc,CSize(23,22),1); P("empty %d,%d",x.m_sizeText.cx,x.m_sizeText.cy); x.m_strText=L"A\nB && &C"; SIZE s=x.OnCalculateSize(&dc,CSize(23,22),1); P("nl %d,%d,%d,%d",s.cx,s.cy,x.m_sizeText.cx,x.m_sizeText.cy); 
    P("no dc"); }
  // extra size, big default
  // hot invalidation
  bar.AdjustLayout(); a.m_bTextBelow=0; bar.AdjustLayout(); Pump(); bar.ValidateRect(nullptr); a.SetHotEdit(1); CRect u; bar.GetUpdateRect(u); P("hot upd %s border",R(u)); bar.ValidateRect(nullptr); a.SetHotEdit(1); u.SetRectEmpty(); bar.GetUpdateRect(u); P("hot same %s",R(u)); a.SetHotEdit(0); bar.GetUpdateRect(u); P("hot off %s",R(u));
  // ctlcolor
  { CClientDC dc(&bar); for(int d=0;d<2;d++) for(UINT c:{CTLCOLOR_EDIT,CTLCOLOR_STATIC,CTLCOLOR_LISTBOX}) for(int bg:{TRANSPARENT,OPAQUE}) { a.m_nStyle=d?TBBS_DISABLED:0; dc.SetTextColor(1);dc.SetBkColor(2);dc.SetBkMode(bg); HBRUSH h=a.OnCtlColor(&dc,c); P("ctl dis%d c%d: br win%d null%d text win%d gray%d %x bk win%d %x mode %d",d,c,h==(HBRUSH)afxGlobalData.brWindow.m_hObject,h==0,dc.GetTextColor()==afxGlobalData.clrWindowText,dc.GetTextColor()==afxGlobalData.clrGrayedText,dc.GetTextColor(),dc.GetBkColor()==afxGlobalData.clrWindow,dc.GetBkColor(),dc.GetBkMode()); } a.m_nStyle=0; }
  // acc
  { a.m_strText=L"Label"; for(int k=0;k<4;k++){ if(k==1)a.m_pWndEdit->SetFocus(); if(k==2) a.OnShow(FALSE); if(k==3) a.m_nStyle=TBBS_DISABLED; CAccessibilityData d; P("acc %d",a.SetACCData(&bar,d)); P("name '%ls' val '%ls' desc '%ls' help '%ls' key '%ls' def '%ls' role %x st %x hit %d rc %s",(LPCWSTR)d.m_strAccName,(LPCWSTR)d.m_strAccValue,(LPCWSTR)d.m_strDescription,(LPCWSTR)d.m_strAccHelp,(LPCWSTR)d.m_strAccKeys,(LPCWSTR)d.m_strAccDefAction,d.m_nAccRole,d.m_bAccState,d.m_nAccHit,R(d.m_rectAccLocation)); CMFCToolBarButton pb(5,0,L"Label"); CAccessibilityData e; e=d; } 
    B n(5,0); n.m_strContents=L"cc"; CAccessibilityData d; Try("acc",[&]{P("nowin %d",n.SetACCData(&bar,d));}); P("val '%ls' role %x st %x",(LPCWSTR)d.m_strAccValue,d.m_nAccRole,d.m_bAccState); }
  // tooltip
  { a.m_nStyle=0; a.OnShow(TRUE); CToolTipCtrl t; t.Create(f); CString s=L"Tip"; P("tip %d n%d '%ls'",a.OnUpdateToolTip(&bar,3,t,s),t.GetToolCount(),(LPCWSTR)s); TOOLINFO ti{sizeof ti}; wchar_t bu[99]=L""; ti.lpszText=bu; t.SendMessage(WM_USER+58,0,(LPARAM)&ti); P("ti fl %x id==wnd%d hwnd==bar%d '%ls'",ti.uFlags,(HWND)ti.uId==a.m_pWndEdit->m_hWnd,ti.hwnd==bar.m_hWnd,bu); a.OnShow(FALSE); P("tip hid %d %d",a.OnUpdateToolTip(&bar,3,t,s),t.GetToolCount()); a.OnShow(TRUE); B n(5,0); P("tip nowin %d",n.OnUpdateToolTip(&bar,3,t,s)); s=L""; P("tip empty %d",a.OnUpdateToolTip(&bar,3,t,s)); a.m_nStyle=TBBS_DISABLED; P("dis %d",a.OnUpdateToolTip(&bar,3,t,s)); a.m_nStyle=0; }
  // fonts
  { CFont big; big.CreatePointFont(200,L"Tahoma"); a.m_pWndEdit->SetFont(&big); CRect r=In(&bar,a.m_pWndEdit->m_hWnd); a.log=1; a.OnGlobalFontsChanged(); P("font reset %d, move %s %s",a.m_pWndEdit->GetFont()->m_hObject==afxGlobalData.fontRegular.m_hObject,R(r),R(In(&bar,a.m_pWndEdit->m_hWnd))); }
  // focus on click
  a.log=0; f->SetFocus(); P("click %d foc %d",a.OnClick(&bar,FALSE),GetFocus()==a.m_pWndEdit->m_hWnd);
  a.m_nStyle=TBBS_DISABLED; a.log=1; P("isEditable etc"); bar.OnUpdateCmdUI(f,TRUE); a.EnableWindow(1);
  Done();
}
