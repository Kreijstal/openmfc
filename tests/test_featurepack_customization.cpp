// Exercise toolbar customization through the SDK on both DLLs.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarnamedialog.h>
#include <afxacceleratorkey.h>
#include <afxacceleratorkeyassignctrl.h>
#include <afxtoolbarslistpropertypage.h>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct NameDialog : CMFCToolBarNameDialog {
    BOOL OnInitDialog() override {
        CHECK(CMFCToolBarNameDialog::OnInitDialog());
        CHECK(m_btnOk.m_hWnd == ::GetDlgItem(m_hWnd, IDOK));
        CHECK(!m_btnOk.IsWindowEnabled());
        SetDlgItemText(16516, L"Example");
        CHECK(m_btnOk.IsWindowEnabled());
        SetDlgItemText(16516, L"");
        CHECK(!m_btnOk.IsWindowEnabled());
        SetDlgItemText(16516, L"Commands");
        PostMessage(WM_COMMAND, IDOK);
        return TRUE;
    }
};

struct ListFrame : CFrameWnd {
    CMFCToolBar bar;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_CREATETOOLBAR) {
            CHECK(bar.Create(this, WS_CHILD | WS_VISIBLE | CBRS_TOP, 112));
            bar.SetWindowText(reinterpret_cast<LPCWSTR>(lp));
            return reinterpret_cast<LRESULT>(&bar);
        }
        return CFrameWnd::WindowProc(message, wp, lp);
    }
    void PostNcDestroy() override {}
};

LPCWSTR name;
void CALLBACK EnterName(HWND, UINT, UINT_PTR id, DWORD) {
    HWND dialog = ::GetActiveWindow();
    HWND edit = ::GetDlgItem(dialog, 16516);
    if (!edit) return;
    ::KillTimer(nullptr, id);
    if (name) ::SetWindowTextW(edit, name);
    ::PostMessageW(dialog, WM_COMMAND, name ? IDOK : IDCANCEL, 0);
}

struct ToolbarsPage : CMFCToolBarsListPropertyPage {
    using CMFCToolBarsListPropertyPage::CMFCToolBarsListPropertyPage;
    void Check(ListFrame& frame, CMFCToolBar& existing) {
        const auto bounds = CRect(0, 0, 300, 180);
        CHECK(CWnd::CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, bounds, &frame, 47));
        CHECK(m_wndToolbarList.Create(WS_CHILD | WS_VISIBLE | LBS_NOTIFY | LBS_HASSTRINGS, bounds, this, 16611));
        CHECK(m_wndTextLabels.Create(L"", WS_CHILD | BS_AUTOCHECKBOX, bounds, this, 16612));
        CHECK(m_btnReset.Create(L"", WS_CHILD, bounds, this, 16613));
        CHECK(m_btnNewToolbar.Create(L"", WS_CHILD, bounds, this, 16615));
        CHECK(m_bntRenameToolbar.Create(L"", WS_CHILD, bounds, this, 16616));
        CHECK(m_btnDelete.Create(L"", WS_CHILD, bounds, this, 16617));
        EnableUserDefinedToolbars(TRUE);
        CHECK(m_wndToolbarList.AddString(L"Existing") == 0);
        CHECK(m_wndToolbarList.SetItemDataPtr(0, &existing) != LB_ERR);
        name = L"Initial";
        CHECK(::SetTimer(nullptr, 0, 20, EnterName));
        SendMessage(WM_COMMAND, 16615);
        CHECK(m_wndToolbarList.GetCount() == 2);
        CHECK(m_wndToolbarList.GetItemDataPtr(1) == &frame.bar);
        CHECK(m_pSelectedToolbar == &frame.bar);
        CHECK(m_wndToolbarList.GetCurSel() == 1 && m_wndToolbarList.GetCheck(1));
        CHECK(CMFCToolBar::GetAllToolbars().Find(&frame.bar) != nullptr);
        ShowToolBar(&frame.bar, FALSE);
        CHECK(!m_wndToolbarList.GetCheck(1));
        name = L"Updated";
        CHECK(::SetTimer(nullptr, 0, 20, EnterName));
        OnRenameToolbar();
        CString text;
        m_wndToolbarList.GetText(1, text);
        CHECK(text == L"Updated");
        CHECK(m_wndToolbarList.GetCheck(1));
        name = nullptr;
        CHECK(::SetTimer(nullptr, 0, 20, EnterName));
        OnRenameToolbar();
        frame.bar.GetWindowText(text);
        CHECK(text == L"Updated");
        CHECK(DestroyWindow());
    }
};

struct ActiveToolbar : CMFCToolBar {
    int calls = 0;
    BOOL active = FALSE;
    void OnCustomizeMode(BOOL enable) override {
        ++calls;
        active = enable;
        CMFCToolBar::OnCustomizeMode(enable);
    }
};

void CheckList() {
    NameDialog dialog;
    CHECK(dialog.DoModal() == IDOK && dialog.m_strToolbarName == L"Commands");
    auto* type = RUNTIME_CLASS(CMFCToolBarsListPropertyPage);
    CHECK(type->m_nObjectSize == sizeof(CMFCToolBarsListPropertyPage));
    auto* page = type->CreateObject();
    CHECK(page && page->IsKindOf(type));
    delete page;

    ListFrame frame;
    CHECK(frame.CWnd::CreateEx(0, L"STATIC", L"Frame", WS_POPUP | WS_VISIBLE,
                               0, 0, 320, 200, nullptr, nullptr));
    const auto& bars = CMFCToolBar::GetAllToolbars();
    CHECK(!bars.Find(&frame.bar));
    ActiveToolbar existing;
    CHECK(existing.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 113));
    const auto position = bars.Find(&existing);
    CHECK(position != nullptr);
    ToolbarsPage(&frame).Check(frame, existing);
    CHECK(position == bars.Find(&existing));
    CHECK(CMFCToolBar::SetCustomizeMode(TRUE));
    CHECK(!CMFCToolBar::SetCustomizeMode(TRUE));
    CHECK(existing.calls == 1 && existing.active);
    CHECK(CMFCToolBar::SetCustomizeMode(FALSE));
    CHECK(existing.calls == 2 && !existing.active);
    CHECK(bars.Find(&frame.bar) != nullptr);
    CHECK(frame.bar.DestroyWindow());
    CHECK(!bars.Find(&frame.bar));
    CHECK(existing.DestroyWindow());
    CHECK(frame.DestroyWindow());
}

// The names of the modifier keys belong to the keyboard layout. The tests write
// them in capitals.
CString KeyText(CString text) {
    const struct { const wchar_t* word; UINT key; } names[] = {
        {L"CONTROL", VK_CONTROL}, {L"SHIFT", VK_SHIFT}, {L"ALT", VK_MENU}, {L"TAB", VK_TAB}};
    for (const auto& name : names) {
        wchar_t local[64]{};
        ::GetKeyNameTextW(::MapVirtualKeyW(name.key, MAPVK_VK_TO_VSC) << 16, local, 64);
        text.Replace(name.word, local);
    }
    return text;
}

struct KeyControl : CMFCAcceleratorKeyAssignCtrl {
    BOOL Send(UINT message, WPARAM key, LPARAM flags = 0) {
        MSG msg{m_hWnd, message, key, flags};
        return PreTranslateMessage(&msg);
    }
    bool Shows(const wchar_t* text, bool defined, BYTE flags, WORD key) const {
        CString current;
        GetWindowText(current);
        return current == KeyText(text) && !IsKeyDefined() == !defined && m_Accel.fVirt == flags && m_Accel.key == key;
    }
};

void CheckKeyControl() {
    CWnd parent;
    CHECK(parent.CreateEx(0, AfxRegisterWndClass(0), L"keys", WS_POPUP | WS_VISIBLE, CRect(0, 0, 200, 100), nullptr, 0));
    KeyControl control;
    CHECK(control.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 150, 20), &parent, 7));
    control.SetFocus();
    // The first key after gaining focus is not recorded.
    CHECK(control.Send(WM_KEYDOWN, 'A') && control.IsFocused() && control.Shows(L"", false, 0, 0));
    CHECK(control.Send(WM_KEYDOWN, 'B') && control.Shows(L"B", true, FVIRTKEY, 'B'));
    CHECK(!control.Send(WM_CHAR, 'B'));

    CHECK(control.Send(WM_KEYDOWN, VK_CONTROL) && control.Shows(L"CONTROL+", false, FCONTROL, 0));
    CHECK(control.Send(WM_KEYDOWN, VK_SHIFT) && control.Shows(L"CONTROL+SHIFT+", false, FCONTROL | FSHIFT, 0));
    CHECK(control.Send(WM_KEYUP, VK_SHIFT) && control.Shows(L"CONTROL+", false, FCONTROL, 0));
    CHECK(control.Send(WM_KEYDOWN, 'X') && control.Shows(L"CONTROL+X", true, FVIRTKEY | FCONTROL, 'X'));
    CHECK(control.Send(WM_KEYDOWN, 'X', 1 << 30) && control.Shows(L"CONTROL+X", true, FVIRTKEY | FCONTROL, 'X'));
    CHECK(control.Send(WM_KEYUP, 'X') && control.Send(WM_KEYUP, VK_CONTROL) &&
        control.Shows(L"CONTROL+X", true, FVIRTKEY | FCONTROL, 'X'));

    CHECK(control.Send(WM_KEYDOWN, VK_ESCAPE) && control.Shows(L"", false, 0, 0));
    CHECK(!control.Send(WM_KEYDOWN, VK_TAB) && control.Shows(L"", false, 0, 0));
    CHECK(control.Send(WM_SYSKEYDOWN, VK_MENU) && control.Send(WM_SYSKEYDOWN, VK_TAB) &&
        control.Shows(L"ALT+TAB", true, FVIRTKEY | FALT, VK_TAB));

    parent.SetFocus();
    CHECK(!control.IsFocused());
    CHECK(control.Send(WM_LBUTTONDOWN, 0) && control.IsFocused() && ::GetFocus() == control.m_hWnd);

    ACCEL accelerator{FVIRTKEY | FCONTROL | FSHIFT | FALT, 'K', 1};
    CString text;
    CMFCAcceleratorKey(&accelerator).Format(text);
    CHECK(text == KeyText(L"CONTROL+SHIFT+ALT+K"));
    parent.DestroyWindow();
}

void CheckRibbonTooltips() {
    for (BOOL shown : {FALSE, TRUE}) {
        CMFCRibbonButton button(5, L"Text", -1, -1, shown);
        CHECK(button.GetToolTipText().IsEmpty());
        button.SetToolTipText(L"Tip");
        CHECK(button.GetToolTipText() == L"Tip");
        button.SetDescription(L"Description");
        // The ribbon already shows the description of such a button.
        CHECK(button.GetToolTipText() == (shown ? L"" : L"Tip"));
    }
}
}

int main() {
    CWinApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(SUCCEEDED(::OleInitialize(nullptr)));
    CheckList();
    CheckKeyControl();
    CheckRibbonTooltips();
    ::OleUninitialize();
    std::puts("Feature pack customization tests passed");
}
