#include "docklog.h"
#include <afxadv.h>
#ifndef ONLY
#define ONLY CBRS_SIZE_DYNAMIC
#endif
#include <map>
std::map<std::wstring,int> store; bool plog=false;
struct A2:CWinApp{ 
 UINT GetProfileInt(LPCWSTR s,LPCWSTR e,int d)override{ auto i=store.find(std::wstring(s)+L"/"+e); return i==store.end()?d:i->second;}
 BOOL WriteProfileInt(LPCWSTR s,LPCWSTR e,int v)override{ if(plog)printf("  %ls/%ls = %d\n",s,e,v); store[std::wstring(s)+L"/"+e]=v; return TRUE;}
 BOOL WriteProfileString(LPCWSTR s,LPCWSTR e,LPCWSTR v)override{ if(!e){std::wstring p=std::wstring(s)+L"/"; for(auto i=store.begin();i!=store.end();)if(i->first.compare(0,p.size(),p)==0)i=store.erase(i);else ++i;} return TRUE;}
} a2;
struct Set{ Frame f; Bar b[4]; CDialogBar d; bool dlg=false; void Make4(DWORD st){ lg=false; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(100,100,800,600)); FH=f; f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); for(int i=0;i<4;++i){ Make(b[i],f,400+i,CBRS_TOP|st|(i==3?CBRS_FLOAT_MULTI:0),i==1?10:5); b[i].EnableDocking(CBRS_ALIGN_ANY|(i==3?CBRS_FLOAT_MULTI:0)); f.DockControlBar(&b[i]); } f.RecalcLayout(1); Settle(); }
 void P(const char*n){ f.RecalcLayout(1); printf("%s\n",n); for(int i=0;i<4;++i){ b[i].P("   bar"); CDockContext&c=*b[i].m_pDockContext; printf("      mru id %x rect %d,%d,%d,%d fst %lx fpos %d,%d\n",c.m_uMRUDockID,R4(c.m_rectMRUDockPos),c.m_dwMRUFloatStyle,c.m_ptMRUFloatPos.x,c.m_ptMRUFloatPos.y); } }
 void Kill(){ for(auto&x:b)x.DestroyWindow(); f.DestroyWindow(); } };
void Infos(CDockState&s){ for(int i=0;i<s.m_arrBarInfo.GetSize();++i){ CControlBarInfo&n=*(CControlBarInfo*)s.m_arrBarInfo[i]; printf("  info %u vis %d fl %d horz %d dock %d pos %d,%d mru %u ctx %d id %x r %d,%d,%d,%d fs %lx fp %d,%d bars",n.m_nBarID,n.m_bVisible,n.m_bFloating,n.m_bHorz,n.m_bDockBar,n.m_pointPos.x,n.m_pointPos.y,n.m_nMRUWidth,n.m_bDocking,n.m_uMRUDockID,R4(n.m_rectMRUDockPos),n.m_dwMRUFloatStyle,n.m_ptMRUFloatPos.x,n.m_ptMRUFloatPos.y); for(int k=0;k<n.m_arrBarID.GetSize();++k)printf(" %u",n.m_arrBarID[k]); puts(""); } }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); AfxGetModuleState()->m_pCurrentWinApp=&a2; for(DWORD st:{ONLY}){ printf("######## %lx\n",st); store.clear(); { Set s; s.Make4(st); s.f.DockControlBar(&s.b[1],AFX_IDW_DOCKBAR_LEFT); s.f.FloatControlBar(&s.b[2],CPoint(400,300)); s.f.FloatControlBar(&s.b[3],CPoint(500,350),CBRS_ALIGN_LEFT); s.f.RecalcLayout(1); s.b[2].m_pDockContext->ToggleDocking(); s.b[2].m_pDockContext->ToggleDocking(); s.f.ShowControlBar(&s.b[0],FALSE,FALSE); s.P("before"); plog=true; s.f.SaveBarState(L"S"); plog=false; CDockState ds; s.f.GetDockState(ds); Infos(ds);
   s.f.ShowControlBar(&s.b[0],TRUE,FALSE); s.f.DockControlBar(&s.b[1],AFX_IDW_DOCKBAR_BOTTOM); s.f.DockControlBar(&s.b[2]); s.f.DockControlBar(&s.b[3]); s.f.RecalcLayout(1); s.P("changed"); s.f.LoadBarState(L"S"); s.P("loaded"); s.f.SetDockState(ds); s.P("again"); s.Kill(); }
  for(auto z:{CSize(1280,1024),CSize(640,480),CSize(2560,1600),CSize(200,150)}){ store[L"S-Summary/ScreenCX"]=z.cx; store[L"S-Summary/ScreenCY"]=z.cy; Set s; s.Make4(st); printf("## screen %d,%d\n",z.cx,z.cy); s.f.LoadBarState(L"S"); s.P("loaded"); if(z.cx==640){ CMemFile m; { CDockState d; s.f.GetDockState(d); CArchive ar(&m,CArchive::store); CDockState*p=&d; ar<<p; } printf("archive %d\n",(int)m.GetLength()); m.SeekToBegin(); s.f.ShowControlBar(&s.b[0],TRUE,FALSE); s.f.DockControlBar(&s.b[2]); s.f.RecalcLayout(1); CArchive ar(&m,CArchive::load); CDockState*p=0; ar>>p; s.f.SetDockState(*p); delete p; s.P("from archive"); for(int i=0;i<4;++i)s.b[i].m_pDockContext->ToggleDocking(); s.P("toggled"); } s.Kill(); }
  { Set s; s.Make4(st); s.f.LoadBarState(L"Nothing"); s.P("empty state"); s.Kill(); } }
 TerminateProcess(GetCurrentProcess(),0); }
