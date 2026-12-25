#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>
static LONG CALLBACK Veh(EXCEPTION_POINTERS*p){ if(p->ExceptionRecord->ExceptionCode==0xc0000005) printf("AV "); return EXCEPTION_CONTINUE_SEARCH; }
struct App: CWinAppEx{} app;
struct MM: CMouseManager{ using CMouseManager::m_ViewsNames; using CMouseManager::m_ViewsToCommands; using CMouseManager::m_ViewsToIcons; using CMouseManager::Serialize; };
template<class F> void Run(F&f){ try{ f(); }catch(CException*e){ printf("exception %s",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
template<class F> void T(const char*n,F f){ printf("%s: ",n); __try{ Run(f); }__except(1){ printf("crash"); } puts(""); }
static void Dump(MM&m){ CStringList l; m.GetViewNames(l); printf("[%d:",(int)l.GetCount()); for(POSITION p=l.GetHeadPosition();p;){ CString s=l.GetNext(p); int id=m.GetViewIdByName(s); printf(" %ls=%d c%u i%u",(LPCWSTR)s,id,m.GetViewDblClickCommand(id),m.GetViewIconId(id)); } printf("] %d %d %d",(int)m.m_ViewsNames.GetCount(),(int)m.m_ViewsToCommands.GetCount(),(int)m.m_ViewsToIcons.GetCount()); }
static void Bytes(MM&m){ CMemFile f; { CArchive ar(&f,CArchive::store); m.Serialize(ar);} UINT n=(UINT)f.GetLength(); BYTE*b=f.Detach(); printf("%u:",n); for(UINT i=0;i<n;++i)printf("%02x",b[i]); free(b); }
static LONG Reg(HKEY k,CString path){ HKEY h; if(RegOpenKeyExW(k,path,0,KEY_READ,&h)) return -1; wchar_t n[200]; for(DWORD i=0;;++i){ DWORD c=200; if(RegEnumKeyExW(h,i,n,&c,0,0,0,0))break; printf("\n  %ls\\%ls",(LPCWSTR)path,n); Reg(k,path+L"\\"+n);} for(DWORD i=0;;++i){ DWORD c=200,t,z=400; BYTE d[400]; if(RegEnumValueW(h,i,n,&c,0,&t,d,&z))break; printf("\n   %ls type %d size %d ",n,(int)t,(int)z); for(DWORD j=0;j<z&&j<60;++j)printf("%02x",d[j]);} RegCloseKey(h); return 0; }
struct Store: CSettingsStore{ DECLARE_DYNCREATE(Store) BOOL Open(LPCTSTR p) override{ printf("Open(%ls ro%d ad%d) ",p,m_bReadOnly,m_bAdmin); return CSettingsStore::Open(p);} BOOL CreateKey(LPCTSTR p) override{ printf("CreateKey(%ls ro%d ad%d) ",p,m_bReadOnly,m_bAdmin); return CSettingsStore::CreateKey(p);} BOOL Read(LPCTSTR n,BYTE**b,UINT*c) override{ BOOL r=CSettingsStore::Read(n,b,c); printf("Read(%ls)%d ",n,r); return r;} BOOL Write(LPCTSTR n,LPBYTE b,UINT c) override{ BOOL r=CSettingsStore::Write(n,b,c); printf("Write(%ls,%u)%d ",n,c,r); return r;} BOOL Read(LPCTSTR n,CObject&o) override{ BOOL r=CSettingsStore::Read(n,o); printf("ReadObj(%ls)%d ",n,r); return r;} BOOL Write(LPCTSTR n,CObject&o) override{ printf("WriteObj(%ls) ",n); return CSettingsStore::Write(n,o);} void Close() override{ printf("Close "); CSettingsStore::Close(); } };
IMPLEMENT_DYNCREATE(Store,CSettingsStore)
int main(){ setvbuf(stdout,0,_IONBF,0); AddVectoredExceptionHandler(1,Veh); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); struct A:CWinAppEx{using CWinAppEx::SetRegistryKey;}; ((A&)app).SetRegistryKey(L"MouseProbe"); RegDeleteTreeW(HKEY_CURRENT_USER,L"Software\\MouseProbe"); app.SetRegistryBase(L"Base"); CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(Store));
 auto*pm=new MM; MM&m=*pm; T("second",[&]{ MM q; });
 T("empty",[&]{Dump(m);});
 for(int id:{5,1,2,3,100,-7,0}) T("add",[&]{ CString s; s.Format(L"View %d",id); printf("%d ",m.AddView(id,s,id*10)); Dump(m); });
 T("again",[&]{ printf("%d ",m.AddView(5,L"Other",77)); Dump(m); });
 T("same name",[&]{ printf("%d ",m.AddView(50,L"View 1",78)); Dump(m); });
 T("same both",[&]{ printf("%d ",m.AddView(3,L"View 3",79)); Dump(m); });
 T("case",[&]{ printf("%d ",m.GetViewIdByName(L"VIEW 3")); });
 T("empty name",[&]{ printf("%d ",m.AddView(60,L"",1)); Dump(m); });
 T("no icon",[&]{ printf("%d ",m.AddView(61,L"x")); Dump(m); });
 T("null name",[&]{ printf("%d ",m.AddView(62,(LPCWSTR)0,1)); Dump(m); });
 T("unknown",[&]{ printf("%d %d %d",m.GetViewIdByName(L"zz"),m.GetViewDblClickCommand(999),m.GetViewIconId(999)); });
 T("unknown null",[&]{ printf("%d",m.GetViewIdByName(0)); });
 T("cmd",[&]{ m.SetCommandForDblClk(5,1234); m.SetCommandForDblClk(888,4321); m.SetCommandForDblClk(1,0); printf("%u %u ",m.GetViewDblClickCommand(5),m.GetViewDblClickCommand(888)); Dump(m); });
 T("names append",[&]{ CStringList l; l.AddTail(L"x"); m.GetViewNames(l); printf("%d",(int)l.GetCount()); });
 T("bytes",[&]{ Bytes(m); });
 T("save",[&]{ printf("%d",m.SaveState()); Reg(HKEY_CURRENT_USER,L"Software\\MouseProbe"); });
 T("save2",[&]{ printf("%d",m.SaveState(L"Software\\MouseProbe\\Prof")); });
 T("save3",[&]{ printf("%d",m.SaveState(L"Software\\MouseProbe\\Prof2\\")); });
 T("save4",[&]{ printf("%d",m.SaveState(L"")); Reg(HKEY_CURRENT_USER,L"Software\\MouseProbe"); });
 T("clear cmd",[&]{ m.SetCommandForDblClk(5,0); m.SetCommandForDblClk(888,0); m.AddView(1,L"changed"); Dump(m); });
 T("gone",[&]{ delete pm; });
 T("res2",[&]{ MM q; printf("%d ",q.AddView(63,(UINT)12345,1)); Dump(q); });
 T("res0",[&]{ MM q; printf("%d ",q.AddView(63,(UINT)0,1)); Dump(q); });
 T("res ok",[&]{ MM q; printf("%d ",q.AddView(63,(UINT)AFX_IDS_UNTITLED,1)); CStringList l; q.GetViewNames(l); printf("%d %d",(int)l.GetCount(),!l.GetHead().IsEmpty()); });
 T("load",[&]{ MM q; q.AddView(5,L"five",1); q.SetCommandForDblClk(5,9); q.SetCommandForDblClk(6,10); printf("%d ",q.LoadState()); Dump(q); Bytes(q); });
 T("load missing",[&]{ MM q; q.AddView(5,L"five",1); q.SetCommandForDblClk(6,10);  printf("%d ",q.LoadState(L"Software\\MouseProbe\\None")); Dump(q); });
 for(UINT n:{0u,1u,3u,4u,8u,12u,20u}) T("load bad",[&]{ { CSettingsStoreSP sp; auto&r=sp.Create(0,0); r.CreateKey(L"Software\\MouseProbe\\Bad"); BYTE b[20]; memset(b,0,20); b[0]=2; b[4]=5;b[8]=6; r.Write(L"Mouse",b,n);} MM q; q.SetCommandForDblClk(6,10); printf("%u -> %d ",n,q.LoadState(L"Software\\MouseProbe\\Bad")); Dump(q); });
 T("load huge",[&]{ { CSettingsStoreSP sp; auto&r=sp.Create(0,0); r.CreateKey(L"Software\\MouseProbe\\Bad"); BYTE b[20]; memset(b,0xff,20); r.Write(L"Mouse",b,20);} MM q; q.SetCommandForDblClk(6,10); printf("%d ",q.LoadState(L"Software\\MouseProbe\\Bad")); Dump(q); });
 T("store order",[&]{ MM q; for(int i=1;i<30;++i) q.SetCommandForDblClk(i*7,i); Bytes(q); });
 for(int k=0;k<5;++k) T("throwing",[&]{ struct TM:CMouseManager{ int k; void Serialize(CArchive&) override{ switch(k){case 0:AfxThrowUserException();case 1:AfxThrowMemoryException();case 2:AfxThrowArchiveException(3);case 3:AfxThrowFileException(3);case 4:AfxThrowNotSupportedException();} } } q; q.k=k; try{ printf("%d save %d ",k,q.SaveState()); }catch(CException*e){ printf("S %s ",e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } printf("load %d",q.LoadState()); });
 T("null read",[&]{ CSettingsStoreSP sp; auto&r=sp.Create(0,0); r.CreateKey(L"Software\\MouseProbe\\Bad"); r.Write(L"z",(LPBYTE)"",0); BYTE*b=(BYTE*)1; UINT n=9; int x=r.Read(L"z",&b,&n); printf("%d %d %u ",x,b==0?0:b==(BYTE*)1?1:2,n); b=(BYTE*)1;n=9; x=r.Read(L"nope",&b,&n); printf("%d %d %u ",x,b==0?0:b==(BYTE*)1?1:2,n); r.Write(L"y",5); b=(BYTE*)1; n=9; x=r.Read(L"y",&b,&n); printf("%d %d %u",x,b==0?0:b==(BYTE*)1?1:2,n); });
 T("order",[&]{ MM q; for(auto*s:{L"One",L"Two",L"Three",L"Four",L"Five",L"Six",L"Seven",L"A quite long name of a view",L"Another quite long name of a view with more letters"}) q.AddView((int)wcslen(s)*3+s[0],s); Dump(q); });
 T("class",[&]{ CRuntimeClass*c=RUNTIME_CLASS(CMouseManager); CObject*o=c->CreateObject(); printf("%s %d %u %d",c->m_lpszClassName,c->m_nObjectSize,c->m_wSchema,o->IsKindOf(c)); delete o; });
 T("global",[&]{ { MM q; printf("%d ",app.GetMouseManager()==&q);} auto*g=app.GetMouseManager(); printf("%d %d",g!=0,g==app.GetMouseManager()); });
 RegDeleteTreeW(HKEY_CURRENT_USER,L"Software\\MouseProbe"); TerminateProcess(GetCurrentProcess(),0); }
