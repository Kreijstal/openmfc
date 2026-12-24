#include <afxwin.h>
#include <afxext.h>
#include <afxadv.h>
#include <afxpriv.h>
#include <cstdio>
struct S; S*cur; 
struct S:CDockState{ using CDockState::m_bScaling;using CDockState::m_rectDevice;using CDockState::m_rectClip;using CDockState::m_sizeLogical;using CDockState::m_dwVersion;
 void P(const char*n){ printf("%s: bars %d alloc %d scaling %d dev %d,%d,%d,%d clip %d,%d,%d,%d log %d,%d ver %u\n",n,(int)m_arrBarInfo.GetSize(),m_arrBarInfo.GetData()!=0,m_bScaling,m_rectDevice.left,m_rectDevice.top,m_rectDevice.right,m_rectDevice.bottom,m_rectClip.left,m_rectClip.top,m_rectClip.right,m_rectClip.bottom,m_sizeLogical.cx,m_sizeLogical.cy,m_dwVersion);}
};
int bars=2; bool thr=false;
struct App:CWinApp{
 UINT GetProfileInt(LPCWSTR s,LPCWSTR e,int d)override{ printf(" %ls ",e); if(cur)cur->P("in"); if(thr&&!wcscmp(e,L"Floating"))AfxThrowUserException(); if(!wcscmp(e,L"Bars")&&wcsstr(s,L"Summ"))return bars; return d;}
 BOOL WriteProfileInt(LPCWSTR s,LPCWSTR e,int v)override{ printf(" w %ls %ls\n",s,e); return FALSE;}
 BOOL WriteProfileString(LPCWSTR s,LPCWSTR e,LPCWSTR v)override{ return FALSE;}
} app;
CControlBarInfo* Info(int id){ auto*i=new CControlBarInfo; i->m_nBarID=id; i->m_bVisible=TRUE; i->m_pointPos=CPoint(id*3,id*5); return i;}
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 { S s; NONCLIENTMETRICSW m{sizeof m}; SystemParametersInfoW(SPI_GETNONCLIENTMETRICS,sizeof m,&m,0); 
  for(int k=0;k<4;++k){ auto n=m; if(k==1)n.iCaptionHeight=40; if(k==2)n.iMenuHeight=50; if(k==3)n.iSmCaptionHeight=60; SystemParametersInfoW(SPI_SETNONCLIENTMETRICS,sizeof n,&n,0); S t; printf("cap %d menu %d sm %d ",GetSystemMetrics(4),GetSystemMetrics(15),GetSystemMetrics(51)); t.P("m"); }
  SystemParametersInfoW(SPI_SETNONCLIENTMETRICS,sizeof m,&m,0); S t; t.P("back");
  s.m_bScaling=0; CPoint p(5000,-5000); CRect r(5000,-5000,5100,-4900); s.ScalePoint(p); s.ScaleRectPos(r); printf("unscaled %d %d %d %d\n",p.x,p.y,r.left,r.top);
  CSize z(1280,1024); s.SetScreenSize(z); s.P("same"); z=CSize(1280,1); s.SetScreenSize(z); s.P("cy differs"); s.m_rectDevice=CRect(100,100,1380,1124); z=CSize(1280,1024); s.SetScreenSize(z); s.P("off origin"); }
 { S s; s.m_arrBarInfo.Add(Info(1)); cur=&s; s.LoadState(L"X"); s.P("after"); thr=true; try{ s.LoadState(L"X"); }catch(CException*e){ puts("thrown"); e->Delete(); } s.P("after throw"); thr=false; 
   bars=0; s.LoadState(L"X"); s.P("zero"); cur=0; }
 { S s; s.m_arrBarInfo.Add(Info(1)); s.m_arrBarInfo.Add(Info(2)); s.SaveState(L"Fail"); s.SaveState(nullptr); s.LoadState(nullptr); s.P("null name"); }
 { S s; for(int i=0;i<3;++i)s.m_arrBarInfo.Add(Info(i+1)); CMemFile f; {CArchive ar(&f,CArchive::store); s.Serialize(ar);} 
   for(int cut=0;cut<140;cut+=9){ CMemFile g(1024); UINT n=(UINT)f.GetLength(); BYTE b[1024]; f.SeekToBegin(); f.Read(b,n); for(int ver=1;ver<3;++ver){ g.SetLength(0); b[0]=ver; g.Write(b,((UINT)cut<n?cut:n)); g.SeekToBegin(); S t; t.m_arrBarInfo.Add(Info(9)); t.m_arrBarInfo.Add(Info(8)); CArchive ar(&g,CArchive::load); try{ t.Serialize(ar);}catch(CException*e){ printf("exc %s %d ",e->GetRuntimeClass()->m_lpszClassName,((CArchiveException*)e)->m_cause); e->Delete(); } ar.Abort(); printf("cut %d v%d ",cut,ver); t.P("t"); } }
   { CMemFile g; CArchive ar(&g,CArchive::store); int v=2; ar<<v; ar<<800<<600; ar<<(WORD)0; ar.Close(); g.SeekToBegin(); CArchive a2(&g,CArchive::load); S t; t.m_arrBarInfo.Add(Info(9)); t.Serialize(a2); t.P("other size"); }
 }
 { S n; for(int i=0;i<30;++i)n.m_arrBarInfo.Add(Info(i)); n.Clear(); n.P("clear"); n.Clear(); n.P("again"); }
 { S n; n.m_arrBarInfo.Add(Info(1)); CWinApp*a=AfxGetModuleState()->m_pCurrentWinApp; AfxGetModuleState()->m_pCurrentWinApp=0; try{ puts("noapp load"); n.LoadState(L"A"); n.P("ok"); }catch(CException*e){ printf("exc %s\n",e->GetRuntimeClass()->m_lpszClassName); } try{ puts("noapp save"); n.SaveState(L"A"); n.P("ok"); }catch(CException*e){ printf("exc %s\n",e->GetRuntimeClass()->m_lpszClassName); } AfxGetModuleState()->m_pCurrentWinApp=a; }
 TerminateProcess(GetCurrentProcess(),0); }
