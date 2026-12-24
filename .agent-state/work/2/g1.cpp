#include "od.h"
AppT app; struct SD : DocT<COleServerDoc> { DECLARE_DYNCREATE(SD) COleServerItem* OnGetEmbeddedItem() override { return nullptr; } using COleServerDoc::m_bDeferErrors; using COleServerDoc::m_pLastException; }; IMPLEMENT_DYNCREATE(SD, COleServerDoc)
struct T : CMultiDocTemplate { T() : CMultiDocTemplate(0, RUNTIME_CLASS(SD), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView)) {} void LoadTemplate() override {} };
int main() { Start(app); 
  for (int comp = 0; comp < 2; ++comp) { T t; SD& d = *(SD*)t.CreateNewDocument(); d.m_bAutoDelete = FALSE; d.EnableCompoundFile(comp); IPersistStorage* p = nullptr; d.ExternalQueryInterface(&IID_IPersistStorage, (void**)&p); d.m_bAutoDelete = FALSE; d.value = 0x11; int fail = 0;
    CComPtr<IStorage> m = Mem(), m2 = Mem(); auto *s = new LStorage(m, "R", &fail), *q = new LStorage(m2, "Q", &fail);
    auto St = [&](const char* w) { d.State(w); printf("   defer%d last%d refs R%d Q%d user%d\n", d.m_bDeferErrors, !!d.m_pLastException, s->r, q->r, AfxOleGetUserCtrl()); };
    AfxOleSetUserCtrl(FALSE); Step("InitNew", [&] { printf(" =%x\n", p->InitNew(s)); }); St(""); Step("Save same", [&] { printf(" =%x\n", p->Save(s, TRUE)); }); St(""); Step("SaveCompleted", [&] { printf(" =%x\n", p->SaveCompleted(nullptr)); }); St(""); DumpS(m); Step("Save same clean", [&] { printf(" =%x\n", p->Save(s, TRUE)); }); St("");
    d.value = 0x22; d.CDocument::SetModifiedFlag(TRUE); Step("Save other", [&] { printf(" =%x\n", p->Save(q, FALSE)); }); St(""); Step("SaveCompleted q", [&] { printf(" =%x\n", p->SaveCompleted(q)); }); St(""); DumpS(m2);
    d.value = 0x33; d.CDocument::SetModifiedFlag(TRUE); for (int f = 1; f < 4; ++f) { fail = f; g_fail = 0; Step("Save storage error", [&] { printf(" =%x\n", p->Save(q, TRUE)); }); fail = 0; St(""); }
    for (int f = 1; f < 5; ++f) { g_fail = f; Step("Save doc error", [&] { printf(" =%x\n", p->Save(q, TRUE)); }); Step("Save copy doc error", [&] { printf(" =%x\n", p->Save(s, FALSE)); }); g_fail = 0; St(""); }
    Step("Save after errors", [&] { printf(" =%x\n", p->Save(q, TRUE)); }); St(""); DumpS(m2);
    for (int f = 1; f < 5; ++f) { g_fail = f; Step("Load doc error", [&] { printf(" =%x\n", p->Load(q)); }); g_fail = 0; St(""); } fail = 4; Step("Load storage error", [&] { printf(" =%x\n", p->Load(q)); }); fail = 0; St(""); 
    Step("Load", [&] { printf(" =%x\n", p->Load(q)); printf("  value %x\n", d.value); }); St(""); Step("Load null", [&] { printf(" =%x\n", p->Load(nullptr)); }); St(""); Step("InitNew null", [&] { printf(" =%x\n", p->InitNew(nullptr)); }); St(""); Step("HandsOff", [&] { p->Load(q); printf(" =%x\n", p->HandsOffStorage()); }); St(""); Step("Completed", [&] { printf(" =%x\n", p->SaveCompleted(s)); }); St(""); }
  Stop(); }
