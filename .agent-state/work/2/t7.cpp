#include "mfs.h"
int main(){ World w; SetUnhandledExceptionFilter(Crash); logging=false; auto&c=w.c,&d=w.d; d.AttachToTabWnd(&c,DM_SHOW,TRUE,0); Pump(); auto*g=c.GetParentTabbedPane(); auto*t=g->GetUnderlyingWindow(); t->AutoDestroyWindow(FALSE); g->RemovePane(&c); printf("alive %d tabs %d\n",IsWindow(c.m_hWnd),t->GetTabsNum()); Done(); }
