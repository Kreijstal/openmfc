// The "Windows" dialog of an MDI frame: its list, buttons and the arrangement of the windows.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxwindowsmanagerdialog.h>
#include <cstdio>
#include <string>

#define CHECK(condition) do { ++checks; if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

namespace windows_dialog {
int checks, failures, helpRequests;
CDialog* helpSender;
std::wstring saved, closed;

struct Application : CWinAppEx {
    using CWinAppEx::SetRegistryKey;
};

class Document : public CDocument {
    DECLARE_DYNCREATE(Document)
public:
    BOOL DoFileSave() override {
        saved += GetTitle();
        return GetTitle() != refuses;
    }
    BOOL SaveModified() override {
        if (GetTitle() == refuses) return FALSE;
        closed += GetTitle();
        return TRUE;
    }
    static CString refuses;
};
CString Document::refuses;
IMPLEMENT_DYNCREATE(Document, CDocument)

class Child : public CMDIChildWndEx {
    DECLARE_DYNCREATE(Child)
public:
    // The title is the name of the document alone.
    void OnUpdateFrameTitle(BOOL) override {
        if (GetActiveDocument()) SetWindowText(GetActiveDocument()->GetTitle());
    }
};
IMPLEMENT_DYNCREATE(Child, CMDIChildWndEx)

class View : public CView {
    DECLARE_DYNCREATE(View)
public:
    void OnDraw(CDC*) override {}
};
IMPLEMENT_DYNCREATE(View, CView)

struct Frame : CMDIFrameWndEx {
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_WINDOW_HELP) {
            ++helpRequests;
            helpSender = reinterpret_cast<CDialog*>(lp);
        }
        return CMDIFrameWndEx::WindowProc(message, wp, lp);
    }
};

struct Dialog : CMFCWindowsManagerDialog {
    using Step = void (*)(Dialog&);
    Dialog(CMDIFrameWndEx* frame, BOOL help, Step run) : CMFCWindowsManagerDialog(frame, help), step(run) {}
    BOOL OnInitDialog() override {
        const BOOL result = CMFCWindowsManagerDialog::OnInitDialog();
        PostMessage(WM_APP + 1);
        return result;
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message != WM_APP + 1) return CMFCWindowsManagerDialog::WindowProc(message, wp, lp);
        step(*this);
        return 0;
    }
    BOOL OnHelpInfo() { return CMFCWindowsManagerDialog::OnHelpInfo(nullptr); }

    void Click(int id) {
        const HWND button = ::GetDlgItem(m_hWnd, id);
        if (::IsWindowEnabled(button)) SendMessage(WM_COMMAND, id, reinterpret_cast<LPARAM>(button));
    }
    HWND Window(int index) const { return reinterpret_cast<HWND>(m_wndList.GetItemData(index)); }
    // Selects the items whose titles are in the text.
    void Select(LPCWSTR titles) {
        for (int i = 0; i < m_wndList.GetCount(); ++i) m_wndList.SetSel(i, wcschr(titles, Title(i)[0]) != nullptr);
        SendMessage(WM_COMMAND, MAKEWPARAM(IDC_AFXBARRES_LIST, LBN_SELCHANGE), reinterpret_cast<LPARAM>(m_wndList.m_hWnd));
    }
    CString Title(int index) const {
        CString text;
        m_wndList.GetText(index, text);
        return text;
    }
    std::wstring Titles(bool selected) const {
        std::wstring result;
        for (int i = 0; i < m_wndList.GetCount(); ++i)
            if (!selected || m_wndList.GetSel(i) > 0) result += Title(i);
        return result;
    }
    std::wstring Icons() const {
        std::wstring result;
        for (int i = 0; i < m_wndList.GetCount(); ++i)
            if (::IsIconic(Window(i))) result += Title(i);
        return result;
    }
    // One digit for each of the buttons Activate, Save, Close, Cascade, Tile, Tile, Minimize.
    std::string Buttons() const {
        std::string result;
        for (int id : {IDC_AFXBARRES_ACTIVATE, IDC_AFXBARRES_SAVE, IDC_AFXBARRES_CLOSE, IDC_AFXBARRES_CASCADE,
                       IDC_AFXBARRES_TILEHORZ, IDC_AFXBARRES_TILEVERT, IDC_AFXBARRES_MINIMIZE})
            result += ::IsWindowEnabled(::GetDlgItem(m_hWnd, id)) ? '1' : '0';
        return result;
    }
    BOOL Shows(int id) const {
        const HWND button = ::GetDlgItem(m_hWnd, id);
        return button && (::GetWindowLong(button, GWL_STYLE) & WS_VISIBLE);
    }
    Step step;
};

CRect Bounds(HWND window) {
    CRect rect;
    ::GetWindowRect(window, rect);
    return rect;
}
CString Active(CMDIFrameWndEx& frame) {
    CString text;
    if (CWnd* child = frame.MDIGetActive()) child->GetWindowText(text);
    return text;
}

void Arrange(Dialog& dialog) {
    CHECK(dialog.Titles(false) == L"ABCD" && dialog.Titles(true) == L"A" && dialog.Buttons() == "1110001");
    CHECK(dialog.Shows(ID_HELP) && dialog.Shows(IDC_AFXBARRES_CASCADE));
    dialog.Select(L"");
    CHECK(dialog.Buttons() == "0000000");
    dialog.Select(L"BC");
    CHECK(dialog.Buttons() == "0111111");
    dialog.Select(L"D");                     // its system menu does not allow closing
    CHECK(dialog.Buttons() == "1100001");
    dialog.Select(L"AD");
    CHECK(dialog.Buttons() == "0101111");
    dialog.Click(IDC_AFXBARRES_SAVE);
    CHECK(saved == L"AD" && dialog.Titles(true) == L"A" && dialog.Buttons() == "1110001");

    dialog.Select(L"AB");
    dialog.Click(IDC_AFXBARRES_TILEHORZ);
    CRect first = Bounds(dialog.Window(0)), second = Bounds(dialog.Window(1));
    CHECK(dialog.Icons() == L"CD" && first.left == second.left && first.Size() == second.Size() && first.top != second.top);
    dialog.Select(L"BC");
    dialog.Click(IDC_AFXBARRES_TILEVERT);
    first = Bounds(dialog.Window(1));
    second = Bounds(dialog.Window(2));
    CHECK(dialog.Icons() == L"AD" && first.top == second.top && first.left != second.left && dialog.Titles(true) == L"BC");
    dialog.Select(L"AC");
    dialog.Click(IDC_AFXBARRES_CASCADE);
    first = Bounds(dialog.Window(0));
    second = Bounds(dialog.Window(2));
    CHECK(dialog.Icons() == L"BD" && first.Size() == second.Size() && first.left != second.left && first.top != second.top);
    dialog.Select(L"C");
    dialog.Click(IDC_AFXBARRES_MINIMIZE);
    CHECK(dialog.Icons() == L"BCD");

    dialog.Click(ID_HELP);
    CHECK(helpRequests == 1 && helpSender == &dialog && !dialog.OnHelpInfo() && helpRequests == 2);
    dialog.Select(L"B");
    dialog.Click(IDC_AFXBARRES_ACTIVATE);
}

void Close(Dialog& dialog) {
    CHECK(!dialog.Shows(ID_HELP) && dialog.Titles(true) == L"B");
    Document::refuses = L"B";
    saved.clear();
    dialog.Select(L"ABC");
    dialog.Click(IDC_AFXBARRES_SAVE);
    std::printf("saved %ls\n",saved.c_str());     CHECK(saved == L"AB");
    // The first document that stays open ends the action.
    dialog.Select(L"ABC");
    dialog.Click(IDC_AFXBARRES_CLOSE);
    CHECK(closed == L"C" && dialog.Titles(false) == L"ABD" && dialog.Titles(true) == L"B");
    Document::refuses.Empty();
    dialog.Select(L"AB");
    dialog.Click(IDC_AFXBARRES_CLOSE);
    CHECK(closed == L"CBA" && dialog.Titles(false) == L"D");
    dialog.Click(IDOK);
}
}
using namespace windows_dialog;

Application application;

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    application.SetRegistryKey(L"OpenMFC windows dialog test");
    CHECK(application.InitApplication() && AfxOleInit());

    auto* frame = new Frame;
    CMenu menu, windows;
    menu.CreateMenu();
    windows.CreatePopupMenu();
    windows.AppendMenu(MF_STRING, ID_WINDOW_CASCADE, L"Cascade");
    menu.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.Detach()), L"Window");
    frame->m_hMenuDefault = menu.Detach();
    CHECK(frame->Create(nullptr, L"frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 900, 700)));
    application.m_pMainWnd = frame;
    frame->ShowWindow(SW_SHOW);
    auto* type = new CMultiDocTemplate(500, RUNTIME_CLASS(Document), RUNTIME_CLASS(Child), RUNTIME_CLASS(View));
    application.AddDocTemplate(type);
    for (LPCWSTR title : {L"B", L"D", L"C", L"A"}) {
        CDocument* document = type->OpenDocumentFile(nullptr);
        CHECK(document != nullptr);
        if (!document) continue;
        document->SetTitle(title);
        document->UpdateFrameCounts();
        frame->MDIGetActive()->SetWindowText(title);
        if (*title == L'D') ::EnableMenuItem(::GetSystemMenu(frame->MDIGetActive()->m_hWnd, FALSE), SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
    }
    // A window without the class of the feature pack is not in the list.
    auto* other = new CMDIChildWnd;
    CHECK(other->Create(nullptr, L"other", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, frame));
    POSITION position = type->GetFirstDocPosition();
    CDocument* last = nullptr;
    while (position) last = type->GetNextDoc(position);
    position = last->GetFirstViewPosition();
    frame->MDIActivate(last->GetNextView(position)->GetParentFrame());

    CHECK(Dialog(frame, TRUE, Arrange).DoModal() == IDOK);
    CHECK(Active(*frame) == L"B" && !frame->MDIGetActive()->IsIconic());
    CHECK(Dialog(frame, FALSE, Close).DoModal() == IDOK);
    // The frame shows the same dialog. The program answers it with OK.
    ::SetTimer(nullptr, 0, 50, [](HWND, UINT, UINT_PTR timer, DWORD) {
        const HWND dialog = ::GetActiveWindow();
        if (!dialog || !::GetDlgItem(dialog, IDC_AFXBARRES_LIST)) return;
        ::KillTimer(nullptr, timer);
        CHECK(::SendDlgItemMessage(dialog, IDC_AFXBARRES_LIST, LB_GETCOUNT, 0, 0) == 1);
        ::SendMessage(::GetDlgItem(dialog, IDOK), BM_CLICK, 0, 0);
    });
    frame->ShowWindowsDialog();

    application.CloseAllDocuments(FALSE);
    frame->DestroyWindow();
    ::RegDeleteTree(HKEY_CURRENT_USER, L"Software\\OpenMFC windows dialog test");
    std::printf("windows dialog: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
