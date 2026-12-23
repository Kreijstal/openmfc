#define CONSTS
#include "h.h"
#define VR(p,t) { bool l=g_log; g_log=0; CRect v; p.GetVirtualRect(v); f.ScreenToClient(v); CRect w; p.GetWindowRect(w); f.ScreenToClient(w); printf("%-22s virt %s win %s\n",t,R(v).c_str(),R(w).c_str()); g_log=l; }
BEGIN
  g_log=0; Frame f; f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.Names(); FP a("a"),b("b"),c("c");
  for(auto*p:{&a,&b,&c}){ p->Make(&f,100+(p==&a?0:p==&b?1:2)); p->EnableDocking(CBRS_ALIGN_ANY);} 
  f.DockPane(&a); f.DockPane(&b); f.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump(); VR(a,"a") VR(b,"b") VR(c,"c")
  FP*all[]={&a,&b,&c};
  for(auto*p:all){ printf("---- %s\n",p->n); g_log=1;
    T(printf("tabdoc %d\n",p->CanBeTabbedDocument()))
    T(printf("exp %d\n",p->GetAvailableExpandSize())) T(printf("str %d\n",p->GetAvailableStretchSize()))
    p->SetMinSize(CSize(30,10)); T(printf("exp %d\n",p->GetAvailableExpandSize())) T(printf("str %d\n",p->GetAvailableStretchSize()))
    for(CRect r:{CRect(0,0,200,100),CRect(5,5,20,8),CRect(0,0,0,0),CRect(50,50,10,10)}) T(CSize s=p->CalcAvailableSize(r); printf("avail %s -> %ld %ld\n",R(r).c_str(),s.cx,s.cy))
    p->SetVirtualRect(CRect(3,4,50,60),FALSE); VR((*p),"set F"); p->SetVirtualRect(CRect(3,4,50,60),TRUE); VR((*p),"set T"); p->SetVirtualRect(CRect(30,40,300,400)); VR((*p),"set def");
    p->UpdateVirtualRect(CPoint(10,20)); VR((*p),"upd pt"); p->UpdateVirtualRect(CSize(33,44)); VR((*p),"upd sz"); p->UpdateVirtualRect(CSize(0,0)); VR((*p),"upd sz0"); p->UpdateVirtualRect(); VR((*p),"upd");
    for(DWORD al:{0x1000,0x2000,0x4000,0x8000,0xf000,0}) T(BOOL q=p->MoveByAlignment(al,7); printf("mba %lx %d\n",al,q); VR((*p),"  mba"))
    T(BOOL q=p->MoveByAlignment(CBRS_ALIGN_TOP,-7); printf("%d\n",q)) VR((*p),"mba-7")
    g_log=1;
    for(int force:{0,1}) for(CRect r:{CRect(0,0,120,24),CRect(10,0,60,24),CRect(0,0,5,5),CRect(20,3,90,40)}) { HDWP h=0; T(CSize s=p->MovePane(r,force,h); printf("=> %ld %ld h%d\n",s.cx,s.cy,h!=0)) VR((*p),"  moved") }
    { HDWP h=BeginDeferWindowPos(3); T(CSize s=p->MovePane(CRect(2,2,72,22),TRUE,h); printf("=> %ld %ld h%d\n",s.cx,s.cy,h!=0)) VR((*p),"  before end") EndDeferWindowPos(h); VR((*p),"  moved") }
    for(int q:{10,-20,-1000,5000,0}) { HDWP h=0; T(int s=p->StretchPaneDeferWndPos(q,h); printf("=> %d h%d\n",s,h!=0)) VR((*p),"  stretched") }
    { HDWP h=BeginDeferWindowPos(3); T(int s=p->StretchPaneDeferWndPos(12,h); printf("=> %d h%d\n",s,h!=0)) VR((*p),"  before end") EndDeferWindowPos(h); VR((*p),"  stretched") }
    T(p->AdjustSizeImmediate(FALSE)) VR((*p),"adj0") T(p->AdjustSizeImmediate(TRUE)) VR((*p),"adj1")
    T(p->CalcRecentDockedRect()) T(p->StoreRecentDockSiteInfo()) p->Dump("store");
    T(p->RecalcLayout()) p->SetWindowText(L"Title é"); CString s; p->GetPaneName(s); printf("%ls\n",s.GetString()); p->GetWindowText(s); T(p->SetActiveInGroup(FALSE)) T(p->SetActiveInGroup(TRUE))
    p->SendMessage(WM_CHAR,'x',1); p->SendMessage(WM_CANCELMODE); T(p->SetDockState(&f.m_dockManager)) T(p->ConvertToTabbedDocument(TRUE)) T(p->OnRTLChanged(TRUE)) T(p->OnRTLChanged(FALSE))
    g_log=0; }
  END; }
