#include "pf.h"
int main(){ MakeMain();
  F* f=new F; f->M("ctor");
  g_log=true;
  printf("create %d\n",f->Create(L"Title",WS_POPUP,CRect(50,60,250,210),g_main)); g_log=false;
  f->M("created"); f->R("created"); f->Btns(); wchar_t cn[256]; GetClassName(f->m_hWnd,cn,256); printf("cls len %d\n",(int)wcslen(cn)>0);
  WNDCLASS wc; GetClassInfo(GetModuleHandle(0),cn,&wc); printf("class style %x curs %d bg %d icon %d prefix %.4ls\n",wc.style,wc.hCursor!=0,wc.hbrBackground!=0,wc.hIcon!=0,cn);
  CRect r; f->GetCaptionRect(r); printf("cap %d %d %d %d\n",r.left,r.top,r.right,r.bottom); f->CalcBorderSize(r); printf("border %d %d %d %d\n",r.left,r.top,r.right,r.bottom);
  g_log=true; f->SetCaptionButtons(AFX_CAPTION_BTN_CLOSE|AFX_CAPTION_BTN_PIN); f->M("btns"); f->Btns();
  PaneX* p=MakePane(100); puts("addpane"); f->AddPane(p); f->M("added"); f->Btns(); f->R("added"); { CRect q; p->GetWindowRect(q); printf("pane %d %d %d %d parent=frame %d vis%d map%d\n",q.left,q.top,q.right,q.bottom,p->GetParent()==f,p->IsWindowVisible(),(int)F::m_mapFloatingBars.GetCount()); }
  puts("show"); f->ShowWindow(SW_SHOWNOACTIVATE); Pump(); f->M("shown"); f->R("shown");
  puts("remove"); f->RemovePane(p,FALSE,FALSE); HWND h=f->m_hWnd; f->M("removed"); Pump(); printf("alive %d map %d\n",IsWindow(h),(int)F::m_mapFloatingBars.GetCount());
  puts("styles");
  for(DWORD st: {(DWORD)WS_POPUP,(DWORD)(WS_POPUP|WS_CAPTION),(DWORD)(WS_POPUP|WS_CAPTION|WS_THICKFRAME),(DWORD)(WS_POPUP|WS_BORDER),(DWORD)(WS_POPUP|WS_CAPTION|MFS_SYNCACTIVE),(DWORD)(WS_CHILD|WS_VISIBLE),(DWORD)(WS_POPUP|WS_CAPTION|WS_THICKFRAME|WS_SYSMENU|WS_VISIBLE)}) { g_log=false; F* g=new F; int ok=g->CreateEx(0,L"T",st,CRect(50,60,250,210),g_main); printf("style %x ok %d\n",st,ok); if(ok){ g->R("  "); CRect c; g->GetCaptionRect(c); printf("  cap %d %d %d %d tb%d\n",c.left,c.top,c.right,c.bottom,g->m_bHostsToolbar); g->DestroyWindow(); } }
  puts("parents"); { F* g=new F; printf("null parent %d\n",g->Create(L"T",WS_POPUP,CRect(1,2,103,204),0)); if(g->m_hWnd){ g->M("np"); g->R("np"); } CWnd* w=new CWnd; w->Create(0,L"",WS_CHILD,CRect(0,0,10,10),g_main,3); F* k=new F; printf("child parent %d\n",k->Create(L"T",WS_POPUP,CRect(1,2,103,204),w)); if(k->m_hWnd) k->M("cp"); 
   F* e=new F; printf("empty rect %d\n",e->Create(L"T",WS_POPUP,CRect(0,0,0,0),g_main)); e->R("empty"); e->M("e"); }
  END; }
