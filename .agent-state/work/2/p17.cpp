#include "bed.h"
struct CItem : COleClientItem { const char* n; CItem(COleDocument* d, const char* x) : COleClientItem(d), n(x) {} ~CItem() { L("~CItem %s", n); } };
struct SItem : COleServerItem { const char* n; SItem(COleServerDoc* d, BOOL a, const char* x) : COleServerItem(d, a), n(x) {} ~SItem() { L("~SItem %s", n); } BOOL OnDraw(CDC*, CSize&) override { return FALSE; } void OnFinalRelease() override { L("final %s", n); COleServerItem::OnFinalRelease(); } BOOL OnInitFromData(COleDataObject* d, BOOL b) override { L("init %d %d", d != nullptr, b); return b; } };
struct Plain : CDocument { DECLARE_DYNCREATE(Plain) BOOL SaveModified() override { L("plain.SaveModified"); return TRUE; } };
IMPLEMENT_DYNCREATE(Plain, CDocument)
struct FDoc : Doc { DECLARE_DYNCREATE(FDoc) BOOL OnSaveDocument(LPCTSTR) override { L("fail save"); return FALSE; } };
IMPLEMENT_DYNCREATE(FDoc, Doc)
struct ODoc : COleDocument { };
static int Count(COleDocument* d) { int n = 0; POSITION p = d->GetStartPosition(); while (p) { d->GetNextItem(p); ++n; } return n; }
MAIN({
    { SECTION("contents order"); Doc d; d.m_bAutoDelete = FALSE; new CItem(&d, "c1"); new SItem(&d, TRUE, "a1"); auto* f = new SItem(&d, FALSE, "f1"); new CItem(&d, "c2"); new SItem(&d, TRUE, "a2"); SAFE(d.DeleteContents()); SI(Count(&d)); SAFE(d.DeleteContents()); SI(Count(&d)); }
    { SECTION("contents base"); ODoc d; d.m_bAutoDelete = FALSE; new CItem(&d, "c1"); new CItem(&d, "c2"); SAFE(d.DeleteContents()); SI(Count(&d)); }
    { SECTION("two frames plain"); auto* t = new CMultiDocTemplate(0, RUNTIME_CLASS(Plain), RUNTIME_CLASS(Main), RUNTIME_CLASS(View)); auto* d = new Plain; d->m_bAutoDelete = FALSE; g_on = false; CFrameWnd* fr[2]; for (auto*& f : fr) { f = new Main; f->Create(nullptr, L"x", WS_OVERLAPPEDWINDOW, CRect(0, 0, 90, 90)); CCreateContext c{}; c.m_pCurrentDoc = d; c.m_pNewViewClass = RUNTIME_CLASS(View); f->CreateView(&c, AFX_IDW_PANE_FIRST); } g_on = true; for (int k = 0; k < 4; ++k) { fr[0]->ShowWindow(k & 1 ? SW_SHOW : SW_HIDE); fr[1]->ShowWindow(k & 2 ? SW_SHOW : SW_HIDE); L("k%d", k); SI(d->CanCloseFrame(fr[0])); } }
    { SECTION("save returns false"); FDoc d; d.m_bAutoDelete = FALSE; CComPtr<ILockBytes> b; CComPtr<IStorage> s; CreateILockBytesOnHGlobal(nullptr, TRUE, &b); StgCreateDocfileOnILockBytes(b, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &s); IPersistStorage* ps = &d.m_xPersistStorage; SAFE(SH(ps->Save(s, FALSE))); d.State("x"); d.SetModifiedFlag(TRUE); SAFE(SH(ps->Save(s, TRUE))); d.State("x"); }
    { SECTION("init"); Doc d; d.m_bAutoDelete = FALSE; auto* it = new SItem(&d, FALSE, "i"); d.item = (Item*)(COleServerItem*)it; IOleObject* o = &d.m_xOleObject; SAFE(SH(o->InitFromData(nullptr, TRUE, 0))); SAFE(SH(o->InitFromData(nullptr, FALSE, 0))); COleDataSource src; IDataObject* p = (IDataObject*)src.GetInterface(&IID_IDataObject); SAFE(SH(o->InitFromData(p, TRUE, 0))); L("ref %ld", src.m_dwRef); }
    { SECTION("register"); Fixture f; g_on = false; Doc* d = f.Make(); g_on = true; g_depth = 0; auto r = [&](const char* n) { L("%s ref%ld", n, d->m_dwRef); }; r("0"); d->RegisterIfServerAttached(L"C:\\r1.xyz", FALSE); r("1"); d->Revoke(); r("2"); SI(d->Register(f.fac, L"C:\\r2.xyz")); r("3"); d->Revoke(); r("4"); }
    { SECTION("modal"); Bed b; g_on = false; b.d->ActivateInPlace(); g_on = true; b.d->m_pInPlaceFrame->BeginModalState(); L("host %d", IsWindowEnabled(b.f.host)); b.d->m_pInPlaceFrame->EndModalState(); L("host %d", IsWindowEnabled(b.f.host)); SI(b.d->m_pInPlaceFrame->CanEnterHelpMode()); b.End(); }
})
