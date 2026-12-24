#include <afxwin.h>
#include <afxext.h>
#include <afxadv.h>
#include <afxpriv.h>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
std::map<std::wstring,int> store; bool logging=true;
struct App:CWinApp{
 UINT GetProfileInt(LPCWSTR s,LPCWSTR e,int d)override{ auto i=store.find(std::wstring(s)+L"/"+e); int r=i==store.end()?d:i->second; if(logging)printf("  get %ls/%ls def %d -> %d\n",s,e,d,r); return r;}
 BOOL WriteProfileInt(LPCWSTR s,LPCWSTR e,int v)override{ if(logging)printf("  put %ls/%ls %d\n",s,e,v); store[std::wstring(s)+L"/"+e]=v; return TRUE;}
 CString GetProfileString(LPCWSTR s,LPCWSTR e,LPCWSTR d)override{ if(logging)printf("  getstr %ls/%ls\n",s,e); return d;}
 BOOL WriteProfileString(LPCWSTR s,LPCWSTR e,LPCWSTR v)override{ if(logging)printf("  putstr %ls/%ls %ls\n",s?s:L"(null)",e?e:L"(null)",v?v:L"(null)"); if(!e){std::wstring p=std::wstring(s)+L"/"; for(auto i=store.begin();i!=store.end();)if(i->first.compare(0,p.size(),p)==0)i=store.erase(i);else ++i;} return TRUE;}
} app;
struct S:CDockState{ using CDockState::m_bScaling;using CDockState::m_rectDevice;using CDockState::m_rectClip;using CDockState::m_sizeLogical;using CDockState::m_dwVersion;
 void P(const char*n){ printf("%s: bars %d scaling %d dev %d,%d,%d,%d clip %d,%d,%d,%d log %d,%d ver %u\n",n,(int)m_arrBarInfo.GetSize(),m_bScaling,m_rectDevice.left,m_rectDevice.top,m_rectDevice.right,m_rectDevice.bottom,m_rectClip.left,m_rectClip.top,m_rectClip.right,m_rectClip.bottom,m_sizeLogical.cx,m_sizeLogical.cy,m_dwVersion);}
};
CControlBarInfo* Info(int id){ auto*i=new CControlBarInfo; i->m_nBarID=id; i->m_bVisible=TRUE; i->m_pointPos=CPoint(id*3,id*5); return i;}
void Dump(CMemFile&f){ ULONGLONG n=f.GetLength(); BYTE*b=f.Detach(); for(int i=0;i<(int)n;++i)printf("%02x%s",b[i],i%32==31?"\n":""); puts(""); f.Attach(b,(UINT)n);}
static unsigned seed=7; int R(int a,int b){ seed=seed*1103515245+12345; return a+(int)((seed>>8)%(unsigned)(b-a+1)); }
void TryLoad(S&s,const wchar_t*n){ try{ s.LoadState(n);}catch(CException*e){printf("exc %s\n",e->GetRuntimeClass()->m_lpszClassName);e->Delete();} }
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 printf("metrics %d %d virt %d %d %d %d icon %d %d max %d %d full %d %d\n",GetSystemMetrics(0),GetSystemMetrics(1),GetSystemMetrics(76),GetSystemMetrics(77),GetSystemMetrics(78),GetSystemMetrics(79),GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),GetSystemMetrics(SM_CXMAXIMIZED),GetSystemMetrics(SM_CYMAXIMIZED),GetSystemMetrics(16),GetSystemMetrics(17));
 S s; s.P("new"); printf("size %d class %s schema %u base %s\n",(int)sizeof(CDockState),s.GetRuntimeClass()->m_lpszClassName,s.GetRuntimeClass()->m_wSchema,s.GetRuntimeClass()->m_pfnGetBaseClass()->m_lpszClassName);
 CSize z=s.GetScreenSize(); printf("screen %d,%d ver %u\n",z.cx,z.cy,s.GetVersion());
 CSize sizes[]={{800,600},{1024,768},{1920,1080},{0,0},{640,480},{-5,-7},{1,1},{3000,2000},{1024,600},{800,768}};
 for(auto q:sizes){ s.SetScreenSize(q); printf("set %d,%d: ",q.cx,q.cy); s.P("");z=s.GetScreenSize(); printf(" get %d,%d\n",z.cx,z.cy);
  CPoint p[]={{0,0},{-1,-1},{100,50},{-1,20},{20,-1},{799,599},{5000,5000},{-300,-200},{300,200}}; for(auto a:p){CPoint b=a; s.ScalePoint(b); printf(" (%d,%d)->(%d,%d)",a.x,a.y,b.x,b.y);} puts("");
  CRect r[]={{0,0,0,0},{10,20,110,60},{900,700,1000,800},{-50,-60,20,30},{-300,-200,-250,-150},{0,0,3000,2000},{2000,1500,2100,1600},{100,100,50,60}}; for(auto a:r){CRect b=a; s.ScaleRectPos(b); printf(" (%d,%d,%d,%d)->(%d,%d,%d,%d)",a.left,a.top,a.right,a.bottom,b.left,b.top,b.right,b.bottom);} puts("");
  for(int i=0;i<12;++i){CRect a(R(-500,2500),R(-500,2500),R(-500,2500),R(-500,2500)),b=a;s.ScaleRectPos(b); printf(" (%d,%d,%d,%d)->(%d,%d,%d,%d)",a.left,a.top,a.right,a.bottom,b.left,b.top,b.right,b.bottom);} puts("");
 }
 for(int sc=0;sc<2;++sc)for(DWORD v=0;v<4;++v){ s.m_bScaling=sc; s.m_dwVersion=v; s.m_rectDevice=CRect(1,2,1025,770); s.m_rectClip=CRect(5,6,900,700); s.m_sizeLogical=CSize(700,500); CPoint p(100,200); CRect r(100,200,400,260); s.ScalePoint(p); s.ScaleRectPos(r); z=s.GetScreenSize(); printf("sc%d v%u pt %d,%d rect %d,%d,%d,%d get %d,%d version %u\n",sc,v,p.x,p.y,r.left,r.top,r.right,r.bottom,z.cx,z.cy,s.GetVersion()); CSize q(333,222); s.SetScreenSize(q); s.P("after set"); }
 // partial members
 for(int i=0;i<40;++i){ s.m_bScaling=TRUE; s.m_rectDevice=CRect(R(-50,50),R(-50,50),R(500,1500),R(500,1500)); s.m_rectClip=CRect(R(-50,50),R(-50,50),R(500,1500),R(500,1500)); s.m_sizeLogical=CSize(R(300,2500),R(300,2500)); CPoint p(R(-500,2500),R(-500,2500)),a=p; CRect r(R(-500,2500),R(-500,2500),R(-500,2500),R(-500,2500)),b=r; s.P("rand"); s.ScalePoint(a); s.ScaleRectPos(b); printf("  (%d,%d)->(%d,%d)  (%d,%d,%d,%d)->(%d,%d,%d,%d)\n",p.x,p.y,a.x,a.y,r.left,r.top,r.right,r.bottom,b.left,b.top,b.right,b.bottom);}
 { S t; puts("save empty"); t.SaveState(L"A"); for(int i=0;i<3;++i)t.m_arrBarInfo.Add(Info(100+i)); puts("save 3"); t.SaveState(L"A"); 
   CControlBarInfo*e=Info(5); e->m_bVisible=TRUE;e->m_bDockBar=TRUE;e->m_pointPos=CPoint(-1,-1); t.m_arrBarInfo.InsertAt(1,e); puts("save with skipped"); t.SaveState(L"B"); t.P("t");
   store[L"A-Summary/ScreenCX"]=640; store[L"A-Summary/ScreenCY"]=480; S u; puts("load"); TryLoad(u,L"A"); u.P("u"); puts("load again"); TryLoad(u,L"A"); u.P("u2"); puts("load B");TryLoad(u,L"B"); u.P("u3"); puts("load none");TryLoad(u,L"None"); u.P("u4"); u.Clear();u.P("clear");
   store[L"C-Summary/Bars"]=2; store[L"C-Bar0/BarID"]=7; TryLoad(u,L"C");u.P("C"); u.Clear(); store[L"C-Summary/Version"]=1;TryLoad(u,L"C");u.P("C1");u.Clear(); store[L"C-Summary/Version"]=3; TryLoad(u,L"C"); u.P("C3");
   store[L"D-Summary/Bars"]=-3; TryLoad(u,L"D");u.P("D");store[L"D-Summary/ScreenCY"]=0;store[L"D-Summary/ScreenCX"]=0;TryLoad(u,L"D");u.P("D0");
   std::wstring longn(300,L'x'); logging=false; t.SaveState(longn.c_str()); for(auto&i:store)if(i.first[0]=='x')printf("long %d %ls\n",(int)i.first.size(),i.first.c_str()+240); logging=true;
   TryLoad(u,L"");  t.SaveState(L"%s%d");
   for(DWORD v=0;v<4;++v){ t.m_dwVersion=v; CMemFile f; { CArchive ar(&f,CArchive::store); ar.m_nObjectSchema=v; t.Serialize(ar);} printf("v%u:\n",v); Dump(f); t.P("t"); 
     for(int sch=-1;sch<4;++sch){ f.SeekToBegin(); S w; CArchive ar(&f,CArchive::load); ar.m_nObjectSchema=sch; try{ w.Serialize(ar);}catch(CException*e){ printf("exc %s %d\n",e->GetRuntimeClass()->m_lpszClassName,((CArchiveException*)e)->m_cause); e->Delete(); } printf(" schema %d left %u ",sch,ar.m_nObjectSchema); w.P("w"); ar.Abort(); }
   }
   t.m_dwVersion=2; CMemFile f; { CArchive ar(&f,CArchive::store); CDockState*p=&t; ar<<p; } Dump(f); f.SeekToBegin(); { CArchive ar(&f,CArchive::load); CDockState*p=0; ar>>p; ((S*)p)->P("read"); printf("schema %d\n",ar.m_nObjectSchema); delete p; }
   for(int cut=0;cut<20;cut+=3){ f.SetLength(2+2+10+cut); f.SeekToBegin(); CArchive ar(&f,CArchive::load); CDockState*p=0; try{ ar>>p; }catch(CException*e){ printf("exc %s %d %d\n",e->GetRuntimeClass()->m_lpszClassName,((CArchiveException*)e)->m_cause,p!=0); e->Delete(); } ar.Abort(); }
 }
 { S n; n.m_arrBarInfo.Add(nullptr); n.m_arrBarInfo.Add(Info(3)); n.Clear(); n.P("nulls"); }
 CObject*o=RUNTIME_CLASS(CDockState)->CreateObject(); ((S*)o)->P("created"); delete o;
 { S s2; AfxGetModuleState()->m_pCurrentWinApp=nullptr; TryLoad(s2,L"A"); s2.P("noapp"); }
 TerminateProcess(GetCurrentProcess(),0); }
