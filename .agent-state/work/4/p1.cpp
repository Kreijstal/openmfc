#include "srv.h"
void Run() {
  for (int c = 0; c < 2; ++c) { L("==== compound %d", c);
    Doc d(c); Item* it = new Item(&d); it->State("new");
    Safe("create", [&] { L("= %d", it->CreateNewItem(kClass)); it->State(); L("next %lu", d.m_dwNextItemNumber); });
    Safe("again", [&] { it->Release(); L("= %d", it->CreateNewItem(kClass2)); it->State(); L("next %lu", d.m_dwNextItemNumber); });
    Safe("fail class", [&] { it->Release(); L("= %d", it->CreateNewItem(CLSID_NULL)); it->State(); L("next %lu", d.m_dwNextItemNumber); });
    Safe("create", [&] { L("= %d", it->CreateNewItem(kClass)); it->State(); L("next %lu", d.m_dwNextItemNumber); });
    Safe("name", [&] { wchar_t b[40]; it->GetItemName(b, 40); L("%S", b); it->m_dwItemNumber = 4294967295u; it->GetItemName(b, 40); L("%S", b); it->m_dwItemNumber = 1; });
    Safe("modified", [&] { L("= %d", it->IsModified()); g.dirty = true; L("= %d", it->IsModified()); g.dirty = false; g.dirtyFail = true; L("= %d", it->IsModified()); g.dirtyFail = false; g.noPersist = true; L("= %d", it->IsModified()); g.noPersist = false; });
    Safe("running", [&] { L("= %d", it->IsRunning()); it->Run(); L("= %d", it->IsRunning()); it->Run(); it->State(); });
    Safe("close", [&] { it->Close(); it->State(); it->Close(OLECLOSE_NOSAVE); });
    Safe("extent", [&] { CSize s(-1, -1); L("= %d", it->GetExtent(&s)); L("%ld %ld", s.cx, s.cy); L("= %d", it->GetExtent(&s, DVASPECT_ICON)); L("= %d", it->GetCachedExtent(&s)); L("%ld %ld", s.cx, s.cy); L("= %d", it->GetCachedExtent(&s, DVASPECT_ICON)); g.getext = E_FAIL; it->State(); s = CSize(7, 7); L("= %d", it->GetExtent(&s)); it->State(); L("%ld %ld", s.cx, s.cy); L("= %d", it->GetCachedExtent(&s)); g.getext = OLE_E_BLANK; L("= %d", it->GetExtent(&s)); L("%ld %ld", s.cx, s.cy); L("= %d", it->GetCachedExtent(&s)); it->State(); g.getext = S_OK; });
    Safe("setextent", [&] { it->SetExtent(CSize(100, 200)); it->SetExtent(CSize(1, 2), DVASPECT_ICON); it->State(); });
    Safe("setextent fail", [&] { g.extent = E_FAIL; it->SetExtent(CSize(100, 200)); it->State(); });
    g.extent = S_OK; it->State();
    Safe("hostnames", [&] { it->SetHostNames(L"a", L"b"); it->SetHostNames(L"a", nullptr); });
    Safe("types", [&] { CString s; it->GetUserType(USERCLASSTYPE_FULL, s); L("%S", s.GetString()); it->GetUserType(USERCLASSTYPE_SHORT, s); L("%S", s.GetString()); it->GetUserType(USERCLASSTYPE_APPNAME, s); L("%S", s.GetString()); CLSID k; it->GetClassID(&k); L("%s", CN(k)); it->GetUserType((USERCLASSTYPE)99, s); L("%S", s.GetString()); });
    Safe("link", [&] { L("= %d", it->UpdateLink()); g.uptodate = S_FALSE; L("= %d", it->UpdateLink()); L("utd %d", it->IsLinkUpToDate()); g.update = E_FAIL; L("= %d", it->UpdateLink()); it->State(); g.update = S_OK; g.uptodate = E_FAIL; L("= %d", it->UpdateLink()); L("utd %d", it->IsLinkUpToDate()); g.uptodate = S_OK; });
    Safe("options", [&] { L("= %d", it->GetLinkUpdateOptions()); });
    Safe("options", [&] { it->SetLinkUpdateOptions(OLEUPDATE_ONCALL); });
    g.noLink = false;
    Safe("options", [&] { it->UpdateItemType(); it->State(); it->SetLinkUpdateOptions(OLEUPDATE_ONCALL); L("= %d", it->GetLinkUpdateOptions()); it->SetLinkUpdateOptions((OLEUPDATE)9); });
    g.noLink = true; it->UpdateItemType();
    Safe("types", [&] { g.misc = OLEMISC_STATIC; it->UpdateItemType(); L("%d", it->GetType()); g.misc = OLEMISC_INSIDEOUT; it->UpdateItemType(); L("%d", it->GetType()); });
    Safe("release", [&] { it->Release(); it->State(); L("next %lu", d.m_dwNextItemNumber); it->Release(OLECLOSE_SAVEIFDIRTY); });
    Safe("empty type", [&] { it->UpdateItemType(); it->State(); });
    Safe("create draw none", [&] { L("= %d", it->CreateNewItem(kClass, OLERENDER_NONE)); it->State(); });
    Safe("delete0", [&] { it->Delete(FALSE); it->State(); });
    Safe("create fmt", [&] { L("= %d", it->CreateNewItem(kClass, OLERENDER_FORMAT, CF_METAFILEPICT)); it->State(); });
    Safe("delete", [&] { it->Delete(TRUE); });
    L("left %d", (int)d.m_docItemList.GetCount());
  } }
MAIN
