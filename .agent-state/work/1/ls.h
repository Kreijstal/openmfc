#pragma once
#include "h.h"
struct LS : CDockSite { DECLARE_DYNCREATE(LS)
 #define SV(name,decl,call,fmt,...) void name decl override { L("%s!" #name fmt,W(this).c_str(),##__VA_ARGS__); In i; CDockSite::name call; }
 SV(DockPane,(CPane*p,AFX_DOCK_METHOD m,LPCRECT r),(p,m,r)," %s %d %s",W(p).c_str(),m,R(r).c_str())
 SV(RemovePane,(CPane*p,AFX_DOCK_METHOD m),(p,m)," %s %d",W(p).c_str(),m)
 BOOL DockPaneLeftOf(CPane*a,CPane*b) override { L("%s!DockPaneLeftOf",W(this).c_str()); In i; return CDockSite::DockPaneLeftOf(a,b); }
 BOOL MovePane(CPane*p,UINT f,CPoint q) override { L("%s!MovePane %s %u %ld,%ld",W(this).c_str(),W(p).c_str(),f,q.x,q.y); In i; BOOL r=CDockSite::MovePane(p,f,q); L("-> %d",r); return r; }
 SV(FixupVirtualRects,(),(),"") SV(AdjustDockingLayout,(),(),"") SV(RepositionPanes,(CRect&r),(r),"")
 BOOL ShowPane(CBasePane*p,BOOL a,BOOL b,BOOL c) override { L("%s!ShowPane %s %d %d %d",W(this).c_str(),W(p).c_str(),a,b,c); In i; return CDockSite::ShowPane(p,a,b,c); }
 int OnResizeRow(CDockingPanesRow*r,int o) override { L("%s!OnResizeRow %d",W(this).c_str(),o); In i; return CDockSite::OnResizeRow(r,o); } };
IMPLEMENT_DYNCREATE(LS,CDockSite)
inline void Sites(Frame&f){ for(DWORD al:{0x2000,0x1000,0x4000,0x8000}){ AFX_DOCKSITE_INFO i; i.m_dwBarAlignment=al; i.pDockBarRTC=RUNTIME_CLASS(LS); f.m_dockManager.AddDockSite(i,0);} f.EnableDocking(CBRS_ALIGN_ANY); f.Names(); }
