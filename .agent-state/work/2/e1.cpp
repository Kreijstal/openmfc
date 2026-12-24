#include "pf.h"
int main(){ MakeMain(); PaneX*p=MakePane(100); F*f=MkP(p); 
 for(int r=0;r<4;r++){ p->SetControlBarStyle(r&1?AFX_CBRS_FLOAT|AFX_CBRS_AUTO_ROLLUP:AFX_CBRS_FLOAT); if(r==2) f->SetCaptionButtons(3); printf("r%d\n",r); f->M("0"); f->OnSetRollUpTimer(); f->M("set"); f->Btns(); f->OnKillRollUpTimer(); f->M("kill"); f->Btns(); f->OnSetRollUpTimer(); f->M("again"); f->SetRollUpTimer(); f->M("direct"); f->KillRollupTimer(); f->M("dkill"); f->Btns(); for(int k=0;k<8;k++){ f->m_bRolledUp=k&1; f->m_bPinned=k&2; f->m_nRollTimerID=k&4; printf("%d",f->IsRollUp()); } f->m_bPinned=f->m_bRolledUp=0; f->m_nRollTimerID=0; puts(""); }
 END; }
