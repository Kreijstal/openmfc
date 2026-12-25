#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdocob.h>
#include <afxcontrolbars.h>
#include <atlcomcli.h>
#include <cstdio>
#include <string>
#include <functional>
#include <vector>
#define IMPORTED __declspec(dllimport)
inline std::string Fmt(const char* f, ...) { char b[800]; va_list a; va_start(a, f); vsnprintf(b, 800, f, a); va_end(a); return b; }
inline std::string Narrow(const wchar_t* t) { std::string s; if (!t) return "(null)"; for (; *t; ++t) s += (*t < 128 && *t >= 32) ? char(*t) : '?'; return s; }
inline std::string trace;
inline std::function<const char*()> stateLog;
inline void Log(const char* f, ...) { char b[800]; va_list a; va_start(a, f); vsnprintf(b, 800, f, a); va_end(a); if (!trace.empty()) trace += " | "; if (stateLog) { trace += stateLog(); trace += " "; } trace += b; }
inline void Flush(const char* what) { printf("%s: %s\n", what, trace.c_str()); trace.clear(); }
inline std::string R(const RECT* r) { return r ? Fmt("(%ld,%ld,%ld,%ld)", r->left, r->top, r->right, r->bottom) : "null"; }
class COleFrameHook : public CCmdTarget { public:
    IMPORTED COleFrameHook(CFrameWnd*, COleClientItem*); IMPORTED virtual ~COleFrameHook();
    IMPORTED virtual void OnRecalcLayout(); IMPORTED virtual BOOL OnPreTranslateMessage(MSG*); IMPORTED virtual void OnActivate(BOOL); IMPORTED virtual BOOL OnDocActivate(BOOL); IMPORTED virtual BOOL OnContextHelp(BOOL); IMPORTED virtual void OnEnableModeless(BOOL); IMPORTED virtual BOOL OnUpdateFrameTitle(); IMPORTED virtual void OnPaletteChanged(CWnd*); IMPORTED virtual BOOL OnQueryNewPalette(); IMPORTED virtual BOOL OnInitMenuPopup(CMenu*, int, BOOL); IMPORTED virtual void OnInitMenu(CMenu*); IMPORTED virtual BOOL OnMenuSelect(UINT, UINT, HMENU);
    IMPORTED BOOL DoContextSensitiveHelp(BOOL); IMPORTED BOOL DoEnableModeless(BOOL); IMPORTED BOOL NotifyAllInPlace(BOOL, BOOL (COleFrameHook::*)(BOOL));
    AFX_MODULE_STATE*& State() { return m_pModuleState; } void* pad[40];
};
struct Srv;
inline LRESULT paletteResult = 5;
inline LRESULT CALLBACK SrvProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) { case WM_INITMENU: Log("wnd.InitMenu(%d)", w != 0); return 0; case WM_INITMENUPOPUP: Log("wnd.InitMenuPopup(%d,%x,%x)", w != 0, LOWORD(l), HIWORD(l)); return 0; case WM_MENUSELECT: Log("wnd.MenuSelect(%x,%x,%d)", LOWORD(w), HIWORD(w), l != 0); return 0; case WM_PALETTECHANGED: Log("wnd.PaletteChanged(%d)", w != 0); return 0; case WM_QUERYNEWPALETTE: Log("wnd.QueryNewPalette"); return paletteResult; case WM_COMMAND: Log("wnd.Command(%x,%x)", LOWORD(w), HIWORD(w)); return 0; case WM_SETFOCUS: Log("wnd.SetFocus"); break; case WM_KILLFOCUS: Log("wnd.KillFocus"); break; case WM_ENTERIDLE: Log("wnd.EnterIdle"); break; }
    return DefWindowProcW(h, m, w, l); }
inline HWND MakeServerWindow(HWND parent, const RECT& r) { static ATOM a = [] { WNDCLASSW c{}; c.lpfnWndProc = SrvProc; c.lpszClassName = L"SrvWnd"; c.hInstance = GetModuleHandle(0); return RegisterClassW(&c); }(); return CreateWindowW(L"SrvWnd", L"srv", WS_CHILD, r.left, r.top, r.right - r.left, r.bottom - r.top, parent, 0, GetModuleHandle(0), 0); }
// The embedded object. Everything the frame tells it is logged.
struct Srv : IOleObject, IOleInPlaceObject, IOleInPlaceActiveObject, IPersistStorage, IOleCommandTarget {
    LONG refs = 1; const char* name; CComPtr<IOleClientSite> site; CComPtr<IOleInPlaceFrame> frame; CComPtr<IOleInPlaceUIWindow> doc; RECT pos{}, clip{}; OLEINPLACEFRAMEINFO info{}; HWND wnd = 0;
    bool active = false, ui = false, commands = false; HRESULT accel = S_FALSE, help = S_OK, modeless = S_OK, activateHr = S_OK; HMENU shared = 0; HOLEMENU desc = 0; OLEMENUGROUPWIDTHS widths{}; bool logQI = false;
    std::function<void(const char*)> hook;
    bool menus = true, setDoc = true, border = false; BORDERWIDTHS bw{20, 10, 0, 0};
    Srv(const char* n) : name(n) {}
    void L(const std::string& s) { Log("%s.%s", name, s.c_str()); if (hook) hook(s.c_str()); }
    STDMETHODIMP QueryInterface(REFIID i, void** o) { *o = 0; if (i == IID_IUnknown || i == IID_IOleObject) *o = (IOleObject*)this; else if (i == IID_IOleWindow || i == IID_IOleInPlaceObject) *o = (IOleInPlaceObject*)this; else if (i == IID_IOleInPlaceActiveObject) *o = (IOleInPlaceActiveObject*)this; else if (i == IID_IPersistStorage || i == IID_IPersist) *o = (IPersistStorage*)this; else if (commands && i == IID_IOleCommandTarget) *o = (IOleCommandTarget*)this;
        if (logQI) { LPOLESTR t; StringFromIID(i, &t); t[9] = 0; L(Fmt("QI%s%s", Narrow(t).c_str(), *o ? "" : "-")); CoTaskMemFree(t); } if (!*o) return E_NOINTERFACE; ++refs; return S_OK; }
    STDMETHODIMP_(ULONG) AddRef() { return ++refs; } STDMETHODIMP_(ULONG) Release() { return --refs; }
    // IOleObject
    STDMETHODIMP SetClientSite(IOleClientSite* s) { site = s; return S_OK; } STDMETHODIMP GetClientSite(IOleClientSite** s) { return site.CopyTo(s); } STDMETHODIMP SetHostNames(LPCOLESTR, LPCOLESTR) { return S_OK; }
    STDMETHODIMP Close(DWORD) { L("Close"); if (active) { AddRef(); InPlaceDeactivate(); Release(); } return S_OK; }
    STDMETHODIMP SetMoniker(DWORD, IMoniker*) { return S_OK; } STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker**) { return E_NOTIMPL; } STDMETHODIMP InitFromData(IDataObject*, BOOL, DWORD) { return E_NOTIMPL; } STDMETHODIMP GetClipboardData(DWORD, IDataObject**) { return E_NOTIMPL; }
    STDMETHODIMP DoVerb(LONG verb, MSG*, IOleClientSite* s, LONG, HWND, LPCRECT) { site = s; if (verb == OLEIVERB_HIDE) { return S_OK; } return Activate(verb != OLEIVERB_INPLACEACTIVATE); }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB**) { return E_NOTIMPL; } STDMETHODIMP Update() { return S_OK; } STDMETHODIMP IsUpToDate() { return S_OK; } STDMETHODIMP GetUserClassID(CLSID* c) { *c = CLSID_StdFont; return S_OK; } STDMETHODIMP GetUserType(DWORD, LPOLESTR* t) { *t = (LPOLESTR)CoTaskMemAlloc(20); wcscpy_s(*t, 10, L"Srv"); return S_OK; } STDMETHODIMP SetExtent(DWORD, SIZEL*) { return S_OK; } STDMETHODIMP GetExtent(DWORD, SIZEL* z) { z->cx = z->cy = 1000; return S_OK; } STDMETHODIMP Advise(IAdviseSink*, DWORD* d) { *d = 1; return S_OK; } STDMETHODIMP Unadvise(DWORD) { return S_OK; } STDMETHODIMP EnumAdvise(IEnumSTATDATA**) { return E_NOTIMPL; } STDMETHODIMP GetMiscStatus(DWORD, DWORD* d) { *d = 0; return S_OK; } STDMETHODIMP SetColorScheme(LOGPALETTE*) { return E_NOTIMPL; }
    // IOleInPlaceObject
    STDMETHODIMP GetWindow(HWND* h) { *h = wnd; return wnd ? S_OK : E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL b) { L(Fmt("Help(%d)", b)); return help; }
    STDMETHODIMP InPlaceDeactivate() { L("InPlaceDeactivate"); if (!active) return S_OK; UIDeactivate(); active = false; if (wnd) { ::DestroyWindow(wnd); wnd = 0; } CComQIPtr<IOleInPlaceSite> ip(site); if (ip) ip->OnInPlaceDeactivate(); return S_OK; }
    STDMETHODIMP UIDeactivate() { L("UIDeactivate"); if (!ui) return S_OK; ui = false; if (doc) doc->SetActiveObject(0, 0); if (frame) { frame->SetActiveObject(0, 0); if (shared) { frame->SetMenu(0, 0, 0); frame->RemoveMenus(shared); OleDestroyMenuDescriptor(desc); DestroyMenu(shared); shared = 0; } } CComQIPtr<IOleInPlaceSite> ip(site); if (ip) ip->OnUIDeactivate(FALSE); doc.Release(); frame.Release(); return S_OK; }
    STDMETHODIMP SetObjectRects(LPCRECT p, LPCRECT c) { L("SetObjectRects" + R(p) + R(c)); return S_OK; } STDMETHODIMP ReactivateAndUndo() { return E_NOTIMPL; }
    // IOleInPlaceActiveObject
    STDMETHODIMP TranslateAccelerator(MSG* m) { L(Fmt("Accel(%x,%x)", m ? m->message : 0, m ? (int)m->wParam : 0)); return accel; }
    STDMETHODIMP OnFrameWindowActivate(BOOL b) { L(Fmt("FrameActivate(%d)", b)); return activateHr; } STDMETHODIMP OnDocWindowActivate(BOOL b) { L(Fmt("DocActivate(%d)", b)); return activateHr; }
    STDMETHODIMP ResizeBorder(LPCRECT r, IOleInPlaceUIWindow* w, BOOL f) { CComQIPtr<IOleInPlaceFrame> q(w); L(Fmt("ResizeBorder(%d,%d)", f, w != 0) + R(r)); return S_OK; }
    STDMETHODIMP EnableModeless(BOOL b) { L(Fmt("Modeless(%d)", b)); return modeless; }
    // IPersistStorage
    STDMETHODIMP GetClassID(CLSID* c) { return GetUserClassID(c); } STDMETHODIMP IsDirty() { return S_FALSE; } STDMETHODIMP InitNew(IStorage*) { return S_OK; } STDMETHODIMP Load(IStorage*) { return S_OK; } STDMETHODIMP Save(IStorage*, BOOL) { return S_OK; } STDMETHODIMP SaveCompleted(IStorage*) { return S_OK; } STDMETHODIMP HandsOffStorage() { return S_OK; }
    STDMETHODIMP QueryStatus(const GUID* g, ULONG n, OLECMD* c, OLECMDTEXT*) { L(Fmt("QueryStatus(%d,%lu)", g != 0, n)); return S_OK; } STDMETHODIMP Exec(const GUID* g, DWORD id, DWORD o, VARIANT*, VARIANT*) { L(Fmt("Exec(%d,%lu,%lu)", g != 0, id, o)); return S_OK; }
    HRESULT Activate(bool withUI) {
        CComQIPtr<IOleInPlaceSite> ip(site); if (!ip) { L("no site"); return E_FAIL; }
        if (!active) { HRESULT h = ip->CanInPlaceActivate(); if (h != S_OK) { L(Fmt("CanInPlace %08lx", h)); return E_FAIL; } ip->OnInPlaceActivate(); active = true; }
        if (!withUI) return S_OK;
        if (ui) return S_OK;
        HWND parent = 0; ip->GetWindow(&parent); if (!wnd) { RECT q{10, 10, 110, 60}; wnd = MakeServerWindow(parent, q); } ip->OnUIActivate(); ui = true;
        info.cb = sizeof info; frame.Release(); doc.Release(); HRESULT h = ip->GetWindowContext(&frame, &doc, &pos, &clip, &info); L(Fmt("context %08lx frame%d doc%d info mdi%d hwnd%d accel%d n%d", h, frame != 0, doc != 0, info.fMDIApp, info.hwndFrame != 0, info.haccel != 0, info.cAccelEntries));
        if (FAILED(h) || !frame) return E_FAIL;
        if (!wnd) wnd = MakeServerWindow(parent, pos);
        site->ShowObject(); ::ShowWindow(wnd, SW_SHOW);
        frame->SetActiveObject(this, L"Name"); if (doc && setDoc) doc->SetActiveObject(this, L"Name");
        if (menus) { shared = CreateMenu(); memset(&widths, 0, sizeof widths); h = frame->InsertMenus(shared, &widths); L(Fmt("inserted %08lx %ld,%ld,%ld,%ld,%ld,%ld", h, widths.width[0], widths.width[1], widths.width[2], widths.width[3], widths.width[4], widths.width[5]));
            int at = widths.width[0]; for (const wchar_t* t : {L"SrvEdit", L"SrvObj", L"SrvHelp"}) { HMENU p = CreatePopupMenu(); AppendMenuW(p, MF_STRING, 900 + at, t); ::InsertMenuW(shared, at, MF_BYPOSITION | MF_POPUP, (UINT_PTR)p, t); int g = !wcscmp(t, L"SrvEdit") ? 1 : !wcscmp(t, L"SrvObj") ? 3 : 5; widths.width[g] = 1; at += 1 + (g < 5 ? widths.width[g + 1] : 0); }
            desc = OleCreateMenuDescriptor(shared, &widths); h = frame->SetMenu(shared, desc, wnd); L(Fmt("setmenu %08lx", h)); }
        if (border) { h = frame->RequestBorderSpace(&bw); HRESULT k = frame->SetBorderSpace(&bw); L(Fmt("border %08lx %08lx", h, k)); } else { frame->SetBorderSpace(0); if (doc) doc->SetBorderSpace(0); }
        return S_OK;
    }
};
extern const AFX_OLECMDMAP* MapFor(const char*, const AFX_OLECMDMAP* (PASCAL*)());
inline std::function<int(UINT, int, void*, AFX_CMDHANDLERINFO*)> viewCmd;
inline int throwKind = 0; inline void Maybe() { if (throwKind == 1) AfxThrowOleException(0x80041234); if (throwKind == 2) AfxThrowMemoryException(); if (throwKind == 3) AfxThrowUserException(); }
inline CFrameWnd* mainFrame; inline CFrameWnd* docFrame; 
inline CFrameWnd* frame2; inline const char* Who(CWnd* w) { return !w ? "null" : w == mainFrame ? "main" : w == docFrame ? "doc" : w == frame2 && frame2 ? "doc2" : "other"; }
inline std::string MenuText(HMENU m) { if (!m) return "none"; std::string s; int n = GetMenuItemCount(m); for (int i = 0; i < n; ++i) { wchar_t t[64] = L""; GetMenuStringW(m, i, t, 64, MF_BYPOSITION); s += (i ? "," : "") + Narrow(t); } return s; }
#ifndef ITEMBASE
#define ITEMBASE COleClientItem
#endif
inline bool logNotify = false, pure =
#ifdef PURE_ITEM
 true;
#else
 false;
#endif

struct Item : ITEMBASE {
    void N() { Maybe(); if (logNotify) ::Log("n%d", mainFrame->m_pNotifyHook != 0); }
#ifdef DOCITEM
    BOOL& InHelp() { return m_bInHelpMenu; }
#endif
    bool verbose = true; HACCEL contextAccel = 0; int barsResult = -1;
    Item(COleDocument* d) : ITEMBASE(d) {}
    void OnGetItemPosition(CRect& r) override { r.SetRect(10, 10, 110, 60); }
    void OnChange(OLE_NOTIFICATION c, DWORD p) override { if (verbose) Log("item.OnChange(%d,%lu)", c, p); ITEMBASE::OnChange(c, p); }
    void OnInsertMenus(CMenu* m, LPOLEMENUGROUPWIDTHS w) override { Maybe(); Log("item.InsertMenus(%d)", m && m->m_hMenu != 0); if (pure) { if (w) memset(w, 0, sizeof *w); return; } ITEMBASE::OnInsertMenus(m, w); }
    void OnSetMenu(CMenu* m, HOLEMENU d, HWND h) override { N(); Log("item.SetMenu(%s,%d,%d)", m ? m->m_hMenu ? "menu" : "nullhandle" : "null", d != 0, h != 0); if (pure) return; ITEMBASE::OnSetMenu(m, d, h); }
    void OnRemoveMenus(CMenu* m) override { Maybe(); Log("item.RemoveMenus(%s)", m ? MenuText(m->m_hMenu).c_str() : "null"); if (pure) return; ITEMBASE::OnRemoveMenus(m); }
    BOOL OnUpdateFrameTitle() override { Maybe(); Log("item.Title"); return titleMode < 0 && pure ? FALSE : titleMode < 0 ? ITEMBASE::OnUpdateFrameTitle() : titleMode; } int titleMode = -1;
    BOOL OnShowControlBars(CFrameWnd* f, BOOL b) override { N(); BOOL r = barsResult >= 0 ? barsResult : pure ? FALSE : ITEMBASE::OnShowControlBars(f, b); Log("item.ShowBars(%s,%d)=%d", Who(f), b, r); return r; }
    void OnActivate() override { Log("item.OnActivate"); ITEMBASE::OnActivate(); } void OnActivateUI() override { Log("item.OnActivateUI"); ITEMBASE::OnActivateUI(); }
    void OnDeactivateUI(BOOL b) override { Log("item.OnDeactivateUI(%d)", b); ITEMBASE::OnDeactivateUI(b); Log("ui done"); } void OnDeactivate() override { Log("item.OnDeactivate"); ITEMBASE::OnDeactivate(); }
    BOOL OnGetWindowContext(CFrameWnd** a, CFrameWnd** b, LPOLEINPLACEFRAMEINFO i) override { BOOL r = ITEMBASE::OnGetWindowContext(a, b, i); if (i && contextAccel) { i->haccel = contextAccel; i->cAccelEntries = 1; } Log("item.Context(%s,%s)", a ? Who(*a) : "-", b ? Who(*b) : "-"); return r; }
    void OnGetClipRect(CRect& r) override { r.SetRect(0, 0, 200, 100); }
    BOOL OnChangeItemPosition(const CRect& r) override { Log("item.Pos" + R(r)); return ITEMBASE::OnChangeItemPosition(r); }
    void Log(const std::string& s) { ::Log("%s", s.c_str()); } template<class... A> void Log(const char* f, A... a) { ::Log(f, a...); }
};
struct Doc : COleDocument { DECLARE_DYNCREATE(Doc)
#ifdef OLEMAPS
  const AFX_OLECMDMAP* GetCommandMap() const override { return MapFor("docu", nullptr); }
  BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) override { if (id > 400 && id < 420) Log("docu.cmd(%u,%x)", id, c); return COleDocument::OnCmdMsg(id, c, e, i); }
#endif
  Doc() { m_bAutoDelete = FALSE; } BOOL SaveModified() override { return TRUE; } BOOL CanCloseFrame(CFrameWnd*) override { return TRUE; } bool logItems = false; const char* tag = "docu"; COleClientItem* GetInPlaceActiveItem(CWnd* w) override { COleClientItem* i = COleDocument::GetInPlaceActiveItem(w); if (logItems) Log("%s.InPlaceItem(%s%s)=%d", tag, Who(w), w && w->IsKindOf(RUNTIME_CLASS(CView)) ? " view" : "", i != 0); return i; } };
IMPLEMENT_DYNCREATE(Doc, COleDocument)
struct View : CView { DECLARE_DYNCREATE(View)
#ifdef OLEMAPS
  const AFX_OLECMDMAP* GetCommandMap() const override { return MapFor("view", nullptr); }
  BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) override { if (id > 400 && id < 420) { Log("view.cmd(%u,%x)", id, c); if (viewCmd) { int r = viewCmd(id, c, e, i); if (r >= 0) return r; } } return CView::OnCmdMsg(id, c, e, i); }
#endif
  void OnDraw(CDC*) override {} };
IMPLEMENT_DYNCREATE(View, CView)
inline bool logFrames = true, realDelete = false;
template<class Base> struct FrameT : Base {
#ifdef OLEMAPS
  const AFX_OLECMDMAP* GetCommandMap() const override { return MapFor(who, nullptr); }
#endif
 
    HMENU menu = 0; const char* who = "main"; CToolBar bar; CStatusBar status; bool bars = false; int negotiate = -1; bool destroyed = false;
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { if (menu) cs.hMenu = menu; return Base::PreCreateWindow(cs); }
    void OnUpdateFrameMenu(HMENU h) override { if (logFrames) Log("%s.UpdateMenu(%s)", who, h ? MenuText(h).c_str() : "null"); if constexpr (std::is_base_of_v<CMDIChildWnd, Base>) this->CFrameWnd::OnUpdateFrameMenu(h); else Base::OnUpdateFrameMenu(h); }
    void RecalcLayout(BOOL b = TRUE) override { if (logFrames) Log("%s.Recalc(%d)", who, b); Base::RecalcLayout(b); }
    BOOL NegotiateBorderSpace(UINT c, LPRECT r) override { Maybe(); std::string in = c == 1 ? "" : R(r); BOOL x = Base::NegotiateBorderSpace(c, r); if (negotiate >= 0) x = negotiate; if (logFrames) Log("%s.Border(%u,%s)=%d", who, c, c == 1 ? R(r).c_str() : in.c_str(), x); return x; }
    void OnUpdateFrameTitle(BOOL b) override { if (logFrames) Log("%s.Title(%d)", who, b); Base::OnUpdateFrameTitle(b); }
    void BeginModalState() override { Maybe(); Log("%s.BeginModal", who); Base::BeginModalState(); } void EndModalState() override { Log("%s.EndModal", who); Base::EndModalState(); }
    void ActivateFrame(int n) override { if (logFrames) Log("%s.ActivateFrame(%d)", who, n); Base::ActivateFrame(n); } void ExitHelpMode() override { Maybe(); Log("%s.ExitHelp", who); Base::ExitHelpMode(); }
    void PostNcDestroy() override { destroyed = true; if (realDelete) { Log("%s.deleted", who); Base::PostNcDestroy(); } } void DelayUpdateFrameMenu(HMENU h) override { if (logFrames) Log("%s.DelayMenu(%d)", who, h != 0); Base::DelayUpdateFrameMenu(h); }
    BOOL OnCommand(WPARAM w, LPARAM l) override { BOOL r = Base::OnCommand(w, l); Log("%s.Command(%d,%x)=%d", who, LOWORD(w), HIWORD(w), r); return r; } bool logPre = false; BOOL PreTranslateMessage(MSG* m) override { Maybe(); if (logPre) Log("%s.Pre", who); BOOL r = Base::PreTranslateMessage(m); if (logPre) Log("=%d", r); return r; } HACCEL GetDefaultAccelerator() override { HACCEL h = Base::GetDefaultAccelerator(); if (logPre) Log("%s.DefAccel(%d)", who, h != 0); return h; }
    CWnd* messageBar = 0; CWnd* GetMessageBar() override { Maybe(); if (logFrames) Log("%s.MessageBar", who); return messageBar ? messageBar : Base::GetMessageBar(); }
    BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) override { if (id > 400 && id < 420) Log("%s.cmd(%u,%x)", who, id, c); return Base::OnCmdMsg(id, c, e, i); }
    void Members() { printf("%s: m_hMenuDefault%d help%d border%s hook%d accel%d enabled%d\n", who, this->m_hMenuDefault == menu, this->m_bHelpMode, R(this->m_rectBorder).c_str(), this->m_pNotifyHook != 0, this->m_hAccelTable != 0, ::IsWindowEnabled(this->m_hWnd)); }
};
inline HMENU MakeMenu(std::vector<const wchar_t*> names, int base) { HMENU m = CreateMenu(); for (auto n : names) { HMENU p = CreatePopupMenu(); AppendMenuW(p, MF_STRING, base++, L"item"); AppendMenuW(m, MF_POPUP, (UINT_PTR)p, n); } return m; }
struct App : CWinAppEx {
#ifdef OLEMAPS
  const AFX_OLECMDMAP* GetCommandMap() const override { return MapFor("app", nullptr); }
  BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) override { if (id > 400 && id < 420) Log("app.cmd(%u,%x)", id, c); return CWinAppEx::OnCmdMsg(id, c, e, i); }
#endif
  BOOL InitInstance() override { SetRegistryKey(L"OpenMFCtest"); return TRUE; } DECLARE_MESSAGE_MAP() }; inline App app;
BEGIN_MESSAGE_MAP(App, CWinAppEx)
ON_COMMAND(ID_CONTEXT_HELP, &App::OnContextHelp)
ON_COMMAND(ID_HELP, &App::OnHelp)
END_MESSAGE_MAP()
struct Templ : CSingleDocTemplate { Templ() : CSingleDocTemplate(1, RUNTIME_CLASS(Doc), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(View)) {} };
inline bool registered = true;
struct Setup {
    Doc* doc = 0; Templ* templ = 0; View* view = 0; Item* item = 0; Srv srv{"srv"}; int kind;
    FrameT<CFrameWnd>* f0 = 0; FrameT<CMDIFrameWnd>* f1 = 0; FrameT<CFrameWndEx>* f2 = 0; FrameT<CMDIFrameWndEx>* f3 = 0; FrameT<CMDIChildWnd>* c1 = 0; FrameT<CMDIChildWndEx>* c3 = 0;
    template<class F> void Main(F*& f) { f = new F; f->menu = MakeMenu({L"File", L"Edit", L"View", L"Window", L"Help"}, 100); CCreateContext c; c.m_pCurrentDoc = kind == 0 || kind == 2 ? doc : 0; c.m_pNewViewClass = c.m_pCurrentDoc ? RUNTIME_CLASS(View) : 0; c.m_pNewDocTemplate = templ; c.m_pLastView = 0; c.m_pCurrentFrame = 0; f->Create(0, L"Main", WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CRect(0, 0, 500, 400), 0, 0, 0, &c); f->m_hMenuDefault = f->menu; mainFrame = f; }
    template<class C, class M> void Child(C*& c, M* m) { c = new C; c->who = "doc"; CCreateContext x; x.m_pCurrentDoc = doc; x.m_pNewViewClass = RUNTIME_CLASS(View); x.m_pNewDocTemplate = templ; x.m_pLastView = 0; x.m_pCurrentFrame = 0; c->Create(0, L"Child", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(5, 5, 300, 200), m, &x); docFrame = c; }
    explicit Setup(int k, bool show = true) : kind(k) {
        logFrames = false; mainFrame = docFrame = 0; doc = new Doc; templ = new Templ; templ->AddDocument(doc); templ->m_hMenuInPlace = MakeMenu({L"CFile", L"-", L"CView", L"-", L"CWindow"}, 200);
        { HMENU m = CreateMenu(); auto pop = [&](const wchar_t* n, int id) { HMENU p = CreatePopupMenu(); AppendMenuW(p, MF_STRING, id, L"x"); AppendMenuW(m, MF_POPUP, (UINT_PTR)p, n); }; pop(L"CFile", 200); AppendMenuW(m, MF_SEPARATOR, 0, 0); pop(L"CView", 201); AppendMenuW(m, MF_SEPARATOR, 0, 0); pop(L"CWindow", 202); templ->m_hMenuInPlace = m; }
        ACCEL a{FCONTROL | FVIRTKEY, 'Q', 300}; templ->m_hAccelInPlace = CreateAcceleratorTable(&a, 1);
        if (k == 0) Main(f0); if (k == 1) { Main(f1); Child(c1, f1); } if (k == 2) Main(f2); if (k == 3) { Main(f3); Child(c3, f3); }
        app.m_pMainWnd = mainFrame; if (registered) app.AddDocTemplate(templ);  if (show) { mainFrame->ShowWindow(SW_SHOW); mainFrame->UpdateWindow(); }
        POSITION p = doc->GetFirstViewPosition(); view = p ? (View*)doc->GetNextView(p) : 0; printf("setup %d view%d\n", k, view != 0); (docFrame ? docFrame : mainFrame)->SetActiveView(view);
        item = new Item(doc); item->m_lpObject = &srv; srv.AddRef(); srv.SetClientSite(&item->m_xOleClientSite); 
        Pump(); trace.clear(); logFrames = true;
    }
    static void Pump() { MSG m; for (int i = 0; i < 200 && ::PeekMessage(&m, 0, 0, 0, PM_REMOVE); ++i) { TranslateMessage(&m); DispatchMessage(&m); } }
    void State(const char* w) { printf("  [%s] state%d refs%ld frameMenu(%s) hook%d/%d border%s\n", w, item->GetItemState(), srv.refs, MenuText(::GetMenu(mainFrame->m_hWnd)).c_str(), mainFrame->m_pNotifyHook != 0, docFrame ? docFrame->m_pNotifyHook != 0 : -1, R(mainFrame->m_rectBorder).c_str()); }
};
inline void Init() { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer(); app.InitInstance(); InitCommonControls(); }
inline void Done() { TerminateProcess(GetCurrentProcess(), 0); }
