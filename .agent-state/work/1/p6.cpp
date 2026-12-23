#define NOPOS
#include "h.h"
void Reg(HKEY root,std::wstring path,int d=0){ HKEY k; if(RegOpenKeyExW(root,path.c_str(),0,KEY_READ,&k)) { printf("no key %ls\n",path.c_str()); return; } wchar_t n[200]; BYTE v[2000]; DWORD t; for(DWORD i=0;;++i){ DWORD nl=200,vl=2000; if(RegEnumValueW(k,i,n,&nl,0,&t,v,&vl)) break; printf("%*s%ls type %lu:",d*2,"",n,t); for(DWORD j=0;j<vl;++j) printf(" %02x",v[j]); puts(""); } for(DWORD i=0;;++i){ DWORD nl=200; if(RegEnumKeyExW(k,i,n,&nl,0,0,0,0)) break; printf("%*s[%ls]\n",d*2,"",n); Reg(root,path+L"\\"+n,d+1);} RegCloseKey(k); }
#define KEY L"Software\\OpenMfcProbe"
struct SP : FP { SP(const char*s):FP(s){} };
struct CB : Frame { };
BEGIN
  SHDeleteKeyW(HKEY_CURRENT_USER,KEY);
  g_log=0; Frame f; f.Make(); f.EnableDocking(CBRS_ALIGN_ANY); f.Names(); SP a("a"),b("b"),c("c");
  a.Make(&f,100); b.Make(&f,101); c.Make(&f,102); for(SP*p:{&a,&b,&c}) p->EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&a); f.DockPane(&b); f.DockPane(&c,AFX_IDW_DOCKBAR_LEFT); f.ShowWindow(SW_SHOW); f.RecalcLayout(); Pump();
  b.m_recentDockInfo.m_nRecentTabNumber=3; b.m_recentDockInfo.m_dwRecentAlignmentToFrame=0x4000; 
  g_log=1; T(a.SaveState()) T(b.SaveState(L"Prof",7)) T(c.SaveState(L"Prof",5,0x1f)) c.FloatPane(CRect(300,300,400,350),DM_STANDARD,true); c.Dump("float"); T(c.SaveState(L"FL")) Reg(HKEY_CURRENT_USER,KEY); a.Dump("a");b.Dump("b");c.Dump("c");
  puts("#### load"); a.m_nID=0; a.m_recentDockInfo.m_rectRecentFloatingRect=CRect(0,0,0,0); a.m_rectSavedDockedRect=CRect(0,0,0,0); T(a.LoadState(L"FL",102)) a.Dump("a from c"); a.m_nID=0; T(a.LoadState(L"Prof",7)) a.Dump("a from b"); T(a.LoadState(L"Nix")) a.Dump("nix"); 
  T(b.LoadState(L"Prof",5,0x1f)) b.Dump("b from c"); { SP d("d"); T(d.LoadState(L"Prof",7)) d.Dump("no window"); T(d.SaveState(L"Prof",9)) }
  puts("#### setdockstate"); T(a.LoadState(L"FL",102)) T(a.SetDockState(&f.m_dockManager)) a.Dump("sds"); T(b.LoadState(L"Prof",7)) T(b.SetDockState(&f.m_dockManager)) b.Dump("sds");
  T(c.LoadState(L"FL",102)) c.m_bRecentVisibleState=TRUE; T(c.SetDockState(&f.m_dockManager)) c.Dump("sds");
  a.m_bRecentVisibleState=TRUE; a.m_recentDockInfo.m_dwRecentAlignmentToFrame=CBRS_ALIGN_BOTTOM; T(a.SetDockState(&f.m_dockManager)) a.Dump("sds vis bottom"); 
  a.m_recentDockInfo.m_dwRecentAlignmentToFrame=0; T(a.SetDockState(&f.m_dockManager)) a.Dump("sds align 0"); 
  a.m_bRecentFloatingState=TRUE; T(a.SetDockState(&f.m_dockManager)) a.Dump("sds float"); 
  puts("#### serialize"); { CMemFile m; { CArchive ar(&m,CArchive::store); T(a.Serialize(ar)) } printf("len %d\n",(int)m.GetLength()); }
  puts("#### frame save"); T(app.SaveState(&f)) app.CleanState();
  puts("end"); END; }
