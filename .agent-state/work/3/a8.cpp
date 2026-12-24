#include "ctl.h"
#include "ctlimpl.h"
struct DP : CDataPathProperty { bool inner = true;
 BOOL Open(COleControl* c, CFileException* e) override { Log("Open(ctl%d,e%d) ctl%d path'%ls'", c != 0, e != 0, GetControl() != 0, GetPath().GetString()); return inner ? CDataPathProperty::Open(c, e) : TRUE; }
 BOOL Open(LPCTSTR p, COleControl* c, CFileException* e) override { Log("Open('%ls',ctl%d,e%d) ctl%d", p, c != 0, e != 0, GetControl() != 0); return inner ? CDataPathProperty::Open(p, c, e) : TRUE; }
 BOOL Open(LPCTSTR p, CFileException* e) override { Log("Open('%ls',e%d) ctl%d", p, e != 0, GetControl() != 0); return inner ? CDataPathProperty::Open(p, e) : TRUE; }
 BOOL Open(CFileException* e) override { Log("Open(e%d) ctl%d path'%ls'", e != 0, GetControl() != 0, GetPath().GetString()); return TRUE; }
 void ResetData() override { Log("ResetData"); CDataPathProperty::ResetData(); } void Close() override { Log("Close"); }
 static void Slots() { DP d; void** t = *(void***)&d; auto find = [&](void* f, const char* n) { for (int i = 0; i < 80; ++i) if (t[i] == f) { Log("%s slot %d", n, i); return; } Log("%s ?", n); }; 
   union { BOOL (DP::*a)(LPCTSTR, CFileException*); void (DP::*b)(); BOOL (DP::*c)(LPCTSTR, COleControl*, CFileException*); BOOL (DP::*d)(COleControl*, CFileException*); BOOL (DP::*e)(CFileException*); BYTE* p; } u;
   auto slot = [&](const char* n) { BYTE* p = u.p; while (*p == 0xe9) p += 5 + *(int*)(p + 1); CStringA h; for (int i = 0; i < 26; ++i) h.AppendFormat("%02x ", p[i]); Log("%s %s", n, h.GetString()); };
   u.a = &DP::Open; slot("Open(path,e)"); u.b = &DP::ResetData; slot("ResetData"); u.c = &DP::Open; slot("Open(path,ctl,e)"); u.d = &DP::Open; slot("Open(ctl,e)"); u.e = &DP::Open; slot("Open(e)"); }
};
void T::Run() { DP::Slots(); auto* c = new Ctl; Site s; DP d; c->Load(L"http://x.invalid/1", d); SHOW(d.GetControl() == c); Log("'%ls'", d.GetPath().GetString()); c->m_xOleObject.SetClientSite(&s); c->Load(L"http://x.invalid/2", d); c->Load(L"", d); d.inner = false; c->Load(L"q", d); Log("'%ls'", d.GetPath().GetString()); c->ExternalRelease(); d.SetControl(nullptr); }
