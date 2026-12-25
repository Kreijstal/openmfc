#include "srv.h"
#include "ctx.h"
void DumpStg(IStorage* s, const char* n) { if (!s) { L("%s: none", n); return; } CLSID c = CLSID_NULL; ReadClassStg(s, &c); CLIPFORMAT f = 0; LPOLESTR u = nullptr; ReadFmtUserTypeStg(s, &f, &u); L("%s: class %s fmt %d user %S", n, CN(c), f, u ? u : L"null"); }
const char* FN(CLIPFORMAT f) { static char b[64]; if (GetClipboardFormatNameA(f, b, 64)) return b; sprintf(b, "%d", f); return b; }
struct V2 : View { };
void DumpDesc(HGLOBAL h) { auto* d = (OBJECTDESCRIPTOR*)GlobalLock(h); L("desc cb%lu cls %s asp%lu size%ld,%ld pt%ld,%ld st%lx name%lu src%lu %S | %S", d->cbSize, CN(d->clsid), d->dwDrawAspect, d->sizel.cx, d->sizel.cy, d->pointl.x, d->pointl.y, d->dwStatus, d->dwFullUserTypeName, d->dwSrcOfCopy, d->dwFullUserTypeName ? (wchar_t*)((BYTE*)d + d->dwFullUserTypeName) : L"-", d->dwSrcOfCopy ? (wchar_t*)((BYTE*)d + d->dwSrcOfCopy) : L"-"); GlobalUnlock(h); }
void DumpSrc(COleDataSource* s) { auto* d = (IDataObject*)s->GetInterface(&IID_IDataObject); IEnumFORMATETC* e; if (d->EnumFormatEtc(DATADIR_GET, &e) != S_OK) { L("no formats"); return; } FORMATETC f; while (e->Next(1, &f, nullptr) == S_OK) { STGMEDIUM m{}; HRESULT h = d->GetData(&f, &m); L("fmt %s asp%lu idx%ld tymed%lu ptd%d get %x tymed%lu", FN(f.cfFormat), f.dwAspect, f.lindex, f.tymed, !!f.ptd, h, m.tymed); if (h == S_OK) { if (strstr(FN(f.cfFormat), "Descriptor")) DumpDesc(m.hGlobal); ReleaseStgMedium(&m); } } e->Release(); }
void Run() {
  { Ctx c(0); auto* it = c.it; auto* v = c.view;
    Safe("canactivate no obj", [&] { it->CanActivate(); it->State(); });
    it->m_pView = nullptr; it->m_nDrawAspect = DVASPECT_ICON; Safe("icon", [&] { it->CanActivate(); it->State(); }); it->m_nDrawAspect = DVASPECT_THUMBNAIL; Safe("thumb", [&] { it->CanActivate(); it->State(); }); it->m_nDrawAspect = DVASPECT_CONTENT;
    { Doc d2; auto* i2 = new Item(&d2); Safe("no view", [&] { i2->CanActivate(); i2->State(); }); }
    auto* f2 = new Frame; f2->Create(nullptr, L"Second", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 300)); auto* v2 = new View; CCreateContext cc{}; cc.m_pCurrentDoc = c.doc; v2->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 200), f2, AFX_IDW_PANE_FIRST + 1, &cc); f2->SetActiveView(v2); 
    it->m_pView = nullptr; Safe("two views", [&] { it->CanActivate(); L("first %d second %d", it->m_pView == v, it->m_pView == v2); });
    it->m_pView = nullptr; f2->ShowWindow(SW_SHOW); f2->ActivateFrame(-1); f2->SetActiveView(v2); Safe("two views, second visible active", [&] { it->CanActivate(); L("first %d second %d", it->m_pView == v, it->m_pView == v2); });
    it->m_pView = nullptr; c.main->ShowWindow(SW_HIDE); Safe("first hidden", [&] { it->CanActivate(); L("first %d second %d", it->m_pView == v, it->m_pView == v2); });
    it->m_pView = nullptr; f2->DestroyWindow();
  }
  for (int mode = 0; mode < 2; ++mode) { printf("==== mode %d\n", mode);
    Ctx c(mode); auto* it = c.it; auto* v = c.view; g_on = false; it->CreateNewItem(kClass); g_on = true;
    Safe("cliprect", [&] { CRect r(1, 1, 2, 2); it->m_pView = nullptr; }); 
    Safe("base position", [&] { CRect r(1, 1, 2, 2); it->base = true; it->OnGetItemPosition(r); it->base = false; });
    Safe("window ctx", [&] { it->m_pView = v; CFrameWnd *a = (CFrameWnd*)1, *b = (CFrameWnd*)1; OLEINPLACEFRAMEINFO i{sizeof i}; memset(&i, 0x55, sizeof i); i.cb = sizeof i; if (!mode) b = nullptr; int x = it->OnGetWindowContext(&a, &b, &i); L("%d %d %d", x, a == c.main, b == (mode ? c.frame : nullptr)); L("cb%u mdi%d hwnd%d acc%d n%u", i.cb, i.fMDIApp, i.hwndFrame == c.main->m_hWnd, i.haccel ? 1 : 0, i.cAccelEntries); });
    Safe("bars", [&] { CToolBar tb; tb.CreateEx(c.frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP); CToolBar tb2; tb2.CreateEx(c.frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_HIDE_INPLACE, CRect(0, 0, 0, 0), 555); CToolBar tb3; tb3.CreateEx(c.frame, TBSTYLE_FLAT, WS_CHILD | CBRS_TOP | CBRS_HIDE_INPLACE, CRect(0, 0, 0, 0), 556);
      auto p = [&] { L("vis %d %d %d flags %x %x %x", tb.IsWindowVisible(), tb2.IsWindowVisible(), tb3.IsWindowVisible(), tb.m_nStateFlags, tb2.m_nStateFlags, tb3.m_nStateFlags); }; p(); for (int k : {1, 0, 0, 1, 1, 0}) { L("= %d", it->OnShowControlBars(c.frame, k)); p(); } tb2.ShowWindow(SW_HIDE); L("= %d", it->OnShowControlBars(c.frame, 1)); p(); });
    Safe("title", [&] { L("= %d", it->OnUpdateFrameTitle()); it->m_pView = v; L("= %d", it->OnUpdateFrameTitle()); });
    Safe("onchange", [&] { it->OnChange(OLE_CHANGED, 0); it->OnChange(OLE_SAVED, 0); it->OnChange(OLE_CLOSED, 0); it->OnChange(OLE_RENAMED, 0); it->OnChange(OLE_CHANGED_STATE, 2); it->OnChange(OLE_CHANGED_ASPECT, 0); it->State(); });
    Safe("icon", [&] { HGLOBAL h = it->GetIconicMetafile(); L("%d", !!h); it->State(); });
    Safe("icon again", [&] { HGLOBAL h = it->GetIconicMetafile(); L("%d", !!h); it->State(); });
    Safe("aspect", [&] { it->SetDrawAspect(DVASPECT_ICON); it->State(); it->SetDrawAspect(DVASPECT_CONTENT); });
    Safe("set icon", [&] { L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); });
    Safe("set icon null", [&] { L("= %d", it->SetIconicMetafile(nullptr)); });
    g.noCache = true; Safe("set icon no cache", [&] { L("= %d", it->SetIconicMetafile(g_objs.back()->Meta())); it->State(); HGLOBAL h = it->GetIconicMetafile(); L("%d", !!h); }); g.noCache = false;
    Safe("draw", [&] { CWindowDC dc(nullptr); CRect r(0, 0, 10, 10); L("= %d", it->Draw(&dc, &r)); L("= %d", it->Draw(&dc, &r, DVASPECT_ICON)); it->m_nDrawAspect = DVASPECT_ICON; L("= %d", it->Draw(&dc, &r)); it->m_nDrawAspect = DVASPECT_CONTENT; Item e; L("= %d", e.Draw(&dc, &r)); CSize s; L("= %d", e.GetExtent(&s)); });
    Safe("draw mf", [&] { CMetaFileDC m; m.CreateEnhanced(nullptr, nullptr, nullptr, nullptr); m.SetAttribDC(nullptr); CRect r(0, 0, 10, 10); L("= %d", it->Draw(&m, &r)); CWindowDC ref(nullptr); m.SetAttribDC(ref); L("= %d", it->Draw(&m, &r)); m.ReleaseAttribDC(); DeleteEnhMetaFile(m.CloseEnhanced()); });
    Safe("clipboard", [&] { COleDataSource s; it->GetClipboardData(&s); DumpSrc(&s); });
    Safe("clipboard link", [&] { COleDataSource s; CPoint p(10, 20); CSize z(96, 48); it->GetClipboardData(&s, TRUE, &p, &z); DumpSrc(&s); });
    c.doc->SetPathName(L"C:\\x\\test.abc", FALSE);
    Safe("clipboard link with doc", [&] { COleDataSource s; it->GetClipboardData(&s, TRUE); DumpSrc(&s); });
    g.noLink = false; g_on = false; CreateFileMoniker(L"C:\\x\\test.abc", &g_objs.back()->mk); g_on = true; it->UpdateItemType();
    Safe("clipboard of link", [&] { COleDataSource s; it->GetClipboardData(&s, TRUE); DumpSrc(&s); });
    Safe("icon of link", [&] { HGLOBAL h = it->GetIconicMetafile(); L("%d", !!h); });
    g.noLink = true; it->UpdateItemType();
    Safe("copy", [&] { it->CopyToClipboard(TRUE); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); COleDataObject o; L("att %d", o.AttachClipboard()); L("%d %d", COleClientItem::CanCreateFromData(&o), COleClientItem::CanCreateLinkFromData(&o)); auto* n = new Item(c.doc); L("= %d", n->CreateFromClipboard()); n->State(); });
    Safe("copy no link", [&] { it->CopyToClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); auto* n = new Item(c.doc); L("= %d", n->CreateLinkFromClipboard()); n->State(); L("= %d", n->CreateStaticFromClipboard()); n->State(); });
    Safe("empty clip", [&] { OleSetClipboard(nullptr); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); COleDataObject o; L("att %d", o.AttachClipboard()); L("%d", COleClientItem::CanCreateFromData(&o)); auto* n = new Item(c.doc); L("= %d", n->CreateFromClipboard()); n->State(); });
    Safe("bitmap clip", [&] { OpenClipboard(nullptr); EmptyClipboard(); SetClipboardData(CF_BITMAP, CreateBitmap(4, 4, 1, 1, nullptr)); CloseClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); COleDataObject o; o.AttachClipboard(); L("%d %d", COleClientItem::CanCreateFromData(&o), COleClientItem::CanCreateLinkFromData(&o)); auto* n = new Item(c.doc); L("= %d", n->CreateFromClipboard()); n->State(); L("= %d", n->CreateStaticFromClipboard()); n->State(); });
    Safe("text clip", [&] { OpenClipboard(nullptr); EmptyClipboard(); HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, 4); *(int*)GlobalLock(h) = 65; GlobalUnlock(h); SetClipboardData(CF_UNICODETEXT, h); CloseClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); auto* n = new Item(c.doc); L("= %d", n->CreateFromClipboard()); n->State(); });
    Safe("wmf clip", [&] { OpenClipboard(nullptr); EmptyClipboard(); SetClipboardData(CF_METAFILEPICT, g_objs[0] ? g_objs[0]->Meta() : nullptr); CloseClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); });
    for (auto f : {CF_DIB, CF_ENHMETAFILE, CF_TIFF, CF_HDROP}) Safe("fmt clip", [&] { OpenClipboard(nullptr); EmptyClipboard(); SetClipboardData(f, GlobalAlloc(GHND, 100)); CloseClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); });
    for (auto f : {L"Embedded Object", L"Embed Source", L"Object Descriptor", L"Link Source", L"Link Source Descriptor", L"FileName", L"FileNameW", L"OwnerLink", L"ObjectLink", L"Native", L"Rich Text Format", L"DataObject"}) Safe("named clip", [&] { L("%S", f); OpenClipboard(nullptr); EmptyClipboard(); SetClipboardData(RegisterClipboardFormatW(f), GlobalAlloc(GHND, 100)); CloseClipboard(); L("paste %d link %d", COleClientItem::CanPaste(), COleClientItem::CanPasteLink()); });
    OpenClipboard(nullptr); EmptyClipboard(); CloseClipboard();
  } }
MAIN
