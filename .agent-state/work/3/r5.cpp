#include "rb.h"
struct F5:Fr{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(gLog)P("  F>%x %lx\n",m,(long)LOWORD(w)); if(gLog&&(m==WM_VKEYTOITEM||m==WM_COMPAREITEM||m==WM_CHARTOITEM||m==WM_DRAWITEM))return 7; return Fr::WindowProc(m,w,l);} 
 BOOL OnCmdMsg(UINT id,int c,void*e,AFX_CMDHANDLERINFO*h)override{ if(gLog)P("  F.cmdmsg %u %x\n",id,c); if(c==CN_UPDATE_COMMAND_UI&&id==55){ ((CCmdUI*)e)->Enable(FALSE); return TRUE;} return Fr::OnCmdMsg(id,c,e,h);} };
struct T5:TB{ INT_PTR OnToolHitTest(CPoint p,TOOLINFO*t)const override{ INT_PTR r=TB::OnToolHitTest(p,t); if(gLog)P("  tb.hit %d %d cb %d -> %d\n",p.x,p.y,t?t->cbSize:-1,(int)r); return r;} void OnUpdateCmdUI(CFrameWnd*f,BOOL b)override{ if(gLog)P("  tb.update\n"); TB::OnUpdateCmdUI(f,b);} void SetPaneAlignment(DWORD a)override{ if(gLog)P("  tb.align %lx\n",a); TB::SetPaneAlignment(a);} };
struct S5:CStatic{ INT_PTR OnToolHitTest(CPoint p,TOOLINFO*t)const override{ INT_PTR r=CStatic::OnToolHitTest(p,t); if(gLog)P("  st.hit %d %d -> %d\n",p.x,p.y,(int)r); return r;} };
struct SC:CScrollBar{};
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 F5*f=new F5; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 RB r; r.Create(f,RBS_BANDBORDERS,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|WS_CLIPCHILDREN|CBRS_TOP|CBRS_TOOLTIPS); S5 s; s.Create(L"st",WS_CHILD|SS_NOTIFY,CRect(0,0,30,40),f,78); s.EnableToolTips(); r.AddBar(&s,L"x"); T5 t; t.Mk(f); r.AddBar(&t); CButton b; b.Create(L"b",WS_CHILD,CRect(0,0,30,20),f,55); r.AddBar(&b); f->DockPane(&r); f->RecalcLayout(); Pump(); Style("r",r); Bands(r); TS("t",t);
 gLog=true;
 DRAWITEMSTRUCT di{}; di.CtlID=55; COMPAREITEMSTRUCT ci{}; MEASUREITEMSTRUCT mi{}; DELETEITEMSTRUCT de{}; NMHDR nh={b.m_hWnd,55,4242}; NMHDR nh2={t.m_hWnd,900,4243};
 struct{UINT m;WPARAM w;LPARAM l;}ms[]={{WM_COMMAND,55,(LPARAM)b.m_hWnd},{WM_COMMAND,1001,0},{WM_COMMAND,1001,(LPARAM)t.m_hWnd},{WM_NOTIFY,55,(LPARAM)&nh},{WM_NOTIFY,900,(LPARAM)&nh2},{WM_DRAWITEM,55,(LPARAM)&di},{WM_COMPAREITEM,55,(LPARAM)&ci},{WM_MEASUREITEM,55,(LPARAM)&mi},{WM_DELETEITEM,55,(LPARAM)&de},{WM_VKEYTOITEM,55,(LPARAM)b.m_hWnd},{WM_CHARTOITEM,55,(LPARAM)b.m_hWnd},{WM_HSCROLL,0,0},{WM_CTLCOLORBTN,0,(LPARAM)b.m_hWnd},{WM_CONTEXTMENU,0,-1},{WM_SETCURSOR,(WPARAM)r.m_hWnd,HTCLIENT},{WM_HELP,0,0},{WM_IDLEUPDATECMDUI,1,0},{WM_SYSCOLORCHANGE,0,0},{WM_SETFONT,0,0},{WM_NCHITTEST,0,MAKELPARAM(30,60)},{WM_WINDOWPOSCHANGING,0,0},{WM_NCACTIVATE,1,0},{WM_ENABLE,1,0},{WM_LBUTTONDBLCLK,0,0},{WM_RBUTTONUP,0,0},{WM_SETTINGCHANGE,0,0},{0x36e,1,0},{WM_PRINTCLIENT,0,0}};
 for(auto&m:ms){ if(m.m==WM_WINDOWPOSCHANGING||m.m==WM_HELP)continue; P("send %x %lx\n",m.m,(long)LOWORD(m.w)); LRESULT v=r.SendMessage(m.m,m.w,m.l); if(m.m!=WM_CTLCOLORBTN)P(" = %ld\n",(long)v); }
 P("hits\n"); for(CPoint p:{CPoint(3,3),CPoint(40,10),CPoint(40,50),CPoint(65,50),CPoint(20,80),CPoint(300,50),CPoint(-1,-1),CPoint(1,45)}){ TOOLINFO ti{}; ti.cbSize=sizeof ti; INT_PTR h=r.OnToolHitTest(p,&ti); P("hit %d %d = %d id %d flags %x hwnd %d text %d\n",p.x,p.y,(int)h,(int)(ti.uFlags&TTF_IDISHWND?0:ti.uId),ti.uFlags,ti.hwnd==t.m_hWnd?1:ti.hwnd==r.m_hWnd?2:ti.hwnd==s.m_hWnd?3:ti.hwnd!=0,ti.lpszText!=0); P("  null %d\n",(int)r.OnToolHitTest(p,0)); if(ti.lpszText&&ti.lpszText!=LPSTR_TEXTCALLBACK)free(ti.lpszText); }
 P("update\n"); r.OnUpdateCmdUI(f,TRUE); P("enabled %d\n",b.IsWindowEnabled()); 
 P("align\n"); r.SetPaneAlignment(CBRS_ALIGN_RIGHT);
 gLog=false; RB q; CWnd w; w.CreateEx(0,L"Static",L"",WS_CHILD|WS_VISIBLE,CRect(0,0,50,50),f,99); q.SetOwner(&w); q.Create(f,0); P("owner kept %d\n",q.GetOwner()==&w); struct{}x; 
 HWND old=(HWND)q.SendMessage(RB_SETPARENT,(WPARAM)f->m_hWnd); P("rb parent %s\n",old==w.m_hWnd?"owner":old==f->m_hWnd?"frame":"?");
 RB q2; CDialogBar db; q2.Create(&w,0); P("q2 owner parent %d top %d\n",q2.GetOwner()==&w,q2.GetOwner()==f);
 END; }
