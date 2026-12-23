// What the feature pack frames share (CFrameImpl): user-defined toolbars, the list for the
// toolbars menu, window placement, menu bar, keys and clicks for open menus, and the caption
// that a visual manager draws. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <string>
#include <vector>

// Outside the unnamed namespace for DECLARE_DYNCREATE and DECLARE_SERIAL.
namespace frameimpl {
std::vector<std::string> calls;
bool Took(std::initializer_list<const char*> expected) {
    const std::vector<std::string> wanted(expected.begin(), expected.end());
    const bool same = calls == wanted;
    if (!same) for (const auto& call : calls) std::printf("  call: %s\n", call.c_str());
    calls.clear();
    return same;
}

class VisualManager : public CMFCVisualManager {
    DECLARE_DYNCREATE(VisualManager)
public:
    BOOL IsOwnerDrawCaption() override { return owner; }
    CSize GetNcBtnSize(BOOL) const override { return CSize(20, 12); }
    BOOL OnSetWindowRegion(CWnd*, CSize size) override { region = size; return shaped; }
    BOOL OnNcPaint(CWnd*, const CObList& buttons, CRect redraw) override {
        ++painted;
        count = static_cast<int>(buttons.GetCount());
        area = redraw;
        return handled;
    }
    void OnActivateApp(CWnd* window, BOOL active) override { app = active; CMFCVisualManager::OnActivateApp(window, active); }
    static BOOL owner, shaped, handled;
    static CSize region;
    static CRect area;
    static int painted, count, app;
};
BOOL VisualManager::owner = TRUE, VisualManager::shaped, VisualManager::handled = TRUE;
CSize VisualManager::region;
CRect VisualManager::area;
int VisualManager::painted, VisualManager::count, VisualManager::app = -1;
IMPLEMENT_DYNCREATE(VisualManager, CMFCVisualManager)

class ToolBar : public CMFCToolBar {
    DECLARE_SERIAL(ToolBar)
public:
    ToolBar() { ++alive; }
    ~ToolBar() override { --alive; }
    BOOL SaveState(LPCTSTR path, int index, UINT id) override {
        saved += index == -1 && id == UINT(-1);
        return CMFCToolBar::SaveState(path, index, id);
    }
    BOOL RemoveStateFromRegistry(LPCTSTR path, int index, UINT id) override {
        calls.push_back("remove state");
        return CMFCToolBar::RemoveStateFromRegistry(path, index, id);
    }
    BOOL DestroyWindow() override { calls.push_back("destroy"); return CMFCToolBar::DestroyWindow(); }
    BOOL TranslateChar(UINT key) override { ++chars; return key == 'x'; }
    void Deactivate() override { calls.push_back("deactivate"); CMFCToolBar::Deactivate(); }
    void PostNcDestroy() override {}
    static int alive, saved, chars;
};
int ToolBar::alive, ToolBar::saved, ToolBar::chars;
IMPLEMENT_SERIAL(ToolBar, CMFCToolBar, 1)
}
using namespace frameimpl;

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)
template<class Function> bool Throws(Function function) {
    try { function(); } catch (CInvalidArgException* e) { e->Delete(); return true; }
    return false;
}

class App : public CWinAppEx {
public:
    App() : CWinAppEx(FALSE) {}
    int DoMessageBox(LPCTSTR, UINT type, UINT help) override {
        CHECK(type == (MB_OK | MB_ICONINFORMATION) && !help);
        ++messages;
        return IDOK;
    }
    BOOL LoadState(LPCTSTR section, CFrameImpl* impl) override { CHECK(!section && impl); calls.push_back("load"); return TRUE; }
    BOOL SaveState(LPCTSTR, CFrameImpl*) override { calls.push_back("save"); return TRUE; }
    void OnClosingMainFrame(CFrameImpl* impl) override { calls.push_back("closing"); CWinAppEx::OnClosingMainFrame(impl); }
    BOOL LoadWindowPlacement(CRect& bounds, int&, int& show) override {
        calls.push_back("load placement");
        if (placement.IsRectNull()) return FALSE;
        bounds = placement;
        show = this->show;
        return TRUE;
    }
    BOOL StoreWindowPlacement(const CRect& bounds, int, int show) override {
        calls.push_back("store placement");
        placement = bounds;
        this->show = show;
        return TRUE;
    }
    using CWinApp::SetRegistryKey;
    using CWinAppEx::m_bLoadWindowPlacement;
    int messages = 0, show = SW_SHOWNORMAL;
    CRect placement{0, 0, 0, 0};
} app;

struct Impl : CFrameImpl {
    using CFrameImpl::m_uiUserToolbarFirst;
    using CFrameImpl::m_uiUserToolbarLast;
    using CFrameImpl::m_nHotSysButton;
    using CFrameImpl::m_nHitSysButton;
    using CFrameImpl::m_bIsWindowRgn;
    using CFrameImpl::m_bIsOleInPlaceActive;
    using CFrameImpl::m_hDefaultMenu;
    using CFrameImpl::m_listUserDefinedToolbars;
    using CFrameImpl::m_listTearOffToolbars;
    using CFrameImpl::m_lstCaptionSysButtons;
    using CFrameImpl::m_strControlBarRegEntry;
    using CFrameImpl::m_pMenuBar;
    using CFrameImpl::m_rectRedraw;
    using CFrameImpl::AddTearOffToolbar;
    using CFrameImpl::CreateNewToolBar;
    using CFrameImpl::DeactivateMenu;
    using CFrameImpl::DeleteToolBar;
    using CFrameImpl::GetCaptionRect;
    using CFrameImpl::GetFreeCtrlBarID;
    using CFrameImpl::GetSysButton;
    using CFrameImpl::GetUserToolBarByIndex;
    using CFrameImpl::InitUserToolbars;
    using CFrameImpl::IsCustomizePane;
    using CFrameImpl::IsHelpKey;
    using CFrameImpl::IsUserDefinedToolbar;
    using CFrameImpl::LoadUserToolbars;
    using CFrameImpl::OnActivateApp;
    using CFrameImpl::OnCloseFrame;
    using CFrameImpl::OnGetMinMaxInfo;
    using CFrameImpl::OnLButtonDown;
    using CFrameImpl::OnLButtonUp;
    using CFrameImpl::OnLoadFrame;
    using CFrameImpl::OnMenuChar;
    using CFrameImpl::OnNcCalcSize;
    using CFrameImpl::OnNcHitTest;
    using CFrameImpl::OnNcPaint;
    using CFrameImpl::OnShowPopupMenu;
    using CFrameImpl::OnTrackCaptionButtons;
    using CFrameImpl::OnWindowPosChanging;
    using CFrameImpl::ProcessKeyboard;
    using CFrameImpl::ProcessMouseClick;
    using CFrameImpl::ProcessMouseMove;
    using CFrameImpl::ProcessMouseWheel;
    using CFrameImpl::RemoveTearOffToolbar;
    using CFrameImpl::RestorePosition;
    using CFrameImpl::SaveUserToolbars;
    using CFrameImpl::SetHighlightedSysButton;
    using CFrameImpl::SetMenuBar;
    using CFrameImpl::SetupToolbarMenu;
    using CFrameImpl::StopCaptionButtonsTracking;
    using CFrameImpl::UpdateCaption;
};

class Frame : public CFrameWndEx {
public:
    ~Frame() override { if (m_hWnd) DestroyWindow(); }
    Impl& Shared() { return static_cast<Impl&>(m_Impl); }
    void Open(DWORD style = WS_OVERLAPPEDWINDOW) {
        CHECK(Create(nullptr, L"Frame", style, CRect(100, 100, 700, 500)));
        CHECK(EnableDocking(CBRS_ALIGN_ANY));
        calls.clear();
    }
    void PostNcDestroy() override {}
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message != WM_SYSCOMMAND) return CFrameWndEx::WindowProc(message, wParam, lParam);
        command = wParam;
        return 0;
    }
    WPARAM command = 0;
};

class Popup : public CMFCPopupMenu {
public:
    using CMFCPopupMenu::m_pParentBtn;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_KEYDOWN) key = static_cast<UINT>(wParam);
        return CMFCPopupMenu::WindowProc(message, wParam, lParam);
    }
    BOOL DefaultMouseClickOnClose() const override { ++asked; return TRUE; }
    static UINT key;
    static int asked;
};
UINT Popup::key;
int Popup::asked;

HMENU CommandMenu() {
    const HMENU menu = ::CreatePopupMenu();
    ::AppendMenuW(menu, MF_STRING, 501, L"&One");
    ::AppendMenuW(menu, MF_STRING, 502, L"&Two");
    return menu;
}

void Pump() {
    MSG message;
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

void CheckFrameList() {
    const auto& frames = CFrameImpl::GetFrameList();
    const auto count = frames.GetCount();
    Frame frame, other;
    CHECK(frames.GetCount() == count);    // only frames with a window
    frame.Open();
    other.Open();
    CHECK(frames.GetCount() == count + 2 && frames.Find(&frame) && frames.Find(&other));
    CFrameImpl::AddFrame(&frame);
    CHECK(frames.GetCount() == count + 2);
    CFrameImpl::RemoveFrame(&frame);
    CFrameImpl::RemoveFrame(&frame);
    CHECK(frames.GetCount() == count + 1 && !frames.Find(&frame));
    other.DestroyWindow();
    CHECK(frames.GetCount() == count);
    CHECK(Throws([] { delete new CFrameImpl(nullptr); }));
}

CString Item(HMENU menu, int index) {
    wchar_t text[100]{};
    ::GetMenuStringW(menu, index, text, 100, MF_BYPOSITION);
    return text;
}

void CheckUserToolBars() {
    Frame frame;
    frame.Open();
    auto& impl = frame.Shared();
    CObList none;
    CHECK(Impl::GetFreeCtrlBarID(7, 9, none) == 7 && !Impl::GetFreeCtrlBarID(9, 7, none));
    CHECK(!Impl::GetFreeCtrlBarID(UINT(-1), UINT(-1), none));
    CHECK(!impl.CreateNewToolBar(L"Early") && app.messages == 1);
    impl.LoadUserToolbars();
    impl.SaveUserToolbars();

    CHECK(Throws([&] { impl.SetNewUserToolBarRTC(nullptr); }));
    impl.SetNewUserToolBarRTC(RUNTIME_CLASS(ToolBar));
    impl.InitUserToolbars(nullptr, 3000, 3002);
    CHECK(impl.m_strControlBarRegEntry == app.GetRegSectionPath());
    CHECK(Throws([&] { impl.CreateNewToolBar(nullptr); }));
    for (const wchar_t* name : {L"Alpha", L"Beta", L"Gamma"}) {
        const auto* bar = impl.CreateNewToolBar(name);
        CString title;
        CHECK(bar && bar->IsKindOf(RUNTIME_CLASS(ToolBar)) && bar->IsFloating() && bar->GetEnabledAlignment() == CBRS_ALIGN_ANY);
        bar->GetWindowText(title);
        CHECK(title == name && impl.IsUserDefinedToolbar(bar));
    }
    CHECK(!impl.CreateNewToolBar(L"Too many") && app.messages == 2);
    CHECK(impl.GetUserToolBarByIndex(2)->GetDlgCtrlID() == 3002);
    CHECK(!impl.GetUserToolBarByIndex(3) && !impl.GetUserToolBarByIndex(-1));

    // Items of toolbars that don't exist disappear.
    CMenu menu;
    menu.CreatePopupMenu();
    for (UINT id : {90u, 1u, 2u, 3u, 4u, 91u}) menu.AppendMenu(MF_STRING, id, L"item");
    impl.SetupToolbarMenu(menu, 1, 4);
    CHECK(menu.GetMenuItemCount() == 5 && Item(menu, 0) == L"item" && Item(menu, 1) == L"Alpha" &&
          Item(menu, 2) == L"Beta" && Item(menu, 3) == L"Gamma" && menu.GetMenuItemID(4) == 91);

    auto* middle = impl.GetUserToolBarByIndex(1);
    frame.DockPane(middle);
    impl.SaveUserToolbars();
    CHECK(ToolBar::saved == 3);
    calls.clear();
    CHECK(!impl.DeleteToolBar(nullptr) && impl.DeleteToolBar(middle));
    CHECK(Took({"remove state", "destroy"}) && ToolBar::alive == 2);
    ToolBar foreign;
    CHECK(foreign.Create(&frame, WS_CHILD | CBRS_TOP, 3002));
    CHECK(impl.IsUserDefinedToolbar(&foreign) && !impl.DeleteToolBar(&foreign) && ::IsWindow(foreign.m_hWnd));
    foreign.DestroyWindow();
    CHECK(impl.CreateNewToolBar(L"New")->GetDlgCtrlID() == 3001);    // the free one
    CHECK(impl.DeleteToolBar(impl.GetUserToolBarByIndex(2)));

    {
        Frame second;
        second.Open();
        auto& loaded = second.Shared();
        loaded.SetNewUserToolBarRTC(RUNTIME_CLASS(ToolBar));
        loaded.InitUserToolbars(nullptr, 3000, 3002);
        loaded.LoadUserToolbars();
        CHECK(loaded.m_listUserDefinedToolbars.GetCount() == 2);
        CString title;
        loaded.GetUserToolBarByIndex(1)->GetWindowText(title);
        CHECK(title == L"Gamma" && loaded.GetUserToolBarByIndex(1)->GetDlgCtrlID() == 3002);
        CHECK(loaded.GetUserToolBarByIndex(0)->IsDocked());
    }
    CHECK(ToolBar::alive == 3);    // the second frame has deleted its toolbars

    impl.AddTearOffToolbar(&foreign);
    CHECK(impl.m_listTearOffToolbars.GetCount() == 1);
    impl.RemoveTearOffToolbar(&foreign);
    impl.RemoveTearOffToolbar(&foreign);
    CHECK(impl.m_listTearOffToolbars.IsEmpty());
}

void CheckPlacement() {
    Frame frame;
    frame.Open();
    auto& impl = frame.Shared();
    impl.OnLoadFrame();
    CHECK(Took({"load"}));
    impl.OnCloseFrame();
    CHECK(Took({"closing", "save", "store placement"}));
    CHECK(app.placement.Width() == 600 && app.placement.Height() == 400 && app.show == SW_SHOWNORMAL);

    CREATESTRUCT create{};
    create.cx = create.cy = 50;
    impl.RestorePosition(create);
    CHECK(Took({}) && create.cx == 50);    // no module, not a real call
    create.hInstance = ::AfxGetInstanceHandle();
    app.placement = CRect(120, 130, 420, 330);
    app.m_nCmdShow = SW_SHOW;
    impl.RestorePosition(create);
    CHECK(Took({"load placement"}) && create.x == 120 && create.y == 130 && create.cx == 300 && create.cy == 200);
    CHECK(app.m_nCmdShow == SW_SHOWNORMAL);
    app.placement = CRect(100000, 100000, 100300, 100200);    // not on a screen
    impl.RestorePosition(create);
    CHECK(create.x == 120 && create.cx == 300);
    app.placement = CRect(120, 130, 420, 330);
    app.show = SW_SHOWMAXIMIZED;
    impl.RestorePosition(create);
    CHECK(app.m_nCmdShow == SW_SHOWMAXIMIZED && create.cx > 300 && create.cy > 200);
    calls.clear();
    app.m_bLoadWindowPlacement = FALSE;
    impl.RestorePosition(create);
    CHECK(Took({}) && app.m_nCmdShow == SW_SHOWMAXIMIZED);
    app.m_nCmdShow = SW_SHOW;
    impl.RestorePosition(create);
    CHECK(Took({}) && app.m_nCmdShow == SW_SHOWNORMAL);
    app.m_bLoadWindowPlacement = TRUE;
    app.placement.SetRectEmpty();
    app.show = SW_SHOWNORMAL;
}

void CheckMenus() {
    Frame frame;
    frame.Open();
    auto& impl = frame.Shared();
    const HMENU menu = ::CreateMenu();
    ::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(CommandMenu()), L"&File");
    ::SetMenu(frame.m_hWnd, menu);
    CMFCMenuBar bar;
    CHECK(bar.Create(&frame));
    CHECK(frame.GetMenuBar() == &bar && impl.m_hDefaultMenu == menu && !::GetMenu(frame.m_hWnd) && bar.GetCount() == 1);
    CHECK(Throws([&] { impl.SetMenuBar(&bar); }));
    ToolBar tools;
    CHECK(tools.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 700));
    frame.DockPane(&bar);
    frame.DockPane(&tools);
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    frame.RecalcLayout();
    Pump();

    ToolBar::chars = 0;
    CHECK(impl.OnMenuChar('x') && !impl.OnMenuChar('y') && ToolBar::chars == 2);
    tools.ShowWindow(SW_HIDE);
    CHECK(!impl.OnMenuChar('x') && ToolBar::chars == 2);
    tools.ShowWindow(SW_SHOWNOACTIVATE);
    Frame other;
    other.Open();
    CHECK(!other.Shared().OnMenuChar('x') && ToolBar::chars == 2);    // has no toolbars of its own

    BOOL accelerators = 5;
    const CPoint outside(5000, 5000);
    CHECK(!impl.ProcessKeyboard(VK_DOWN, &accelerators) && accelerators == TRUE);
    CHECK(!impl.ProcessMouseClick(WM_LBUTTONDOWN, outside, nullptr) && !impl.ProcessMouseMove(outside));
    CHECK(!impl.ProcessMouseWheel(0, 0));
    CHECK(impl.OnShowPopupMenu(nullptr, &frame));

    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    const auto open = [&] {
        auto* popup = new Popup;
        CHECK(popup->Create(&frame, 300, 300, CommandMenu()));
        CHECK(CMFCPopupMenu::GetSafeActivePopupMenu() == popup);
        return popup;
    };
    auto* popup = open();
    CHECK(!impl.IsCustomizePane(popup) && impl.OnShowPopupMenu(popup, &frame));
    accelerators = 5;
    CHECK(impl.ProcessKeyboard(VK_DOWN, &accelerators) && accelerators == TRUE && Popup::key == VK_DOWN);
    CRect bounds;
    popup->GetWindowRect(bounds);
    const CPoint inside(bounds.left + 15, bounds.top + 10);
    CHECK(!impl.ProcessMouseMove(inside) && impl.ProcessMouseMove(outside) && impl.ProcessMouseWheel(0, 0));
    CHECK(!impl.ProcessMouseClick(WM_LBUTTONDOWN, inside, popup->m_hWnd) && CMFCPopupMenu::GetSafeActivePopupMenu() == popup);
    // A click elsewhere closes the menu and is not swallowed.
    CHECK(!impl.ProcessMouseClick(WM_LBUTTONDOWN, outside, nullptr) && Popup::asked == 1);
    Pump();
    CHECK(!CMFCPopupMenu::GetSafeActivePopupMenu());
    open();
    MSG alt{frame.m_hWnd, WM_SYSKEYDOWN, VK_MENU, 0x20000000};
    CHECK(frame.PreTranslateMessage(&alt));    // so does Alt
    Pump();
    CHECK(!CMFCPopupMenu::GetSafeActivePopupMenu());

    MSG help{frame.m_hWnd, WM_KEYDOWN, VK_F1, 0};
    CHECK(Impl::IsHelpKey(&help));
    help.lParam = 0x40000000;
    CHECK(!Impl::IsHelpKey(&help));
    help.lParam = 0;
    help.message = WM_KEYUP;
    CHECK(!Impl::IsHelpKey(&help));
}

void CheckCaption() {
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VisualManager));
    CMFCVisualManager::GetInstance();
    const auto count = [](DWORD style) {
        Frame frame;
        frame.Open(style);
        return static_cast<int>(frame.Shared().m_lstCaptionSysButtons.GetCount());
    };
    CHECK(count(WS_CAPTION) == 0 && count(WS_CAPTION | WS_SYSMENU) == 1);
    CHECK(count(WS_CAPTION | WS_MINIMIZEBOX) == 0 && count(WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX) == 2);

    Frame frame;
    frame.Open();
    auto& impl = frame.Shared();
    CHECK((frame.GetStyle() & WS_CAPTION) == WS_DLGFRAME && VisualManager::region == CSize(600, 400));
    const CRect caption = impl.GetCaptionRect();
    auto* close = impl.GetSysButton(AFX_HTCLOSE);
    auto* maximize = impl.GetSysButton(AFX_HTMAXBUTTON);
    auto* minimize = impl.GetSysButton(AFX_HTMINBUTTON);
    CHECK(close && maximize && minimize && !impl.GetSysButton(HTCLOSE));
    const CRect first = close->GetRect(), last = minimize->GetRect();
    CHECK(first.Size() == CSize(20, 12) && first.right == caption.right && last.right == first.left - 20);
    CHECK(first.top >= caption.top && first.bottom <= caption.bottom && first.top == last.top);

    // Only the position of the caption on the screen depends on the borders.
    CRect window;
    frame.GetWindowRect(window);
    CPoint origin;
    bool found = false;
    for (int y = 0; y < 60 && !found; ++y)
        for (int x = window.Width() - 1; x > window.Width() - 60 && !found; --x)
            if (impl.OnNcHitTest(window.TopLeft() + CPoint(x, y)) == AFX_HTCLOSE) {
                origin = window.TopLeft() + CPoint(x, y) - CPoint(first.right - 1, first.top);
                found = true;
            }
    CHECK(found);
    const CPoint overClose = origin + first.CenterPoint(), overMinimize = origin + last.CenterPoint();
    CHECK(impl.OnNcHitTest(overMinimize) == AFX_HTMINBUTTON);
    CHECK(impl.OnNcHitTest(origin + CPoint(last.left - 30, last.CenterPoint().y)) == HTCAPTION);
    CHECK(impl.OnNcHitTest(origin + CPoint(caption.left + 3, last.CenterPoint().y)) == HTSYSMENU);
    CHECK(impl.OnNcHitTest(window.CenterPoint()) == HTNOWHERE);

    impl.OnTrackCaptionButtons(overClose);
    CHECK(impl.m_nHotSysButton == AFX_HTCLOSE && close->m_bFocused && ::GetCapture() == frame.m_hWnd);
    impl.OnTrackCaptionButtons(overMinimize);
    CHECK(impl.m_nHotSysButton == AFX_HTMINBUTTON && !close->m_bFocused && minimize->m_bFocused);
    impl.OnLButtonDown(CPoint(0, 0));
    CHECK(impl.m_nHitSysButton == AFX_HTMINBUTTON && minimize->m_bPushed);
    impl.UpdateCaption();
    CHECK(impl.GetSysButton(AFX_HTMINBUTTON) == minimize && minimize->m_bPushed);
    impl.OnTrackCaptionButtons(window.CenterPoint());
    CHECK(!impl.m_nHotSysButton && impl.m_nHitSysButton && ::GetCapture() == frame.m_hWnd);
    impl.OnLButtonUp(CPoint(0, 0));    // not over the button
    Pump();
    CHECK(!frame.command && !impl.m_nHitSysButton && !minimize->m_bPushed && !::GetCapture());
    impl.OnTrackCaptionButtons(overMinimize);
    impl.OnLButtonDown(CPoint(0, 0));
    impl.OnLButtonUp(CPoint(0, 0));
    Pump();
    CHECK(frame.command == SC_MINIMIZE);
    close->m_bEnabled = FALSE;
    impl.OnTrackCaptionButtons(overClose);
    CHECK(!impl.m_nHotSysButton);
    impl.StopCaptionButtonsTracking();
    impl.SetHighlightedSysButton(AFX_HTMAXBUTTON);
    impl.SetHighlightedSysButton(HTCAPTION);
    CHECK(maximize->m_bFocused);

    impl.m_rectRedraw = CRect(1, 2, 3, 4);
    CHECK(impl.OnNcPaint() && VisualManager::count == 3 && VisualManager::area == CRect(1, 2, 3, 4));
    VisualManager::handled = FALSE;
    CHECK(!impl.OnNcPaint());
    WINDOWPOS position{frame.m_hWnd, nullptr, 0, 0, 321, 123, 0};
    VisualManager::shaped = TRUE;
    impl.OnWindowPosChanging(&position);
    CHECK(impl.m_bIsWindowRgn && VisualManager::region == CSize(321, 123));
    VisualManager::shaped = FALSE;
    position.flags = SWP_NOSIZE;
    position.cx = 5;
    impl.OnWindowPosChanging(&position);
    CHECK(impl.m_bIsWindowRgn && VisualManager::region == CSize(321, 123));
    impl.OnActivateApp(TRUE);
    CHECK(VisualManager::app == 1);

    NCCALCSIZE_PARAMS size{};
    size.rgrc[0] = CRect(100, 100, 500, 400);
    CHECK(!impl.OnNcCalcSize(TRUE, &size));
    CHECK(size.rgrc[0].left == 100 && size.rgrc[0].top == 100 + ::GetSystemMetrics(SM_CYCAPTION) && size.rgrc[0].bottom == 400);
    MINMAXINFO limits{};
    impl.OnGetMinMaxInfo(&limits);
    CHECK(limits.ptMaxSize.x > 0 && limits.ptMaxSize.y > 0);

    // Without an owner drawn caption the system does everything again.
    const int painted = VisualManager::painted;
    VisualManager::owner = FALSE;
    impl.OnChangeVisualManager();
    CHECK((frame.GetStyle() & WS_CAPTION) == WS_CAPTION && !impl.m_bIsWindowRgn);
    CHECK(!impl.OnNcPaint() && VisualManager::painted == painted && impl.OnNcHitTest(overMinimize) == HTNOWHERE);
    size.rgrc[0] = CRect(100, 100, 500, 400);
    CHECK(!impl.OnNcCalcSize(TRUE, &size) && size.rgrc[0].top == 100);
    limits = MINMAXINFO{};
    impl.OnGetMinMaxInfo(&limits);
    CHECK(!limits.ptMaxSize.x);
    VisualManager::owner = TRUE;
    impl.m_bIsOleInPlaceActive = TRUE;
    CHECK(!impl.OnNcPaint());
    impl.m_bIsOleInPlaceActive = FALSE;
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", SW_SHOWNORMAL));
    CHECK(AfxOleInit());
    app.SetRegistryKey(L"OpenMFC frame test");
    app.SetRegistryBase(L"State");
    app.CleanState();
    CheckFrameList();
    CheckUserToolBars();
    CheckPlacement();
    CheckMenus();
    CheckCaption();
    app.CleanState();
    std::puts("frame implementation: all checks passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
