#include <vector>
#include "mdi.h"
struct FF : Frame {};
void St(Frame& f){ CMDIChildWnd* c=f.MDIGetActive(); CString t; if(c)c->GetWindowText(t); L("   active %ls",(LPCWSTR)t); }
START { FF f; f.Open(TRUE,1000,700); CMDITabInfo i; f.EnableMDITabbedGroups(TRUE,i);
 for (int k=0;k<4;++k){CString t; t.Format(L"D%d",k); (new Child("d"))->Open(f,t);} Upd(f);
 AreaX* a=AreaOf(f); a->MDITabNewGroup(TRUE); Upd(f); St(f);
 CMFCTabCtrl* t=G(f,0); CRect r; t->GetTabsRect(r); CRect c; t->GetClientRect(c);
 int y=TabMid(t,0).y;
 Mouse(t,WM_LBUTTONDOWN,CPoint(c.right-60,y)); Mouse(t,WM_LBUTTONUP,CPoint(c.right-60,y),0); Upd(f); L("empty strip"); St(f);
 t=G(f,1); Mouse(t,WM_LBUTTONDOWN,CPoint(3,3)); Mouse(t,WM_LBUTTONUP,CPoint(3,3),0); Upd(f); L("border"); St(f);
 t=G(f,0); Mouse(t,WM_LBUTTONDOWN,CPoint(1,1)); Mouse(t,WM_LBUTTONUP,CPoint(1,1),0); Upd(f); L("corner"); St(f);
 while (CWnd* c = f.MDIGetActive()) c->DestroyWindow(); f.DestroyWindow(); } FINISH
