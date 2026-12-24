#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::msgs=Pane::msgs=true;
 puts("adjust"); f->AdjustPaneFrames(); puts("idle1"); f->SendMessage(WM_IDLEUPDATECMDUI,TRUE); puts("idle0"); f->SendMessage(WM_IDLEUPDATECMDUI,FALSE); b.ShowWindow(SW_HIDE); puts("idle hidden"); f->SendMessage(WM_IDLEUPDATECMDUI,TRUE); f->AdjustPaneFrames(); b.ShowWindow(SW_SHOWNA);
 puts("recalc"); f->OnPaneRecalcLayout(); puts("recalc again"); f->OnPaneRecalcLayout(); puts("focus"); w.fr.SetFocus(); f->SetFocus(); puts("grip"); f->CheckGripperVisibility();
 puts("shrink to 0"); f->SetWindowPos(0,0,0,300,26,SWP_NOMOVE|SWP_NOZORDER); w.Show(); f->SetWindowPos(0,0,0,300,300,SWP_NOMOVE|SWP_NOZORDER); w.Show(); puts("dialog"); Done(); }
