#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg;
  { Doc& d = *new Doc; CComPtr<IStorage> m = Mem(), m2 = Mem(), m3 = Mem(); auto *s = new LStorage(m, "R"), *q = new LStorage(m2, "Q"), *z = new LStorage(m3, "Z");
    d.EnableCompoundFile(); d.m_bEmbedded = TRUE; d.SetRoot(s); d.OnNewDocument(); auto *x = new Item(&d), *y = new Item(&d); g_quiet = true; x->Make(1); y->Make(2); g_quiet = false;
    for (int ok = 0; ok < 2; ++ok) for (int mode = 0; mode < 3; ++mode) { printf("#### ok%d mode%d\n", ok, mode);
      d.SetRoot(s); g_quiet = true; d.m_bSameAsLoad = TRUE; d.OnSaveDocument(nullptr); d.CommitItems(FALSE); if (mode) { d.m_bSameAsLoad = FALSE; d.m_bRemember = FALSE; d.SetRoot(q); d.OnSaveDocument(nullptr); if (mode == 2) d.SetRoot(s); } g_quiet = false; Items(d);
      Step("commit null", [&] { d.CommitItems(ok, nullptr); }); Items(d); g_quiet = true; d.SetRoot(s); d.m_bSameAsLoad = TRUE; d.OnSaveDocument(nullptr); d.CommitItems(FALSE); if (mode) { d.m_bSameAsLoad = FALSE; d.SetRoot(q); d.OnSaveDocument(nullptr);  if (mode == 2) d.SetRoot(s); } g_quiet = false;
      Step("commit storage", [&] { d.CommitItems(ok, q); }); Items(d); 
      Step("commit z", [&] { d.CommitItems(ok, z); }); Items(d);
    } }
  reg.~Reg(); Stop(); }
