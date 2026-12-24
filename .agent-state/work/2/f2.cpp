#include "ol.h"
AppT app; LDoc* g_d;
void Show(const char* w = "") { g_d->LS(w); }
struct Sink { };
void Lock(LDoc& d, const char* n) { printf("   [%s] lock%d ref%d user%d\n", n, d.m_bVisibleLock, d.m_dwRef, AfxOleGetUserCtrl()); }
int main() { Start(app); Reg reg; CString a = g_dir + L"a.dat", b = g_dir + L"b.dat"; COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D");
  { LT t(&fac); LDoc& d = Make(t); g_d = &d; d.EnableCompoundFile(); d.OnNewDocument(); Step("save a", [&] { d.OnSaveDocument(a); }); Show(); Step("save a same", [&] { d.OnSaveDocument(a); }); Show(); CString up = a; up.MakeUpper(); Step("save upper", [&] { d.OnSaveDocument(up); }); Show(); 
    Step("new registered", [&] { d.OnNewDocument(); }); Show(); d.OnSaveDocument(a); Step("open same", [&] { d.OnOpenDocument(a); }); Show(); Step("open b fails", [&] { d.OnOpenDocument(b); }); Show();
    d.OnOpenDocument(a); g_fail = 1; Step("open a fails", [&] { d.OnOpenDocument(a); }); g_fail = 0; Show(); d.OnOpenDocument(a);
    { CComPtr<IRunningObjectTable> r; GetRunningObjectTable(0, &r); CComPtr<IUnknown> u; printf("rot get %x", r->GetObject(d.m_lpMonikerROT, &u)); printf(" same%d ref%d", u == static_cast<IUnknown*>(&d.m_xPersistFile), d.m_dwRef); u.Release(); printf(" ref%d in%d\n", d.m_dwRef, d.InRot()); }
    for (int e = 1; e < 5; ++e) { auto* m = d.GetMoniker((OLEGETMONIKER)e); printf(" mon%d %d same%d", e, !!m, m == d.m_lpMonikerROT); } printf("\n"); Step("close", [&] { d.OnCloseDocument(); }); Show(); 
    d.m_strPathName = L"C:\\q\\r.s"; for (int e = 1; e < 5; ++e) { auto* m = d.GetMoniker((OLEGETMONIKER)e); printf(" mon%d %d", e, !!m); } d.m_strPathName.Empty(); d.m_strMoniker = L"C:\\zz"; printf(" bystr %d\n", !!d.GetMoniker(OLEGETMONIKER_FORCEASSIGN)); d.m_strMoniker.Empty(); }
  { LT t; LDoc& d = Make(t); g_d = &d; d.EnableCompoundFile(); auto* s = new LStorage(Mem(), "R"); d.SetRoot(s); d.m_bRemember = 0; Step("no factory save", [&] { d.OnSaveDocument(nullptr); }); Step("emb open", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); Show(); 
    d.m_pFactory = &fac; Step("factory SaveToStorage", [&] { Item* x = nullptr; d.SaveToStorage(nullptr); }); }
  { printf("---- defer\n"); LT t; LDoc& d = Make(t); g_d = &d; for (int k = 0; k < 7; ++k) for (int sc = 0; sc < 3; ++sc) { SCODE codes[] = {S_OK, E_OUTOFMEMORY, E_FAIL}; d.BeginDeferErrors(); int defer = d.m_bDeferErrors; auto rep = [&](CException* e) { d.ReportSaveLoadException(L"C:\\x.y", e, FALSE, AFX_IDP_FAILED_TO_OPEN_DOC); };
      if (k == 1) { CFileException e(CFileException::fileNotFound, 2); rep(&e); } if (k == 2) { auto* e = new CFileException(CFileException::sharingViolation, 32); rep(e); printf(" kept%d", d.m_pLastException == e); } if (k == 3) { try { AfxThrowOleException(E_ABORT); } catch (CException* e) { rep(e); } } if (k == 4) { try { AfxThrowUserException(); } catch (CException* e) { rep(e); } } if (k == 5) rep(nullptr); if (k == 6) { try { AfxThrowOleException(E_ABORT); } catch (CException* e) { rep(e); } auto* e = new CFileException(CFileException::diskFull, 112); rep(e); }
      printf(" k%d in%x defer%d last%d", k, codes[sc], defer, !!d.m_pLastException); SCODE r = d.EndDeferErrors(codes[sc]); printf(" -> %x defer%d last%d\n", r, d.m_bDeferErrors, !!d.m_pLastException); }
    d.BeginDeferErrors(); d.BeginDeferErrors(); printf("nested %d", d.m_bDeferErrors); }
  { printf("---- locks\n"); LT t; LDoc& d = Make(t); g_d = &d; for (int user = 0; user < 2; ++user) { AfxOleSetUserCtrl(user); Lock(d, "start"); Step("on", [&] { d.UpdateVisibleLock(TRUE, FALSE); }); Lock(d, "TF"); Step("on", [&] { d.UpdateVisibleLock(TRUE, TRUE); }); Lock(d, "TT"); Step("off", [&] { d.UpdateVisibleLock(FALSE, FALSE); }); Lock(d, "FF"); Step("off", [&] { d.UpdateVisibleLock(FALSE, TRUE); }); Lock(d, "FT"); 
      Step("on off", [&] { d.UpdateVisibleLock(TRUE, FALSE); d.UpdateVisibleLock(FALSE, TRUE); }); Lock(d, "T FT"); Step("lockext", [&] { d.LockExternal(TRUE, FALSE); Lock(d, "ext TF"); d.LockExternal(FALSE, FALSE); Lock(d, "ext FF"); d.LockExternal(TRUE, FALSE); d.LockExternal(FALSE, TRUE); Lock(d, "ext T FT"); });
      Step("showviews", [&] { d.Views(TRUE); Lock(d, "show"); d.Views(FALSE); Lock(d, "hide"); }); }
      d.UpdateVisibleLock(TRUE, FALSE); Step("close locked", [&] { d.OnCloseDocument(); }); Lock(d, "closed"); }
  { LT t(&fac); auto* d = (LDoc*)t.CreateNewDocument(); d->OnNewDocument(); d->OnSaveDocument(b); d->UpdateVisibleLock(TRUE, FALSE); g_d = d; Show("auto"); Step("close auto", [&] { d->OnCloseDocument(); }); d = (LDoc*)t.CreateNewDocument(); g_quiet = true; d->OnNewDocument(); g_quiet = false; d->UpdateVisibleLock(TRUE, FALSE); Lock(*d, "auto2"); Step("hide auto", [&] { d->UpdateVisibleLock(FALSE, TRUE); printf(" alive\n"); }); }
  reg.~Reg(); Stop(); }
