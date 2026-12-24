#include "mdi.h"
App app; struct C2:Ch{ LRESULT ret=-1; LRESULT WindowProc(UINT m,WPARAM w,LPARAM l)override{ if(m==WM_COMMANDHELP||m==WM_HELPHITTEST){P("%s %s %llx %llx",nm,M(m),(long long)w,(long long)l); if(ret>=0) return ret;} return CMDIChildWnd::WindowProc(m,w,l);} };
struct F2:Fr{ using CMDIFrameWnd::m_nIDTracking; using CMDIFrameWnd::m_nIDHelp; using CMDIFrameWnd::OnCommandHelp; };
int main(){ INIT(); F2 fr; fr.nm="frame"; fr.mm=MkMenu(true); fr.logv=false; fr.Create(0,L"fr",WS_OVERLAPPEDWINDOW|WS_VISIBLE,CRect(10,10,600,500)); app.m_pMainWnd=&fr; C2 c; c.nm="C"; c.logv=false; 
 for(int child=0;child<2;child++){ if(child) c.Create(0,L"c",WS_CHILD|WS_VISIBLE|WS_OVERLAPPEDWINDOW,CRect(0,0,99,99),&fr); for(LRESULT ret:{(LRESULT)-1,(LRESULT)0,(LRESULT)1}) for(UINT tr:{0xe001u,0u,0xe110u}) for(UINT hid:{0u,0x80u}) for(LPARAM l:{(LPARAM)0,(LPARAM)0x12345}) for(int w=0;w<2;w++){ if(!child&&ret>=0) continue; c.ret=ret; fr.m_nIDTracking=tr; fr.m_nIDHelp=hid; P("## child %d ret %lld track %x hid %x l %llx w %d",child,(long long)ret,tr,hid,(long long)l,w); LRESULT r=fr.OnCommandHelp(w,l); P("=%lld",(long long)r); } }
 DONE(); }
