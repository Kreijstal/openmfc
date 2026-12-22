// SDK-level tests of COleControl and COleServerDoc against private container
// objects. Every callback appends to a trace that is compared step by step.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxctl.h>
#include <atlcom.h>
#include <cstdarg>
#include <cstdio>

// Named because the dispatch and message map macros need external linkage.
namespace control_state {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

CStringA trace;
void Log(const char* format, ...) {
    va_list args;
    va_start(args, format);
    CStringA text;
    text.FormatV(format, args);
    va_end(args);
    if (!trace.IsEmpty()) trace += "; ";
    trace += text;
}
void CheckTrace(int line, const char* expected) {
    if (trace != expected) {
        ++failures;
        std::printf("FAIL line %d\n  expected %s\n  actual   %s\n", line, expected, trace.GetString());
    }
    trace.Empty();
}
#define TRACED(expected) CheckTrace(__LINE__, expected)

CStringA Text(LPCRECT r) {
    CStringA text("none");
    if (r) text.Format("%ld,%ld,%ld,%ld", r->left, r->top, r->right, r->bottom);
    return text;
}
#define TEXT_OF(r) Text(r).GetString()

template <class... Interfaces> struct Object : Interfaces... {
    LONG refs = 1;
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
};

struct Sink final : Object<IDispatch> {
    bool clearKey = false, cancel = false;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override {
        *out = static_cast<IDispatch*>(this);
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) override { *count = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* p, VARIANT*, EXCEPINFO*,
                                     UINT*) override {
        CHECK(flags == DISPATCH_METHOD && !p->cNamedArgs);
        CStringA text;
        text.Format("event%ld(", id);
        for (UINT i = p->cArgs; i-- > 0;) {
            VARIANT& v = p->rgvarg[i];
            CStringA item;
            switch (v.vt) {
            case VT_I2: item.Format("%d", v.iVal); break;
            case VT_I4: item.Format("%ld", v.lVal); break;
            case VT_ERROR: item.Format("%lx", v.scode); break;
            case VT_I2 | VT_BYREF: item.Format("&%d", *v.piVal); if (clearKey) *v.piVal = 0; break;
            case VT_BSTR: if (id != DISPID_ERROREVENT) item = v.bstrVal; else item = "s"; break;
            case VT_BSTR | VT_BYREF:
                item = CStringA("&") + CStringA(*v.pbstrVal);
                SysReAllocString(v.pbstrVal, L"revised");
                break;
            case VT_BOOL | VT_BYREF: item.Format("&%d", *v.pboolVal); if (cancel) *v.pboolVal = VARIANT_TRUE; break;
            default: item.Format("?%x", v.vt);
            }
            text += item;
            if (i) text += ",";
        }
        Log("%s)", text.GetString());
        return S_OK;
    }
};

struct Advise final : Object<IAdviseSink> {
    const char* name = "advise";
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IAdviseSink) return E_NOINTERFACE;
        *out = this;
        AddRef();
        return S_OK;
    }
    void STDMETHODCALLTYPE OnDataChange(FORMATETC*, STGMEDIUM*) override { Log("%s.data", name); }
    void STDMETHODCALLTYPE OnViewChange(DWORD, LONG) override {}
    void STDMETHODCALLTYPE OnRename(IMoniker* m) override { Log("%s.rename%d", name, m != nullptr); }
    void STDMETHODCALLTYPE OnSave() override { Log("%s.save", name); }
    void STDMETHODCALLTYPE OnClose() override { Log("%s.close", name); }
};

struct Frame final : Object<IOleInPlaceFrame> {
    const char* name;
    HWND window = nullptr;
    CComPtr<IOleInPlaceActiveObject> active;
    explicit Frame(const char* n) : name(n) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override { *out = nullptr; return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* out) override { *out = window; return S_OK; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetBorder(LPRECT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE RequestBorderSpace(LPCBORDERWIDTHS) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetBorderSpace(LPCBORDERWIDTHS b) override { Log("%s.border%d", name, b != nullptr); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetActiveObject(IOleInPlaceActiveObject* object, LPCOLESTR) override {
        Log("%s.active%d", name, object != nullptr);
        active = object;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE InsertMenus(HMENU, LPOLEMENUGROUPWIDTHS) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetMenu(HMENU, HOLEMENU, HWND) override { Log("%s.menu", name); return S_OK; }
    HRESULT STDMETHODCALLTYPE RemoveMenus(HMENU) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetStatusText(LPCOLESTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE EnableModeless(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE TranslateAccelerator(LPMSG, WORD) override { return S_FALSE; }
};

struct Site final : Object<IOleClientSite, IOleInPlaceSiteWindowless> {
    enum Level { None, Basic, Extended, Windowless } level = Windowless;
    HWND window = nullptr;
    HDC dc = nullptr;
    Frame frame{"frame"}, document{"doc"};
    HRESULT windowless = S_OK, allowed = S_OK, request = S_OK, ui = S_OK, undo = S_OK;
    CComPtr<IMoniker> moniker;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IOleClientSite) *out = static_cast<IOleClientSite*>(this);
        const Level needed = id == IID_IOleInPlaceSite ? Basic : id == IID_IOleInPlaceSiteEx ? Extended
                             : id == IID_IOleInPlaceSiteWindowless ? Windowless : None;
        if (needed) {
            Log("query%d", needed);
            if (level >= needed) *out = static_cast<IOleInPlaceSiteWindowless*>(this);
        }
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SaveObject() override { Log("save"); return S_OK; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD assign, DWORD which, IMoniker** out) override {
        Log("moniker%lu,%lu", assign, which);
        return moniker.CopyTo(out);
    }
    HRESULT STDMETHODCALLTYPE GetContainer(IOleContainer** out) override { *out = nullptr; return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE ShowObject() override { Log("show"); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnShowWindow(BOOL show) override { Log("window%d", show); return S_OK; }
    HRESULT STDMETHODCALLTYPE RequestNewObjectLayout() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* out) override { *out = window; return S_OK; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE CanInPlaceActivate() override { Log("can"); return allowed; }
    HRESULT STDMETHODCALLTYPE OnInPlaceActivate() override { Log("inplace"); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnUIActivate() override { Log("ui"); return ui; }
    HRESULT STDMETHODCALLTYPE GetWindowContext(IOleInPlaceFrame** f, IOleInPlaceUIWindow** d, LPRECT position,
                                               LPRECT clip, LPOLEINPLACEFRAMEINFO info) override {
        CHECK(info && info->cb == sizeof(*info));
        frame.AddRef();
        document.AddRef();
        *f = &frame;
        *d = &document;
        *position = {10, 12, 110, 72};
        *clip = {5, 6, 105, 66};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Scroll(SIZE) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnUIDeactivate(BOOL undoable) override { Log("noui%d", undoable); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnInPlaceDeactivate() override { Log("noinplace"); return S_OK; }
    HRESULT STDMETHODCALLTYPE DiscardUndoState() override { Log("discard"); return undo; }
    HRESULT STDMETHODCALLTYPE DeactivateAndUndo() override { Log("undo"); return undo; }
    HRESULT STDMETHODCALLTYPE OnPosRectChange(LPCRECT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnInPlaceActivateEx(BOOL* noRedraw, DWORD flags) override {
        Log("inplaceex%lu", flags);
        *noRedraw = TRUE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnInPlaceDeactivateEx(BOOL) override { Log("noinplaceex"); return S_OK; }
    HRESULT STDMETHODCALLTYPE RequestUIActivate() override { Log("request"); return request; }
    HRESULT STDMETHODCALLTYPE CanWindowlessActivate() override { Log("canwindowless"); return windowless; }
    HRESULT STDMETHODCALLTYPE GetCapture() override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE SetCapture(BOOL set) override { Log("capture%d", set); return S_OK; }
    HRESULT STDMETHODCALLTYPE GetFocus() override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE SetFocus(BOOL set) override { Log("focus%d", set); return S_OK; }
    HRESULT STDMETHODCALLTYPE GetDC(LPCRECT area, DWORD flags, HDC* out) override {
        Log("getdc %s %lu", TEXT_OF(area), flags);
        *out = dc;
        return dc ? S_OK : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE ReleaseDC(HDC released) override {
        CHECK(released == dc);
        Log("releasedc");
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE InvalidateRect(LPCRECT, BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE InvalidateRgn(HRGN, BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ScrollRect(INT, INT, LPCRECT, LPCRECT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE AdjustRect(LPRECT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefWindowMessage(UINT, WPARAM, LPARAM, LRESULT*) override { return S_FALSE; }
};

// Font that hands out a stock HFONT and reports how it is locked.
struct Font final : Object<IFont, IDispatch> {
    HFONT handle = static_cast<HFONT>(GetStockObject(SYSTEM_FONT));
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IFont) *out = static_cast<IFont*>(this);
        if (id == IID_IDispatch || id == IID_IFontDisp) *out = static_cast<IDispatch*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Name(BSTR* v) override { *v = nullptr; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Name(BSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Size(CY* v) override { v->int64 = 100000; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Size(CY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Bold(BOOL* v) override { *v = FALSE; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Bold(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Italic(BOOL* v) override { *v = FALSE; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Italic(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Underline(BOOL* v) override { *v = FALSE; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Underline(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Strikethrough(BOOL* v) override { *v = FALSE; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Strikethrough(BOOL) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Weight(short* v) override { *v = 400; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Weight(short) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Charset(short* v) override { *v = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Charset(short) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE get_hFont(HFONT* v) override { *v = handle; return S_OK; }
    HRESULT STDMETHODCALLTYPE Clone(IFont** v) override { Log("clone"); return QueryInterface(IID_IFont, (void**)v); }
    HRESULT STDMETHODCALLTYPE IsEqual(IFont*) override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE SetRatio(LONG, LONG) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE QueryTextMetrics(TEXTMETRICOLE*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE AddRefHfont(HFONT f) override { Log("lock%d", f == handle); return S_OK; }
    HRESULT STDMETHODCALLTYPE ReleaseHfont(HFONT f) override { Log("unlock%d", f == handle); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetHdc(HDC) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* v) override { *v = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) override { return E_NOTIMPL; }
};

const IID eventsId = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x01}};
const IID primaryId = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x02}};
enum { NoStockEvents, AllStockEvents, KeyPressOnly };

struct Control : COleControl {
    int events = AllStockEvents;
    bool subclassed = false, runActivation = true, runWindowless = false, logDefault = false, logRects = true;
    DWORD flags = 0;
    LPCWSTR windowClass = nullptr;
    bool* destroyed = nullptr;
    Control() { InitializeIIDs(&primaryId, &eventsId); }
    ~Control() override { if (destroyed) *destroyed = true; }

    static DWORD masks[3];
    const AFX_EVENTMAP* GetEventMap() const override {
        static const AFX_EVENTMAP_ENTRY none[] = {{afxEventCustom, DISPID_UNKNOWN, nullptr, nullptr}};
        static const AFX_EVENTMAP_ENTRY all[] = {
            EVENT_STOCK_CLICK() EVENT_STOCK_DBLCLICK() EVENT_STOCK_KEYDOWN() EVENT_STOCK_KEYPRESS()
            EVENT_STOCK_KEYUP() EVENT_STOCK_MOUSEDOWN() EVENT_STOCK_MOUSEMOVE() EVENT_STOCK_MOUSEUP()
            {afxEventCustom, DISPID_UNKNOWN, nullptr, nullptr}};
        static const AFX_EVENTMAP_ENTRY key[] = {
            EVENT_STOCK_KEYPRESS() {afxEventCustom, DISPID_UNKNOWN, nullptr, nullptr}};
        static const AFX_EVENTMAP maps[] = {{&COleControl::GetThisEventMap, none, &masks[0]},
                                            {&COleControl::GetThisEventMap, all, &masks[1]},
                                            {&COleControl::GetThisEventMap, key, &masks[2]}};
        return &maps[events];
    }
    HRESULT GetClassID(LPCLSID id) override { *id = primaryId; return S_OK; }
    UINT GetUserTypeNameID() override { return 0; }
    DWORD GetMiscStatus() override { return 0; }
    DWORD GetControlFlags() override { return flags; }
    BOOL IsSubclassedControl() override { return subclassed; }
    BOOL PreCreateWindow(CREATESTRUCT& cs) override {
        if (windowClass) cs.lpszClass = windowClass;
        return COleControl::PreCreateWindow(cs);
    }
    LRESULT DefWindowProc(UINT message, WPARAM w, LPARAM l) override {
        if (logDefault) {
            if (message == WM_CHAR || message == WM_KEYDOWN || message == WM_KEYUP || message == WM_LBUTTONDOWN)
                Log("def%x %llx %llx", message, (long long)w, (long long)l);
            else if (!message) Log("default");
        }
        return message ? COleControl::DefWindowProc(message, w, l) : 0;
    }
    void OnKeyDownEvent(USHORT key, USHORT) override { Log("down%d", key); }
    void OnKeyUpEvent(USHORT key, USHORT) override { Log("up%d", key); }
    void OnKeyPressEvent(USHORT key) override { Log("press%d", key); }
    void OnClick(USHORT button) override { Log("click%d", button); COleControl::OnClick(button); }
    void DisplayError(SCODE code, LPCTSTR text, LPCTSTR source, LPCTSTR help, UINT topic) override {
        CHECK(source && !wcscmp(source, AfxGetAppName()) && help && (topic != 0) == (*help != 0));
        Log("error %lx %ls %u", code, text, topic);
    }
    BOOL OnSetObjectRects(LPCRECT position, LPCRECT clip) override {
        if (logRects) Log("rects %s|%s", TEXT_OF(position), TEXT_OF(clip));
        return COleControl::OnSetObjectRects(position, clip);
    }
    BOOL CreateControlWindow(HWND parent, const CRect& position, LPCRECT clip) override {
        Log("create %s", TEXT_OF(clip));
        const bool saved = logRects;
        logRects = false;
        const BOOL created = COleControl::CreateControlWindow(parent, position, clip);
        logRects = saved;
        return created;
    }
    BOOL OnWindowlessMessage(UINT message, WPARAM w, LPARAM l, LRESULT* result) override {
        Log("message%x %d,%d", message, short(LOWORD(l)), short(HIWORD(l)));
        return runWindowless ? COleControl::OnWindowlessMessage(message, w, l, result) : TRUE;
    }
    HRESULT OnActivateInPlace(BOOL ui, LPMSG message) override {
        if (runActivation) return COleControl::OnActivateInPlace(ui, message);
        Log("activate%d%d", ui, message != nullptr);
        return S_OK;
    }
    HRESULT OnOpen(BOOL tryInPlace, LPMSG) override { Log("open%d", tryInPlace); return S_OK; }
    void OnClose(DWORD option) override { Log("onclose%lu", option); COleControl::OnClose(option); }
    HRESULT OnHide() override { Log("hide"); return COleControl::OnHide(); }
    void OnShowToolBars() override { Log("bars1"); COleControl::OnShowToolBars(); }
    void OnHideToolBars() override { Log("bars0"); COleControl::OnHideToolBars(); }

    CStringA State() const {
        CStringA text;
        text.Format("active%d ui%d windowless%d ex%d", m_bInPlaceActive, m_bUIActive, m_bInPlaceSiteWndless,
                    m_bInPlaceSiteEx);
        return text;
    }
    friend struct Tests;
};
DWORD Control::masks[3] = {DWORD(-1), DWORD(-1), DWORD(-1)};

struct FontControl final : Control {
    DECLARE_DISPATCH_MAP()
    friend struct Tests;
};
BEGIN_DISPATCH_MAP(FontControl, COleControl)
    DISP_STOCKPROP_FONT()
END_DISPATCH_MAP()

struct VerbControl final : Control {
    BOOL OnEditVerb(LPMSG, HWND, LPCRECT) { Log("custom verb"); return TRUE; }
    BOOL OnOpenVerb(LPMSG, HWND, LPCRECT) { Log("open verb"); return TRUE; }
    DECLARE_MESSAGE_MAP()
    friend struct Tests;
};
BEGIN_MESSAGE_MAP(VerbControl, COleControl)
    ON_OLEVERB(AFX_IDS_VERB_EDIT, VerbControl::OnEditVerb)
    ON_STDOLEVERB(OLEIVERB_OPEN, VerbControl::OnOpenVerb)
END_MESSAGE_MAP()

struct DataPath final : CDataPathProperty {
    BOOL Open(LPCTSTR path, CFileException* error) override {
        Log("path %ls %d %d", path, error != nullptr, GetControl() != nullptr);
        return TRUE;
    }
};

struct Template final : CSingleDocTemplate {
    CString name = L"Sample document";
    Template() : CSingleDocTemplate(0, nullptr, nullptr, nullptr) {}
    ~Template() override { m_hMenuEmbedding = m_hMenuInPlaceServer = nullptr; m_hAccelEmbedding = m_hAccelInPlaceServer = nullptr; }
    void LoadTemplate() override {}
    BOOL GetDocString(CString& text, enum DocStringIndex index) const override {
        Log("string%d", index);
        text = name;
        return TRUE;
    }
};

struct Item final : COleServerItem {
    CSize extent{0, 0};
    explicit Item(COleServerDoc* document) : COleServerItem(document, FALSE) {}
    BOOL OnDraw(CDC*, CSize&) override { return FALSE; }
    BOOL OnGetExtent(DVASPECT, CSize& size) override { size = extent; return extent.cx != 0; }
};

struct ClientItem final : COleClientItem {
    explicit ClientItem(COleDocument* document) : COleClientItem(document) {}
    ~ClientItem() override { Log("~client"); }
};

// Loaded object of a container item; only its shutdown matters here.
struct Embedded final : Object<IOleObject> {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override { *out = nullptr; return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE SetClientSite(IOleClientSite*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetClientSite(IOleClientSite**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Close(DWORD option) override { Log("object.close%lu", option); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetMoniker(DWORD, IMoniker*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DoVerb(LONG, MSG*, IOleClientSite*, LONG, HWND, LPCRECT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE EnumVerbs(IEnumOLEVERB**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Update() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE IsUpToDate() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetUserType(DWORD, LPOLESTR*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetExtent(DWORD, SIZEL*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetExtent(DWORD, SIZEL*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Advise(IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMiscStatus(DWORD, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }
};

struct ServerDocument final : COleServerDoc {
    COleServerItem* item = nullptr;
    BOOL mayClose = TRUE, closeWhileSaving = FALSE, failSave = FALSE;
    ServerDocument() { m_bAutoDelete = FALSE; }
    COleServerItem* OnGetEmbeddedItem() override { return item; }
    void OnCloseDocument() override { Log("closedocument"); }
    BOOL SaveModified() override {
        Log("savemodified");
        if (closeWhileSaving) COleServerDoc::OnClose(OLECLOSE_NOSAVE);
        return mayClose;
    }
    BOOL DoSave(LPCTSTR path, BOOL replace) override {
        Log("dosave %d%d storage%d remember%d", path != nullptr, replace, m_lpRootStg != nullptr, m_bRemember);
        if (failSave) AfxThrowUserException();
        return TRUE;
    }
    friend struct Tests;
};

struct FrameWindow final : CFrameWnd {
    int layouts = 0;
    void PostNcDestroy() override {}
    void RecalcLayout(BOOL) override { ++layouts; }
};
struct InPlaceFrame final : COleIPFrameWnd {
    int moves = 0;
    void RepositionFrame(LPCRECT position, LPCRECT clip) override {
        ++moves;
        COleIPFrameWnd::RepositionFrame(position, clip);
    }
    void PostNcDestroy() override {}
    void RecalcLayout(BOOL) override {}
};
struct View final : CView {
    int activations = 0;
    void PostNcDestroy() override {}
    void OnDraw(CDC*) override {}
    void OnActivateView(BOOL, CView*, CView*) override { ++activations; }
};

UINT painted = 0;
LRESULT CALLBACK SuperclassProc(HWND window, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_PRINT) {
        ++painted;
        CHECK(l == (PRF_CLIENT | PRF_CHILDREN));
        ::SetPixel(reinterpret_cast<HDC>(w), 95, 95, RGB(255, 0, 0));
        return 0;
    }
    return ::DefWindowProcW(window, message, w, l);
}

HWND CreateHost(int x = 30, int y = 40) {
    return ::CreateWindowW(L"STATIC", L"", WS_POPUP | WS_VISIBLE, x, y, 300, 300, nullptr, nullptr, nullptr, nullptr);
}

struct Tests {
    static void Events() {
        Control control;
        Sink sink;
        DWORD cookie = 0;
        IConnectionPoint* point = control.GetConnectionHook(eventsId);
        CHECK(point && point->Advise(&sink, &cookie) == S_OK);
        CHECK(control.GetStockEventMask() == 0xff);
        control.logDefault = true;

        USHORT key = 65;
        control.KeyDown(&key);
        TRACED("event-602(&65,0); down65");
        control.KeyUp(&key);
        TRACED("event-604(&65,0); up65");
        control.OnChar(66, 2, 3);
        TRACED("event-603(&66); press66; def102 42 30002");
        control.OnKeyDown(65, 1, 3);
        TRACED("event-602(&65,0); down65; def100 41 30001");
        sink.clearKey = true;   // a cleared key goes no further
        control.KeyDown(&key);
        CHECK(!key);
        control.OnChar(66, 1, 0);
        control.OnKeyUp(65, 1, 0);
        TRACED("event-602(&65,0); event-603(&66); event-604(&65,0)");
        sink.clearKey = false;
        control.DoClick();
        TRACED("click1; event-600()");
        CHECK(control.OnGetDlgCode() == DLGC_WANTCHARS);

        control.FireError(CTL_E_ILLEGALFUNCTIONCALL, L"original", 0);
        TRACED("event-608(5,&original,800a0005,s,s,0,&0); error 800a0005 revised 0");
        sink.cancel = true;     // CancelDisplay
        control.FireError(CTL_E_PERMISSIONDENIED, L"quiet", 12);
        TRACED("event-608(70,&quiet,800a0046,s,s,12,&0)");
        CHECK(point->Unadvise(cookie) == S_OK && sink.refs == 1);
        control.FireError(E_FAIL, nullptr, 3);
        TRACED("error 80004005  3");

        // Without the stock events the keys only take the default route.
        control.events = NoStockEvents;
        control.InitStockEventMask();
        key = 65;
        control.KeyDown(&key);
        control.KeyUp(&key);
        control.OnChar(67, 1, 0);
        control.ButtonDown(1, 0, CPoint(1, 1));
        CHECK(!control.m_iButtonState && !control.OnGetDlgCode());
        TRACED("def102 43 1");
        control.events = KeyPressOnly;
        control.InitStockEventMask();
        control.KeyDown(&key);
        control.OnChar(67, 1, 0);
        CHECK(control.OnGetDlgCode() == DLGC_WANTCHARS);
        TRACED("press67; def102 43 1");
        control.subclassed = true;
        CHECK(control.OnGetDlgCode() == DLGC_WANTCHARS);
        TRACED("default");
    }

    static void Buttons() {
        HWND host = CreateHost();
        {
            Control control;
            Sink sink;
            DWORD cookie = 0;
            CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr));
            CHECK(!control.COleControl::IsSubclassedControl());
            IConnectionPoint* point = control.GetConnectionHook(eventsId);
            CHECK(point->Advise(&sink, &cookie) == S_OK);
            trace.Empty();
            control.logDefault = true;
            control.runActivation = false;
            HWND window = control.m_hWnd;

            control.OnLButtonDown(MK_LBUTTON, CPoint(7, 8));
            TRACED("event-605(1,0,7,8); default");
            CHECK(control.m_iButtonState == 1 && ::GetCapture() == window && ::GetFocus() == window);
            control.OnRButtonDown(MK_LBUTTON | MK_RBUTTON, CPoint(7, 8));
            CHECK(control.m_iButtonState == 3);
            trace.Empty();
            control.OnLButtonUp(0, CPoint(7, 8));
            TRACED("default; event-607(1,0,7,8); click1; event-600()");
            CHECK(control.m_iButtonState == 2 && ::GetCapture() == window);
            control.OnRButtonUp(0, CPoint(200, 8));   // released outside: no click
            TRACED("default; event-607(2,0,200,8)");
            CHECK(!control.m_iButtonState && ::GetCapture() != window);
            control.OnButtonDblClk(1, 0, CPoint(7, 8));
            TRACED("event-601(); default");
            CHECK(control.m_iButtonState == 1 && control.m_iDblClkState == 1);
            control.OnButtonUp(1, 0, CPoint(7, 8));
            TRACED("default; event-607(1,0,7,8)");
            CHECK(!control.m_iDblClkState);

            control.OnLButtonDown(MK_LBUTTON, CPoint(7, 8));
            trace.Empty();
            control.OnCancelMode();
            TRACED("default");
            CHECK(!control.m_iButtonState && ::GetCapture() != window);

            // The release that ends an activating click completes the UI activation.
            control.m_bInPlaceActive = 1;
            control.m_bPendingUIActivation = 1;
            control.OnButtonUp(1, 0, CPoint(7, 8));
            TRACED("default; activate10");
            CHECK(!control.m_bPendingUIActivation);
            ::SetFocus(host);
            control.m_bPendingUIActivation = 1;
            control.OnButtonUp(1, 0, CPoint(7, 8));
            TRACED("default");
            CHECK(!control.m_bPendingUIActivation);
            control.m_bUIActive = control.m_bPendingUIActivation = 1;
            control.OnButtonUp(1, 0, CPoint(7, 8));
            CHECK(control.m_bPendingUIActivation);
            control.m_bUIActive = control.m_bInPlaceActive = 0;
            trace.Empty();

            MSG message{host, WM_LBUTTONDOWN, MK_LBUTTON, 0};
            message.pt = {77, 88};
            POINT expected = message.pt;
            ::ScreenToClient(window, &expected);
            control.ForwardActivationMsg(&message);
            CStringA forwarded;
            forwarded.Format("def201 1 %lx", MAKELPARAM(expected.x, expected.y));
            CHECK(trace.Right(forwarded.GetLength()) == forwarded);
            CHECK(point->Unadvise(cookie) == S_OK);
            control.logDefault = false;
            control.DestroyWindow();
        }
        ::DestroyWindow(host);
        trace.Empty();
    }

    static void Tracker() {
        HWND host = CreateHost();
        {
            Control control;
            CHECK(control.CreateControlWindow(host, CRect(10, 20, 60, 70), nullptr));
            control.m_rcPos.SetRect(10, 20, 60, 70);
            trace.Empty();
            const RECT clip{12, 22, 40, 41};
            control.CreateTracker(TRUE, TRUE, &clip);
            TRACED("rects 10,20,60,70|12,22,40,41");
            CHECK(control.m_pRectTracker);
            if (control.m_pRectTracker) {
                auto& tracker = *reinterpret_cast<CRectTracker*>(control.m_pRectTracker);
                CHECK(tracker.m_nStyle == (CRectTracker::resizeOutside | CRectTracker::hatchedBorder));
                CHECK(tracker.m_rect == CRect(0, 0, 50, 50));
                NCCALCSIZE_PARAMS sizes{};
                sizes.rgrc[0] = {10, 20, 60, 70};
                control.m_rcPos.SetRect(10, 20, 80, 95);
                control.OnNcCalcSize(TRUE, &sizes);
                const int border = tracker.m_nHandleSize - 1;
                CHECK(CRect(sizes.rgrc[0]) == CRect(10 + border, 20 + border, 60 - border, 70 - border));
                CHECK(border > 0 && tracker.m_rect == CRect(0, 0, 70, 75));
            }
            control.DestroyTracker();
            TRACED("rects 10,20,80,95|12,22,40,41");
            CHECK(!control.m_pRectTracker);
            control.DestroyTracker();
            TRACED("");
            NCCALCSIZE_PARAMS sizes{};
            sizes.rgrc[0] = {1, 2, 3, 4};
            control.OnNcCalcSize(TRUE, &sizes);
            CHECK(CRect(sizes.rgrc[0]) == CRect(1, 2, 3, 4));
            control.CreateTracker(TRUE, FALSE);
            TRACED("rects 10,20,80,95|10,20,80,95");
            CHECK(reinterpret_cast<CRectTracker*>(control.m_pRectTracker)->m_nStyle == CRectTracker::resizeOutside);
            control.DestroyTracker();
            TRACED("rects 10,20,80,95|0,0,0,0");

            const RECT position{10, 20, 110, 120}, inner{30, 40, 200, 200};
            CHECK(control.OnSetObjectRects(&position, &inner));
            CHECK(control.m_rcPos == CRect(position) && control.m_ptOffset == CPoint(-20, -20));
            RECT window{};
            ::GetWindowRect(control.m_hWnd, &window);
            ::MapWindowPoints(nullptr, host, reinterpret_cast<POINT*>(&window), 2);
            CHECK(CRect(window) == CRect(position));
            CHECK(control.OnSetObjectRects(&position, nullptr) && control.m_ptOffset == CPoint(0, 0));
            control.DestroyWindow();
        }
        ::DestroyWindow(host);
        trace.Empty();
    }

    // The class map routes window messages to the handlers.
    static void Messages() {
        HWND host = CreateHost();
        Sink sink;
        Site site;
        {
            struct Painted final : Control {
                int draws = 0;
                void OnDraw(CDC* dc, const CRect& bounds, const CRect&) override {
                    CHECK(dc && dc->m_hDC && bounds == CRect(0, 0, 100, 80));
                    ++draws;
                }
            } control;
            DWORD cookie = 0;
            IConnectionPoint* point = control.GetConnectionHook(eventsId);
            CHECK(point->Advise(&sink, &cookie) == S_OK);
            control.m_bAutoClip = TRUE;   // the container's clipping saves the reflector window
            CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr));
            CHECK(::GetParent(control.m_hWnd) == host && !control.m_pReflect);
            control.RedrawWindow();
            CHECK(control.draws > 0);
            trace.Empty();
            control.SendMessage(WM_KEYDOWN, 65, 1);
            TRACED("event-602(&65,0); down65");
            control.SendMessage(WM_CHAR, 66, 1);
            TRACED("event-603(&66); press66");
            control.SendMessage(WM_KEYUP, 65, 1);
            TRACED("event-604(&65,0); up65");
            CHECK(control.SendMessage(WM_GETDLGCODE) == DLGC_WANTCHARS);
            control.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(7, 8));
            TRACED("event-605(1,0,7,8)");
            CHECK(control.m_iButtonState == 1 && ::GetCapture() == control.m_hWnd && ::GetFocus() == control.m_hWnd);
            control.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(7, 8));
            CHECK(trace.Find("event-607(1,0,7,8); click1; event-600()") == 0);
            CHECK(!control.m_iButtonState && !::GetCapture());
            control.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, 0);
            control.SendMessage(WM_CANCELMODE);
            CHECK(!control.m_iButtonState && !::GetCapture());
            trace.Empty();

            BYTE types[] = VTS_I2 VTS_I4 VTS_BSTR;
            control.FireEvent(17, types, 3, 70000L, L"text");
            TRACED("event17(3,70000,text)");
            point->Unadvise(cookie);
        }
        CHECK(!::GetWindow(host, GW_CHILD));
        {   // A container without ambient properties gets a reflector window, which
            // outlives the control window but not the control.
            Font font;
            {
                FontControl control;
                control.InitStockPropMask();
                control.subclassed = true;
                site.level = Site::Basic;
                control.m_xOleObject.SetClientSite(&site);
                CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr));
                HWND reflector = ::GetParent(control.m_hWnd);
                CHECK(control.m_pReflect && ::GetParent(reflector) == host);
                ::SetFocus(reflector);
                CHECK(::GetFocus() == control.m_hWnd);
                control.DestroyWindow();
                CHECK(control.m_pReflect && ::GetWindow(host, GW_CHILD) == reflector);
                CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr));
                CHECK(::GetParent(control.m_hWnd) == reflector);
                control.SetFont(reinterpret_cast<LPFONTDISP>(static_cast<IDispatch*>(&font)));
                CHECK(control.m_hFontPrev == font.handle);
                trace.Empty();
            }   // the destructor destroys both windows and unlocks the font
            CHECK(!::GetWindow(host, GW_CHILD));
            TRACED("unlock1");
            CHECK(font.refs == 1);
        }
        {   // Destroying the container's window first takes both along.
            Control control;
            control.m_xOleObject.SetClientSite(&site);
            CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr) && control.m_pReflect);
            ::DestroyWindow(host);
            CHECK(!control.m_hWnd && !control.m_pReflect);
        }
        trace.Empty();
    }

    static void InPlace() {
        HWND host = CreateHost();
        Site site;
        site.window = site.frame.window = site.document.window = host;
        MSG click{host, WM_LBUTTONDOWN, MK_LBUTTON, 0};
        click.pt = {77, 88};
        POINT local = click.pt;
        ::ScreenToClient(host, &local);
        CStringA forwarded;
        forwarded.Format("message201 %ld,%ld", local.x, local.y);

        {   // Plain in-place site and a windowed control.
            Control control;
            CHECK(control.OnActivateInPlace(FALSE, nullptr) == E_UNEXPECTED);
            CHECK(control.m_xOleObject.SetClientSite(&site) == S_OK);
            CHECK(control.OnActivateInPlace(FALSE, nullptr) == S_OK);
            TRACED("query1; can; inplace; create 10,12,105,66; show");
            CHECK(control.State() == "active1 ui0 windowless0 ex0" && ::IsWindowVisible(control.m_hWnd));
            CHECK(site.frame.refs == 2 && site.document.refs == 2);
            CHECK(control.OnActivateInPlace(FALSE, nullptr) == S_OK);
            TRACED("rects 10,12,110,72|none");
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == S_OK);
            TRACED("can; create 10,12,105,66; ui; frame.active1; doc.active1; rects 10,12,110,72|5,6,105,66; "
                   "frame.menu; bars1; frame.border0; show");
            CHECK(control.State() == "active1 ui1 windowless0 ex0" && control.m_pRectTracker);
            CHECK(::GetFocus() == control.m_hWnd && site.frame.refs == 2);
            {
                CComQIPtr<IOleInPlaceObject> object(site.frame.active);
                HWND window = nullptr;
                CHECK(object && object->GetWindow(&window) == S_OK && ::IsWindow(window));
            }
            const RECT position{10, 20, 110, 120}, clip{30, 40, 200, 200};
            CHECK(control.m_xOleInPlaceObject.SetObjectRects(&position, &clip) == S_OK);
            CHECK(control.m_ptOffset == CPoint(-23, -23));   // the border counts too
            TRACED("rects 10,20,110,120|30,40,200,200");
            CHECK(control.m_xOleInPlaceObject.UIDeactivate() == S_OK);
            TRACED("rects 10,20,110,120|30,40,200,200; doc.active0; frame.active0; bars0; noui0");
            control.m_bModified = TRUE;
            CHECK(control.m_xOleObject.Close(OLECLOSE_SAVEIFDIRTY) == S_OK);
            TRACED("onclose0; hide; noinplace; save");
            CHECK(control.State() == "active0 ui0 windowless0 ex0" && !::IsWindowVisible(control.m_hWnd));
            CHECK(site.frame.refs == 1 && site.document.refs == 1);
            CHECK(control.m_xOleObject.Close(OLECLOSE_NOSAVE) == S_OK);
            TRACED("onclose1");
            CHECK(control.IsModified());

            site.ui = E_FAIL;
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == S_OK);
            CHECK(control.State() == "active1 ui0 windowless0 ex0");
            site.ui = S_OK;
            CHECK(control.m_xOleInPlaceObject.InPlaceDeactivate() == S_OK);
            trace.Empty();
            site.allowed = S_FALSE;
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == S_OK);
            TRACED("can; open0");
            site.allowed = S_OK;
        }
        CHECK(site.refs == 1);
        {   // Extended site.
            Control control;
            control.flags = COleControl::noFlickerActivate;
            site.request = S_FALSE;
            control.m_xOleObject.SetClientSite(&site);
            CHECK(control.OnActivateInPlace(FALSE, nullptr) == S_OK);
            TRACED("query2; can; inplaceex0; create 10,12,105,66; show");
            CHECK(control.State() == "active1 ui0 windowless0 ex1" && control.m_bNoRedraw);
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == S_OK && control.m_bUIActive);
            CHECK(trace.Find("; request; noui0; ui; frame.active1; ") > 0);
            trace.Empty();
            control.m_xOleInPlaceObject.InPlaceDeactivate();
            CHECK(trace.Right(17) == "hide; noinplaceex");
            trace.Empty();
            site.request = S_OK;
        }
        {   // Windowless activation, replaying the activating click.
            Control control;
            control.flags = COleControl::windowlessActivate | COleControl::noFlickerActivate;
            control.m_xOleObject.SetClientSite(&site);
            CHECK(control.OnActivateInPlace(TRUE, &click) == S_OK);
            TRACED("query3; canwindowless; can; inplaceex1; request; ui; frame.active1; doc.active1; frame.menu; "
                   "bars1; frame.border0; focus1; " + forwarded + "; show");
            CHECK(control.State() == "active1 ui1 windowless1 ex1" && !control.m_hWnd && !control.m_pRectTracker);
            control.SetCapture();
            CHECK(control.ReleaseCapture());
            TRACED("capture1; capture0");

            HDC screen = ::GetDC(host);
            ::SetViewportOrgEx(screen, 3, 4, nullptr);
            site.dc = screen;
            CDC* dc = control.GetDC();
            CHECK(dc && dc->m_hDC == screen && dc->GetViewportOrg() == CPoint(13, 16));
            CHECK(dc && !strcmp(dc->GetRuntimeClass()->m_lpszClassName, "CWindowlessDC"));
            CHECK(!dc || control.ReleaseDC(dc) == S_OK);
            const RECT area{1, 2, 30, 40};
            dc = control.GetDC(&area, OLEDC_OFFSCREEN);
            CHECK(!dc || control.ReleaseDC(dc) == S_OK);
            TRACED("getdc none 2; releasedc; getdc 11,14,40,52 4; releasedc");
            POINT origin{};
            ::GetViewportOrgEx(screen, &origin);
            CHECK(origin.x == 3 && origin.y == 4);
            site.dc = nullptr;
            CHECK(!control.GetDC());
            ::ReleaseDC(host, screen);
            control.m_xOleInPlaceObject.InPlaceDeactivate();
            trace.Empty();

            site.windowless = S_FALSE;   // falls back to a window
            CHECK(control.OnActivateInPlace(FALSE, nullptr) == S_OK);
            CHECK(control.State() == "active1 ui0 windowless0 ex1" && control.m_hWnd);
            control.m_xOleInPlaceObject.InPlaceDeactivate();
            trace.Empty();
            site.windowless = S_OK;
        }
        {
            Control control;
            control.flags = COleControl::windowlessActivate | COleControl::noFlickerActivate;
            site.level = Site::None;
            control.m_xOleObject.SetClientSite(&site);
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == E_FAIL);
            TRACED("query3; query2; query1");
            site.level = Site::Basic;
            control.windowClass = L"No such window class";
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == E_FAIL);
            CHECK(control.State() == "active0 ui0 windowless0 ex0" && !control.m_pInPlaceFrame && !control.m_pInPlaceDoc);
            trace.Empty();
        }
        {   // The last reference destroys the control with everything it holds.
            auto* control = new Control;
            bool destroyed = false;
            control->destroyed = &destroyed;
            control->m_xOleObject.SetClientSite(&site);
            CHECK(control->OnActivateInPlace(FALSE, nullptr) == S_OK && site.refs == 3);
            HWND window = control->m_hWnd;
            control->ExternalRelease();
            CHECK(destroyed && !::IsWindow(window));
        }
        CHECK(site.refs == 1 && site.frame.refs == 1 && site.document.refs == 1);
        trace.Empty();
        ::DestroyWindow(host);
    }

    static void Open() {
        Site site;
        Advise advise;
        {
            Control control;
            DWORD cookie = 0;
            control.m_xOleObject.Advise(&advise, &cookie);
            control.m_xOleObject.SetClientSite(&site);
            control.m_cxExtent = control.m_cyExtent = 2540;
            CHECK(control.COleControl::OnOpen(FALSE, nullptr) == S_OK && control.m_bOpen);
            trace.Empty();
            HWND frame = reinterpret_cast<CWnd*>(control.m_pWndOpenFrame)->m_hWnd;
            HWND window = control.m_hWnd;
            CHECK(::IsWindowVisible(frame) && ::IsChild(frame, window));
            CHECK(control.OnActivateInPlace(TRUE, nullptr) == S_OK);
            TRACED("window1");
            CHECK(!control.m_bInPlaceActive && ::GetActiveWindow() == frame);
            CHECK(control.OnHide() == S_OK);
            TRACED("hide; window0");
            CHECK(!::IsWindowVisible(frame) && control.m_bOpen);
            control.m_bModified = TRUE;
            control.OnFrameClose();
            TRACED("onclose0; save; advise.save; window0; advise.close");
            CHECK(!control.m_bOpen && !control.m_pWndOpenFrame);
            CHECK(::IsWindow(frame) && ::IsWindow(window) && !::IsChild(frame, window) && !::IsWindowVisible(window));
            ::DestroyWindow(frame);
            CHECK(::IsWindow(window));
            CHECK(control.OnHide() == S_OK);
            TRACED("hide");
        }
        CHECK(site.refs == 1 && advise.refs == 1);
    }

    static void Superclass() {
        WNDCLASSW cls{};
        cls.lpfnWndProc = SuperclassProc;
        cls.hInstance = ::GetModuleHandleW(nullptr);
        cls.lpszClassName = L"OpenMfcSuperclassTest";
        CHECK(::RegisterClassW(&cls));
        Control control;
        control.subclassed = true;
        control.windowClass = cls.lpszClassName;
        const int dpi = 2540;
        control.m_cxExtent = control.m_cyExtent = dpi;
        CDC dc;
        CHECK(dc.CreateCompatibleDC(nullptr));
        CBitmap bitmap;
        CClientDC screen(nullptr);
        CHECK(bitmap.CreateCompatibleBitmap(&screen, 300, 300));
        CBitmap* previous = dc.SelectObject(&bitmap);
        dc.FillSolidRect(0, 0, 300, 300, RGB(255, 255, 255));
        control.DoSuperclassPaint(&dc, CRect(5, 6, 101, 102));
        CHECK(control.m_hWnd && painted == 1);
        CRect window;
        ::GetWindowRect(control.m_hWnd, window);
        CHECK(window.Size() == CSize(96, 96));
        CHECK(dc.GetViewportOrg() == CPoint(5, 6) && dc.GetMapMode() == MM_TEXT);
        control.DoSuperclassPaint(&dc, CRect(20, 30, 212, 126));
        CHECK(painted == 2 && dc.GetMapMode() == MM_ANISOTROPIC);
        CHECK(dc.GetWindowExt() == CSize(96, 96) && dc.GetViewportExt() == CSize(192, 96));
        dc.SetMapMode(MM_TEXT);
        dc.SetViewportOrg(0, 0);
        CHECK(dc.GetPixel(5 + 95, 6 + 95) == RGB(255, 0, 0));
        dc.SelectObject(previous);
        control.DestroyWindow();
        trace.Empty();
    }

    static void Fonts() {
        HWND host = CreateHost();
        Font font;
        {
            FontControl control;
            control.InitStockPropMask();   // the dispatch map was not there yet in the base constructor
            CHECK(control.GetStockPropMask() == 4);
            CHECK(control.CreateControlWindow(host, CRect(5, 6, 105, 86), nullptr));
            trace.Empty();
            control.SetFont(reinterpret_cast<LPFONTDISP>(static_cast<IDispatch*>(&font)));
            TRACED("clone");   // the font only reaches a subclassed control
            CHECK(!control.m_hFontPrev && font.refs == 2 && control.IsModified());
            control.subclassed = true;
            control.OnFontChanged();
            TRACED("lock1");
            CHECK(control.m_hFontPrev == font.handle);
            font.handle = static_cast<HFONT>(GetStockObject(ANSI_VAR_FONT));
            control.OnFontChanged();
            TRACED("lock1; unlock0");
            CHECK(control.m_hFontPrev == font.handle);
            control.logDefault = true;
            control.OnDestroy();
            TRACED("unlock1; default");
            CHECK(!control.m_hFontPrev);
            control.logDefault = false;
            control.DestroyWindow();
        }
        CHECK(font.refs == 1);
        ::DestroyWindow(host);
        trace.Empty();
    }

    static void Verbs() {
        VerbControl control;
        CHECK(control.OnDoVerb(0, nullptr, nullptr, nullptr));
        CHECK(control.OnDoVerb(OLEIVERB_OPEN, nullptr, nullptr, nullptr));
        CHECK(!control.OnDoVerb(1, nullptr, nullptr, nullptr));
        CHECK(!control.OnDoVerb(OLEIVERB_SHOW, nullptr, nullptr, nullptr));
        TRACED("custom verb; open verb");
        CComPtr<IEnumOLEVERB> verbs;
        CHECK(control.OnEnumVerbs(&verbs) && verbs);
        if (verbs) {
            OLEVERB verb{};
            ULONG count = 0;
            CHECK(verbs->Next(1, &verb, &count) == S_OK && verb.lVerb == 0);
            CHECK(verb.grfAttribs == OLEVERBATTRIB_ONCONTAINERMENU);
            CoTaskMemFree(verb.lpszVerbName);
            CHECK(verbs->Next(1, &verb, &count) == S_FALSE);
        }
        Control plain;
        verbs.Release();
        CHECK(!plain.OnDoVerb(0, nullptr, nullptr, nullptr) && !plain.OnEnumVerbs(&verbs));

        plain.runActivation = false;
        const RECT bounds{1, 2, 3, 4};
        MSG message{};
        CHECK(plain.OnEdit(&message, nullptr, &bounds) && plain.m_rcPos == CRect(bounds));
        TRACED("activate11");
        plain.runActivation = true;   // no site
        CHECK(!plain.OnEdit(nullptr, nullptr, nullptr));

        DataPath path;
        plain.Load(L"http://example.invalid/data", path);
        TRACED("path http://example.invalid/data 0 1");
        CHECK(path.GetControl() == &plain);
        path.SetControl(nullptr);
    }

    static void Server() {
        Site site;
        ServerDocument document;
        Item item(&document);
        document.item = &item;
        CHECK(!document.GetDefaultMenu() && !document.GetDefaultAccelerator());
        CString type(L"unset");
        CHECK(!document.GetFileTypeString(type));

        Template resources;
        resources.AddDocument(&document);
        resources.m_hMenuEmbedding = reinterpret_cast<HMENU>(1);
        resources.m_hAccelEmbedding = reinterpret_cast<HACCEL>(2);
        resources.m_hMenuInPlaceServer = reinterpret_cast<HMENU>(3);
        resources.m_hAccelInPlaceServer = reinterpret_cast<HACCEL>(4);
        CHECK(!document.GetDefaultMenu() && !document.GetDefaultAccelerator());
        CHECK(document.GetFileTypeString(type) && type == L"Sample document");
        TRACED("string2");
        resources.name.Empty();
        CHECK(!document.GetFileTypeString(type));
        trace.Empty();
        CHECK(!document.GetMoniker(OLEGETMONIKER_ONLYIFTHERE));

        CHECK(document.m_xOleObject.SetClientSite(&site) == S_OK);
        CHECK(document.GetDefaultMenu() == resources.m_hMenuEmbedding);
        CHECK(document.GetDefaultAccelerator() == resources.m_hAccelEmbedding);
        CHECK(document.DeactivateAndUndo() && document.DiscardUndoState());
        TRACED("query1; undo; query1; discard");
        site.undo = S_FALSE;
        CHECK(!document.DeactivateAndUndo() && !document.DiscardUndoState());
        site.level = Site::None;
        CHECK(!document.DeactivateAndUndo() && !document.DiscardUndoState());
        CHECK(site.refs == 2);
        trace.Empty();
        CHECK(CreateFileMoniker(L"C:\\sample.dat", &site.moniker) == S_OK);
        CComPtr<IMoniker> moniker;
        moniker.Attach(document.GetMoniker(OLEGETMONIKER_FORCEASSIGN));
        TRACED("moniker2,3");
        CHECK(moniker == site.moniker);
        document.SaveEmbedding();
        TRACED("save");

        Zoom(document, item, resources);
        CHECK(document.m_xOleObject.SetClientSite(nullptr) == S_OK && site.refs == 1);
        Notifications(document, item);
        Storage(document);
        resources.RemoveDocument(&document);
        Items();
        Views();
    }

    static void Zoom(ServerDocument& document, Item& item, Template& resources) {
        SIZE num{9, 9}, den{8, 8};
        CHECK(!document.GetZoomFactor(&num, &den) && CSize(num) == CSize(1, 1) && CSize(den) == CSize(1, 1));
        CHECK(!document.GetZoomFactor());
        HWND host = CreateHost();
        HWND window = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 100, 100, host, nullptr, nullptr, nullptr);
        InPlaceFrame frame;
        CHECK(window && frame.Attach(window));
        const RECT position{10, 20, 202, 116}, clip{0, 0, 300, 300}, natural{0, 0, 96, 96};
        frame.RepositionFrame(&position, &clip);
        document.m_pInPlaceFrame = &frame;
        // The document moves the frame through the frame's own override.
        CHECK(frame.moves == 1 && document.m_xOleInPlaceObject.SetObjectRects(&position, &clip) == S_OK);
        CHECK(frame.moves == 2);
        CHECK(document.GetDefaultMenu() == resources.m_hMenuInPlaceServer);
        CHECK(document.GetDefaultAccelerator() == resources.m_hAccelInPlaceServer);
        CHECK(!document.GetZoomFactor(&num, &den));   // the item has no extent
        CHECK(CSize(num) == CSize(192, 96) && CSize(den) == CSize(192, 96));
        item.extent = CSize(2540, 2540);
        CClientDC screen(nullptr);
        const CSize pixels(screen.GetDeviceCaps(LOGPIXELSX), screen.GetDeviceCaps(LOGPIXELSY));
        CHECK(document.GetZoomFactor(&num, &den) == (pixels != CSize(192, 96)));
        CHECK(CSize(num) == CSize(192, 96) && CSize(den) == pixels);
        CHECK(document.GetZoomFactor(&num, &den, &natural) == (pixels != CSize(96, 96)) && CSize(num) == CSize(96, 96));
        CHECK(document.GetZoomFactor(nullptr, nullptr, &position) == (pixels != CSize(192, 96)));
        document.m_pInPlaceFrame = nullptr;
        frame.Detach();
        ::DestroyWindow(host);
        trace.Empty();
    }

    static void Notifications(ServerDocument& document, Item& first) {
        Item second(&document);
        Advise a, b;
        a.name = "a";
        b.name = "b";
        DWORD ole[2]{}, data = 0;
        CHECK(first.GetOleObject()->Advise(&a, &ole[0]) == S_OK && second.GetOleObject()->Advise(&b, &ole[1]) == S_OK);
        FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
        CHECK(second.GetDataObject()->DAdvise(&format, ADVF_NODATA, &b, &data) == S_OK);
        document.NotifyAllItems(OLE_CHANGED, DVASPECT_CONTENT);
        TRACED("b.data");
        // The holder of OLE decides whether a new name without a moniker counts.
        Advise direct;
        direct.name = "direct";
        CComPtr<IOleAdviseHolder> holder;
        DWORD connection = 0;
        CHECK(SUCCEEDED(CreateOleAdviseHolder(&holder)) && holder->Advise(&direct, &connection) == S_OK);
        holder->SendOnRename(nullptr);
        const bool renames = trace == "direct.rename0";
        trace.Empty();
        CHECK(holder->Unadvise(connection) == S_OK);
        document.NotifyAllItems(OLE_RENAMED, 0);
        TRACED(renames ? "a.rename0; b.rename0" : "");
        document.NotifyAllItems(OLE_CHANGED_STATE, 0);
        TRACED("");
        document.m_bModified = FALSE;
        document.NotifyChanged();
        CHECK(!document.IsModified());
        TRACED("b.data");
        document.m_bModified = TRUE;
        document.NotifySaved();
        CHECK(document.IsModified());
        TRACED("a.save; b.save");
        document.NotifyClosed();
        TRACED("a.close; b.close");
        document.m_bModified = FALSE;
        first.GetOleObject()->Unadvise(ole[0]);
        second.GetOleObject()->Unadvise(ole[1]);
        second.GetDataObject()->DUnadvise(data);
    }

    static void Storage(ServerDocument& document) {
        CComPtr<ILockBytes> bytes;
        CComPtr<IStorage> storage;
        CHECK(CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes) == S_OK);
        CHECK(StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &storage) == S_OK);
        LPSTORAGE previous = document.m_lpRootStg;
        document.m_lpRootStg = storage;
        document.OnFileSaveCopyAs();
        TRACED("dosave 00 storage0 remember0");
        CHECK(document.m_lpRootStg == storage && document.m_bRemember);
        document.failSave = TRUE;
        document.OnFileSaveCopyAs();
        CHECK(document.m_lpRootStg == storage && document.m_bRemember);
        document.failSave = FALSE;
        document.m_lpRootStg = previous;
        trace.Empty();
    }

    static void Items() {
        Embedded object;
        object.refs = 2;
        {
            ServerDocument document;
            auto* item = new ClientItem(&document);
            item->m_lpObject = &object;
            Item kept(&document);
            document.DeleteContents();
            TRACED("object.close1; ~client");
            POSITION pos = document.GetStartPosition();
            CHECK(pos && document.GetNextItem(pos) == &kept && !pos);
        }
        CHECK(object.refs == 1);
        trace.Empty();
    }

    static void Views() {
        ServerDocument document;
        HWND hosts[2] = {CreateHost(0, 0), CreateHost(320, 0)};
        FrameWindow frames[2];
        CHECK(frames[0].Attach(hosts[0]) && frames[1].Attach(hosts[1]));
        CCreateContext context{};
        context.m_pCurrentDoc = &document;
        {
            View view;
            CHECK(view.Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(1, 2, 59, 49), &frames[0],
                              AFX_IDW_PANE_FIRST, &context));
            frames[0].SetActiveView(&view);
            const int activations = view.activations;
            document.ConnectView(&frames[1], &view);
            CHECK(::GetParent(view.m_hWnd) == hosts[1] && frames[1].GetActiveView() == &view);
            CHECK(view.activations == activations && frames[1].layouts == 1 && ::IsWindowVisible(view.m_hWnd));
            document.ConnectView(&frames[0], &view);
            CHECK(::GetParent(view.m_hWnd) == hosts[0] && frames[0].GetActiveView() == &view);
            frames[1].SetActiveView(nullptr, FALSE);

            // OnClose is ignored once the last frame is closing.
            document.OnClose(OLECLOSE_NOSAVE);
            TRACED("closedocument");
            document.mayClose = FALSE;
            document.closeWhileSaving = TRUE;
            CHECK(!document.CanCloseFrame(&frames[0]));
            TRACED("savemodified");
            document.closeWhileSaving = FALSE;
            document.OnClose(OLECLOSE_NOSAVE);
            TRACED("closedocument");
            document.mayClose = TRUE;
            CHECK(document.CanCloseFrame(&frames[0]));
            document.OnClose(OLECLOSE_NOSAVE);
            TRACED("savemodified");
            view.DestroyWindow();
        }
        for (int i = 0; i < 2; ++i) {
            frames[i].Detach();
            ::DestroyWindow(hosts[i]);
        }
    }

    static void Run() {
        Events();
        Buttons();
        Tracker();
        Messages();
        InPlace();
        Open();
        Superclass();
        Fonts();
        Verbs();
        Server();
    }
};
} // namespace control_state

int main() {
    using namespace control_state;
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit()) return 2;
    try {
        Tests::Run();
    } catch (CException* error) {
        std::printf("Unexpected exception %s\n", error->GetRuntimeClass()->m_lpszClassName);
        error->Delete();
        ++failures;
    }
    AfxOleTerm(FALSE);
    if (!failures) std::puts("OLE control and server document state tests passed");
    return failures ? 1 : 0;
}
