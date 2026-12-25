// COleIPFrameWnd without a running server: the frame of an object that is
// active in place lies around the object, whatever bars and borders it has,
// shares its menus with the container and uses the container's status bar and
// accelerators, and its bars can be in the windows of the container.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxdocob.h>
#include <afxpriv.h>
#include <cstdio>
#include <initializer_list>
#include <string>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Application : CWinApp {} app;

HMENU MakeMenu(std::initializer_list<const wchar_t*> names) {
    HMENU menu = ::CreateMenu();
    for (const wchar_t* name : names) {
        if (!*name) {
            ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            continue;
        }
        HMENU popup = ::CreatePopupMenu();
        ::AppendMenuW(popup, MF_STRING, 100, L"Command");
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(popup), name);
    }
    return menu;
}
std::wstring Names(HMENU menu) {
    std::wstring result;
    for (int i = 0; menu && i < ::GetMenuItemCount(menu); ++i) {
        wchar_t text[40] = L"";
        ::GetMenuStringW(menu, i, text, 40, MF_BYPOSITION);
        result += text;
        result += L'|';
    }
    return result;
}

// The window of a container.
struct Container final : IOleInPlaceFrame {
    LONG references = 1;
    HRESULT insert = S_OK, accelerator = S_FALSE;
    std::wstring status;
    int keys = 0, removals = 0;
    STDMETHODIMP QueryInterface(REFIID, void** object) override { *object = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP GetWindow(HWND*) override { return E_FAIL; }
    STDMETHODIMP ContextSensitiveHelp(BOOL) override { return S_OK; }
    STDMETHODIMP GetBorder(LPRECT) override { return E_NOTIMPL; }
    STDMETHODIMP RequestBorderSpace(LPCBORDERWIDTHS) override { return S_OK; }
    STDMETHODIMP SetBorderSpace(LPCBORDERWIDTHS) override { return S_OK; }
    STDMETHODIMP SetActiveObject(IOleInPlaceActiveObject*, LPCOLESTR) override { return S_OK; }
    STDMETHODIMP InsertMenus(HMENU menu, LPOLEMENUGROUPWIDTHS widths) override {
        if (FAILED(insert)) return insert;
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(::CreatePopupMenu()), L"File");
        ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(::CreatePopupMenu()), L"Window");
        widths->width[0] = widths->width[4] = 1;
        return S_OK;
    }
    STDMETHODIMP SetMenu(HMENU, HOLEMENU, HWND) override { return S_OK; }
    STDMETHODIMP RemoveMenus(HMENU menu) override {
        ++removals;
        CHECK(Names(menu) == L"File|Window|");   // without the menus of the object
        while (::DeleteMenu(menu, 0, MF_BYPOSITION)) {}
        return S_OK;
    }
    STDMETHODIMP SetStatusText(LPCOLESTR text) override { status = text ? text : L""; return S_OK; }
    STDMETHODIMP EnableModeless(BOOL) override { return S_OK; }
    STDMETHODIMP TranslateAccelerator(LPMSG, WORD) override { ++keys; return accelerator; }
};

struct ToolBar final : CToolBar {
    int updates = 0;
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override { ++updates; }
};
}  // namespace

struct View final : CView {
    DECLARE_DYNCREATE(View)
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(View, CView)

struct Document final : COleServerDoc {
    DECLARE_DYNCREATE(Document)
    int closed = 0;
    Document() { m_bAutoDelete = FALSE; }
    ~Document() override = default;
    COleServerItem* OnGetEmbeddedItem() override { return nullptr; }
    void OnCloseDocument() override { ++closed; }
};
IMPLEMENT_DYNCREATE(Document, COleServerDoc)

namespace {
struct Frame final : COleIPFrameWnd {
    using COleIPFrameWnd::m_frameInfo;
    using COleIPFrameWnd::m_hOleMenu;
    using COleIPFrameWnd::m_hSharedMenu;
    using COleIPFrameWnd::m_lpFrame;
    using COleIPFrameWnd::m_menuWidths;
    using COleIPFrameWnd::m_pMainFrame;
    using COleIPFrameWnd::m_rectClip;
    using COleIPFrameWnd::m_rectPos;
    using COleIPFrameWnd::BuildSharedMenu;
    using COleIPFrameWnd::DestroySharedMenu;
    int layouts = 0;
    CRect requested;
    void RecalcLayout(BOOL notify) override { ++layouts; COleIPFrameWnd::RecalcLayout(notify); }
    void OnRequestPositionChange(LPCRECT position) override { requested = position; }
    void PostNcDestroy() override {}
};

struct Place {
    CWnd* host = new CWnd;
    CMultiDocTemplate* files;
    Document* document = new Document;
    Container container;
    Frame* frame = new Frame;
    View* view = nullptr;

    explicit Place(DWORD style) {
        files = new CMultiDocTemplate(1, RUNTIME_CLASS(Document), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(View));
        app.AddDocTemplate(files);
        files->AddDocument(document);
        CHECK(host->CreateEx(0, AfxRegisterWndClass(0), L"Container", WS_OVERLAPPEDWINDOW, CRect(0, 0, 700, 600), nullptr, 0));
        CCreateContext context;
        context.m_pCurrentDoc = document;
        context.m_pNewViewClass = RUNTIME_CLASS(View);
        CHECK(frame->LoadFrame(4321, style, host, &context));
        CHECK(frame->GetDlgCtrlID() == 4321 && !(frame->GetExStyle() & WS_EX_CLIENTEDGE) && frame->layouts == 1);
        view = static_cast<View*>(frame->GetDescendantWindow(AFX_IDW_PANE_FIRST));
        CHECK(view);
        frame->SetActiveView(view);
    }
    // In the coordinates of the container.
    CRect Bounds(CWnd* window, bool client = false) const {
        CRect rect;
        if (client) {
            window->GetClientRect(&rect);
            window->ClientToScreen(&rect);
        } else {
            window->GetWindowRect(&rect);
        }
        host->ScreenToClient(&rect);
        return rect;
    }
    void End() {
        frame->DestroyWindow();
        CHECK(document->closed == 1 && !document->GetFirstViewPosition());
        frame->m_lpFrame = nullptr;
        delete frame;
        host->DestroyWindow();
        delete host;
        delete document;
    }
};

void TestLayout() {
    const CRect position(100, 90, 400, 300), everything(0, 0, 1000, 1000);
    for (const DWORD style : {DWORD(WS_CHILD), DWORD(WS_CHILD | WS_BORDER)}) {
        // The view covers the border of the frame, too.
        CRect visible = position;
        if (style & WS_BORDER) visible.InflateRect(::GetSystemMetrics(SM_CXBORDER), ::GetSystemMetrics(SM_CYBORDER));
        Place place(style);
        Frame* frame = place.frame;
        // The object fills the client area of the view.
        frame->RepositionFrame(position, everything);
        CHECK(place.Bounds(place.view, true) == visible && frame->m_rectPos == position);
        ToolBar bar;
        CHECK(bar.CreateEx(frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP));
        const UINT buttons[] = {100, 101};
        CHECK(bar.SetButtons(buttons, 2));
        const CRect before = place.Bounds(frame);
        frame->RepositionFrame(position, everything);
        const CRect full = place.Bounds(frame);
        CHECK(place.Bounds(place.view, true) == visible && full.top < before.top && full.bottom == before.bottom);
        CHECK(place.Bounds(&bar).bottom <= position.top);

        // The container shows only a part of the frame; the object stays where it is.
        const CRect clip(150, 120, 300, 250);
        frame->RepositionFrame(position, clip);
        CHECK(place.Bounds(frame) == clip && place.Bounds(place.view, true) == visible);
        const int layouts = frame->layouts;
        frame->RepositionFrame(nullptr, everything);
        CHECK(frame->layouts == layouts + 1 && place.Bounds(frame) == full);
        frame->RepositionFrame(position, CRect(500, 500, 600, 600));
        CHECK(place.Bounds(frame).IsRectEmpty());

        // The view wants a new layout and hears the position; the user drags the frame.
        frame->RepositionFrame(position, everything);
        CRect told;
        CHECK(frame->SendMessage(WM_RECALCPARENT, 0, reinterpret_cast<LPARAM>(&told)) == TRUE && told == position);
        CRect dragged = full;
        dragged.InflateRect(0, 0, 40, 30);
        place.host->ClientToScreen(&dragged);
        frame->ScreenToClient(&dragged);
        frame->SendMessage(WM_SIZECHILD, 0, reinterpret_cast<LPARAM>(&dragged));
        if (!(style & WS_BORDER)) CHECK(frame->requested.right == position.right + 40 && frame->requested.bottom == position.bottom + 30);
        bar.DestroyWindow();
        place.End();
    }
}

void TestMenus() {
    Place place(WS_CHILD);
    Frame* frame = place.frame;
    frame->m_lpFrame = &place.container;
    ::DestroyMenu(place.files->m_hMenuInPlaceServer);
    const HMENU own = place.files->m_hMenuInPlaceServer = MakeMenu({L"Edit", L"Format", L"", L"Object", L"", L"Help"});
    CHECK(frame->BuildSharedMenu() && frame->m_hOleMenu);
    CHECK(Names(frame->m_hSharedMenu) == L"File|Edit|Format|Object|Window|Help|");
    const LONG expected[] = {1, 2, 0, 1, 1, 1};
    for (int i = 0; i < 6; ++i) CHECK(frame->m_menuWidths.width[i] == expected[i]);
    frame->DestroySharedMenu();
    CHECK(!frame->m_hSharedMenu && !frame->m_hOleMenu && place.container.removals == 1);
    CHECK(Names(own) == L"Edit|Format||Object||Help|" && ::IsMenu(::GetSubMenu(own, 0)));
    frame->DestroySharedMenu();
    CHECK(place.container.removals == 1);

    place.container.insert = E_FAIL;
    CHECK(!frame->BuildSharedMenu() && !frame->m_hSharedMenu);
    place.End();
}

void TestContainerWindows() {
    Place place(WS_CHILD);
    Frame* frame = place.frame;
    frame->m_lpFrame = &place.container;

    // Status text and keys.
    CHECK(frame->SendMessage(WM_SETMESSAGESTRING, 0, reinterpret_cast<LPARAM>(L"text")) == 0 && place.container.status == L"text");
    CHECK(frame->SendMessage(WM_SETMESSAGESTRING, 0, 0) == 0 && place.container.status.empty());
    ACCEL key = {FVIRTKEY, VK_F9, 5};
    frame->m_frameInfo.haccel = ::CreateAcceleratorTableW(&key, 1);
    frame->m_frameInfo.cAccelEntries = 1;
    MSG message = {place.view->m_hWnd, WM_KEYDOWN, VK_F9, 1};
    CHECK(!frame->PreTranslateMessage(&message) && place.container.keys == 1);
    place.container.accelerator = S_OK;
    CHECK(frame->PreTranslateMessage(&message) && place.container.keys == 2);
    message.message = WM_MOUSEMOVE;
    CHECK(!frame->PreTranslateMessage(&message) && place.container.keys == 2);
    ::DestroyAcceleratorTable(frame->m_frameInfo.haccel);
    frame->m_frameInfo.haccel = nullptr;

    // A bar in the main window of the container. It is updated with the frame
    // of the object, but not together with the frame's own bars.
    CWnd window;
    CHECK(window.CreateEx(0, AfxRegisterWndClass(0), L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300), nullptr, 0));
    auto* main = new COleCntrFrameWnd(frame);
    main->Attach(window.Detach());
    const HWND handle = main->m_hWnd;
    frame->m_pMainFrame = main;
    ToolBar inside, outside;
    CHECK(inside.CreateEx(frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 0, 0, 0), 700));
    CHECK(outside.CreateEx(main, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP));
    frame->SendMessage(WM_IDLEUPDATECMDUI, TRUE, 0);
    CHECK(outside.updates == 1 && inside.updates == 0);

    // The command that shows and hides it.
    CHECK(frame->OnCmdMsg(AFX_IDW_TOOLBAR, CN_COMMAND, nullptr, nullptr) && !outside.IsVisible());
    CHECK(frame->OnCmdMsg(AFX_IDW_TOOLBAR, CN_COMMAND, nullptr, nullptr) && outside.IsVisible());
    CHECK(!frame->OnCmdMsg(AFX_IDW_STATUS_BAR, CN_COMMAND, nullptr, nullptr));

    inside.DestroyWindow();
    frame->DestroyWindow();
    CHECK(!outside.m_hWnd && ::IsWindow(handle));   // the window is the container's
    frame->m_lpFrame = nullptr;
    delete frame;
    CHECK(::IsWindow(handle));
    ::DestroyWindow(handle);
    place.host->DestroyWindow();
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    TestLayout();
    TestMenus();
    TestContainerWindows();
    std::printf(failures ? "in-place frames: %d failures\n" : "in-place frames: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
