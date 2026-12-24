#include "ol.h"
AppT app;
int main() { Start(app); Reg reg; CString a = g_dir + L"a.dat", b = g_dir + L"b.dat"; COleObjectFactory fac(kDoc, RUNTIME_CLASS(LDoc), FALSE, L"T.D"), fac2(kDoc2, RUNTIME_CLASS(LDoc), FALSE, L"T.E");
  for (int comp = 0; comp < 2; ++comp) { printf("######## comp%d\n", comp); LT t; LDoc& d = Make(t); d.EnableCompoundFile(comp); d.LS("ctor"); Step("new", [&] { d.OnNewDocument(); }); d.LS(); 
    Step("register null path", [&] { printf(" =%d\n", d.Register(&fac, nullptr)); }); d.LS();
    Step("register a", [&] { printf(" =%d\n", d.Register(&fac, a)); }); d.LS(); printf(" fac same %d\n", d.m_pFactory == &fac); Step("register b other", [&] { printf(" =%d\n", d.Register(&fac2, b)); }); d.LS(); printf(" fac2 %d rot a%d b%d\n", d.m_pFactory == &fac2, d.InRot(a), d.InRot(b));
    Step("register null factory", [&] { printf(" =%d\n", d.Register(nullptr, a)); }); d.LS(); Step("revoke", [&] { d.Revoke(); }); d.LS(); printf(" rot a%d b%d\n", d.InRot(a), d.InRot(b)); Step("revoke", [&] { d.Revoke(); }); 
    t.m_pAttachedFactory = &fac; Step("new", [&] { d.OnNewDocument(); }); d.LS(); Step("save a", [&] { d.OnSaveDocument(a); }); d.LS(); Step("save a", [&] { d.OnSaveDocument(a); }); d.LS(); DumpF(a);
    Step("setpath", [&] { d.SetPathName(a, FALSE); }); Step("dosave b", [&] { d.DoSave(b, TRUE); }); d.LS(); d.State(); Step("copy a", [&] { g_choice = a; d.DoSave(nullptr, FALSE); }); d.LS();
    Step("open a", [&] { d.OnOpenDocument(a); }); d.LS(); g_fail = 1; Step("open b fails", [&] { d.OnOpenDocument(b); }); d.LS(); g_fail = 0; Step("open none", [&] { d.OnOpenDocument(g_dir + L"none"); }); d.LS();
    Step("open a", [&] { d.OnOpenDocument(a); }); g_fail = 1; Step("save b fails", [&] { d.OnSaveDocument(b); }); g_fail = 0; d.LS(); 
    { LDoc& e = Make(t); e.EnableCompoundFile(comp); Step("same file twice", [&] { printf(" =%d\n", e.OnOpenDocument(a)); }); e.LS(); }
    Step("close", [&] { d.OnCloseDocument(); }); d.LS(); }
  { LT t(&fac); LDoc& d = Make(t); d.EnableCompoundFile(); auto* s = new LStorage(Mem(), "R"); d.m_bEmbedded = 1; d.SetRoot(s); Step("emb new", [&] { d.OnNewDocument(); }); d.LS(); Step("emb save", [&] { d.OnSaveDocument(nullptr); }); d.LS(); Step("emb open", [&] { d.OnOpenDocument(nullptr); }); d.LS(); d.m_pFactory = nullptr; Step("no factory save", [&] { d.OnSaveDocument(nullptr); }); }
  reg.~Reg(); Stop(); }
