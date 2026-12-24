#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::msgs=true;
 puts("caption"); { Quiet q; b.ShowPane(0,0,0); Pump(); } f->SetWindowText(L"x"); printf("'%ls'\n",(LPCWSTR)f->GetCaptionText()); f->SetWindowText(L""); printf("'%ls'\n",(LPCWSTR)f->GetCaptionText()); { Quiet q; a.ShowPane(0,0,0); Pump();} f->SetWindowText(L"y"); printf("'%ls'\n",(LPCWSTR)f->GetCaptionText());
 puts("show a"); a.ShowPane(1,0,0); Pump(); puts("hide a"); a.ShowPane(0,0,0); Pump(); puts("show both"); a.ShowPane(1,0,0); b.ShowPane(1,0,0); Pump();
 puts("remove hidden b"); { Quiet q; b.ShowPane(0,0,0); Pump(); } f->RemovePane(&b,FALSE,TRUE); Pump(); w.Show(); puts("again"); f->RemovePane(&b,FALSE,FALSE); Pump();
 puts("AddPane a existing"); f->AddPane(&a); w.Show();
 puts("remove a, nodelay TRUE"); f->RemovePane(&a,FALSE,TRUE); puts("pump"); Pump(); printf("alive %d\n",Alive(f)); w.Show();
 if(Alive(f)){ puts("AddPane a again"); f->AddPane(&a); Pump(); w.Show(); puts("remove a, FALSE"); f->RemovePane(&a,FALSE,FALSE); puts("pump"); Pump(); printf("alive %d\n",Alive(f)); }
 if(Alive(f)) { puts("AddPane a again"); f->AddPane(&a); Pump(); w.Show(); puts("remove a, TRUE FALSE"); f->RemovePane(&a,TRUE,FALSE); puts("pump"); Pump(); printf("alive %d\n",Alive(f)); }
 Done(); }
