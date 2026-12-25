// COleClientItem with its default behaviour: an object that is active in place
// in an SDI and in an MDI application gets the menus, the accelerators and the
// borders of the container, and everything is given back afterwards. Also what
// is saved of an object, and the numbers of the items.
#include <afxwin.h>
#include <afxole.h>
#include <afxpriv.h>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <type_traits>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string calls;
void Log(const char* text) {
    if (!calls.empty()) calls += ' ';
    calls += text;
}
#define CHECK_LOG(expected) do { std::string log_; log_.swap(calls); if (log_ != (expected)) { \
    ++failures; std::printf("FAIL line %d: '%s'\n", __LINE__, log_.c_str()); } } while (0)

struct Application : CWinApp {} app;

// "Edit|View|-|Object": popups with these names, and separators.
HMENU MakeMenu(const std::wstring& names) {
    HMENU menu = ::CreateMenu();
    for (std::size_t start = 0, end; start <= names.size(); start = end + 1) {
        end = (names.find(L'|', start) == std::wstring::npos) ? names.size() : names.find(L'|', start);
        const std::wstring name = names.substr(start, end - start);
        if (name == L"-") ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        else {
            HMENU popup = ::CreatePopupMenu();
            ::AppendMenuW(popup, MF_STRING, 100, L"Command");
            ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(popup), name.c_str());
        }
    }
    return menu;
}
std::wstring Names(HMENU menu) {
    std::wstring result;
    for (int i = 0; menu && i < ::GetMenuItemCount(menu); ++i) {
        wchar_t text[40] = L"";
        const bool separator = (::GetMenuState(menu, i, MF_BYPOSITION) & (MF_SEPARATOR | MF_POPUP)) == MF_SEPARATOR;
        ::GetMenuStringW(menu, i, text, 40, MF_BYPOSITION);
        if (i) result += L'|';
        result += separator ? L"-" : text;
    }
    return result;
}

// --- The object -------------------------------------------------------------

struct Server final : IOleObject, IPersistStorage, IDataObject, IViewObject2, IOleInPlaceObject, IOleInPlaceActiveObject {
    LONG references = 1;
    IOleClientSite* site = nullptr;
    IOleInPlaceFrame* frame = nullptr;
    IOleInPlaceUIWindow* document = nullptr;
    OLEINPLACEFRAMEINFO information = {};
    OLEMENUGROUPWIDTHS widths = {};
    RECT position = {}, clip = {};
    HMENU shared = nullptr, own = nullptr;
    HOLEMENU descriptor = nullptr;
    HWND window = nullptr;
    bool active = false, hasView = true;
    HRESULT dirty = S_OK;
    int saves = 0;

    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        if (iid == IID_IUnknown || iid == IID_IOleObject) *object = static_cast<IOleObject*>(this);
        else if (iid == IID_IPersist || iid == IID_IPersistStorage) *object = static_cast<IPersistStorage*>(this);
        else if (iid == IID_IDataObject) *object = static_cast<IDataObject*>(this);
        else if (hasView && (iid == IID_IViewObject || iid == IID_IViewObject2)) *object = static_cast<IViewObject2*>(this);
        else if (iid == IID_IOleWindow || iid == IID_IOleInPlaceObject) *object = static_cast<IOleInPlaceObject*>(this);
        else if (iid == IID_IOleInPlaceActiveObject) *object = static_cast<IOleInPlaceActiveObject*>(this);
        else { *object = nullptr; return E_NOINTERFACE; }
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }

    void Activate() {
        IOleInPlaceSite* place = nullptr;
        if (active || !site || FAILED(site->QueryInterface(IID_IOleInPlaceSite, reinterpret_cast<void**>(&place)))) return;
        CHECK(place->CanInPlaceActivate() == S_OK);
        HWND parent = nullptr;
        CHECK(place->GetWindow(&parent) == S_OK && parent);
        window = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 50, 50, parent, nullptr, nullptr, nullptr);
        CHECK(place->OnInPlaceActivate() == S_OK && place->OnUIActivate() == S_OK);
        information.cb = sizeof(information);
        CHECK(place->GetWindowContext(&frame, &document, &position, &clip, &information) == S_OK && frame);
        place->Release();
        active = true;
        if (!frame) return;
        frame->SetActiveObject(this, L"Object");
        // A server puts its menus into the groups that the container leaves free.
        shared = ::CreateMenu();
        widths = {};
        CHECK(frame->InsertMenus(shared, &widths) == S_OK);
        CHECK(widths.width[1] == 0 && widths.width[3] == 0 && widths.width[5] == 0);
        own = MakeMenu(L"Edit|Object");
        ::InsertMenuW(shared, widths.width[0], MF_BYPOSITION | MF_POPUP,
                      reinterpret_cast<UINT_PTR>(::GetSubMenu(own, 0)), L"Edit");
        ::InsertMenuW(shared, widths.width[0] + 1 + widths.width[2], MF_BYPOSITION | MF_POPUP,
                      reinterpret_cast<UINT_PTR>(::GetSubMenu(own, 1)), L"Object");
        widths.width[1] = widths.width[3] = 1;
        descriptor = ::OleCreateMenuDescriptor(shared, &widths);
        CHECK(descriptor && frame->SetMenu(shared, descriptor, window) == S_OK);
        const BORDERWIDTHS border = {3, 4, 5, 6};
        CHECK(frame->SetBorderSpace(&border) == S_OK);
    }
    void Deactivate() {
        if (!active) return;
        active = false;
        IOleInPlaceSite* place = nullptr;
        CHECK(site && SUCCEEDED(site->QueryInterface(IID_IOleInPlaceSite, reinterpret_cast<void**>(&place))));
        if (frame) {
            CHECK(frame->SetMenu(nullptr, nullptr, nullptr) == S_OK);
            ::RemoveMenu(shared, widths.width[0] + 1 + widths.width[2], MF_BYPOSITION);
            ::RemoveMenu(shared, widths.width[0], MF_BYPOSITION);
            CHECK(frame->RemoveMenus(shared) == S_OK && ::GetMenuItemCount(shared) == 0);
            ::OleDestroyMenuDescriptor(descriptor);
            ::DestroyMenu(shared);
            ::DestroyMenu(own);
            frame->SetActiveObject(nullptr, nullptr);
        }
        if (place) place->OnUIDeactivate(FALSE);
        ::DestroyWindow(window);
        window = nullptr;
        if (place) {
            place->OnInPlaceDeactivate();
            place->Release();
        }
        if (frame) frame->Release();
        if (document) document->Release();
        frame = nullptr;
        document = nullptr;
    }

    STDMETHODIMP DoVerb(LONG, LPMSG, IOleClientSite*, LONG, HWND, LPCRECT) override { Activate(); return S_OK; }
    STDMETHODIMP Close(DWORD option) override { Log(option == OLECLOSE_NOSAVE ? "Close" : "CloseAndSave"); Deactivate(); return S_OK; }
    STDMETHODIMP SetClientSite(IOleClientSite* client) override { site = client; return S_OK; }   // a part of the item
    STDMETHODIMP GetClientSite(IOleClientSite** client) override { *client = site; if (site) site->AddRef(); return S_OK; }
    STDMETHODIMP SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    STDMETHODIMP SetMoniker(DWORD, IMoniker*) override { return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    STDMETHODIMP InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB**) override { return E_NOTIMPL; }
    STDMETHODIMP Update() override { return S_OK; }
    STDMETHODIMP IsUpToDate() override { return S_OK; }
    STDMETHODIMP GetUserClassID(CLSID* id) override { *id = CLSID_NULL; return S_OK; }
    STDMETHODIMP GetUserType(DWORD, LPOLESTR*) override { return E_NOTIMPL; }
    STDMETHODIMP SetExtent(DWORD, SIZEL*) override { return S_OK; }
    STDMETHODIMP GetExtent(DWORD, SIZEL* size) override { size->cx = size->cy = 1000; return S_OK; }
    STDMETHODIMP Advise(IAdviseSink*, DWORD* connection) override { *connection = 1; return S_OK; }
    STDMETHODIMP Unadvise(DWORD) override { return S_OK; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* status) override { *status = 0; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    STDMETHODIMP GetClassID(CLSID* id) override { *id = CLSID_NULL; return S_OK; }
    STDMETHODIMP IsDirty() override { return dirty; }
    STDMETHODIMP InitNew(IStorage*) override { return S_OK; }
    STDMETHODIMP Load(IStorage*) override { return S_OK; }
    STDMETHODIMP Save(IStorage*, BOOL) override { ++saves; return S_OK; }
    STDMETHODIMP SaveCompleted(IStorage*) override { return S_OK; }
    STDMETHODIMP HandsOffStorage() override { return S_OK; }

    STDMETHODIMP GetData(FORMATETC*, STGMEDIUM*) override { return DV_E_FORMATETC; }
    STDMETHODIMP GetDataHere(FORMATETC*, STGMEDIUM*) override { return DV_E_FORMATETC; }
    STDMETHODIMP QueryGetData(FORMATETC*) override { return DV_E_FORMATETC; }
    STDMETHODIMP GetCanonicalFormatEtc(FORMATETC*, FORMATETC*) override { return E_NOTIMPL; }
    STDMETHODIMP SetData(FORMATETC*, STGMEDIUM*, BOOL) override { return E_NOTIMPL; }
    STDMETHODIMP EnumFormatEtc(DWORD, IEnumFORMATETC**) override { return E_NOTIMPL; }
    STDMETHODIMP DAdvise(FORMATETC*, DWORD, IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP DUnadvise(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP EnumDAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }

    STDMETHODIMP Draw(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, HDC, LPCRECTL, LPCRECTL, BOOL(STDMETHODCALLTYPE*)(ULONG_PTR), ULONG_PTR) override { return S_OK; }
    STDMETHODIMP GetColorSet(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, LOGPALETTE**) override { return E_NOTIMPL; }
    STDMETHODIMP Freeze(DWORD, LONG, void*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unfreeze(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP SetAdvise(DWORD, DWORD, IAdviseSink*) override { return S_OK; }
    STDMETHODIMP GetAdvise(DWORD*, DWORD*, IAdviseSink** sink) override { if (sink) *sink = nullptr; return S_OK; }
    STDMETHODIMP GetExtent(DWORD, LONG, DVTARGETDEVICE*, LPSIZEL size) override { size->cx = size->cy = 1000; return S_OK; }

    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return window ? S_OK : E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP InPlaceDeactivate() override { Log("InPlaceDeactivate"); Deactivate(); return S_OK; }
    STDMETHODIMP UIDeactivate() override { return S_OK; }
    STDMETHODIMP SetObjectRects(LPCRECT, LPCRECT) override { return S_OK; }
    STDMETHODIMP ReactivateAndUndo() override { return E_NOTIMPL; }
    STDMETHODIMP TranslateAccelerator(LPMSG) override { return S_FALSE; }
    STDMETHODIMP OnFrameWindowActivate(BOOL) override { return S_OK; }
    STDMETHODIMP OnDocWindowActivate(BOOL) override { return S_OK; }
    STDMETHODIMP ResizeBorder(LPCRECT, IOleInPlaceUIWindow*, BOOL) override { return S_OK; }
    STDMETHODIMP EnableModeless(BOOL) override { return S_OK; }
};
}  // namespace

// --- The container ------------------------------------------------------------

struct Item final : COleClientItem {
    DECLARE_SERIAL(Item)
    using COleClientItem::m_nItemState;
    explicit Item(COleDocument* document = nullptr) : COleClientItem(document) {}
    void OnGetItemPosition(CRect& position) override { position.SetRect(10, 20, 60, 70); }
    BOOL Insert(Server& server) {
        m_dwItemNumber = GetNewItemNumber();
        GetItemStorage();
        m_lpObject = &server;
        server.AddRef();
        server.SetClientSite(GetClientSite());
        return FinishCreate(S_OK);
    }
};
IMPLEMENT_SERIAL(Item, COleClientItem, 0)

struct Document final : COleDocument {
    DECLARE_DYNCREATE(Document)
    using COleDocument::m_dwNextItemNumber;
    Document() { m_bAutoDelete = FALSE; }
    ~Document() override = default;
    BOOL SaveModified() override { return TRUE; }
};
IMPLEMENT_DYNCREATE(Document, COleDocument)

struct View final : CView {
    DECLARE_DYNCREATE(View)
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(View, CView)

namespace {
struct Template final : CSingleDocTemplate {
    Template() : CSingleDocTemplate(1, RUNTIME_CLASS(Document), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(View)) {
        ACCEL keys[] = {{FVIRTKEY, VK_F8, 100}, {FVIRTKEY, VK_F9, 101}};
        m_hAccelInPlace = ::CreateAcceleratorTableW(keys, 2);
        m_hMenuInPlace = MakeMenu(L"File|-|Container|-|Window");
    }
};

const wchar_t menuOfMain[] = L"File|Window", menuOfChild[] = L"File|Child|Window";

template<class Base> struct MainFrame final : Base {
    using CFrameWnd::m_hMenuDefault;
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        if (!create.hMenu) create.hMenu = MakeMenu(menuOfMain);
        return Base::PreCreateWindow(create);
    }
};

void Idle(CFrameWnd* frame) { frame->SendMessage(WM_IDLEUPDATECMDUI, TRUE, 0); }

// child is null in an SDI application.
void TestActivation(CFrameWnd* main, CFrameWnd* child, Document* document, View* view) {
    Server server;
    auto* item = new Item(document);
    CHECK(item->Insert(server) && item->m_nItemState == COleClientItem::loadedState);
    CDocTemplate* source = document->GetDocTemplate();
    const RECT none = {}, border = {3, 4, 5, 6};

    for (int round = 0; round < 2; ++round) {
        CHECK(item->DoVerb(OLEIVERB_SHOW, view));
        CHECK(item->m_nItemState == COleClientItem::activeUIState && document->GetInPlaceActiveItem(view) == item);
        CHECK(item->GetInPlaceWindow() && item->GetInPlaceWindow()->m_hWnd == server.window);
        CHECK(!server.document == !child);
        CHECK(server.position.left == 10 && server.position.bottom == 70 && server.clip.right > 0);

        // The accelerators are those that the template has for this time.
        CHECK(server.information.haccel == source->m_hAccelInPlace && server.information.cAccelEntries == 2);
        CHECK(!server.information.fMDIApp == !child && server.information.hwndFrame == main->m_hWnd);

        // The menus of both sides alternate, and the frame shows them.
        CHECK(server.widths.width[0] == 1 && server.widths.width[2] == 1 && server.widths.width[4] == 1);
        CHECK(Names(server.shared) == L"File|Edit|Container|Object|Window");
        Idle(main);
        CHECK(Names(::GetMenu(main->m_hWnd)) == L"File|Edit|Container|Object|Window");
        CHECK(::EqualRect(main->m_rectBorder, &border));
        CHECK(view->GetStyle() & WS_CLIPCHILDREN);

        // Everything is given back.
        calls.clear();
        if (round) item->Close();
        else item->Deactivate();
        CHECK_LOG(round ? "CloseAndSave" : "InPlaceDeactivate");
        CHECK(!server.active && item->m_nItemState == COleClientItem::loadedState && !item->GetInPlaceWindow());
        CHECK(!document->GetInPlaceActiveItem(view) && ::EqualRect(main->m_rectBorder, &none));
        Idle(main);
        CHECK(Names(::GetMenu(main->m_hWnd)) == (child ? menuOfChild : menuOfMain));
        CHECK(Names(source->m_hMenuInPlace) == L"File|-|Container|-|Window");
        CHECK(::GetMenuItemCount(::GetSubMenu(source->m_hMenuInPlace, 2)) == 1);
    }

    // The document is asked before, so nothing is saved when it closes.
    CHECK(item->DoVerb(OLEIVERB_SHOW, view) && server.active);
    calls.clear();
    document->PreCloseFrame(child ? child : main);
    CHECK_LOG("InPlaceDeactivate Close");
    CHECK(!server.active && item->m_nItemState == COleClientItem::loadedState);
    item->Delete();
    CHECK(server.references == 1);
    calls.clear();
}

template<class Main, class Child> void TestFrames() {
    auto* files = new Template;
    app.AddDocTemplate(files);
    auto* document = new Document;
    files->AddDocument(document);
    CCreateContext context;
    context.m_pCurrentDoc = document;
    context.m_pNewViewClass = RUNTIME_CLASS(View);
    auto* main = new MainFrame<Main>;
    CFrameWnd* child = nullptr;
    const bool multiple = std::is_base_of_v<CMDIFrameWnd, Main>;
    CHECK(main->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400), nullptr, nullptr, 0,
                       multiple ? nullptr : &context));
    main->m_hMenuDefault = ::GetMenu(main->m_hWnd);
    if constexpr (std::is_base_of_v<CMDIFrameWnd, Main>) {
        auto* window = new Child;
        window->SetHandles(MakeMenu(menuOfChild), nullptr);
        CHECK(window->Create(nullptr, L"Child", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200), main, &context));
        main->MDIActivate(window);
        child = window;
    }
    app.m_pMainWnd = main;
    POSITION position = document->GetFirstViewPosition();
    auto* view = static_cast<View*>(document->GetNextView(position));
    (child ? child : main)->SetActiveView(view);
    TestActivation(main, child, document, view);
    app.m_pMainWnd = nullptr;
    main->DestroyWindow();
    delete document;
}

void Store(Document& document, CMemFile& file) {
    CArchive archive(&file, CArchive::store);
    archive.m_pDocument = &document;
    archive.m_bForceFlat = TRUE;
    document.Serialize(archive);
}

void TestSaving() {
    Server server, other;
    auto* document = new Document;
    auto* first = new Item(document);
    auto* second = new Item(document);
    CHECK(first->Insert(server) && second->Insert(other) && first->m_dwItemNumber == 1 && second->m_dwItemNumber == 2);

    // An object is saved if it says that it has changed; an error is no change.
    server.saves = other.saves = 0;
    other.dirty = S_FALSE;
    CMemFile file;
    Store(*document, file);
    CHECK(server.saves == 1 && other.saves == 0);
    other.dirty = E_FAIL;
    CMemFile again;
    Store(*document, again);
    CHECK(server.saves == 2 && other.saves == 0);
    CHECK(document->m_dwNextItemNumber == 3);

    first->Delete();
    second->Delete();
    CHECK(server.references == 1 && other.references == 1);

    // An object that cannot be drawn is no item.
    other.hasView = false;
    auto* bad = new Item(document);
    CHECK(!bad->Insert(other) && !bad->m_lpObject);
    bad->Delete();
    CHECK(other.references == 1);
    delete document;
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    TestFrames<CFrameWnd, CFrameWnd>();
    TestFrames<CMDIFrameWnd, CMDIChildWnd>();
    TestSaving();
    std::printf(failures ? "client items: %d failures\n" : "client items: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
