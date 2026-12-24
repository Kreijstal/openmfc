// Dialogs and property sheets: fonts and sizes of templates, the end of modal and
// modeless ones, backgrounds and menus of CDialogEx, commands and their routes.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxdlgs.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>
#include <dlgs.h>

#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace {
int checks = 0;
int failures = 0;

void Check(bool passed, const char* text, int line) {
    ++checks;
    if (passed) return;
    ++failures;
    std::printf("line %d: %s\n", line, text);
}
#define CHECK(...) Check((__VA_ARGS__), #__VA_ARGS__, __LINE__)

class Application : public CWinApp {
public:
    int DoMessageBox(LPCTSTR, UINT, UINT) override { return IDOK; }
} application;

class Template {
public:
    Template(DWORD style, short width, short height, const wchar_t* font = nullptr, WORD size = 8, bool extended = false)
        : extended_(extended) {
        if (font) style |= DS_SETFONT;
        if (extended) {
            words_ = {1, 0xFFFF, 0, 0, 0, 0};
            Long(style);
        } else {
            Long(style);
            Long(0);
        }
        count_ = words_.size();
        for (const int value : {0, 10, 10, static_cast<int>(width), static_cast<int>(height), 0, 0}) words_.push_back(static_cast<WORD>(value));
        Text(L"Title");
        if (!font) return;
        words_.push_back(size);
        if (extended) words_.insert(words_.end(), {FW_NORMAL, 0});
        Text(font);
    }
    Template& Add(int id, const wchar_t* type, const wchar_t* text, DWORD style, int x, int y, int width, int height) {
        if (words_.size() % 2) words_.push_back(0);
        style |= WS_CHILD | WS_VISIBLE;
        if (extended_) Long(0), Long(0), Long(style);
        else Long(style), Long(0);
        for (const int value : {x, y, width, height, id}) words_.push_back(static_cast<WORD>(value));
        if (extended_) words_.push_back(0);
        Text(type);
        Text(text);
        words_.push_back(0);
        ++words_[count_];
        return *this;
    }
    const DLGTEMPLATE* Get() const { return reinterpret_cast<const DLGTEMPLATE*>(words_.data()); }

private:
    void Long(DWORD value) {
        words_.push_back(LOWORD(value));
        words_.push_back(HIWORD(value));
    }
    void Text(const wchar_t* text) {
        do words_.push_back(*text);
        while (*text++);
    }
    std::vector<WORD> words_;
    std::size_t count_ = 0;
    bool extended_;
};

void Pump(int milliseconds) {
    const DWORD start = ::GetTickCount();
    do {
        MSG message;
        while (::PeekMessage(&message, nullptr, 0, 0, PM_NOREMOVE)) AfxGetThread()->PumpMessage();
        ::Sleep(5);
    } while (::GetTickCount() - start < static_cast<DWORD>(milliseconds));
}

// Waits for something that other threads or later messages bring about.
bool Becomes(const std::function<bool()>& condition) {
    for (int i = 0; i < 100 && !condition(); ++i) Pump(20);
    return condition();
}

// ---- Templates --------------------------------------------------------------

struct TemplateAccess : CDialogTemplate {
    using CDialogTemplate::CDialogTemplate;
    using CDialogTemplate::GetTemplateSize;
};

CSize ClientSize(const DLGTEMPLATE* data) {
    CDialog dialog;
    CHECK(dialog.CreateIndirect(data));
    CRect client;
    dialog.GetClientRect(client);
    dialog.DestroyWindow();
    return client.Size();
}

void TestTemplates() {
    for (const bool extended : {false, true}) {
        Template plain(WS_POPUP | WS_CAPTION, 120, 90, nullptr, 0, extended);
        plain.Add(100, L"EDIT", L"text", 0, 5, 5, 50, 12).Add(101, L"BUTTON", L"button", 0, 5, 20, 50, 12);
        TemplateAccess copy(plain.Get());
        CString name;
        WORD size = 0;
        CHECK(copy.m_hTemplate && copy.m_bSystemFont && !copy.HasFont() && !copy.GetFont(name, size));
        CHECK(copy.m_dwTemplateSize == TemplateAccess::GetTemplateSize(plain.Get()));
        CHECK(copy.SetFont(L"Courier New", 11) && copy.HasFont() && copy.GetFont(name, size) && name == L"Courier New" && size == 11);
        CHECK(!copy.SetFont(CString(L'x', LF_FACESIZE), 9));
        CHECK(copy.SetSystemFont() && copy.GetFont(name, size) && name != L"Courier New" && size > 0);
        CSize units(0, 0);
        copy.GetSizeInDialogUnits(&units);
        CHECK(units == CSize(120, 90));

        // A template without a font gets that of the system.
        const HGLOBAL data = copy.Detach();
        CHECK(!copy.m_hTemplate);
        const auto* named = static_cast<const DLGTEMPLATE*>(::GlobalLock(data));
        CHECK(ClientSize(plain.Get()) == ClientSize(named));
        CDialog dialog;
        CHECK(dialog.CreateIndirect(named));
        CHECK(::GetDlgItem(dialog, 100) && ::GetDlgItem(dialog, 101) && !::GetDlgItem(dialog, 102));
        dialog.DestroyWindow();
        ::GlobalUnlock(data);
        ::GlobalFree(data);
    }
}

// ---- Dialogs ----------------------------------------------------------------

class Dialog : public CDialog {
public:
    using CDialog::CDialog;
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        ++preCreate;
        return CDialog::PreCreateWindow(create);
    }
    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        if (initialize) initialize();
        return TRUE;
    }
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_KICKIDLE && idle) {
            const auto action = std::move(idle);
            idle = nullptr;
            action();
        }
        return CDialog::WindowProc(message, wParam, lParam);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code == CN_UPDATE_COMMAND_UI) ++updates;
        return CDialog::OnCmdMsg(id, code, extra, info);
    }
    void OnUpdateItem(CCmdUI* command) { command->SetText(L"updated"); }
    std::function<void()> initialize, idle;
    int preCreate = 0, updates = 0;
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(Dialog, CDialog)
    ON_UPDATE_COMMAND_UI(100, &Dialog::OnUpdateItem)
END_MESSAGE_MAP()

class Owner : public CWnd {
public:
    void Create() { CHECK(CreateEx(0, AfxRegisterWndClass(0), L"Owner", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 400, 300), nullptr, 0)); }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        ++commands;
        return id == 0x8055 || CWnd::OnCmdMsg(id, code, extra, info);
    }
    int commands = 0;
} owner;

void TestModal() {
    const Template form = Template(WS_POPUP | WS_CAPTION | WS_SYSMENU, 100, 60, L"MS Shell Dlg")
                              .Add(IDOK, L"BUTTON", L"OK", WS_TABSTOP | BS_DEFPUSHBUTTON, 5, 5, 40, 14);
    const auto run = [&](Dialog& dialog) {
        CHECK(dialog.InitModalIndirect(form.Get(), &owner));
        const INT_PTR result = dialog.DoModal();
        CHECK(!dialog.m_hWnd && owner.IsWindowEnabled() && dialog.preCreate == 0);
        return result;
    };
    Dialog ok, closed, ended, early;
    ok.idle = [&] {
        CHECK(!owner.IsWindowEnabled() && ok.IsWindowVisible());
        ok.PostMessage(WM_COMMAND, IDOK, reinterpret_cast<LPARAM>(::GetDlgItem(ok, IDOK)));
    };
    CHECK(run(ok) == IDOK);
    closed.idle = [&] { closed.PostMessage(WM_SYSCOMMAND, SC_CLOSE); };
    CHECK(run(closed) == IDCANCEL);
    ended.idle = [&] { ended.EndDialog(77); };
    CHECK(run(ended) == 77);
    early.initialize = [&] { early.EndDialog(55); };
    CHECK(run(early) == 55);
    CHECK(Dialog(12345).DoModal() == -1);
}

void TestCommands() {
    const Template form = Template(WS_POPUP | WS_CAPTION, 100, 60, L"MS Shell Dlg")
                              .Add(100, L"BUTTON", L"first", 0, 5, 5, 40, 14)
                              .Add(101, L"BUTTON", L"second", 0, 5, 25, 40, 14)
                              .Add(102, L"EDIT", L"third", 0, 5, 45, 40, 14);
    Dialog dialog;
    CHECK(dialog.CreateIndirect(form.Get(), &owner));

    // The controls of a dialog are updated through its message map, not through OnCmdMsg.
    struct Target : CCmdTarget {
        BOOL OnCmdMsg(UINT id, int code, void*, AFX_CMDHANDLERINFO*) override {
            if (code == CN_UPDATE_COMMAND_UI) ids.push_back(id);
            return FALSE;
        }
        std::vector<UINT> ids;
    } target;
    dialog.updates = 0;
    dialog.UpdateDialogControls(&target, TRUE);
    CString text;
    dialog.GetDlgItemText(100, text);
    CHECK(dialog.updates == 0 && text == L"updated" && target.ids == std::vector<UINT>{101, 102});
    CHECK(dialog.GetDlgItem(100)->IsWindowEnabled() && !dialog.GetDlgItem(101)->IsWindowEnabled() && dialog.GetDlgItem(102)->IsWindowEnabled());

    // Only commands of the program reach the owner.
    owner.commands = 0;
    CHECK(dialog.OnCmdMsg(0x8055, CN_COMMAND, nullptr, nullptr) && owner.commands == 1);
    CHECK(!dialog.OnCmdMsg(0x7055, CN_COMMAND, nullptr, nullptr) && !dialog.OnCmdMsg(0xF055, CN_COMMAND, nullptr, nullptr) &&
          !dialog.OnCmdMsg(0x8055, BN_DOUBLECLICKED, nullptr, nullptr) && owner.commands == 1);
    dialog.DestroyWindow();

    struct Centered : CDialog {
        using CDialog::CheckAutoCenter;
    } centered, placed;
    const DLGTEMPLATE origin{WS_POPUP, 0, 0, 0, 0, 50, 50}, elsewhere{WS_POPUP, 0, 0, 5, 0, 50, 50};
    centered.InitModalIndirect(&origin);
    placed.InitModalIndirect(&elsewhere);
    CHECK(centered.CheckAutoCenter() && !placed.CheckAutoCenter());
}

// ---- CDialogEx --------------------------------------------------------------

class BackgroundDialog : public CDialogEx {
public:
    using CDialogEx::m_bAutoDestroyBmp;
    using CDialogEx::m_brBkgr;
    using CDialogEx::m_hBkgrBitmap;
};

COLORREF Erased(CWnd& window, CPoint point) {
    CClientDC screen(&window);
    CRect client;
    window.GetClientRect(client);
    CDC memory;
    memory.CreateCompatibleDC(&screen);
    CBitmap bitmap;
    bitmap.CreateCompatibleBitmap(&screen, client.Width(), client.Height());
    CBitmap* previous = memory.SelectObject(&bitmap);
    window.SendMessage(WM_ERASEBKGND, reinterpret_cast<WPARAM>(memory.m_hDC));
    if (point.x < 0) point.x += client.Width();
    if (point.y < 0) point.y += client.Height();
    const COLORREF color = memory.GetPixel(point);
    memory.SelectObject(previous);
    return color;
}

void TestBackground() {
    const Template form = Template(WS_POPUP | WS_CAPTION | WS_VISIBLE, 100, 60, L"MS Shell Dlg")
                              .Add(100, L"STATIC", L"text", 0, 5, 5, 40, 14)
                              .Add(101, L"EDIT", L"text", ES_READONLY, 5, 25, 40, 14);
    BackgroundDialog dialog;
    CHECK(dialog.CreateIndirect(form.Get()));
    CClientDC dc(&dialog);
    const auto brush = [&](int id) {
        return reinterpret_cast<HBRUSH>(dialog.SendMessage(WM_CTLCOLORSTATIC, reinterpret_cast<WPARAM>(dc.m_hDC),
                                                           reinterpret_cast<LPARAM>(::GetDlgItem(dialog, id))));
    };
    const HBRUSH plain = brush(100);
    dialog.SetBackgroundColor(RGB(0, 0, 255));
    CHECK(Erased(dialog, CPoint(3, 3)) == RGB(0, 0, 255));
    CHECK(brush(100) == static_cast<HBRUSH>(dialog.m_brBkgr) && dc.GetBkMode() == TRANSPARENT && brush(101) != brush(100));

    CClientDC screen(&dialog);
    CDC memory;
    memory.CreateCompatibleDC(&screen);
    CBitmap red;
    red.CreateCompatibleBitmap(&screen, 8, 8);
    CBitmap* previous = memory.SelectObject(&red);
    memory.FillSolidRect(0, 0, 8, 8, RGB(255, 0, 0));
    memory.SelectObject(previous);
    const auto image = static_cast<HBITMAP>(red.Detach());
    dialog.SetBackgroundImage(image, CDialogEx::BACKGR_BOTTOMRIGHT, FALSE);
    CHECK(Erased(dialog, CPoint(-3, -3)) == RGB(255, 0, 0) && Erased(dialog, CPoint(3, 3)) == RGB(0, 0, 255));
    dialog.SetBackgroundColor(CLR_INVALID);
    CHECK(!dialog.m_brBkgr.GetSafeHandle() && brush(100) == ::GetStockObject(HOLLOW_BRUSH));
    dialog.SetBackgroundImage(image, CDialogEx::BACKGR_TILE, FALSE);
    CHECK(Erased(dialog, CPoint(3, 3)) == RGB(255, 0, 0) && Erased(dialog, CPoint(40, 30)) == RGB(255, 0, 0));
    dialog.SetBackgroundImage(static_cast<HBITMAP>(nullptr));
    CHECK(::GetObjectType(image) == OBJ_BITMAP && brush(100) == plain);
    dialog.SetBackgroundImage(image);
    dialog.DestroyWindow();
    CHECK(::GetObjectType(image) == 0 && !dialog.m_hBkgrBitmap);       // the dialog owned it
}

void TestDialogMenu() {
    const Template form = Template(WS_POPUP | WS_CAPTION | WS_VISIBLE, 250, 150, L"MS Shell Dlg")
                              .Add(100, L"EDIT", L"text", WS_TABSTOP, 5, 5, 40, 14);
    struct MenuDialog : CDialogEx {
        BOOL OnCommand(WPARAM wParam, LPARAM lParam) override {
            if (!lParam) command = LOWORD(wParam);
            return CDialogEx::OnCommand(wParam, lParam);
        }
        UINT command = 0;
    };
    for (const UINT input : {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_KEYDOWN, WM_SYSKEYDOWN}) {
        MenuDialog dialog;
        CHECK(dialog.CreateIndirect(form.Get()));
        const HMENU items = ::CreatePopupMenu();
        ::AppendMenu(items, MF_STRING, 500, L"One");
        ::AppendMenu(items, MF_STRING, 501, L"Two");
        CRect bounds;
        dialog.GetWindowRect(bounds);
        auto* menu = new CMFCPopupMenu;
        CHECK(menu->Create(&dialog, bounds.right - 60, bounds.top + 60, items, FALSE, TRUE));
        const HWND window = menu->m_hWnd;
        // A command that no function handles can still be chosen in the menu of a dialog.
        auto* item = menu->GetMenuBar()->GetButton(0);
        CHECK(::IsWindow(window) && item && !(item->m_nStyle & TBBS_DISABLED));
        switch (input) {
        case WM_KEYDOWN:
            dialog.PostMessage(WM_KEYDOWN, VK_DOWN);
            dialog.PostMessage(WM_KEYDOWN, VK_RETURN);
            break;
        case WM_SYSKEYDOWN: dialog.PostMessage(WM_SYSKEYDOWN, VK_MENU); break;
        default: dialog.PostMessage(input, 0, MAKELPARAM(5, bounds.Height() - 60));
        }
        CHECK(Becomes([&] { return !::IsWindow(window); }));
        CHECK(Becomes([&] { return dialog.command == (input == WM_KEYDOWN ? 500u : 0u); }));
        CHECK(!CMFCPopupMenu::GetActiveMenu());
        dialog.DestroyWindow();
    }
}

// ---- Property sheets --------------------------------------------------------

class Page : public CPropertyPage {
public:
    explicit Page(short height) : form(WS_CHILD | WS_CAPTION, 150, height, L"MS Shell Dlg") {
        form.Add(100, L"EDIT", L"text", WS_TABSTOP, 5, 5, 40, 12);
        m_psp.dwFlags |= PSP_DLGINDIRECT;
        m_psp.pResource = form.Get();
    }
    BOOL OnQueryCancel() override {
        ++queries;
        return mayCancel;
    }
    void OnReset() override { ++resets; }
    Template form;
    int queries = 0, resets = 0;
    BOOL mayCancel = TRUE;
};

class Sheet : public CPropertySheet {
public:
    Sheet() : CPropertySheet(L"Sheet") {}
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_CLOSE) ++closes;
        if (message == WM_KICKIDLE && idle) {
            const auto action = std::move(idle);
            idle = nullptr;
            action();
        }
        return CPropertySheet::WindowProc(message, wParam, lParam);
    }
    void PostNcDestroy() override { ++destroyed; }
    std::function<void()> idle;
    int closes = 0, destroyed = 0;
};

int PageHeight(short units) {
    Page page(units);
    Sheet sheet;
    sheet.AddPage(&page);
    CHECK(sheet.Create(&owner));
    CRect bounds;
    page.GetWindowRect(bounds);
    sheet.DestroyWindow();
    return bounds.Height();
}

void TestSheets() {
    // The sheet is as low as its pages.
    const int low = PageHeight(40);
    const int middle = PageHeight(80);
    CHECK(low < middle);

    for (const WPARAM command : {static_cast<WPARAM>(SC_CLOSE), static_cast<WPARAM>(0)}) {
        Page page(60);
        Sheet sheet;
        sheet.AddPage(&page);
        CHECK(sheet.Create(&owner));
        page.mayCancel = FALSE;
        if (command) sheet.PostMessage(WM_SYSCOMMAND, command);
        else sheet.PostMessage(WM_CLOSE);
        CHECK(Becomes([&] { return page.queries == 1; }));
        CHECK(sheet.closes == 1 && page.resets == 0 && sheet.m_hWnd);
        page.mayCancel = TRUE;
        sheet.PostMessage(WM_CLOSE);
        CHECK(Becomes([&] {
            if (sheet.m_hWnd) sheet.PostMessage(WM_NULL);        // the sheet goes with the next message
            return sheet.destroyed == 1;
        }));
        CHECK(page.resets == 1 && !sheet.m_hWnd);
        if (sheet.m_hWnd) sheet.DestroyWindow();
    }

    Page first(60), second(60);
    Sheet modal;
    modal.AddPage(&first);
    modal.AddPage(&second);
    modal.idle = [&] {
        CHECK(!owner.IsWindowEnabled() && modal.GetActivePage() == &first && modal.SetActivePage(1) && modal.GetActivePage() == &second);
        modal.PostMessage(WM_SYSCOMMAND, SC_CLOSE);
    };
    CHECK(modal.DoModal() == IDCANCEL && owner.IsWindowEnabled() && modal.closes == 1 && !(modal.m_psh.dwFlags & PSH_MODELESS));
    Page only(60);
    Sheet ended;
    ended.AddPage(&only);
    ended.idle = [&] { ended.EndDialog(9); };
    CHECK(ended.DoModal() == 9);
}

void TestResizableSheet() {
    Page page(60);
    Sheet sheet;
    sheet.AddPage(&page);
    sheet.EnableDynamicLayout(TRUE);
    CHECK(sheet.Create(&owner));
    CHECK((sheet.GetStyle() & WS_THICKFRAME) != 0);
    CRect before, after, frame;
    page.GetWindowRect(before);
    sheet.GetWindowRect(frame);
    sheet.SetWindowPos(nullptr, 0, 0, frame.Width() + 60, frame.Height() + 40, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    page.GetWindowRect(after);
    CHECK(after.Width() == before.Width() + 60 && after.Height() == before.Height() + 40);
    MINMAXINFO limits{};
    sheet.SendMessage(WM_GETMINMAXINFO, 0, reinterpret_cast<LPARAM>(&limits));
    CHECK(limits.ptMinTrackSize.x == frame.Width() && limits.ptMinTrackSize.y == frame.Height());
    sheet.DestroyWindow();
}

// ---- Common dialogs ---------------------------------------------------------

void TestCommonDialogs() {
    struct Color : CColorDialog {
        using CColorDialog::OnCancel;
        using CColorDialog::OnOK;
    } color;
    const Template form(WS_POPUP | WS_CAPTION, 100, 60, L"MS Shell Dlg");
    CHECK(static_cast<CDialog&>(color).CDialog::CreateIndirect(form.Get()));
    color.OnOK();                       // Windows closes the dialog, not the class
    color.OnCancel();
    CHECK(color.m_hWnd && color.m_cc.lpfnHook);
    CHECK(color.m_cc.lpfnHook(color, WM_USER, 0, 0) == 0 && color.m_cc.lpfnHook(color, WM_COMMAND, pshHelp, 0) == TRUE);
    color.DestroyWindow();

    struct Setup : CPageSetupDialog {
        UINT PreDrawPage(WORD paper, WORD flags, LPPAGESETUPDLG) override { return paper * 100 + flags; }
        UINT OnDrawPage(CDC* dc, UINT message, LPRECT) override { return dc ? message : 0; }
        using CPageSetupDialog::PaintHookProc;
    } setup;
    CHECK(setup.GetDeviceName().IsEmpty() && setup.GetPortName().IsEmpty() && !setup.GetDevMode());
    CWnd sample;
    CHECK(sample.CreateEx(0, AfxRegisterWndClass(0), L"", WS_CHILD, CRect(0, 0, 9, 9), &owner, 1));
    const HWND parent = owner.Detach();
    setup.Attach(parent);
    CClientDC dc(&sample);
    CHECK(Setup::PaintHookProc(sample, WM_PSD_PAGESETUPDLG, MAKEWPARAM(2, 1), 0) == 201);
    CHECK(Setup::PaintHookProc(sample, WM_PSD_MARGINRECT, reinterpret_cast<WPARAM>(dc.m_hDC), 0) == WM_PSD_MARGINRECT);
    CHECK(Setup::PaintHookProc(parent, WM_PSD_MARGINRECT, reinterpret_cast<WPARAM>(dc.m_hDC), 0) == 0);
    setup.Detach();
    owner.Attach(parent);
    sample.DestroyWindow();
}

// ---- Verbs and dispatch maps ------------------------------------------------

} // namespace

class Server : public CCmdTarget {
public:
    using CCmdTarget::GetDispEntry;
    BOOL OnOpen(LPMSG, HWND, LPCRECT) { return last = 1; }
    BOOL OnHide(LPMSG, HWND, LPCRECT) { return last = 2; }
    void Method() {}
    long value = 0;
    int last = 0;
    DECLARE_MESSAGE_MAP()
    DECLARE_DISPATCH_MAP()
};
BEGIN_MESSAGE_MAP(Server, CCmdTarget)
    ON_OLEVERB(AFX_IDS_OPENFILE, Server::OnOpen)
    ON_STDOLEVERB(OLEIVERB_HIDE, Server::OnHide)
END_MESSAGE_MAP()
BEGIN_DISPATCH_MAP(Server, CCmdTarget)
    DISP_FUNCTION(Server, "Method", Server::Method, VT_EMPTY, VTS_NONE)
    DISP_PROPERTY_ID(Server, "Value", 5, value, VT_I4)
    DISP_DEFVALUE(Server, "Value")
END_DISPATCH_MAP()

namespace {

void TestServer() {
    Server server;
    CHECK(server.DoOleVerb(0, nullptr, nullptr, nullptr) && server.last == 1);
    CHECK(server.DoOleVerb(OLEIVERB_HIDE, nullptr, nullptr, nullptr) && server.last == 2);
    CHECK(!server.DoOleVerb(1, nullptr, nullptr, nullptr));
    IEnumOLEVERB* verbs = nullptr;
    CHECK(server.EnumOleVerbs(&verbs) && verbs);
    if (verbs) {
        OLEVERB verb{};
        CHECK(verbs->Next(1, &verb, nullptr) == S_OK && verb.lVerb == 0 && verb.lpszVerbName);
        ::CoTaskMemFree(verb.lpszVerbName);
        CHECK(verbs->Next(1, &verb, nullptr) == S_FALSE);
        verbs->Release();
    }
    const auto name = [&](long id) {
        const auto* entry = server.GetDispEntry(id);
        return CString(entry && entry->lpszName ? entry->lpszName : L"");
    };
    CHECK(name(1) == L"Method" && name(5) == L"Value" && name(DISPID_VALUE) == L"Value" && name(2).IsEmpty() && name(9).IsEmpty());
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    wchar_t commandLine[] = L"";
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, commandLine, SW_SHOW) && AfxOleInit());
    owner.Create();
    TestTemplates();
    TestModal();
    TestCommands();
    TestBackground();
    TestDialogMenu();
    TestSheets();
    TestResizableSheet();
    TestCommonDialogs();
    TestServer();
    owner.DestroyWindow();
    std::printf("dialogs: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
