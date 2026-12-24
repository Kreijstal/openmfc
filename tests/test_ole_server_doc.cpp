// COleServerDoc as a container sees it: storage, extents, host names,
// notifications, activation in place with border negotiation, and closing.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <atlbase.h>
#include <cstdio>
#include <string>

int g_checks = 0, g_failures = 0;
void Check(bool ok, const char* text, int line) {
    ++g_checks;
    if (ok) return;
    ++g_failures;
    printf("FAILED line %d: %s\n", line, text);
}
#define CHECK(expression) Check(!!(expression), #expression, __LINE__)

const CLSID kDocumentClass = {0x7a6d1c31, 0x4d10, 0x4b0c, {0x9a, 0x11, 0x61, 0x22, 0x5b, 0x0c, 0x3d, 0x56}};

// The calls of the container and of the overrides, in order.
std::string g_log;
void Log(const char* call) { g_log += call; g_log += ' '; }
std::string TakeLog() { std::string log; log.swap(g_log); return log; }
bool Has(const std::string& log, const char* call) { return (" " + log).find(std::string(" ") + call + " ") != std::string::npos; }

template<class... Interfaces> struct ContainerObject : Interfaces... {
    ULONG refs = 1;
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { return --refs; }
};

struct AdviseSink : ContainerObject<IAdviseSink> {
    int saved = 0, closed = 0, renamed = 0, changed = 0;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IAdviseSink) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(void) OnDataChange(FORMATETC*, STGMEDIUM*) override { ++changed; }
    STDMETHODIMP_(void) OnViewChange(DWORD, LONG) override { ++changed; }
    STDMETHODIMP_(void) OnRename(IMoniker*) override { ++renamed; }
    STDMETHODIMP_(void) OnSave() override { ++saved; }
    STDMETHODIMP_(void) OnClose() override { ++closed; }
};

struct ContainerWindow : ContainerObject<IOleInPlaceFrame> {
    const bool main;
    HWND window = nullptr;
    HRESULT border = S_OK, request = S_OK;
    bool active = false, sharedMenu = false;
    int requests = 0, spaces = 0;
    BORDERWIDTHS space{};
    explicit ContainerWindow(bool isMain) : main(isMain) {}
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IOleWindow && iid != IID_IOleInPlaceUIWindow &&
            !(main && iid == IID_IOleInPlaceFrame)) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP GetBorder(LPRECT rect) override { SetRect(rect, 0, 0, 600, 400); return border; }
    STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS) override { ++requests; return request; }
    STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS widths) override {
        ++spaces;
        if (widths) space = *widths;
        else SetRect(&space, -1, -1, -1, -1);
        return S_OK;
    }
    STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject* object, LPCOLESTR) override { active = object != nullptr; return S_OK; }
    STDMETHODIMP InsertMenus(HMENU menu, LPOLEMENUGROUPWIDTHS widths) override {
        AppendMenuW(menu, MF_STRING, 101, L"File");
        AppendMenuW(menu, MF_STRING, 102, L"Window");
        widths->width[0] = widths->width[4] = 1;
        return S_OK;
    }
    STDMETHODIMP SetMenu(HMENU menu, HOLEMENU, HWND) override { sharedMenu = menu != nullptr; return S_OK; }
    STDMETHODIMP RemoveMenus(HMENU menu) override {
        while (RemoveMenu(menu, 0, MF_BYPOSITION)) {}
        return S_OK;
    }
    STDMETHODIMP SetStatusText(LPCOLESTR) override { return S_OK; }
    STDMETHODIMP EnableModeless(BOOL) override { return S_OK; }
    STDMETHODIMP TranslateAccelerator(LPMSG, WORD) override { return S_FALSE; }
};

struct ClientSite : ContainerObject<IOleClientSite, IOleInPlaceSite> {
    HWND window = nullptr;
    ContainerWindow frame{true}, document{false};
    HRESULT canActivate = S_OK, onActivate = S_OK;
    IPersistStorage* object = nullptr;
    IStorage* storage = nullptr;
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = nullptr;
        if (iid == IID_IUnknown || iid == IID_IOleClientSite) *result = static_cast<IOleClientSite*>(this);
        else if (iid == IID_IOleWindow || iid == IID_IOleInPlaceSite) *result = static_cast<IOleInPlaceSite*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP SaveObject() override {
        Log("SaveObject");
        CHECK(object->Save(storage, TRUE) == S_OK);
        CHECK(object->SaveCompleted(nullptr) == S_OK);
        return S_OK;
    }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** moniker) override { *moniker = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetContainer(IOleContainer** container) override { *container = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP ShowObject() override { Log("ShowObject"); return S_OK; }
    STDMETHODIMP OnShowWindow(BOOL show) override { Log(show ? "ShowWindow" : "HideWindow"); return S_OK; }
    STDMETHODIMP RequestNewObjectLayout() override { return E_NOTIMPL; }
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP CanInPlaceActivate() override { Log("CanInPlaceActivate"); return canActivate; }
    STDMETHODIMP OnInPlaceActivate() override { Log("OnInPlaceActivate"); return onActivate; }
    STDMETHODIMP OnUIActivate() override { Log("OnUIActivate"); return S_OK; }
    STDMETHODIMP GetWindowContext(IOleInPlaceFrame** mainWindow, IOleInPlaceUIWindow** documentWindow, LPRECT position,
                                  LPRECT clip, LPOLEINPLACEFRAMEINFO info) override {
        Log("GetWindowContext");
        (*mainWindow = &frame)->AddRef();
        (*documentWindow = &document)->AddRef();
        SetRect(position, 10, 20, 210, 120);
        SetRect(clip, 0, 0, 500, 300);
        info->fMDIApp = FALSE;
        info->hwndFrame = frame.window;
        info->haccel = nullptr;
        info->cAccelEntries = 0;
        return S_OK;
    }
    STDMETHODIMP Scroll(SIZE) override { return S_OK; }
    STDMETHODIMP OnUIDeactivate(BOOL) override { Log("OnUIDeactivate"); return S_OK; }
    STDMETHODIMP OnInPlaceDeactivate() override { Log("OnInPlaceDeactivate"); return S_OK; }
    STDMETHODIMP DiscardUndoState() override { return S_OK; }
    STDMETHODIMP DeactivateAndUndo() override { return S_OK; }
    STDMETHODIMP OnPosRectChange(LPCRECT) override { return S_OK; }
};

struct TestItem : COleServerItem {
    CSize extent{2540, 1270};
    explicit TestItem(COleServerDoc* document) : COleServerItem(document, FALSE) {}
    BOOL OnDraw(CDC*, CSize& size) override { size = extent; return TRUE; }
    BOOL OnGetExtent(DVASPECT aspect, CSize& size) override { size = extent; return aspect == DVASPECT_CONTENT; }
    BOOL OnSetExtent(DVASPECT aspect, const CSize& size) override {
        if (aspect == DVASPECT_CONTENT) extent = size;
        return aspect == DVASPECT_CONTENT;
    }
};

HMENU g_inPlaceMenu = nullptr;

struct InPlaceFrame : COleIPFrameWnd {
    DECLARE_DYNCREATE(InPlaceFrame)
    HMENU GetInPlaceMenu() override { return g_inPlaceMenu; }
};
IMPLEMENT_DYNCREATE(InPlaceFrame, COleIPFrameWnd)

struct TestView : CView {
    DECLARE_DYNCREATE(TestView)
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(TestView, CView)

struct MainFrame : CFrameWnd { DECLARE_DYNCREATE(MainFrame) };
IMPLEMENT_DYNCREATE(MainFrame, CFrameWnd)

struct TestDocument : COleServerDoc {
    DECLARE_DYNCREATE(TestDocument)
    static inline int alive = 0;
    int value = 1;
    bool failSave = false;
    CString hostApp;
    TestDocument() { ++alive; }
    ~TestDocument() { --alive; }
    COleServerItem* OnGetEmbeddedItem() override { return new TestItem(this); }
    TestItem* Item() { return static_cast<TestItem*>(GetEmbeddedItem()); }
    BOOL GetFileTypeString(CString& type) override { type = L"Test"; return TRUE; }
    void OnSetHostNames(LPCTSTR app, LPCTSTR object) override { hostApp = app; COleServerDoc::OnSetHostNames(app, object); }
    void SaveToStorage(CObject*) override {
        if (failSave) AfxThrowOleException(E_ABORT);
        CComPtr<IStream> stream;
        CHECK(m_lpRootStg->CreateStream(L"Value", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream) == S_OK);
        if (stream) stream->Write(&value, sizeof value, nullptr);
    }
    void LoadFromStorage() override {
        CComPtr<IStream> stream;
        CHECK(m_lpRootStg->OpenStream(L"Value", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK);
        if (stream) stream->Read(&value, sizeof value, nullptr);
    }
};
IMPLEMENT_DYNCREATE(TestDocument, COleServerDoc)

struct Template : CSingleDocTemplate {
    Template() : CSingleDocTemplate(0, RUNTIME_CLASS(TestDocument), RUNTIME_CLASS(MainFrame), RUNTIME_CLASS(TestView)) {
        m_pOleFrameClass = RUNTIME_CLASS(InPlaceFrame);
        m_pOleViewClass = RUNTIME_CLASS(TestView);
    }
    void LoadTemplate() override {}
    BOOL GetDocString(CString& text, DocStringIndex index) const override {
        return AfxExtractSubString(text, L"Window\nName\nTest\nFilter (*.xyz)\n.xyz\nTest\nTest", index);
    }
    CFrameWnd* CreateNewFrame(CDocument* document, CFrameWnd*) override {
        auto* frame = new MainFrame;
        frame->Create(nullptr, L"Server", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200));
        CCreateContext context;
        context.m_pCurrentDoc = document;
        context.m_pNewViewClass = RUNTIME_CLASS(TestView);
        frame->CreateView(&context, AFX_IDW_PANE_FIRST);
        return frame;
    }
};

struct TestApp : CWinApp {
    int DoMessageBox(LPCTSTR, UINT, UINT) override { return IDNO; }
} g_app;

CComPtr<IStorage> NewStorage() {
    CComPtr<ILockBytes> bytes;
    CComPtr<IStorage> storage;
    CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes);
    StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &storage);
    return storage;
}
int StoredValue(IStorage* storage) {
    CComPtr<IStream> stream;
    int value = -1;
    if (storage->OpenStream(L"Value", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK)
        stream->Read(&value, sizeof value, nullptr);
    return value;
}
template<class Interface> CComPtr<Interface> Query(TestDocument* document) {
    CComPtr<Interface> result;
    CHECK(document->ExternalQueryInterface(&__uuidof(Interface), reinterpret_cast<void**>(&result)) == S_OK);
    return result;
}

// An embedded document with its container.
struct Embedding {
    ClientSite site;
    AdviseSink sink;
    CComPtr<IStorage> storage = NewStorage();
    TestDocument* document;
    CComPtr<IOleObject> object;
    CComPtr<IPersistStorage> persist;
    CWnd host, inner;

    Embedding(Template& docTemplate, COleObjectFactory& factory) {
        host.CreateEx(0, L"STATIC", L"", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, 0, 0, 640, 480, nullptr, nullptr);
        inner.CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 20, 40, 500, 300, host.m_hWnd, nullptr);
        site.frame.window = host.m_hWnd;
        site.window = site.document.window = inner.m_hWnd;
        document = static_cast<TestDocument*>(docTemplate.OpenDocumentFile(nullptr, FALSE));
        document->Register(&factory, nullptr);
        object = Query<IOleObject>(document);
        persist = Query<IPersistStorage>(document);
        site.object = persist;
        site.storage = storage;
        CHECK(persist->InitNew(storage) == S_OK);
        CHECK(object->SetClientSite(&site) == S_OK);
        document->SetModifiedFlag(FALSE);
        TakeLog();
    }
    void Advise() {
        DWORD connection = 0;
        CHECK(object->Advise(&sink, &connection) == S_OK && connection != 0);
    }
    void Close(DWORD option) { CHECK(object->Close(option) == S_OK); }
    ~Embedding() {
        document->SetModifiedFlag(FALSE);
        object->Close(OLECLOSE_NOSAVE);
        // The reference of the constructor, which a class factory gives back.
        document->InternalRelease();
        persist.Release();
        object.Release();
        inner.DestroyWindow();
        host.DestroyWindow();
        TakeLog();
    }
};

void TestObject(Embedding& e) {
    CHECK(e.document->IsEmbedded());
    CHECK(Query<IPersistFile>(e.document) && Query<IDataObject>(e.document));
    CHECK(Query<IOleInPlaceObject>(e.document) && Query<IOleInPlaceActiveObject>(e.document));

    CComPtr<IOleClientSite> site;
    CHECK(e.object->GetClientSite(&site) == S_OK && site == static_cast<IOleClientSite*>(&e.site));
    CLSID clsid{};
    CHECK(e.persist->GetClassID(&clsid) == S_OK && clsid == kDocumentClass);

    CHECK(e.object->SetHostNames(L"Container", L"Report") == S_OK);
    CHECK(e.document->hostApp == L"Container");

    TestItem* item = e.document->Item();
    CHECK(item && item == e.document->Item());
    SIZEL size{};
    CHECK(e.object->GetExtent(DVASPECT_CONTENT, &size) == S_OK && size.cx == 2540 && size.cy == 1270);
    CHECK(FAILED(e.object->GetExtent(DVASPECT_ICON, &size)));
    size = {5000, 3000};
    CHECK(e.object->SetExtent(DVASPECT_CONTENT, &size) == S_OK && item->extent == CSize(5000, 3000));
    CHECK(e.object->SetExtent(DVASPECT_ICON, &size) == E_FAIL);
    CHECK(e.object->IsUpToDate() == S_OK);
}

void TestStorage(Embedding& e) {
    e.Advise();
    e.document->Item();
    CHECK(e.persist->IsDirty() == S_FALSE);
    e.document->SetModifiedFlag();
    CHECK(e.persist->IsDirty() == S_OK);

    e.document->value = 11;
    CHECK(e.persist->Save(e.storage, TRUE) == S_OK);
    CHECK(e.persist->SaveCompleted(nullptr) == S_OK);
    CHECK(StoredValue(e.storage) == 11 && e.sink.saved == 1);
    CHECK(e.persist->IsDirty() == S_FALSE);

    // A copy elsewhere leaves the document with its own storage.
    CComPtr<IStorage> copy = NewStorage();
    e.document->value = 12;
    CHECK(e.persist->Save(copy, FALSE) == S_OK);
    CHECK(e.persist->SaveCompleted(nullptr) == S_OK);
    CHECK(StoredValue(copy) == 12 && StoredValue(e.storage) == 11);

    // An exception of the document becomes the result.
    e.document->failSave = true;
    CHECK(e.persist->Save(copy, FALSE) == E_ABORT);
    e.document->failSave = false;
    CHECK(e.persist->Save(nullptr, FALSE) == E_UNEXPECTED);
    CHECK(e.persist->SaveCompleted(nullptr) == S_OK);

    CHECK(e.persist->Load(copy) == S_OK && e.document->value == 12);
    CHECK(e.persist->IsDirty() == S_FALSE && e.document->IsEmbedded());
}

void TestNotifications(Embedding& e) {
    e.Advise();
    e.document->Item();
    CComPtr<IEnumSTATDATA> connections;
    // The document hands its notifications to an advise holder of the system,
    // which differs between versions of Windows.
    CComPtr<IOleAdviseHolder> holder;
    CComPtr<IMoniker> moniker;
    AdviseSink expected;
    DWORD connection = 0;
    CHECK(::CreateOleAdviseHolder(&holder) == S_OK && holder->Advise(&expected, &connection) == S_OK);
    CHECK(::CreateFileMoniker(L"C:\\renamed.xyz", &moniker) == S_OK);
    CComPtr<IEnumSTATDATA> expectedConnections;
    const HRESULT enumerated = holder->EnumAdvise(&expectedConnections);
    CHECK(e.object->EnumAdvise(&connections) == enumerated && !connections == !expectedConnections);
    connections.Release();
    e.document->NotifySaved();
    e.document->NotifyRename(L"C:\\renamed.xyz");
    holder->SendOnSave();
    holder->SendOnRename(moniker);
    CHECK(e.sink.saved == expected.saved && e.sink.closed == 0);
    // On real Windows no new name of this embedded document reaches the sink, with either library.
    CHECK(e.sink.renamed <= expected.renamed);
    e.document->NotifyClosed();
    holder->SendOnClose();
    CHECK(e.sink.closed == expected.closed);
    std::printf("the system enumerates %lx; saved %d %d, renamed %d %d, closed %d %d\n", enumerated,
                e.sink.saved, expected.saved, e.sink.renamed, expected.renamed, e.sink.closed, expected.closed);
    expectedConnections.Release();
    holder->Unadvise(connection);
    CHECK(e.object->Unadvise(0x7777) == OLE_E_NOCONNECTION);
}

void TestInPlace(Embedding& e) {
    ClientSite& site = e.site;
    e.document->Item();
    auto inPlace = Query<IOleInPlaceObject>(e.document);
    auto active = Query<IOleInPlaceActiveObject>(e.document);
    HWND window = nullptr;
    CHECK(!e.document->IsInPlaceActive() && FAILED(inPlace->GetWindow(&window)));

    site.canActivate = S_FALSE;
    CHECK(!e.document->ActivateInPlace());
    CHECK(TakeLog() == "CanInPlaceActivate ");
    site.canActivate = S_OK;
    site.onActivate = E_FAIL;
    CHECK(!e.document->ActivateInPlace());
    CHECK(!Has(TakeLog(), "OnUIActivate") && !e.document->IsInPlaceActive());
    site.onActivate = S_OK;

    CHECK(e.document->ActivateInPlace());
    CHECK(TakeLog() == "CanInPlaceActivate OnInPlaceActivate OnUIActivate GetWindowContext ShowObject ");
    CHECK(e.document->IsInPlaceActive());
    CHECK(site.frame.active && site.document.active && site.frame.sharedMenu);
    CHECK(inPlace->GetWindow(&window) == S_OK && IsWindow(window) && GetParent(window) == site.window);

    // Without bars the server takes no space, and asks for none.
    CHECK(site.frame.spaces > 0 && site.frame.requests == 0 && site.frame.space.top == 0);
    CRect border(0, 0, 500, 300);
    const int spaces = site.frame.spaces;
    CHECK(active->ResizeBorder(&border, &site.frame, TRUE) == S_OK && site.frame.spaces == spaces + 1);

    CSize zoomNumerator, zoomDenominator;
    e.document->Item()->extent = CSize(2540, 1270);
    CHECK(e.document->GetZoomFactor(&zoomNumerator, &zoomDenominator, CRect(0, 0, 200, 100)));
    CHECK(zoomNumerator == CSize(200, 100));
    const CClientDC screen(nullptr);
    CHECK(abs(zoomDenominator.cx - screen.GetDeviceCaps(LOGPIXELSX)) <= 1);

    const CRect position(30, 40, 180, 140), clip(0, 0, 400, 250);
    CHECK(inPlace->SetObjectRects(position, clip) == S_OK);
    CRect itemPosition;
    e.document->GetItemPosition(itemPosition);
    CHECK(itemPosition == position);

    // Another document window of the container gets the menu by its own means.
    site.frame.sharedMenu = false;
    CHECK(active->OnDocWindowActivate(FALSE) == S_OK && !site.frame.sharedMenu);
    CHECK(active->OnDocWindowActivate(TRUE) == S_OK && site.frame.sharedMenu);

    // The server disables its own windows, not that of the container.
    CWnd owned;
    owned.CreateEx(0, L"STATIC", L"", WS_POPUP, 0, 0, 10, 10, window, nullptr);
    CHECK(active->EnableModeless(FALSE) == S_OK);
    CHECK(!owned.IsWindowEnabled() && e.host.IsWindowEnabled());
    CHECK(active->EnableModeless(TRUE) == S_OK && owned.IsWindowEnabled() && e.host.IsWindowEnabled());
    owned.DestroyWindow();

    TakeLog();
    CHECK(inPlace->UIDeactivate() == S_OK);
    CHECK(Has(TakeLog(), "OnUIDeactivate") && !site.frame.active);
    CHECK(inPlace->InPlaceDeactivate() == S_OK);
    CHECK(Has(TakeLog(), "OnInPlaceDeactivate"));
    CHECK(!e.document->IsInPlaceActive() && !IsWindow(window));
    CHECK(site.frame.refs == 1 && site.document.refs == 1);
    CHECK(inPlace->InPlaceDeactivate() == S_OK);
}

void TestClose(Embedding& e) {
    e.Advise();
    e.document->Item();
    e.document->value = 21;
    e.document->SetModifiedFlag();
    e.Close(OLECLOSE_SAVEIFDIRTY);
    CHECK(Has(TakeLog(), "SaveObject"));
    CHECK(StoredValue(e.storage) == 21 && e.sink.closed == 1);
}

void TestCloseWithoutSaving(Embedding& e) {
    e.document->Item();
    e.document->SetModifiedFlag();
    e.Close(OLECLOSE_NOSAVE);
    CHECK(!Has(TakeLog(), "SaveObject") && StoredValue(e.storage) == -1);
}

// What the user changed in a visible object is saved whatever the option says.
void TestCloseInPlace(Embedding& e) {
    e.document->Item();
    e.document->value = 31;
    e.document->SetModifiedFlag();
    CHECK(e.document->ActivateInPlace());
    TakeLog();
    e.Close(OLECLOSE_NOSAVE);
    const std::string log = TakeLog();
    CHECK(Has(log, "SaveObject") && Has(log, "OnInPlaceDeactivate"));
    CHECK(StoredValue(e.storage) == 31 && !e.document->IsInPlaceActive());
    CHECK(e.site.frame.refs == 1 && e.site.document.refs == 1);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    g_app.m_pszAppName = _wcsdup(L"ServerTest");
    g_inPlaceMenu = CreateMenu();
    AppendMenuW(g_inPlaceMenu, MF_STRING, 201, L"Edit");
    AppendMenuW(g_inPlaceMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(g_inPlaceMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(g_inPlaceMenu, MF_STRING, 202, L"Help");

    COleObjectFactory factory(kDocumentClass, RUNTIME_CLASS(TestDocument), FALSE, L"Test.ServerDocument");
    using Test = void (*)(Embedding&);
    for (Test test : {TestObject, TestStorage, TestNotifications, TestInPlace, TestClose, TestCloseWithoutSaving,
                      TestCloseInPlace}) {
        // The template of a single document can serve only one at a time.
        Template docTemplate;
        {
            Embedding embedding(docTemplate, factory);
            test(embedding);
        }
        CHECK(TestDocument::alive == 0);
    }
    if (!g_failures) printf("COleServerDoc: %d checks passed\n", g_checks);
    else printf("COleServerDoc: %d of %d checks FAILED\n", g_failures, g_checks);
    ::TerminateProcess(::GetCurrentProcess(), g_failures ? 1 : 0);
}
