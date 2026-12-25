#include "srv.h"
#include "ctx.h"
void Dump(HMENU m, int depth = 0) { for (int i = 0; i < GetMenuItemCount(m); ++i) { MENUITEMINFOW mi{sizeof mi}; wchar_t b[100]{}; mi.fMask = MIIM_ID | MIIM_STATE | MIIM_FTYPE | MIIM_SUBMENU | MIIM_STRING; mi.dwTypeData = b; mi.cch = 100; GetMenuItemInfoW(m, i, TRUE, &mi); L("%*s%d '%S' id%x state%x type%x sub%d", depth * 2, "", i, b, mi.hSubMenu ? 0 : mi.wID, mi.fState, mi.fType, !!mi.hSubMenu); if (mi.hSubMenu) Dump(mi.hSubMenu, depth + 1); } }
void Verbs(REFCLSID c, std::vector<const wchar_t*> v) { wchar_t g[40]; StringFromGUID2(c, g, 40); std::wstring k = std::wstring(L"Software\\Classes\\CLSID\\") + g + L"\\Verb"; RegDeleteTreeW(HKEY_LOCAL_MACHINE, k.c_str()); int i = 0; for (auto* x : v) { SetKey(HKEY_LOCAL_MACHINE, k + L"\\" + std::to_wstring(i++), x); } }
void Run() {
  Ctx c(0); auto* it = c.it; g_on = false; it->CreateNewItem(kClass); g_on = true;
  auto menu = [&] { CMenu* m = new CMenu; m->CreatePopupMenu(); m->AppendMenu(MF_STRING, 1, L"Undo"); m->AppendMenu(MF_STRING, 0xE210, L"<<verbs>>"); m->AppendMenu(MF_STRING, 2, L"End"); return m; };
  auto test = [&](COleClientItem* i, UINT last, UINT conv, UINT pos = 1) { CMenu* m = menu(); AfxOleSetEditMenu(i, m, pos, 0xE210, last, conv); Dump(m->m_hMenu); };
  Safe("null", [&] { test(nullptr, 0xE21F, 0xE202); });
  Safe("null no conv", [&] { test(nullptr, 0xE21F, 0); });
  { Item e; Safe("empty item", [&] { test(&e, 0xE21F, 0xE202); }); }
  Safe("verbs", [&] { test(it, 0xE21F, 0xE202); });
  Safe("no convert", [&] { test(it, 0xE21F, 0); });
  Safe("last 0", [&] { test(it, 0, 0xE202); });
  Safe("few", [&] { test(it, 0xE210, 0xE202); });
  Safe("pos0", [&] { test(it, 0xE21F, 0xE202, 0); });
  Safe("pos9", [&] { test(it, 0xE21F, 0xE202, 9); });
  Safe("one verb", [&] { Verbs(kClass, {L"&Edit,0,2"}); test(it, 0xE21F, 0xE202); test(it, 0xE21F, 0); });
  Safe("no verb", [&] { Verbs(kClass, {}); test(it, 0xE21F, 0xE202); test(it, 0xE21F, 0); });
  Safe("many", [&] { Verbs(kClass, {L"&A,0,2", L"&B,1,2", L"C,8,2", L"D,3,3", L"E,0,1", L"F,2048,2"}); test(it, 0xE21F, 0xE202); test(it, 0xE212, 0); });
  Verbs(kClass, {L"&Edit,0,2", L"O&pen,0,2"});
  g.misc = OLEMISC_STATIC; it->UpdateItemType(); Safe("static", [&] { test(it, 0xE21F, 0xE202); });
  g.misc = 0; g.noLink = false; it->UpdateItemType(); Safe("link", [&] { test(it, 0xE21F, 0xE202); }); it->m_bLinkUnavail = TRUE; Safe("link unavail", [&] { test(it, 0xE21F, 0xE202); }); g.noLink = true; it->UpdateItemType(); Safe("unavail", [&] { test(it, 0xE21F, 0xE202); }); it->m_bLinkUnavail = FALSE;
  Safe("twice", [&] { CMenu* m = menu(); AfxOleSetEditMenu(it, m, 1, 0xE210, 0xE21F, 0xE202); AfxOleSetEditMenu(it, m, 1, 0xE210, 0xE21F, 0xE202); Dump(m->m_hMenu); AfxOleSetEditMenu(nullptr, m, 1, 0xE210, 0xE21F, 0xE202); Dump(m->m_hMenu); });
  Safe("aspect icon", [&] { it->m_nDrawAspect = DVASPECT_ICON; test(it, 0xE21F, 0xE202); it->m_nDrawAspect = DVASPECT_CONTENT; });
  Safe("printdevice", [&] { IOleCache* k = (IOleCache*)1; DVTARGETDEVICE* t = (DVTARGETDEVICE*)1; DWORD n = 1; int x = it->GetPrintDeviceInfo(&k, &t, &n); L("%d %d %d %d", x, !!k, !!t, n); });
  union { DVTARGETDEVICE t; BYTE b[60]; } u{}; u.t.tdSize = 60; wcscpy((wchar_t*)(u.b + 12), L"drv"); u.t.tdDriverNameOffset = 12; wcscpy((wchar_t*)(u.b + 20), L"dev"); u.t.tdDeviceNameOffset = 20; wcscpy((wchar_t*)(u.b + 28), L"port"); u.t.tdPortNameOffset = 28;
  auto info = [&] { IOleCache* k = nullptr; DVTARGETDEVICE* t = nullptr; DWORD n = 0; int x = it->GetPrintDeviceInfo(&k, &t, &n); L("info %d %d %d %d same%d", x, !!k, !!t, n, t && !memcmp(t, &u, 60)); if (k) { IEnumSTATDATA* e; if (k->EnumCache(&e) == S_OK && e) { STATDATA s; while (e->Next(1, &s, nullptr) == S_OK) L("cache %d asp%lu ptd%d tymed%lu flags%lx con%lu", s.formatetc.cfFormat, s.formatetc.dwAspect, !!s.formatetc.ptd, s.formatetc.tymed, s.advf, s.dwConnection); } } };
  Safe("set", [&] { L("= %d", it->SetPrintDevice(&u.t)); info(); L("= %d", it->SetPrintDevice(&u.t)); info(); u.b[50] = 1; L("= %d", it->SetPrintDevice(&u.t)); info(); L("= %d", it->SetPrintDevice((DVTARGETDEVICE*)nullptr)); info(); L("= %d", it->SetPrintDevice((DVTARGETDEVICE*)nullptr)); info(); });
  it->m_nDrawAspect = DVASPECT_ICON; Safe("set icon aspect", [&] { L("= %d", it->SetPrintDevice(&u.t)); info(); }); it->m_nDrawAspect = DVASPECT_CONTENT; 
  Safe("set dlg", [&] { PRINTDLG p{sizeof p}; L("= %d", it->SetPrintDevice(&p)); info(); });
  g.noCache = true; Safe("set no cache", [&] { L("= %d", it->SetPrintDevice(&u.t)); info(); }); Safe("set0 no cache", [&] { L("= %d", it->SetPrintDevice((DVTARGETDEVICE*)nullptr)); }); g.noCache = false;
  for (bool link : {false, true}) for (bool comp : {false, true}) { Doc d(comp); auto* n = new Item(&d); g.noLink = !link; g.dirty = false; Safe("freeze", [&] { n->CreateNewItem(kClass); n->State(); L("= %d", n->FreezeLink()); n->State(); L("next %lu", d.m_dwNextItemNumber); L("= %d", n->FreezeLink()); n->State(); }); }
  g.noData = true; { Doc d; auto* n = new Item(&d); Safe("freeze no data", [&] { n->CreateNewItem(kClass, OLERENDER_NONE); L("= %d", n->FreezeLink()); n->State(); }); } g.noData = false;
}
MAIN
