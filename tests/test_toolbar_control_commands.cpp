// Notifications of the controls in a toolbar reach its owner. Runs against either library.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxtoolbardatetimectrl.h>

#include <cstdio>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {
public:
    using CWinAppEx::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {
public:
    std::vector<DWORD> commands;
    BOOL OnCommand(WPARAM wParam, LPARAM lParam) override {
        commands.push_back(DWORD(wParam));
        return CFrameWndEx::OnCommand(wParam, lParam);
    }
    bool Got(UINT id, UINT code, unsigned count) {
        unsigned found = 0;
        for (const DWORD command : commands) found += command == DWORD(MAKEWPARAM(id, code));
        commands.clear();
        return found == count;
    }
};

class Bar : public CMFCToolBar {
public:
    using CMFCToolBar::InsertButton;
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}   // the commands have no handlers
};

class EditBox : public CMFCToolBarEditBoxButton {
public:
    explicit EditBox(UINT id) : CMFCToolBarEditBoxButton(id, 0, ES_AUTOHSCROLL, 80) {}
    int notifications = 0;
    BOOL NotifyCommand(int code) override {
        ++notifications;
        return CMFCToolBarEditBoxButton::NotifyCommand(code);
    }
};

void Dispatch() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessage(&message);
}

LRESULT Notify(CWnd& bar, CMFCToolBarButton& button, UINT code) {
    NMDATETIMECHANGE change{{button.GetHwnd(), button.m_nID, code}, GDT_VALID, {2001, 1, 1, 1}};
    return bar.SendMessage(WM_NOTIFY, button.m_nID, reinterpret_cast<LPARAM>(&change));
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES | ICC_DATE_CLASSES};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC toolbar command tests");
    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Commands", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    ::SetCursorPos(1000, 700);   // away from the toolbar

    Bar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    auto& edit = *new EditBox(61);
    auto& date = *new CMFCToolBarDateTimeCtrl(62, 0);
    auto& spin = *new CMFCToolBarSpinEditBoxButton(63, 0, ES_AUTOHSCROLL, 80);
    bar.InsertButton(&edit);
    bar.InsertButton(&date);
    bar.InsertButton(&spin);
    bar.AdjustLayout();
    Dispatch();

    // The button sees each notification once, then the owner of the toolbar gets it.
    const LPARAM window = reinterpret_cast<LPARAM>(edit.GetHwnd());
    for (const UINT code : {EN_SETFOCUS, EN_KILLFOCUS, EN_CHANGE, EN_MAXTEXT}) {
        frame.commands.clear();
        edit.notifications = 0;
        CHECK(bar.SendMessage(WM_COMMAND, MAKEWPARAM(61, code), window) == 0);
        CHECK(edit.notifications == 1 && frame.Got(61, code, 1));
    }
    CHECK(bar.SendMessage(WM_COMMAND, MAKEWPARAM(61, EN_UPDATE), window) != 0);
    CHECK(frame.Got(61, EN_UPDATE, 0));   // posted
    Dispatch();
    CHECK(frame.Got(61, EN_UPDATE, 1));

    // The command of a date button comes when the user has chosen a day.
    Notify(bar, date, DTN_DATETIMECHANGE);
    CHECK(frame.Got(62, 0, 0));
    Dispatch();
    CHECK(frame.Got(62, 0, 1));
    Notify(bar, date, DTN_DROPDOWN);
    Notify(bar, date, DTN_DATETIMECHANGE);
    Dispatch();
    CHECK(frame.Got(62, 0, 0));
    Notify(bar, date, DTN_CLOSEUP);
    Dispatch();
    CHECK(frame.Got(62, 0, 1));
    Notify(bar, date, DTN_DATETIMECHANGE);
    Dispatch();
    CHECK(frame.Got(62, 0, 1));

    // A spin box is an edit box.
    CHECK(spin.IsKindOf(RUNTIME_CLASS(CMFCToolBarEditBoxButton)) && CMFCToolBarEditBoxButton::GetByCmd(63) == &spin);
    spin.SetRange(0, 20);
    CHECK(CMFCToolBarEditBoxButton::SetContentsAll(63, L"5"));
    spin.GetSpinControl()->SetPos32(6);
    CHECK(CMFCToolBarEditBoxButton::GetContentsAll(63) == L"6");
    spin.Show(FALSE);
    CHECK(!(spin.GetSpinControl()->GetStyle() & WS_VISIBLE) && !spin.IsWindowVisible());
    spin.Show(TRUE);
    CHECK((spin.GetSpinControl()->GetStyle() & WS_VISIBLE) && spin.IsWindowVisible());

    bar.DestroyWindow();
    std::puts("Toolbar control command tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
