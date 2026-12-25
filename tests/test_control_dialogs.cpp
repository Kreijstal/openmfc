// ActiveX controls in dialogs: templates and DLGINIT data, the order of all
// controls, the keyboard, controls without windows, and functions of CWnd that
// have to work with controls too.
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <afxpriv.h>
#include <atlcom.h>
#include <olectl.h>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

using Bytes = std::vector<BYTE>;

// ---- A small control ----

enum Kind { Plain, Button, Label, Windowless, Licensed, Broken, Kinds };
constexpr DWORD status[Kinds] = {0, OLEMISC_ACTSLIKEBUTTON, OLEMISC_ACTSLIKELABEL, 0, 0, 0};
int alive = 0;
CString license;

CLSID ClassOf(int kind) { return {0x5a1f0e00u + kind, 0x51, 0x12, {1, 2, 3, 4, 5, 6, 7, 8}}; }

struct Control final : IOleObject, IOleInPlaceObjectWindowless, IPersistStreamInit, IOleControl, IDispatch,
                       IViewObject, IOleInPlaceActiveObject {
    explicit Control(Kind type) : kind(type) {
        ++alive;
        properties[DISPID_CAPTION] = L"";
        properties[DISPID_ENABLED] = true;
        properties[DISPID_VALUE] = 0L;
        // Alt and the first letter of the kind
        ACCEL key = {FALT, WORD("pblwxx"[kind]), 1};
        keys = ::CreateAcceleratorTable(&key, 1);
    }
    ~Control() {
        ::DestroyAcceleratorTable(keys);
        --alive;
    }
    const Kind kind;
    LONG references = 0;
    HWND window = nullptr;
    HACCEL keys;
    SIZE extent = {1000, 1000};
    CComPtr<IOleClientSite> client;
    std::map<DISPID, CComVariant> properties;
    Bytes state;
    BOOL initialized = FALSE, active = FALSE, placed = FALSE;
    int frozen = 0, clicks = 0, mnemonics = 0, painted = 0, ambientChanges = 0;
    UINT lastMessage = 0;

    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IOleObject) *out = static_cast<IOleObject*>(this);
        else if (id == IID_IOleWindow || id == IID_IOleInPlaceObject || (kind == Windowless && id == IID_IOleInPlaceObjectWindowless))
            *out = static_cast<IOleInPlaceObjectWindowless*>(this);
        else if (id == IID_IPersistStreamInit) *out = static_cast<IPersistStreamInit*>(this);
        else if (id == IID_IOleControl) *out = static_cast<IOleControl*>(this);
        else if (id == IID_IDispatch) *out = static_cast<IDispatch*>(this);
        else if (id == IID_IViewObject) *out = static_cast<IViewObject*>(this);
        else if (id == IID_IOleInPlaceActiveObject) *out = static_cast<IOleInPlaceActiveObject*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override {
        const ULONG left = --references;
        if (!left) delete this;
        return left;
    }

    // IOleObject
    STDMETHODIMP SetClientSite(IOleClientSite* site) override { client = site; return S_OK; }
    STDMETHODIMP GetClientSite(IOleClientSite** site) override { return client.CopyTo(site); }
    STDMETHODIMP SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    STDMETHODIMP Close(DWORD) override { return S_OK; }
    STDMETHODIMP SetMoniker(DWORD, IMoniker*) override { return E_NOTIMPL; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    STDMETHODIMP InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    STDMETHODIMP DoVerb(LONG verb, MSG*, IOleClientSite* site, LONG, HWND parent, LPCRECT r) override {
        CComQIPtr<IOleInPlaceSiteWindowless> place(site);
        if (!place) return E_FAIL;
        if (!placed && verb != OLEIVERB_HIDE) {
            placed = TRUE;
            if (kind == Windowless) {
                BOOL noRedraw = FALSE;
                place->OnInPlaceActivateEx(&noRedraw, ACTIVATE_WINDOWLESS);
            } else {
                place->OnInPlaceActivate();
                window = ::CreateWindow(L"STATIC", L"", WS_CHILD | WS_VISIBLE, r->left, r->top, r->right - r->left,
                                        r->bottom - r->top, parent, nullptr, nullptr, nullptr);
            }
        }
        if (verb == OLEIVERB_UIACTIVATE) {
            if (!active) {
                active = TRUE;
                place->OnUIActivate();
                CComPtr<IOleInPlaceFrame> frame;
                CComPtr<IOleInPlaceUIWindow> document;
                RECT position, clip;
                OLEINPLACEFRAMEINFO info = {sizeof(info)};
                if (SUCCEEDED(place->GetWindowContext(&frame, &document, &position, &clip, &info)) && frame)
                    frame->SetActiveObject(this, L"control");
            }
            if (window) ::SetFocus(window);
            else place->SetFocus(TRUE);
        }
        if (window && verb == OLEIVERB_HIDE) ::ShowWindow(window, SW_HIDE);
        if (window && verb == OLEIVERB_SHOW) ::ShowWindow(window, SW_SHOW);
        return S_OK;
    }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB**) override { return E_NOTIMPL; }
    STDMETHODIMP Update() override { return S_OK; }
    STDMETHODIMP IsUpToDate() override { return S_OK; }
    STDMETHODIMP GetUserClassID(CLSID* id) override { *id = ClassOf(kind); return S_OK; }
    STDMETHODIMP GetUserType(DWORD, LPOLESTR*) override { return E_NOTIMPL; }
    STDMETHODIMP SetExtent(DWORD, SIZEL* size) override { extent = *size; return S_OK; }
    STDMETHODIMP GetExtent(DWORD, SIZEL* size) override { *size = extent; return S_OK; }
    STDMETHODIMP Advise(IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unadvise(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* result) override { *result = status[kind]; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    // IOleInPlaceObjectWindowless
    STDMETHODIMP GetWindow(HWND* out) override { *out = window; return window ? S_OK : E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    STDMETHODIMP InPlaceDeactivate() override {
        UIDeactivate();
        if (!placed) return S_OK;
        placed = FALSE;
        const HWND old = window;
        window = nullptr;
        if (old) ::DestroyWindow(old);
        CComQIPtr<IOleInPlaceSite> place(client);
        if (place) place->OnInPlaceDeactivate();
        return S_OK;
    }
    STDMETHODIMP UIDeactivate() override {
        if (!active) return S_OK;
        active = FALSE;
        CComQIPtr<IOleInPlaceSite> place(client);
        if (place) place->OnUIDeactivate(FALSE);
        return S_OK;
    }
    STDMETHODIMP SetObjectRects(LPCRECT r, LPCRECT) override {
        if (window) ::MoveWindow(window, r->left, r->top, r->right - r->left, r->bottom - r->top, TRUE);
        return S_OK;
    }
    STDMETHODIMP ReactivateAndUndo() override { return E_NOTIMPL; }
    STDMETHODIMP OnWindowMessage(UINT message, WPARAM, LPARAM, LRESULT* result) override {
        lastMessage = message;
        *result = 85;
        return S_OK;
    }
    STDMETHODIMP GetDropTarget(IDropTarget**) override { return E_NOTIMPL; }

    // IPersistStreamInit
    STDMETHODIMP GetClassID(CLSID* id) override { return GetUserClassID(id); }
    STDMETHODIMP IsDirty() override { return S_FALSE; }
    STDMETHODIMP InitNew() override { initialized = TRUE; return S_OK; }
    STDMETHODIMP Load(IStream* stream) override {
        state.assign(32, 0);
        ULONG read = 0;
        stream->Read(state.data(), 32, &read);
        state.resize(read);
        return kind == Broken ? E_FAIL : S_OK;
    }
    STDMETHODIMP Save(IStream*, BOOL) override { return E_NOTIMPL; }
    STDMETHODIMP GetSizeMax(ULARGE_INTEGER*) override { return E_NOTIMPL; }

    // IOleControl
    STDMETHODIMP GetControlInfo(CONTROLINFO* info) override {
        info->hAccel = keys;
        info->cAccel = 1;
        info->dwFlags = 0;
        return S_OK;
    }
    STDMETHODIMP OnMnemonic(MSG*) override { ++mnemonics; return S_OK; }
    STDMETHODIMP OnAmbientPropertyChange(DISPID) override { ++ambientChanges; return S_OK; }
    STDMETHODIMP FreezeEvents(BOOL freeze) override { frozen += freeze ? 1 : -1; return S_OK; }

    // IDispatch
    STDMETHODIMP GetTypeInfoCount(UINT*) override { return E_NOTIMPL; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return E_NOTIMPL; }
    STDMETHODIMP Invoke(DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* args, VARIANT* result, EXCEPINFO*, UINT*) override {
        if (id == DISPID_DOCLICK) {
            ++clicks;
            return S_OK;
        }
        const auto property = properties.find(id);
        if (property == properties.end()) return DISP_E_MEMBERNOTFOUND;
        if (flags & DISPATCH_PROPERTYGET) return ::VariantCopy(result, &property->second);
        return property->second.Copy(&args->rgvarg[0]);
    }

    // IViewObject
    STDMETHODIMP Draw(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, HDC dc, LPCRECTL, LPCRECTL,
                      BOOL(STDMETHODCALLTYPE*)(ULONG_PTR), ULONG_PTR) override {
        if (dc) ++painted;
        return S_OK;
    }
    STDMETHODIMP GetColorSet(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, LOGPALETTE**) override { return E_NOTIMPL; }
    STDMETHODIMP Freeze(DWORD, LONG, void*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unfreeze(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP SetAdvise(DWORD, DWORD, IAdviseSink*) override { return E_NOTIMPL; }
    STDMETHODIMP GetAdvise(DWORD*, DWORD*, IAdviseSink**) override { return E_NOTIMPL; }

    // IOleInPlaceActiveObject
    STDMETHODIMP TranslateAccelerator(MSG*) override { return S_FALSE; }
    STDMETHODIMP OnFrameWindowActivate(BOOL) override { return S_OK; }
    STDMETHODIMP OnDocWindowActivate(BOOL) override { return S_OK; }
    STDMETHODIMP ResizeBorder(LPCRECT, IOleInPlaceUIWindow*, BOOL) override { return S_OK; }
    STDMETHODIMP EnableModeless(BOOL) override { return S_OK; }
};

struct Factory final : IClassFactory2 {
    Kind kind = Plain;
    STDMETHODIMP QueryInterface(REFIID, void** out) override { *out = this; return S_OK; }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP CreateInstance(IUnknown*, REFIID id, void** out) override {
        *out = nullptr;
        return kind == Licensed ? CLASS_E_NOTLICENSED : Create(id, out);
    }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
    STDMETHODIMP GetLicInfo(LICINFO*) override { return E_NOTIMPL; }
    STDMETHODIMP RequestLicKey(DWORD, BSTR*) override { return E_NOTIMPL; }
    STDMETHODIMP CreateInstanceLic(IUnknown*, IUnknown*, REFIID id, BSTR key, void** out) override {
        license = key;
        return Create(id, out);
    }
    HRESULT Create(REFIID id, void** out) const {
        CComPtr<IOleObject> control(new Control(kind));
        return control->QueryInterface(id, out);
    }
} factories[Kinds];

// ---- Templates ----

struct Template {
    Bytes bytes;
    Bytes data;   // DLGINIT
    WORD count = 0;

    Template() {
        Add(WORD(1)), Add(WORD(0xFFFF)), Add(DWORD(0)), Add(DWORD(0));
        Add(DWORD(WS_POPUP | WS_CAPTION | WS_VISIBLE));
        Add(count);
        for (WORD value : {0, 0, 200, 100, 0, 0, 0}) Add(value);   // place, menu, class, title
    }
    template<class T> static void Append(Bytes& target, T value) {
        const auto* start = reinterpret_cast<const BYTE*>(&value);
        target.insert(target.end(), start, start + sizeof(value));
    }
    template<class T> void Add(T value) { Append(bytes, value); }
    void AddText(const wchar_t* text) {
        do Add(*text);
        while (*text++);
    }
    Template& Item(const wchar_t* name, DWORD id, DWORD style, const wchar_t* text = L"", WORD atom = 0) {
        bytes.resize((bytes.size() + 3) & ~std::size_t(3));
        Add(DWORD(id + 1000)), Add(DWORD(0)), Add(DWORD(style | WS_CHILD | WS_VISIBLE));
        for (WORD value : {WORD(count * 20), WORD(0), WORD(18), WORD(10)}) Add(value);
        Add(id);
        if (atom) Add(WORD(0xFFFF)), Add(atom);
        else AddText(name);
        AddText(text);
        Add(WORD(0));
        ++count;
        std::memcpy(bytes.data() + 16, &count, sizeof(count));
        return *this;
    }
    Template& Ole(Kind kind, DWORD id, DWORD style, WORD message = WM_OCC_INITNEW, const Bytes& state = Bytes()) {
        wchar_t name[40];
        ::StringFromGUID2(ClassOf(kind), name, 40);
        Append(data, WORD(id)), Append(data, message), Append(data, DWORD(state.size()));
        data.insert(data.end(), state.begin(), state.end());
        return Item(name, id, style);
    }
    LPCDLGTEMPLATE Get() const { return reinterpret_cast<LPCDLGTEMPLATE>(bytes.data()); }
};

struct Manager : COccManager {
    // As for a dialog in resources: the windows are put between the controls.
    BOOL CreateDlgControls(CWnd* parent, void* data, _AFX_OCC_DIALOG_INFO* info) override;
    BOOL CreateDlgControls(CWnd* parent, LPCTSTR name, _AFX_OCC_DIALOG_INFO* info) override {
        return COccManager::CreateDlgControls(parent, name, info);
    }
} manager;

struct Dialog : CDialog {
    using CWnd::GetControlContainer;
    int ok = 0, cancel = 0;
    void OnOK() override { ++ok; }
    void OnCancel() override { ++cancel; }
    BOOL Open(Template& source) {
        Template::Append(source.data, WORD(0));
        return CreateIndirect(source.Get(), nullptr, source.data.data());
    }
    COleControlSite* Site(UINT id) { return GetControlContainer()->FindItem(id); }
    Control* At(UINT id) { return static_cast<Control*>(Site(id)->m_pObject); }
    void Focus(int id) {
        if (auto* site = Site(id)) site->SetFocus();
        else ::SetFocus(::GetDlgItem(m_hWnd, id));
    }
    int Focused() {
        const HWND focus = ::GetFocus();
        auto& list = GetControlContainer()->m_listSitesOrWnds;
        for (POSITION position = list.GetHeadPosition(); position;) {
            const auto* site = list.GetNext(position)->m_pSite;
            if (site && focus && site->m_hWnd == focus) return site->m_nID;
        }
        return focus && focus != m_hWnd ? ::GetDlgCtrlID(focus) : 0;
    }
    void Key(UINT message, WPARAM key) {
        MSG event = {::GetFocus(), message, key, 1};
        CHECK(IsDialogMessage(&event));
    }
    std::string Order() {
        std::string result;
        auto& list = GetControlContainer()->m_listSitesOrWnds;
        for (POSITION position = list.GetHeadPosition(); position;) {
            const auto* entry = list.GetNext(position);
            const int id = entry->m_pSite ? entry->m_pSite->GetDlgCtrlID() : ::GetDlgCtrlID(entry->m_hWnd);
            result += (entry->m_pSite ? "+" : "-") + std::to_string(id) + (entry->m_bAutoRadioButton ? "r" : "");
        }
        return result;
    }
};

BOOL Manager::CreateDlgControls(CWnd* parent, void* data, _AFX_OCC_DIALOG_INFO* info) {
    if (!COccManager::CreateDlgControls(parent, data, info)) return FALSE;
    auto* container = static_cast<Dialog*>(parent)->GetControlContainer();
    return !container || container->FillListSitesOrWnds(info);
}

// ---- Tests ----

void TestSplit() {
    Template plain;
    plain.Item(L"EDIT", 1, 0).Item(L"", 2, BS_AUTORADIOBUTTON, L"r", 0x80);
    _AFX_OCC_DIALOG_INFO info = {};
    CHECK(manager.PreCreateDialog(&info, plain.Get()) == plain.Get() && !info.m_pNewTemplate && info.m_cItems == 2);
    CHECK(info.m_pItemInfo[0].nId == 1 && !info.m_pItemInfo[0].bAutoRadioButton);
    CHECK(info.m_pItemInfo[1].nId == 2 && info.m_pItemInfo[1].bAutoRadioButton);
    manager.PostCreateDialog(&info);
    CHECK(!info.m_ppOleDlgItems && !info.m_pItemInfo);

    Template mixed;
    mixed.Item(L"EDIT", 1, 0).Ole(Plain, 2, 0).Item(L"STATIC", 3, 0);
    Template expected;
    expected.Item(L"EDIT", 1, 0);
    ++expected.count;                       // the place of the control stays empty
    expected.Item(L"STATIC", 3, 0);
    const WORD windows = 2;
    std::memcpy(expected.bytes.data() + 16, &windows, sizeof(windows));
    const DLGTEMPLATE* result = manager.PreCreateDialog(&info, mixed.Get());
    CHECK(result == info.m_pNewTemplate && result != mixed.Get() && info.m_cItems == 3);
    CHECK(!std::memcmp(result, expected.bytes.data(), expected.bytes.size()));
    CHECK(!info.m_ppOleDlgItems[0] && info.m_ppOleDlgItems[1] && !info.m_ppOleDlgItems[2]);
    CHECK(info.m_ppOleDlgItems[3] == reinterpret_cast<DLGITEMTEMPLATE*>(-1));
    manager.PostCreateDialog(&info);
    CHECK(!info.m_pNewTemplate);
}

void TestCreation() {
    {
        Template source;
        source.Item(L"EDIT", 101, WS_TABSTOP)
            .Ole(Plain, 102, WS_TABSTOP, WM_OCC_LOADFROMSTREAM, {0, 0, 0, 0, 1, 2, 3})
            .Ole(Windowless, 103, 0)
            .Item(L"", 104, BS_AUTORADIOBUTTON, L"r", 0x80)
            .Ole(Licensed, 105, 0, WM_OCC_INITNEW, {3, 0, 0, 0, 'k', 0, 'e', 0, 'y', 0});
        Dialog dialog;
        CHECK(dialog.Open(source) && alive == 3);
        CHECK(dialog.Order() == "-101+102+103-104r+105");
        CHECK(dialog.At(102)->state == Bytes({1, 2, 3}) && !dialog.At(102)->initialized);
        CHECK(dialog.At(103)->initialized && license == L"key");
        CHECK(!dialog.At(102)->frozen && !dialog.At(103)->frozen && !dialog.At(105)->frozen);
        CHECK(::GetWindow(::GetDlgItem(dialog, 101), GW_HWNDNEXT) == dialog.At(102)->window);
        CHECK(::GetWindow(dialog.At(102)->window, GW_HWNDNEXT) == ::GetDlgItem(dialog, 104));
        CHECK(::GetWindowContextHelpId(dialog.At(102)->window) == 1102);
        CHECK(dialog.Site(103)->m_bIsWindowless && dialog.GetControlContainer()->m_nWindowlessControls == 1);
        dialog.DestroyWindow();
        CHECK(alive == 0);
    }
    // A control that fails keeps the dialog from being created.
    const Bytes noKey(4), state = {0, 0, 0, 0, 9};
    for (int i = 0; i < 3; ++i) {
        Template source;
        source.Ole(Plain, 101, 0);
        if (i == 0) source.Ole(Licensed, 102, 0, WM_OCC_INITNEW, noKey);
        if (i == 1) source.Ole(Broken, 102, 0, WM_OCC_LOADFROMSTREAM, state);
        if (i == 2) Template::Append(source.data, WORD(7)), Template::Append(source.data, WORD(WM_OCC_INITNEW)),
                    Template::Append(source.data, DWORD(0));   // data without a control
        Dialog dialog;
        CHECK(!dialog.Open(source) && !dialog.m_hWnd && alive == 0);
    }
}

void TestKeyboard() {
    Template source;
    source.Item(L"EDIT", 101, WS_TABSTOP | WS_GROUP)
        .Ole(Button, 102, WS_TABSTOP | WS_GROUP)
        .Ole(Label, 103, WS_GROUP)
        .Ole(Plain, 104, WS_TABSTOP | WS_GROUP)
        .Item(L"", 105, BS_AUTORADIOBUTTON | WS_TABSTOP | WS_GROUP, L"one", 0x80)
        .Item(L"", 106, BS_AUTORADIOBUTTON, L"two", 0x80)
        .Item(L"", IDOK, BS_DEFPUSHBUTTON | WS_TABSTOP | WS_GROUP, L"ok", 0x80)
        .Ole(Button, IDCANCEL, WS_TABSTOP);
    Dialog dialog;
    CHECK(dialog.Open(source));
    dialog.SetActiveWindow();
    auto* button = dialog.At(102);
    const auto isDefault = [&](int id) {
        return (COccManager::GetDefBtnCode(dialog.GetDlgItem(id)) & DLGC_DEFPUSHBUTTON) != 0;
    };
    CHECK(isDefault(IDOK) && !isDefault(102));

    dialog.Focus(101);
    dialog.Key(WM_KEYDOWN, VK_TAB);
    CHECK(dialog.Focused() == 102 && button->active && isDefault(102) && !isDefault(IDOK));
    dialog.Key(WM_KEYDOWN, VK_RETURN);
    CHECK(button->clicks == 1 && dialog.ok == 0);
    dialog.Key(WM_KEYDOWN, VK_TAB);
    CHECK(dialog.Focused() == 104 && !button->active && isDefault(IDOK) && !isDefault(102));
    dialog.Key(WM_KEYDOWN, VK_RETURN);
    CHECK(dialog.ok == 1 && button->clicks == 1);
    dialog.Key(WM_KEYDOWN, VK_ESCAPE);
    CHECK(dialog.At(IDCANCEL)->clicks == 1 && dialog.cancel == 0);
    dialog.Key(WM_KEYDOWN, VK_TAB);
    CHECK(dialog.Focused() == 105 && !dialog.At(104)->active);
    dialog.Key(WM_KEYDOWN, VK_DOWN);
    CHECK(dialog.Focused() == 106 && dialog.IsDlgButtonChecked(106) && !dialog.IsDlgButtonChecked(105));

    dialog.Focus(101);
    dialog.Key(WM_SYSCHAR, 'b');
    CHECK(dialog.Focused() == 102 && button->mnemonics == 1);
    dialog.Key(WM_SYSCHAR, 'b');   // the next one with the same key
    CHECK(dialog.Focused() == IDCANCEL && dialog.At(IDCANCEL)->mnemonics == 1 && button->mnemonics == 1);
    dialog.Key(WM_SYSCHAR, 'l');   // a label leads to the control behind it
    CHECK(dialog.Focused() == 104 && dialog.At(104)->mnemonics == 1 && dialog.At(103)->mnemonics == 0);
    dialog.DestroyWindow();
    CHECK(alive == 0);
}

void TestItems() {
    Template source;
    source.Ole(Plain, 101, 0).Item(L"EDIT", 102, 0).Ole(Button, 103, 0).Ole(Button, 104, 0).Ole(Windowless, 105, 0);
    Dialog dialog;
    CHECK(dialog.Open(source));
    for (int id : {101, 102}) {
        BOOL translated = FALSE;
        CString text;
        wchar_t buffer[4] = L"";
        dialog.SetDlgItemInt(id, UINT(-12), TRUE);
        CHECK(int(dialog.GetDlgItemInt(id, &translated, TRUE)) == -12 && translated);
        dialog.SetDlgItemInt(id, UINT(-1), FALSE);
        CHECK(dialog.GetDlgItemInt(id, nullptr, FALSE) == UINT(-1));
        CHECK(dialog.GetDlgItemInt(id, nullptr, TRUE) == UINT(INT_MAX));
        dialog.SetDlgItemText(id, L"abcdef");
        CHECK(dialog.GetDlgItemInt(id, &translated) == 0 && !translated);
        CHECK(dialog.GetDlgItemText(id, text) == 6 && text == L"abcdef");
        CHECK(dialog.GetDlgItemText(id, buffer, 4) == 3 && !wcscmp(buffer, L"abc"));
    }
    CHECK(dialog.GetDlgItem(101)->GetSafeHwnd() == dialog.At(101)->window && !dialog.GetDlgItem(999));
    CHECK(!dialog.GetDlgItem(105) && dialog.GetOleControlSite(105));   // there is no window
    dialog.CheckRadioButton(103, 104, 104);
    CHECK(!dialog.IsDlgButtonChecked(103) && dialog.IsDlgButtonChecked(104));
    dialog.CheckDlgButton(103, 2);
    CHECK(dialog.IsDlgButtonChecked(103) == 2);

    // CWnd objects work with a control even if it has no window.
    CWnd wrapper;
    CHECK(wrapper.CreateControl(ClassOf(Windowless), L"name", WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(10, 60, 50, 90),
                                &dialog, 200));
    CString text;
    wrapper.GetWindowText(text);
    CHECK(text == L"name" && wrapper.GetWindowTextLength() == 4 && !wrapper.m_hWnd);
    wrapper.SetWindowText(L"new");
    CHECK(static_cast<Control*>(wrapper.GetControlSite()->m_pObject)->properties[DISPID_CAPTION] == CComVariant(L"new"));
    wrapper.EnableWindow(FALSE);
    CHECK(!wrapper.IsWindowEnabled());
    wrapper.EnableWindow(TRUE);
    CHECK(wrapper.IsWindowEnabled() && (wrapper.GetStyle() & WS_TABSTOP));
    wrapper.ModifyStyle(WS_TABSTOP, 0);
    CHECK(!(wrapper.GetStyle() & WS_TABSTOP));
    CHECK(wrapper.SetDlgCtrlID(201) == 200 && wrapper.GetDlgCtrlID() == 201);
    wrapper.MoveWindow(20, 60, 40, 30);
    CHECK(wrapper.GetControlSite()->m_rect.left == 20 && wrapper.GetControlSite()->m_rect.top == 60);
    CHECK(alive == 5 && wrapper.DestroyWindow() && alive == 4 && !wrapper.GetControlSite());
    dialog.DestroyWindow();
    CHECK(alive == 0);
}

void TestWindowless() {
    Template source;
    source.Item(L"EDIT", 101, WS_TABSTOP).Ole(Windowless, 102, 0).Ole(Plain, 103, 0).Ole(Button, 104, 0);
    Dialog dialog;
    CHECK(dialog.Open(source));
    dialog.SetActiveWindow();
    auto& container = *dialog.GetControlContainer();
    auto* control = dialog.At(102);
    const CPoint inside = dialog.Site(102)->m_rect.CenterPoint();

    container.m_pSiteFocus = nullptr;
    control->lastMessage = 0;
    CHECK(dialog.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(inside.x, inside.y)) == 85 && control->lastMessage == WM_MOUSEMOVE);
    control->lastMessage = 0;
    dialog.SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(inside.x, inside.y + 100));
    CHECK(control->lastMessage == 0);
    container.m_pSiteCapture = dialog.Site(102);
    dialog.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(inside.x, inside.y + 100));
    CHECK(control->lastMessage == WM_LBUTTONUP);
    container.m_pSiteCapture = nullptr;

    control->lastMessage = 0;
    dialog.SendMessage(WM_KEYDOWN, 'A', 1);
    CHECK(control->lastMessage == 0 && !container.HandleSetFocus());
    container.m_pSiteFocus = dialog.Site(102);
    CHECK(dialog.SendMessage(WM_KEYDOWN, 'A', 1) == 85 && control->lastMessage == WM_KEYDOWN && container.HandleSetFocus());
    LRESULT result = 1;
    CHECK(!container.HandleWindowlessMessage(WM_SYSCHAR, 'A', 1, &result) && result == 0);
    container.m_pSiteFocus = nullptr;

    CDC memory;
    memory.CreateCompatibleDC(nullptr);
    control->painted = 0;
    CHECK(container.OnPaint(&memory) && control->painted == 1 && dialog.At(103)->painted == 0);
    CRect old = dialog.Site(102)->m_rect;
    container.ScrollChildren(3, 4);
    CHECK(dialog.Site(102)->m_rect == old + CPoint(3, 4));

    // Ambient properties
    const auto ambient = [&](UINT id, DISPID property) {
        CComVariant value;
        CHECK(container.GetAmbientProp(dialog.Site(id), property, &value));
        return value;
    };
    CHECK(ambient(102, DISPID_AMBIENT_USERMODE) == CComVariant(true) && ambient(102, DISPID_AMBIENT_UIDEAD) == CComVariant(false));
    CHECK(ambient(102, DISPID_AMBIENT_SCALEUNITS) == CComVariant(L"pixels") && ambient(102, DISPID_AMBIENT_APPEARANCE).iVal == 1);
    CHECK(ambient(104, DISPID_AMBIENT_DISPLAYASDEFAULT) == CComVariant(false));
    COccManager::SetDefaultButton(dialog.GetDlgItem(104), TRUE);
    CHECK(ambient(104, DISPID_AMBIENT_DISPLAYASDEFAULT) == CComVariant(true) && dialog.At(104)->ambientChanges == 1);
    container.m_crBack = RGB(1, 2, 3);
    CHECK(ambient(102, DISPID_AMBIENT_BACKCOLOR).lVal == RGB(1, 2, 3));
    CFont font;
    LOGFONT description = {};
    description.lfHeight = -20;
    description.lfWeight = FW_BOLD;
    description.lfItalic = TRUE;
    wcscpy_s(description.lfFaceName, L"Arial");
    font.CreateFontIndirect(&description);
    container.CreateOleFont(&font);
    CComQIPtr<IFont> oleFont(ambient(102, DISPID_AMBIENT_FONT).pdispVal);
    BOOL italic = FALSE, bold = FALSE;
    CHECK(oleFont && SUCCEEDED(oleFont->get_Italic(&italic)) && italic && SUCCEEDED(oleFont->get_Bold(&bold)) && bold);
    CComVariant unknown;
    CHECK(!container.GetAmbientProp(dialog.Site(102), -999, &unknown));
    container.BroadcastAmbientPropertyChange(DISPID_AMBIENT_FONT);
    CHECK(control->ambientChanges == 1 && dialog.At(103)->ambientChanges == 1);

    // Only one control is active.
    container.OnUIActivate(dialog.Site(102));
    CHECK(container.m_pSiteUIActive == dialog.Site(102));
    dialog.Site(103)->SetFocus();
    CHECK(container.m_pSiteUIActive == dialog.Site(103) && dialog.At(103)->active);
    container.OnUIActivate(nullptr);
    CHECK(!container.m_pSiteUIActive && !dialog.At(103)->active);
    oleFont.Release();
    dialog.DestroyWindow();
    CHECK(alive == 0);
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && SUCCEEDED(::OleInitialize(nullptr)));
    AfxEnableControlContainer(&manager);
    for (int i = 0; i < Kinds; ++i) {
        DWORD cookie;
        factories[i].kind = Kind(i);
        CHECK(SUCCEEDED(::CoRegisterClassObject(ClassOf(i), &factories[i], CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie)));
    }
    TestSplit();
    TestCreation();
    TestKeyboard();
    TestItems();
    TestWindowless();
    if (failures) std::printf("ActiveX controls in dialogs: %d failures\n", failures);
    else std::printf("ActiveX controls in dialogs: ok\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
