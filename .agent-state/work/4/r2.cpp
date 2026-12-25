#include "srv.h"
#include "ctx.h"
extern App theApp;
int Quits() { int n = 0, k = 0; MSG m; while (++k < 60 && PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) ++n; else DispatchMessage(&m); } return n; }
long Locks() { return AfxGetModuleState()->m_nObjectCount; }
struct ADoc : COleDocument { DECLARE_DYNCREATE(ADoc) ~ADoc() { L("~doc"); } BOOL SaveModified() override { L("doc.SaveModified"); return TRUE; } void PreCloseFrame(CFrameWnd* f) override { L("doc.PreCloseFrame"); In in; COleDocument::PreCloseFrame(f); } void OnCloseDocument() override { L("doc.OnCloseDocument"); In in; COleDocument::OnCloseDocument(); } };
IMPLEMENT_DYNCREATE(ADoc, COleDocument)
struct SFrame : Frame { DECLARE_DYNCREATE(SFrame) ~SFrame() { L("~frame"); } };
IMPLEMENT_DYNCREATE(SFrame, CFrameWnd)
void Run() {
  auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  for (int k : {0, 2, 3, 1, 4}) Safe("pre close", [&] { printf("k %d\n", k); Ctx c(0); quiet([&] { c.it->CreateNewItem(kClass); g.activate = g.ui = true; c.it->DoVerb(0, c.view); }); if (k == 1) g.ipDeact = E_FAIL; if (k == 2) g.dirty = true; if (k == 3) g.lazyIP = true; if (k == 4) { g.dirty = true; g.ipDeact = E_FAIL; } c.doc->PreCloseFrame(c.main); c.it->State(); g.ipDeact = S_OK; g.dirty = g.lazyIP = false; c.main->m_pNotifyHook = nullptr; quiet([&] { c.it->Release(); }); }); g_on = true; g = Cfg();
  L("locks %ld", Locks());
  Safe("counts", [&] { quiet([] {}); { auto* d = new ADoc; L("doc %ld", Locks()); auto* i = new COleClientItem(d); L("item %ld", Locks()); auto* j = new COleClientItem; L("item without doc %ld", Locks()); L("ref %ld", ((Item*)i)->m_dwRef); i->CreateNewItem(kClass); L("created %ld ref %ld", Locks(), ((Item*)i)->m_dwRef); i->Release(); L("released %ld ref %ld", Locks(), ((Item*)i)->m_dwRef); i->Delete(); L("deleted %ld", Locks()); j->InternalRelease(); L("deleted %ld", Locks()); delete d; L("doc deleted %ld", Locks()); } });
  for (int multi = 0; multi < 2; ++multi) for (int state = -1; state < 5; ++state) { printf("==== multi %d state %d\n", multi, state);
    CDocTemplate* t = multi ? (CDocTemplate*)new CMultiDocTemplate(1, RUNTIME_CLASS(ADoc), RUNTIME_CLASS(SFrame), RUNTIME_CLASS(View)) : new CSingleDocTemplate(1, RUNTIME_CLASS(ADoc), RUNTIME_CLASS(SFrame), RUNTIME_CLASS(View)); theApp.AddDocTemplate(t); CFrameWnd* main = nullptr; COleDocument* d = nullptr; Item* it = nullptr; View* v = nullptr;
    long before = Locks();
    quiet([&] { d = new ADoc; t->AddDocument(d); main = new SFrame; CCreateContext x{}; x.m_pCurrentDoc = d; x.m_pNewViewClass = RUNTIME_CLASS(View); main->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 500, 400), nullptr, nullptr, 0, &x); POSITION p = d->GetFirstViewPosition(); v = (View*)d->GetNextView(p); main->SetActiveView(v); theApp.m_pMainWnd = main; AfxOleSetUserCtrl(TRUE);
      if (state >= 0) it = new Item(d); if (state > 0) it->CreateNewItem(kClass); g.activate = state > 2; g.ui = state > 3; if (state > 1) it->DoVerb(0, v); d->CDocument::SetModifiedFlag(FALSE); Quits(); });
    L("locks +%ld", Locks() - before); AfxGetModuleState()->m_nObjectCount -= before; const long gone = before; before = 0; HWND w = main->m_hWnd;
    Safe("close", [&] { ::SendMessage(w, WM_CLOSE, 0, 0); }); L("window %d main %d quit %d locks +%ld user %d", IsWindow(w), !!theApp.m_pMainWnd, Quits(), Locks() - before, AfxOleGetUserCtrl()); theApp.m_pMainWnd = nullptr; AfxGetModuleState()->m_nObjectCount += gone; }
}
MAIN
