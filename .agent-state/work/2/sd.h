// Shared by the COleServerDoc probes: a logging server and a logging container.
#pragma once
#include <afxwin.h>
#include <afxole.h>
#include <afxext.h>
#include <afxdocob.h>
#include <afxpriv.h>
#include <afxcmn.h>
#include <atlbase.h>
#include <cstdio>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#ifndef protected_access
#endif
inline bool g_on = true; inline int g_mute = 0; struct Mute { Mute() { ++g_mute; } ~Mute() { --g_mute; } };
inline int g_depth = 0;
inline void L(const char* f, ...) {
    if (!g_on) return;
    va_list a; va_start(a, f);
    printf("%*s", g_depth * 2, "");
    vprintf(f, a); printf("\n"); va_end(a);
}
struct In { template<class... A> In(const char* f, A... a) { L(f, a...); ++g_depth; } ~In() { --g_depth; } };
inline std::string R(LPCRECT r) { if (!r) return "null"; char b[80]; sprintf(b, "(%ld,%ld,%ld,%ld)", r->left, r->top, r->right, r->bottom); return b; }
inline std::string RC(const RECT& r) { return R(&r); }
inline std::map<const void*, std::string> g_names;
inline const char* N(const void* p) { if (!p) return "null"; auto i = g_names.find(p); return i == g_names.end() ? "?" : i->second.c_str(); }
#define SECTION(s) printf("--- %s\n", s)
#define TRY(...) try { __VA_ARGS__; } catch (CException* x) { SCODE sc = 0; if (x->IsKindOf(RUNTIME_CLASS(COleException))) sc = ((COleException*)x)->m_sc; L("EXCEPTION %s %08lx", x->GetRuntimeClass()->m_lpszClassName, sc); x->Delete(); }
#define SH(e) do { HRESULT h_ = (e); L("%s = %08lx", #e, h_); } while (0)
#define SI(e) do { long h_ = (long)(e); L("%s = %ld", #e, h_); } while (0)
inline int Where(EXCEPTION_POINTERS* p) { if (getenv("WHERE")) { HMODULE m = GetModuleHandleW(L"openmfc.dll"); void* st[14]; int n = 0; CONTEXT c = *p->ContextRecord; while (n < 14 && c.Rip) { printf("RVA %llx\n", c.Rip - (DWORD64)m); DWORD64 b; auto* f = RtlLookupFunctionEntry(c.Rip, &b, nullptr); if (!f) break; void* h; DWORD64 e; RtlVirtualUnwind(0, b, c.Rip, f, &c, &h, &e, nullptr); ++n; } } return EXCEPTION_EXECUTE_HANDLER; }
struct Guard { template<class F> static void Run(const char* n, F f) { __try { f(); } __except (Where(GetExceptionInformation())) { printf("CRASH %s %08lx\n", n, GetExceptionCode()); } } };
#define SAFE(...) Guard::Run(#__VA_ARGS__, [&] { TRY(__VA_ARGS__) })

inline int g_answer = IDNO;
struct App; extern App app;
struct App : CWinApp {
    int DoMessageBox(LPCTSTR t, UINT type, UINT id) override { L("app.DoMessageBox type%x id%x -> %d", type, id, g_answer); if (getenv("TXT")) L("%ls", t); return g_answer; }
    void SaveAllModifiedDummy() {}
};

inline const CLSID kClsid = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x55}};
// ------------------------------------------------------------------ container
template<class... I> struct Obj : I... {
    LONG refs = 1; bool logrefs = false;
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
};
struct Sink : Obj<IAdviseSink> {
    const char* n = "sink";
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** o) override { *o = nullptr; if (id != IID_IUnknown && id != IID_IAdviseSink) return E_NOINTERFACE; *o = this; AddRef(); return S_OK; }
    void STDMETHODCALLTYPE OnDataChange(FORMATETC* f, STGMEDIUM*) override { L("%s.OnDataChange cf%d", n, f->cfFormat); }
    void STDMETHODCALLTYPE OnViewChange(DWORD a, LONG) override { L("%s.OnViewChange %lu", n, a); }
    void STDMETHODCALLTYPE OnRename(IMoniker* m) override { LPOLESTR s = nullptr; CComPtr<IBindCtx> b; CreateBindCtx(0, &b); if (m) m->GetDisplayName(b, nullptr, &s); L("%s.OnRename %ls", n, s ? s : L"(null)"); CoTaskMemFree(s); }
    void STDMETHODCALLTYPE OnSave() override { L("%s.OnSave", n); }
    void STDMETHODCALLTYPE OnClose() override { L("%s.OnClose", n); }
};
struct UIWin : Obj<IOleInPlaceFrame> {
    const char* n; HWND w = nullptr; RECT border{0, 0, 600, 400}; HRESULT getborder = S_OK, request = S_OK, setborder = S_OK, setactive = S_OK, insert = S_OK, setmenu = S_OK;
    CComPtr<IOleInPlaceActiveObject> active; bool isframe; HMENU file = nullptr, view = nullptr, win = nullptr; HOLEMENU lastole = nullptr; bool translate = false;
    UIWin(const char* x, bool f) : n(x), isframe(f) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** o) override { *o = nullptr; if (id == IID_IUnknown || id == IID_IOleWindow || id == IID_IOleInPlaceUIWindow || (isframe && id == IID_IOleInPlaceFrame)) { *o = this; AddRef(); return S_OK; } L("%s.QI other", n); return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* o) override { L("%s.GetWindow", n); *o = w; return S_OK; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL b) override { L("%s.ContextSensitiveHelp %d", n, b); return S_OK; }
    HRESULT STDMETHODCALLTYPE GetBorder(LPRECT r) override { L("%s.GetBorder", n); *r = border; return getborder; }
    HRESULT STDMETHODCALLTYPE RequestBorderSpace(LPCBORDERWIDTHS b) override { L("%s.RequestBorderSpace %s", n, R(b).c_str()); return request; }
    HRESULT STDMETHODCALLTYPE SetBorderSpace(LPCBORDERWIDTHS b) override { L("%s.SetBorderSpace %s", n, R(b).c_str()); return setborder; }
    HRESULT STDMETHODCALLTYPE SetActiveObject(IOleInPlaceActiveObject* a, LPCOLESTR s) override { L("%s.SetActiveObject %d '%ls'", n, a != nullptr, s ? s : L"(null)"); active = a; return setactive; }
    HRESULT STDMETHODCALLTYPE InsertMenus(HMENU m, LPOLEMENUGROUPWIDTHS g) override { L("%s.InsertMenus items%d widths %ld %ld %ld %ld %ld %ld", n, GetMenuItemCount(m), g->width[0], g->width[1], g->width[2], g->width[3], g->width[4], g->width[5]);
        if (FAILED(insert)) return insert; AppendMenuW(m, MF_STRING, 101, L"CFile"); AppendMenuW(m, MF_STRING, 102, L"CView"); AppendMenuW(m, MF_STRING, 103, L"CWindow"); g->width[0] = 1; g->width[2] = 1; g->width[4] = 1; return insert; }
    HRESULT STDMETHODCALLTYPE SetMenu(HMENU m, HOLEMENU h, HWND a) override { L("%s.SetMenu menu%d ole%d win%d", n, m != nullptr, h != nullptr, a != nullptr);
        if (m) for (int i = 0; i < GetMenuItemCount(m); ++i) { wchar_t t[50]; GetMenuStringW(m, i, t, 50, MF_BYPOSITION); L("  menu[%d]=%ls", i, t); } return setmenu; }
    HRESULT STDMETHODCALLTYPE RemoveMenus(HMENU m) override { L("%s.RemoveMenus items%d", n, GetMenuItemCount(m)); while (RemoveMenu(m, 0, MF_BYPOSITION)); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetStatusText(LPCOLESTR s) override { L("%s.SetStatusText %ls", n, s ? s : L"(null)"); return S_OK; }
    HRESULT STDMETHODCALLTYPE EnableModeless(BOOL b) override { L("%s.EnableModeless %d", n, b); return S_OK; }
    HRESULT STDMETHODCALLTYPE TranslateAccelerator(LPMSG, WORD w) override { L("%s.TranslateAccelerator %d", n, w); return S_FALSE; }
};
struct Site : Obj<IOleClientSite, IOleInPlaceSite, IOleDocumentSite> {
    HWND w = nullptr; UIWin frame{"FRAME", true}, doc{"DOCWIN", false}; bool givedoc = true, inplace = true, docsite = false, dragsave = false;
    HRESULT can = S_OK, activate = S_OK, ui = S_OK, context = S_OK, save = S_OK, undo = S_OK, scroll = S_OK, windowhr = S_OK, poschange = S_OK, activateme = S_OK;
    RECT pos{10, 20, 210, 120}, clip{0, 0, 500, 300}; HACCEL accel = nullptr; BOOL mdi = FALSE; IMoniker* moniker = nullptr;
    IPersistStorage* persist = nullptr; IStorage* storage = nullptr; IOleInPlaceObject* echo = nullptr;
    std::vector<int> qi;
    CComPtr<IOleDocumentView> view;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** o) override {
        *o = nullptr;
        if (id == IID_IUnknown || id == IID_IOleClientSite) *o = static_cast<IOleClientSite*>(this);
        else if (id == IID_IOleWindow || id == IID_IOleInPlaceSite) { L("site.QI IPSite"); if (inplace) *o = static_cast<IOleInPlaceSite*>(this); }
        else if (id == IID_IOleDocumentSite) { L("site.QI DocSite"); if (docsite) *o = static_cast<IOleDocumentSite*>(this); }
        else { LPOLESTR s; StringFromIID(id, &s); L("site.QI %ls", s); CoTaskMemFree(s); }
        if (!*o) return E_NOINTERFACE; AddRef(); return S_OK; }
    HRESULT STDMETHODCALLTYPE SaveObject() override { In i("site.SaveObject"); if (persist && storage) { SH(persist->Save(storage, TRUE)); SH(persist->SaveCompleted(nullptr)); } return save; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD a, DWORD b, IMoniker** o) override { L("site.GetMoniker %lu %lu", a, b); *o = moniker; if (moniker) moniker->AddRef(); return moniker ? S_OK : E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetContainer(IOleContainer** o) override { L("site.GetContainer"); *o = nullptr; return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE ShowObject() override { L("site.ShowObject"); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnShowWindow(BOOL b) override { L("site.OnShowWindow %d", b); return S_OK; }
    HRESULT STDMETHODCALLTYPE RequestNewObjectLayout() override { L("site.RequestNewObjectLayout"); return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* o) override { L("site.GetWindow"); *o = w; return windowhr; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL b) override { L("site.ContextSensitiveHelp %d", b); return S_OK; }
    HRESULT STDMETHODCALLTYPE CanInPlaceActivate() override { L("site.CanInPlaceActivate"); return can; }
    HRESULT STDMETHODCALLTYPE OnInPlaceActivate() override { L("site.OnInPlaceActivate"); return activate; }
    HRESULT STDMETHODCALLTYPE OnUIActivate() override { L("site.OnUIActivate"); return ui; }
    HRESULT STDMETHODCALLTYPE GetWindowContext(IOleInPlaceFrame** f, IOleInPlaceUIWindow** d, LPRECT p, LPRECT c, LPOLEINPLACEFRAMEINFO i) override {
        L("site.GetWindowContext cb%u", i->cb); *f = nullptr; *d = nullptr; if (FAILED(context)) return context; *f = &frame; frame.AddRef(); if (givedoc) { *d = &doc; doc.AddRef(); } *p = pos; *c = clip; i->hwndFrame = frame.w; i->fMDIApp = mdi; i->haccel = accel; i->cAccelEntries = accel ? 1 : 0; return context; }
    HRESULT STDMETHODCALLTYPE Scroll(SIZE s) override { L("site.Scroll %ld %ld", s.cx, s.cy); return scroll; }
    HRESULT STDMETHODCALLTYPE OnUIDeactivate(BOOL b) override { L("site.OnUIDeactivate %d", b); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnInPlaceDeactivate() override { L("site.OnInPlaceDeactivate"); return S_OK; }
    HRESULT STDMETHODCALLTYPE DiscardUndoState() override { L("site.DiscardUndoState"); return undo; }
    HRESULT STDMETHODCALLTYPE DeactivateAndUndo() override { L("site.DeactivateAndUndo"); return undo; }
    HRESULT STDMETHODCALLTYPE OnPosRectChange(LPCRECT r) override { In i("site.OnPosRectChange %s", R(r).c_str()); if (echo) SH(echo->SetObjectRects(r, &clip)); return poschange; }
    HRESULT STDMETHODCALLTYPE ActivateMe(IOleDocumentView* v) override { In i("site.ActivateMe %d", v != nullptr); view = v; return activateme; }
    void Refs() { L("refs site%ld frame%ld doc%ld", refs, frame.refs, doc.refs); }
};

// ------------------------------------------------------------------ server
struct Doc;
struct Item : COleServerItem {
    CSize ext{2540, 1270}; BOOL verbthrow = FALSE; BOOL autoactivate = TRUE;
    Item(COleServerDoc* d, BOOL a = FALSE) : COleServerItem(d, a) { g_names[this] = "item"; }
    ~Item() { L("~Item"); }
    BOOL OnDraw(CDC* dc, CSize& s) override { L("item.OnDraw"); s = ext; dc->Rectangle(0, 0, 10, 10); return TRUE; }
    BOOL OnGetExtent(DVASPECT a, CSize& s) override { L("item.OnGetExtent %d", a); s = ext; return a == DVASPECT_CONTENT && ext.cx; }
    BOOL OnSetExtent(DVASPECT a, const CSize& s) override { L("item.OnSetExtent %d %ld %ld", a, s.cx, s.cy); return COleServerItem::OnSetExtent(a, s); }
    void OnDoVerb(LONG v) override { In i("item.OnDoVerb %ld", v); COleServerItem::OnDoVerb(v); }
    BOOL OnSetColorScheme(const LOGPALETTE* p) override { L("item.OnSetColorScheme"); return COleServerItem::OnSetColorScheme(p); }
    void OnUpdate(COleServerItem* s, LPARAM h, CObject* o, DVASPECT a) override { In i("%s.OnUpdate %s %ld %d %d", N(this), N(s), (long)h, o != nullptr, a); COleServerItem::OnUpdate(s, h, o, a); }
    COleDataSource* OnGetClipboardData(BOOL b, LPPOINT p, LPSIZE s) override { L("item.OnGetClipboardData %d %d %d", b, p != nullptr, s != nullptr); return COleServerItem::OnGetClipboardData(b, p, s); }
    BOOL OnQueryUpdateItems() override { L("item.OnQueryUpdateItems"); return COleServerItem::OnQueryUpdateItems(); }
    void OnUpdateItems() override { L("item.OnUpdateItems"); COleServerItem::OnUpdateItems(); }
    BOOL OnInitFromData(COleDataObject* d, BOOL b) override { L("item.OnInitFromData %d %d", d != nullptr && d->m_lpDataObject, b); return COleServerItem::OnInitFromData(d, b); }
    void OnShow() override { In i("item.OnShow"); COleServerItem::OnShow(); }
    void OnOpen() override { In i("item.OnOpen"); COleServerItem::OnOpen(); }
    void OnHide() override { In i("item.OnHide"); COleServerItem::OnHide(); }
    BOOL OnSetData(FORMATETC* f, STGMEDIUM* m, BOOL b) override { L("item.OnSetData"); return COleServerItem::OnSetData(f, m, b); }
    void OnSaveEmbedding(IStorage* s) override { In i("item.OnSaveEmbedding"); COleServerItem::OnSaveEmbedding(s); }
    void OnFinalRelease() override { L("item.OnFinalRelease"); COleServerItem::OnFinalRelease(); }
    using COleServerItem::GetDataSource;
};
struct IPFrame : COleIPFrameWnd {
    DECLARE_DYNCREATE(IPFrame)
    CToolBar bar; bool wantbar = false; bool bars2 = false;
    static inline bool s_bar = false; static inline bool s_docbar = false; static inline bool s_failbars = false; static inline bool s_failmenu = false;
    IPFrame() { g_names[this] = "ipframe"; L("IPFrame()"); }
    ~IPFrame() { L("~IPFrame"); }
    BOOL OnCreateControlBars(CWnd* a, CWnd* b) override { if (0) In("ip.OnCreateControlBars(CWnd) %s %s", a ? a->GetRuntimeClass()->m_lpszClassName : "null", b ? b->GetRuntimeClass()->m_lpszClassName : "null"); return COleIPFrameWnd::OnCreateControlBars(a, b); }
    BOOL OnCreateControlBars(CFrameWnd* a, CFrameWnd* b) override { In i("ip.OnCreateControlBars(CFrameWnd) %d %d", a != nullptr, b != nullptr);
        L("frame hwnd%d parent%d temp%d", ::IsWindow(a->m_hWnd), a->GetParent() != nullptr, 0);
        if (s_bar) { SI(bar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP)); static const UINT ids[] = {0xE101}; CBitmap b1; TBBUTTON tb{0, 200, TBSTATE_ENABLED, 0}; bar.GetToolBarCtrl().AddButtons(1, &tb); bar.SetSizes(CSize(24, 22), CSize(16, 15)); bar.SetBarStyle(CBRS_TOP); bar.SetParent(s_docbar && b ? b : a); bar.SetOwner(this); if (getenv("ADD")) { (s_docbar && b ? b : a)->AddControlBar(&bar); } }
        return !s_failbars && COleIPFrameWnd::OnCreateControlBars(a, b); }
    void RepositionFrame(LPCRECT p, LPCRECT c) override { In i("ip.RepositionFrame %s %s", R(p).c_str(), R(c).c_str()); COleIPFrameWnd::RepositionFrame(p, c); }
    void RecalcLayout(BOOL b) override {  COleIPFrameWnd::RecalcLayout(b); }
    BOOL BuildSharedMenu() override { In i("ip.BuildSharedMenu"); if (s_failmenu) return FALSE; BOOL r = COleIPFrameWnd::BuildSharedMenu(); L("shared%d ole%d w %ld %ld %ld %ld %ld %ld", m_hSharedMenu != nullptr, m_hOleMenu != nullptr, m_menuWidths.width[0], m_menuWidths.width[1], m_menuWidths.width[2], m_menuWidths.width[3], m_menuWidths.width[4], m_menuWidths.width[5]); return r; }
    void DestroySharedMenu() override { In i("ip.DestroySharedMenu"); Mute q; COleIPFrameWnd::DestroySharedMenu(); }
    static inline HMENU s_menu = nullptr; HMENU GetInPlaceMenu() override { HMENU m = COleIPFrameWnd::GetInPlaceMenu(); if (!m) m = IsMenu(s_menu) ? s_menu : nullptr; if (!g_mute) L("ip.GetInPlaceMenu %d", m != nullptr); return m; }
    void OnRequestPositionChange(LPCRECT r) override { In i("ip.OnRequestPositionChange %s", R(r).c_str()); COleIPFrameWnd::OnRequestPositionChange(r); }
    BOOL LoadFrame(UINT id, DWORD s, CWnd* p, CCreateContext* c) override { In i("ip.LoadFrame %u %lx parent%d ctx%d", id, s, p != nullptr, c != nullptr); if (c) L("ctx doc%s view%d tmpl%d lastview%d frame%d", N(c->m_pCurrentDoc), c->m_pNewViewClass != nullptr, c->m_pNewDocTemplate != nullptr, c->m_pLastView != nullptr, c->m_pCurrentFrame != nullptr); return COleIPFrameWnd::LoadFrame(id, s, p, c); }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { BOOL r = COleIPFrameWnd::PreCreateWindow(cs); L("ip.PreCreate style%lx ex%lx (%d,%d,%d,%d)", cs.style, cs.dwExStyle, cs.x, cs.y, cs.cx, cs.cy); return r; }
    void ActivateFrame(int n) override { In i("ip.ActivateFrame %d", n); COleIPFrameWnd::ActivateFrame(n); }
    void PostNcDestroy() override { In i("ip.PostNcDestroy"); COleIPFrameWnd::PostNcDestroy(); }
    BOOL DestroyWindow() override { In i("ip.DestroyWindow"); return COleIPFrameWnd::DestroyWindow(); }
    void Dump() { if (!g_on) return; L("ipframe ui%d frame%d docframe%d main%s doc%s shared%d ole%d pos%s clip%s inside%d info cb%u mdi%d hwnd%d acc%d/%u vis%d", m_bUIActive, m_lpFrame != nullptr, m_lpDocFrame != nullptr, m_pMainFrame ? "Y" : "null", m_pDocFrame ? "Y" : "null", m_hSharedMenu != nullptr, m_hOleMenu != nullptr, RC(m_rectPos).c_str(), RC(m_rectClip).c_str(), m_bInsideRecalc, m_frameInfo.cb, m_frameInfo.fMDIApp, m_frameInfo.hwndFrame != nullptr, m_frameInfo.haccel != nullptr, m_frameInfo.cAccelEntries, ::IsWindowVisible(m_hWnd)); }
};
struct View : CView {
    DECLARE_DYNCREATE(View)
    View() { g_names[this] = "view"; L("View()"); }
    
    void OnDraw(CDC*) override {}
    void OnActivateView(BOOL b, CView* a, CView* d) override { if (g_mute) { CView::OnActivateView(b, a, d); return; } In i("view.OnActivateView %d %s %s", b, N(a), N(d)); CView::OnActivateView(b, a, d); }
    void OnActivateFrame(UINT n, CFrameWnd* f) override {  CView::OnActivateFrame(n, f); }
    void OnInitialUpdate() override { In i("view.OnInitialUpdate"); CView::OnInitialUpdate(); }
    void OnUpdate(CView* s, LPARAM h, CObject* o) override {}
    BOOL PreCreateWindow(CREATESTRUCT& cs) override { return CView::PreCreateWindow(cs); }
    BOOL DestroyWindow() override { L("view.DestroyWindow"); return CView::DestroyWindow(); }
};
struct Main : CFrameWnd {
    DECLARE_DYNCREATE(Main)
    Main() { g_names[this] = "main"; L("Main()"); }
    ~Main() { L("~Main"); }
    void ActivateFrame(int n) override { In i("main.ActivateFrame %d", n); Mute q; CFrameWnd::ActivateFrame(n); }
    void RecalcLayout(BOOL b) override { L("main.RecalcLayout %d", b); CFrameWnd::RecalcLayout(b); }
    void OnUpdateFrameMenu(HMENU h) override { L("main.OnUpdateFrameMenu %d", h != nullptr); CFrameWnd::OnUpdateFrameMenu(h); }
    BOOL DestroyWindow() override { In i("main.DestroyWindow"); Mute q; return CFrameWnd::DestroyWindow(); }
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override { if (m == WM_SHOWWINDOW) L("main WM_SHOWWINDOW %d", (int)w); return CFrameWnd::WindowProc(m, w, l); }
};
struct Doc : COleServerDoc {
    DECLARE_DYNCREATE(Doc)
    Item* item = nullptr; bool noitem = false; bool rawclose = true; int throwsave = 0; bool nosave = false; BOOL bars = TRUE;
    static inline Doc* last = nullptr; static inline bool preclose = true;
    Doc() { g_names[this] = "doc"; last = this; L("Doc()"); }
    ~Doc() { L("~Doc"); if (last == this) last = nullptr; }
    COleServerItem* OnGetEmbeddedItem() override { L("doc.OnGetEmbeddedItem"); if (noitem) return nullptr; if (!item) item = new Item(this); return item; }
    BOOL OnUpdateDocument() override { In i("doc.OnUpdateDocument"); BOOL r = COleServerDoc::OnUpdateDocument(); L("-> %d", r); return r; }
    void OnClose(OLECLOSE o) override { In i("doc.OnClose %d", o); COleServerDoc::OnClose(o); }
    void OnSetHostNames(LPCTSTR a, LPCTSTR b) override { In i("doc.OnSetHostNames %ls %ls", a ? a : L"(null)", b ? b : L"(null)"); COleServerDoc::OnSetHostNames(a, b); }
    HRESULT OnExecOleCmd(const GUID* g, DWORD id, DWORD o, VARIANTARG* a, VARIANTARG* b) override { In i("doc.OnExecOleCmd %d %lu %lu", g != nullptr, id, o); HRESULT h = COleServerDoc::OnExecOleCmd(g, id, o, a, b); L("-> %08lx", h); return h; }
    CDocObjectServer* GetDocObjectServer(LPOLEDOCUMENTSITE s) override { L("doc.GetDocObjectServer %d", s != nullptr); return wantdocobj ? new CDocObjectServer(this, s) : COleServerDoc::GetDocObjectServer(s); }
    bool wantdocobj = false;
    void OnShowDocument(BOOL b) override { In i("doc.OnShowDocument %d", b); COleServerDoc::OnShowDocument(b); }
    void OnDeactivate() override { In i("doc.OnDeactivate"); COleServerDoc::OnDeactivate(); }
    void OnDeactivateUI(BOOL b) override { In i("doc.OnDeactivateUI %d", b); COleServerDoc::OnDeactivateUI(b); }
    void OnDocWindowActivate(BOOL b) override { In i("doc.OnDocWindowActivate %d", b); COleServerDoc::OnDocWindowActivate(b); }
    void OnShowControlBars(CFrameWnd* f, BOOL b) override { In i("doc.OnShowControlBars %s %d ui%d", m_pInPlaceFrame ? (f == m_pInPlaceFrame->GetMainFrame() ? "main" : f == m_pInPlaceFrame->GetDocFrame() ? "docframe" : "?") : "?", b, m_pInPlaceFrame ? m_pInPlaceFrame->m_bUIActive : -1); if (bars) COleServerDoc::OnShowControlBars(f, b); }
    void OnSetItemRects(LPCRECT p, LPCRECT c) override { In i("doc.OnSetItemRects %s %s", R(p).c_str(), R(c).c_str()); COleServerDoc::OnSetItemRects(p, c); }
    BOOL OnReactivateAndUndo() override { In i("doc.OnReactivateAndUndo"); return COleServerDoc::OnReactivateAndUndo(); }
    void OnFrameWindowActivate(BOOL b) override { In i("doc.OnFrameWindowActivate %d act%d", b, AfxGetThread()->m_pActiveWnd != nullptr); COleServerDoc::OnFrameWindowActivate(b); }
    COleIPFrameWnd* CreateInPlaceFrame(CWnd* p) override { In i("doc.CreateInPlaceFrame parent%d", p != nullptr); auto* f = COleServerDoc::CreateInPlaceFrame(p); L("-> %d orig parent%d style%lx ex%lx", f != nullptr, m_pOrigParent != nullptr, m_dwOrigStyle, m_dwOrigStyleEx); return f; }
    void DestroyInPlaceFrame(COleIPFrameWnd* f) override { In i("doc.DestroyInPlaceFrame member%d", m_pInPlaceFrame == f); COleServerDoc::DestroyInPlaceFrame(f); L("after: member%d orig%d", m_pInPlaceFrame != nullptr, m_pOrigParent != nullptr); }
    void OnResizeBorder(LPCRECT r, LPOLEINPLACEUIWINDOW w, BOOL b) override { In i("doc.OnResizeBorder %s win%d %d ui%d act%d", R(r).c_str(), w != nullptr, b, m_pInPlaceFrame ? m_pInPlaceFrame->m_bUIActive : -1, m_pInPlaceFrame && AfxGetThread()->m_pActiveWnd == m_pInPlaceFrame); COleServerDoc::OnResizeBorder(r, w, b); }
    BOOL OnSaveDocument(LPCTSTR p) override { In i("doc.OnSaveDocument %ls stg%d same%d remember%d", p ? p : L"(null)", m_lpRootStg != nullptr, m_bSameAsLoad, m_bRemember); Mute q; BOOL r = COleServerDoc::OnSaveDocument(p); L("-> %d", r); return r; }
    BOOL OnNewDocument() override { In i("doc.OnNewDocument"); BOOL r = COleServerDoc::OnNewDocument(); L("-> %d", r); return r; }
    BOOL OnOpenDocument(LPCTSTR p) override { In i("doc.OnOpenDocument %ls stg%d", p ? p : L"(null)", m_lpRootStg != nullptr); BOOL r = COleServerDoc::OnOpenDocument(p); L("-> %d", r); return r; }
    void OnCloseDocument() override { In i("doc.OnCloseDocument ipframe%d auto%d", m_pInPlaceFrame != nullptr, m_bAutoDelete); COleServerDoc::OnCloseDocument(); }
    void DeleteContents() override { In i("doc.DeleteContents"); COleServerDoc::DeleteContents(); }
    LPMONIKER GetMoniker(OLEGETMONIKER a) override { In i("doc.GetMoniker %d", a); return COleServerDoc::GetMoniker(a); }
    COleServerItem* OnGetLinkedItem(LPCTSTR n) override { In i("doc.OnGetLinkedItem %ls", n ? n : L"(null)"); return COleServerDoc::OnGetLinkedItem(n); }
    BOOL CanCloseFrame(CFrameWnd* f) override { In i("doc.CanCloseFrame %s", N(f)); BOOL r = COleServerDoc::CanCloseFrame(f); L("-> %d", r); return r; }
    void PreCloseFrame(CFrameWnd* f) override { In i("doc.PreCloseFrame %s", N(f)); COleServerDoc::PreCloseFrame(f); }
    BOOL SaveModified() override { In i("doc.SaveModified"); BOOL r = COleServerDoc::SaveModified(); L("-> %d", r); return r; }
    BOOL DoFileSave() override { In i("doc.DoFileSave"); return COleServerDoc::DoFileSave(); }
    BOOL DoSave(LPCTSTR p, BOOL b) override { In i("doc.DoSave %ls %d", p ? p : L"(null)", b); if (nosave) return TRUE; return COleServerDoc::DoSave(p, b); }
    BOOL GetFileTypeString(CString& s) override { BOOL r = COleServerDoc::GetFileTypeString(s); L("doc.GetFileTypeString '%ls' -> %d", s.GetString(), r); return r; }
    void OnNewEmbedding(LPSTORAGE s) override { In i("doc.OnNewEmbedding %d", s != nullptr); COleServerDoc::OnNewEmbedding(s); }
    void OnOpenEmbedding(LPSTORAGE s) override { In i("doc.OnOpenEmbedding %d", s != nullptr); COleServerDoc::OnOpenEmbedding(s); }
    void OnSaveEmbedding(LPSTORAGE s) override { In i("doc.OnSaveEmbedding %d", s != nullptr); COleServerDoc::OnSaveEmbedding(s); }
    void SaveToStorage(CObject* o) override { In i("doc.SaveToStorage %s", N(o)); if (throwsave == 1) AfxThrowOleException(E_ABORT); if (throwsave == 2) AfxThrowMemoryException();
        // COleDocument's own writer is not under test here
        WriteClassStg(m_lpRootStg, kClsid); COleStreamFile f; if (!f.CreateStream(m_lpRootStg, L"Contents", CFile::modeReadWrite | CFile::shareExclusive | CFile::modeCreate)) AfxThrowOleException(E_FAIL); CArchive ar(&f, CArchive::store | CArchive::bNoFlushOnDelete); ar.m_pDocument = this; ar.m_bForceFlat = FALSE; if (o) o->Serialize(ar); else Serialize(ar); ar.Close(); f.Close(); }
    void LoadFromStorage() override { In i("doc.LoadFromStorage"); if (throwsave == 1) AfxThrowOleException(E_ABORT); if (throwsave == 2) AfxThrowMemoryException();
        COleStreamFile f; if (!f.OpenStream(m_lpRootStg, L"Contents", CFile::modeRead | CFile::shareExclusive)) AfxThrowOleException(E_FAIL); CArchive ar(&f, CArchive::load); ar.m_pDocument = this; ar.m_bForceFlat = FALSE; if (f.GetLength()) Serialize(ar); ar.Close(); f.Close(); }
    void Serialize(CArchive& ar) override { L("doc.Serialize store%d", ar.IsStoring()); if (ar.IsStoring()) ar << value; else ar >> value; }
    void SetModifiedFlag(BOOL b) override { if (!g_mute) L("doc.SetModifiedFlag %d", b); COleServerDoc::SetModifiedFlag(b); }
    BOOL IsModified() override { BOOL b = COleServerDoc::IsModified(); if (!g_mute) L("doc.IsModified %d", b); return b; }
    void UpdateFrameCounts() override {  COleServerDoc::UpdateFrameCounts(); }
    void SetTitle(LPCTSTR s) override { L("doc.SetTitle '%ls'", s ? s : L"(null)"); COleServerDoc::SetTitle(s); }
    void SetPathName(LPCTSTR s, BOOL b) override { L("doc.SetPathName '%ls' %d", s ? s : L"(null)", b); COleServerDoc::SetPathName(s, b); }
    void OnShowViews(BOOL b) override { In i("doc.OnShowViews %d", b); COleServerDoc::OnShowViews(b); }
    BOOL RegisterIfServerAttached(LPCTSTR p, BOOL b) override { In i("doc.RegisterIfServerAttached %ls %d", p, b); return COleServerDoc::RegisterIfServerAttached(p, b); }
    void ReportSaveLoadException(LPCTSTR p, CException* e, BOOL b, UINT id) override { In i("doc.ReportSaveLoadException %s %d %x", e->GetRuntimeClass()->m_lpszClassName, b, id); COleServerDoc::ReportSaveLoadException(p, e, b, id); }
    void OnIdle() override { L("doc.OnIdle"); COleServerDoc::OnIdle(); }
    void OnFinalRelease() override { In i("doc.OnFinalRelease"); COleServerDoc::OnFinalRelease(); }
    void OnChangedViewList() override {  COleServerDoc::OnChangedViewList(); }
    int value = 0; void m_bEmb() { CDocument::m_bEmbedded = TRUE; }
    using COleServerDoc::m_pInPlaceFrame; using COleServerDoc::m_lpClientSite; using COleServerDoc::m_strHostObj; using COleServerDoc::m_bCntrVisible; using COleServerDoc::m_bClosing; using COleServerDoc::m_pEmbeddedItem; using COleServerDoc::m_pOrigParent; using COleServerDoc::m_dwOrigStyle; using COleServerDoc::m_dwOrigStyleEx; using COleServerDoc::m_pDocObjectServer; using COleServerDoc::ConnectView; using COleServerDoc::NotifyAllItems; using COleServerDoc::SaveModifiedPrompt; using COleServerDoc::OnFileUpdate; using COleServerDoc::OnFileSaveCopyAs; using COleServerDoc::OnUpdateFileUpdate; using COleServerDoc::OnUpdateFileExit; using COleServerDoc::UpdateUsingHostObj; using COleDocument::m_lpRootStg; using COleLinkingDoc::m_dwRegister; using COleLinkingDoc::m_lpMonikerROT; using COleLinkingDoc::m_strMoniker; using COleLinkingDoc::m_bVisibleLock; using COleLinkingDoc::m_bDeferErrors; using COleDocument::m_bRemember; using COleDocument::m_bSameAsLoad; using CDocument::m_strPathName; using CDocument::m_bModified; using CDocument::m_strTitle; using CDocument::m_pDocTemplate; using COleServerDoc::GetDefaultMenu; using COleServerDoc::GetDefaultAccelerator;
    void State(const char* tag) { L("%s: act%d ref%ld embedded%d site%d host'%ls' cntrvis%d closing%d item%d frame%d orig%d docobj%d mod%d stg%d compound%d same%d remember%d title'%ls' path'%ls' userctrl%d ", tag, m_pInPlaceFrame ? AfxGetThread()->m_pActiveWnd == m_pInPlaceFrame : AfxGetThread()->m_pActiveWnd != nullptr, m_dwRef, CDocument::m_bEmbedded, m_lpClientSite != nullptr, host ? L"" : (LPCWSTR)m_strHostObj, m_bCntrVisible, m_bClosing, m_pEmbeddedItem != nullptr, m_pInPlaceFrame != nullptr, m_pOrigParent != nullptr, m_pDocObjectServer != nullptr, m_bModified, m_lpRootStg != nullptr, m_bCompoundFile, m_bSameAsLoad, m_bRemember, m_strTitle.GetString(), m_strPathName.GetString(), AfxOleGetUserCtrl()); }
    static inline bool host = false;   // skip the host object string
    IPFrame* Frame() { return (IPFrame*)m_pInPlaceFrame; }
};
IMPLEMENT_DYNCREATE(IPFrame, COleIPFrameWnd)
IMPLEMENT_DYNCREATE(View, CView)
IMPLEMENT_DYNCREATE(Main, CFrameWnd)
IMPLEMENT_DYNCREATE(Doc, COleServerDoc)
struct Tmpl : CSingleDocTemplate {
    CString str = L"Win\nDocName\nNewName\nFilter (*.xyz)\n.xyz\nRegId\nRegName";
    Tmpl() : CSingleDocTemplate(0, RUNTIME_CLASS(Doc), RUNTIME_CLASS(Main), RUNTIME_CLASS(View)) {
        m_pOleFrameClass = RUNTIME_CLASS(IPFrame); m_pOleViewClass = RUNTIME_CLASS(View); m_nIDServerResource = 0;
        m_nIDEmbeddingResource = 0; }
    using CDocTemplate::m_pOleFrameClass; using CDocTemplate::m_pOleViewClass;
    void LoadTemplate() override {}
    BOOL GetDocString(CString& s, enum DocStringIndex i) const override { return AfxExtractSubString(s, str, (int)i); }
    CFrameWnd* CreateNewFrame(CDocument* d, CFrameWnd* o) override { In i("tmpl.CreateNewFrame"); auto* f = new Main; f->Create(nullptr, L"main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200)); CCreateContext c{}; c.m_pCurrentDoc = d; c.m_pNewViewClass = RUNTIME_CLASS(View); f->CreateView(&c, AFX_IDW_PANE_FIRST); return f; }
    void Menus() { auto mk = [](LPCWSTR a, LPCWSTR b) { HMENU m = CreateMenu(); AppendMenuW(m, MF_STRING, 201, a); AppendMenuW(m, MF_SEPARATOR, 0, nullptr); AppendMenuW(m, MF_STRING, 202, b); AppendMenuW(m, MF_SEPARATOR, 0, nullptr); AppendMenuW(m, MF_STRING, 203, L"SHelp"); return m; };
        m_hMenuInPlaceServer = mk(L"SEdit", L"SObject"); m_hMenuEmbedding = CreateMenu(); AppendMenuW(m_hMenuEmbedding, MF_STRING, 201, L"Emb"); ACCEL a{FVIRTKEY, VK_F5, 201}; m_hAccelInPlaceServer = CreateAcceleratorTable(&a, 1); IPFrame::s_menu = m_hMenuInPlaceServer; }
};
inline HWND Host(int x = 0, int y = 0, int w = 640, int h = 480, HWND p = nullptr) { return CreateWindowW(L"STATIC", L"", (p ? WS_CHILD : WS_POPUP) | WS_VISIBLE | WS_CLIPCHILDREN, x, y, w, h, p, nullptr, nullptr, nullptr); }
struct Fixture {
    Tmpl* t; Site site; CComPtr<ILockBytes> bytes; CComPtr<IStorage> stg; HWND host, docw;
    COleObjectFactory* fac = nullptr;
    Fixture() { t = new Tmpl; t->Menus(); host = Host(); docw = Host(20, 40, 500, 300, host); site.frame.w = host; site.doc.w = docw; site.w = docw;
        CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes); StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &stg); WriteClassStg(stg, kClsid); }
    Doc* Make(bool factory = true) { Doc* d = (Doc*)t->OpenDocumentFile(nullptr, FALSE); if (factory) { if (!fac) fac = new COleObjectFactory(kClsid, RUNTIME_CLASS(Doc), FALSE, L"Probe.Doc"); bool on = g_on; g_on = false; d->Register(fac, nullptr); g_on = on; } return d; }
};
inline void Pump(int n = 50) { MSG m; while (n-- && PeekMessage(&m, nullptr, 0, 0, PM_REMOVE)) { if (!AfxPreTranslateMessage(&m)) { TranslateMessage(&m); DispatchMessage(&m); } } }
#define MAIN(...) App app; int main() { setvbuf(stdout, nullptr, _IONBF, 0); if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit()) return 2; app.m_pszAppName = _tcsdup(L"ProbeApp"); try { __VA_ARGS__ } catch (CException* e) { printf("UNCAUGHT %s\n", e->GetRuntimeClass()->m_lpszClassName); } puts("done"); ::TerminateProcess(::GetCurrentProcess(), 0); }
