// COleControl against a small container: persistence, properties, activation
// with and without a window, painting, verbs, the open window and lifetime.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxctl.h>
#include <atlcom.h>
#include <olectl.h>
#include <utility>
#include <cstdarg>
#include <cstdio>

namespace ole_control {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

// Calls that the container and the control see, in their order.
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

const IID IID_Events = {0x5d0c5a11, 0x7a0e, 0x4b8c, {0x91, 0x02, 0x33, 0x4a, 0x5b, 0x6c, 0x7d, 0x01}};
const IID IID_Primary = {0x5d0c5a11, 0x7a0e, 0x4b8c, {0x91, 0x02, 0x33, 0x4a, 0x5b, 0x6c, 0x7d, 0x02}};
const CLSID CLSID_Control = {0x5d0c5a11, 0x7a0e, 0x4b8c, {0x91, 0x02, 0x33, 0x4a, 0x5b, 0x6c, 0x7d, 0x03}};

template <class... Interfaces> struct Object : Interfaces... {
    LONG refs = 1;
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
};

struct NotifySink final : Object<IPropertyNotifySink> {
    bool allow = true;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = this; AddRef(); return S_OK; }
    STDMETHODIMP OnRequestEdit(DISPID id) override { Log("request %ld", id); return allow ? S_OK : S_FALSE; }
    STDMETHODIMP OnChanged(DISPID id) override { Log("changed %ld", id); return S_OK; }
};

struct EventSink final : Object<IDispatch> {
    void (*handler)() = nullptr;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = static_cast<IDispatch*>(this); AddRef(); return S_OK; }
    STDMETHODIMP GetTypeInfoCount(UINT* count) override { *count = 0; return S_OK; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID id, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) override {
        Log("event %ld", id);
        if (handler) handler();
        return S_OK;
    }
};

struct AdviseSink final : Object<IAdviseSink> {
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = this; AddRef(); return S_OK; }
    STDMETHODIMP_(void) OnDataChange(FORMATETC*, STGMEDIUM*) override {}
    STDMETHODIMP_(void) OnViewChange(DWORD, LONG) override { Log("view changed"); }
    STDMETHODIMP_(void) OnRename(IMoniker*) override {}
    STDMETHODIMP_(void) OnSave() override { Log("saved"); }
    STDMETHODIMP_(void) OnClose() override { Log("closed"); }
};

struct Frame final : Object<IOleInPlaceFrame> {
    HWND window = nullptr;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP GetBorder(LPRECT) override { return INPLACE_E_NOTOOLSPACE; }
    STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS) override { return INPLACE_E_NOTOOLSPACE; }
    STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS) override { return S_OK; }
    STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject* object, LPCOLESTR) override { Log("active object %d", object != nullptr); return S_OK; }
    STDMETHODIMP InsertMenus(HMENU, LPOLEMENUGROUPWIDTHS) override { return S_OK; }
    STDMETHODIMP SetMenu(HMENU, HOLEMENU, HWND) override { return S_OK; }
    STDMETHODIMP RemoveMenus(HMENU) override { return S_OK; }
    STDMETHODIMP SetStatusText(LPCOLESTR) override { return S_OK; }
    STDMETHODIMP EnableModeless(BOOL enable) override { Log("modeless %d", enable); return S_OK; }
    STDMETHODIMP TranslateAccelerator(LPMSG, WORD) override { return S_FALSE; }
};

// A container. Its in-place site is the plain, the extended or the windowless one.
struct Site final : Object<IOleClientSite, IOleInPlaceSiteWindowless, IOleControlSite, IDispatch> {
    enum Level { Plain, Extended, Windowless } level = Windowless;
    Frame frame;
    HWND window;
    RECT position{10, 12, 110, 72}, clip{0, 0, 300, 300};
    CComVariant uiDead, backColor;

    explicit Site(HWND host) : window(host) { frame.window = host; }

    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IOleClientSite) *out = static_cast<IOleClientSite*>(this);
        else if (id == IID_IOleInPlaceSite || (id == IID_IOleInPlaceSiteEx && level >= Extended) ||
                 (id == IID_IOleInPlaceSiteWindowless && level >= Windowless)) *out = static_cast<IOleInPlaceSiteWindowless*>(this);
        else if (id == IID_IOleControlSite) *out = static_cast<IOleControlSite*>(this);
        else if (id == IID_IDispatch) *out = static_cast<IDispatch*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    // IOleClientSite
    STDMETHODIMP SaveObject() override { Log("save"); return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    STDMETHODIMP GetContainer(IOleContainer** container) override { *container = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP ShowObject() override { Log("show"); return S_OK; }
    STDMETHODIMP OnShowWindow(BOOL show) override { Log("open window %d", show); return S_OK; }
    STDMETHODIMP RequestNewObjectLayout() override { return S_OK; }
    // IOleInPlaceSite
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP CanInPlaceActivate() override { return S_OK; }
    STDMETHODIMP OnInPlaceActivate() override { Log("activate"); return S_OK; }
    STDMETHODIMP OnUIActivate() override { Log("ui activate"); return S_OK; }
    STDMETHODIMP GetWindowContext(IOleInPlaceFrame** f, IOleInPlaceUIWindow** document, LPRECT pos, LPRECT visible, LPOLEINPLACEFRAMEINFO) override {
        frame.AddRef();
        *f = &frame;
        *document = nullptr;
        *pos = position;
        *visible = clip;
        return S_OK;
    }
    STDMETHODIMP Scroll(SIZE) override { return S_OK; }
    STDMETHODIMP OnUIDeactivate(BOOL) override { Log("ui deactivate"); return S_OK; }
    STDMETHODIMP OnInPlaceDeactivate() override { Log("deactivate"); return S_OK; }
    STDMETHODIMP DiscardUndoState() override { return S_OK; }
    STDMETHODIMP DeactivateAndUndo() override { return S_OK; }
    STDMETHODIMP OnPosRectChange(LPCRECT r) override { Log("position %ld,%ld,%ld,%ld", r->left, r->top, r->right, r->bottom); return S_OK; }
    // IOleInPlaceSiteEx
    STDMETHODIMP OnInPlaceActivateEx(BOOL* noRedraw, DWORD flags) override { *noRedraw = FALSE; Log("activate windowless%lu", flags); return S_OK; }
    STDMETHODIMP OnInPlaceDeactivateEx(BOOL noRedraw) override { Log("deactivate noredraw%d", noRedraw); return S_OK; }
    STDMETHODIMP RequestUIActivate() override { return S_OK; }
    // IOleInPlaceSiteWindowless
    STDMETHODIMP CanWindowlessActivate() override { return S_OK; }
    STDMETHODIMP GetCapture() override { return S_FALSE; }
    STDMETHODIMP SetCapture(BOOL capture) override { Log("capture %d", capture); return S_OK; }
    STDMETHODIMP GetFocus() override { return S_FALSE; }
    STDMETHODIMP SetFocus(BOOL focus) override { Log("focus %d", focus); return S_OK; }
    STDMETHODIMP GetDC(LPCRECT, DWORD, HDC*) override { return E_FAIL; }
    STDMETHODIMP ReleaseDC(HDC) override { return S_OK; }
    STDMETHODIMP InvalidateRect(LPCRECT r, BOOL) override {
        if (r) Log("invalidate %ld,%ld,%ld,%ld", r->left, r->top, r->right, r->bottom); else Log("invalidate all");
        return S_OK;
    }
    STDMETHODIMP InvalidateRgn(HRGN, BOOL) override { return S_OK; }
    STDMETHODIMP ScrollRect(INT, INT, LPCRECT, LPCRECT) override { return S_OK; }
    STDMETHODIMP AdjustRect(LPRECT) override { return S_OK; }
    STDMETHODIMP OnDefWindowMessage(UINT, WPARAM, LPARAM, LRESULT*) override { return S_FALSE; }
    // IOleControlSite; the focus belongs to Windows and is not traced
    STDMETHODIMP OnControlInfoChanged() override { return S_OK; }
    STDMETHODIMP LockInPlaceActive(BOOL) override { return S_OK; }
    STDMETHODIMP GetExtendedControl(IDispatch** result) override { *result = nullptr; return E_NOTIMPL; }
    STDMETHODIMP TransformCoords(POINTL*, POINTF*, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP TranslateAccelerator(MSG*, DWORD) override { return S_FALSE; }
    STDMETHODIMP OnFocus(BOOL) override { return S_OK; }
    STDMETHODIMP ShowPropertyFrame() override { Log("property frame"); return S_OK; }
    // ambient properties
    STDMETHODIMP GetTypeInfoCount(UINT* count) override { *count = 0; return S_OK; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID id, REFIID, LCID, WORD, DISPPARAMS*, VARIANT* result, EXCEPINFO*, UINT*) override {
        const VARIANT* value = id == DISPID_AMBIENT_UIDEAD ? &uiDead : id == DISPID_AMBIENT_BACKCOLOR ? &backColor : nullptr;
        return value && value->vt != VT_EMPTY ? ::VariantCopy(result, value) : DISP_E_MEMBERNOTFOUND;
    }
};

struct Bag final : Object<IPropertyBag> {
    CStringA names;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = this; AddRef(); return S_OK; }
    STDMETHODIMP Read(LPCOLESTR, VARIANT*, IErrorLog*) override { return E_INVALIDARG; }
    STDMETHODIMP Write(LPCOLESTR name, VARIANT*) override { names += CStringA(name) + " "; return S_OK; }
};

class Control : public COleControl {
public:
    static inline int count = 0;
    DWORD flags = 0;
    long value = 7;
    CRect drawn;
    Control() { ++count; InitializeIIDs(&IID_Primary, &IID_Events); }
    ~Control() override { --count; }
    HRESULT GetClassID(LPCLSID id) override { *id = CLSID_Control; return S_OK; }
    UINT GetUserTypeNameID() override { return 0; }
    DWORD GetMiscStatus() override { return OLEMISC_INSIDEOUT; }
    DWORD GetControlFlags() override { return flags; }
    void DoPropExchange(CPropExchange* exchange) override {
        ExchangeVersion(exchange, MAKELONG(3, 2));
        COleControl::DoPropExchange(exchange);
        PX_Long(exchange, L"Value", value, 42);
    }
    void OnDraw(CDC*, const CRect& bounds, const CRect&) override { drawn = bounds; }
    void OnTextChanged() override { Log("text"); }
    void OnClose(DWORD option) override { Log("close open%d", m_bOpen); COleControl::OnClose(option); }
    DECLARE_DISPATCH_MAP()
    DECLARE_EVENT_MAP()
    friend struct Tests;
};
BEGIN_DISPATCH_MAP(Control, COleControl)
    DISP_STOCKPROP_BACKCOLOR()
    DISP_STOCKPROP_BORDERSTYLE()
    DISP_STOCKPROP_APPEARANCE()
    DISP_STOCKPROP_ENABLED()
    DISP_STOCKPROP_TEXT()
END_DISPATCH_MAP()
BEGIN_EVENT_MAP(Control, COleControl)
    EVENT_STOCK_CLICK()
    EVENT_STOCK_MOUSEDOWN()
END_EVENT_MAP()

struct Tests {
    static inline HWND host;
    static inline Control* released;

    static void Finish(Control* control) {
        if (control->m_bOpen) control->OnFrameClose();
        control->m_xOleInPlaceObject.InPlaceDeactivate();
        control->m_xOleObject.SetClientSite(nullptr);
        control->DestroyWindow();
        control->ExternalRelease();
        trace.Empty();
    }
    static HRESULT Verb(Control* control, Site& site, LONG verb) {
        return control->m_xOleObject.DoVerb(verb, nullptr, &site, 0, host, &site.position);
    }

    static void NewControl() {
        auto* control = new Control;
        int width = 0, height = 0;
        control->GetControlSize(&width, &height);
        CHECK(width == 100 && height == 50);
        CHECK(control->IsModified());
        CHECK(!control->WillAmbientsBeValidDuringLoad());
        // Without a container colours are those of a window, set by InitNew.
        CHECK(control->m_xPersistStreamInit.InitNew() == S_OK);
        CHECK(control->value == 42 && control->GetEnabled() && control->GetBorderStyle() == 0);
        CHECK(control->WillAmbientsBeValidDuringLoad());
        CHECK(control->SetControlSize(80, 40));
        control->GetControlSize(&width, &height);
        CHECK(width == 80 && height == 40);
        // The extent is written with the control.
        Bag bag;
        CHECK(control->m_xPersistPropertyBag.Save(&bag, TRUE, TRUE) == S_OK);
        CHECK(bag.names.Find("_Version ") >= 0 && bag.names.Find("_ExtentX ") >= 0 && bag.names.Find("_ExtentY ") >= 0);
        CHECK(bag.names.Find("_StockProps ") >= 0 && bag.names.Find("Text ") >= 0 && bag.names.Find("Value ") >= 0);
        CHECK(bag.names.Find("Font ") < 0);   // the class does not have the property
        CHECK(!control->IsModified());
        Finish(control);
        CHECK(Control::count == 0);
    }

    static void Persistence() {
        auto* first = new Control;
        first->m_xPersistStreamInit.InitNew();
        first->SetText(L"stored");
        first->SetBackColor(0x123456);
        first->SetBorderStyle(1);
        first->SetEnabled(FALSE);
        first->value = 11;
        first->SetControlSize(70, 30);
        CComPtr<IStream> stream;
        ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
        CHECK(first->m_xPersistStreamInit.Save(stream, FALSE) == S_OK);
        CHECK(first->m_xPersistStreamInit.IsDirty() == S_OK);   // the caller kept the dirty flag
        LARGE_INTEGER start{};
        stream->Seek(start, STREAM_SEEK_SET, nullptr);
        auto* second = new Control;
        CHECK(second->m_xPersistStreamInit.Load(stream) == S_OK);
        CHECK(second->m_xPersistStreamInit.IsDirty() == S_FALSE);
        CHECK(second->InternalGetText() == L"stored" && second->GetBackColor() == 0x123456);
        CHECK(second->GetBorderStyle() == 1 && !second->GetEnabled() && second->value == 11);
        CHECK(second->m_dwVersionLoaded == static_cast<DWORD>(MAKELONG(3, 2)));
        int width = 0, height = 0;
        second->GetControlSize(&width, &height);
        CHECK(width == 70 && height == 30);
        // A stream that ends too early resets the control.
        CComPtr<IStream> empty;
        ::CreateStreamOnHGlobal(nullptr, TRUE, &empty);
        CHECK(FAILED(second->m_xPersistStreamInit.Load(empty)));
        CHECK(second->value == 42);
        Finish(first);
        Finish(second);
    }

    static void Properties() {
        auto* control = new Control;
        control->m_xPersistStreamInit.InitNew();
        trace.Empty();
        NotifySink sink;
        CComPtr<IConnectionPoint> point;
        CComQIPtr<IConnectionPointContainer> points(control->GetInterface(&IID_IUnknown));
        CHECK(points->FindConnectionPoint(IID_IPropertyNotifySink, &point) == S_OK);
        DWORD cookie = 0;
        CHECK(point->Advise(&sink, &cookie) == S_OK);
        // The class has the Text property, but not Caption, which is the same text.
        control->SetText(L"abc");
        TRACED("request -517; text; changed -517");
        control->SetText(L"abc");
        TRACED("");
        sink.allow = false;
        SCODE code = 0;
        try {
            control->SetBorderStyle(1);
        } catch (COleDispatchException* error) {
            code = error->m_scError;
            error->Delete();
        }
        CHECK(code == CTL_E_SETNOTPERMITTED && control->GetBorderStyle() == 0);
        TRACED("request -504");
        code = 0;
        try {
            control->SetAppearance(2);
        } catch (COleDispatchException* error) {
            code = error->m_scError;
            error->Delete();
        }
        CHECK(code == CTL_E_INVALIDPROPERTYVALUE);
        TRACED("");
        point->Unadvise(cookie);
        point.Release();
        points.Release();
        Finish(control);
    }

    static void Windowed() {
        Site site(host);
        site.level = Site::Plain;
        auto* control = new Control;
        control->m_xOleObject.SetClientSite(&site);
        CHECK(control->GetClientSite() == &site);
        CHECK(Verb(control, site, OLEIVERB_INPLACEACTIVATE) == S_OK);
        TRACED("activate; show");
        CHECK(control->m_bInPlaceActive && !control->m_bUIActive && control->m_hWnd);
        CHECK(::IsChild(host, control->m_hWnd));
        CRect rect;
        CHECK(control->GetRectInContainer(rect) && rect == CRect(site.position));
        CHECK(Verb(control, site, OLEIVERB_UIACTIVATE) == S_OK);
        CHECK(control->m_bUIActive);
        CHECK(trace.Find("ui activate; active object 1") >= 0);
        trace.Empty();

        // The frame belongs to the properties, the enabled state to the window.
        control->SetBorderStyle(1);
        control->SetAppearance(1);
        CHECK((control->GetStyle() & WS_BORDER) && (control->GetExStyle() & WS_EX_CLIENTEDGE));
        control->SetBorderStyle(0);
        CHECK(!(control->GetStyle() & WS_BORDER));
        trace.Empty();
        control->SetEnabled(FALSE);   // a disabled control is not UI active
        CHECK(!::IsWindowEnabled(control->m_hWnd) && !control->m_bUIActive && control->m_bInPlaceActive);
        CHECK(trace.Find("active object 0; ui deactivate") >= 0);
        control->SetEnabled(TRUE);
        trace.Empty();

        // The size is the decision of the container.
        control->SetControlSize(50, 40);
        TRACED("position 10,12,60,52");
        const RECT moved{20, 25, 80, 65};
        CHECK(control->m_xOleInPlaceObject.SetObjectRects(&moved, nullptr) == S_OK);
        CHECK(control->GetRectInContainer(rect) && rect == CRect(moved));

        control->PreModalDialog(host);
        CHECK(::IsWindowEnabled(host));   // the frame takes care of its windows
        control->PostModalDialog(host);
        TRACED("modeless 0; modeless 1");
        CHECK(control->m_xOleInPlaceObject.InPlaceDeactivate() == S_OK);
        TRACED("deactivate");
        CHECK(!control->m_bInPlaceActive && control->m_hWnd && !control->IsWindowVisible());
        control->PreModalDialog(host);
        CHECK(!::IsWindowEnabled(host));
        control->PostModalDialog(host);
        CHECK(::IsWindowEnabled(host));
        Finish(control);
        CHECK(site.refs == 1 && site.frame.refs == 1 && Control::count == 0);
    }

    static void Windowless() {
        Site site(host);
        auto* control = new Control;
        control->flags = COleControl::windowlessActivate;
        control->m_xOleObject.SetClientSite(&site);
        CHECK(Verb(control, site, OLEIVERB_INPLACEACTIVATE) == S_OK);
        TRACED("activate windowless1; show");
        CHECK(control->m_bInPlaceSiteWndless && !control->m_hWnd);
        CRect rect;
        control->GetClientRect(rect);
        CHECK(rect == CRect(0, 0, 100, 60));
        const RECT part{1, 2, 11, 12};
        control->InvalidateControl(&part);
        TRACED("invalidate 11,14,21,24");
        control->SetCapture();
        TRACED("capture 1");
        // Positions of messages are those of the container.
        EventSink sink;
        DWORD cookie = 0;
        control->GetConnectionHook(IID_Events)->Advise(&sink, &cookie);
        LRESULT result = 0;
        CHECK(control->m_xOleInPlaceObject.OnWindowMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(30, 40), &result) == S_OK);
        TRACED("focus 1; capture 1; event -605");
        CHECK(control->m_xOleInPlaceObject.OnWindowMessage(WM_LBUTTONUP, 0, MAKELPARAM(30, 40), &result) == S_OK);
        CHECK(trace.Find("event -600") >= 0);
        trace.Empty();
        HWND window = nullptr;
        CHECK(FAILED(control->m_xOleInPlaceObject.GetWindow(&window)));
        control->m_xOleInPlaceObject.InPlaceDeactivate();
        TRACED("deactivate");
        Finish(control);
        CHECK(site.refs == 1 && sink.refs == 1 && Control::count == 0);
    }

    static void ViewAndVerbs() {
        Site site(host);
        site.level = Site::Plain;
        auto* control = new Control;
        control->m_xOleObject.SetClientSite(&site);
        AdviseSink sink;
        CHECK(control->m_xViewObject.SetAdvise(DVASPECT_CONTENT, 0, &sink) == S_OK);
        control->InvalidateControl();
        TRACED("view changed");
        CDC memory;
        memory.CreateCompatibleDC(nullptr);
        const RECTL bounds{5, 6, 45, 36};
        CHECK(control->m_xViewObject.Draw(DVASPECT_CONTENT, -1, nullptr, nullptr, nullptr, memory.m_hDC, &bounds, nullptr, nullptr, 0) == S_OK);
        CHECK(control->drawn == CRect(5, 6, 45, 36));

        CHECK(Verb(control, site, OLEIVERB_PROPERTIES) == S_OK);
        TRACED("property frame");
        CHECK(Verb(control, site, -9) == E_NOTIMPL);
        TRACED("");
        CHECK(Verb(control, site, 55) == OLEOBJ_S_INVALIDVERB);   // runs the primary one
        CHECK(control->m_bUIActive);
        trace.Empty();
        // An active control paints itself.
        control->InvalidateControl();
        TRACED("");
        CHECK(Verb(control, site, OLEIVERB_HIDE) == S_OK);
        CHECK(!control->m_bInPlaceActive || !control->IsWindowVisible());
        control->m_xViewObject.SetAdvise(DVASPECT_CONTENT, 0, nullptr);
        Finish(control);
        CHECK(sink.refs == 1 && Control::count == 0);
    }

    static void Open() {
        Site site(host);
        site.level = Site::Plain;
        auto* control = new Control;
        control->m_xOleObject.SetClientSite(&site);
        CHECK(Verb(control, site, OLEIVERB_OPEN) == S_OK);
        CHECK(control->m_bOpen && control->m_pWndOpenFrame && !control->m_bInPlaceActive);
        CHECK(trace.Find("open window 1") >= 0);
        CHECK(Verb(control, site, OLEIVERB_UIACTIVATE) == OLE_E_NOT_INPLACEACTIVE);
        trace.Empty();
        HWND frame = ::GetAncestor(control->m_hWnd, GA_ROOT);
        CHECK(frame != host);
        control->OnFrameClose();
        // The control is no longer open when it is closed, and it keeps its window.
        CHECK(trace.Find("close open0; save") == 0 && trace.Find("open window 0") > 0);
        CHECK(!control->m_bOpen && control->m_hWnd && !control->IsWindowVisible());
        CHECK(!::IsChild(frame, control->m_hWnd));
        ::DestroyWindow(frame);
        Finish(control);
        CHECK(site.refs == 1 && Control::count == 0);
    }

    static void Ambients() {
        Site site(host);
        site.level = Site::Plain;
        site.backColor = 0x445566L;
        site.uiDead = true;
        auto* control = new Control;
        CHECK(control->m_xOleObject.SetClientSite(&site) == S_OK);
        CHECK(control->AmbientUIDead() && control->AmbientUserMode());
        control->m_xPersistStreamInit.InitNew();
        CHECK(control->GetBackColor() == 0x445566);
        CHECK(control->WillAmbientsBeValidDuringLoad());
        control->m_xOleObject.SetClientSite(&site);
        CHECK(!control->WillAmbientsBeValidDuringLoad());
        // A container in break mode gets no hit from the control.
        CHECK(Verb(control, site, OLEIVERB_INPLACEACTIVATE) == S_OK);
        CHECK(control->SendMessage(WM_NCHITTEST, 0, 0) == 0);
        Finish(control);
        CHECK(site.refs == 1);
    }

    // The program lets go of the control in one of its events.
    static void ReleasedInEvent() {
        Site site(host);
        site.level = Site::Plain;
        released = new Control;
        released->m_xOleObject.SetClientSite(&site);
        EventSink sink;
        DWORD cookie = 0;
        released->GetConnectionHook(IID_Events)->Advise(&sink, &cookie);
        CHECK(Verb(released, site, OLEIVERB_INPLACEACTIVATE) == S_OK);
        sink.handler = [] {
            if (Control* control = std::exchange(released, nullptr)) {
                control->ExternalRelease();
                CHECK(Control::count == 1);   // still busy with the message
            }
        };
        ::SendMessageW(released->m_hWnd, WM_LBUTTONDBLCLK, MK_LBUTTON, MAKELPARAM(5, 5));
        CHECK(released);   // no such event in this class
        ::SendMessageW(released->m_hWnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(5, 5));
        CHECK(!released && Control::count == 0 && site.refs == 1 && sink.refs == 1);
        trace.Empty();
    }

    static void Run() {
        host = ::CreateWindowW(L"STATIC", L"", WS_POPUP | WS_VISIBLE, 40, 40, 320, 320, nullptr, nullptr, nullptr, nullptr);
        NewControl();
        Persistence();
        Properties();
        Windowed();
        Windowless();
        ViewAndVerbs();
        Open();
        Ambients();
        ReleasedInEvent();
        ::DestroyWindow(host);
    }
};
} // namespace ole_control

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) || !AfxOleInit()) {
        std::puts("MFC does not start");
        ::TerminateProcess(::GetCurrentProcess(), 2);
    }
    ole_control::Tests::Run();
    std::puts(ole_control::failures ? "COleControl tests failed" : "COleControl tests passed");
    ::TerminateProcess(::GetCurrentProcess(), ole_control::failures ? 1 : 0);
}
