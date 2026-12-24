#include "dv2.h"
int main(int c,char**v){ Start(); g_log=false; f=MakeFrame(700,500); p=MakePane(f,"p",101,200,300); Rtc(); g_log=true;
 p->EnableDocking(CBRS_ALIGN_ANY); L("%d",p->DockToFrameWindow(CBRS_ALIGN_LEFT)); Dv(p)->lm=true; Show(); L("al %lx",Dv(p)->CBasePane::GetCurrentAlignment()); L("recalc"); f->RecalcLayout(); Show(); L("adj"); f->AdjustDockingLayout(); Show(); L("mgr"); f->GetDockingManager()->RecalcLayout(); f->GetDockingManager()->AdjustDockingLayout(); Show(); End(); }
