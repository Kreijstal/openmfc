// COlePropertyPage as a property frame uses it: the page reads the properties of the objects through
// IDispatch, tells the site about changes, writes the changed ones with Apply and reports errors.
#include <afxwin.h>
#include <afxctl.h>
#include <afxdisp.h>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

static int g_failed, g_checks;
#define CHECK(e) do { ++g_checks; if (!(e)) { ++g_failed; printf("FAILED line %d: %s\n", __LINE__, #e); } } while (0)

CWinApp theApp;

// ---- the object with the properties ----
class Thing : public IDispatch {
    struct Point : IConnectionPoint {
        Thing* thing;
        STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
            if (iid != IID_IConnectionPoint) return thing->QueryInterface(iid, object);
            *object = this;
            AddRef();
            return S_OK;
        }
        STDMETHODIMP_(ULONG) AddRef() override { return thing->AddRef(); }
        STDMETHODIMP_(ULONG) Release() override { return thing->Release(); }
        STDMETHODIMP GetConnectionInterface(IID* iid) override { *iid = IID_IPropertyNotifySink; return S_OK; }
        STDMETHODIMP GetConnectionPointContainer(IConnectionPointContainer** container) override { *container = nullptr; return E_NOTIMPL; }
        STDMETHODIMP Advise(IUnknown* sink, DWORD* cookie) override {
            const HRESULT result = sink->QueryInterface(IID_IPropertyNotifySink, reinterpret_cast<void**>(&thing->sink));
            *cookie = 7;
            return result;
        }
        STDMETHODIMP Unadvise(DWORD cookie) override {
            CHECK(cookie == 7 && thing->sink);
            if (thing->sink) thing->sink->Release();
            thing->sink = nullptr;
            return S_OK;
        }
        STDMETHODIMP EnumConnections(IEnumConnections** all) override { *all = nullptr; return E_NOTIMPL; }
    } point;
    struct Container : IConnectionPointContainer {
        Thing* thing;
        STDMETHODIMP QueryInterface(REFIID iid, void** object) override { return thing->QueryInterface(iid, object); }
        STDMETHODIMP_(ULONG) AddRef() override { return thing->AddRef(); }
        STDMETHODIMP_(ULONG) Release() override { return thing->Release(); }
        STDMETHODIMP EnumConnectionPoints(IEnumConnectionPoints** all) override { *all = nullptr; return E_NOTIMPL; }
        STDMETHODIMP FindConnectionPoint(REFIID iid, IConnectionPoint** found) override {
            *found = nullptr;
            if (iid != IID_IPropertyNotifySink) return CONNECT_E_NOCONNECTION;
            *found = &thing->point;
            thing->AddRef();
            return S_OK;
        }
    } container;

public:
    Thing() { point.thing = container.thing = this; }

    void Set(const wchar_t* name, const COleVariant& value) {
        size_t i = 0;
        while (i < names.size() && names[i] != name) ++i;
        if (i == names.size()) { names.push_back(name); values.push_back(COleVariant()); }
        values[i] = value;
    }
    const VARIANT& Get(const wchar_t* name) const {
        size_t i = 0;
        while (names[i] != name) ++i;
        return values[i];
    }

    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid == IID_IUnknown || iid == IID_IDispatch) *object = static_cast<IDispatch*>(this);
        else if (iid == IID_IConnectionPointContainer) *object = &container;
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP GetTypeInfoCount(UINT* count) override { *count = 0; return S_OK; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo** info) override { *info = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR* name, UINT, LCID, DISPID* id) override {
        for (size_t i = 0; i < names.size(); ++i)
            if (names[i] == *name) { *id = static_cast<DISPID>(i + 1); return S_OK; }
        *id = DISPID_UNKNOWN;
        return DISP_E_UNKNOWNNAME;
    }
    STDMETHODIMP Invoke(DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* params, VARIANT* result, EXCEPINFO* info, UINT*) override {
        COleVariant& value = values[id - 1];
        if (flags & DISPATCH_PROPERTYGET) return ::VariantCopy(result, &value);
        ++puts;
        if (putResult == DISP_E_EXCEPTION) {
            std::memset(info, 0, sizeof(*info));
            info->scode = E_ACCESSDENIED;
            info->bstrDescription = ::SysAllocString(L"This is not allowed");
            return putResult;
        }
        if (FAILED(putResult)) return putResult;
        value = params->rgvarg[0];
        if (normalized) value = normalized;
        if (notifies && sink) sink->OnChanged(id);
        return S_OK;
    }

    long references = 1;
    int puts = 0;
    HRESULT putResult = S_OK;
    bool notifies = false;
    const wchar_t* normalized = nullptr;
    IPropertyNotifySink* sink = nullptr;

private:
    std::vector<std::wstring> names;
    std::vector<COleVariant> values;
};

// ---- the frame's side of the page ----
struct Site : IPropertyPageSite {
    long references = 1;
    std::vector<DWORD> status;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = iid == IID_IUnknown || iid == IID_IPropertyPageSite ? this : nullptr;
        if (*object) AddRef();
        return *object ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP OnStatusChange(DWORD flags) override { status.push_back(flags); return S_OK; }
    STDMETHODIMP GetLocaleID(LCID* locale) override { *locale = LOCALE_USER_DEFAULT; return S_OK; }
    STDMETHODIMP GetPageContainer(IUnknown** container) override { *container = nullptr; return E_NOTIMPL; }
    STDMETHODIMP TranslateAccelerator(MSG*) override { return S_FALSE; }
};

// ---- a dialog template in memory ----
class Template {
public:
    Template(short width, short height) {
        Add(DWORD(WS_CHILD)); Add(DWORD(0));
        words.insert(words.end(), {0, 0, 0, WORD(width), WORD(height), 0, 0, 0});
    }
    Template& Control(WORD type, WORD id, DWORD style, short y, const wchar_t* text) {
        if (words.size() & 1) words.push_back(0);
        Add(style | WS_CHILD | WS_VISIBLE); Add(DWORD(0));
        words.insert(words.end(), {5, WORD(y), 60, 12, id, 0xFFFF, type});
        do words.push_back(*text); while (*text++);
        words.push_back(0);
        ++words[4];
        return *this;
    }
    HGLOBAL Memory() const {
        HGLOBAL memory = ::GlobalAlloc(GMEM_MOVEABLE, words.size() * sizeof(WORD));
        std::memcpy(::GlobalLock(memory), words.data(), words.size() * sizeof(WORD));
        ::GlobalUnlock(memory);
        return memory;
    }
    void* Data() { return words.data(); }
    DWORD Size() const { return static_cast<DWORD>(words.size() * sizeof(WORD)); }

private:
    void Add(DWORD value) { words.push_back(LOWORD(value)); words.push_back(HIWORD(value)); }
    std::vector<WORD> words;
};

enum { kCaption = 101, kNumber, kCheck, kFirstRadio, kSecondRadio, kDialog = 200, kTitle = 300 };

static Template PageTemplate() {
    constexpr WORD kButtonClass = 0x80, kEditClass = 0x81;
    return Template(150, 100)
        .Control(kEditClass, kCaption, WS_TABSTOP | ES_AUTOHSCROLL, 5, L"")
        .Control(kEditClass, kNumber, WS_TABSTOP | ES_AUTOHSCROLL, 20, L"")
        .Control(kButtonClass, kCheck, BS_AUTO3STATE | WS_TABSTOP | WS_GROUP, 35, L"Check")
        .Control(kButtonClass, kFirstRadio, BS_AUTORADIOBUTTON | WS_TABSTOP | WS_GROUP, 50, L"First")
        .Control(kButtonClass, kSecondRadio, BS_AUTORADIOBUTTON, 65, L"Second");
}

static int g_pages;

class Page : public COlePropertyPage {
public:
    explicit Page(UINT dialog = 0, UINT caption = 0) : COlePropertyPage(dialog, caption), fromResource(dialog != 0) { ++g_pages; }
    ~Page() override { --g_pages; }

    void OnSetPageSite() override {
        if (fromResource) { COlePropertyPage::OnSetPageSite(); return; }
        SetPageName(L"Settings");
        SetDialogResource(PageTemplate().Memory());
    }
    void OnObjectsChanged() override { ++objectChanges; }
    BOOL OnHelp(LPCTSTR folder) override { helpFolder = folder; return TRUE; }
    BOOL OnEditProperty(DISPID id) override { return id == 5 || COlePropertyPage::OnEditProperty(id); }
    void DoDataExchange(CDataExchange* exchange) override {
        DDP_Text(exchange, kCaption, caption, L"Caption");
        DDX_Text(exchange, kCaption, caption);
        DDP_Text(exchange, kNumber, number, L"Number");
        DDX_Text(exchange, kNumber, number);
        DDP_Check(exchange, kCheck, check, L"Check");
        DDX_Check(exchange, kCheck, check);
        DDP_Radio(exchange, kFirstRadio, radio, L"Radio");
        DDX_Radio(exchange, kFirstRadio, radio);
        if (exchange->m_bSaveAndValidate) waiting = static_cast<int>(m_arrayDDP.GetSize());
        DDP_PostProcessing(exchange);
    }

    IPropertyPage2* Interface() {
        IPropertyPage2* page = nullptr;
        CHECK(ExternalQueryInterface(&IID_IPropertyPage2, reinterpret_cast<void**>(&page)) == S_OK);
        return page;
    }
    CString Text(int id) { CString text; GetDlgItemText(id, text); return text; }
    void Choose(int id) {
        CheckRadioButton(kFirstRadio, kSecondRadio, id);
        SendMessage(WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(::GetDlgItem(m_hWnd, id)));
    }

    CString caption, helpFolder;
    int number = 0, check = 0, radio = 0, objectChanges = 0, waiting = -1;
    bool fromResource;
};

// ---- message boxes ----
static CString g_boxTitle, g_boxText;
static LRESULT CALLBACK AnswerBoxes(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HCBT_ACTIVATE) {
        const HWND window = reinterpret_cast<HWND>(wParam);
        wchar_t type[20] = {};
        ::GetClassNameW(window, type, 20);
        if (!wcscmp(type, L"#32770") && ::GetDlgItem(window, 0xFFFF)) {
            wchar_t text[200] = {};
            ::GetWindowTextW(window, text, 200);
            g_boxTitle = text;
            ::GetDlgItemTextW(window, 0xFFFF, text, 200);
            g_boxText = text;
            // A box with a single OK button treats this as its answer.
            ::PostMessageW(window, WM_COMMAND, ::GetDlgItem(window, IDOK) ? IDOK : IDCANCEL, 0);
        }
    }
    return ::CallNextHookEx(nullptr, code, wParam, lParam);
}

// A page in a frame window with objects that have the four properties.
struct Fixture {
    Fixture() {
        for (Thing* thing : {&first, &second}) {
            thing->Set(L"Caption", COleVariant(L"hello"));
            thing->Set(L"Number", COleVariant(42L));
            thing->Set(L"Check", COleVariant(static_cast<short>(VARIANT_TRUE), VT_BOOL));
            thing->Set(L"Radio", COleVariant(static_cast<short>(1)));
        }
        frame.CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_POPUP, 0, 0, 400, 300, nullptr, nullptr);
        page = new Page;
        view = page->Interface();
        page->InternalRelease();
        CHECK(view->SetPageSite(&site) == S_OK);
    }
    ~Fixture() {
        view->Deactivate();
        view->SetObjects(0, nullptr);
        view->SetPageSite(nullptr);
        CHECK(view->Release() == 0 && g_pages == 0);
        CHECK(first.references == 1 && second.references == 1 && !first.sink && !second.sink && site.references == 1);
        frame.DestroyWindow();
    }
    void Show(ULONG count = 1) {
        IUnknown* objects[] = {&first, &second};
        CHECK(view->SetObjects(count, objects) == S_OK);
        if (!page->m_hWnd) CHECK(view->Activate(frame, CRect(10, 20, 210, 170), FALSE) == S_OK);
        site.status.clear();
    }

    Thing first, second;
    Site site;
    CWnd frame;
    Page* page;
    IPropertyPage2* view;
};

static void Layout() {
    Page page(1, 2);
    const auto start = reinterpret_cast<BYTE*>(static_cast<COlePropertyPage*>(&page));
    CHECK(reinterpret_cast<BYTE*>(&page.m_arrayDDP) - start == sizeof(CDialog) && page.m_arrayDDP.GetSize() == 0);
    CHECK(RUNTIME_CLASS(COlePropertyPage)->m_nObjectSize == sizeof(COlePropertyPage));
    CHECK(!page.IsModified() && !page.GetPageSite());
    ULONG count = 9;
    CHECK(!page.GetObjectArray(&count) && count == 0);
    IUnknown* other = nullptr;
    CHECK(page.ExternalQueryInterface(&IID_IPropertyPage, reinterpret_cast<void**>(&other)) == S_OK && other == &page.m_xPropertyPage);
    other->Release();
    CHECK(page.ExternalQueryInterface(&IID_IPropertyNotifySink, reinterpret_cast<void**>(&other)) == static_cast<DWORD>(E_NOINTERFACE));
}

static void LoadEditApply() {
    Fixture f;
    f.Show();
    CHECK(f.page->objectChanges == 1 && f.first.references > 1 && f.first.sink);
    CRect place;
    f.page->GetWindowRect(place);
    ::MapWindowPoints(nullptr, f.frame, reinterpret_cast<POINT*>(&place), 2);
    CHECK(place == CRect(10, 20, 210, 170) && f.page->GetParent() == &f.frame);
    CHECK(f.page->Text(kCaption) == L"hello" && f.page->Text(kNumber) == L"42");
    CHECK(f.page->IsDlgButtonChecked(kCheck) == BST_CHECKED && f.page->IsDlgButtonChecked(kSecondRadio));
    CHECK(f.view->IsPageDirty() == S_FALSE && f.view->Apply() == S_OK && f.first.puts == 0);

    // The user types: only the changed property is written.
    f.page->SetDlgItemText(kCaption, L"typed");
    CHECK(f.view->IsPageDirty() == S_OK && f.page->IsModified());
    CHECK(f.site.status == std::vector<DWORD>{PROPPAGESTATUS_DIRTY});
    CHECK(f.page->GetControlStatus(kCaption) && !f.page->GetControlStatus(kNumber));
    CHECK(f.view->Apply() == S_OK && f.page->waiting == 1 && f.first.puts == 1);
    CHECK(!wcscmp(f.first.Get(L"Caption").bstrVal, L"typed"));
    CHECK(f.view->IsPageDirty() == S_FALSE && !f.page->GetControlStatus(kCaption) && f.page->m_arrayDDP.GetSize() == 0);

    // A choice counts as complete. The first radio button stands for its group.
    f.site.status.clear();
    f.page->Choose(kFirstRadio);
    f.page->Choose(kSecondRadio);
    f.page->Choose(kFirstRadio);
    CHECK(f.site.status == std::vector<DWORD>(3, PROPPAGESTATUS_DIRTY | PROPPAGESTATUS_VALIDATE));
    CHECK(f.page->GetControlStatus(kFirstRadio) && !f.page->GetControlStatus(kSecondRadio));
    f.page->CheckDlgButton(kCheck, BST_UNCHECKED);
    CHECK(f.page->SetControlStatus(kCheck, TRUE));
    f.page->SetDlgItemInt(kNumber, 17);
    CHECK(f.view->Apply() == S_OK && f.page->waiting == 3);
    CHECK(f.first.Get(L"Radio").vt == VT_I2 && f.first.Get(L"Radio").iVal == 0);
    CHECK(f.first.Get(L"Check").vt == VT_BOOL && f.first.Get(L"Check").boolVal == VARIANT_FALSE);
    CHECK(f.first.Get(L"Number").vt == VT_I4 && f.first.Get(L"Number").lVal == 17);

    // Controls that do not concern the objects.
    f.page->IgnoreApply(kNumber);
    f.site.status.clear();
    f.page->SetDlgItemInt(kNumber, 18);
    CHECK(!f.page->IsModified() && !f.page->GetControlStatus(kNumber) && f.site.status.empty());
    CHECK(f.page->GetControlStatus(777) && !f.page->SetControlStatus(777, FALSE));

    // The flag alone. The site hears about changes only.
    f.page->SetModifiedFlag();
    f.page->SetModifiedFlag();
    f.page->SetModifiedFlag(FALSE);
    f.page->SetModifiedFlag(FALSE);
    CHECK((f.site.status == std::vector<DWORD>{PROPPAGESTATUS_DIRTY, 0}));

    // The page can be shown again.
    CHECK(f.view->Deactivate() == S_OK && !f.page->m_hWnd && f.view->Deactivate() == S_OK);
    f.Show();
    CHECK(f.page->Text(kCaption) == L"typed" && !f.page->IsModified());
    CHECK(f.view->Move(CRect(1, 2, 101, 82)) == S_OK);
    f.page->GetWindowRect(place);
    CHECK(place.Size() == CSize(100, 80));
    f.view->Show(SW_SHOWNA);
    CHECK(f.page->GetStyle() & WS_VISIBLE);
    f.view->Show(SW_HIDE);
    CHECK(!(f.page->GetStyle() & WS_VISIBLE));
}

static void SeveralObjects() {
    Fixture f;
    f.second.Set(L"Caption", COleVariant(L"other"));
    f.second.Set(L"Radio", COleVariant(static_cast<short>(0)));
    f.second.Set(L"Check", COleVariant(static_cast<short>(VARIANT_FALSE), VT_BOOL));
    f.Show(2);
    ULONG count = 0;
    LPDISPATCH* objects = f.page->GetObjectArray(&count);
    CHECK(count == 2 && objects && objects[0] == &f.first && objects[1] == &f.second);
    CHECK(f.page->Text(kCaption).IsEmpty() && f.page->Text(kNumber) == L"42");
    CHECK(f.page->IsDlgButtonChecked(kCheck) == BST_INDETERMINATE);
    CHECK(!f.page->IsDlgButtonChecked(kFirstRadio) && !f.page->IsDlgButtonChecked(kSecondRadio));
    f.page->SetDlgItemText(kCaption, L"both");
    CHECK(f.view->Apply() == S_OK && f.first.puts == 1 && f.second.puts == 1);
    CHECK(!wcscmp(f.first.Get(L"Caption").bstrVal, L"both") && !wcscmp(f.second.Get(L"Caption").bstrVal, L"both"));

    // Other objects for a page that is shown.
    f.Show(1);
    CHECK(f.page->IsDlgButtonChecked(kCheck) == BST_CHECKED && !f.second.sink && f.second.references == 1);
    f.page->SetDlgItemText(kCaption, L"nobody");
    CHECK(f.view->SetObjects(0, nullptr) == S_OK && f.page->objectChanges == 3 && !f.first.sink);
    CHECK(f.page->Text(kCaption) == L"nobody");
}

static void Errors() {
    Fixture f;
    f.Show();
    // The object explains what is wrong: the page says it and stays modified.
    f.first.putResult = DISP_E_EXCEPTION;
    f.page->SetDlgItemText(kCaption, L"wrong");
    f.page->SetDlgItemInt(kNumber, 1);
    CHECK(f.view->Apply() == E_FAIL && f.first.puts == 1);
    CHECK(g_boxText == L"This is not allowed" && g_boxTitle == L"Settings");
    CHECK(f.view->IsPageDirty() == S_OK && f.page->GetControlStatus(kCaption) && f.page->m_arrayDDP.GetSize() == 0);

    // Other errors do not keep the remaining properties from being set.
    f.first.putResult = E_FAIL;
    f.first.puts = 0;
    CHECK(f.view->Apply() == S_OK && f.first.puts == 2 && f.view->IsPageDirty() == S_FALSE);
    f.first.putResult = S_OK;

    // Invalid input does not reach the object.
    f.first.puts = 0;
    g_boxText.Empty();
    f.page->SetDlgItemText(kNumber, L"abc");
    CHECK(f.view->Apply() == E_FAIL && f.first.puts == 0 && !g_boxText.IsEmpty() && f.page->IsModified());

    // The functions for a single property throw.
    CString text = L"x";
    f.first.putResult = DISP_E_EXCEPTION;
    bool caught = false;
    try { f.page->SetPropText(L"Caption", text); } catch (COleDispatchException* error) { caught = error->m_strDescription == L"This is not allowed"; error->Delete(); }
    CHECK(caught);
    f.first.putResult = E_OUTOFMEMORY;
    caught = false;
    try { f.page->SetPropText(L"Caption", text); } catch (COleException* error) { caught = error->m_sc == E_OUTOFMEMORY; error->Delete(); }
    CHECK(caught);
    f.first.putResult = S_OK;
}

static void Notifications() {
    Fixture f;
    f.Show();
    f.first.Set(L"Caption", COleVariant(L"changed"));
    CHECK(f.first.sink && f.first.sink->OnRequestEdit(1) == S_OK && f.first.sink->OnChanged(1) == S_OK);
    CHECK(f.page->Text(kCaption) == L"changed");

    // While the page writes, it waits with the new values until all are written.
    f.first.notifies = true;
    f.first.normalized = L"5";
    f.page->SetDlgItemText(kCaption, L"4");
    f.page->SetDlgItemInt(kNumber, 4);
    CHECK(f.view->Apply() == S_OK && f.first.puts == 2);
    CHECK(f.page->Text(kCaption) == L"5" && f.page->Text(kNumber) == L"5");
}

static void Information() {
    Fixture f;
    f.page->SetHelpInfo(L"About settings", L"settings.hlp", 12);
    PROPPAGEINFO info = {sizeof(info)};
    CHECK(f.view->GetPageInfo(&info) == S_OK);
    CHECK(!wcscmp(info.pszTitle, L"Settings") && !wcscmp(info.pszDocString, L"About settings"));
    CHECK(!wcscmp(info.pszHelpFile, L"settings.hlp") && info.dwHelpContext == 12 && info.size.cx > 100 && info.size.cy > 50);
    ::CoTaskMemFree(info.pszTitle);
    ::CoTaskMemFree(info.pszDocString);
    ::CoTaskMemFree(info.pszHelpFile);

    CHECK(f.view->Help(L"C:\\help") == S_OK && f.page->helpFolder == L"C:\\help");
    CHECK(f.view->EditProperty(5) == S_OK && f.view->EditProperty(6) == E_NOTIMPL);
    CHECK(f.page->GetPageSite() == &f.site && f.site.references == 2);

    // OK and Cancel belong to the frame.
    f.Show();
    MSG message = {::GetDlgItem(*f.page, kCaption), WM_KEYDOWN, VK_RETURN, 1};
    CHECK(f.view->TranslateAccelerator(&message) == S_FALSE);
    message.wParam = VK_ESCAPE;
    CHECK(f.view->TranslateAccelerator(&message) == S_FALSE);
    message.message = WM_PAINT;
    CHECK(f.view->TranslateAccelerator(&message) == S_FALSE);
}

template<class T> static bool RoundTrip(Page& page, T value) {
    T copy = value, read = T();
    return page.SetPropText(L"Number", copy) && page.GetPropText(L"Number", &read) && read == value;
}

static void SingleProperties() {
    Fixture f;
    f.Show();
    Page& page = *f.page;
    CHECK(RoundTrip<BYTE>(page, 200) && f.first.Get(L"Number").vt == VT_UI1);
    CHECK(RoundTrip<short>(page, -5) && f.first.Get(L"Number").vt == VT_I2);
    CHECK(RoundTrip<int>(page, -70000) && f.first.Get(L"Number").vt == VT_I4);
    CHECK(RoundTrip<UINT>(page, 4000000000u) && RoundTrip<long>(page, -1) && RoundTrip<DWORD>(page, 3000000000u));
    CHECK(RoundTrip<float>(page, 1.5f) && f.first.Get(L"Number").vt == VT_R4);
    CHECK(RoundTrip<double>(page, -2.25) && f.first.Get(L"Number").vt == VT_R8);
    CHECK(RoundTrip<CString>(page, L"text") && f.first.Get(L"Number").vt == VT_BSTR);

    // Values are converted if the object has another type.
    f.first.Set(L"Number", COleVariant(L"12"));
    int number = 0, state = 9;
    CHECK(page.GetPropText(L"Number", &number) && number == 12);
    CHECK(page.GetPropRadio(L"Number", &number) && number == 12 && page.GetPropIndex(L"Number", &number) && number == 12);
    CHECK(page.GetPropCheck(L"Number", &state) && state == 1);
    CHECK(page.SetPropCheck(L"Check", 2) && f.first.Get(L"Check").boolVal == VARIANT_FALSE);
    CHECK(page.SetPropRadio(L"Radio", 3) && page.SetPropIndex(L"Radio", 4) && f.first.Get(L"Radio").iVal == 4);

    // Nothing happens to a property that no object has.
    number = 33;
    CHECK(!page.GetPropText(L"Missing", &number) && number == 33 && !page.SetPropText(L"Missing", number));
}

// The dialog and the title come from resources.
static void Resources() {
    wchar_t program[MAX_PATH], folder[MAX_PATH], file[MAX_PATH];
    ::GetModuleFileNameW(nullptr, program, MAX_PATH);
    ::GetTempPathW(MAX_PATH, folder);
    ::GetTempFileNameW(folder, L"pag", 0, file);
    ::CopyFileW(program, file, FALSE);
    Template dialog = PageTemplate();
    std::vector<WORD> strings(16);
    const wchar_t title[] = L"Title";
    strings[kTitle % 16] = 5;
    strings.insert(strings.begin() + kTitle % 16 + 1, title, title + 5);
    // A virus scanner may have the new file open for a moment.
    BOOL updated = FALSE;
    for (int attempt = 0; attempt < 10 && !updated; ++attempt) {
        if (attempt) ::Sleep(200);
        const HANDLE update = ::BeginUpdateResourceW(file, FALSE);
        if (!update) continue;
        ::UpdateResourceW(update, MAKEINTRESOURCEW(5), MAKEINTRESOURCEW(kDialog), 0, dialog.Data(), dialog.Size());
        ::UpdateResourceW(update, MAKEINTRESOURCEW(6), MAKEINTRESOURCEW(kTitle / 16 + 1), 0, strings.data(), static_cast<DWORD>(strings.size() * sizeof(WORD)));
        updated = ::EndUpdateResourceW(update, FALSE);
    }
    CHECK(updated);
    const HMODULE module = ::LoadLibraryExW(file, nullptr, LOAD_LIBRARY_AS_DATAFILE);
    CHECK(module != nullptr);
    const HINSTANCE previous = AfxGetResourceHandle();
    AfxSetResourceHandle(module);
    {
        Site site;
        Page page(kDialog, kTitle);
        IPropertyPage2* view = page.Interface();
        CHECK(view->SetPageSite(&site) == S_OK);
        PROPPAGEINFO info = {sizeof(info)};
        CHECK(view->GetPageInfo(&info) == S_OK && !wcscmp(info.pszTitle, title) && info.size.cx > 100);
        CWnd frame;
        frame.CreateEx(0, AfxRegisterWndClass(0), L"Frame", WS_POPUP, 0, 0, 400, 300, nullptr, nullptr);
        CHECK(view->Activate(frame, CRect(0, 0, 200, 150), FALSE) == S_OK && page.GetDlgItem(kSecondRadio));
        view->Deactivate();
        view->SetPageSite(nullptr);

        Page missing(999, kTitle);
        IPropertyPage2* broken = missing.Interface();
        bool caught = false;
        try { broken->SetPageSite(&site); } catch (CMemoryException* error) { caught = true; error->Delete(); }
        CHECK(caught);
        broken->SetPageSite(nullptr);
        CHECK(site.references == 1);
        broken->Release();
        view->Release();
        frame.DestroyWindow();
    }
    AfxSetResourceHandle(previous);
    ::FreeLibrary(module);
    ::DeleteFileW(file);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    AfxEnableControlContainer();
    const HHOOK hook = ::SetWindowsHookExW(WH_CBT, AnswerBoxes, nullptr, ::GetCurrentThreadId());
    Layout();
    LoadEditApply();
    SeveralObjects();
    Errors();
    Notifications();
    Information();
    SingleProperties();
    Resources();
    ::UnhookWindowsHookEx(hook);
    printf("property page: %d checks, %d failed\n", g_checks, g_failed);
    ::TerminateProcess(::GetCurrentProcess(), g_failed != 0);
}
