#include "od.h"
AppT app; using Doc = DocT<COleDocument>;
struct Co : Doc { Co() { EnableCompoundFile(); } };
void Run(Doc& d, const char* n) {
    CString a = g_dir + L"a.dat", b = g_dir + L"b.dat"; printf("######## %s\n", n); d.State("ctor");
    Step("new", [&] { d.OnNewDocument(); }); d.State();
    d.CDocument::SetModifiedFlag(TRUE); d.value = 1;
    Step("save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a);
    Step("setpath", [&] { d.SetPathName(a, TRUE); }); d.State();
    d.value = 2; d.CDocument::SetModifiedFlag(TRUE);
    Step("save a again", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a);
    d.value = 3; Step("save b", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State(); DumpF(a); DumpF(b);
    d.value = 4; Step("dosave a", [&] { printf(" =%d\n", d.DoSave(a, TRUE)); }); d.State(); DumpF(a); DumpF(b);
    d.value = 5; g_choice = b; Step("dosave copy b", [&] { printf(" =%d\n", d.DoSave(nullptr, FALSE)); }); d.State(); DumpF(a); DumpF(b);
    d.value = 9; Step("open b", [&] { printf(" =%d v%d\n", d.OnOpenDocument(b), d.value); }); d.State();
    d.value = 9; Step("open a", [&] { printf(" =%d v%d\n", d.OnOpenDocument(a), d.value); }); d.State();
    Step("close", [&] { d.OnCloseDocument(); }); d.State(); DumpF(a); DumpF(b);
    DeleteFileW(a); DeleteFileW(b);
}
int main() { Start(app); { Doc d; Run(d, "flat"); } { Co d; Run(d, "compound"); } Stop(); }
