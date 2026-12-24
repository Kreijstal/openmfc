#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; MF*f=w.f; MF::msgs=true;
 puts("AddPane null"); f->AddPane(0); puts("AddPane toolbar"); CMFCToolBar tb; tb.Create(&w.fr); tb.SetWindowText(L"tb"); f->AddPane(&tb); w.Show();
  puts("remove other"); f->RemovePane(&d); puts("remove toolbar"); f->RemovePane(&tb); 
 puts("destroy a"); f->RemovePane(&a,TRUE,FALSE); Pump(); printf("window %d\n",IsWindow(a.m_hWnd)); ::Show(f,{&b,&d}); 
 puts("destroy b"); f->RemovePane(&b,TRUE,FALSE); Pump(); printf("window %d alive %d\n",IsWindow(b.m_hWnd),Alive(f)); Pump(); printf("window %d alive %d\n",IsWindow(b.m_hWnd),Alive(f));
 Done(); }
