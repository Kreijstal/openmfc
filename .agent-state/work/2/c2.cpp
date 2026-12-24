#include "oi.h"
AppT app; using Doc = DocT<COleDocument>;
struct PItem : CDocItem { PItem(){} void Serialize(CArchive& ar) override { CDocItem::Serialize(ar); } };
struct Plain : CDocument { Plain() { m_bAutoDelete = FALSE; } };
int main() { Start(app); Reg reg; Doc d, e; CMemFile f; f.Write("abcdefgh", 8);
  Step("with doc", [&] { f.SeekToBegin(); CArchive ar(&f, CArchive::load); ar.m_pDocument = &d; auto* p = new PItem; e.AddItem(p); p->Serialize(ar); printf(" d%d e%d own%d\n", (int)d.m_docItemList.GetCount(), (int)e.m_docItemList.GetCount(), p->GetDocument() == &e); });
  Step("without", [&] { f.SeekToBegin(); CArchive ar(&f, CArchive::load); ar.m_pDocument = &d; auto* p = new PItem; p->Serialize(ar); printf(" d%d own%d\n", (int)d.m_docItemList.GetCount(), p->GetDocument() == &d); });
  Step("storing", [&] { CMemFile g; CArchive ar(&g, CArchive::store); ar.m_pDocument = &d; auto* p = new PItem; p->Serialize(ar); ar.Close(); printf(" d%d own%d len %d\n", (int)d.m_docItemList.GetCount(), !!p->GetDocument(), (int)g.GetLength()); });
  Step("not ole doc", [&] { f.SeekToBegin(); Plain x; CArchive ar(&f, CArchive::load); ar.m_pDocument = &x; auto* p = new PItem; p->Serialize(ar); printf(" own%d\n", !!p->GetDocument()); });
  g_quiet = true; reg.~Reg(); Stop(); }
