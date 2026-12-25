#include "srv.h"
#include "ctx.h"
#include <atlbase.h>
void Run() {
  Ctx c(0); auto* it = c.it; auto* v = c.view; auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  g.logCache = true;
  Safe("cache", [&] { for (auto cf : {CF_DIB, CF_METAFILEPICT, CF_BITMAP, CF_ENHMETAFILE, CF_TEXT}) { quiet([&] { it->CreateNewItem(kClass, OLERENDER_NONE); it->Release(); }); L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, cf)); quiet([&] { it->Release(); }); } });
  Safe("cache draw", [&] { L("= %d", it->CreateNewItem(kClass, OLERENDER_DRAW, CF_DIB)); quiet([&] { it->Release(); }); FORMATETC f{CF_TEXT, nullptr, 7, 3, TYMED_FILE}; L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, 0, &f)); quiet([&] { it->Release(); });  L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, CF_DIB, &f)); quiet([&] { it->Release(); }); L("= %d", it->CreateNewItem(kClass, OLERENDER_ASIS, CF_DIB)); });
  quiet([&] { it->Release(); it->CreateNewItem(kClass); });
  Safe("cache ops", [&] { L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); L("= %d", it->SetIconicMetafile(nullptr)); g.cacheRes = E_FAIL; L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); g.cacheRes = CACHE_S_SAMECACHE; L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); g.cacheRes = S_OK; });
  Safe("icon", [&] { L("%d", !!it->GetIconicMetafile()); });
  Safe("print", [&] { L("= %d", it->SetPrintDevice((DVTARGETDEVICE*)nullptr)); DVTARGETDEVICE t{sizeof t}; L("= %d", it->SetPrintDevice(&t)); g.cacheRes = CACHE_S_SAMECACHE; L("= %d", it->SetPrintDevice(&t)); g.cacheRes = CACHE_S_FORMATETC_NOTSUPPORTED; L("= %d", it->SetPrintDevice(&t)); it->State(); g.cacheRes = E_FAIL; L("= %d", it->SetPrintDevice(&t)); it->State(); g.cacheRes = S_OK; });
  Safe("add cached", [&] { COleDataSource s; it->AddCachedData(&s); });
  g.logCache = false;
  // the item number of a deleted item, other views, module states
  auto* f2 = new Frame; f2->Create(nullptr, L"Second", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 300)); auto* v2 = new View; CCreateContext cc{}; cc.m_pCurrentDoc = c.doc; v2->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 200), f2, AFX_IDW_PANE_FIRST + 1, &cc); f2->SetActiveView(v2);
  quiet([&] { it->Release(); it->CreateNewItem(kClass); g.activate = g.ui = true; it->DoVerb(0, v); });
  Safe("other view", [&] { L("= %d", it->DoVerb(0, v2)); it->State(); L("view1 %d view2 %d", it->m_pView == v, it->m_pView == v2); });
  Safe("window ptr", [&] { HWND h = it->m_hWndServer; L("%d", it->GetInPlaceWindow() && it->GetInPlaceWindow()->m_hWnd == h); it->m_hWndServer = nullptr; auto* w = it->GetInPlaceWindow(); L("%d", !!w); L("srv %d", !!it->m_hWndServer); it->m_hWndServer = v->m_hWnd; L("%d", it->GetInPlaceWindow() == v); it->m_hWndServer = (HWND)0x12345; L("%d", !!it->GetInPlaceWindow()); it->m_hWndServer = h; });
  quiet([&] { it->Close(); });
  Safe("open window", [&] { g.activate = false; g.showOnVerb = true; it->DoVerb(OLEIVERB_OPEN, v); it->State(); L("open %d run %d ip %d win %d rects %d", it->IsOpen(), it->IsRunning(), it->IsInPlaceActive(), !!it->GetInPlaceWindow(), it->SetItemRects()); it->State(); g.showOnVerb = false; });
  quiet([&] { it->Close(); });
  Safe("docs", [&] { c.doc->SetPathName(L"C:\\dir\\some name.xyz", FALSE); auto cs = static_cast<IOleClientSite*>(it->GetInterface(&IID_IOleClientSite)); for (int a = 1; a < 5; ++a) for (int w = 0; w < 5; ++w) { IMoniker* m = (IMoniker*)1; HRESULT x = cs->GetMoniker(a, w, &m); LPOLESTR s = nullptr; if (m && m != (IMoniker*)1) { CComPtr<IBindCtx> b; CreateBindCtx(0, &b); m->GetDisplayName(b, nullptr, &s); } L("%d %d: %x %S %s mon%d", a, w, x, s ? s : L"-", m == (IMoniker*)1 ? "untouched" : "", it->m_bMoniker); } });
  struct LD : COleLinkingDoc { LD() { m_bAutoDelete = FALSE; } }; auto* ld = new LD; auto* li = new Item(ld); quiet([&] { li->CreateNewItem(kClass); });
  Safe("linking", [&] { auto cs = static_cast<IOleClientSite*>(li->GetInterface(&IID_IOleClientSite)); for (int pass = 0; pass < 2; ++pass) { for (int a = 1; a < 5; ++a) for (int w = 0; w < 5; ++w) { IMoniker* m = nullptr; HRESULT x = cs->GetMoniker(a, w, &m); LPOLESTR s = nullptr; if (m) { CComPtr<IBindCtx> b; CreateBindCtx(0, &b); m->GetDisplayName(b, nullptr, &s); } L("%d %d: %x %S mon%d", a, w, x, s ? s : L"-", li->m_bMoniker); } ld->SetPathName(L"C:\\dir\\l.xyz", FALSE); } IOleContainer* k = nullptr; L("%x %d", cs->GetContainer(&k), !!k); });
  Safe("linking link source", [&] { COleDataSource s; li->GetClipboardData(&s, TRUE); STGMEDIUM m{}; L("%d", li->GetLinkSourceData(&m)); L("tymed %lu", m.tymed); if (m.pstm) { LARGE_INTEGER z{}; ULARGE_INTEGER p; m.pstm->Seek(z, STREAM_SEEK_CUR, &p); L("pos %lu", p.LowPart); m.pstm->Seek(z, STREAM_SEEK_SET, nullptr); CComPtr<IMoniker> k; OleLoadFromStream(m.pstm, IID_IMoniker, (void**)&k); LPOLESTR s = nullptr; CComPtr<IBindCtx> b; CreateBindCtx(0, &b); k->GetDisplayName(b, nullptr, &s); L("%S", s); CLSID c; L("cls %x %s", ReadClassStm(m.pstm, &c), CN(c)); m.pstm->Seek(z, STREAM_SEEK_CUR, &p); L("pos %lu", p.LowPart); } });
  Safe("linking release", [&] { L("mon %d", li->m_bMoniker); li->Release(); L("mon %d", li->m_bMoniker); });
}
MAIN
