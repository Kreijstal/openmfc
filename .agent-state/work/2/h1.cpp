#include "ol.h"
AppT app;
int main() { Start(app); Reg reg; g_quiet = true; CString a = g_dir + L"some file.dat"; COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D"); LT t(&fac), t2(&fac); LDoc &d = Make(t), &e = Make(t2); e.Register(&fac, a); d.OnNewDocument(); Step("save", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); struct D : CDocument { D() { m_bAutoDelete = 0; } } p; for (LPCWSTR n : {a.GetString(), L"", (LPCWSTR)nullptr, L"C:\\dir\\"}) Try([&] { p.CDocument::ReportSaveLoadException(n, nullptr, FALSE, AFX_IDP_FAILED_TO_NOTIFY); }); e.Revoke(); reg.~Reg(); Stop(); }
