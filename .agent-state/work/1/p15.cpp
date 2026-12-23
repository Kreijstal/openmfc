#define NOPOS
#include "h.h"
struct K:FP{ K(const char*s):FP(s){} 
 BOOL Create(LPCTSTR c,DWORD s,const RECT&r,CWnd*p,UINT i,DWORD b,CCreateContext*x) override { L("Create %ls %lx %s %u %lx",c?c:L"null",s,R(&r).c_str(),i,b); In q; BOOL z=CPane::Create(c,s,r,p,i,b,x); L("-> %d",z); return z; }
 BOOL CreateEx(DWORD e,LPCTSTR c,DWORD s,const RECT&r,CWnd*p,UINT i,DWORD b,CCreateContext*x) override { L("CreateEx %lx %ls %lx %s %u %lx",e,c?c:L"null",s,R(&r).c_str(),i,b); In q; BOOL z=CPane::CreateEx(e,c,s,r,p,i,b,x); L("-> %d",z); return z; }
 BOOL CreateEx(DWORD e,LPCTSTR c,LPCTSTR w,DWORD s,const RECT&r,CWnd*p,UINT i,DWORD b,CCreateContext*x) override { L("BCreateEx %lx %d %ls %lx %s %u %lx",e,c!=0,w?w:L"null",s,R(&r).c_str(),i,b); In q; BOOL z=CPane::CBasePane::CreateEx(e,c,w,s,r,p,i,b,x); L("-> %d",z); return z; }
 BOOL PreCreateWindow(CREATESTRUCT&c) override { wchar_t k[200]=L""; if((ULONG_PTR)c.lpszClass>0xffff) lstrcpynW(k,c.lpszClass,200); L("pre %lx %lx '%ls' %d,%d %dx%d",c.style,c.dwExStyle,k,c.x,c.y,c.cx,c.cy); BOOL r=CPane::PreCreateWindow(c); L("pre %lx %lx",c.style,c.dwExStyle); return r; }
 void Info(){ wchar_t c[100]=L"none"; WNDCLASSW w{}; if(m_hWnd){ GetClassNameW(m_hWnd,c,100); GetClassInfoW(AfxGetInstanceHandle(),c,&w);} printf("class %.12ls style %x brush %d cursor %d ws %lx ex %lx\n",c,w.style,w.hbrBackground!=0,w.hCursor!=0,GetStyle0(),m_hWnd?GetExStyle():0); if(m_hWnd){ g_log=0; Dump("made"); g_log=1;} } };
BEGIN
  g_log=0; Frame f; f.Make(); f.Names(); g_log=1; int id=200;
  { K a("a"); T(a.Create(NULL,WS_CHILD|WS_VISIBLE|CBRS_TOP,CRect(5,6,70,30),&f,id++,9,0)) a.Info(); printf("again\n"); T(printf("%d\n",a.Create(NULL,WS_CHILD,CRect(1,1,9,9),&f,id++,9,0))) }
  { K a("a"); T(a.CreateEx(WS_EX_CLIENTEDGE,NULL,WS_CHILD|CBRS_LEFT|CBRS_GRIPPER,CRect(5,6,5,6),&f,id++,3,0)) a.Info(); }
  { K a("a"); T(a.Create(L"STATIC",WS_CHILD,CRect(50,60,5,6),&f,id++,0,0)) a.Info(); }

  { K a("a"); T(a.Create(NULL,WS_CHILD,CRect(5,6,7,8),NULL,id++,0,0)) a.Info(); }

  { CWnd plain; plain.CreateEx(0,L"STATIC",L"",WS_POPUP,CRect(0,0,99,99),NULL,0); K a("a"); T(a.CreateEx(0,NULL,WS_CHILD|WS_VISIBLE,CRect(5,6,7,8),&plain,id++,0,0)) a.Info(); }
  { K a("a"); SetCursorPos(150,160); g_log=0; a.Create(NULL,WS_CHILD|WS_VISIBLE|CBRS_TOP,CRect(5,6,70,30),&f,id++,9,0); g_log=1; for(int b:{1,0,1}){ T(a.EnterDragMode(b)) printf("cap %d %d hot %ld,%ld chs %ld,%ld imm %s dis %d\n",GetCapture()==a.m_hWnd,a.m_bCaptured,a.m_dragFrameImpl.m_ptHot.x,a.m_dragFrameImpl.m_ptHot.y,a.m_ptClientHotSpot.x,a.m_ptClientHotSpot.y,R(a.m_rectDragImmediate).c_str(),a.m_bDisableChangeHot); a.m_ptClientHotSpot=CPoint(2,2); SetCursorPos(170,190);} T(a.OnContinueMoving()) printf("chs %ld,%ld\n",a.m_ptClientHotSpot.x,a.m_ptClientHotSpot.y); a.SendMessage(WM_CANCELMODE); }
  puts("end"); END; }
