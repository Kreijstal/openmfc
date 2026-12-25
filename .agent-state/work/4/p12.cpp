#include "srv.h"
#include "ctx.h"
void Names(IStorage* s, const char* n) { IEnumSTATSTG* e = nullptr; std::string a; if (s && SUCCEEDED(s->EnumElements(0, 0, 0, &e))) { STATSTG t; std::vector<std::string> v; while (e->Next(1, &t, nullptr) == S_OK) { char b[100]; sprintf(b, "%S", t.pwcsName[0] < 32 ? t.pwcsName + 1 : t.pwcsName); v.push_back(b); CoTaskMemFree(t.pwcsName); } e->Release(); std::sort(v.begin(), v.end()); for (auto& x : v) a += x + ","; } L("%s: %s", n, a.c_str()); }
void Run() {
  auto quiet = [&](auto f) { bool on = g_on; g_on = false; f(); g_on = on; };
  { Ctx c(0); auto* it = c.it; auto* v = c.view; quiet([&] { it->CreateNewItem(kClass); it->m_pView = v; });
    auto site = static_cast<IOleInPlaceSite*>(it->GetInterface(&IID_IOleInPlaceSite)); auto cs = static_cast<IOleClientSite*>(it->GetInterface(&IID_IOleClientSite)); 
    for (int t = 1; t < 4; ++t) { it->thr = t; printf("throw %d\n", t); Safe("t", [&] { L("show %x", cs->ShowObject()); L("showwin %x", cs->OnShowWindow(TRUE)); L("can %x", site->CanInPlaceActivate()); L("ipact %x", site->OnInPlaceActivate()); L("uiact %x", site->OnUIActivate()); L("ipde %x", site->OnInPlaceDeactivate()); L("uide %x", site->OnUIDeactivate(0)); L("disc %x", site->DiscardUndoState()); L("undo %x", site->DeactivateAndUndo()); L("scroll %x", site->Scroll(SIZE{1, 1})); RECT r{1, 2, 3, 4}; L("pos %x", site->OnPosRectChange(&r)); IOleInPlaceFrame* f; IOleInPlaceUIWindow* d; RECT b; OLEINPLACEFRAMEINFO i{sizeof i}; L("ctx %x", site->GetWindowContext(&f, &d, &r, &b, &i)); it->State(); }); }
    it->thr = 0; it->Close();
    g.logCache = true; Safe("aspect", [&] { it->SetDrawAspect(DVASPECT_ICON); it->SetDrawAspect(DVASPECT_ICON); it->SetDrawAspect(DVASPECT_CONTENT); it->SetDrawAspect(DVASPECT_CONTENT); it->SetDrawAspect(DVASPECT_THUMBNAIL); it->State(); it->SetDrawAspect(DVASPECT_CONTENT); }); g.logCache = false;
    Safe("show without view", [&] { it->m_pView = nullptr; g.showOnVerb = true; L("= %d", it->DoVerb(0, nullptr)); it->State(); g.showOnVerb = false; it->Close(); });
  }
  for (int mode = 0; mode < 2; ++mode) { Ctx c(mode); auto* it = c.it; auto* v = c.view; auto* w2 = new CEdit; w2->Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), c.main, 77); quiet([&] { it->CreateNewItem(kClass); it->m_pView = v; });
    CToolBar tb; quiet([&] { tb.CreateEx(c.frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP); c.frame->RecalcLayout(TRUE); });
    Safe("ui", [&] { g.activate = g.ui = true; it->DoVerb(0, v); L("bars %d", it->OnShowControlBars(c.frame, FALSE)); L("title %d", it->OnUpdateFrameTitle()); ::ValidateRect(v->m_hWnd, nullptr); w2->SetFocus(); c.main->SetMenuBarVisibility(AFX_MBV_KEEPVISIBLE); it->DeactivateUI(); L("focus view %d w2 %d", GetFocus() == v->m_hWnd, GetFocus() == w2->m_hWnd); L("update %d", GetUpdateRect(v->m_hWnd, nullptr, FALSE)); L("flags %x", tb.m_nStateFlags); it->State(); ::ValidateRect(v->m_hWnd, nullptr); it->Deactivate(); L("update %d", GetUpdateRect(v->m_hWnd, nullptr, FALSE)); });
    Safe("ui f10", [&] { c.main->SetMenuBarVisibility(AFX_MBV_DISPLAYONFOCUS); it->DoVerb(0, v); it->Close(); });
    g.activate = g.ui = false; quiet([&] { it->Release(); });
  }
  for (int comp = 0; comp < 2; ++comp) { printf("==== compound %d\n", comp); Ctx c(0, comp); auto* it = c.it; quiet([&] { it->CreateNewItem(kClass); });
    Safe("convert load fails", [&] { g.load = E_FAIL; L("= %d", it->ConvertTo(kClass2)); it->State(); g.load = S_OK; CLSID k = CLSID_NULL; if (it->m_lpStorage) ReadClassStg(it->m_lpStorage, &k); L("cls %s", CN(k)); });
    quiet([&] { if (!it->m_lpObject) it->CreateNewItem(kClass); }); it->State();
    Safe("reload fails", [&] { g.load = E_FAIL; L("= %d", it->Reload()); it->State(); g.load = S_OK; });
    quiet([&] { if (!it->m_lpObject) it->CreateNewItem(kClass); });
    Safe("freeze fails", [&] { g.noPersist = true; L("= %d", it->FreezeLink()); it->State(); g.noPersist = false; if (comp) Names(c.doc->m_lpRootStg, "root"); });
    Safe("freeze fails 2", [&] { g.save = E_FAIL; L("= %d", it->FreezeLink()); it->State(); g.save = S_OK; if (comp) Names(c.doc->m_lpRootStg, "root"); });
    Safe("freeze", [&] { L("= %d", it->FreezeLink()); it->State(); if (comp) Names(c.doc->m_lpRootStg, "root"); });
    Safe("activateas", [&] { L("= %d", it->ActivateAs(L"Other Object", kClass, kClass2)); it->State(); CLSID t; L("treat %x %s", CoGetTreatAsClass(kClass, &t), CN(t)); L("= %d", it->DoVerb(0, nullptr)); CLSID k; it->GetClassID(&k); L("%s", CN(k)); it->State(); CoTreatAsClass(kClass, CLSID_NULL); });
    Safe("activateas load fails", [&] { g.load = E_FAIL; L("= %d", it->ActivateAs(L"Other Object", kClass, kClass2)); it->State(); g.load = S_OK; CoTreatAsClass(kClass, CLSID_NULL); });
    quiet([&] { if (!it->m_lpObject) it->CreateNewItem(kClass); });
    CLSID x = kClass; x.Data1 = 77; wchar_t gg[40]; StringFromGUID2(x, gg, 40); std::wstring key = std::wstring(L"CLSID\\") + gg; auto reg = [&] { wchar_t b[100]{}; LONG n = 200; LONG r = RegQueryValueW(HKEY_CLASSES_ROOT, key.c_str(), b, &n); L("reg %d %S", r != 0, b); CoTreatAsClass(x, CLSID_NULL); RegDeleteTreeW(HKEY_CLASSES_ROOT, key.c_str()); };
    Safe("activateas unreg", [&] { L("= %d", it->ActivateAs(L"My Object", x, kClass2)); it->State(); reg(); });
    Safe("activateas unreg null", [&] { L("= %d", it->ActivateAs(nullptr, x, kClass2)); it->State(); reg(); });
    CLSID y = x; y.Data1 = 78; Safe("activateas new unreg", [&] { L("= %d", it->ActivateAs(L"My", kClass, y)); it->State(); CoTreatAsClass(kClass, CLSID_NULL); });
    quiet([&] { if (!it->m_lpObject) it->CreateNewItem(kClass); });
    Safe("save load number", [&] { CMemFile f; quiet([&] { for (int k = 0; k < 2; ++k) (new Item(c.doc))->CreateNewItem(kClass); CArchive a(&f, CArchive::store); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; c.doc->Serialize(a); }); L("next %lu", c.doc->m_dwNextItemNumber); Ctx d(0, comp); f.SeekToBegin(); CArchive a(&f, CArchive::load); a.m_pDocument = d.doc; a.m_bForceFlat = TRUE; quiet([&] { d.doc->Serialize(a); }); POSITION p = d.doc->GetStartPosition(); while (auto* k = d.doc->GetNextClientItem(p)) L("num %lu", k->m_dwItemNumber); L("next %lu", d.doc->m_dwNextItemNumber); auto* n = new Item(d.doc); quiet([&] { n->CreateNewItem(kClass); }); L("new %lu next %lu", n->m_dwItemNumber, d.doc->m_dwNextItemNumber); if (comp) Names(d.doc->m_lpRootStg, "root"); });
    Safe("delete", [&] { if (comp) Names(c.doc->m_lpRootStg, "root"); it->Delete(FALSE); if (comp) Names(c.doc->m_lpRootStg, "root"); L("n %d", (int)c.doc->m_docItemList.GetCount()); it->Delete(TRUE); L("n %d", (int)c.doc->m_docItemList.GetCount()); });
  }
}
MAIN
