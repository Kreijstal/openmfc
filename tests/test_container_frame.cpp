// The IOleInPlaceFrame and IOleInPlaceUIWindow of a container: an object that
// is active in place in an SDI, an MDI and a dockable frame gets borders,
// menus, status text, accelerators, help and modal states from the frame and
// hears what happens to it.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdocob.h>
#include <afxcontrolbars.h>
#include <atlcomcli.h>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <type_traits>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

constexpr int containerCommand = 700, frameCommand = 701;

std::string calls;
void Log(const char* format, ...) {
    char text[200];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    if (!calls.empty()) calls += ' ';
    calls += text;
}
std::string TakeLog() {
    std::string result;
    result.swap(calls);
    return result;
}
bool LogEndsWith(const std::string& expected) {
    const std::string log = TakeLog();
    return log.size() >= expected.size() && !log.compare(log.size() - expected.size(), std::string::npos, expected);
}
#define CHECK_LOG(expected) do { const std::string log_ = TakeLog(); if (log_ != (expected)) { \
    ++failures; std::printf("FAIL line %d: '%s'\n", __LINE__, log_.c_str()); } } while (0)

struct Application : CWinAppEx {
    int commands = 0;
    BOOL InitInstance() override { SetRegistryKey(L"OpenMFC tests"); return TRUE; }
    void OnContainerCommand() { ++commands; }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Application, CWinAppEx)
    ON_COMMAND(containerCommand, &Application::OnContainerCommand)
    ON_COMMAND(ID_HELP, &Application::OnHelp)
    ON_COMMAND(ID_CONTEXT_HELP, &Application::OnContextHelp)
END_MESSAGE_MAP()
Application app;

// --- The object -------------------------------------------------------------

LRESULT CALLBACK ServerProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_PALETTECHANGED) { Log("PaletteChanged"); return 0; }
    if (message == WM_QUERYNEWPALETTE) { Log("QueryNewPalette"); return 1; }
    return ::DefWindowProc(window, message, wParam, lParam);
}

struct Server final : IOleObject, IOleInPlaceObject, IOleInPlaceActiveObject {
    const char* name;
    LONG references = 1;
    CComPtr<IOleClientSite> site;
    CComPtr<IOleInPlaceFrame> frame;
    CComPtr<IOleInPlaceUIWindow> document;
    HWND window = nullptr;
    RECT border{};
    HRESULT accelerator = S_FALSE, help = S_OK;

    explicit Server(const char* text) : name(text) {}
    ~Server() { CHECK(references == 1); }

    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        if (iid == IID_IUnknown || iid == IID_IOleObject) *object = static_cast<IOleObject*>(this);
        else if (iid == IID_IOleWindow || iid == IID_IOleInPlaceObject) *object = static_cast<IOleInPlaceObject*>(this);
        else if (iid == IID_IOleInPlaceActiveObject) *object = static_cast<IOleInPlaceActiveObject*>(this);
        else { *object = nullptr; return E_NOINTERFACE; }
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }

    HRESULT Activate() {
        if (frame) return S_OK;
        CComQIPtr<IOleInPlaceSite> place(site);
        if (!place || place->CanInPlaceActivate() != S_OK) return E_FAIL;
        HWND parent = nullptr;
        place->GetWindow(&parent);
        window = ::CreateWindow(L"OpenMFC test server", L"", WS_CHILD, 0, 0, 50, 50, parent, nullptr,
                                ::GetModuleHandle(nullptr), nullptr);
        place->OnInPlaceActivate();
        place->OnUIActivate();
        RECT position, clip;
        OLEINPLACEFRAMEINFO information = {sizeof(information)};
        const HRESULT result = place->GetWindowContext(&frame, &document, &position, &clip, &information);
        if (FAILED(result)) return result;
        frame->SetActiveObject(this, L"Object");
        if (document) document->SetActiveObject(this, L"Object");
        return S_OK;
    }
    void Deactivate() {
        if (!frame) return;
        frame->SetActiveObject(nullptr, nullptr);
        if (document) document->SetActiveObject(nullptr, nullptr);
        frame.Release();
        document.Release();
        CComQIPtr<IOleInPlaceSite> place(site);
        place->OnUIDeactivate(FALSE);
        ::DestroyWindow(window);
        window = nullptr;
        place->OnInPlaceDeactivate();
    }

    STDMETHODIMP DoVerb(LONG, LPMSG, IOleClientSite* client, LONG, HWND, LPCRECT) override { site = client; return Activate(); }
    STDMETHODIMP Close(DWORD) override { Deactivate(); return S_OK; }
    STDMETHODIMP SetClientSite(IOleClientSite* client) override { site = client; return S_OK; }
    STDMETHODIMP GetClientSite(IOleClientSite** client) override { return site.CopyTo(client); }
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
    STDMETHODIMP Advise(IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unadvise(DWORD) override { return S_OK; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* status) override { *status = 0; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    STDMETHODIMP GetWindow(HWND* result) override { *result = window; return window ? S_OK : E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL enter) override { Log("%s.Help%d", name, enter); return help; }
    STDMETHODIMP InPlaceDeactivate() override { Deactivate(); return S_OK; }
    STDMETHODIMP UIDeactivate() override { Deactivate(); return S_OK; }
    STDMETHODIMP SetObjectRects(LPCRECT, LPCRECT) override { return S_OK; }
    STDMETHODIMP ReactivateAndUndo() override { return E_NOTIMPL; }

    STDMETHODIMP TranslateAccelerator(LPMSG message) override { Log("%s.Key%u", name, unsigned(message->wParam)); return accelerator; }
    STDMETHODIMP OnFrameWindowActivate(BOOL active) override { Log("%s.Frame%d", name, active); return S_OK; }
    STDMETHODIMP OnDocWindowActivate(BOOL active) override { Log("%s.Document%d", name, active); return S_OK; }
    STDMETHODIMP ResizeBorder(LPCRECT rect, IOleInPlaceUIWindow* from, BOOL isFrame) override {
        CHECK(from == (isFrame ? static_cast<IOleInPlaceUIWindow*>(frame) : document.p));
        border = *rect;
        Log("%s.Resize%d", name, isFrame);
        return S_OK;
    }
    STDMETHODIMP EnableModeless(BOOL enable) override { Log("%s.Modeless%d", name, enable); return S_OK; }
};

// --- The container ------------------------------------------------------------

struct Item final : COleClientItem {
    BOOL bars = FALSE, title = FALSE, fail = FALSE;
    HACCEL accelerators = nullptr;

    explicit Item(COleDocument* document) : COleClientItem(document) {}
    void Fail() const { if (fail) AfxThrowUserException(); }
    void OnGetItemPosition(CRect& position) override { position.SetRect(0, 0, 50, 50); }
    BOOL OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, LPOLEINPLACEFRAMEINFO information) override {
        const BOOL result = COleClientItem::OnGetWindowContext(frame, document, information);
        if (information) information->haccel = accelerators;
        return result;
    }
    void OnInsertMenus(CMenu* menu, LPOLEMENUGROUPWIDTHS widths) override {
        Fail();
        Log("InsertMenus%d", menu ? int(menu->GetMenuItemCount()) : -1);
        widths->width[0] = 3;
    }
    void OnSetMenu(CMenu* menu, HOLEMENU descriptor, HWND window) override {
        Fail();
        Log("SetMenu%d%d%d", menu != nullptr, descriptor != nullptr, window != nullptr);
    }
    void OnRemoveMenus(CMenu* menu) override { Fail(); Log("RemoveMenus%d", int(menu->GetMenuItemCount())); }
    BOOL OnUpdateFrameTitle() override { Fail(); Log("Title"); return title; }
    BOOL OnShowControlBars(CFrameWnd*, BOOL show) override { Log("Bars%d", show); return bars; }
};

}  // namespace

struct Document final : COleDocument {
    DECLARE_DYNCREATE(Document)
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

template<class Base>
struct Frame final : Base {
    int modal = 0, helpExits = 0;
    CWnd* messageBar = nullptr;
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        // An MDI frame needs a menu for its client window.
        if (!(create.style & WS_CHILD) && !create.hMenu) {
            create.hMenu = ::CreateMenu();
            ::AppendMenu(create.hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(::CreatePopupMenu()), L"Window");
        }
        return Base::PreCreateWindow(create);
    }
    void BeginModalState() override { ++modal; Base::BeginModalState(); }
    void EndModalState() override { --modal; Base::EndModalState(); }
    void ExitHelpMode() override { ++helpExits; Base::ExitHelpMode(); }
    CWnd* GetMessageBar() override { return messageBar; }
};

HACCEL MakeAccelerators(WORD key, WORD command) {
    ACCEL entry = {FVIRTKEY, key, command};
    return ::CreateAcceleratorTable(&entry, 1);
}

struct Template final : CSingleDocTemplate {
    Template() : CSingleDocTemplate(1, RUNTIME_CLASS(Document), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(View)) {}
};

// A document with a view and an item. FrameType is the frame around the view.
template<class FrameType>
struct Container {
    Template* files = new Template;
    Document* document = new Document;
    FrameType* frame = new FrameType;
    View* view = nullptr;
    Item* item = nullptr;
    Server server;

    Container(const char* name, CWnd* parent) : server(name) {
        app.AddDocTemplate(files);
        files->AddDocument(document);
        CCreateContext context;
        context.m_pCurrentDoc = document;
        context.m_pNewViewClass = RUNTIME_CLASS(View);
        const DWORD style = parent ? WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW : WS_OVERLAPPEDWINDOW;
        if constexpr (std::is_base_of_v<CMDIChildWnd, FrameType>)
            CHECK(frame->Create(nullptr, L"Child", style, CRect(0, 0, 300, 200), static_cast<CMDIFrameWnd*>(parent), &context));
        else
            CHECK(frame->Create(nullptr, L"Main", style, CRect(0, 0, 400, 300), nullptr, nullptr, 0, &context));
        POSITION position = document->GetFirstViewPosition();
        view = static_cast<View*>(document->GetNextView(position));
        frame->SetActiveView(view);
        item = new Item(document);
        item->m_lpObject = &server;
        server.AddRef();
        item->accelerators = MakeAccelerators(VK_F9, containerCommand);
    }
    void Activate() {
        CHECK(item->DoVerb(OLEIVERB_SHOW, view));
        CHECK(server.frame);
        TakeLog();
    }
    // After the windows are gone.
    void Delete() {
        server.site.Release();  // a part of the item
        delete document;
        CHECK(server.references == 1 && !server.frame);
    }
};

BOOL SendKey(CFrameWnd* frame, WPARAM key) {
    MSG message = {frame->m_hWnd, WM_KEYDOWN, key, 1};
    return frame->PreTranslateMessage(&message);
}

HRESULT AskFrame(IOleInPlaceFrame* frame, WPARAM key, UINT id = WM_KEYDOWN) {
    MSG message = {nullptr, id, key, 1};
    HWND window = nullptr;
    frame->GetWindow(&window);
    message.hwnd = window;
    return frame->TranslateAccelerator(&message, 0);
}

int TakeHelpCommands(CFrameWnd* frame) {
    int count = 0;
    for (MSG message; ::PeekMessage(&message, frame->m_hWnd, WM_COMMAND, WM_COMMAND, PM_REMOVE);)
        count += LOWORD(message.wParam) == ID_CONTEXT_HELP;
    return count;
}

// What the frame does for the object. main is the frame with the menu.
template<class MainFrame, class Place>
void TestObject(MainFrame* main, Place& place) {
    Server& server = place.server;
    Item& item = *place.item;
    IOleInPlaceFrame* frame = server.frame;
    const bool isChild = static_cast<CFrameWnd*>(place.frame) != main;
    CHECK(!server.document == !isChild);

    HWND window = nullptr;
    CHECK(frame->GetWindow(&window) == S_OK && window == main->m_hWnd);
    CComQIPtr<IOleInPlaceUIWindow> same(frame);
    CComQIPtr<IOleCommandTarget> commands(frame);
    CHECK(same == frame && commands);
    CHECK(!CComQIPtr<IDispatch>(frame));
    // Only a document object may send commands.
    OLECMD command = {OLECMDID_SAVE, 0};
    CHECK(commands->QueryStatus(nullptr, 1, &command, nullptr) == OLECMDERR_E_UNKNOWNGROUP);
    CHECK(commands->Exec(nullptr, OLECMDID_SAVE, 0, nullptr, nullptr) == OLECMDERR_E_UNKNOWNGROUP);
    TakeLog();

    // Borders.
    RECT all, client;
    CHECK(frame->GetBorder(&all) == S_OK);
    CHECK_LOG("Bars0");
    item.bars = TRUE;
    CHECK(frame->GetBorder(&all) == S_OK);
    CHECK_LOG("Bars0 Bars1");
    item.bars = FALSE;
    main->GetClientRect(&client);
    CHECK(all.right > all.left && all.bottom > all.top && all.right <= client.right && all.bottom <= client.bottom);
    const RECT widths = {10, 20, 3, 4}, none = {};
    CHECK(frame->RequestBorderSpace(&widths) == S_OK && ::EqualRect(main->m_rectBorder, &none));
    CHECK(frame->SetBorderSpace(&widths) == S_OK && ::EqualRect(main->m_rectBorder, &widths));
    CHECK(LogEndsWith("Bars0"));  // a dockable frame also arranges its panes
    RECT again;
    CHECK(frame->GetBorder(&again) == S_OK && ::EqualRect(&again, &all) && ::EqualRect(main->m_rectBorder, &widths));
    CHECK(frame->SetBorderSpace(nullptr) == S_OK && ::EqualRect(main->m_rectBorder, &none));
    CHECK(LogEndsWith("Bars1"));
    if (server.document) {
        CHECK(server.document->GetWindow(&window) == S_OK && window == place.frame->m_hWnd);
        CHECK(server.document->SetBorderSpace(&widths) == S_OK && ::EqualRect(place.frame->m_rectBorder, &widths));
        CHECK(server.document->SetBorderSpace(nullptr) == S_OK && ::EqualRect(place.frame->m_rectBorder, &none));
        TakeLog();
    }

    // A new size.
    server.border = none;
    main->GetWindowRect(&client);
    main->SetWindowPos(nullptr, 0, 0, client.right - client.left + 50, client.bottom - client.top + 40, SWP_NOZORDER | SWP_NOMOVE);
    CHECK(TakeLog().find(std::string(server.name) + ".Resize1") != std::string::npos);
    CHECK(frame->GetBorder(&again) == S_OK && again.right >= all.right + 50 && again.bottom >= all.bottom + 40);
    TakeLog();
    main->RecalcLayout(FALSE);
    CHECK_LOG("");
    if (isChild) {
        place.frame->CFrameWnd::RecalcLayout();
        CHECK_LOG(std::string(server.name) + ".Resize0");
    }

    // Menus. The item does the work.
    CMenu menu;
    menu.CreateMenu();
    menu.AppendMenu(MF_STRING, 5, L"One");
    OLEMENUGROUPWIDTHS groups = {};
    CHECK(frame->InsertMenus(menu, &groups) == S_OK && groups.width[0] == 3);
    CHECK(frame->SetMenu(menu, nullptr, server.window) == S_OK && frame->SetMenu(nullptr, nullptr, nullptr) == S_OK);
    CHECK(frame->RemoveMenus(menu) == S_OK);
    CHECK_LOG("InsertMenus1 SetMenu101 SetMenu000 RemoveMenus1");
    item.fail = TRUE;
    CHECK(frame->InsertMenus(menu, &groups) == E_UNEXPECTED && frame->SetMenu(menu, nullptr, nullptr) == E_UNEXPECTED);
    CHECK(frame->RemoveMenus(menu) == E_UNEXPECTED && frame->SetActiveObject(&server, L"Name") == E_UNEXPECTED);
    item.fail = FALSE;

    // The object and its name.
    TakeLog();
    const LONG references = server.references;
    CHECK(frame->SetActiveObject(&server, L"Name") == S_OK && server.references == references);
    CHECK_LOG("Title");
    CHECK(frame->SetActiveObject(&server, nullptr) == S_OK && server.references == references);
    CHECK(frame->SetActiveObject(nullptr, nullptr) == S_OK && server.references == references - 1);
    CHECK_LOG("");
    main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0);
    CHECK(!SendKey(main, 'A'));
    CHECK_LOG("");
    CHECK(frame->SetActiveObject(&server, L"Name") == S_OK && server.references == references);
    TakeLog();

    // Status text.
    CHECK(frame->SetStatusText(L"nowhere") == S_OK);
    CStatic bar;
    CString text;
    CHECK(bar.Create(L"", WS_CHILD, CRect(0, 0, 10, 10), main));
    main->messageBar = &bar;
    CHECK(frame->SetStatusText(L"Status") == S_OK);
    bar.GetWindowText(text);
    CHECK(text == L"Status");
    CHECK(frame->SetStatusText(nullptr) == S_OK && bar.GetWindowTextLength() == 0);
    main->messageBar = nullptr;
    bar.DestroyWindow();

    // Modal states, in both directions.
    CHECK(frame->EnableModeless(FALSE) == S_OK && frame->EnableModeless(FALSE) == S_OK && main->modal == 2);
    CHECK(frame->EnableModeless(TRUE) == S_OK && frame->EnableModeless(TRUE) == S_OK && main->modal == 0);
    TakeLog();
    const std::string prefix = std::string(server.name) + ".";
    app.EnableModeless(FALSE);
    CHECK_LOG(prefix + "Modeless0");
    app.EnableModeless(FALSE);
    app.EnableModeless(TRUE);
    CHECK_LOG("");
    app.EnableModeless(TRUE);
    CHECK_LOG(prefix + "Modeless1");
    app.EnableModeless(TRUE);
    CHECK_LOG("");

    // Keys: the object first, then the container. The object can ask for the
    // accelerators that the container has for this time.
    server.accelerator = S_OK;
    CHECK(SendKey(main, VK_F9) && AskFrame(frame, VK_F9) == S_OK && app.commands == 0);
    CHECK_LOG(prefix + "Key120 " + prefix + "Key120");
    server.accelerator = S_FALSE;
    main->m_hAccelTable = MakeAccelerators(VK_F8, frameCommand);
    CHECK(AskFrame(frame, VK_F9) == S_OK && app.commands == 1);
    CHECK(!SendKey(main, VK_F9) && app.commands == 1);
    CHECK(AskFrame(frame, VK_F8) == S_FALSE && SendKey(main, VK_F8));
    CHECK(AskFrame(frame, 0, WM_MOUSEMOVE) == S_FALSE);
    ::DestroyAcceleratorTable(main->m_hAccelTable);
    main->m_hAccelTable = nullptr;
    app.commands = 0;
    TakeLog();

    // Activation. Nothing is said to an object in a disabled frame.
    main->SendMessage(WM_ACTIVATE, WA_INACTIVE, 0);
    main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0);
    CHECK_LOG(prefix + "Frame0 " + prefix + "Frame1");
    ::EnableWindow(main->m_hWnd, FALSE);
    TakeLog();
    main->SendMessage(WM_ACTIVATE, WA_INACTIVE, 0);
    CHECK_LOG("");
    ::EnableWindow(main->m_hWnd, TRUE);
    main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0);
    TakeLog();

    // Help.
    TakeHelpCommands(main);
    CHECK(frame->ContextSensitiveHelp(TRUE) == S_OK && TakeHelpCommands(main) == 1);
    CHECK_LOG(prefix + "Help1");
    server.help = E_FAIL;
    CHECK(frame->ContextSensitiveHelp(TRUE) == E_UNEXPECTED && TakeHelpCommands(main) == 0);
    server.help = S_OK;
    main->helpExits = 0;
    CHECK(frame->ContextSensitiveHelp(FALSE) == S_OK && main->helpExits == 1);
    TakeLog();

    // Palettes.
    main->SendMessage(WM_PALETTECHANGED, reinterpret_cast<WPARAM>(main->m_hWnd));
    CHECK_LOG("PaletteChanged");
    CHECK(main->SendMessage(WM_QUERYNEWPALETTE) == TRUE);
    CHECK_LOG("QueryNewPalette");
}

template<class FrameType>
void TestSingle() {
    Container<FrameType> place("one", nullptr);
    app.m_pMainWnd = place.frame;
    place.Activate();
    TestObject(place.frame, place);

    // The interface outlives the activation.
    CComPtr<IOleInPlaceFrame> kept(place.server.frame);
    HWND window = nullptr, expected = place.frame->m_hWnd;
    place.item->Close();
    CHECK(!place.server.frame && kept->GetWindow(&window) == S_OK && window == expected);
    kept.Release();
    TakeLog();
    place.frame->RecalcLayout();
    CHECK(!SendKey(place.frame, VK_F9));
    CHECK_LOG("");

    // The frame is closed while the object is active.
    place.Activate();
    place.item->Close();
    app.m_pMainWnd = nullptr;
    place.frame->DestroyWindow();
    place.Delete();
}

template<class MainFrame, class ChildFrame>
void TestMultiple() {
    auto* main = new MainFrame;
    CHECK(main->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400)));
    app.m_pMainWnd = main;
    Container<ChildFrame> one("one", main), two("two", main);
    main->MDIActivate(one.frame);
    one.Activate();
    TestObject(main, one);

    // Another child frame takes the menu and the borders.
    const RECT widths = {10, 0, 0, 0}, none = {};
    one.server.frame->SetBorderSpace(&widths);
    TakeLog();
    main->MDIActivate(two.frame);
    CHECK(::EqualRect(main->m_rectBorder, &none));
    CHECK(TakeLog().find("one.Document0 Bars1 Bars1 SetMenu000") != std::string::npos);
    main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0);
    CHECK_LOG("");
    main->MDIActivate(one.frame);
    CHECK(TakeLog().find("one.Document1") != std::string::npos);
    main->SendMessage(WM_ACTIVATE, WA_ACTIVE, 0);
    CHECK_LOG("one.Frame1");

    // Two objects: a modal state and help concern both of them.
    main->MDIActivate(two.frame);
    two.Activate();
    app.EnableModeless(FALSE);
    app.EnableModeless(TRUE);
    CHECK_LOG("one.Modeless0 two.Modeless0 one.Modeless1 two.Modeless1");
    TakeHelpCommands(main);
    CHECK(two.server.frame->ContextSensitiveHelp(TRUE) == S_OK && TakeHelpCommands(main) == 1);
    CHECK_LOG("one.Help1 two.Help1");
    one.server.help = E_FAIL;
    CHECK(two.server.frame->ContextSensitiveHelp(TRUE) == E_UNEXPECTED && TakeHelpCommands(main) == 0);
    CHECK_LOG("one.Help1");

    one.item->Close();
    two.item->Close();
    app.m_pMainWnd = nullptr;
    main->DestroyWindow();
    one.Delete();
    two.Delete();
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit() && app.InitInstance());
    WNDCLASS type = {};
    type.lpfnWndProc = ServerProc;
    type.hInstance = ::GetModuleHandle(nullptr);
    type.lpszClassName = L"OpenMFC test server";
    CHECK(::RegisterClass(&type));

    TestSingle<Frame<CFrameWnd>>();
    TestSingle<Frame<CFrameWndEx>>();
    TestMultiple<Frame<CMDIFrameWnd>, Frame<CMDIChildWnd>>();
    TestMultiple<Frame<CMDIFrameWndEx>, Frame<CMDIChildWndEx>>();
    std::printf(failures ? "container frames: %d failures\n" : "container frames: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
