#include "sd.h"
MAIN({
    Fixture f;
    Doc* d = f.Make(); IOleObject* o = &d->m_xOleObject; IPersistStorage* ps = &d->m_xPersistStorage; IOleInPlaceObject* ip = &d->m_xOleInPlaceObject; IOleInPlaceActiveObject* ao = &d->m_xOleInPlaceActiveObject;
    SI(o->AddRef());
    SECTION("init"); SAFE(SH(ps->InitNew(f.stg))); d->State("initnew"); 
    SAFE(SH(o->SetClientSite(&f.site))); f.site.Refs(); d->State("site");
    SAFE(SH(o->SetHostNames(L"ContApp", L"ContObj"))); d->State("names");
    SAFE(SI(d->IsInPlaceActive()));
    SECTION("activate"); SAFE(SH(o->DoVerb(OLEIVERB_SHOW, nullptr, &f.site, 0, f.host, nullptr)));
    f.site.Refs(); d->State("active"); if (d->Frame()) d->Frame()->Dump();
    { HWND h = nullptr; SH(ip->GetWindow(&h)); if (h) { RECT r; GetWindowRect(h, &r); L("%s parent%s style %lx ex %lx vis%d enab%d id%d focus%d", RC(r).c_str(), GetParent(h) == f.docw ? "docw" : "other", GetWindowLong(h, GWL_STYLE), GetWindowLong(h, GWL_EXSTYLE), IsWindowVisible(h), IsWindowEnabled(h), GetDlgCtrlID(h), GetFocus() == h || IsChild(h, GetFocus())); 
        POSITION p = d->GetFirstViewPosition(); while (p) { CView* v = d->GetNextView(p); v->GetWindowRect(&r); L("view %s parent%d style%lx ex%lx id%x focus%d activeview%d", RC(r).c_str(), v->GetParent() == d->m_pInPlaceFrame, v->GetStyle(), v->GetExStyle(), v->GetDlgCtrlID(), GetFocus() == v->m_hWnd, d->m_pInPlaceFrame->GetActiveView() == v); } } }
    RECT r{}; d->GetItemPosition(&r); L("pos %s", RC(r).c_str()); d->GetItemClipRect(&r); L("clip %s", RC(r).c_str());
    SIZE n{}; SIZE e{}; SI(d->GetZoomFactor(&n, &e)); L("%ld/%ld %ld/%ld", n.cx, e.cx, n.cy, e.cy);
    SECTION("again"); SAFE(SI(d->ActivateInPlace())); f.site.Refs(); d->State("again");
    SECTION("rects"); RECT a{30, 40, 330, 240}; RECT c{0, 0, 200, 200}; SAFE(SH(ip->SetObjectRects(&a, &c))); GetWindowRect(d->m_pInPlaceFrame->m_hWnd, &r); L("%s", RC(r).c_str()); d->GetItemPosition(&r); L("pos %s", RC(r).c_str()); SI(d->GetZoomFactor(&n, &e)); L("%ld/%ld %ld/%ld", n.cx, e.cx, n.cy, e.cy);
    SAFE(SH(ip->SetObjectRects(&a, nullptr)));
    SAFE(d->RequestPositionChange(&a)); f.site.echo = ip; SAFE(d->RequestPositionChange(&a)); f.site.echo = nullptr;
    SAFE(SI(d->ScrollContainerBy(CSize(3, 4)))); f.site.scroll = E_FAIL; SAFE(SI(d->ScrollContainerBy(CSize(3, 4)))); f.site.scroll = S_FALSE; SAFE(SI(d->ScrollContainerBy(CSize(3, 4))));
    SECTION("active object"); SAFE(SH(ao->OnFrameWindowActivate(FALSE))); SAFE(SH(ao->OnFrameWindowActivate(TRUE))); SAFE(SH(ao->OnDocWindowActivate(FALSE))); d->Frame()->Dump(); SAFE(SH(ao->OnDocWindowActivate(TRUE))); SAFE(SH(ao->EnableModeless(FALSE))); SI(d->m_pInPlaceFrame->IsWindowEnabled()); SAFE(SH(ao->EnableModeless(TRUE)));
    RECT b{0, 0, 300, 100}; SAFE(SH(ao->ResizeBorder(&b, &f.site.frame, TRUE))); SAFE(SH(ao->ResizeBorder(&b, &f.site.doc, FALSE))); SAFE(SH(ao->ContextSensitiveHelp(TRUE))); SI(d->m_pInPlaceFrame->m_bHelpMode); SAFE(SH(ao->ContextSensitiveHelp(FALSE))); SAFE(SH(ip->ContextSensitiveHelp(TRUE))); SI(d->m_pInPlaceFrame->m_bHelpMode); SAFE(SH(ip->ContextSensitiveHelp(FALSE)));
    SAFE(SH(ip->ReactivateAndUndo())); f.site.Refs();
    SECTION("ui deactivate"); SAFE(SH(ip->UIDeactivate())); f.site.Refs(); d->State("uideact"); if (d->Frame()) d->Frame()->Dump();
    SECTION("ui deactivate 2"); SAFE(SH(ip->UIDeactivate()));
    SECTION("reactivate"); SAFE(SI(d->ActivateInPlace())); f.site.Refs(); d->State("react"); if (d->Frame()) d->Frame()->Dump();
    SECTION("deactivate"); SAFE(SH(ip->InPlaceDeactivate())); f.site.Refs(); d->State("deact"); if (d->Frame()) d->Frame()->Dump();
    { POSITION p = d->GetFirstViewPosition(); while (p) { CView* v = d->GetNextView(p); L("view parent %s style%lx vis%d", N(v->GetParent()), v->GetStyle(), v->IsWindowVisible()); } }
    SECTION("deactivate 2"); SAFE(SH(ip->InPlaceDeactivate()));
    SECTION("hide"); SAFE(SH(o->DoVerb(OLEIVERB_HIDE, nullptr, &f.site, 0, f.host, nullptr))); d->State("hidden");
    SECTION("open"); SAFE(SH(o->DoVerb(OLEIVERB_OPEN, nullptr, &f.site, 0, f.host, nullptr))); d->State("open");
    SECTION("open again"); SAFE(SH(o->DoVerb(OLEIVERB_OPEN, nullptr, &f.site, 0, f.host, nullptr))); d->State("open");
    SECTION("show while open"); SAFE(SH(o->DoVerb(OLEIVERB_SHOW, nullptr, &f.site, 0, f.host, nullptr))); d->State("show");
    SECTION("hide"); SAFE(SH(o->DoVerb(OLEIVERB_HIDE, nullptr, &f.site, 0, f.host, nullptr))); d->State("hidden");
    SECTION("undo"); SAFE(SI(d->ActivateInPlace())); SAFE(SI(d->DiscardUndoState())); SAFE(SI(d->DeactivateAndUndo())); f.site.undo = E_FAIL; SAFE(SI(d->DiscardUndoState())); SAFE(SI(d->DeactivateAndUndo()));
    SECTION("open from active"); SAFE(SH(o->DoVerb(OLEIVERB_OPEN, nullptr, &f.site, 0, f.host, nullptr))); d->State("open"); f.site.Refs();
    SECTION("clear site"); SAFE(SH(o->SetClientSite(nullptr))); f.site.Refs(); d->State("nosite");
    SECTION("site again"); SAFE(SH(o->SetClientSite(&f.site))); f.site.Refs();
    SECTION("close"); SAFE(SH(o->Close(OLECLOSE_NOSAVE))); f.site.Refs(); if (Doc::last == d) d->State("closed");
    SECTION("release"); if (Doc::last == d) SI(o->Release()); f.site.Refs(); SI(f.stg.p->AddRef()); 
})
