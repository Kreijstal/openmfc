#pragma once
#include "btn.h"
static bool lg=false; static CStringW prm=L"Prompt";
struct ED; 
struct CBB:CMFCToolBarComboBoxButton{ typedef CMFCToolBarComboBoxButton Q; DECLARE_DYNCREATE(CBB) CBB(){} CBB(UINT id,DWORD st):Q(id,1,st,120){} using Q::m_pWndEdit;using Q::m_pWndCombo;using Q::m_strEdit;using Q::m_bIsHotEdit;using Q::m_rectCombo;using Q::m_uiMenuResID;using Q::SetHotEdit; int nc=1; int base=1;
 virtual BOOL NotifyCommand(int c){ if(lg)printf(" Notify(%d)",c); int r=base?Q::NotifyCommand(c):nc; if(lg)printf("=%d",r); return r;} virtual CString GetPrompt()const{ if(lg)printf(" GetPrompt"); return prm;} virtual HWND GetHwnd(){ if(lg)printf(" GetHwnd"); return Q::GetHwnd();} virtual CMFCToolBarComboBoxEdit* CreateEdit(CWnd*p,const CRect&r,DWORD s); virtual void CopyFrom(const CMFCToolBarButton&s){Q::CopyFrom(s);} };
struct ED:CMFCToolBarComboBoxEdit{ typedef CMFCToolBarComboBoxEdit Q; ED(CMFCToolBarComboBoxButton&c):Q(c){} using Q::m_combo; using Q::m_bTracked; using Q::OnSetFocus;using Q::OnKillFocus;using Q::OnChange;using Q::OnMouseMove;using Q::OnContextMenu;using Q::OnPaint;using Q::OnMouseLeave; virtual LRESULT DefWindowProc(UINT m,WPARAM w,LPARAM l){ if(lg&&m!=WM_GETTEXT&&m!=WM_GETTEXTLENGTH&&m!=WM_NCHITTEST&&m!=WM_SETCURSOR)printf(" [def %x]",m); return Q::DefWindowProc(m,w,l);} };
CMFCToolBarComboBoxEdit* CBB::CreateEdit(CWnd*p,const CRect&r,DWORD s){ ED*e=new ED(*this); if(lg)printf(" CreateEdit %lx",s); if(!e->Create(s,r,p,m_nID)){delete e;return 0;} return e; }
IMPLEMENT_DYNCREATE(CBB,CMFCToolBarComboBoxButton)
struct TL:TB{ virtual BOOL OnCommand(WPARAM w,LPARAM l){ if(lg)printf(" TBcmd(%d:%d %d)",LOWORD(w),HIWORD(w),l!=0); return TB::OnCommand(w,l);} };
struct FL:Fr{ virtual BOOL OnCommand(WPARAM w,LPARAM l){ if(lg)printf(" FRcmd(%d:%d %d)",LOWORD(w),HIWORD(w),l!=0); return Fr::OnCommand(w,l);} virtual BOOL OnCmdMsg(UINT id,int c,void*x,AFX_CMDHANDLERINFO*h){ if(lg&&id==500&&c!=CN_UPDATE_COMMAND_UI)printf(" FRmsg(%d:%d)",id,c); return Fr::OnCmdMsg(id,c,x,h);} };
#define L_(...) { printf(__VA_ARGS__); lg=true; }
#define E_ { lg=false; puts(""); }
