#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg; int fail = 0;
  { Doc& d = *new Doc; CComPtr<IStorage> m = Mem(), m2 = Mem(); auto* s = new LStorage(m, "R", &fail);
    d.EnableCompoundFile(); d.m_bEmbedded = TRUE; d.SetRoot(s);
    Step("new", [&] { d.OnNewDocument(); }); d.State();
    Item *x = nullptr, *y = nullptr; Step("items", [&] { x = new Item(&d); printf(" =%d\n", x->Make(1)); y = new Item(&d); printf(" =%d\n", y->Make(2)); }); d.State(); Items(d); d.value = 1;
    Step("save null", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); Items(d); DumpS(m);
    d.CDocument::SetModifiedFlag(TRUE); d.value = 2; Step("save null again", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); Items(d); 
    x->m_bNeedCommit = FALSE; Step("save null modified item", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); Items(d); 
    for (int f = 1; f <= 3; ++f) { fail = f; printf("--- storage error %d\n", f); Step("save", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); fail = 0; d.State(); Items(d); }
    DumpS(m);
    d.m_bSameAsLoad = FALSE; d.m_bRemember = FALSE; auto* s2 = new LStorage(m2, "Q", &fail); d.m_lpRootStg = s2;
    Step("save as embedding", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); Items(d); DumpS(m2);
    d.m_lpRootStg = s; d.m_bRemember = TRUE; Step("commit", [&] { d.CommitItems(FALSE); }); Items(d);
    d.m_lpRootStg = s; Step("save", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State();
    Step("delete x", [&] { x->Delete(TRUE); });
    Step("direct SaveToStorage", [&] { d.SaveToStorage(nullptr); }); d.State(); Items(d);
    Step("open null", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); Items(d);
    for (int f = 4; f <= 4; ++f) { fail = f; Step("open fails", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); fail = 0; d.State(); Items(d); }
    d.SetRoot(s); g_fail = 1; Step("open fails", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); g_fail = 0; d.State(); Items(d);
    Step("DeleteContents", [&] { d.DeleteContents(); }); d.State();
    printf("refs s %d s2 %d\n", s->r, s2->r); 
    Step("close", [&] { d.OnCloseDocument(); }); d.State(); }
  reg.~Reg(); Stop(); }
