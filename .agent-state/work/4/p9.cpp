#include "srv.h"
#include "ctx.h"
void Run() {
  L("can exit %d", AfxOleCanExitApp()); { Doc d; L("can exit %d", AfxOleCanExitApp()); } { Item e; L("can exit %d", AfxOleCanExitApp()); } L("can exit %d", AfxOleCanExitApp());
  { Ctx c(0); auto* it = c.it; auto* v = c.view;
  auto fresh = [&] { bool on = g_on; g_on = false; it->CreateNewItem(kClass); g_on = on; };
  fresh();
  g.verb = E_FAIL; it->rep = 0; Safe("report 0", [&] { L("= %d", it->DoVerb(0, v)); it->State(); }); g.verb = S_OK;
  it->rep = 2; g_on = false; for (UINT base : {0x80040000u, 0x80030000u, 0x80010000u, 0x80080000u, 0x80070000u, 0x80004000u, 0x80000000u, 0x8000F000u, 0x00040000u, 0u, 0x00030000u}) for (UINT i = 0; i < 0x1000; ++i) { g_box = 0; BOOL b = it->COleClientItem::ReportError(base + i); if (b || g_box) printf("report %x: %d box %x\n", base + i, b, g_box); } g_on = true; it->rep = 1;
  it->pos.SetRectEmpty(); Safe("empty rect", [&] { L("= %d", it->DoVerb(0, v)); }); it->pos = CRect(10, 20, 110, 20); Safe("flat rect", [&] { L("= %d", it->DoVerb(0, v)); }); it->pos = CRect(110, 20, 10, 80); Safe("negative rect", [&] { L("= %d", it->DoVerb(0, v)); }); it->pos = CRect(10, 20, 110, 70);
  Safe("can then verb", [&] { it->CanActivate(); it->State(); it->DoVerb(0, nullptr); it->State(); it->DoVerb(0, v); it->State(); it->m_pView = nullptr; });
  g.lazyClose = true; g.showOnVerb = true; Safe("lazy open", [&] { it->DoVerb(0, v); it->State(); it->Close(); it->State(); }); g.showOnVerb = false; g.activate = true; Safe("lazy ip", [&] { it->DoVerb(0, v); it->State(); it->Close(); it->State(); });
 } for (int part = 0; part < 4; ++part) { Ctx c(0); auto* it = c.it; auto* v = c.view; auto fresh = [&] { bool on = g_on; g_on = false; it->CreateNewItem(kClass); g_on = on; }; fresh(); g.lazyClose = part < 2; g.activate = true;
  g.ui = true; if (part == 0) Safe("lazy ui", [&] { it->DoVerb(0, v); it->State(); it->Close(); it->State(); L("hook %d", !!c.main->m_pNotifyHook); }); if (part == 1) Safe("lazy ui release", [&] { it->DoVerb(0, v); it->State(); it->Release(); it->State(); L("hook %d", !!c.main->m_pNotifyHook); });
  if (part == 2) { g.lazyUI = true; Safe("lazy uideactivate", [&] { it->DoVerb(0, v); it->DeactivateUI(); it->State(); L("hook %d", !!c.main->m_pNotifyHook); it->Deactivate(); it->State(); L("hook %d", !!c.main->m_pNotifyHook); }); g.lazyUI = false; }
  if (part == 3) { g.lazyIP = true; Safe("lazy ipdeactivate", [&] { it->DoVerb(0, v); it->Deactivate(); it->State();  L("hook %d", !!c.main->m_pNotifyHook); }); g.lazyIP = false; } if (c.main->m_pNotifyHook) c.main->m_pNotifyHook = nullptr; }
  { g.lazyClose = false; Ctx c(0); Item* it;
  g.activate = g.ui = false;
  it = new Item(c.doc);
  Safe("noview2", [&] { g.noView2 = true; L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); g.noView2 = false; });
  Safe("noview", [&] { g.noView = true; L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); g.noView = false; });
  Safe("advise fail", [&] { g.advise = E_FAIL; L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); g.advise = S_OK; });
  Safe("static", [&] { g.misc = OLEMISC_STATIC; L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); it->Release(); g.misc = 0; });
  Safe("icon aspect", [&] { it->m_nDrawAspect = DVASPECT_ICON; L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); });
  g.logCache = true; Safe("cache", [&] { it->Release(); L("= %d", it->CreateNewItem(kClass)); it->Release(); L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, CF_DIB)); it->Release(); L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT)); it->Release(); it->m_nDrawAspect = DVASPECT_CONTENT; for (auto cf : {CF_DIB, CF_METAFILEPICT, CF_BITMAP, CF_ENHMETAFILE, CF_TEXT}) { L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, cf)); it->Release(); } L("= %d", it->CreateNewItem(kClass, OLERENDER_DRAW, CF_DIB)); it->Release(); FORMATETC f{CF_TEXT, nullptr, 7, 3, TYMED_FILE}; L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, 0, &f)); it->Release();  L("= %d", it->CreateNewItem(kClass, OLERENDER_ASIS, CF_DIB)); });
  Safe("cache ops", [&] { it->SetIconicMetafile(g_objs.back()->Meta()); it->SetIconicMetafile(nullptr); g.cacheRes = E_FAIL; L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); g.cacheRes = CACHE_S_SAMECACHE; L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); g.cacheRes = S_OK; it->GetIconicMetafile(); it->SetPrintDevice((DVTARGETDEVICE*)nullptr); DVTARGETDEVICE t{sizeof t}; L("= %d", it->SetPrintDevice(&t)); g.cacheRes = CACHE_S_SAMECACHE; L("= %d", it->SetPrintDevice(&t)); g.cacheRes = CACHE_S_FORMATETC_NOTSUPPORTED; L("= %d", it->SetPrintDevice(&t)); it->State(); g.cacheRes = E_FAIL; L("= %d", it->SetPrintDevice(&t)); it->State(); g.cacheRes = S_OK; COleDataSource s; it->AddCachedData(&s); });
  g.logCache = false;
  Safe("noadv release", [&] { g.noAdv = true; it->Release(); g.noAdv = false; });
  Safe("aspects", [&] { it->CreateNewItem(kClass); auto* o = g_objs.back(); o->vAsp = 5; CMemFile f; { CArchive a(&f, CArchive::store); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; it->Serialize(a); } f.SeekToBegin(); BYTE b[18]; f.Read(b, 18); L("asp %d", b[8]); f.SeekToBegin(); auto* n = new Item(c.doc); { CArchive a(&f, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; n->Serialize(a); } n->State(); auto* k = new Item(c.doc); k->CreateCloneFrom(it); k->State(); o->vAsp = 0; auto* m = new Item(c.doc); m->CreateCloneFrom(it); g.noAdv = true; f.SetLength(0); f.SeekToBegin(); { CArchive a(&f, CArchive::store); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; it->Serialize(a); } g.noAdv = false; f.SeekToBegin(); f.Read(b, 18); L("asp %d", b[8]); f.SeekToBegin(); auto* n2 = new Item(c.doc); { CArchive a(&f, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; n2->Serialize(a); } n2->State(); });
  Safe("item number clash", [&] { auto* a = new Item(c.doc); L("next %lu", c.doc->m_dwNextItemNumber); a->m_dwItemNumber = c.doc->m_dwNextItemNumber; auto* b = new Item(c.doc); g_on = false; b->CreateNewItem(kClass); g_on = true; L("got %lu next %lu", b->m_dwItemNumber, c.doc->m_dwNextItemNumber); });
  } }
MAIN
