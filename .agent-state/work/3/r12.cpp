#include "rb.h"
struct R12:RB{ LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(gLog&&(m==RB_SETBANDINFOW||m==RB_SHOWBAND||m==RB_GETBANDINFOW)){ if(m==RB_SHOWBAND)P("  RB_SHOWBAND %d %d\n",(int)w,(int)l); else{ REBARBANDINFO&b=*(REBARBANDINFO*)l; if(m==RB_SETBANDINFOW)P("  SET %d cb %u mask %x min %d %d ideal %d\n",(int)w,b.cbSize,b.fMask,b.cxMinChild,b.cyMinChild,b.fMask&RBBIM_IDEALSIZE?b.cxIdeal:-1); else P("  GET %d cb %u mask %x\n",(int)w,b.cbSize,b.fMask);} } return RB::WindowProc(m,w,l);} };
struct B12:TB{ void PostNcDestroy()override{} BOOL Btn(){ return 0;} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxOleInit();
 Fr*f=new Fr; app.m_pMainWnd=f; f->Create(0,L"t",WS_OVERLAPPEDWINDOW,CRect(0,0,400,300)); f->ShowWindow(SW_SHOW); Pump(); f->EnableDocking(CBRS_ALIGN_ANY);
 R12&r=*new R12; r.Create(f); B12&t=*new B12; t.Mk(f); r.AddBar(&t); Bands(r); f->DockPane(&r); f->RecalcLayout(); Bands(r);
 P("btn %d %d\n",t.GetButtonSize().cx,t.GetButtonSize().cy);
 auto adj=[&](const char*n){ P("-- %s\n",n); gLog=true; t.AdjustLayout(); gLog=false; Bands(r); };
 adj("plain"); t.InsertButton(CMFCToolBarButton(1111,2,L"b")); adj("one more"); t.InsertButton(CMFCToolBarButton(1112,-1,L"Long text button",FALSE,FALSE)); adj("text"); { CMFCToolBarButton*b=t.GetButton(5); b->m_bImage=FALSE; b->m_bText=TRUE; } adj("real text"); t.SetLockedSizes(CSize(40,38),CSize(32,31)); adj("locked"); t.RemoveAllButtons(); adj("empty");
 for(int i=0;i<4;++i)t.InsertButton(CMFCToolBarButton(1000+i,i,L"b")); { REBARBANDINFO b{}; b.cbSize=r.GetReBarBandInfoSize(); b.fMask=RBBIM_CHILDSIZE|RBBIM_IDEALSIZE; b.cxMinChild=77; b.cyMinChild=66; b.cxIdeal=5; ((CMFCReBar&)r).GetReBarCtrl().SetBandInfo(0,&b); } adj("after foreign change");
 P("-- hide\n"); gLog=true; t.ShowPane(FALSE,FALSE,FALSE); P("-- show\n"); t.ShowPane(TRUE,FALSE,FALSE); P("-- frame hide\n"); f->ShowPane(&t,FALSE,FALSE,FALSE); P("-- hide again\n"); t.ShowPane(FALSE,FALSE,FALSE); P("-- delayed show\n"); t.ShowPane(TRUE,TRUE,TRUE); gLog=false; 
 CMFCStatusBar&s=*new CMFCStatusBar; s.Create(f); r.AddBar(&s); gLog=true; P("--sb hide\n"); s.ShowPane(FALSE,FALSE,FALSE); gLog=false; P("%d\n",s.IsVisible());
 END; }
