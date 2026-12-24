#include "ost.h"
AppT app; using Doc = DocT<COleDocument>;
struct Plain : CDocItem { ~Plain() { L("  ~plain\n"); } void OnFinalRelease() override { L("  plain.Final\n"); CDocItem::OnFinalRelease(); } };
struct SItem : COleServerItem { int n; SItem(COleServerDoc* d, BOOL a, int k) : COleServerItem(d, a), n(k) {} BOOL OnDraw(CDC*, CSize&) override { return TRUE; } void OnFinalRelease() override { L("  sitem%d.Final doc%d\n", n, !!GetDocument()); COleServerItem::OnFinalRelease(); } ~SItem() { L("  ~sitem%d doc%d\n", n, !!GetDocument()); } };
struct SDoc : DocT<COleServerDoc> { COleServerItem* OnGetEmbeddedItem() override { return nullptr; } };
struct It : Item { using Item::Item; ~It() { L("  ~it doc%d\n", !!GetDocument()); } };
int main() { Start(app); Reg reg;
  { Doc* d = new Doc; for (int r = 1; r < 3; ++r) { auto* x = new It(d); x->m_dwRef = r; x->extra = r; auto* p = new Plain; p->m_dwRef = r; d->AddItem(p); } Step("refs", [&] { delete d; }); }
  { Stub s; Doc* d = new Doc; auto* x = new It(d); x->m_lpObject = &s; Step("object", [&] { delete d; }); printf("stub %d\n", s.r); }
  { SDoc* d = new SDoc; auto* a = new SItem(d, TRUE, 1); auto* b = new SItem(d, FALSE, 2); printf("ref %d %d auto %d %d\n", a->m_dwRef, b->m_dwRef, a->m_bAutoDelete, b->m_bAutoDelete); Step("server delete", [&] { delete d; }); }
  { SDoc* d = new SDoc; auto* a = new SItem(d, TRUE, 1); a->m_dwRef = 3; auto* b = new SItem(d, FALSE, 2); b->m_dwRef = 2; Step("server delete refs", [&] { delete d; }); }
  { SDoc* d = new SDoc; auto* a = new SItem(d, TRUE, 1); auto* b = new SItem(d, FALSE, 2); Step("server contents", [&] { d->DeleteContents(); }); d->State(); Step("server delete", [&] { delete d; }); }
  { Doc* d = new Doc; Stub s; auto* x = new It(d); x->m_lpObject = &s; x->m_dwRef = 2; Step("contents ref2", [&] { d->DeleteContents(); }); d->State(); printf("ref %d obj%d doc%d\n", x->m_dwRef, !!x->m_lpObject, !!x->GetDocument()); }
  reg.~Reg(); Stop(); }
