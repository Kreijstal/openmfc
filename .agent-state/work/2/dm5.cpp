#include "mfs.h"
static void Dump(CMemFile&m){ ULONGLONG n=m.GetLength(); m.SeekToBegin(); std::vector<BYTE> v((size_t)n+4); m.Read(v.data(),(UINT)n); printf("bytes %d:",(int)n); for(size_t i=0;i<n;i+=4){ int x=*(int*)&v[i]; printf(x>-100000&&x<100000?" %d":" %x",x);} puts(""); }
static void Save(const char*t,Mgr&m){ printf("== %s\n",t); CMemFile f; { CArchive ar(&f,CArchive::store); CDockingManager::m_bSavingState=TRUE; m.Serialize(ar); CDockingManager::m_bSavingState=FALSE; } Dump(f); }
int main(){ World w; SetUnhandledExceptionFilter(Crash); auto&a=w.a,&b=w.b,&c=w.c,&d=w.d; Mgr&m=w.fr.m(); logging=false; for(auto*p:{&a,&b,&c,&d}) p->SetMiniFrameRTC(RUNTIME_CLASS(CPaneFrameWnd));
 Save("docked 4",m); a.ShowPane(FALSE,FALSE,FALSE); Save("a hidden",m); a.ShowPane(TRUE,FALSE,FALSE); 
 b.DockToWindow(&a,CBRS_ALIGN_BOTTOM); Pump(); Save("b below a",m);
 c.AttachToTabWnd(&d,DM_SHOW,TRUE,0); Pump(); Save("c tab d",m);
 a.FloatPane(CRect(300,100,600,400)); Pump(); Save("a floats",m);
 m.AddHiddenMDITabbedBar(&a); Save("hidden mdi a",m); m.RemoveHiddenMDITabbedBar(&a);
 b.SetAutoHideMode(TRUE,CBRS_ALIGN_LEFT,0,FALSE); Pump(); Save("b autohide",m);
 Done(); }
