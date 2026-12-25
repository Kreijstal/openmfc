// An OLE server in this process that logs every call, and a container that logs every overridable call.
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <afxwin.h>
#include <afxole.h>
#include <afxodlgs.h>
#include <afxpriv.h>
#include <afxext.h>
#include <afxdocob.h>
#include <stdio.h>
#include <stdarg.h>
#include <string>
#include <algorithm>
#include <vector>
inline bool g_on = true;
inline int g_depth = 0;
inline void L(const char* f, ...) { if (!g_on) return; char b[1500]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); printf("%*s%s\n", 2 * g_depth, "", b); }
struct In { In() { ++g_depth; } ~In() { --g_depth; } };
inline const char* R(LPCRECT r) { static char b[8][64]; static int n; char* p = b[n++ & 7]; if (!r) return "null"; sprintf(p, "(%ld,%ld,%ld,%ld)", r->left, r->top, r->right, r->bottom); return p; }
inline const CLSID kClass = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x4a, 0x01}};
inline const CLSID kClass2 = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x4a, 0x02}};
inline const char* CN(REFCLSID c) { if (c == kClass) return "kClass"; if (c == kClass2) return "kClass2"; if (c == CLSID_NULL) return "null"; return "other"; }
inline bool SetKey(HKEY root, const std::wstring& k, const wchar_t* v) { return RegSetValueW(root, k.c_str(), REG_SZ, v, 0) == 0; }
struct Reg {
    HKEY root = HKEY_LOCAL_MACHINE; std::wstring key; std::wstring prog;
    Reg(REFCLSID c, const wchar_t* name, const wchar_t* progid) {
        wchar_t g[40]; StringFromGUID2(c, g, 40); key = std::wstring(L"Software\\Classes\\CLSID\\") + g; prog = std::wstring(L"Software\\Classes\\") + progid; RegDeleteTreeW(root, key.c_str()); RegDeleteTreeW(HKEY_CURRENT_USER, key.c_str());
        if (!SetKey(root, key, name)) { root = HKEY_CURRENT_USER; SetKey(root, key, name); }
        SetKey(root, key + L"\\Verb\\0", L"&Edit,0,2"); SetKey(root, key + L"\\Verb\\1", L"&Play,0,3"); SetKey(root, key + L"\\Verb\\2", L"Ou&tline,1,2"); SetKey(root, key + L"\\Verb\\3", L"Hidden,0,0");
        SetKey(root, key + L"\\AuxUserType\\2", (std::wstring(L"S") + progid).c_str()); SetKey(root, key + L"\\AuxUserType\\3", L"App");
        SetKey(root, key + L"\\ProgID", progid); SetKey(root, key + L"\\Insertable", L""); SetKey(root, key + L"\\InprocServer32", L"ole32.dll"); SetKey(root, key + L"\\DefaultIcon", L"shell32.dll,1");
        SetKey(root, prog, name); SetKey(root, prog + L"\\CLSID", g); SetKey(root, prog + L"\\Insertable", L"");
    }
    ~Reg() { RegDeleteTreeW(root, key.c_str()); RegDeleteTreeW(root, prog.c_str()); }
};
struct Obj;
inline std::vector<Obj*> g_objs;
struct Cfg { bool dirty = false; bool dirtyFail = false; HRESULT save = S_OK, load = S_OK, verb = S_OK, close = S_OK, update = S_OK, uptodate = S_OK, extent = S_OK, uiDeact = S_OK, ipDeact = S_OK, undo = S_OK, initnew = S_OK, advise = S_OK, getext = S_OK, setrects = S_OK; DWORD misc = OLEMISC_INSIDEOUT; bool lazyClose = false, lazyUI = false, lazyIP = false, logCache = false, noAdv = false; HRESULT cacheRes = S_OK, draw = S_OK; bool noInPlace = false, noView2 = false, noView = false, noRun = false, noPersist = false, noLink = true, showOnVerb = false, activate = false, ui = false, notify = true, noData = false, menus = true, savedOnClose = false, noCache = false; };
inline Cfg g; inline void (*g_menuHook)(HMENU) = nullptr;
struct Obj : IOleObject, IDataObject, IPersistStorage, IOleInPlaceObject, IOleInPlaceActiveObject, IRunnableObject, IViewObject2, IOleLink {
    LONG refs = 1; CLSID cls; IUnknown* cache = nullptr; IOleClientSite* site = nullptr; IStorage* stg = nullptr; IAdviseSink* sink = nullptr; IViewObject2* view = nullptr;
    IOleInPlaceFrame* frame = nullptr; IOleInPlaceUIWindow* doc = nullptr; HWND wnd = nullptr; HMENU menu = nullptr; HOLEMENU ole = nullptr; bool ip = false, ui = false, running = false; SIZEL ext{2540, 1270}; DWORD upd = OLEUPDATE_ALWAYS; IMoniker* mk = nullptr;
    int id; static inline int next = 1; CString data = L"data"; bool dirty = false;
    Obj(REFCLSID c) : cls(c), id(next++) { CreateDataCache(static_cast<IOleObject*>(this), c, IID_IUnknown, (void**)&cache); clog.me = this; g_objs.push_back(this); }
    ~Obj() { L("o%d destroyed", id); if (stg) stg->Release(); if (wnd) DestroyWindow(wnd); refs = 1000; if (cache) cache->Release(); for (auto& o : g_objs) if (o == this) o = nullptr; }
    STDMETHODIMP QueryInterface(REFIID i, void** o) override {
        *o = nullptr;
        if (i == IID_IUnknown || i == IID_IOleObject) *o = static_cast<IOleObject*>(this);
        else if (i == IID_IDataObject && !g.noData) *o = static_cast<IDataObject*>(this);
        else if ((i == IID_IPersistStorage || i == IID_IPersist) && !g.noPersist) *o = static_cast<IPersistStorage*>(this);
        else if ((i == IID_IOleInPlaceObject || i == IID_IOleWindow) && !g.noInPlace) *o = static_cast<IOleInPlaceObject*>(this);
        else if (i == IID_IOleInPlaceActiveObject && !g.noInPlace) *o = static_cast<IOleInPlaceActiveObject*>(this);
        else if (i == IID_IRunnableObject && !g.noRun) *o = static_cast<IRunnableObject*>(this);
        else if (i == IID_IViewObject2 && !g.noView2 && !g.noView) *o = static_cast<IViewObject2*>(this);
        else if (i == IID_IViewObject && !g.noView) *o = static_cast<IViewObject*>(this);
        else if (i == IID_IOleLink && !g.noLink) *o = static_cast<IOleLink*>(this);
        else if (i == IID_IOleCache && g.logCache && !g.noCache) *o = &clog;
        else if ((i == IID_IOleCache || i == IID_IOleCache2) && cache && !g.noCache) return cache->QueryInterface(i, o);
        if (*o) { AddRef(); return S_OK; } return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { if (refs > 900) return 1; if (--refs == 0) { delete this; return 0; } return refs; }
    struct CacheLog : IOleCache { Obj* me; STDMETHODIMP QueryInterface(REFIID i, void** o) override { return me->QueryInterface(i, o); } STDMETHODIMP_(ULONG) AddRef() override { return me->AddRef(); } STDMETHODIMP_(ULONG) Release() override { return me->Release(); }
        STDMETHODIMP Cache(FORMATETC* f, DWORD a, DWORD* c) override { L("o%d Cache cf%d asp%lu idx%ld tymed%lu ptd%d advf%lx con%d", me->id, f->cfFormat, f->dwAspect, f->lindex, f->tymed, !!f->ptd, a, !!c); if (c) *c = 9; return g.cacheRes; }
        STDMETHODIMP Uncache(DWORD c) override { L("o%d Uncache %lu", me->id, c); return S_OK; } STDMETHODIMP EnumCache(IEnumSTATDATA** e) override { L("o%d EnumCache", me->id); *e = nullptr; return S_OK; } STDMETHODIMP InitCache(IDataObject*) override { return S_OK; }
        STDMETHODIMP SetData(FORMATETC* f, STGMEDIUM* m, BOOL r) override { L("o%d Cache.SetData cf%d asp%lu tymed%lu/%lu rel%d", me->id, f->cfFormat, f->dwAspect, f->tymed, m->tymed, r); return S_OK; } } clog;
    IViewObject2* V() { if (!view && cache) { cache->QueryInterface(IID_IViewObject2, (void**)&view); if (view) { Release(); } } return view; }
    // IOleObject
    STDMETHODIMP SetClientSite(IOleClientSite* s) override { L("o%d SetClientSite %d", id, !!s); if (s) s->AddRef(); if (site) site->Release(); site = s; return S_OK; }
    STDMETHODIMP GetClientSite(IOleClientSite** s) override { if ((*s = site)) site->AddRef(); return S_OK; }
    STDMETHODIMP SetHostNames(LPCOLESTR a, LPCOLESTR b) override { L("o%d SetHostNames %S %S", id, a ? a : L"null", b ? b : L"null"); return S_OK; }
    STDMETHODIMP Close(DWORD o) override { L("o%d Close %lu", id, o); In in; if (g.lazyClose) return g.close; if (ip) InPlaceDeactivate(); if (o != OLECLOSE_NOSAVE && g.savedOnClose && site) L("SaveObject -> %x", site->SaveObject()); if (running && site) site->OnShowWindow(FALSE); running = false; if (sink && g.notify) sink->OnClose(); return g.close; }
    STDMETHODIMP SetMoniker(DWORD w, IMoniker*) override { L("o%d SetMoniker %lu", id, w); return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** m) override { *m = mk; if (mk) mk->AddRef(); return mk ? S_OK : E_FAIL; }
    STDMETHODIMP InitFromData(IDataObject*, BOOL f, DWORD) override { L("o%d InitFromData %d", id, f); return S_FALSE; }
    STDMETHODIMP GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    STDMETHODIMP DoVerb(LONG v, LPMSG m, IOleClientSite* s, LONG idx, HWND h, LPCRECT r) override {
        L("o%d DoVerb %ld msg%d site%d %ld hwnd%d %s", id, v, !!m, s == site, idx, !!h, R(r)); In in; AddRef(); running = true;
        if (g.showOnVerb && s) { L("ShowObject %x", s->ShowObject()); L("OnShowWindow %x", s->OnShowWindow(TRUE)); }
        if (g.activate && v != OLEIVERB_HIDE && v != OLEIVERB_OPEN) Activate(s, r, g.ui && v != OLEIVERB_INPLACEACTIVATE, h);
        if (v == OLEIVERB_HIDE && ip) InPlaceDeactivate();
        HRESULT x = g.verb; Release(); return x; }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB** e) override { return OleRegEnumVerbs(cls, e); }
    STDMETHODIMP Update() override { L("o%d Update", id); return g.update; }
    STDMETHODIMP IsUpToDate() override { L("o%d IsUpToDate", id); return g.uptodate; }
    STDMETHODIMP GetUserClassID(CLSID* c) override { *c = cls; return S_OK; }
    STDMETHODIMP GetUserType(DWORD f, LPOLESTR* s) override { return OleRegGetUserType(cls, f, s); }
    STDMETHODIMP SetExtent(DWORD a, SIZEL* s) override { L("o%d SetExtent %lu %ld,%ld", id, a, s->cx, s->cy); if (SUCCEEDED(g.extent)) ext = *s; return g.extent; }
    STDMETHODIMP GetExtent(DWORD a, SIZEL* s) override { L("o%d GetExtent %ld", id, (long)a); if (SUCCEEDED(g.getext)) *s = ext; return g.getext; }
    STDMETHODIMP Advise(IAdviseSink* s, DWORD* c) override { L("o%d Advise", id); if (FAILED(g.advise)) return g.advise; if (s) s->AddRef(); if (sink) sink->Release(); sink = s; *c = 77; return S_OK; }
    STDMETHODIMP Unadvise(DWORD c) override { L("o%d Unadvise %lu", id, c); if (sink) sink->Release(); sink = nullptr; return S_OK; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* s) override { *s = g.misc; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }
    // IDataObject
    HGLOBAL Meta() { HDC m = CreateMetaFileW(nullptr); SetMapMode(m, MM_ANISOTROPIC); SetWindowExtEx(m, 100, 100, nullptr); Rectangle(m, 1, 1, 99, 99); HMETAFILE f = CloseMetaFile(m); HGLOBAL h = GlobalAlloc(GHND, sizeof(METAFILEPICT)); auto* p = (METAFILEPICT*)GlobalLock(h); p->mm = MM_ANISOTROPIC; p->xExt = ext.cx; p->yExt = ext.cy; p->hMF = f; GlobalUnlock(h); return h; }
    STDMETHODIMP QueryGetData(FORMATETC* f) override { return f->cfFormat == CF_METAFILEPICT && (f->tymed & TYMED_MFPICT) && f->dwAspect == DVASPECT_CONTENT ? S_OK : DV_E_FORMATETC; }
    STDMETHODIMP GetData(FORMATETC* f, STGMEDIUM* m) override { memset(m, 0, sizeof *m); L("o%d GetData cf%s asp%lu", id, f->cfFormat == CF_METAFILEPICT ? "META" : "?", f->dwAspect); if (QueryGetData(f) != S_OK) return DV_E_FORMATETC; m->tymed = TYMED_MFPICT; m->hMetaFilePict = Meta(); return S_OK; }
    STDMETHODIMP GetDataHere(FORMATETC*, STGMEDIUM*) override { return DV_E_FORMATETC; }
    STDMETHODIMP GetCanonicalFormatEtc(FORMATETC*, FORMATETC* o) override { o->ptd = nullptr; return DATA_S_SAMEFORMATETC; }
    STDMETHODIMP SetData(FORMATETC*, STGMEDIUM*, BOOL) override { return E_NOTIMPL; }
    STDMETHODIMP EnumFormatEtc(DWORD, IEnumFORMATETC**) override { return E_NOTIMPL; }
    STDMETHODIMP DAdvise(FORMATETC*, DWORD, IAdviseSink*, DWORD*) override { return OLE_E_ADVISENOTSUPPORTED; }
    STDMETHODIMP DUnadvise(DWORD) override { return OLE_E_ADVISENOTSUPPORTED; }
    STDMETHODIMP EnumDAdvise(IEnumSTATDATA**) override { return OLE_E_ADVISENOTSUPPORTED; }
    // IPersistStorage
    STDMETHODIMP GetClassID(CLSID* c) override { *c = cls; return S_OK; }
    STDMETHODIMP IsDirty() override { L("o%d IsDirty", id); return g.dirtyFail ? E_FAIL : (dirty || g.dirty) ? S_OK : S_FALSE; }
    void Take(IStorage* s) { if (s) s->AddRef(); if (stg) stg->Release(); stg = s; }
    IPersistStorage* CP() { IPersistStorage* p = nullptr; if (cache && SUCCEEDED(cache->QueryInterface(IID_IPersistStorage, (void**)&p)) && p) Release(); return p; }
    STDMETHODIMP InitNew(IStorage* s) override { L("o%d InitNew", id); if (FAILED(g.initnew)) return g.initnew; Take(s); if (auto* p = CP()) { p->InitNew(s); } return S_OK; }
    STDMETHODIMP Load(IStorage* s) override { L("o%d Load", id); if (FAILED(g.load)) return g.load; Take(s); IStream* st; if (SUCCEEDED(s->OpenStream(L"text", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &st))) { wchar_t b[100]{}; ULONG n; st->Read(b, 198, &n); st->Release(); data = b; } if (auto* p = CP()) p->Load(s); return S_OK; }
    STDMETHODIMP Save(IStorage* s, BOOL same) override { L("o%d Save same%d", id, same); if (FAILED(g.save)) return g.save; IStream* st; if (SUCCEEDED(s->CreateStream(L"text", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &st))) { st->Write(data.GetString(), data.GetLength() * 2, nullptr); st->Release(); } if (auto* p = CP()) p->Save(s, same); dirty = false; return S_OK; }
    STDMETHODIMP SaveCompleted(IStorage* s) override { L("o%d SaveCompleted %s", id, !s ? "null" : s == stg ? "same" : "new"); if (s) Take(s); if (auto* p = CP()) p->SaveCompleted(s); return S_OK; }
    STDMETHODIMP HandsOffStorage() override { L("o%d HandsOff", id); Take(nullptr); if (auto* p = CP()) p->HandsOffStorage(); return S_OK; }
    // in place
    void Activate(IOleClientSite* cs, LPCRECT r, bool uiToo, HWND) {
        IOleInPlaceSite* s = nullptr; if (!cs || FAILED(cs->QueryInterface(IID_IOleInPlaceSite, (void**)&s))) return;
        if (!ip) { HRESULT c = s->CanInPlaceActivate(); L("CanInPlaceActivate %x", c); if (c != S_OK) { s->Release(); return; }
            HWND p = nullptr; L("GetWindow %x", s->GetWindow(&p)); RECT pos{}, clip{}; OLEINPLACEFRAMEINFO fi{sizeof fi}; { L("GetWindowContext"); In in; HRESULT x = s->GetWindowContext(&frame, &doc, &pos, &clip, &fi); L("= %x frame%d doc%d pos%s clip%s mdi%d acc%d cb%d hf%d", x, !!frame, !!doc, R(&pos), R(&clip), fi.fMDIApp, !!fi.haccel, fi.cb, !!fi.hwndFrame); }
            wnd = CreateWindowW(L"EDIT", L"srv", WS_CHILD | WS_VISIBLE, pos.left, pos.top, pos.right - pos.left, pos.bottom - pos.top, p, nullptr, nullptr, nullptr); ip = true; { L("OnInPlaceActivate"); In in; L("= %x", s->OnInPlaceActivate()); } }
        if (uiToo && !ui) UIOn(s);
        s->Release(); }
    void UIOn(IOleInPlaceSite* s) { ui = true; { L("OnUIActivate"); In in; L("= %x", s->OnUIActivate()); }
        if (frame) L("frame.SetActiveObject %x", frame->SetActiveObject(this, L"obj")); if (doc) L("doc.SetActiveObject %x", doc->SetActiveObject(this, L"obj"));
        if (frame && g.menus) { menu = CreateMenu(); OLEMENUGROUPWIDTHS w{}; L("InsertMenus %x", frame->InsertMenus(menu, &w)); L("widths %ld %ld %ld %ld %ld %ld n%d", w.width[0], w.width[1], w.width[2], w.width[3], w.width[4], w.width[5], GetMenuItemCount(menu)); if (g_menuHook) g_menuHook(menu); ole = OleCreateMenuDescriptor(menu, &w); L("SetMenu %x", frame->SetMenu(menu, ole, wnd)); } }
    STDMETHODIMP GetWindow(HWND* h) override { *h = wnd; return wnd ? S_OK : E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL b) override { L("o%d CSH %d", id, b); return S_OK; }
    STDMETHODIMP UIDeactivate() override { L("o%d UIDeactivate", id); if (FAILED(g.uiDeact) || g.lazyUI) return g.uiDeact; In in; if (!ui) return S_OK; ui = false; if (frame) { if (menu) { L("SetMenu0 %x", frame->SetMenu(nullptr, nullptr, nullptr)); L("RemoveMenus %x", frame->RemoveMenus(menu)); OleDestroyMenuDescriptor(ole); DestroyMenu(menu); menu = nullptr; } L("frame.SetActiveObject0 %x", frame->SetActiveObject(nullptr, nullptr)); } if (doc) L("doc.SetActiveObject0 %x", doc->SetActiveObject(nullptr, nullptr));
        IOleInPlaceSite* s; if (site && SUCCEEDED(site->QueryInterface(IID_IOleInPlaceSite, (void**)&s))) { L("OnUIDeactivate"); In in2; L("= %x", s->OnUIDeactivate(FALSE)); s->Release(); } return S_OK; }
    STDMETHODIMP InPlaceDeactivate() override { L("o%d InPlaceDeactivate", id); if (FAILED(g.ipDeact) || g.lazyIP) return g.ipDeact; In in; if (!ip) return S_OK; UIDeactivate(); ip = false; if (wnd) { HWND w = wnd; wnd = nullptr; DestroyWindow(w); } if (frame) { frame->Release(); frame = nullptr; } if (doc) { doc->Release(); doc = nullptr; }
        IOleInPlaceSite* s; if (site && SUCCEEDED(site->QueryInterface(IID_IOleInPlaceSite, (void**)&s))) { L("OnInPlaceDeactivate"); In in2; L("= %x", s->OnInPlaceDeactivate()); s->Release(); } return S_OK; }
    STDMETHODIMP SetObjectRects(LPCRECT a, LPCRECT b) override { L("o%d SetObjectRects %s %s", id, R(a), R(b)); if (wnd && a) MoveWindow(wnd, a->left, a->top, a->right - a->left, a->bottom - a->top, TRUE); return g.setrects; }
    STDMETHODIMP ReactivateAndUndo() override { L("o%d ReactivateAndUndo", id); return g.undo; }
    STDMETHODIMP TranslateAccelerator(LPMSG) override { return S_FALSE; }
    STDMETHODIMP OnFrameWindowActivate(BOOL b) override { L("o%d OnFrameWindowActivate %d", id, b); return S_OK; }
    STDMETHODIMP OnDocWindowActivate(BOOL b) override { L("o%d OnDocWindowActivate %d", id, b); return S_OK; }
    STDMETHODIMP ResizeBorder(LPCRECT r, IOleInPlaceUIWindow*, BOOL f) override { L("o%d ResizeBorder %d", id, f); return S_OK; }
    STDMETHODIMP EnableModeless(BOOL b) override { L("o%d EnableModeless %d", id, b); return S_OK; }
    // IRunnableObject
    STDMETHODIMP GetRunningClass(LPCLSID c) override { *c = cls; return S_OK; }
    STDMETHODIMP Run(LPBINDCTX) override { L("o%d Run", id); running = true; return S_OK; }
    STDMETHODIMP_(BOOL) IsRunning() override { return running; }
    STDMETHODIMP LockRunning(BOOL a, BOOL b) override { L("o%d LockRunning %d %d", id, a, b); return S_OK; }
    STDMETHODIMP SetContainedObject(BOOL b) override { L("o%d SetContainedObject %d", id, b); return S_OK; }
    // IViewObject2
    STDMETHODIMP Draw(DWORD a, LONG i, void* p, DVTARGETDEVICE* t, HDC r, HDC d, LPCRECTL b, LPCRECTL w, BOOL(__stdcall* c)(ULONG_PTR), ULONG_PTR k) override { L("o%d Draw asp%lu %ld ptd%d ref%d %s wb%s cont%d", id, a, i, !!t, !!r, R((LPCRECT)b), R((LPCRECT)w), !!c); if (FAILED(g.draw)) return g.draw; if (b) Rectangle(d, b->left, b->top, b->right, b->bottom); return S_OK; }
    STDMETHODIMP GetColorSet(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, LOGPALETTE**) override { return S_FALSE; }
    STDMETHODIMP Freeze(DWORD, LONG, void*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unfreeze(DWORD) override { return E_NOTIMPL; }
    DWORD vAsp = 0, vF = 0; IAdviseSink* vSink = nullptr;
    STDMETHODIMP SetAdvise(DWORD a, DWORD f, IAdviseSink* s) override { L("o%d SetAdvise asp%lu flags%lu sink%d", id, a, f, !!s); if (s) s->AddRef(); if (vSink) vSink->Release(); vSink = s; vAsp = a; vF = f; return S_OK; }
    STDMETHODIMP GetAdvise(DWORD* a, DWORD* f, IAdviseSink** s) override { L("o%d GetAdvise %d%d%d", id, !!a, !!f, !!s); if (g.noAdv) { if (a) *a = 0; if (f) *f = 0; if (s) *s = nullptr; return S_OK; } if (a) *a = vAsp; if (f) *f = vF; if (s) { *s = vSink; if (vSink) vSink->AddRef(); } return S_OK; }
    STDMETHODIMP GetExtent(DWORD a, LONG i, DVTARGETDEVICE* t, SIZEL* s) override { L("o%d View.GetExtent asp%ld %ld ptd%d", id, (long)a, i, !!t); if (SUCCEEDED(g.getext)) { s->cx = ext.cx + 1; s->cy = ext.cy + 1; } return g.getext; }
    // IOleLink
    STDMETHODIMP SetUpdateOptions(DWORD o) override { L("o%d SetUpdateOptions %lu", id, o); upd = o; return o > 3 ? E_INVALIDARG : S_OK; }
    STDMETHODIMP GetUpdateOptions(DWORD* o) override { *o = upd; return S_OK; }
    STDMETHODIMP SetSourceMoniker(IMoniker* m, REFCLSID) override { L("o%d SetSourceMoniker", id); if (m) m->AddRef(); if (mk) mk->Release(); mk = m; return S_OK; }
    STDMETHODIMP GetSourceMoniker(IMoniker** m) override { return GetMoniker(0, 0, m); }
    STDMETHODIMP SetSourceDisplayName(LPCOLESTR) override { return S_OK; }
    STDMETHODIMP GetSourceDisplayName(LPOLESTR* s) override { L("o%d GetSourceDisplayName", id); return SHStrDupW(L"C:\\dir\\file.ext", s), S_OK; }
    static HRESULT SHStrDupW(LPCWSTR a, LPWSTR* o) { *o = (LPWSTR)CoTaskMemAlloc(2 * wcslen(a) + 2); wcscpy(*o, a); return S_OK; }
    STDMETHODIMP BindToSource(DWORD, IBindCtx*) override { return S_OK; }
    STDMETHODIMP BindIfRunning() override { return E_FAIL; }
    STDMETHODIMP GetBoundSource(IUnknown** u) override { *u = nullptr; return E_FAIL; }
    STDMETHODIMP UnbindSource() override { return S_OK; }
    STDMETHODIMP Update(IBindCtx*) override { L("o%d Link.Update", id); return g.update; }
};
struct Factory : IClassFactory {
    CLSID cls; DWORD cookie = 0; Factory(REFCLSID c) : cls(c) { CoRegisterClassObject(c, this, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie); }
    ~Factory() { CoRevokeClassObject(cookie); }
    STDMETHODIMP QueryInterface(REFIID i, void** o) override { if (i == IID_IUnknown || i == IID_IClassFactory) { *o = this; return S_OK; } *o = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP CreateInstance(IUnknown* outer, REFIID i, void** o) override { *o = nullptr; if (outer) return CLASS_E_NOAGGREGATION; Obj* x = new Obj(cls); L("create o%d %s", x->id, CN(cls)); HRESULT r = x->QueryInterface(i, o); x->Release(); return r; }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
};
#define LOGV(call, ...) L("item." __VA_ARGS__); In in_; call
struct Doc : COleDocument {
    Doc(bool c = false) { m_bAutoDelete = FALSE; if (c) { EnableCompoundFile(); g_on = false; OnNewDocument(); g_on = true; } }
    ~Doc() { bool on = g_on; g_on = false; COleDocument::DeleteContents(); g_on = on; }
    void SetModifiedFlag(BOOL b) override { L("doc.SetModifiedFlag %d", b); COleDocument::SetModifiedFlag(b); }
    using COleDocument::m_lpRootStg; using COleDocument::m_bSameAsLoad; using COleDocument::m_bRemember; using COleDocument::m_dwNextItemNumber; using COleDocument::m_bCompoundFile;
};
struct Item : COleClientItem {
    DECLARE_SERIAL(Item)
    Item(COleDocument* d = nullptr) : COleClientItem(d) {}
    ~Item() { L("~item"); }
    CRect pos{10, 20, 110, 70}; bool base = false;
    void SetDrawAspect(DVASPECT a) override { LOGV(COleClientItem::SetDrawAspect(a), "SetDrawAspect %d", a); }
    void Release(OLECLOSE o = OLECLOSE_NOSAVE) override { LOGV(COleClientItem::Release(o), "Release %d", o); }
    BOOL DoVerb(LONG v, CView* w, LPMSG m = nullptr) override { L("item.DoVerb %ld", v); In in; return COleClientItem::DoVerb(v, w, m); }
    COleDataSource* OnGetClipboardData(BOOL l, LPPOINT o, LPSIZE s) override { L("item.OnGetClipboardData %d %d %d", l, !!o, !!s); if (o) L("off %ld %ld", o->x, o->y); if (s) L("size %ld %ld", s->cx, s->cy); In in; return COleClientItem::OnGetClipboardData(l, o, s); }
    BOOL ConvertTo(REFCLSID c) override { L("item.ConvertTo %s", CN(c)); In in; return COleClientItem::ConvertTo(c); }
    BOOL ActivateAs(LPCTSTR u, REFCLSID a, REFCLSID b) override { L("item.ActivateAs %S %s %s", u ? u : L"null", CN(a), CN(b)); In in; return COleClientItem::ActivateAs(u, a, b); }
    void OnChange(OLE_NOTIFICATION c, DWORD p) override { Thr(); L("item.OnChange %d %lu state%d", c, p, m_nItemState); In in; COleClientItem::OnChange(c, p); }
    void OnGetItemPosition(CRect& r) override { L("item.OnGetItemPosition %s", R(r)); In in; if (base) { COleClientItem::OnGetItemPosition(r); L("base %s", R(r)); } else r = pos; }
    BOOL OnScrollBy(CSize s) override { Thr(); L("item.OnScrollBy %ld %ld", s.cx, s.cy); In in; return COleClientItem::OnScrollBy(s); }
    void OnDiscardUndoState() override { Thr(); LOGV(COleClientItem::OnDiscardUndoState(), "OnDiscardUndoState"); }
    void OnDeactivateAndUndo() override { Thr(); LOGV(COleClientItem::OnDeactivateAndUndo(), "OnDeactivateAndUndo"); }
    void OnDeactivateUI(BOOL u) override { Thr(); LOGV(COleClientItem::OnDeactivateUI(u), "OnDeactivateUI %d state%d", u, m_nItemState); }
    void OnShowItem() override { Thr(); LOGV(COleClientItem::OnShowItem(), "OnShowItem"); }
    void OnGetClipRect(CRect& r) override { L("item.OnGetClipRect %s", R(r)); In in; COleClientItem::OnGetClipRect(r); }
    BOOL CanActivate() override { Thr(); BOOL b = COleClientItem::CanActivate(); L("item.CanActivate %d", b); return b; }
    void OnActivate() override { Thr(); LOGV(COleClientItem::OnActivate(), "OnActivate state%d", m_nItemState); }
    void OnActivateUI() override { Thr(); LOGV(COleClientItem::OnActivateUI(), "OnActivateUI state%d", m_nItemState); }
    void OnDeactivate() override { Thr(); LOGV(COleClientItem::OnDeactivate(), "OnDeactivate state%d", m_nItemState); }
    BOOL OnGetWindowContext(CFrameWnd** a, CFrameWnd** b, LPOLEINPLACEFRAMEINFO i) override { Thr(); L("item.OnGetWindowContext info%d", !!i); In in; return COleClientItem::OnGetWindowContext(a, b, i); }
    BOOL OnChangeItemPosition(const CRect& r) override { Thr(); L("item.OnChangeItemPosition %s", R(r)); In in; BOOL b = COleClientItem::OnChangeItemPosition(r); L("= %d", b); return b; }
    void OnInsertMenus(CMenu* m, LPOLEMENUGROUPWIDTHS w) override { LOGV(COleClientItem::OnInsertMenus(m, w), "OnInsertMenus"); }
    void OnSetMenu(CMenu* m, HOLEMENU h, HWND w) override { LOGV(COleClientItem::OnSetMenu(m, h, w), "OnSetMenu %d %d %d", !!m, !!h, !!w); }
    void OnRemoveMenus(CMenu* m) override { LOGV(COleClientItem::OnRemoveMenus(m), "OnRemoveMenus"); }
    BOOL OnUpdateFrameTitle() override { L("item.OnUpdateFrameTitle"); In in; BOOL b = COleClientItem::OnUpdateFrameTitle(); L("= %d", b); return b; } int thr = 0; void Thr() { if (thr == 1) AfxThrowOleException(OLE_E_STATIC); if (thr == 2) AfxThrowMemoryException(); if (thr == 3) AfxThrowUserException(); }
    BOOL OnShowControlBars(CFrameWnd* f, BOOL b) override { L("item.OnShowControlBars %d", b); In in; return COleClientItem::OnShowControlBars(f, b); }
    int rep = 1; BOOL ReportError(SCODE s) const override { L("item.ReportError %x", s); if (rep == 2) { In in; BOOL b = COleClientItem::ReportError(s); L("= %d", b); return b; } return rep; }
    BOOL FreezeLink() override { L("item.FreezeLink"); In in; return COleClientItem::FreezeLink(); }
    LPOLECLIENTSITE GetClientSite() override { L("item.GetClientSite"); return COleClientItem::GetClientSite(); }
    BOOL FinishCreate(SCODE s) override { L("item.FinishCreate %x", s); In in; BOOL b = COleClientItem::FinishCreate(s); L("= %d", b); return b; }
    void CheckGeneral(SCODE s) override { L("item.CheckGeneral %x", s); COleClientItem::CheckGeneral(s); }
    void OnDataChange(LPFORMATETC f, LPSTGMEDIUM m) override { LOGV(COleClientItem::OnDataChange(f, m), "OnDataChange"); }
    void GetItemStorage() override { LOGV(COleClientItem::GetItemStorage(), "GetItemStorage"); }
    void ReadItem(CArchive& a) override { LOGV(COleClientItem::ReadItem(a), "ReadItem"); }
    void WriteItem(CArchive& a) override { LOGV(COleClientItem::WriteItem(a), "WriteItem"); }
    void CommitItem(BOOL b) override { LOGV(COleClientItem::CommitItem(b), "CommitItem %d", b); }
    using COleClientItem::GetClientSite; using COleClientItem::OnGetClipRect; using COleClientItem::GetLinkSourceData; using COleClientItem::GetObjectDescriptorData; using COleClientItem::GetEmbeddedItemData; using COleClientItem::AddCachedData; using COleClientItem::GetPrintDeviceInfo; using COleClientItem::m_dwRef;
    void State(const char* w = "") { L("%s: obj%d view%d num%lu asp%d sc%x stg%d lb%d con%lu unav%d mon%d lock%d commit%d closing%d new%d state%d type%d pv%d frame%d doc%d srv%d", w, !!m_lpObject, !!m_lpViewObject, m_dwItemNumber, m_nDrawAspect, m_scLast, !!m_lpStorage, !!m_lpLockBytes, m_dwConnection, m_bLinkUnavail, m_bMoniker, m_bLocked, m_bNeedCommit, m_bClosing, !!m_lpNewStorage, m_nItemState, m_nItemType, !!m_pView, !!m_pInPlaceFrame, !!m_pInPlaceDoc, !!m_hWndServer); }
};
IMPLEMENT_SERIAL(Item, COleClientItem, 0)
struct View : CView { void OnDraw(CDC*) override {} ; CObject* sel = nullptr; BOOL IsSelected(const CObject* o) const override { return o == sel; } BOOL OnScrollBy(CSize s, BOOL b) override { L("view.OnScrollBy %ld %ld %d", s.cx, s.cy, b); return CView::OnScrollBy(s, b); } DECLARE_DYNCREATE(View) };
IMPLEMENT_DYNCREATE(View, CView)
struct Frame : CFrameWnd { const char* name = "frame"; BOOL NegotiateBorderSpace(UINT c, LPRECT r) override { L("%s.Negotiate %u %s", name, c, r ? c == 1 ? "out" : R(r) : "null"); return CFrameWnd::NegotiateBorderSpace(c, r); } void DelayUpdateFrameMenu(HMENU h) override { L("%s.DelayUpdateFrameMenu %d", name, !!h); CFrameWnd::DelayUpdateFrameMenu(h); } void OnUpdateFrameMenu(HMENU h) override { L("%s.OnUpdateFrameMenu %d", name, !!h); CFrameWnd::OnUpdateFrameMenu(h); } LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_MDISETMENU || m == WM_MDIREFRESHMENU) L("%s.msg %x %d %d", name, m, !!w, !!l); return CFrameWnd::WindowProc(m, w, l); } using CFrameWnd::m_bAutoMenuEnable; void NotifyFloatingWindows(DWORD f); using CFrameWnd::m_hMenuDefault; using CFrameWnd::m_hMenuAlt; using CFrameWnd::m_nIdleFlags; void SetMenuBarVisibility(DWORD d) override { L("%s.SetMenuBarVisibility %lu", name, d); CFrameWnd::SetMenuBarVisibility(d); } DWORD GetMenuBarVisibility() const override { DWORD d = CFrameWnd::GetMenuBarVisibility(); L("%s.GetMenuBarVisibility %lu", name, d); return d; } void ActivateFrame(int n) override { L("%s.ActivateFrame %d", name, n); CFrameWnd::ActivateFrame(n); } CFrameWnd* GetActiveFrame() override { L("%s.GetActiveFrame", name); return CFrameWnd::GetActiveFrame(); } BOOL OnCreateClient(LPCREATESTRUCT c, CCreateContext* x) override { return CFrameWnd::OnCreateClient(c, x); } void RecalcLayout(BOOL b) override { L("%s.RecalcLayout %d", name, b); CFrameWnd::RecalcLayout(b); } void OnUpdateFrameTitle(BOOL b) override { L("%s.OnUpdateFrameTitle %d", name, b); CFrameWnd::OnUpdateFrameTitle(b); } using CFrameWnd::m_pNotifyHook; };
template<class F> void Step(const char* n, F f) {
    printf("--%s\n", n);
    try { f(); } catch (CException* e) { TCHAR t[200]{}; if (e->IsKindOf(RUNTIME_CLASS(COleException))) L("THROW ole %x", ((COleException*)e)->m_sc); else if (e->IsKindOf(RUNTIME_CLASS(CArchiveException))) L("THROW archive %d", ((CArchiveException*)e)->m_cause); else if (e->IsKindOf(RUNTIME_CLASS(CFileException))) L("THROW file %d", ((CFileException*)e)->m_cause); else L("THROW %s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); g_depth = 0; } catch (...) { L("THROW other"); g_depth = 0; } }
template<class F> void Safe(const char* n, F f) { __try { Step(n, f); } __except (1) { printf("CRASH\n"); g_depth = 0; } }
inline UINT g_box = 0; struct App : CWinApp { int DoMessageBox(LPCTSTR t, UINT type, UINT help) override { g_box = help; L("MSGBOX type%x help%x", type, help); return IDOK; } };
inline void Start() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), SW_SHOWNORMAL); printf("ole %d\n", AfxOleInit()); OleInitialize(nullptr); if (auto* f = AfxOleGetMessageFilter()) { f->EnableNotRespondingDialog(FALSE); f->EnableBusyDialog(FALSE); } }
inline void Stop() { ::TerminateProcess(::GetCurrentProcess(), 0); }
#define MAIN App theApp; int main() { Start(); { Reg r1(kClass, L"Test Object", L"TestObj.1"), r2(kClass2, L"Other Object", L"OtherObj.1"); Factory f1(kClass), f2(kClass2); Run(); } Stop(); }
