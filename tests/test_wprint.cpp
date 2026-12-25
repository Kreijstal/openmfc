// An ActiveX document (CDocObjectServer, CDocObjectServerItem and
// COleDocIPFrameWnd) as its container sees it: views and their sites,
// activation, rectangles, view state, commands and printing.
#pragma comment(lib, "winspool.lib")
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdocob.h>
#include <atlbase.h>
#include <winspool.h>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}


int g_checks = 0, g_failures = 0;
void Check(bool ok, const char* text, int line) {
    ++g_checks;
    if (ok) return;
    ++g_failures;
    printf("FAILED line %d: %s\n", line, text);
}
#define CHECK_(expression) Check(!!(expression), #expression, __LINE__)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

const GUID kGroup = {0x5b1c8f10, 0x22a4, 0x4e4a, {0x91, 0x33, 0x10, 0x6d, 0x2e, 0x58, 0x7f, 0x01}};
const GUID kOtherGroup = {0x5b1c8f11, 0x22a4, 0x4e4a, {0x91, 0x33, 0x10, 0x6d, 0x2e, 0x58, 0x7f, 0x01}};
enum { IDC_RUN = 0x8101, IDC_CHECKED, IDC_DISABLED, IDC_REFUSING };

// The calls of the container's objects and of the document, in order.
std::string g_log;
void Log(const char* call) { g_log += call; g_log += ' '; }
std::string TakeLog() { std::string log; log.swap(g_log); return log; }

//--- the container ------------------------------------------------------------
template<class Interface> struct ContainerObject : Interface {
    ULONG refs = 1;
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { return --refs; }
};

struct ContainerFrame : ContainerObject<IOleInPlaceFrame> {
    HWND window = nullptr;
    bool active = false, menu = false;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IOleWindow && iid != IID_IOleInPlaceUIWindow && iid != IID_IOleInPlaceFrame)
            return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP GetBorder(LPRECT rect) override { SetRect(rect, 0, 0, 600, 400); return S_OK; }
    STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS) override { return S_OK; }
    STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS) override { return S_OK; }
    STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject* object, LPCOLESTR) override { active = object != nullptr; return S_OK; }
    STDMETHODIMP InsertMenus(HMENU popup, LPOLEMENUGROUPWIDTHS widths) override {
        AppendMenuW(popup, MF_STRING, 101, L"File");
        widths->width[0] = 1;
        return S_OK;
    }
    STDMETHODIMP SetMenu(HMENU shared, HOLEMENU, HWND) override { menu = shared != nullptr; return S_OK; }
    STDMETHODIMP RemoveMenus(HMENU popup) override { while (RemoveMenu(popup, 0, MF_BYPOSITION)) {} return S_OK; }
    STDMETHODIMP SetStatusText(LPCOLESTR) override { return S_OK; }
    STDMETHODIMP EnableModeless(BOOL) override { return S_OK; }
    STDMETHODIMP TranslateAccelerator(LPMSG, WORD) override { return S_FALSE; }
};

struct ViewSite : ContainerObject<IOleInPlaceSite> {
    HWND window = nullptr;
    ContainerFrame* frame = nullptr;
    HRESULT activate = S_OK, uiActivate = S_OK, context = S_OK;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IOleWindow && iid != IID_IOleInPlaceSite) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return S_OK; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP CanInPlaceActivate() override { Log("Can"); return S_OK; }
    STDMETHODIMP OnInPlaceActivate() override { Log("Activate"); return activate; }
    STDMETHODIMP OnUIActivate() override { Log("UIActivate"); return uiActivate; }
    STDMETHODIMP GetWindowContext(IOleInPlaceFrame** main, IOleInPlaceUIWindow** document, LPRECT position, LPRECT clip,
                                  LPOLEINPLACEFRAMEINFO info) override {
        Log("Context");
        *main = nullptr;
        *document = nullptr;
        if (context != S_OK) return context;
        (*main = frame)->AddRef();
        SetRect(position, 10, 20, 210, 120);
        SetRect(clip, 0, 0, 500, 300);
        info->fMDIApp = FALSE;
        info->hwndFrame = frame->window;
        info->haccel = nullptr;
        info->cAccelEntries = 0;
        return S_OK;
    }
    STDMETHODIMP Scroll(SIZE) override { return S_OK; }
    STDMETHODIMP OnUIDeactivate(BOOL) override { Log("UIDeactivate"); return S_OK; }
    STDMETHODIMP OnInPlaceDeactivate() override { Log("Deactivate"); return S_OK; }
    STDMETHODIMP DiscardUndoState() override { return S_OK; }
    STDMETHODIMP DeactivateAndUndo() override { return S_OK; }
    STDMETHODIMP OnPosRectChange(LPCRECT) override { return S_OK; }
};

struct DocumentSite : ContainerObject<IOleDocumentSite> {
    int calls = 0;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IOleDocumentSite) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP ActivateMe(IOleDocumentView* view) override { ++calls; CHECK(!view); return S_OK; }
};

struct ClientSite : ContainerObject<IOleClientSite> {
    ViewSite inPlace;
    DocumentSite document;
    bool activeDocuments = true;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid == IID_IOleDocumentSite && activeDocuments) return document.QueryInterface(iid, object);
        if (iid == IID_IOleInPlaceSite) return inPlace.QueryInterface(iid, object);
        if (iid != IID_IUnknown && iid != IID_IOleClientSite) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP SaveObject() override { return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** moniker) override { *moniker = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetContainer(IOleContainer** container) override { *container = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP ShowObject() override { return S_OK; }
    STDMETHODIMP OnShowWindow(BOOL) override { return S_OK; }
    STDMETHODIMP RequestNewObjectLayout() override { return E_NOTIMPL; }
};

struct PrintCallback : ContainerObject<IContinueCallback> {
    std::vector<LONG> pages;   // number and page of each call
    int stopAt = 0;
    STDMETHODIMP QueryInterface(REFIID, void** object) override { *object = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP FContinue() override { return S_OK; }
    STDMETHODIMP FContinuePrinting(LONG printed, LONG page, wchar_t*) override {
        pages.push_back(printed);
        pages.push_back(page);
        return static_cast<int>(pages.size() / 2) == stopAt ? S_FALSE : S_OK;
    }
};

//--- the server ---------------------------------------------------------------
struct TestView : CView {
    DECLARE_DYNCREATE(TestView)
    static inline TestView* last = nullptr;
    int runs = 0, minPage = 1, maxPage = 4;
    bool refusePrinting = false;
    DWORD printFlags = 0;
    UINT offset = 0;
    std::string printing;
    TestView() { last = this; }
    ~TestView() { last = nullptr; }
    void OnDraw(CDC*) override {}
    // No printer: the device of the container is used as it is.
    BOOL OnPreparePrinting(CPrintInfo* info) override {
        CHECK(info->m_bDocObject && !info->m_bPreview && !info->m_bDirect);
        printFlags = info->m_dwFlags;
        offset = info->m_nOffsetPage;
        info->SetMinPage(minPage);
        info->SetMaxPage(maxPage);
        info->m_pPD->m_pd.nFromPage = static_cast<WORD>(minPage);
        info->m_pPD->m_pd.nToPage = static_cast<WORD>(maxPage);
        return !refusePrinting;
    }
    void OnBeginPrinting(CDC*, CPrintInfo*) override { printing += '('; }
    void OnPrepareDC(CDC* dc, CPrintInfo* info) override {
        if (info) dc->SetMapMode(MM_LOMETRIC);
    }
    void OnPrint(CDC* dc, CPrintInfo* info) override {
        CHECK(dc->IsPrinting() && info->m_rectDraw.Width() > 0 && info->m_rectDraw.Height() < 0);
        printing += static_cast<char>('0' + info->m_nCurPage);
    }
    void OnEndPrinting(CDC*, CPrintInfo*) override { printing += ')'; }

    afx_msg void OnRun() { ++runs; }
    afx_msg BOOL OnRefuse(UINT) { return FALSE; }
    afx_msg void OnUpdateChecked(CCmdUI* ui) { ui->Enable(); ui->SetCheck(1); ui->SetText(L"Checked"); }
    afx_msg void OnUpdateDisabled(CCmdUI* ui) { ui->Enable(FALSE); ui->SetText(L"Off"); }
    DECLARE_MESSAGE_MAP()
    DECLARE_OLECMD_MAP()
};
IMPLEMENT_DYNCREATE(TestView, CView)
BEGIN_MESSAGE_MAP(TestView, CView)
    ON_COMMAND(IDC_RUN, &TestView::OnRun)
    ON_COMMAND(IDC_CHECKED, &TestView::OnRun)
    ON_UPDATE_COMMAND_UI(IDC_CHECKED, &TestView::OnUpdateChecked)
    ON_COMMAND(IDC_DISABLED, &TestView::OnRun)
    ON_UPDATE_COMMAND_UI(IDC_DISABLED, &TestView::OnUpdateDisabled)
    ON_COMMAND_EX(IDC_REFUSING, &TestView::OnRefuse)
END_MESSAGE_MAP()
BEGIN_OLECMD_MAP(TestView, CView)
    ON_OLECMD(&kGroup, 1, IDC_RUN)
    ON_OLECMD(&kGroup, 2, IDC_CHECKED)
    ON_OLECMD(&kGroup, 3, IDC_DISABLED)
    ON_OLECMD(&kGroup, 4, IDC_REFUSING)
    ON_OLECMD(nullptr, OLECMDID_STOP, IDC_RUN)
END_OLECMD_MAP()

struct TestItem : CDocObjectServerItem {
    explicit TestItem(COleServerDoc* document) : CDocObjectServerItem(document, TRUE) {}
    BOOL OnDraw(CDC*, CSize&) override { return TRUE; }
};

struct TestServer : CDocObjectServer {
    static inline int alive = 0;
    static inline TestServer* last = nullptr;
    int state = 7;
    HRESULT failState = S_OK;
    TestServer(COleServerDoc* document, LPOLEDOCUMENTSITE site) : CDocObjectServer(document, site) { ++alive; last = this; }
    ~TestServer() { --alive; last = nullptr; }
    void OnSaveViewState(CArchive& archive) override {
        if (FAILED(failState)) AfxThrowOleException(failState);
        archive << state;
        CDocObjectServer::OnSaveViewState(archive);
    }
    void OnApplyViewState(CArchive& archive) override { archive >> state; CDocObjectServer::OnApplyViewState(archive); }
};

struct TestDocument : COleServerDoc {
    DECLARE_DYNCREATE(TestDocument)
    static inline int alive = 0;
    HRESULT execute = E_NOTIMPL;
    bool failRects = false;
    CRect position;
    TestDocument() { ++alive; }
    ~TestDocument() { --alive; }
    COleIPFrameWnd* Frame() const { return m_pInPlaceFrame; }
    COleServerItem* OnGetEmbeddedItem() override { return new TestItem(this); }
    CDocObjectServer* GetDocObjectServer(LPOLEDOCUMENTSITE site) override { return new TestServer(this, site); }
    BOOL GetFileTypeString(CString& type) override { type = L"Test"; return TRUE; }
    HRESULT OnExecOleCmd(const GUID*, DWORD, DWORD, VARIANTARG*, VARIANTARG*) override { return execute; }
    void OnSetItemRects(LPCRECT rect, LPCRECT clip) override {
        if (failRects) AfxThrowUserException();
        position = *rect;
        COleServerDoc::OnSetItemRects(rect, clip);
    }
};
IMPLEMENT_DYNCREATE(TestDocument, COleServerDoc)

struct MainFrame : CFrameWnd { DECLARE_DYNCREATE(MainFrame) };
IMPLEMENT_DYNCREATE(MainFrame, CFrameWnd)

struct Template : CSingleDocTemplate {
    Template() : CSingleDocTemplate(0, RUNTIME_CLASS(TestDocument), RUNTIME_CLASS(MainFrame), RUNTIME_CLASS(TestView)) {
        m_pOleFrameClass = RUNTIME_CLASS(COleDocIPFrameWnd);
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
    int boxes = 0;
    int DoMessageBox(LPCTSTR, UINT, UINT) override { ++boxes; return IDNO; }
} g_app;

struct Embedding {
    ClientSite site;
    ViewSite otherSite;
    ContainerFrame frame;
    CWnd host, inner;
    TestDocument* document;
    CComPtr<IOleObject> object;
    CComPtr<IOleDocument> factory;
    CComPtr<IOleDocumentView> view;
    CComPtr<IOleCommandTarget> commands;
    CComPtr<IPrint> print;

    template<class Interface> CComPtr<Interface> Query() {
        CComPtr<Interface> result;
        document->ExternalQueryInterface(&__uuidof(Interface), reinterpret_cast<void**>(&result));
        return result;
    }
    explicit Embedding(Template& docTemplate) {
        host.CreateEx(0, L"STATIC", L"", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, 0, 0, 640, 480, nullptr, nullptr);
        inner.CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 20, 40, 500, 300, host.m_hWnd, nullptr);
        frame.window = host.m_hWnd;
        for (ViewSite* viewSite : {&site.inPlace, &otherSite}) {
            viewSite->window = inner.m_hWnd;
            viewSite->frame = &frame;
        }
        document = static_cast<TestDocument*>(docTemplate.OpenDocumentFile(nullptr, FALSE));
        object = Query<IOleObject>();
        CHECK(object && !Query<IOleDocument>() && !Query<IPrint>());
        CHECK(object->SetClientSite(&site) == S_OK);
        factory = Query<IOleDocument>();
        view = Query<IOleDocumentView>();
        commands = Query<IOleCommandTarget>();
        print = Query<IPrint>();
        CHECK(TestServer::alive == 1 && factory && view && commands && print);
        document->SetModifiedFlag(FALSE);
        TakeLog();
    }
    ~Embedding() {
        view->CloseView(0);
        document->SetModifiedFlag(FALSE);
        object->Close(OLECLOSE_NOSAVE);
        object->SetClientSite(nullptr);
        CHECK(TestServer::alive == 0 && site.refs == 1 && site.document.refs == 1);
        CHECK(site.inPlace.refs == 1 && otherSite.refs == 1 && frame.refs == 1);
        // The parts of the server are gone; their references belong to the document.
        for (int i = 0; i < 4; ++i) document->InternalRelease();
        factory.Detach();
        view.Detach();
        commands.Detach();
        print.Detach();
        document->InternalRelease();   // of the constructor
        object.Release();
        CHECK(TestDocument::alive == 0);
        inner.DestroyWindow();
        host.DestroyWindow();
        TakeLog();
    }
    bool Active() const { return document->Frame() != nullptr; }
};

void TestObject(Embedding& e) {
    DWORD status = 99;
    CHECK(e.factory->GetDocMiscStatus(&status) == S_OK && status == 0);
    IEnumOleDocumentViews* views = nullptr;
    CComPtr<IOleDocumentView> view;
    CHECK(e.factory->EnumViews(&views, &view) == S_OK && !views && view == e.view);
    view.Release();
    CHECK(e.view->Clone(&e.otherSite, &view) == E_NOTIMPL);
    RECT rect = {0, 0, 10, 10};
    CHECK(e.view->SetRectComplex(&rect, &rect, &rect, &rect) == E_NOTIMPL);

    // The object of the document and that of the server do the same, except for
    // the size: the container decides about it.
    CComPtr<IOleObject> object = e.Query<IOleObject>();
    CHECK(object && object != e.object);
    CComPtr<IOleClientSite> site;
    CHECK(object->GetClientSite(&site) == S_OK && site == &e.site);
    site.Release();
    SIZEL size = {500, 600};
    CHECK(object->SetExtent(DVASPECT_CONTENT, &size) == E_FAIL && e.object->SetExtent(DVASPECT_CONTENT, &size) == S_OK);
    CHECK(object->IsUpToDate() == S_OK && object->SetColorScheme(nullptr) == E_NOTIMPL);
    e.site.document.calls = 0;
    CHECK(object->DoVerb(OLEIVERB_SHOW, nullptr, nullptr, 0, nullptr, nullptr) == S_OK && e.site.document.calls == 1);
    CHECK(object->DoVerb(OLEIVERB_HIDE, nullptr, nullptr, 0, nullptr, nullptr) == OLEOBJ_E_INVALIDVERB);
    TestServer::last->ActivateDocObject();
    e.document->ActivateDocObject();
    CHECK(e.site.document.calls == 3);

    // A client without a document site makes it an ordinary object again.
    e.site.activeDocuments = false;
    CHECK(object->SetClientSite(&e.site) == E_NOINTERFACE && e.site.document.refs == 1);
    e.site.activeDocuments = true;
    CHECK(object->SetClientSite(&e.site) == S_OK && e.site.document.refs == 2 && TestServer::alive == 1);
}

void TestViewSites(Embedding& e) {
    CComPtr<IOleInPlaceSite> site;
    CHECK(e.view->GetInPlaceSite(&site) == S_OK && !site);
    CHECK(e.view->UIActivate(TRUE) == E_FAIL && !e.Active());
    IOleDocumentView* view = reinterpret_cast<IOleDocumentView*>(1);
    CHECK(e.factory->CreateView(&e.site.inPlace, nullptr, 1, &view) == E_FAIL && !view);
    CHECK(e.factory->CreateView(nullptr, nullptr, 0, &view) == S_OK && view == e.view);
    view->Release();
    CHECK(e.factory->CreateView(&e.site.inPlace, nullptr, 0, &view) == S_OK && view == e.view);
    view->Release();
    CHECK(e.view->GetInPlaceSite(&site) == S_OK && site == &e.site.inPlace);
    site.Release();
    // Only one view at a time.
    CHECK(e.factory->CreateView(&e.otherSite, nullptr, 0, &view) == E_FAIL && !view && e.otherSite.refs == 1);

    CHECK(e.view->UIActivate(TRUE) == S_OK && e.Active());
    CHECK(TakeLog() == "Activate Context UIActivate ");
    CHECK(e.view->SetInPlaceSite(&e.otherSite) == S_OK && !e.Active());
    CHECK(TakeLog() == "UIDeactivate Deactivate ");
    CHECK(e.site.inPlace.refs == 1 && e.otherSite.refs == 2);
    CHECK(e.view->CloseView(0) == S_OK && e.otherSite.refs == 1);
    CHECK(e.view->CloseView(0) == S_OK && TakeLog().empty());
}

void TestActivation(Embedding& e) {
    CHECK(e.view->SetInPlaceSite(&e.site.inPlace) == S_OK);
    CHECK(e.view->UIActivate(TRUE) == S_OK && e.frame.active && e.frame.menu);
    CWnd* frame = e.document->Frame();
    CHECK(frame && frame->IsWindowVisible() && ::GetParent(*frame) == e.inner);
    CHECK(TestView::last->GetParentFrame() == frame);
    // The container gives the size later.
    RECT rect = {};
    CHECK(e.view->GetRect(&rect) == S_OK && CRect(rect) == CRect(10, 20, 210, 120));
    rect = {5, 6, 305, 206};
    CHECK(e.view->SetRect(&rect) == S_OK && e.document->position == CRect(5, 6, 305, 206));
    rect = {};
    CHECK(e.view->GetRect(&rect) == S_OK && CRect(rect) == CRect(5, 6, 305, 206));
    CRect window;
    frame->GetWindowRect(window);
    e.inner.ScreenToClient(window);
    CHECK(window == CRect(5, 6, 305, 206));
    e.document->failRects = true;
    CHECK(e.view->SetRect(&rect) == E_UNEXPECTED);
    e.document->failRects = false;
    TakeLog();

    // The view stays visible when another object gets the menu and the focus.
    CHECK(e.view->UIActivate(FALSE) == S_OK && !e.frame.active && e.document->Frame() == frame);
    CHECK(frame->IsWindowVisible() && TakeLog() == "UIDeactivate ");
    CHECK(e.view->UIActivate(TRUE) == S_OK && e.document->Frame() == frame && TakeLog() == "Activate ");
    CHECK(e.view->Show(FALSE) == S_OK && !e.Active() && TakeLog() == "UIDeactivate Deactivate ");
    CHECK(TestView::last->GetParentFrame() != frame);
    // Show activates the document like an embedded object, with the client's site.
    CHECK(e.view->Show(TRUE) == S_OK && e.Active() && TakeLog() == "Can Activate UIActivate Context ");
    CHECK(e.document->position == CRect(10, 20, 210, 120));
    CHECK(e.view->Show(FALSE) == S_OK && !e.Active());
    TakeLog();

    // The answer of the site is the result.
    e.site.inPlace.activate = E_ACCESSDENIED;
    CHECK(e.view->UIActivate(TRUE) == E_ACCESSDENIED && TakeLog() == "Activate ");
    CHECK(e.view->Show(TRUE) == E_FAIL);
    e.site.inPlace.activate = S_OK;
    e.site.inPlace.uiActivate = S_FALSE;
    TakeLog();
    CHECK(e.view->UIActivate(TRUE) == S_FALSE && !e.Active() && TakeLog() == "Activate Context UIActivate Deactivate ");
    e.site.inPlace.uiActivate = S_OK;
    e.site.inPlace.context = E_OUTOFMEMORY;
    CHECK(e.view->UIActivate(TRUE) == E_OUTOFMEMORY && !e.Active() && TakeLog() == "Activate Context Deactivate ");
    e.site.inPlace.context = S_OK;

    // A document in its own window is not shown in place by Show.
    CHECK(e.view->Open() == S_OK && TestView::last->GetParentFrame()->IsWindowVisible());
    CHECK(e.view->Show(TRUE) == E_FAIL && !e.Active());
}

void Rewind(IStream* stream) { stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr); }

void TestViewState(Embedding& e) {
    CComPtr<IStream> stream;
    CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    TestServer* server = TestServer::last;
    CHECK(e.view->SaveViewState(stream) == S_OK);
    server->state = 0;
    Rewind(stream);
    CHECK(e.view->ApplyViewState(stream) == S_OK && server->state == 7);
    CHECK(e.view->ApplyViewState(stream) == E_UNEXPECTED && server->state == 7);   // nothing is left
    server->failState = E_ACCESSDENIED;
    CHECK(e.view->SaveViewState(stream) == E_ACCESSDENIED);
    server->failState = S_OK;

    server->state = 0;
    Rewind(stream);
    CComPtr<IOleDocumentView> view;
    CHECK(e.factory->CreateView(&e.otherSite, stream, 0, &view) == S_OK && server->state == 7);
}

void TestCommands(Embedding& e) {
    // Without an active view there are no commands.
    OLECMD states[] = {{1, 0xF}, {2, 0}, {3, 0}, {4, 0}, {5, 0}};
    const ULONG count = _countof(states);
    CHECK(e.commands->QueryStatus(&kGroup, count, states, nullptr) == S_OK && states[0].cmdf == 0);
    CHECK(e.commands->Exec(&kGroup, 1, 0, nullptr, nullptr) == OLECMDERR_E_NOHELP);
    CHECK(e.commands->QueryStatus(&kGroup, 0, nullptr, nullptr) == E_POINTER);

    CHECK(e.view->SetInPlaceSite(&e.site.inPlace) == S_OK && e.view->UIActivate(TRUE) == S_OK);
    constexpr DWORD ready = OLECMDF_SUPPORTED | OLECMDF_ENABLED;
    CHECK(e.commands->QueryStatus(&kGroup, count, states, nullptr) == S_OK);
    CHECK(states[0].cmdf == ready && states[1].cmdf == (ready | OLECMDF_LATCHED));
    CHECK(states[2].cmdf == OLECMDF_SUPPORTED && states[3].cmdf == ready && states[4].cmdf == 0);
    OLECMD stop = {OLECMDID_STOP, 0}, open = {OLECMDID_OPEN, 0}, unknown = {1, 0};
    CHECK(e.commands->QueryStatus(nullptr, 1, &stop, nullptr) == S_OK && stop.cmdf == ready);
    CHECK(e.commands->QueryStatus(nullptr, 1, &open, nullptr) == S_OK && open.cmdf == 0);
    CHECK(e.commands->QueryStatus(&kOtherGroup, 1, &unknown, nullptr) == S_OK && unknown.cmdf == 0);

    struct { OLECMDTEXT text; wchar_t more[20]; } answer = {};
    answer.text.cwBuf = 20;
    answer.text.cwActual = 99;
    CHECK(e.commands->QueryStatus(&kGroup, 1, &states[1], &answer.text) == S_OK && answer.text.cwActual == 99);
    answer.text.cmdtextf = OLECMDTEXTF_NAME;
    CHECK(e.commands->QueryStatus(&kGroup, 1, &states[1], &answer.text) == S_OK);
    CHECK(answer.text.cwActual == 7 && !wcscmp(answer.text.rgwz, L"Checked"));
    answer.text.cmdtextf = OLECMDTEXTF_STATUS;
    CHECK(e.commands->QueryStatus(&kGroup, 3, states, &answer.text) == S_OK);   // the last text
    CHECK(answer.text.cwActual == 3 && !wcscmp(answer.text.rgwz, L"Off"));

    TestView* view = TestView::last;
    CHECK(e.commands->Exec(&kGroup, 1, OLECMDEXECOPT_DODEFAULT, nullptr, nullptr) == S_OK && view->runs == 1);
    CHECK(e.commands->Exec(nullptr, OLECMDID_STOP, OLECMDEXECOPT_DONTPROMPTUSER, nullptr, nullptr) == S_OK && view->runs == 2);
    CHECK(e.commands->Exec(&kGroup, 3, 0, nullptr, nullptr) == OLECMDERR_E_DISABLED);
    CHECK(e.commands->Exec(&kGroup, 4, 0, nullptr, nullptr) == E_FAIL);
    CHECK(e.commands->Exec(&kGroup, 5, 0, nullptr, nullptr) == OLECMDERR_E_NOTSUPPORTED);
    CHECK(e.commands->Exec(&kOtherGroup, 1, 0, nullptr, nullptr) == OLECMDERR_E_NOTSUPPORTED);
    CHECK(e.commands->Exec(&kGroup, 1, OLECMDEXECOPT_SHOWHELP, nullptr, nullptr) == OLECMDERR_E_DISABLED);
    // The document can handle a command itself.
    e.document->execute = S_FALSE;
    CHECK(e.commands->Exec(&kGroup, 1, 0, nullptr, nullptr) == S_FALSE && view->runs == 2);
}

DVTARGETDEVICE* Screen() {
    const wchar_t name[] = L"DISPLAY";
    const DWORD size = sizeof(DVTARGETDEVICE) + sizeof(name);
    auto* device = static_cast<DVTARGETDEVICE*>(CoTaskMemAlloc(size));
    ZeroMemory(device, size);
    device->tdSize = size;
    device->tdDriverNameOffset = sizeof(DVTARGETDEVICE);
    memcpy(reinterpret_cast<BYTE*>(device) + sizeof(DVTARGETDEVICE), name, sizeof(name));
    return device;
}

void TestPrinting(Embedding& e) {
    TestView* view = TestView::last;
    LONG first = 0, count = 0;
    CHECK(e.print->GetPageInfo(&first, &count) == S_OK && first == 1 && count == 4);
    CHECK(view->printFlags == PRINTFLAG_DONTACTUALLYPRINT && view->offset == 0);
    CHECK(e.print->SetInitialPageNum(10) == S_OK);
    CHECK(e.print->GetPageInfo(&first, &count) == S_OK && first == 10 && count == 4);
    view->maxPage = 0xFFFF;
    CHECK(e.print->GetPageInfo(nullptr, &count) == S_OK && count == PAGESET_TOLASTPAGE);
    view->maxPage = 4;
    view->refusePrinting = true;
    CHECK(e.print->GetPageInfo(&first, &count) == E_UNEXPECTED);

    DVTARGETDEVICE* device = Screen();
    PAGESET pages = {sizeof(PAGESET), TRUE, TRUE, 1, {{2, 3}}};
    PAGESET* set = &pages;
    LONG printed = 9;
    DVTARGETDEVICE* none = nullptr;
    CHECK(e.print->Print(0, &device, &set, nullptr, nullptr, 1, nullptr, nullptr) == E_POINTER);
    CHECK(e.print->Print(0, &none, &set, nullptr, nullptr, 1, &printed, nullptr) == E_INVALIDARG && printed == 9);
    CHECK(e.print->Print(0, &device, &set, nullptr, nullptr, 6, &printed, nullptr) == S_OK && printed == 0);
    CHECK(view->offset == 6 && view->printing.empty());
    view->refusePrinting = false;
    printed = 9;
    CHECK(e.print->Print(PRINTFLAG_DONTACTUALLYPRINT, &device, &set, nullptr, nullptr, 1, &printed, nullptr) == S_OK);
    CHECK(printed == 0 && view->printing.empty());

    // Whether the screen accepts a document depends on Windows.
    PrintCallback callback;
    HRESULT result = e.print->Print(0, &device, &set, nullptr, &callback, 5, &printed, nullptr);
    if (result == S_OK) {
        CHECK(printed == 2 && view->printing == "(23)" && callback.pages == std::vector<LONG>({2, 7, 3, 8}));
        view->printing.clear();
        callback.pages.clear();
        callback.stopAt = 2;
        pages.cPageRange = 0;
        pages.fEvenPages = FALSE;
        CHECK(e.print->Print(0, &device, &set, nullptr, &callback, 1, &printed, nullptr) == PRINT_E_CANCELLED);
        CHECK(printed == 1 && view->printing == "(13)");
    } else {
        CHECK(result == E_UNEXPECTED && printed == 0 && view->printing == "()" && g_app.boxes == 1);
    }

    { wchar_t n[300] = {}; DWORD c = 300; printf("default printer %d '%ls' result %lx boxes %d\n", GetDefaultPrinterW(n, &c), n, result, g_app.boxes); }
    { PAGESET* s2 = set; DVTARGETDEVICE* d2 = device; LONG pr = 9; HRESULT r = e.print->Print(PRINTFLAG_PROMPTUSER | PRINTFLAG_DONTACTUALLYPRINT, &d2, &s2, nullptr, nullptr, 1, &pr, nullptr); printf("prompt with set %lx pr %ld set same %d dev same %d boxes %d\n", r, pr, s2 == set, d2 == device, g_app.boxes); }
    CHECK(e.print->Print(PRINTFLAG_PROMPTUSER | PRINTFLAG_DONTACTUALLYPRINT, &device, &set, nullptr, nullptr, 1, &printed,
                         nullptr) == E_INVALIDARG);
    set = nullptr;
    CHECK(e.print->Print(PRINTFLAG_PROMPTUSER | PRINTFLAG_DONTACTUALLYPRINT, &device, &set, nullptr, nullptr, 1, &printed,
                         nullptr) == S_OK);
    CHECK(set && set->fOddPages && set->fEvenPages && set->cPageRange == 1);
    CHECK(set && set->rgPages[0].nFromPage == 1 && set->rgPages[0].nToPage == 4);
    CoTaskMemFree(set);
    CoTaskMemFree(device);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || FAILED(OleInitialize(nullptr))) return 2;
    AfxGetModuleState()->m_lpszCurrentAppName = L"Server";
    auto* docTemplate = new Template;
    g_app.AddDocTemplate(docTemplate);
    for (auto* test : {TestObject, TestViewSites, TestActivation, TestViewState, TestCommands, TestPrinting}) {
        Embedding embedding(*docTemplate);
        test(embedding);
    }
    printf("active documents: %d checks, %d failures\n", g_checks, g_failures);
    ::TerminateProcess(::GetCurrentProcess(), g_failures ? 1 : 0);
}
