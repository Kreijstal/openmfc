#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; w.Show(); CString t; f->GetWindowText(t); printf("text '%ls'\n",(LPCWSTR)t);
 puts("set text"); f->SetWindowText(L"title"); printf("cap '%ls'\n",(LPCWSTR)f->GetCaptionText()); f->SetWindowText(L""); printf("cap '%ls'\n",(LPCWSTR)f->GetCaptionText());
 puts("hide a"); a.ShowPane(FALSE,FALSE,FALSE); Pump(); w.Show();
 puts("hide b delay"); b.ShowPane(FALSE,TRUE,FALSE); Pump(); w.Show(); 
 puts("show a delay"); a.ShowPane(TRUE,TRUE,FALSE); Pump(); w.Show(); 
 puts("show b"); b.ShowPane(TRUE,FALSE,FALSE); Pump(); w.Show();
 puts("onshowpane direct 0"); f->OnShowPane(0,TRUE); f->OnShowPane(0,FALSE); puts("onshowpane other"); f->OnShowPane(&d,TRUE); f->OnShowPane(&d,FALSE); Pump(); w.Show();
 puts("direct a FALSE while visible"); f->OnShowPane(&a,FALSE); Pump(); w.Show(); f->OnShowPane(&a,TRUE);
 puts("win hidden panes, onshow"); a.ShowWindow(SW_HIDE); b.ShowWindow(SW_HIDE); f->OnShowPane(&a,FALSE); w.Show(); a.ShowWindow(SW_SHOWNA); f->OnShowPane(&a,TRUE); w.Show(); b.ShowWindow(SW_SHOWNA); f->OnPaneRecalcLayout(); w.Show();
 puts("size"); f->SetWindowPos(0,0,0,200,240,SWP_NOMOVE|SWP_NOZORDER); Pump(); w.Show();
 puts("sizing"); CRect r(300,100,520,360); f->SendMessage(WM_SIZING,WMSZ_BOTTOM,(LPARAM)&r); printf("%s\n",R(r).c_str());
 puts("minmax"); a.minx=70;b.miny=60; MINMAXINFO m{}; f->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("%ld %ld max %ld\n",m.ptMinTrackSize.x,m.ptMinTrackSize.y,m.ptMaxTrackSize.x);
 { MINMAXINFO m; memset(&m,0,sizeof m); m.ptMinTrackSize={500,500}; Pane::m_bHandleMinSize; for(BOOL h:{TRUE,FALSE}){ CPane::m_bHandleMinSize=h; m.ptMinTrackSize={500,500}; f->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("handle %d: %ld %ld\n",h,m.ptMinTrackSize.x,m.ptMinTrackSize.y);} }
 puts("adjustpaneframes"); f->AdjustPaneFrames(); puts("grip"); f->CheckGripperVisibility(); puts("recalc"); f->OnPaneRecalcLayout(); puts("removenonvalid"); f->RemoveNonValidPanes(); puts("roll"); f->OnSetRollUpTimer(); printf("%u\n",f->m_nRollTimerID); f->OnKillRollUpTimer();
 puts("savefloat"); a.m_recentDockInfo.m_rectRecentFloatingRect.SetRectEmpty(); f->SaveRecentFloatingState(); printf("%s %s\n",R(a.m_recentDockInfo.m_rectRecentFloatingRect).c_str(),R(b.m_recentDockInfo.m_rectRecentFloatingRect).c_str());
 puts("focus a"); a.SetFocus(); printf("%s last %s\n",H(::GetFocus()).c_str(),H(f->m_hWndLastFocused).c_str()); f->SetFocus(); printf("%s last %s\n",H(::GetFocus()).c_str(),H(f->m_hWndLastFocused).c_str()); f->m_hWndLastFocused=0; f->SendMessage(WM_SETFOCUS); printf("%s last %s\n",H(::GetFocus()).c_str(),H(f->m_hWndLastFocused).c_str()); 
  f->m_hWndLastFocused=b.m_hWnd; w.fr.SetFocus(); f->SendMessage(WM_SETFOCUS); printf("%s last %s\n",H(::GetFocus()).c_str(),H(f->m_hWndLastFocused).c_str());
 puts("dblclk client"); f->SendMessage(WM_LBUTTONDBLCLK,0,MAKELPARAM(3,3)); Pump(); if(!Alive(f))puts("gone"); w.Show();
 Done(); }
