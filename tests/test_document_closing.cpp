// Closing documents and their windows: who is asked, what a container keeps, and
// when the application may end.
#include <afxwin.h>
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

std::string g_log;
std::string TakeLog() { std::string log; log.swap(g_log); return log; }
bool Took(const char* expected) {
    const std::string log = TakeLog();
    if (log != expected) printf("  expected %s\n  got      %s\n", expected, log.c_str());
    return log == expected;
}

int g_answer = IDNO, g_asked = 0;
struct TestApp : CWinApp {
    int DoMessageBox(LPCTSTR, UINT, UINT) override { ++g_asked; return g_answer; }
    void AddToRecentFileList(LPCTSTR) override {}
} g_app;

struct TestView : CView {
    DECLARE_DYNCREATE(TestView)
    void OnDraw(CDC*) override {}
    void OnUpdate(CView*, LPARAM, CObject*) override { ++updates; }
    int updates = 0;
};
IMPLEMENT_DYNCREATE(TestView, CView)

struct TestFrame : CFrameWnd { DECLARE_DYNCREATE(TestFrame) };
IMPLEMENT_DYNCREATE(TestFrame, CFrameWnd)

TestFrame* NewFrame(CDocument* document, bool visible) {
    auto* frame = new TestFrame;
    frame->Create(nullptr, L"Document", WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 200));
    CCreateContext context;
    context.m_pCurrentDoc = document;
    context.m_pNewViewClass = RUNTIME_CLASS(TestView);
    frame->SetActiveView(static_cast<CView*>(frame->CreateView(&context)));
    if (visible) frame->ShowWindow(SW_SHOWNA);
    return frame;
}

struct PlainDocument : CDocument {
    static inline int alive = 0;
    PlainDocument() { ++alive; }
    ~PlainDocument() { --alive; }
    void OnCloseDocument() override { g_log += "close "; CDocument::OnCloseDocument(); }
    void DeleteContents() override { g_log += "clear "; CDocument::DeleteContents(); }
};

void TestFrames() {
    PlainDocument document;
    document.m_bAutoDelete = FALSE;
    document.SetModifiedFlag();
    TestFrame* first = NewFrame(&document, false);
    TestFrame* second = NewFrame(&document, false);
    // A hidden window does not keep the document open.
    document.UpdateFrameCounts();
    g_asked = 0;
    g_answer = IDCANCEL;
    CHECK(!document.CanCloseFrame(first) && g_asked == 1);
    g_answer = IDNO;
    CHECK(document.CanCloseFrame(first) && g_asked == 2);
    // The user closes one of two windows and still sees the other one.
    first->ShowWindow(SW_SHOWNA);
    second->ShowWindow(SW_SHOWNA);
    document.UpdateFrameCounts();
    CHECK(document.CanCloseFrame(first) && g_asked == 2);
    first->SendMessage(WM_CLOSE);
    CHECK(g_asked == 2 && document.GetFirstViewPosition() && document.IsModified());
    // Closing the last one asks.
    g_answer = IDCANCEL;
    second->SendMessage(WM_CLOSE);
    CHECK(g_asked == 3 && ::IsWindow(second->m_hWnd));
    g_answer = IDNO;

    // The idle time of the application changes no view.
    POSITION position = document.GetFirstViewPosition();
    auto* view = static_cast<TestView*>(document.GetNextView(position));
    view->updates = 0;
    document.OnIdle();
    CHECK(view->updates == 0);
    TakeLog();
    document.OnCloseDocument();
    CHECK(Took("close clear ") && !document.GetFirstViewPosition());
}

void TestLastReference() {
    auto* document = new PlainDocument;
    HWND window = NewFrame(document, false)->m_hWnd;
    TakeLog();
    document->InternalRelease();
    CHECK(Took("close clear ") && PlainDocument::alive == 0 && !::IsWindow(window));
}

struct ContainerDocument : COleDocument {
    using COleDocument::m_bLastVisible;
    ContainerDocument() { m_bAutoDelete = FALSE; }
    void OnShowViews(BOOL visible) override { g_log += visible ? "show " : "hide "; COleDocument::OnShowViews(visible); }
};

void TestApplicationLock() {
    CHECK(AfxOleCanExitApp());
    {
        ContainerDocument document;
        CHECK(!AfxOleCanExitApp());
        TestFrame* frame = NewFrame(&document, false);
        TakeLog();
        document.OnIdle();
        CHECK(Took(""));
        frame->ShowWindow(SW_SHOWNA);
        document.OnIdle();
        document.OnIdle();
        CHECK(Took("show ") && frame->IsWindowVisible() && document.GetFirstFrame() == frame);
        frame->ShowWindow(SW_HIDE);
        document.OnIdle();
        CHECK(Took("hide ") && !document.m_bLastVisible);
        document.OnCloseDocument();
        CHECK(!document.GetFirstFrame());
    }
    CHECK(AfxOleCanExitApp());
}

struct Site : IOleClientSite {
    LONG refs = 1;
    IPersistStorage* object = nullptr;
    IStorage* storage = nullptr;
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = iid == IID_IUnknown || iid == IID_IOleClientSite ? this : nullptr;
        if (*result) AddRef();
        return *result ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { return --refs; }
    STDMETHODIMP SaveObject() override {
        g_log += "save ";
        CHECK(object->Save(storage, TRUE) == S_OK && object->SaveCompleted(nullptr) == S_OK);
        return S_OK;
    }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** moniker) override { *moniker = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetContainer(IOleContainer** container) override { *container = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP ShowObject() override { return S_OK; }
    STDMETHODIMP OnShowWindow(BOOL) override { return S_OK; }
    STDMETHODIMP RequestNewObjectLayout() override { return E_NOTIMPL; }
};

struct ServerItem : COleServerItem {
    explicit ServerItem(COleServerDoc* document) : COleServerItem(document, TRUE) {}
    BOOL OnDraw(CDC*, CSize&) override { return TRUE; }
    BOOL OnGetExtent(DVASPECT, CSize& size) override { size = CSize(1000, 1000); return TRUE; }
};

struct ServerDocument : COleServerDoc {
    DECLARE_DYNCREATE(ServerDocument)
    static inline int alive = 0;
    int value = 1;
    ServerDocument() { ++alive; }
    ~ServerDocument() { --alive; }
    COleServerItem* OnGetEmbeddedItem() override { return new ServerItem(this); }
    BOOL GetFileTypeString(CString& type) override { type = L"Test"; return TRUE; }
    void Serialize(CArchive& archive) override {
        if (archive.IsStoring()) archive << value;
        else archive >> value;
    }
};
IMPLEMENT_DYNCREATE(ServerDocument, COleServerDoc)

// The application does not know this template, like that of a server that manages
// its documents itself.
struct ServerTemplate : CMultiDocTemplate {
    ServerTemplate() : CMultiDocTemplate(0, RUNTIME_CLASS(ServerDocument), RUNTIME_CLASS(TestFrame), RUNTIME_CLASS(TestView)) {}
    void LoadTemplate() override {}
};

// The user closes the main window of a server while a container uses the document:
// the window disappears, and the container can show it again.
void TestServerWindow() {
    CComPtr<ILockBytes> bytes;
    CComPtr<IStorage> storage;
    CHECK(CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes) == S_OK);
    CHECK(StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &storage) == S_OK);
    ServerTemplate documentTemplate;
    Site site;
    auto* document = static_cast<ServerDocument*>(documentTemplate.CreateNewDocument());
    TestFrame* frame = NewFrame(document, false);
    CComPtr<IOleObject> object;
    CComPtr<IPersistStorage> persist;
    document->ExternalQueryInterface(&IID_IOleObject, reinterpret_cast<void**>(&object));
    document->ExternalQueryInterface(&IID_IPersistStorage, reinterpret_cast<void**>(&persist));
    CHECK(object && persist);
    site.object = persist;
    site.storage = storage;
    CHECK(persist->InitNew(storage) == S_OK && object->SetClientSite(&site) == S_OK);
    document->InternalRelease();   // the container has its own references
    CHECK(object->DoVerb(OLEIVERB_OPEN, nullptr, &site, 0, nullptr, nullptr) == S_OK && frame->IsWindowVisible());

    CWnd* previous = g_app.m_pMainWnd;
    g_app.m_pMainWnd = frame;
    document->value = 7;
    document->SetModifiedFlag();
    g_asked = 0;
    TakeLog();
    HWND window = frame->m_hWnd;
    ::SendMessage(window, WM_CLOSE, 0, 0);
    // The changes are in the container's storage without a question.
    CHECK(Took("save ") && g_asked == 0);
    CHECK(::IsWindow(window) && !::IsWindowVisible(window) && ServerDocument::alive == 1 && !document->IsModified());
    CHECK(object->DoVerb(OLEIVERB_OPEN, nullptr, &site, 0, nullptr, nullptr) == S_OK && ::IsWindowVisible(window));
    g_app.m_pMainWnd = previous;

    // The end of the document does not wait for the container. The user has not taken
    // over the server, so its main window goes with the last document.
    CHECK(!AfxOleGetUserCtrl());
    HWND main = previous->m_hWnd;
    persist.Detach();
    object.Detach();
    document->OnCloseDocument();
    CHECK(!::IsWindow(window) && ServerDocument::alive == 0 && site.refs == 1);
    CHECK(!::IsWindow(main) && AfxOleGetUserCtrl());
    CComPtr<IStream> stream;
    int value = 0;
    CHECK(storage->OpenStream(L"Contents", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK);
    if (stream) stream->Read(&value, sizeof value, nullptr);
    CHECK(value == 7);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    ::OleInitialize(nullptr);
    CFrameWnd* main = new CFrameWnd;
    main->Create(nullptr, L"Main");
    g_app.m_pMainWnd = main;

    TestFrames();
    TestLastReference();
    TestApplicationLock();
    TestServerWindow();

    if (!g_failures) printf("Closing documents: %d checks passed\n", g_checks);
    else printf("Closing documents: %d of %d checks FAILED\n", g_failures, g_checks);
    ::TerminateProcess(::GetCurrentProcess(), g_failures ? 1 : 0);
}
