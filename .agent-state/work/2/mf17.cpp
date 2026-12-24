#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::extra=true; 
 puts("GetPane"); f->GetPane(); puts("GetFirst"); f->GetFirstVisiblePane(); puts("cap"); f->GetCaptionText(); { Quiet q; b.ShowWindow(SW_HIDE);} f->GetCaptionText(); puts("GetPane 1 hidden"); f->GetPane(); { Quiet q; b.ShowWindow(SW_SHOWNA);} 
 puts("onshow"); f->OnShowPane(&a,TRUE); f->OnShowPane(&a,FALSE); puts("check"); f->CheckGripperVisibility(); puts("roll"); f->OnSetRollUpTimer(); f->OnKillRollUpTimer(); puts("canbe"); f->CanBeDockedToPane(&d); puts("store"); f->StoreRecentDockSiteInfo(&a); f->SaveRecentFloatingState(); puts("recalc"); f->OnPaneRecalcLayout(); puts("focus"); f->SendMessage(WM_SETFOCUS); puts("idle"); f->SendMessage(WM_IDLEUPDATECMDUI,TRUE); puts("dbl"); f->OnDockToRecentPos(); 
 puts("add"); f->AddPane(&a); f->RemovePane(&a); puts("checkempty"); f->SendMessage(AFX_WM_CHECKEMPTYMINIFRAME); puts("minmax"); MINMAXINFO m{}; f->SendMessage(WM_GETMINMAXINFO,0,(LPARAM)&m); puts("close"); f->SendMessage(WM_CLOSE);
 Done(); }
