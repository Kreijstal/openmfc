#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg; CString a = g_dir + L"a.dat", b = g_dir + L"b.dat";
  auto R = [] { return new LStorage(Mem(), "R"); };
  { g_quiet = true; Doc s; s.value = 5; s.OnSaveDocument(a); s.EnableCompoundFile(); s.OnNewDocument(); s.OnSaveDocument(b); s.OnCloseDocument(); } g_quiet = false;
  for (int emb = 0; emb < 2; ++emb) { printf("#### emb%d\n", emb);
  { Doc d; d.SetRoot(R()); d.m_bEmbedded = emb; Step("flat root new", [&] { printf(" =%d\n", d.OnNewDocument()); }); d.State(); }
  { Doc d; d.SetRoot(R()); d.m_bEmbedded = emb; Step("flat root save null", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); Step("flat root open null", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State();
    Step("flat root save a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); DumpF(a); }
  { Doc d; d.SetRoot(R()); d.m_bEmbedded = emb; Step("flat root open a", [&] { printf(" =%d\n", d.OnOpenDocument(a)); }); d.State(); }
  { Doc d; d.SetRoot(R()); d.m_bEmbedded = emb; Step("flat root open b", [&] { printf(" =%d\n", d.OnOpenDocument(b)); }); d.State(); }
  { Doc d; d.SetRoot(R()); d.m_bEmbedded = emb; d.m_bRemember = 0; Step("flat root copy a", [&] { printf(" =%d\n", d.OnSaveDocument(a)); }); d.State(); Step("dosave", [&] { d.m_bRemember = 0; printf(" =%d\n", d.DoSave(a, FALSE)); }); d.State(); }
  { Doc d; d.m_bEmbedded = emb; Step("flat no root open null", [&] { printf(" =%d\n", d.OnOpenDocument(nullptr)); }); d.State(); Step("flat no root save null", [&] { printf(" =%d\n", d.OnSaveDocument(nullptr)); }); d.State(); } }
  { Doc d; Step("onclose new", [&] { d.OnNewDocument(); d.EnableCompoundFile(); d.SetRoot(R()); d.m_bAutoDelete = FALSE; d.OnCloseDocument(); }); d.State(); }
  { Doc* d = new Doc; d->SetRoot(R()); Step("destroy with root", [&] { d->m_bAutoDelete = TRUE; d->OnCloseDocument(); }); }
  { Doc* d = new Doc; d->SetRoot(R()); auto* x = new Item(d); Step("plain destroy", [&] { delete d; }); printf(" item doc %d\n", !!x->GetDocument()); }
  { Doc* d = new Doc; Step("final release", [&] { d->m_bAutoDelete = TRUE; d->InternalRelease(); }); }
  reg.~Reg(); Stop(); }
