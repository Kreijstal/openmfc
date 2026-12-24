#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
struct CommitStg : LStorage { std::vector<HRESULT> rs; using LStorage::LStorage; STDMETHODIMP Commit(DWORD f) override { HRESULT h = rs.empty() ? S_OK : rs[0]; if (!rs.empty()) rs.erase(rs.begin()); L("    %s.Commit(%x)=%x\n", n.c_str(), f, h); return h; } };
void PutContents(IStorage* s, const void* p, ULONG n) { CComPtr<IStream> t; s->CreateStream(L"Contents", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &t); if (n) t->Write(p, n, nullptr); }
struct Obj : CObject { void Serialize(CArchive& ar) override { printf("  Obj::Serialize doc%d\n", !!ar.m_pDocument); ar << 99; } };
int main() { Start(app); Reg reg;
  CString a = g_dir + L"a.dat", b = g_dir + L"b.dat";
  for (std::vector<HRESULT> rs : std::initializer_list<std::vector<HRESULT>>{{STG_E_NOTCURRENT}, {STG_E_NOTCURRENT, STG_E_MEDIUMFULL}, {STG_S_CONVERTED}, {S_FALSE}, {STG_E_ACCESSDENIED}, {STG_E_REVERTED, STG_E_REVERTED}}) {
    Doc d; auto* s = new CommitStg(Mem(), "R"); s->rs = rs; d.EnableCompoundFile(); d.m_bEmbedded = 1; d.SetRoot(s); d.OnNewDocument(); d.CDocument::SetModifiedFlag(TRUE); Step("commit", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); }
  { printf("---- contents\n"); Doc d; auto m = Mem(); auto* s = new LStorage(m, "R"); d.EnableCompoundFile(); d.m_bEmbedded = 1; d.SetRoot(s);
    Step("missing", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); d.SetRoot(s); PutContents(m, "", 0);
    Step("empty", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); d.SetRoot(s); PutContents(m, "abc", 3);
    Step("short", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); d.SetRoot(s); PutContents(m, "abcd\0\0\0\0", 8);
    Step("ok", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); Step("save fails same0", [&] { d.m_bSameAsLoad = 0; d.m_bRemember = 0; g_fail = 1; d.OnSaveDocument(nullptr); }); g_fail = 0; d.State(); d.m_bSameAsLoad = 1; d.m_bRemember = 1;
    PutContents(m, "abcd\0\0\0\0", 6); Step("load direct short", [&] { d.LoadFromStorage(); }); d.State();
    Obj o; Step("save object", [&] { d.SaveToStorage(&o); }); DumpS(m); d.State();
    d.value = 4; Step("embedded save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a); printf(" refs %d\n", s->r);
    d.SetRoot(s); d.m_bEmbedded = 1; d.m_strStorageName.Empty(); Step("embedded dosave copy b", [&] { g_choice = b; printf(" =%d\n", d.DoSave(nullptr, FALSE)); }); d.State(); DumpF(b); printf(" refs %d\n", s->r);
    Step("embedded dosave b", [&] { printf(" =%d\n", d.DoSave(nullptr, TRUE)); }); d.State(); printf(" refs %d\n", s->r);
    d.SetRoot(s); d.m_bEmbedded = 1; Step("embedded setpath", [&] { d.SetPathName(a, FALSE); }); d.State(); 
    d.m_bEmbedded = 1; Step("embedded open a", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); 
    d.m_bEmbedded = 1; d.SetRoot(s); Step("embedded new", [&] { printf(" =%d\n", d.OnNewDocument()); }); d.State(); 
    d.m_bEmbedded = 0; d.SetRoot(s); Step("not embedded new with root", [&] { printf(" =%d\n", d.OnNewDocument()); }); d.State(); printf(" refs %d\n", s->r);
    d.m_bEmbedded = 1; d.SetRoot(nullptr); Step("embedded new without root", [&] { printf(" =%d\n", d.OnNewDocument()); }); d.State();
    d.m_bEmbedded = 0; Step("new", [&] { printf(" =%d\n", d.OnNewDocument()); }); d.State(); Step("dosave null", [&] { g_choice.Empty(); printf(" =%d\n", d.DoSave(nullptr, TRUE)); }); d.State(); Step("dosave empty", [&] { printf(" =%d\n", d.DoSave(L"", TRUE)); }); d.State();
    Step("onsave empty", [&] { printf(" =%d\n", d.OnSaveDocument(L"")); }); d.State(); }
  { printf("---- names\n"); Doc d; d.EnableCompoundFile(); d.OnNewDocument(); d.OnSaveDocument(a); CString up = a; up.MakeUpper(); SetCurrentDirectoryW(g_dir);
    Step("upper", [&] { printf(" =%d\n", d.OnSaveDocument(up)); }); d.State(); Step("relative", [&] { printf(" =%d\n", d.OnSaveDocument(L"a.dat")); }); d.State(); Step("relative b", [&] { printf(" =%d\n", d.OnSaveDocument(L"b.dat")); }); d.State(); Step("full b", [&] { printf(" =%d\n", d.OnSaveDocument(b)); }); d.State();
    Step("open relative a", [&] { printf(" =%d\n", d.OnOpenDocument(L"a.dat")); }); d.State(); }
  { printf("---- setpath\n"); for (int comp = 0; comp < 2; ++comp) { Doc d; d.EnableCompoundFile(comp); d.OnNewDocument(); d.SetPathName(L"C:\\x\\y.z", TRUE); d.State("y.z"); d.m_bSameAsLoad = 1; d.SetPathName(L"C:\\x\\y.z", TRUE); d.State("again"); d.m_strStorageName = L"C:\\x\\y.z"; d.m_bSameAsLoad = 1; d.SetPathName(L"C:\\x\\y.z", TRUE); d.State("name same"); d.SetPathName(L"C:\\x\\q.z", TRUE); d.State("other"); d.m_bEmbedded = 1; d.m_bSameAsLoad = 1; d.SetPathName(L"C:\\x\\r.z", TRUE); d.State("emb"); d.m_bEmbedded = 1; d.SetPathName(nullptr, TRUE); d.State("null"); d.m_bEmbedded = 1; d.SetPathName(L"", TRUE); d.State("empty"); } }
  reg.~Reg(); Stop(); }
