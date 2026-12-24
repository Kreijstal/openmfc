#include "bed.h"
struct DocObj : CDocObjectServer { void Site(IOleInPlaceSite* s) { if (m_pViewSite) return; m_pViewSite = s; s->AddRef(); } DocObj(COleServerDoc* d, LPOLEDOCUMENTSITE s) : CDocObjectServer(d, s) { L("DocObj"); } ~DocObj() { L("~DocObj site%d", m_pDocSite != nullptr); } void OnCloseDocument() override { L("docobj.OnCloseDocument"); CDocObjectServer::OnCloseDocument(); } HRESULT OnActivateView() override { In i("docobj.OnActivateView"); HRESULT h = CDocObjectServer::OnActivateView(); L("-> %08lx", h); return h; } };
struct DoDoc : Doc { DECLARE_DYNCREATE(DoDoc) CDocObjectServer* GetDocObjectServer(LPOLEDOCUMENTSITE s) override { L("DoDoc.GetDocObjectServer %d", s != nullptr); return obj = new DocObj(this, s); } DocObj* obj = nullptr; };
IMPLEMENT_DYNCREATE(DoDoc, Doc)
struct DoFrame : COleDocIPFrameWnd { DECLARE_DYNCREATE(DoFrame) DoFrame() { g_names[this] = "doframe"; } void RepositionFrame(LPCRECT p, LPCRECT c) override { In i("do.RepositionFrame %s %s", R(p).c_str(), R(c).c_str()); COleDocIPFrameWnd::RepositionFrame(p, c); } HMENU GetInPlaceMenu() override { HMENU m = COleDocIPFrameWnd::GetInPlaceMenu(); return m ? m : IPFrame::s_menu; } BOOL BuildSharedMenu() override { BOOL r = COleDocIPFrameWnd::BuildSharedMenu(); L("do.BuildSharedMenu %d", r); return r; } void DestroySharedMenu() override { L("do.DestroySharedMenu"); COleDocIPFrameWnd::DestroySharedMenu(); } };
IMPLEMENT_DYNCREATE(DoFrame, COleDocIPFrameWnd)
struct DT : Tmpl { DT() { m_pDocClass = RUNTIME_CLASS(DoDoc); m_pOleFrameClass = RUNTIME_CLASS(DoFrame); Menus(); } };

MAIN({
    Fixture f; f.t = new DT; f.site.docsite = true; Doc* d = f.Make(); IOleObject* o = &d->m_xOleObject; o->AddRef(); ((IPersistStorage*)&d->m_xPersistStorage)->InitNew(f.stg); o->SetClientSite(&f.site); d->GetEmbeddedItem(); g_depth = 0;
    IOleDocumentView* v = nullptr; o->QueryInterface(IID_IOleDocumentView, (void**)&v); IOleDocument* od = nullptr; o->QueryInterface(IID_IOleDocument, (void**)&od);
    IOleDocumentView* v2 = nullptr; SAFE(SH(od->CreateView(&f.site, nullptr, 0, &v2))); f.site.Refs(); L("same %d", v2 == v); g_on = false; ((DoDoc*)d)->obj->Site(&f.site); g_on = true;
    SECTION("uiactivate"); SAFE(SH(v->UIActivate(TRUE))); d->State("ui"); f.site.Refs(); if (d->m_pInPlaceFrame) { RECT r; d->m_pInPlaceFrame->GetWindowRect(&r); L("%s vis%d", RC(r).c_str(), d->m_pInPlaceFrame->IsWindowVisible()); }
    SECTION("again"); SAFE(SH(v->UIActivate(TRUE)));
    SECTION("setrect"); RECT r{5, 6, 205, 106}; SAFE(SH(v->SetRect(&r))); SAFE(SH(((IOleInPlaceObject*)&d->m_xOleInPlaceObject)->SetObjectRects(&r, &r))); SAFE(d->RequestPositionChange(&r)); RECT q{}; SAFE(SH(v->GetRect(&q))); L("%s", RC(q).c_str()); d->GetItemPosition(&q); L("%s", RC(q).c_str());
    SECTION("doc window"); IOleInPlaceActiveObject* ao = &d->m_xOleInPlaceActiveObject; SAFE(SH(ao->OnDocWindowActivate(FALSE))); SAFE(SH(ao->OnDocWindowActivate(TRUE))); 
    SECTION("uiactivate false"); SAFE(SH(v->UIActivate(FALSE))); d->State("noui"); L("frame vis%d", d->m_pInPlaceFrame && d->m_pInPlaceFrame->IsWindowVisible());
    SECTION("ui back"); SAFE(SH(v->UIActivate(TRUE))); d->State("ui"); L("frame vis%d", d->m_pInPlaceFrame && d->m_pInPlaceFrame->IsWindowVisible());
    SECTION("show false"); SAFE(SH(v->Show(FALSE))); d->State("hidden"); L("frame vis%d", d->m_pInPlaceFrame && d->m_pInPlaceFrame->IsWindowVisible());
    SECTION("show true"); SAFE(SH(v->Show(TRUE))); d->State("shown"); L("frame vis%d", d->m_pInPlaceFrame && d->m_pInPlaceFrame->IsWindowVisible());
    SECTION("closeview"); SAFE(SH(v->CloseView(0))); d->State("closedview"); f.site.Refs(); v->Release(); if (v2) v2->Release(); od->Release();
    SECTION("reactivate, fail"); f.site.can = E_FAIL; o->QueryInterface(IID_IOleDocumentView, (void**)&v); ((DoDoc*)d)->obj->Site(&f.site); SAFE(SH(v->UIActivate(TRUE))); f.site.can = S_FALSE; SAFE(SH(v->UIActivate(TRUE))); f.site.can = S_OK; f.site.activate = E_ACCESSDENIED; SAFE(SH(v->UIActivate(TRUE))); f.site.activate = S_OK; f.site.ui = E_ABORT; SAFE(SH(v->UIActivate(TRUE))); f.site.ui = S_OK; f.site.context = E_OUTOFMEMORY; SAFE(SH(v->UIActivate(TRUE))); f.site.context = S_OK; f.t->str = L""; SAFE(SH(v->UIActivate(TRUE))); f.t->str = L"\n\nN"; SAFE(SH(v->UIActivate(TRUE))); d->State("ok"); f.site.Refs();
    SECTION("close"); v->Release(); SAFE(SH(o->Close(0))); f.site.Refs(); d->State("closed"); L("%lu", o->Release()); SAFE(o->Release()); f.site.Refs();
})
