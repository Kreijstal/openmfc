#include "tb.h"
#include "pix.h"
int main(){ CFrameWnd*f=Init(); f->ShowWindow(SW_SHOW); 
 for(DWORD al:std::vector<DWORD>{CBRS_ALIGN_TOP|CBRS_BORDER_ANY,CBRS_ALIGN_TOP|CBRS_BORDER_BOTTOM,CBRS_ALIGN_TOP|CBRS_BORDER_RIGHT}) { printf("### %x\n",al); TB t; t.CreateEx(f,0,WS_CHILD|WS_VISIBLE|al,CRect(2,3,4,5)); UINT ids[]={100,0,102}; t.SetButtons(ids,3); f->RecalcLayout(); Pix(t,"a",0); t.Hook(); gLog=1; printf("--grow\n"); t.SetWindowPos(0,0,0,150,40,SWP_NOZORDER); puts("-pump"); Pix(t,"x",0); puts("--shrink"); t.SetWindowPos(0,0,0,140,40,SWP_NOZORDER); puts("-pump"); Pix(t,"x",0);puts("--shrink y"); t.SetWindowPos(0,0,0,140,38,SWP_NOZORDER); puts("-pump"); Pix(t,"x",0); puts("--height"); t.SetHeight(60);  puts("-pump"); Pix(t,"height",0); gLog=0;t.DestroyWindow(); f->RecalcLayout(); }
 END; }
