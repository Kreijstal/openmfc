#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
void PutContents(IStorage* s, const void* p, ULONG n) { CComPtr<IStream> t; s->CreateStream(L"Contents", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &t); if (n) t->Write(p, n, nullptr); }
struct ErrStg : LStorage { HRESULT open = S_OK, create = S_OK; using LStorage::LStorage; STDMETHODIMP OpenStream(const OLECHAR* w, void* a, DWORD m, DWORD b, IStream** o) override { if (open) { L("    OpenStream=%x\n", open); *o = nullptr; return open; } return LStorage::OpenStream(w, a, m, b, o); } STDMETHODIMP CreateStream(const OLECHAR* w, DWORD m, DWORD a, DWORD b, IStream** o) override { if (create) { L("    CreateStream=%x\n", create); *o = nullptr; return create; } return LStorage::CreateStream(w, m, a, b, o); } };
int main() { Start(app); Reg reg;
  CString a = g_dir + L"a.dat", b = g_dir + L"b.dat", c = g_dir + L"c.dat";
  for (auto e : {STG_E_ACCESSDENIED, STG_E_FILENOTFOUND, STG_E_SHAREVIOLATION, STG_E_INSUFFICIENTMEMORY, E_FAIL}) for (HRESULT f : {S_OK, (HRESULT)STG_E_ACCESSDENIED}) { Doc d; auto m = Mem(); auto* s = new ErrStg(m, "R"); s->open = e; s->create = f; d.EnableCompoundFile(); d.m_bEmbedded = 1; d.SetRoot(s); PutContents(m, "abcd\0\0\0\0", 8);
    Step("stream error", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); DumpS(m); }
  g_quiet = true;
  for (int root = 0; root < 3; ++root) for (int same = 0; same < 2; ++same) for (int name = 0; name < 3; ++name) for (int path = 0; path < 3; ++path) for (int fl = 0; fl < 2; ++fl) for (int emb = 0; emb < 2; ++emb) {
    CString n[] = {L"", a, b}; { Doc x; x.EnableCompoundFile(); x.OnNewDocument(); x.value = 1; x.OnSaveDocument(a); x.OnCloseDocument(); }
    Doc d; d.EnableCompoundFile(); if (root == 0) d.OnNewDocument(); if (root == 1) { d.OnOpenDocument(a); } if (root == 2) d.SetRoot(new LStorage(Mem(), "R"));
    d.m_bSameAsLoad = same; d.m_strStorageName = n[name]; d.m_strPathName = n[path]; d.m_bEmbedded = emb; d.value = 7; g_fail = fl; printf("root%d same%d name%d path%d fail%d emb%d ", root, same, name, path, fl, emb); g_quiet = false;
    struct Q { ~Q() { g_quiet = true; } } q; g_quiet = true; BOOL r = -1; Try([&] { r = d.OnSaveDocument(a); }); g_fail = 0; int s1 = d.m_bSameAsLoad, rem = d.m_bRemember; STATSTG t{}; if (d.m_lpRootStg) d.m_lpRootStg->Stat(&t, 0); printf("=%d same%d rem%d emb%d n'%s' p'%s' root %s", r, s1, rem, d.m_bEmbedded, P(d.m_strStorageName).c_str(), P(d.m_strPathName).c_str(), t.pwcsName && wcsstr(t.pwcsName, L"STO") ? "temp" : P(t.pwcsName).c_str());
    d.m_bAutoDelete = FALSE; d.SetRoot(nullptr); CComPtr<IStorage> s; StgOpenStorage(a, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0, &s); CComPtr<IStream> z; int v = -1; if (s) s->OpenStream(L"Contents", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &z); if (z) z->Read(&v, 4, nullptr); printf(" file %d\n", v); }
  for (int same = 0; same < 2; ++same) { Doc d; d.OnNewDocument(); d.m_strStorageName = L"C:\\x\\y.z"; d.m_bSameAsLoad = same; d.m_bEmbedded = 1; d.SetPathName(L"C:\\x\\Y.Z", TRUE); d.State("equal"); d.m_bSameAsLoad = same; SetCurrentDirectoryW(L"C:\\"); d.SetPathName(L"x\\y.z", TRUE); d.State("relative"); }
  reg.~Reg(); Stop(); }
