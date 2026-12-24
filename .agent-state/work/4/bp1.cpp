#include "pch.h"
App app; Frame f; 
typedef LRESULT (*Fn)(CBasePane*,WPARAM,LPARAM);
struct BP:CPane{ using CBasePane::HandleInitDialog; void DoDataExchange(CDataExchange*d)override{P("DDX\n");} LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_INITDIALOG)P("Def\n"); return CPane::DefWindowProc(m,w,l);} void PostNcDestroy()override{} };
int main(){ Start(); f.Make(); BP p; p.Create(0,WS_CHILD|WS_VISIBLE|CBRS_TOP,CRect(0,0,9,9),&f,55); P("%d\n",(int)p.HandleInitDialog(0,0)); P("%d\n",(int)p.SendMessage(WM_INITDIALOG)); END; }
