#define _AFX_ALLOW_MFC_EXTENSIONS
#include "bed.h"
#include <afxcontrolbars.h>
#include <afxoledocipframewndex.h>
#include <afxoleserverdocex.h>
#include <afxolecntrframewndex.h>
struct ExFrame : COleDocIPFrameWndEx { DECLARE_DYNCREATE(ExFrame) CMFCToolBar tb; ExFrame() { g_names[this] = "exframe"; } HMENU GetInPlaceMenu() override { HMENU m = COleDocIPFrameWndEx::GetInPlaceMenu(); return m ? m : IPFrame::s_menu; }
  BOOL OnCreateControlBars(CFrameWnd* a, CFrameWnd* b) override { L("bars %s %s", a ? a->GetRuntimeClass()->m_lpszClassName : "-", b ? b->GetRuntimeClass()->m_lpszClassName : "-"); tb.SetOwner(this); tb.SetRouteCommandsViaFrame(FALSE); SI(tb.CreateEx(a, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS)); tb.SetSizes(CSize(24, 22), CSize(16, 15)); tb.InsertButton(CMFCToolBarButton(200, -1, L"abc")); if (getenv("WIZ") || 1) { tb.EnableDocking(CBRS_ALIGN_ANY); SI(m_dockManager.Create(a)); SI(m_dockManager.EnableDocking(CBRS_ALIGN_ANY)); m_dockManager.DockPane(&tb); } return TRUE; } };
IMPLEMENT_DYNCREATE(ExFrame, COleDocIPFrameWndEx)
struct ExDoc : COleServerDocEx { DECLARE_DYNCREATE(ExDoc) Item* item = nullptr; COleServerItem* OnGetEmbeddedItem() override { if (!item) item = new Item(this); return item; } using COleServerDocEx::m_pInPlaceFrame;
  void OnShowControlBars(CFrameWnd* f, BOOL b) override { In i("exdoc.OnShowControlBars %d", b); COleServerDocEx::OnShowControlBars(f, b); } void OnResizeBorder(LPCRECT r, LPOLEINPLACEUIWINDOW w, BOOL b) override { In i("exdoc.OnResizeBorder %s %d", R(r).c_str(), b); COleServerDocEx::OnResizeBorder(r, w, b); } void OnDocWindowActivate(BOOL b) override { In i("exdoc.OnDocWindowActivate %d", b); COleServerDocEx::OnDocWindowActivate(b); } BOOL GetFileTypeString(CString& s) override { s = L"X"; return TRUE; } };
IMPLEMENT_DYNCREATE(ExDoc, COleServerDocEx)
struct XT : Tmpl { XT() { m_pDocClass = RUNTIME_CLASS(ExDoc); m_pOleFrameClass = RUNTIME_CLASS(ExFrame); Menus(); } };
MAIN({ Fixture f; f.t = new XT; g_on = false; auto* d = (ExDoc*)f.t->OpenDocumentFile(nullptr, FALSE); IOleObject* o = &d->m_xOleObject; o->AddRef(); o->SetClientSite(&f.site); g_on = true; g_depth = 0;
  auto st = [&](const char* n) { auto* fr = (ExFrame*)d->m_pInPlaceFrame; if (!fr) { L("%s no frame", n); return; } RECT r{}; if (fr->tb.m_hWnd) { fr->tb.GetWindowRect(&r); } L("%s tb vis%d %s", n, fr->tb.m_hWnd && (fr->tb.GetStyle() & WS_VISIBLE) != 0, RC(r).c_str()); };
  SAFE(SI(d->ActivateInPlace())); st("active"); IOleInPlaceActiveObject* ao = &d->m_xOleInPlaceActiveObject; SAFE(ao->OnDocWindowActivate(FALSE)); st("off"); SAFE(ao->OnDocWindowActivate(TRUE)); st("on"); RECT r{5, 5, 300, 200}; SAFE(ao->ResizeBorder(&r, &f.site.frame, TRUE)); st("resized"); f.site.frame.request = E_FAIL; SAFE(ao->ResizeBorder(&r, &f.site.frame, TRUE)); st("no space"); f.site.frame.request = S_OK; SAFE(ao->ResizeBorder(&r, &f.site.frame, TRUE)); st("space"); IOleInPlaceObject* ip = &d->m_xOleInPlaceObject; SAFE(ip->UIDeactivate()); st("uioff"); SAFE(ip->InPlaceDeactivate()); f.site.Refs(); SAFE(SI(d->ActivateInPlace())); st("again"); SAFE(ip->InPlaceDeactivate()); f.site.Refs(); SAFE(o->Close(1)); f.site.Refs(); })
