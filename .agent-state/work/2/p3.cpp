#include "sd.h"
struct Bed { Fixture f; Doc* d; IOleObject* o; IOleInPlaceObject* ip;
  Bed() { g_on = false; d = f.Make(); o = &d->m_xOleObject; ip = &d->m_xOleInPlaceObject; o->AddRef(); d->m_xPersistStorage.InitNew(f.stg); o->SetClientSite(&f.site); d->GetEmbeddedItem(); g_on = true; }
  void Go(const char* n) { SECTION(n); SAFE(SI(d->ActivateInPlace())); d->State("after"); if (d->m_pInPlaceFrame) d->Frame()->Dump(); f.site.Refs(); }
  void Off() { SAFE(d->m_xOleInPlaceObject.InPlaceDeactivate()); d->State("off"); f.site.Refs(); }
  void End() { g_on = false; o->Close(OLECLOSE_NOSAVE); if (Doc::last == d) o->Release(); g_on = true; IPFrame::s_failbars = IPFrame::s_failmenu = false; } };
struct NoFrame : Doc { int mode = 0; COleIPFrameWnd* CreateInPlaceFrame(CWnd* p) override { L("NoFrame.Create"); if (mode == 1) AfxThrowUserException(); return nullptr; } };
MAIN({
    { Bed b; b.f.site.inplace = false; b.Go("no inplace site"); b.End(); }
    { Bed b; b.f.site.can = S_FALSE; b.Go("can s_false"); b.f.site.can = E_FAIL; b.Go("can e_fail"); b.End(); }
    { Bed b; b.f.site.activate = E_FAIL; b.Go("activate fail"); b.f.site.activate = S_FALSE; b.Go("activate false"); b.Off(); b.End(); }
    { Bed b; b.f.site.windowhr = E_FAIL; b.Go("getwindow fail"); b.End(); }
    { Bed b; b.f.site.w = nullptr; b.Go("getwindow null"); b.End(); }
    { Bed b; b.f.site.w = (HWND)0x1234; b.Go("getwindow bad"); b.End(); }
    { Bed b; b.f.site.ui = E_FAIL; b.Go("ui fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.ui = S_FALSE; b.Go("ui false"); b.Off(); b.End(); }
    { Bed b; b.f.site.context = E_FAIL; b.Go("context fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.givedoc = false; b.Go("no doc window"); b.d->m_xOleInPlaceActiveObject.OnDocWindowActivate(FALSE); b.d->m_xOleInPlaceActiveObject.OnDocWindowActivate(TRUE); b.Off(); b.End(); }
    { Bed b; IPFrame::s_failmenu = true; b.Go("menu fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.frame.insert = E_FAIL; b.Go("insert fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.frame.setmenu = E_FAIL; b.Go("setmenu fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.frame.setactive = E_FAIL; b.Go("setactive fail"); b.Off(); b.End(); }
    { Bed b; IPFrame::s_failbars = true; b.Go("bars fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.frame.getborder = E_FAIL; b.Go("border fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.frame.setborder = E_FAIL; b.Go("setborder fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.doc.setborder = E_FAIL; b.Go("doc setborder fail"); b.Off(); b.End(); }
    { Bed b; b.f.site.mdi = TRUE; ACCEL a{FVIRTKEY, VK_F6, 5}; b.f.site.accel = CreateAcceleratorTable(&a, 1); b.f.site.pos = {-10, -20, 50, 60}; b.f.site.clip = {0, 0, 20, 20}; b.Go("mdi accel"); b.Off(); b.End(); }
    { Bed b; DestroyMenu(b.f.t->m_hMenuInPlaceServer); b.f.t->m_hMenuInPlaceServer = nullptr; b.Go("no menu"); b.Off(); b.End(); }
    { Bed b; b.f.t->m_pOleFrameClass = nullptr; b.Go("no frame class"); b.Off(); b.End(); }
    { Bed b; b.f.t->m_pOleViewClass = nullptr; b.Go("no view class"); b.Off(); b.End(); }
    { Bed b; b.f.t->str = L""; b.Go("no doc string"); b.Off(); b.End(); }
    { Bed b; b.f.t->str = L"\n\n\n\n\nRegId\nTypeName"; b.Go("only type name"); b.Off(); b.End(); }
    { Bed b; b.d->OnShowDocument(TRUE); b.Go("visible frame"); b.d->State("vis"); b.End(); }
    { Bed b; b.o->SetHostNames(L"A", L"B"); b.d->m_strPathName = L"C:\\zz.xyz"; b.d->m_strTitle = L"TTT"; b.Go("names"); b.o->SetHostNames(L"A", L"C"); b.Off(); b.End(); }
    { Bed b; g_on = false; b.d->CDocument::m_bEmbedded = FALSE; g_on = true; b.Go("not embedded"); b.Off(); b.d->CDocument::m_bEmbedded = TRUE; b.End(); }
    { Bed b; g_on = false; b.o->SetClientSite(nullptr); g_on = true; b.Go("no site"); b.End(); }
    { Bed b; g_on = false; { POSITION p = b.d->GetFirstViewPosition(); CView* v = b.d->GetNextView(p); v->GetParentFrame()->DestroyWindow(); } g_on = true; if (Doc::last == b.d) { b.Go("no view: new view in frame"); { POSITION p = b.d->GetFirstViewPosition(); L("has view %d", p != nullptr); } b.Off(); { POSITION p = b.d->GetFirstViewPosition(); L("has view %d", p != nullptr); } b.d->OnShowDocument(TRUE); b.d->State("shown without frame"); b.End(); } }
})
