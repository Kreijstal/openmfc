#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg;
  for (int comp = 0; comp < 2; ++comp) { printf("######## comp%d\n", comp); g_quiet = false;
    CString a = g_dir + L"a.dat", b = g_dir + L"b.dat";
    Doc& d = *new Doc; d.EnableCompoundFile(comp); d.OnNewDocument(); Item *x, *y;
    Step("items", [&] { x = new Item(&d); printf(" =%d\n", x->Make(1)); y = new Item(&d); printf(" =%d\n", y->Make(2)); }); d.State(); Items(d); d.value = 1;
    Step("save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); Items(d); DumpF(a);
    Step("save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); Items(d); 
    d.value = 2; Step("save b", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State(); Items(d); DumpF(b);
    for (int f = 1; f < 5; f += 3) { g_fail = f; Step("save a fails", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); g_fail = 0; d.State(); Items(d); DumpF(a);
    g_fail = f; Step("save b fails", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); g_fail = 0; d.State(); Items(d); DumpF(b); }
    Step("delete x", [&] { x->Delete(TRUE); }); d.State(); Items(d);
    d.value = 3; Step("save b", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State(); Items(d); DumpF(b); 
    d.value = 4; g_choice = a; Step("copy a", [&] { printf(" =%d\n", d.DoSave(nullptr, FALSE)); }); d.State(); Items(d); DumpF(a); 
    Step("close", [&] { d.OnCloseDocument(); }); d.State(); DumpF(b);
    { Doc e; e.EnableCompoundFile(comp); Step("load", [&] { printf(" =%d\n", e.OnOpenDocument(b)); }); e.State(); Items(e); printf(" value %d\n", e.value); 
      Step("load again", [&] { printf(" =%d\n", e.OnOpenDocument(b)); }); e.State(); Items(e); 
      g_fail = 4; Step("load fails", [&] { printf(" =%d\n", e.OnOpenDocument(b)); }); g_fail = 0; e.State(); Items(e); e.readmore = 0; 
      Step("close", [&] { e.OnCloseDocument(); }); }
    DeleteFileW(a); DeleteFileW(b); }
  reg.~Reg(); Stop(); }
