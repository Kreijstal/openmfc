#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg; CString a = g_dir + L"a.dat"; { g_quiet = true; Doc d; d.EnableCompoundFile(); d.OnNewDocument(); auto* x = new Item(&d); x->Make(5); d.value = 0x41; printf("save %d\n", d.OnSaveDocument(a)); d.OnCloseDocument(); g_quiet = false; }
  CFile f(a, CFile::modeRead); std::vector<BYTE> b((size_t)f.GetLength()); f.Read(b.data(), (UINT)b.size()); f.Close();
  for (DWORD mode : {STGM_READ, STGM_READWRITE, STGM_READWRITE | STGM_SHARE_EXCLUSIVE, STGM_SHARE_DENY_WRITE, STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE}) { CComPtr<IStream> s; CreateStreamOnHGlobal(nullptr, TRUE, &s); s->Write(b.data(), (ULONG)b.size(), nullptr); s->Seek(LARGE_INTEGER{}, 0, nullptr); Doc d; d.EnableCompoundFile(); d.value = 0; CComPtr<IStream> l; l.Attach(new LStream(s, "S", nullptr));
    printf("mode %x size %d\n", mode, (int)b.size()); Step("load", [&] { HRESULT h = d.OnLoadDocumentFromStream(l, mode); printf(" =%x value %x\n", h, d.value); }); d.State(); Items(d); g_fail = 4; Step("load again fails", [&] { s->Seek(LARGE_INTEGER{}, 0, nullptr); HRESULT h = d.OnLoadDocumentFromStream(l, mode); printf(" =%x value %x\n", h, d.value); }); g_fail = 0; d.State(); }
  reg.~Reg(); Stop(); }
