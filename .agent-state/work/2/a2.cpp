#include "od.h"
AppT app; using Doc = DocT<COleDocument>;
void Write(LPCWSTR p, const void* d, UINT n) { CFile f(p, CFile::modeCreate | CFile::modeWrite); f.Write(d, n); }
void Run(bool comp) {
    printf("################ comp%d\n", comp);
    CString a = g_dir + L"a.dat", b = g_dir + L"b.dat", c = g_dir + L"c.dat", none = g_dir + L"none.dat";
    { g_quiet = true; Doc s; s.EnableCompoundFile(comp); s.OnNewDocument(); s.value = 1; s.OnSaveDocument(a); s.OnCloseDocument(); }
    g_quiet = false; Write(c, "just text, no storage", 21);
    for (int f = 1; f <= 4; ++f) { printf("---- fail %d\n", f);
        { g_quiet = true; Doc d; d.EnableCompoundFile(comp); d.OnNewDocument(); d.OnOpenDocument(a); g_quiet = false;
        d.value = 2; d.CDocument::SetModifiedFlag(TRUE); g_fail = f; 
        Step("save b fails", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State(); DumpF(a); DumpF(b);
        Step("save a fails", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a);
        g_fail = 0; d.value = 3; Step("save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a); 
        g_fail = f; Step("open a fails", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); 
        g_fail = 0; Step("save a after", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a);
        g_quiet = true; } g_quiet = false; DeleteFileW(b); }
    { Doc d; d.EnableCompoundFile(comp); 
      Step("fresh open none", [&] { printf(" =%d\n", d.OnOpenDocument(none)); }); d.State(); 
      Step("open text", [&] { printf(" =%d\n", d.OnOpenDocument(c)); }); d.State();
      Step("open null", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State();
      Step("open empty", [&] { printf(" =%d\n", d.OnOpenDocument(L"")); }); d.State();
      Step("open a", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); 
      d.CDocument::SetModifiedFlag(TRUE); Step("open none modified", [&] { printf(" =%d\n", d.OnOpenDocument(none)); }); d.State(); 
      Step("open a", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); 
      d.readmore = true; Step("open short", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); d.readmore = false;
      Step("save bad path", [&] { printf(" =%d\n", d.OnSaveDocument(g_dir + L"no\\such.dat")); }); d.State();
      SetFileAttributesW(c, FILE_ATTRIBUTE_READONLY);
      Step("save readonly", [&] { printf(" =%d\n", d.OnSaveDocument(c)); }); d.State(); DumpF(c); 
      Step("open a", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State();
      Step("save null", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State();
      Step("save empty", [&] { printf(" =%d\n", d.OnSaveDocument(L"")); }); d.State(); }
    { Doc d; d.EnableCompoundFile(comp); Step("fresh save null", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); }
    { Doc d; d.EnableCompoundFile(comp); Step("fresh save a without new", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a); }
    SetFileAttributesW(a, FILE_ATTRIBUTE_READONLY);
    { Doc d; d.EnableCompoundFile(comp); Step("open read only", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); d.value = 77; Step("save read only", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a); Step("save b", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State(); DumpF(b); }
    SetFileAttributesW(a, 0x80);
    { Doc d, e; d.EnableCompoundFile(comp); e.EnableCompoundFile(comp); Step("open twice", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); Step("second", [&] { printf(" =%d\n", e.OnOpenDocument(a)); }); e.State(); e.value = 5; Step("second save", [&] { printf(" =%d\n", e.OnSaveDocument(a)); }); e.State(); }
    HANDLE h = CreateFileW(a, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    { Doc d; d.EnableCompoundFile(comp); Step("open locked", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); Step("save locked", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); }
    CloseHandle(h);
    SetFileAttributesW(c, 0x80); DeleteFileW(a); DeleteFileW(b); DeleteFileW(c);
}
int main(int, char**) { Start(app);
#ifdef FLAT
 Run(false);
#else
 Run(true);
#endif
 Stop(); }
