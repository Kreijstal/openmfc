#include <afxwin.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#define APPBASE CWinAppEx
#define APPBODY App(){SetRegistryKey(L"omfcprobe");}

#include "ed.h"
#include "res.h"
static HWND own; struct CM:CContextMenuManager{ virtual BOOL ShowPopupMenu(UINT id,int x,int y,CWnd*o,BOOL b){ printf(" CM.Show(id %d %d,%d own%d %d)",id,x,y,o==0?0:o->GetSafeHwnd()==own?1:2,b); return FALSE;} virtual CMFCPopupMenu* ShowPopupMenu(HMENU h,int x,int y,CWnd*o,BOOL a,BOOL b,BOOL c){ printf(" CM.Show(h items%d type%d %d,%d own%s %d%d%d)",GetMenuItemCount(h),h?GetMenuItemID(h,0):0,x,y,!o?"null":o->GetSafeHwnd()==own?"edit":o->GetSafeHwnd()==theApp.m_pMainWnd->m_hWnd?"frame":o->GetSafeHwnd()==::GetParent(own)?"parent":o->GetSafeHwnd()==::GetParent(::GetParent(own))?"grand":"other",a,b,c); return 0;} virtual UINT TrackPopupMenu(HMENU h,int x,int y,CWnd*o,BOOL r){ printf(" CM.Track(%d,%d %d)",x,y,r); return 0;} };
static std::vector<BYTE> Mn(){ std::vector<WORD> v={0,0, 0x90,'P','o',0, 0,40001,'a',0, 0x80,40002,'b',0 }; return std::vector<BYTE>((BYTE*)v.data(),(BYTE*)(v.data()+v.size())); }
static VOID CALLBACK Tm(HWND h,UINT,UINT_PTR id,DWORD){ GUITHREADINFO g{sizeof g}; GetGUIThreadInfo(GetCurrentThreadId(),&g); HWND w=::FindWindowW(L"#32768",0); if(!w)return; HMENU m=(HMENU)::SendMessage(w,0x1e1,0,0); RECT r; ::GetWindowRect(w,&r); printf(" [popup items%d first%d owner%s at %d,%d-%d]",GetMenuItemCount(m),GetMenuItemID(m,0),!g.hwndMenuOwner?"null":g.hwndMenuOwner==::GetParent(own)?"bar":g.hwndMenuOwner==own?"edit":g.hwndMenuOwner==theApp.m_pMainWnd->m_hWnd?"frame":"other",r.left,r.top,r.right); WCHAR cn[99]=L"";::GetClassNameW(g.hwndMenuOwner,cn,99);printf("own %S isparent %d %d",wcsncmp(cn,L"Afx",3)?cn:L"Afx",g.hwndMenuOwner==::GetParent(::GetParent(own)),g.hwndMenuOwner==::GetTopWindow(theApp.m_pMainWnd->m_hWnd)); EndMenu(); }
int main(){ START AfxOleInit(); Res rs; rs.Add(RT_MENU,MAKEINTRESOURCEW(300),Mn()); HMODULE hm=rs.Load(); printf("mod %d menu %d\n",hm!=0,LoadMenuW(hm,MAKEINTRESOURCEW(300))!=0);puts("a");  puts("a2"); Fr*f=new FL; theApp.m_pMainWnd=f; f->ShowWindow(SW_SHOW);puts("b"); TL*t=new TL; t->Create(f,WS_CHILD|WS_VISIBLE|CBRS_TOP,77);puts("c"); CBB c(500,CBS_DROPDOWN|WS_CHILD|WS_VISIBLE); t->InsertButton(c);puts("d"); f->RecalcLayout(); CBB*b=(CBB*)t->GetButton(0); ED*e=(ED*)b->m_pWndEdit;
 AfxSetResourceHandle(hm); own=e->m_hWnd; ::SetTimer(0,0,150,Tm); for(int pass=0;pass<2;pass++){ if(pass){ CM*m=new CM; printf("appmgr %d\n",theApp.GetContextMenuManager()==m);} printf("== pass %d\n",pass);
  for(UINT id:{0u,300u,301u}){ b->m_uiMenuResID=id; if(id==0&&1){continue;} L_("id %d",id) e->OnContextMenu(f,CPoint(33,44)); E_ L_("id %d key",id) e->OnContextMenu(e,CPoint(-1,-1)); E_ if(0){L_("null wnd") e->OnContextMenu(0,CPoint(5,-6)); E_} L_("again edit") e->OnContextMenu(e,CPoint(33,44)); E_ L_("again frame") e->OnContextMenu(f,CPoint(33,44)); E_ } }
 { e->SetOwner(f); b->m_uiMenuResID=300; L_("owner=frame") e->OnContextMenu(e,CPoint(1,2)); E_ L_("wnd combo") e->OnContextMenu(b->m_pWndCombo,CPoint(1,2)); E_ L_("wnd bar") e->OnContextMenu(t,CPoint(1,2)); E_ }
 DONE }
