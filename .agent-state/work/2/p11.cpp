#include "bed.h"
// the in-place frame alone, with members set as a document would
struct F2 : IPFrame { DECLARE_DYNCREATE(F2)
  using COleIPFrameWnd::m_lpFrame; using COleIPFrameWnd::m_lpDocFrame; using COleIPFrameWnd::m_pMainFrame; using COleIPFrameWnd::m_pDocFrame; using COleIPFrameWnd::m_frameInfo; using COleIPFrameWnd::m_hSharedMenu; using COleIPFrameWnd::m_hOleMenu; using COleIPFrameWnd::m_menuWidths; using COleIPFrameWnd::m_rectPos; using COleIPFrameWnd::m_rectClip; };
IMPLEMENT_DYNCREATE(F2, IPFrame)
MAIN({
    Fixture f; Doc* d = f.Make(); CCreateContext c{}; c.m_pCurrentDoc = d; c.m_pNewDocTemplate = f.t;
    SECTION("plain"); { auto* w = new F2; w->Dump(); g_on = false; CWnd* par = CWnd::FromHandle(f.docw); g_on = true; SI(w->LoadFrame(0, WS_CHILD | WS_CLIPSIBLINGS, par, &c)); w->Dump(); SAFE(SI(w->DestroyWindow())); }
    SECTION("with view class"); { auto* w = new F2; CCreateContext v = c; v.m_pNewViewClass = RUNTIME_CLASS(View); SI(w->LoadFrame(0, WS_CHILD | WS_CLIPSIBLINGS, CWnd::FromHandle(f.docw), &v)); w->Dump(); SAFE(SI(w->DestroyWindow())); }
    SECTION("menus without frame"); { auto* w = new F2; w->LoadFrame(0, WS_CHILD, CWnd::FromHandle(f.docw), &c); { POSITION p = d->GetFirstViewPosition(); CView* v = d->GetNextView(p); w->SetActiveView(v, FALSE); } SAFE(w->DestroySharedMenu());
      w->m_lpFrame = &f.site.frame; f.site.frame.AddRef(); w->m_lpDocFrame = &f.site.doc; f.site.doc.AddRef(); w->Dump(); SAFE(SI(w->BuildSharedMenu())); w->Dump(); f.site.Refs(); SAFE(w->DestroySharedMenu()); w->Dump(); f.site.Refs(); SAFE(SI(w->BuildSharedMenu())); L("SETMSG"); SAFE(w->SendMessage(WM_SETMESSAGESTRING, 0, (LPARAM)L"hello")); 
      SECTION("reposition"); RECT p{10, 20, 110, 90}; RECT k{0, 0, 50, 50}; w->ShowWindow(SW_SHOW); SAFE(w->RepositionFrame(&p, &k)); w->Dump(); SAFE(w->RepositionFrame(&p, nullptr)); w->Dump(); SECTION("destroy"); SAFE(w->DestroyWindow()); f.site.Refs(); }
    SECTION("destroy, menu built, no DestroySharedMenu, no window"); { auto* w = new F2; w->m_lpFrame = &f.site.frame; f.site.frame.AddRef(); w->m_lpDocFrame = &f.site.doc; f.site.doc.AddRef(); f.site.Refs(); delete w; f.site.Refs(); }
    for (int k = 0; k < 2; ++k) { SECTION(k ? "after real activation: destroy frame directly" : "after real activation: OnDestroyInPlaceFrame only"); Bed b; g_on = false; b.d->ActivateInPlace(); g_on = true; CWnd* mf = b.d->Frame()->GetMainFrame(); L("main attached%d perm%d class %s", mf->m_hWnd == b.f.host, CWnd::FromHandlePermanent(b.f.host) == mf, mf->GetRuntimeClass()->m_lpszClassName); auto* fr = b.d->m_pInPlaceFrame; if (k) SAFE(fr->DestroyWindow()); else SAFE(b.d->DestroyInPlaceFrame(fr)); b.f.site.Refs(); L("hosts %d %d", IsWindow(b.f.host), IsWindow(b.f.docw)); b.d->m_pInPlaceFrame = nullptr; b.End(); }
})
