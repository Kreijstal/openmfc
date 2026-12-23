// Small classes of the core library: controls, documents, help, gestures, internet
// files and the windows around OLE controls. Runs against either library.
#include <afxwin.h>
#include <afxcmn.h>
#include <afxctl.h>
#include <afxhtml.h>
#include <afxinet.h>
#include <afxole.h>
#include <afxrich.h>
#include <mshtml.h>

#include <cstdio>
#include <cwchar>
#include <string>
#include <utility>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {
public:
    using CWinApp::m_eHelpType;
    int DoMessageBox(LPCTSTR text, UINT type, UINT help) override {
        CHECK(std::wcscmp(text, L"text") == 0 && type == MB_YESNO && help == 5);
        return IDNO;
    }
} app;

class Window : public CWnd {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        canceled += message == WM_CANCELMODE;
        return CWnd::WindowProc(message, wp, lp);
    }
    void WinHelp(DWORD_PTR data, UINT command) override { Help(0, data, command); }
    void HtmlHelp(DWORD_PTR data, UINT command) override { Help(1, data, command); }
    CScrollBar* GetScrollBarCtrl(int bar) const override { return bar == SB_VERT ? scroll : nullptr; }
    using CWnd::PrepareForHelp;

    void Help(int kind, DWORD_PTR data, UINT command) {
        system = kind;
        help = data;
        opened = command;
    }
    CScrollBar* scroll = nullptr;
    int canceled = 0, system = -1;
    DWORD_PTR help = 0;
    UINT opened = 0;
};

void Create(Window& window) {
    CHECK(window.CreateEx(0, AfxRegisterWndClass(0), L"Core", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 420, 320), nullptr, 0));
}

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

void CheckGestures() {
    CGestureConfig config;
    CHECK(config.Get(GID_ZOOM) == 1 && config.Get(GID_ZOOM, FALSE) == 0);
    CHECK(config.Get(GID_ROTATE) == 0 && config.Get(GID_ROTATE, FALSE) == 1);
    CHECK(config.Get(GID_PAN) == 0x1a && config.Get(GID_PAN, FALSE) == 4);
    CHECK(config.Get(99) == MAXDWORD && !config.Modify(99, 1, 0));
    config.EnableZoom(FALSE);
    config.EnableRotate();
    config.EnableTwoFingerTap(FALSE);
    config.EnablePressAndTap(FALSE);
    CHECK(!config.IsZoomEnabled() && config.IsRotateEnabled() && !config.IsTwoFingerTapEnabled() && !config.IsPressAndTapEnabled());
    CHECK(config.Modify(GID_PAN, 6, 8) && config.Get(GID_PAN) == 0x16 && config.Get(GID_PAN, FALSE) == 8);
    CHECK(config.Modify(GID_ZOOM, 5, 5) && !config.Get(GID_ZOOM) && !config.Get(GID_ZOOM, FALSE));
}

void CheckHelp(Window& window) {
    app.m_eHelpType = afxWinHelp;
    window.WinHelpInternal(7, HELP_CONTEXT);
    CHECK(window.system == 0 && window.help == 7 && window.opened == HELP_CONTEXT);
    app.m_eHelpType = afxHTMLHelp;
    const struct { UINT command, html; } commands[] = {
        {HELP_CONTEXT, 15}, {HELP_FINDER, 0}, {HELP_CONTENTS, 1}, {HELP_CONTEXTPOPUP, HELP_CONTEXTPOPUP}, {HELP_QUIT, HELP_QUIT},
    };
    for (const auto& entry : commands) {
        window.WinHelpInternal(9, entry.command);
        CHECK(window.system == 1 && window.help == 9 && window.opened == entry.html);
    }
    app.m_eHelpType = afxWinHelp;

    Window child;
    CHECK(child.CreateEx(0, AfxRegisterWndClass(0), nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 20), &window, 9));
    window.canceled = child.canceled = 0;
    window.SetCapture();
    child.PrepareForHelp();
    CHECK(window.canceled == 1 && child.canceled == 2 && !::GetCapture());
}

void CheckScrolling(Window& window) {
    CScrollBar bar;
    CHECK(bar.Create(WS_CHILD | SBS_VERT, CRect(0, 0, 20, 100), &window, 3));
    window.scroll = &bar;
    SCROLLINFO info{};
    info.fMask = SIF_ALL;
    info.nMax = 100;
    info.nPos = 33;
    CHECK(window.SetScrollInfo(SB_VERT, &info, FALSE) && info.cbSize == sizeof(info) && bar.GetScrollPos() == 33);
    window.scroll = nullptr;
    CHECK(!window.CWnd::GetScrollBarCtrl(SB_VERT));
}

class Header : public CHeaderCtrl {
public:
    void DrawItem(LPDRAWITEMSTRUCT item) override { drawn = item->itemID; }
    using CHeaderCtrl::OnChildNotify;
    UINT drawn = 0;
};

class Combo : public CComboBox {
public:
    void DrawItem(LPDRAWITEMSTRUCT) override { calls += 1; }
    void MeasureItem(LPMEASUREITEMSTRUCT) override { calls += 10; }
    int CompareItem(LPCOMPAREITEMSTRUCT) override { calls += 100; return -1; }
    void DeleteItem(LPDELETEITEMSTRUCT) override { calls += 1000; }
    using CComboBox::OnChildNotify;
    int calls = 0;
};

template<class Control> class ImageControl : public Control {
public:
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        removed += !lp && (message == TVM_SETIMAGELIST || message == TCM_SETIMAGELIST);
        return Control::WindowProc(message, wp, lp);
    }
    int removed = 0;
};

void CheckControls(Window& window) {
    LRESULT result = 99;
    Header header;
    CHECK(header.Create(WS_CHILD, CRect(0, 0, 100, 20), &window, 4));
    DRAWITEMSTRUCT item{ODT_HEADER};
    item.itemID = 3;
    CHECK(header.OnChildNotify(WM_DRAWITEM, 0, reinterpret_cast<LPARAM>(&item), &result) && header.drawn == 3 && result == 99);
    CHECK(!header.OnChildNotify(WM_MEASUREITEM, 0, 0, &result));

    Combo combo;
    CHECK(combo.Create(WS_CHILD | CBS_DROPDOWNLIST, CRect(0, 0, 100, 100), &window, 5));
    combo.AddString(L"hello");
    CString text;
    combo.GetLBText(0, text);
    CHECK(text == L"hello");
    CHECK(Throws<COleException>([&] { combo.GetLBText(9, text); }) && text == L"hello");
    BYTE storage[200]{};
    const LPARAM data = reinterpret_cast<LPARAM>(storage);
    CHECK(combo.OnChildNotify(WM_DRAWITEM, 0, data, &result) && combo.OnChildNotify(WM_MEASUREITEM, 0, data, &result));
    CHECK(combo.OnChildNotify(WM_DELETEITEM, 0, data, &result) && result == 99);
    CHECK(combo.OnChildNotify(WM_COMPAREITEM, 0, data, &result) && result == -1 && combo.calls == 1111);
    CHECK(!combo.OnChildNotify(WM_COMMAND, 0, data, &result));

    CListBox list;
    CHECK(list.Create(WS_CHILD | LBS_HASSTRINGS, CRect(0, 0, 100, 100), &window, 6));
    CHECK(Throws<COleException>([&] { list.GetText(0, text); }));

    CPagerCtrl pager;
    CHECK(pager.Create(WS_CHILD | PGS_VERT, CRect(1, 2, 33, 44), &window, 7) && pager.GetDlgCtrlID() == 7);
    CHECK(std::strcmp(pager.GetRuntimeClass()->m_lpszClassName, "CPagerCtrl") == 0);
    CPagerCtrl lost;
    CHECK(!lost.Create(WS_CHILD, CRect(0, 0, 9, 9), nullptr, 8));

    CProgressCtrl progress;
    CHECK(progress.Create(WS_CHILD, CRect(0, 0, 99, 9), &window, 9));
    progress.SetRange32(-5, 70000);
    int lower = 0, upper = 0;
    progress.GetRange(lower, upper);
    CHECK(lower == -5 && upper == 70000);

    CImageList images;
    CHECK(images.Create(16, 16, 0, 1, 1));
    ImageControl<CTreeCtrl> tree;
    CHECK(tree.Create(WS_CHILD, CRect(0, 0, 9, 9), &window, 10));
    tree.SetImageList(&images, TVSIL_NORMAL);
    tree.DestroyWindow();
    CHECK(tree.removed == 1);
    ImageControl<CTabCtrl> tabs;
    CHECK(tabs.Create(WS_CHILD, CRect(0, 0, 9, 9), &window, 11));
    tabs.SetImageList(&images);
    tabs.DestroyWindow();
    CHECK(tabs.removed == 1);

    CHECK(AfxMessageBox(L"text", MB_YESNO, 5) == IDNO);
    text = L"keep";
    CHECK(!text.LoadString(54321) && text == L"keep");
}

void CheckRichEdit(Window& window) {
    CRichEditCtrl editor;
    CHECK(editor.Create(WS_CHILD | ES_MULTILINE, CRect(0, 0, 99, 99), &window, 12));
    WCHAR name[40];
    CHECK(::GetClassName(editor, name, 40) && std::wcscmp(name, L"RichEdit50W") == 0);
    editor.SetWindowText(L"one\r\ntwo longer\r\nx");
    WCHAR line[60]{};
    CHECK(editor.GetLine(1, line, 20) >= 10 && std::wcsncmp(line, L"two longer", 10) == 0);
    editor.SetSel(2, 6);
    long first = 0, last = 0;
    editor.GetSel(first, last);
    CHECK(first == 2 && last == 6);
    CHARFORMAT format{};
    format.dwMask = CFM_BOLD;
    CHECK(editor.SetDefaultCharFormat(format) && format.cbSize == sizeof(format));
    format.cbSize = 0;
    CHECK(editor.SetSelectionCharFormat(format) && format.cbSize == sizeof(format));
    PARAFORMAT paragraph{}, current{};
    paragraph.dwMask = PFM_ALIGNMENT;
    paragraph.wAlignment = PFA_CENTER;
    CHECK(editor.SetParaFormat(paragraph) && paragraph.cbSize == sizeof(paragraph));
    editor.GetParaFormat(current);
    CHECK(current.wAlignment == PFA_CENTER);
}

class RichView : public CRichEditView {
public:
    void OnInitialUpdate() override {}
};
class RichDocument : public CRichEditDoc {
public:
    CRichEditCntrItem* CreateClientItem(REOBJECT* object) const override {
        return new CRichEditCntrItem(object, const_cast<RichDocument*>(this));
    }
    using CDocument::m_bModified;
};

void CheckRichDocument(Window& window) {
    RichDocument document;
    document.m_bAutoDelete = FALSE;
    CHECK(!document.GetView());
    auto* view = new RichView;
    document.AddView(view);
    CHECK(view->Create(nullptr, nullptr, WS_CHILD, CRect(0, 0, 99, 99), &window, 13));
    CHECK(document.GetView() == view && !document.IsModified());
    document.SetModifiedFlag(TRUE);
    CHECK(document.IsModified() && view->GetRichEditCtrl().GetModify() && !document.m_bModified);
    document.SetModifiedFlag(FALSE);
    CHECK(!document.IsModified());
    document.SetPathName(L"C:\\x\\b.rtf", FALSE);
    CHECK(document.GetTitle() == L"b.rtf" && document.GetPathName() == L"C:\\x\\b.rtf");
    document.RemoveView(view);
}

// COM stand-ins for a browser, its document and the persistence of the document.
std::wstring calls;
struct Stand {
    void** table;
    HRESULT dirty = S_FALSE;
} browser, page, storage;

template<int Slot> HRESULT __stdcall Method(Stand* self, void* a, void* b) {
    if (self == &browser && Slot == 11) calls += std::wstring(L"go ") + static_cast<BSTR>(a) + L";";
    if (self == &browser && Slot == 18) *static_cast<void**>(a) = &page;
    if (self == &storage && Slot == 4) return self->dirty;
    if (self == &storage && Slot == 6) {
        calls += b ? L"save;" : L"copy;";
        return static_cast<IStream*>(a)->Write("<html>", 6, nullptr);
    }
    if (self == &storage && Slot == 8) calls += L"init;";
    return S_OK;
}
HRESULT __stdcall Query(Stand*, REFIID id, void** result) {
    *result = id == __uuidof(IPersistStreamInit) ? &storage : id == __uuidof(IHTMLDocument2) ? &page : nullptr;
    return *result ? S_OK : E_NOINTERFACE;
}
ULONG __stdcall Count(Stand*) { return 5; }
template<int... Slots> void Fill(std::integer_sequence<int, Slots...>) {
    static void* table[] = {reinterpret_cast<void*>(&Method<Slots>)...};
    table[0] = reinterpret_cast<void*>(&Query);
    table[1] = table[2] = reinterpret_cast<void*>(&Count);
    browser.table = page.table = storage.table = table;
}

class HtmlView : public CHtmlEditView {
public:
    explicit HtmlView(CDocument& document) : document_(document) {
        m_pBrowserApp.p = reinterpret_cast<IWebBrowser2*>(&browser);
        document_.AddView(this);
    }
    ~HtmlView() {
        document_.RemoveView(this);
        m_pBrowserApp.p = nullptr;
    }
    LPCTSTR GetStartDocument() override { return L"start"; }

private:
    CDocument& document_;
};
class HtmlDocument : public CHtmlEditDoc {
public:
    void OnDocumentEvent(DocumentEvent event) override { calls += L"event " + std::to_wstring(static_cast<int>(event)) + L";"; }
    void SetModifiedFlag(BOOL modified) override { calls += modified ? L"changed;" : L"clean;"; }
};
bool Called(const wchar_t* expected) {
    const bool same = calls == expected;
    if (!same) std::printf("called %ls\n", calls.c_str());
    calls.clear();
    return same;
}

void CheckHtmlDocument() {
    Fill(std::make_integer_sequence<int, 100>());
    HtmlDocument document;
    document.m_bAutoDelete = FALSE;
    CHECK(!document.GetView() && !document.IsModified() && !document.OpenURL(L"x"));
    CHECK(!document.OnSaveDocument(L"C:\\openmfc_core.htm") && !document.OnOpenDocument(L"x") && Called(L"event 0;"));
    {
        HtmlView view(document);
        CHECK(document.GetView() == &view && !document.IsModified());
        storage.dirty = S_OK;
        CHECK(document.IsModified());
        storage.dirty = E_FAIL;
        CHECK(document.IsModified());
        CHECK(document.OnNewDocument() && Called(L"init;go start;clean;event 0;"));
        CHECK(document.OpenURL(L"address") && Called(L"go address;"));
        CHECK(document.OnOpenDocument(L"C:\\a.htm") && Called(L"go C:\\a.htm;event 0;") && document.GetTitle() == L"C:\\a.htm");

        WCHAR folder[MAX_PATH], path[MAX_PATH];
        CHECK(::GetTempPath(MAX_PATH, folder) && ::GetTempFileName(folder, L"mfc", 0, path));
        CHECK(document.OnSaveDocument(path) && Called(L"save;clean;"));
        {
            char text[20]{};
            CFile file(path, CFile::modeRead);
            CHECK(file.Read(text, sizeof(text)) == 6 && std::strcmp(text, "<html>") == 0);
        }
        ::DeleteFile(path);
        // The page must not count as saved when there is no file.
        CHECK(!document.OnSaveDocument(L"C:\\no such folder\\a.htm") && Called(L""));
    }
}

class Closing : public CDocument {
public:
    explicit Closing(std::wstring& log) : log_(log) {}
    void OnDocumentEvent(DocumentEvent event) override { log_ += event == onAfterCloseDocument ? L"closed;" : L"other;"; }
    void DeleteContents() override { log_ += L"delete;"; }

private:
    std::wstring& log_;
};

}   // the macros below need external linkage
class OleFrame : public COleIPFrameWnd {
    DECLARE_DYNCREATE(OleFrame)
public:
    BOOL LoadFrame(UINT id, DWORD style, CWnd* parent, CCreateContext* context) override {
        CHECK(id == 201 && style == (WS_CHILD | WS_CLIPSIBLINGS) && parent);
        CHECK(context->m_pCurrentDoc && context->m_pNewDocTemplate && !context->m_pCurrentFrame);
        view = context->m_pNewViewClass;
        return loads;
    }
    static CRuntimeClass* view;
    static BOOL loads;
};
CRuntimeClass* OleFrame::view;
BOOL OleFrame::loads = TRUE;
IMPLEMENT_DYNCREATE(OleFrame, COleIPFrameWnd)
class OleView : public CView {
    DECLARE_DYNCREATE(OleView)
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(OleView, CView)
namespace {

void CheckDocuments(Window& window) {
    std::wstring log;
    (new Closing(log))->OnCloseDocument();
    CHECK(log == L"closed;delete;");

    auto* type = new CSingleDocTemplate(128, RUNTIME_CLASS(CDocument), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(OleView));
    Closing document(log);
    CHECK(!type->CreateOleFrame(&window, &document, TRUE));
    type->SetServerInfo(200, 201, RUNTIME_CLASS(OleFrame), RUNTIME_CLASS(OleView));
    CHECK(type->CreateOleFrame(&window, &document, TRUE) && OleFrame::view == RUNTIME_CLASS(OleView));
    CHECK(type->CreateOleFrame(&window, &document, FALSE) && !OleFrame::view);
    OleFrame::loads = FALSE;
    CHECK(!type->CreateOleFrame(&window, &document, TRUE));
}

void CheckInternet() {
    CInternetSession session(L"OpenMFC test", 1, INTERNET_OPEN_TYPE_DIRECT);
    DWORD timeout = 0;
    CHECK(session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, 1234));
    CHECK(session.QueryOption(INTERNET_OPTION_CONNECT_TIMEOUT, timeout) && timeout == 1234);
    CHECK(!session.SetOption(9999, 5));
    // Nothing is sent: the requests are only prepared.
    CHttpConnection* connection = session.GetHttpConnection(L"localhost", static_cast<INTERNET_PORT>(9));
    const wchar_t* const verbs[] = {L"POST", L"GET", L"HEAD", L"PUT", L"LINK", L"DELETE", L"UNLINK"};
    for (int verb = 0; verb < 7; ++verb) {
        CHttpFile* file = connection->OpenRequest(verb, L"/x");
        CHECK(file->GetVerb() == verbs[verb] && file->GetObject() == L"/x");
        file->Close();
        delete file;
    }
    CHttpFile* file = connection->OpenRequest(CHttpConnection::HTTP_VERB_GET, L"/x");
    CHECK(file->AddRequestHeaders(L"X-First: 1\r\n") && file->AddRequestHeaders(L"X-Next: 2\r\nrest", HTTP_ADDREQ_FLAG_ADD, 11));
    CString headers;
    CHECK(file->QueryInfo(HTTP_QUERY_RAW_HEADERS_CRLF | HTTP_QUERY_FLAG_REQUEST_HEADERS, headers));
    CHECK(headers.Find(L"X-First: 1") >= 0 && headers.Find(L"X-Next: 2") >= 0 && headers.Find(L"rest") < 0);
    CHECK(!file->QueryInfo(HTTP_QUERY_SERVER, headers));
    file->Close();
    delete file;
    connection->Close();
    delete connection;
}

class Control : public COleControl {
public:
    HRESULT GetClassID(LPCLSID) override { return E_FAIL; }
    UINT GetUserTypeNameID() override { return 0; }
    DWORD GetMiscStatus() override { return 0; }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message >= OCM__BASE && message < OCM__BASE + 0x400) {
            last = message;
            return 77;
        }
        return COleControl::WindowProc(message, wp, lp);
    }
    using COleControl::CreateControlWindow;
    using COleControl::m_bAutoClip;
    using COleControl::m_bMsgReflect;
    using COleControl::m_pReflect;
    UINT last = 0;
};

void CheckReflector(Window& window) {
    // Without a container that reflects messages, a window around the control does.
    auto* control = new Control;
    control->m_bAutoClip = FALSE;
    control->m_bMsgReflect = FALSE;
    CHECK(control->CreateControlWindow(window, CRect(5, 6, 55, 66)) && control->m_pReflect);
    const HWND outer = ::GetParent(*control);
    CHECK(::GetParent(outer) == window);
    for (UINT message : std::vector<UINT>{WM_COMMAND, WM_NOTIFY, WM_PARENTNOTIFY, WM_DRAWITEM, WM_HSCROLL, WM_CTLCOLORMSGBOX, WM_CTLCOLORSTATIC}) {
        NMHDR notification{};
        CHECK(::SendMessage(outer, message, 0, message == WM_NOTIFY ? reinterpret_cast<LPARAM>(&notification) : 0) == 77);
        CHECK(control->last == OCM__BASE + message);
    }
    control->last = 0;
    ::SendMessage(outer, WM_SIZE, 0, 0);
    CHECK(!control->last);
    ::DestroyWindow(outer);
    CHECK(!control->m_pReflect && !control->m_hWnd);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CHECK(AfxOleInit() && AfxInitRichEdit2());
    INITCOMMONCONTROLSEX classes{sizeof(classes), ICC_WIN95_CLASSES | ICC_PAGESCROLLER_CLASS};
    CHECK(::InitCommonControlsEx(&classes));
    Window window;
    Create(window);
    app.m_pMainWnd = &window;
    CheckGestures();
    CheckHelp(window);
    CheckScrolling(window);
    CheckControls(window);
    CheckRichEdit(window);
    CheckRichDocument(window);
    CheckHtmlDocument();
    CheckDocuments(window);
    CheckInternet();
    CheckReflector(window);
    std::puts("Core class tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
