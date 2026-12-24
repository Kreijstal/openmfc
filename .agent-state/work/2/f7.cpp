#include "ol.h"
AppT app;
int main() { Start(app); Reg reg; g_quiet = true; CString a = g_dir + L"a.dat"; { CFile f(a, CFile::modeCreate | CFile::modeWrite); f.Write("aaaa\0\0\0\0", 8); } COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D");
  for (int registered = 0; registered < 2; ++registered) for (int locked = 0; locked < 2; ++locked) for (int op = 0; op < 10; ++op) for (int user = 0; user < 2; ++user) { g_quiet = true; AfxOleSetUserCtrl(user); LT t(&fac); LDoc& d = Make(t); if (registered) d.OnOpenDocument(a); else d.m_strPathName = a; if (locked) d.UpdateVisibleLock(TRUE, FALSE); DWORD r0 = d.m_dwRegister; int ref = d.m_dwRef; printf("reg%d locked%d user%d op%d\n", registered, locked, user, op); g_quiet = false;
    if (op < 4) d.UpdateVisibleLock(op & 1, op >> 1); else if (op < 8) d.LockExternal(op & 1, (op >> 1) & 1); else d.Views(op & 1); printf("  ref %d->%d lock%d reg%d user%d", ref, d.m_dwRef, d.m_bVisibleLock, d.m_dwRegister ? d.m_dwRegister == r0 ? 1 : 2 : 0, AfxOleGetUserCtrl()); printf(" rot%d\n", d.InRot()); g_quiet = true; d.OnCloseDocument(); d.UpdateVisibleLock(FALSE, TRUE); }
  reg.~Reg(); Stop(); }
