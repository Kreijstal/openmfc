#include "plog2.h"
#include <oleacc.h>
App app; struct W:CWnd{ HRESULT CreateAccessibleProxy(WPARAM w,LPARAM l,LRESULT*r)override{ HRESULT h=CWnd::CreateAccessibleProxy(w,l,r); P("CreateAccessibleProxy %lx res %lx",h,(long)*r); return h;} };
int main(){ INIT(); W w; w.CreateEx(0,AfxRegisterWndClass(0),L"Input",WS_OVERLAPPEDWINDOW,0,0,99,99,0,0);
 for(int com=0;com<2;com++){ if(com) ::CoInitialize(0); for(int en=0;en<2;en++){ if(en) w.EnableActiveAccessibility(); P("## com %d en %d",com,en); for(long id:{(long)OBJID_CLIENT,(long)OBJID_WINDOW,(long)OBJID_MENU}){ LRESULT r=w.SendMessage(WM_GETOBJECT,0,id); P("%lx -> %s",id,r==0?"0":r<0||r>0x7fffffff?"error":"object"); IAccessible*a=0; P("from window %lx",::AccessibleObjectFromWindow(w,id,IID_IAccessible,(void**)&a)); if(a) a->Release(); } } }
 DONE(); }
