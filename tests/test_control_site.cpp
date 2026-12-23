// COleControlSite against a stand-in control that writes down every call.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <afxpriv2.h>
#include <atlcom.h>
#include <cstdio>
#include <string>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string calls;
void Note(const char* format, ...) {
    char text[200];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (!calls.empty()) calls += ' ';
    calls += text;
}
// Compares the calls since the last comparison.
#define CALLS(expected) do { if (calls != (expected)) { ++failures; \
    std::printf("FAIL line %d:\n  expected %s\n  received %s\n", __LINE__, expected, calls.c_str()); } calls.clear(); } while (0)

constexpr CLSID controlClass = {0x6a1f0c11, 0x51, 0x11, {1, 2, 3, 4, 5, 6, 7, 8}};
constexpr IID eventsId = {0x6a1f0c12, 0x51, 0x11, {1, 2, 3, 4, 5, 6, 7, 8}};
constexpr HRESULT Refused = E_FAIL;

struct Control final : IOleObject, IOleInPlaceObjectWindowless, IPersistStreamInit, IOleControl, IDispatch,
                       IProvideClassInfo2, IConnectionPointContainer, IConnectionPoint {
    explicit Control(bool hasWindow) : windowed(hasWindow) {}
    bool windowed;
    LONG refs = 1;
    HWND window = nullptr;
    SIZE extent{2540, 1270};
    HRESULT verb = S_OK, sizing = S_OK, put = S_OK, get = S_OK;
    ACCEL key{FALT, 'K', 1};
    HACCEL keys = ::CreateAcceleratorTableW(&key, 1);
    CComVariant value;
    CComPtr<IOleClientSite> client;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IOleObject) *out = static_cast<IOleObject*>(this);
        if (id == IID_IOleWindow || id == IID_IOleInPlaceObject || (!windowed && id == IID_IOleInPlaceObjectWindowless))
            *out = static_cast<IOleInPlaceObjectWindowless*>(this);
        if (id == IID_IPersistStreamInit) *out = static_cast<IPersistStreamInit*>(this);
        if (id == IID_IOleControl) *out = static_cast<IOleControl*>(this);
        if (id == IID_IDispatch) *out = static_cast<IDispatch*>(this);
        if (id == IID_IProvideClassInfo2) *out = static_cast<IProvideClassInfo2*>(this);
        if (id == IID_IConnectionPointContainer) *out = static_cast<IConnectionPointContainer*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }

    HRESULT STDMETHODCALLTYPE SetClientSite(IOleClientSite* site) override { client = site; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetClientSite(IOleClientSite** site) override { return client.CopyTo(site); }
    HRESULT STDMETHODCALLTYPE SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Close(DWORD) override { Note("Close"); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetMoniker(DWORD, IMoniker*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DoVerb(LONG id, MSG* message, IOleClientSite* site, LONG, HWND host, LPCRECT r) override {
        Note(message ? "verb%ld+msg" : "verb%ld", id);
        if (FAILED(verb)) return verb;
        CComQIPtr<IOleInPlaceSiteWindowless> place(site);
        if (id == OLEIVERB_INPLACEACTIVATE && windowed) {
            place->OnInPlaceActivate();
            window = ::CreateWindowW(L"STATIC", L"", WS_CHILD, r->left, r->top, r->right - r->left,
                                     r->bottom - r->top, host, nullptr, nullptr, nullptr);
        } else if (id == OLEIVERB_INPLACEACTIVATE) {
            BOOL noRedraw;
            place->OnInPlaceActivateEx(&noRedraw, ACTIVATE_WINDOWLESS);
        }
        if (window && id == OLEIVERB_SHOW) ::ShowWindow(window, SW_SHOW);
        if (window && id == OLEIVERB_HIDE) ::ShowWindow(window, SW_HIDE);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE EnumVerbs(IEnumOLEVERB**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Update() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE IsUpToDate() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID* id) override { *id = controlClass; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetUserType(DWORD, LPOLESTR*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetExtent(DWORD, SIZEL* size) override {
        Note("extent%ld,%ld", size->cx, size->cy);
        if (sizing == S_OK) extent = *size;
        return sizing;
    }
    HRESULT STDMETHODCALLTYPE GetExtent(DWORD, SIZEL* size) override { *size = extent; return S_OK; }
    HRESULT STDMETHODCALLTYPE Advise(IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMiscStatus(DWORD, DWORD* status) override { *status = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetWindow(HWND* out) override { *out = window; return window ? S_OK : E_FAIL; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InPlaceDeactivate() override {
        Note("deactivate");
        CComQIPtr<IOleInPlaceSite> place(client);
        if (place) place->OnInPlaceDeactivate();
        if (window) ::DestroyWindow(window);
        window = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE UIDeactivate() override { Note("uideactivate"); return S_OK; }
    HRESULT STDMETHODCALLTYPE SetObjectRects(LPCRECT r, LPCRECT clip) override {
        Note("rects%ld,%ld,%ld,%ld/%ld,%ld", r->left, r->top, r->right, r->bottom, clip->right, clip->bottom);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ReactivateAndUndo() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE OnWindowMessage(UINT, WPARAM, LPARAM, LRESULT*) override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE GetDropTarget(IDropTarget**) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override { return GetUserClassID(id); }
    HRESULT STDMETHODCALLTYPE IsDirty() override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE InitNew() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Load(IStream*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Save(IStream*, BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSizeMax(ULARGE_INTEGER*) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetControlInfo(CONTROLINFO* info) override {
        info->hAccel = keys;
        info->cAccel = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnMnemonic(MSG*) override { Note("mnemonic"); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnAmbientPropertyChange(DISPID id) override { Note("ambient%ld", id); return S_OK; }
    HRESULT STDMETHODCALLTYPE FreezeEvents(BOOL freeze) override { Note("freeze%d", freeze); return S_OK; }

    HRESULT STDMETHODCALLTYPE GetClassInfo(ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetGUID(DWORD kind, GUID* id) override {
        CHECK(kind == GUIDKIND_DEFAULT_SOURCE_DISP_IID);
        *id = eventsId;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE EnumConnectionPoints(IEnumConnectionPoints**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE FindConnectionPoint(REFIID id, IConnectionPoint** out) override {
        *out = id == eventsId ? static_cast<IConnectionPoint*>(this) : nullptr;
        if (!*out) return CONNECT_E_NOCONNECTION;
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetConnectionInterface(IID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetConnectionPointContainer(IConnectionPointContainer**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Advise(IUnknown*, DWORD* cookie) override { Note("advise"); *cookie = 71; return S_OK; }
    // Also IOleObject::Unadvise
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD cookie) override { Note("unadvise%lu", cookie); return S_OK; }
    HRESULT STDMETHODCALLTYPE EnumConnections(IEnumConnections**) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* args, VARIANT* result,
                                     EXCEPINFO* error, UINT*) override {
        if (flags & DISPATCH_PROPERTYGET) {
            if (SUCCEEDED(get)) ::VariantCopy(result, &value);
            return get;
        }
        CComVariant text;
        CHECK(args->cArgs == 1 && args->cNamedArgs == 1 && args->rgdispidNamedArgs[0] == DISPID_PROPERTYPUT);
        if (args->rgvarg[0].vt == VT_DISPATCH) text = L"object";
        else text.ChangeType(VT_BSTR, &args->rgvarg[0]);
        Note("%s%ld=%d:%ls", flags == DISPATCH_PROPERTYPUTREF ? "putref" : "put", id, args->rgvarg[0].vt,
             text.bstrVal ? text.bstrVal : L"");
        if (put == DISP_E_EXCEPTION) {
            error->wCode = 77;
            error->bstrDescription = ::SysAllocString(L"no");
        }
        return put;
    }
};

struct Factory final : IClassFactory {
    Control* object = nullptr;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** out) override { *out = this; return S_OK; }
    ULONG STDMETHODCALLTYPE AddRef() override { return 2; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown*, REFIID id, void** out) override {
        return object->QueryInterface(id, out);
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override { return S_OK; }
} factory;

struct Window : CWnd {
    explicit Window(const char* text) : name(text) {}
    const char* name;
    BOOL handles = FALSE;
    HRESULT answer = S_OK;
    void SetContainer(COleControlContainer* container) { m_pCtrlCont = container; }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code != CN_EVENT) return CWnd::OnCmdMsg(id, code, extra, info);
        auto* event = static_cast<AFX_EVENT*>(extra);
        Note("%s%u:%d,%ld,%d,%d", name, id, event->m_eventKind, event->m_dispid, event->m_nDSCState,
             event->m_nDSCReason);
        if (handles) event->m_hResult = answer;
        return handles;
    }
};

struct Site : COleControlSite {
    using COleControlSite::COleControlSite;
    using COleControlSite::ConnectSink;
    using COleControlSite::DisconnectSink;
    using COleControlSite::SetExtent;
    IOleClientSite* Client() { return &m_xOleClientSite; }
    IOleInPlaceSiteWindowless* Place() { return &m_xOleIPSite; }
    IOleControlSite* Controls() { return &m_xOleControlSite; }
    IDispatch* Ambient() { return &m_xAmbientProps; }
    IDispatch* Events() { return &m_xEventSink; }
    IPropertyNotifySink* Properties() { return &m_xPropertyNotifySink; }
    INotifyDBEvents* Data() { return &m_xNotifyDBEvents; }
    IRowsetNotify* Rows() { return &m_xRowsetNotify; }

    bool overriding = false;
    void MoveWindow(int x, int y, int cx, int cy) override {
        if (overriding) Note("move%d,%d,%d,%d", x, y, cx, cy);
        else COleControlSite::MoveWindow(x, y, cx, cy);
    }
    BOOL ShowWindow(int command) override {
        if (!overriding) return COleControlSite::ShowWindow(command);
        Note("show%d", command);
        return TRUE;
    }
    void InvokeHelperV(DISPID id, WORD flags, VARTYPE type, void* result, const BYTE* info, va_list args) override {
        if (overriding) Note("invoke%ld,%d,%d,%d", id, flags, type, info ? *info : -1);
        else COleControlSite::InvokeHelperV(id, flags, type, result, info, args);
    }
    CWnd* SetFocus() override {
        if (!overriding) return COleControlSite::SetFocus();
        Note("focus");
        return nullptr;
    }
    CWnd* SetFocus(LPMSG message) override { return COleControlSite::SetFocus(message); }
};

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

Site* Create(COleControlContainer& container, Control& control, CWnd& wrapper) {
    factory.object = &control;
    auto* site = new Site(&container);
    POINT origin{10, 20};
    SIZE size{60, 30};
    CHECK(site->CreateControl(&wrapper, controlClass, L"name", WS_CHILD | WS_VISIBLE | WS_DISABLED, &origin,
                              &size, 100, nullptr, FALSE, nullptr) == S_OK);
    CALLS("advise extent1588,794 verb-5 put-518=8:name put-514=11:0");
    return site;
}

void TestProperties(Site& site, Control& control, bool windowed) {
    site.SetProperty(5, VT_I4, 7L);
    site.SetProperty(5, VT_R4, 1.5f);
    site.SetProperty(5, VT_BSTR, static_cast<LPCWSTR>(nullptr));
    CALLS("put5=3:7 put5=4:1.5 put5=8:");
    site.SetProperty(5, VT_DISPATCH, static_cast<IDispatch*>(&control));
    site.SetProperty(5, VT_MFCFORCEPUTREF | VT_I4, 3L);
    CALLS("putref5=9:object putref5=3:3");
    control.value = 3L;
    CString text;
    BOOL flag = FALSE;
    double number = 0;
    site.GetProperty(5, VT_BSTR, &text);
    site.GetProperty(5, VT_BOOL, &flag);
    site.GetProperty(5, VT_R8, &number);
    CHECK(text == L"3" && flag == TRUE && number == 3);

    control.put = control.get = E_FAIL;
    long value = 4;
    CHECK(Throws<COleException>([&] { site.SetProperty(5, VT_I4, 1L); }));
    CHECK(Throws<COleException>([&] { site.GetProperty(5, VT_I4, &value); }) && value == 4);
    CHECK(!site.SafeSetProperty(5, VT_I4, 1L));
    CHECK(site.IsWindowEnabled());
    calls.clear();
    site.SetWindowText(L"both");
    CALLS("put-518=8:both put-517=8:both");
    control.put = DISP_E_EXCEPTION;
    try {
        site.SetProperty(5, VT_I4, 1L);
        CHECK(false);
    } catch (COleDispatchException* error) {
        CHECK(error->m_wCode == 77 && error->m_strDescription == L"no");
        error->Delete();
    }
    control.put = control.get = S_OK;
    calls.clear();
    CHECK(Throws<CInvalidArgException>([&] { site.SetWindowText(nullptr); }));

    control.value = L"title";
    site.GetWindowText(text);
    CHECK(text == L"title");
    control.value = false;
    CHECK(!site.IsWindowEnabled() && (site.GetStyle() & WS_DISABLED));
    CHECK(site.EnableWindow(TRUE));
    CALLS("put-514=11:-1");
    control.value = 1L;
    CHECK((site.GetStyle() & WS_BORDER) && !(site.GetStyle() & WS_DISABLED));
    CHECK(site.GetExStyle() == WS_EX_CLIENTEDGE);

    CHECK(site.ModifyStyle(0, WS_DISABLED | WS_TABSTOP | WS_CLIPSIBLINGS, 0));
    CALLS("put-514=11:0");
    CHECK(site.m_dwStyle == WS_TABSTOP);   // only the bits that matter to a dialog are kept
    CHECK(site.ModifyStyleEx(0, WS_EX_CLIENTEDGE, 0) == !windowed);
    CALLS("put-520=2:512");
    CHECK(site.ModifyStyleEx(0, WS_EX_TRANSPARENT, 0) && site.ModifyStyleEx(0, 0, 0) == !windowed);

    site.overriding = true;
    site.SafeSetProperty(5, VT_I2, 1);
    site.GetProperty(5, VT_I4, &value);
    CALLS("invoke5,4,0,2 invoke5,2,3,-1");
    site.overriding = false;
}

void TestWindow(Site& site, Control& control, Window& host, bool windowed) {
    auto& container = *site.m_pCtrlCont;
    site.MoveWindow(5, 6, 50, 40);
    CALLS("extent1323,1058 rects5,6,55,46/55,46");
    control.sizing = Refused;
    site.MoveWindow(1, 1, 96, 96);
    CALLS("extent2540,2540");
    CHECK(site.m_rect == CRect(5, 6, 55, 46) && !site.SetExtent());
    control.sizing = S_FALSE;   // the control keeps its size
    control.extent = {2540, 2540};
    site.SetExtent();
    CHECK(site.m_rect.Width() == site.m_rect.Height());
    control.sizing = S_OK;
    site.m_rect.SetRect(5, 6, 55, 46);
    calls.clear();

    site.overriding = true;
    CHECK(site.SetWindowPos(nullptr, 1, 2, 3, 4, SWP_NOMOVE | SWP_SHOWWINDOW) == windowed);
    CHECK(site.SetWindowPos(nullptr, 1, 2, 3, 4, SWP_NOSIZE | SWP_HIDEWINDOW) == windowed);
    CHECK(site.SetWindowPos(&CWnd::wndTop, 1, 2, 3, 4, SWP_NOSIZE | SWP_NOMOVE) == windowed);
    CALLS("move5,6,3,4 show5 show0 move1,2,50,40");
    site.SendMnemonic(nullptr);
    CALLS("focus mnemonic");
    site.overriding = false;

    CHECK(!site.ShowWindow(SW_SHOW) && site.ShowWindow(SW_SHOWNOACTIVATE) == windowed);
    CHECK(site.ShowWindow(SW_MINIMIZE) == windowed && site.ShowWindow(SW_HIDE) == windowed);
    CALLS("verb-1 verb-1 verb-3");

    ::SetFocus(host.m_hWnd);
    container.m_pSiteFocus = nullptr;
    MSG message{};
    CHECK(site.SetFocus() == &host && container.m_pSiteFocus == &site);
    site.SetFocus(&message);
    site.m_dwMiscStatus = OLEMISC_INVISIBLEATRUNTIME;
    site.SetFocus();
    CALLS("verb-4 verb-4+msg");

    site.m_dwMiscStatus = 0;
    site.SetDefaultButton(TRUE);
    CHECK(!site.IsDefaultButton() && !site.GetDefBtnCode());
    site.m_dwMiscStatus = OLEMISC_ACTSLIKEBUTTON;
    CHECK(site.GetDefBtnCode() == DLGC_UNDEFPUSHBUTTON);
    site.SetDefaultButton(TRUE);
    site.SetDefaultButton(TRUE);
    CHECK(site.IsDefaultButton() && site.GetDefBtnCode() == DLGC_DEFPUSHBUTTON);
    site.SetDefaultButton(FALSE);
    CALLS("ambient-713 ambient-713");
    site.m_dwMiscStatus = 0;

    message.message = WM_SYSCHAR;
    message.wParam = 'K';
    CHECK(site.Controls()->OnControlInfoChanged() == S_OK && site.IsMatchingMnemonic(&message));
    message.message = WM_CHAR;
    CHECK(!site.IsMatchingMnemonic(&message));
    site.FreezeEvents(TRUE);
    CALLS("freeze1");
}

void TestInPlaceSite(Site& site, Window& host) {
    auto& container = *site.m_pCtrlCont;
    auto* place = site.Place();
    site.m_rect.SetRect(10, 20, 70, 50);
    CHECK(place->CanInPlaceActivate() == S_OK && place->CanWindowlessActivate() == S_OK);
    CHECK(place->OnUIActivate() == S_OK && container.m_pSiteUIActive == &site);
    CHECK(place->OnUIDeactivate(FALSE) == S_OK && !container.m_pSiteUIActive);
    CHECK(place->DeactivateAndUndo() == S_OK);
    CALLS("uideactivate");
    CHECK(place->GetCapture() == S_FALSE && place->SetCapture(TRUE) == S_OK && place->GetCapture() == S_OK);
    CHECK(::GetCapture() == host.m_hWnd);
    CHECK(place->SetCapture(FALSE) == S_OK && !container.m_pSiteCapture && !::GetCapture());
    CHECK(place->SetFocus(TRUE) == S_OK && container.m_pSiteFocus == &site);
    CHECK(place->SetFocus(FALSE) == S_OK && !container.m_pSiteFocus && ::GetFocus() == host.m_hWnd);
    CHECK(place->Scroll({1, 1}) == S_FALSE && place->ScrollRect(1, 1, nullptr, nullptr) == E_NOTIMPL);
    CHECK(place->AdjustRect(nullptr) == E_NOTIMPL && place->GetFocus() == E_NOTIMPL);

    RECT area{}, clip{};
    auto invalid = [&](RECT expected) {
        ::GetUpdateRect(host.m_hWnd, &area, FALSE);
        ::ValidateRect(host.m_hWnd, nullptr);
        return ::EqualRect(&area, &expected);
    };
    invalid({});
    const RECT part{15, 25, 90, 30}, outside{100, 100, 120, 120};
    CHECK(place->InvalidateRect(nullptr, FALSE) == S_OK && invalid({10, 20, 70, 50}));
    CHECK(place->InvalidateRect(&part, FALSE) == S_OK && invalid({15, 25, 70, 30}));
    CHECK(place->InvalidateRect(&outside, FALSE) == S_OK && invalid({}));
    HRGN region = ::CreateRectRgn(15, 25, 30, 40);
    CHECK(place->InvalidateRgn(region, FALSE) == S_OK && invalid({15, 25, 30, 40}));
    ::SetRectRgn(region, 0, 0, 30, 40);
    CHECK(place->InvalidateRgn(region, FALSE) == S_OK && invalid({10, 20, 70, 50}));
    ::DeleteObject(region);

    HDC dc = nullptr, second = nullptr;
    CHECK(place->GetDC(&part, 0, &dc) == S_OK && ::GetClipBox(dc, &clip) == SIMPLEREGION);
    CHECK(clip.left == 15 && clip.right == 70 && clip.bottom == 30);
    CHECK(place->GetDC(nullptr, 0, &second) == E_FAIL && !second);
    CHECK(place->ReleaseDC(dc) == S_OK);
    const RECT position{11, 22, 61, 52};
    CHECK(place->OnPosRectChange(&position) == S_OK && ::EqualRect(&site.m_rect, &position));
    CALLS("rects11,22,61,52/300,200");
}

void TestOtherSites(Site& site) {
    IMoniker* moniker = nullptr;
    CHECK(site.Client()->SaveObject() == E_NOTIMPL && site.Client()->GetMoniker(1, 1, &moniker) == E_NOTIMPL);
    CHECK(site.Client()->ShowObject() == S_OK && site.Client()->OnShowWindow(TRUE) == S_OK);
    CHECK(site.Client()->RequestNewObjectLayout() == E_NOTIMPL);
    auto* controls = site.Controls();
    CHECK(controls->LockInPlaceActive(TRUE) == E_NOTIMPL && controls->ShowPropertyFrame() == E_NOTIMPL);
    CHECK(controls->OnFocus(TRUE) == S_OK && controls->TranslateAccelerator(nullptr, 0) == E_NOTIMPL);
    POINTL himetric{2540, 1270};
    POINTF pixels{};
    CHECK(controls->TransformCoords(&himetric, &pixels, XFORMCOORDS_SIZE) == E_INVALIDARG);
    CHECK(controls->TransformCoords(&himetric, &pixels, XFORMCOORDS_HIMETRICTOCONTAINER) == E_INVALIDARG);
    CHECK(controls->TransformCoords(&himetric, &pixels, XFORMCOORDS_SIZE | XFORMCOORDS_HIMETRICTOCONTAINER) == S_OK);
    CHECK(pixels.x == 2 * pixels.y && pixels.x > 0);
    himetric = {};
    CHECK(controls->TransformCoords(&himetric, &pixels, XFORMCOORDS_POSITION | XFORMCOORDS_CONTAINERTOHIMETRIC) == S_OK);
    CHECK(himetric.x == 2540 && himetric.y == 1270);

    DISPPARAMS none{};
    CComVariant value;
    CHECK(site.Ambient()->Invoke(DISPID_AMBIENT_USERMODE, IID_NULL, 0, DISPATCH_PROPERTYGET, &none, &value,
                                 nullptr, nullptr) == S_OK && value.vt == VT_BOOL && value.boolVal);
    CHECK(site.Ambient()->Invoke(12345, IID_NULL, 0, DISPATCH_PROPERTYGET, &none, &value, nullptr, nullptr) ==
          DISP_E_MEMBERNOTFOUND);
    UINT count = 0;
    CHECK(site.Ambient()->GetTypeInfoCount(&count) == E_NOTIMPL && site.Events()->GetTypeInfoCount(&count) == E_NOTIMPL);
}

void TestEvents(Site& site, Control& control, Window& host, Window& wrapper) {
    DISPPARAMS none{};
    CHECK(site.Events()->Invoke(12, IID_NULL, 0, DISPATCH_METHOD, &none, nullptr, nullptr, nullptr) == S_OK);
    CALLS("wrapper100:0,12,0,0 host100:0,12,0,0");
    wrapper.handles = TRUE;
    wrapper.answer = S_FALSE;
    CHECK(site.Events()->Invoke(12, IID_NULL, 0, DISPATCH_METHOD, &none, nullptr, nullptr, nullptr) == S_FALSE);
    CHECK(site.Properties()->OnRequestEdit(3) == S_FALSE && site.Properties()->OnChanged(3) == S_FALSE);
    CALLS("wrapper100:0,12,0,0 wrapper100:1,3,0,0 wrapper100:2,3,0,0");
    wrapper.handles = FALSE;
    site.m_defdispid = 3;
    control.value = 8L;
    CHECK(site.Properties()->OnChanged(3) == S_OK && site.m_bIsDirty && site.m_varResult.lVal == 8);
    site.m_bIgnoreNotify = TRUE;
    calls.clear();
    CHECK(site.Properties()->OnChanged(3) == S_OK && site.Properties()->OnRequestEdit(3) == S_OK);
    CALLS("");
    site.m_bIgnoreNotify = FALSE;

    host.handles = wrapper.handles = TRUE;
    DBNOTIFYREASON reasons[2]{};
    reasons[0].dwReason = DBREASON_REMOVEDFROMCURSOR;   // has no counterpart
    reasons[1].dwReason = DBREASON_DELETED;
    auto* data = site.Data();
    CHECK(data->OKToDo(DBEVENT_CURRENT_ROW_CHANGED, 2, reasons) == S_OK);   // S_FALSE is no veto
    CHECK(data->DidEvent(DBEVENT_METADATA_CHANGED, 2, reasons) == S_OK);
    CALLS("wrapper100:3,-1,1,3");
    wrapper.answer = E_ABORT;
    reasons[0].dwReason = DBREASON_MOVE;
    CHECK(data->AboutToDo(DBEVENT_CURRENT_ROW_DATA_CHANGED, 1, reasons) == E_ABORT);
    CHECK(data->Cancelled(1, 1, reasons) == E_ABORT && data->SyncBefore(1, 1, reasons) == E_ABORT);
    CHECK(data->FailedToDo(1, 1, reasons) == E_ABORT && data->SyncAfter(1, 1, reasons) == E_ABORT);
    CALLS("wrapper100:3,-1,4,7 wrapper100:3,-1,2,7 wrapper100:3,-1,3,7 wrapper100:3,-1,5,7 wrapper100:3,-1,6,7");
    CHECK(site.Rows()->OnFieldChange(nullptr, 1, 0, nullptr, ::DBREASON_COLUMN_SET, DBEVENTPHASE_ABOUTTODO, FALSE) == E_ABORT);
    CHECK(site.Rows()->OnFieldChange(nullptr, 1, 0, nullptr, ::DBREASON_COLUMN_SET, DBEVENTPHASE_DIDEVENT, FALSE) == S_OK);
    CHECK(site.Rows()->OnRowChange(nullptr, 0, nullptr, DBREASON_ROW_DELETE, DBEVENTPHASE_OKTODO, FALSE) == S_OK);
    CALLS("wrapper100:3,-1,4,6");
    host.handles = wrapper.handles = FALSE;

    IID id{};
    CHECK(site.GetEventIID(&id) && id == eventsId && site.m_iidEvents == eventsId);
    CHECK(site.ConnectSink(eventsId, site.Events()) == 71 && !site.ConnectSink(IID_IViewObject, site.Events()));
    site.DisconnectSink(eventsId, 5);
    site.DisconnectSink(eventsId, 0);
    CALLS("advise unadvise5");
}

void Run() {
    Window host("host");
    host.CreateEx(0, AfxRegisterWndClass(0), L"", WS_POPUP | WS_VISIBLE, 0, 0, 300, 200, nullptr, nullptr);
    COleControlContainer container(&host);
    host.SetContainer(&container);
    for (bool windowed : {true, false}) {
        Control control(windowed);
        Window wrapper("wrapper");
        auto* site = Create(container, control, wrapper);
        CHECK(!site->m_bIsWindowless == windowed && wrapper.m_hWnd == control.window);
        CHECK(site->GetDlgCtrlID() == 100 && site->SetDlgCtrlID(5) == 100 && site->SetDlgCtrlID(100) == 5);
        TestOtherSites(*site);
        TestProperties(*site, control, windowed);
        TestWindow(*site, control, host, windowed);
        TestInPlaceSite(*site, host);
        TestEvents(*site, control, host, wrapper);
        CHECK(site->DestroyControl());   // deletes the site
        CALLS("verb-3 unadvise71 deactivate Close");
        CHECK(control.refs == 1 && !wrapper.m_hWnd);
        ::DestroyAcceleratorTable(control.keys);
        container.m_pSiteFocus = nullptr;
    }
    Site empty(&container);
    CHECK(Throws<CInvalidArgException>([&] { empty.DoVerb(OLEIVERB_SHOW, nullptr); }));
    CHECK(empty.SafeSetProperty(5, VT_I4, 1L) && !empty.GetStyle() && !empty.IsWindowEnabled());
    host.SetContainer(nullptr);
    host.DestroyWindow();
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr))) return 2;
    AfxEnableControlContainer();
    DWORD cookie = 0;
    CHECK(SUCCEEDED(::CoRegisterClassObject(controlClass, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie)));
    Run();
    if (!failures) std::puts("control site tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
