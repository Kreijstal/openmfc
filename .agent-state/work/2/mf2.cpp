#include "mfs.h"
int main(){ World w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.Float(a,CRect(300,100,600,400)); MF*g=w.Float(b,CRect(620,100,800,300)); 
 puts("b.DockToWindow(a)"); printf("%d\n",b.DockToWindow(&a,CBRS_ALIGN_BOTTOM)); Pump(); Show(f,{&a,&b}); printf("frames %d %d\n",w.fr.m().m_lstMiniFrames.GetCount(),MF::last==g);
 MF*h=w.Float(c,CRect(620,320,800,500)); 
 puts("AddRecent c"); printf("%d\n",f->AddRecentPane(&c)); Pump(); Show(f,{&a,&b,&c});
 puts("Insert via container c"); printf("%d\n",c.DockToWindow(&b,CBRS_ALIGN_RIGHT,CRect(0,0,50,50))); Pump(); Show(f,{&a,&b,&c});
 puts("hide b"); b.ShowPane(FALSE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&c});
 puts("hide c"); c.ShowPane(FALSE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&c});
 puts("show c"); c.ShowPane(TRUE,FALSE,FALSE); Pump(); Show(f,{&a,&b,&c});
 puts("show b"); b.ShowPane(TRUE,FALSE,TRUE); Pump(); Show(f,{&a,&b,&c});
 puts("minmax"); MINMAXINFO m{}; f->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); printf("%ld %ld max %ld\n",m.ptMinTrackSize.x,m.ptMinTrackSize.y,m.ptMaxTrackSize.x);
 puts("points"); { CBasePane*p; for(CPoint pt:{CPoint(310,140),CPoint(310,390),CPoint(590,390),CPoint(302,102),CPoint(450,110),CPoint(100,100),CPoint(298,200)}) for(int s:{0,5,30}) for(int v:{0,1}) p=f->PaneFromPoint(pt,s,v); }
 b.ShowWindow(SW_HIDE); { for(CPoint pt:{CPoint(310,390),CPoint(590,390),CPoint(450,110)}) for(int v:{0,1}) f->PaneFromPoint(pt,5,v); } b.ShowWindow(SW_SHOWNA);
 puts("canbedocked"); for(Pane*p:{&a,&b,&c,&d}) f->CanBeDockedToPane(p); f->CanBeDockedToPane(0); d.accept=0; f->CanBeDockedToPane(&d); d.accept=1; a.accept=0; f->CanBeDockedToPane(&d); a.accept=1;
 puts("store recent"); f->StoreRecentDockSiteInfo(&b); printf("%d pct %d left %d tab\n",b.m_recentDockInfo.m_recentMiniFrameInfo.m_pRecentBarContainer!=0,b.m_recentDockInfo.m_recentMiniFrameInfo.m_nRecentPercent,b.m_recentDockInfo.m_recentMiniFrameInfo.m_bIsRecentLeftBar);
 puts("remove b"); f->RemovePane(&b); Pump(); Show(f,{&a,&b,&c});
 puts("addrecent b"); printf("%d\n",f->AddRecentPane(&b)); Pump(); Show(f,{&a,&b,&c});
 puts("adjustframes"); f->AdjustPaneFrames(); 
 puts("grippers"); f->CheckGripperVisibility(); 
 puts("recalc"); f->OnPaneRecalcLayout();
 puts("removeinvalid"); f->RemoveNonValidPanes();
 puts("rollup"); f->OnSetRollUpTimer(); f->OnKillRollUpTimer(); printf("timer %u\n",f->m_nRollTimerID);
 puts("savefloat"); f->SaveRecentFloatingState();
 puts("replace b by d"); f->ReplacePane(&b,&d); Pump(); Show(f,{&a,&b,&c,&d});
 puts("insertpane"); printf("%d\n",f->InsertPane(&b,&a,TRUE)); Pump(); Show(f,{&a,&b,&c,&d});
 puts("destroy frame"); HWND hw=f->m_hWnd; f->DestroyWindow(); printf("alive %d %d %d\n",IsWindow(hw),IsWindow(a.m_hWnd),IsWindow(b.m_hWnd));
 Done(); }
