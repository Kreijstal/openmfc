// Independent x64 client that overrides virtual functions of library classes.
// The library has to call the override instead of its own function.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxole.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>

// Outside the unnamed namespace for DECLARE_DYNCREATE.
namespace overrides {
class VisualManager : public CMFCVisualManager {
    DECLARE_DYNCREATE(VisualManager)
public:
    void OnDrawTab(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs) override {
        ++drawn;
        CMFCVisualManager::OnDrawTab(dc, bounds, index, active, tabs);
    }
    void OnDrawTabContent(CDC* dc, CRect bounds, int index, BOOL active, const CMFCBaseTabCtrl* tabs, COLORREF text) override {
        ++contents;
        CMFCVisualManager::OnDrawTabContent(dc, bounds, index, active, tabs, text);
    }
    void OnUpdateSystemColors() override {
        ++colors;
        CMFCVisualManager::OnUpdateSystemColors();
    }
    BOOL OnEraseTabsFrame(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs) override {
        erased += !bounds.IsRectEmpty();
        return CMFCVisualManager::OnEraseTabsFrame(dc, bounds, tabs);
    }
    void OnEraseTabsArea(CDC* dc, CRect bounds, const CMFCBaseTabCtrl* tabs) override {
        erased += !bounds.IsRectEmpty();
        CMFCVisualManager::OnEraseTabsArea(dc, bounds, tabs);
    }
    COLORREF OnDrawPaneCaption(CDC* dc, CDockablePane* pane, BOOL active, CRect caption, CRect buttons) override {
        // All parameters arrive, also the last one.
        if (pane && caption.Width() > 0 && caption.Height() > 0 && buttons.right <= caption.right + 1 &&
            buttons.Width() < caption.Width() && buttons.top >= caption.top - 1) ++captions;
        return CMFCVisualManager::OnDrawPaneCaption(dc, pane, active, caption, buttons);
    }
    static int drawn, contents, colors, erased, captions;
};
int VisualManager::drawn, VisualManager::contents, VisualManager::colors, VisualManager::erased, VisualManager::captions;
IMPLEMENT_DYNCREATE(VisualManager, CMFCVisualManager)
}
using overrides::VisualManager;

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); std::exit(1); } } while (0)

std::set<std::string> calls;
#define CALLED() calls.insert(__FUNCTION__)

class App : public CWinAppEx {
public:
    void DoWaitCursor(int code) override {
        CALLED();
        waits += code;
        CWinAppEx::DoWaitCursor(code);
    }
    BOOL WriteProfileString(LPCWSTR, LPCWSTR, LPCWSTR value) override {
        CALLED();
        written = value;
        return TRUE;
    }
    BOOL LoadSysPolicies() override {
        CALLED();
        return CWinAppEx::LoadSysPolicies();
    }
    using CWinAppEx::m_pszProfileName;
    using CWinAppEx::SetRegistryKey;
    int waits = 0;
    CString written;
} app;

// Controls send their messages to the class of the object.
template<class Base>
class Control : public Base {
public:
    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        CALLED();
        return Base::PreCreateWindow(create);
    }
    void PreSubclassWindow() override {
        CALLED();
        Base::PreSubclassWindow();
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_APP) return 1234;
        return Base::WindowProc(message, wp, lp);
    }
};

void CheckControls(CWnd& parent) {
    const CRect bounds(0, 0, 100, 30);
    const auto check = [](CWnd& control) {
        CHECK(control.m_hWnd && ::SendMessage(control.m_hWnd, WM_APP, 0, 0) == 1234);
        CHECK(CWnd::FromHandlePermanent(control.m_hWnd) == &control);
        control.DestroyWindow();
    };
    Control<CHotKeyCtrl> keys;
    CHECK(keys.Create(WS_CHILD, bounds, &parent, 10));
    check(keys);
    Control<CToolBarCtrl> tools;
    CHECK(tools.Create(WS_CHILD, bounds, &parent, 11));
    check(tools);
    Control<CEdit> edit;
    CHECK(edit.Create(WS_CHILD, bounds, &parent, 12));
    check(edit);
    Control<CListCtrl> list;
    CHECK(list.Create(WS_CHILD, bounds, &parent, 13));
    check(list);
}

void CheckApplication() {
    {
        CWaitCursor wait;
        CHECK(!calls.empty());
        CHECK(app.waits == 1);
        wait.Restore();
        CHECK(app.waits == 1);
    }
    CHECK(app.waits == 0);
    CHECK(app.InitApplication());
    CHECK(!calls.empty());

    // Without a registry key, binary values are strings of the profile.
    LPCWSTR key = app.m_pszRegistryKey, file = app.m_pszProfileName;
    app.m_pszRegistryKey = nullptr;
    app.m_pszProfileName = L"unused.ini";
    BYTE data[]{0x12, 0xf0};
    CHECK(app.WriteProfileBinary(L"Section", L"Entry", data, sizeof(data)));
    app.m_pszRegistryKey = key;
    app.m_pszProfileName = file;
    CHECK(app.written == L"CBAP");
}

class Template : public CSingleDocTemplate {
public:
    Template() : CSingleDocTemplate(0, RUNTIME_CLASS(CDocument), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView)) {}
    void LoadTemplate() override {
        ++loads;
        CSingleDocTemplate::LoadTemplate();
    }
    BOOL SaveAllModified() override {
        ++saves;
        return CSingleDocTemplate::SaveAllModified();
    }
    void CloseAllDocuments(BOOL endSession) override {
        ++closes;
        CSingleDocTemplate::CloseAllDocuments(endSession);
    }
    int loads = 0, saves = 0, closes = 0;
};

class Frame : public CFrameWndEx {
public:
    void PostNcDestroy() override {}
    BOOL OnShowPopupMenu(CMFCPopupMenu* menu) override {
        ++shown;
        CFrameWndEx::OnShowPopupMenu(menu);
        if (menu && replace) {
            auto* bar = menu->GetMenuBar();
            CHECK(bar && bar->GetCount() == 2);
            CHECK(bar->ReplaceButton(501, CMFCToolBarMenuButton(601, nullptr, -1, L"Replaced")) == 1);
        }
        return !reject;
    }
    void OnClosePopupMenu(CMFCPopupMenu* menu) override {
        ++closed;
        CFrameWndEx::OnClosePopupMenu(menu);
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id != 502) return CFrameWndEx::OnCmdMsg(id, code, extra, info);
        if (code == CN_UPDATE_COMMAND_UI) static_cast<CCmdUI*>(extra)->Enable(TRUE);
        return TRUE;
    }
    BOOL OnDrawMenuImage(CDC* dc, const CMFCToolBarMenuButton* item, const CRect& image) override {
        CHECK(dc && item && image.Width() > 0);
        ++drawn;
        return FALSE;
    }
    int shown = 0, closed = 0, drawn = 0;
    bool replace = false, reject = false;
};

class PopupBar : public CMFCPopupMenuBar {
public:
    void ShowCommandMessageString(UINT command) override {
        shown.insert(command);
        CMFCPopupMenuBar::ShowCommandMessageString(command);
    }
    static std::set<UINT> shown;
};
std::set<UINT> PopupBar::shown;

// A menu class with message handlers and a bar of its own.
class Popup : public CMFCPopupMenu {
public:
    CMFCPopupMenuBar* GetMenuBar() override { return &bar; }
    BOOL InitMenuBar() override {
        ++initialized;
        return CMFCPopupMenu::InitMenuBar();
    }
    PopupBar bar;
    void PreSubclassWindow() override {
        ++subclassed;
        CMFCPopupMenu::PreSubclassWindow();
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        ++messages;
        return CMFCPopupMenu::WindowProc(message, wp, lp);
    }
    static int subclassed, messages, created, destroyed, keys, custom, initialized;

protected:
    afx_msg int OnCreate(CREATESTRUCT* create) {
        ++created;
        return CMFCPopupMenu::OnCreate(create);
    }
    afx_msg void OnDestroy() {
        ++destroyed;
        CMFCPopupMenu::OnDestroy();
    }
    afx_msg void OnKeyDown(UINT key, UINT count, UINT flags) {
        ++keys;
        CMFCPopupMenu::OnKeyDown(key, count, flags);
    }
    afx_msg LRESULT OnCustom(WPARAM wp, LPARAM lp) {
        ++custom;
        return wp + lp;
    }
    DECLARE_MESSAGE_MAP()
};
int Popup::subclassed, Popup::messages, Popup::created, Popup::destroyed, Popup::keys, Popup::custom, Popup::initialized;
BEGIN_MESSAGE_MAP(Popup, CMFCPopupMenu)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_KEYDOWN()
    ON_MESSAGE(WM_APP, &Popup::OnCustom)
END_MESSAGE_MAP()

void Pump(UINT time = 300) {
    const DWORD end = ::GetTickCount() + time;
    while (static_cast<int>(end - ::GetTickCount()) > 0) {
        MSG message;
        while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) ::DispatchMessage(&message);
        ::Sleep(5);
    }
}

void CheckMenus(Frame& frame) {
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    HMENU items = ::CreatePopupMenu();
    ::AppendMenu(items, MF_STRING, 501, L"First");
    ::AppendMenu(items, MF_STRING, 502, L"Second");

    frame.replace = true;
    auto* menu = new CMFCPopupMenu;
    CHECK(menu->Create(&frame, 200, 200, items, FALSE, TRUE));
    CHECK(frame.shown && !frame.closed);
    CHECK(menu->GetMenuItemCount() == 2 && menu->GetMenuItem(0)->m_nID == 601);
    CHECK(menu->GetMenuItem(0)->m_strText == L"Replaced");
    Pump();
    CHECK(frame.drawn);
    menu->CloseMenu();
    Pump(50);
    CHECK(frame.closed == 1);

    // The frame has a handler for one of the commands.
    frame.replace = false;
    items = ::CreatePopupMenu();
    ::AppendMenu(items, MF_STRING, 501, L"First");
    ::AppendMenu(items, MF_STRING, 502, L"Second");
    menu = new CMFCPopupMenu;
    CHECK(menu->Create(&frame, 200, 200, items, FALSE, FALSE));
    constexpr UINT idleUpdate = 0x363;   // WM_IDLEUPDATECMDUI
    ::SendMessage(menu->GetMenuBar()->m_hWnd, idleUpdate, TRUE, 0);
    CHECK(menu->GetMenuItem(0)->m_nStyle & TBBS_DISABLED);
    CHECK(!(menu->GetMenuItem(1)->m_nStyle & TBBS_DISABLED));
    menu->CloseMenu();
    Pump(50);

    items = ::CreatePopupMenu();
    ::AppendMenu(items, MF_STRING, 501, L"First");
    ::AppendMenu(items, MF_STRING, 502, L"Second");
    auto* derived = new Popup;
    CHECK(derived->Create(&frame, 200, 200, items, FALSE, TRUE));
    CHECK(Popup::subclassed == 1 && Popup::created == 1 && Popup::messages);
    CHECK(Popup::initialized == 1 && derived->bar.m_hWnd && derived->bar.GetCount() == 2);
    CHECK(::GetParent(derived->bar.m_hWnd) == derived->m_hWnd && derived->bar.GetButton(1)->m_nID == 502);
    CHECK(::SendMessage(derived->m_hWnd, WM_APP, 3, 4) == 7 && Popup::custom == 1);
    ::SendMessage(derived->m_hWnd, WM_KEYDOWN, VK_DOWN, 1);
    CHECK(Popup::keys == 1 && derived->GetSelItem());
    CHECK(PopupBar::shown.count(derived->GetSelItem()->m_nID));
    derived->CloseMenu();
    Pump(50);
    CHECK(Popup::destroyed == 1);

    // The frame can keep the menu from opening.
    frame.reject = true;
    const int before = frame.shown;
    items = ::CreatePopupMenu();
    ::AppendMenu(items, MF_STRING, 501, L"First");
    menu = new CMFCPopupMenu;
    menu->Create(&frame, 200, 200, items, FALSE, TRUE);
    CHECK(frame.shown > before && !CMFCPopupMenu::GetActiveMenu());
    frame.reject = false;
}

class ToolBar : public CMFCToolBar {
public:
    void OnFillBackground(CDC* dc) override {
        CHECK(dc);
        ++filled;
    }
    CSize CalcSize(BOOL vertical) override {
        ++measured;
        return CMFCToolBar::CalcSize(vertical);
    }
    BOOL AllowShowOnPaneMenu() const override { return onMenu; }
    void GetPaneName(CString& name) const override { name = L"Pane name"; }
    int filled = 0, measured = 0;
    bool onMenu = true;
};

void CheckToolBar(Frame& frame) {
    ToolBar bar;
    CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 700));
    bar.InsertButton(CMFCToolBarButton(701, -1, L"Button"));
    const CSize size = bar.CalcFixedLayout(FALSE, TRUE);
    CHECK(size.cx > 0 && size.cy > 0 && bar.measured);
    ::MoveWindow(bar.m_hWnd, 0, 0, 200, 40, TRUE);
    ::RedrawWindow(bar.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(bar.filled);
    bar.DestroyWindow();
}

class Tabs : public CMFCTabCtrl {
public:
    BOOL GetTabLabel(int index, CString& label) const override {
        ++labels;
        return CMFCTabCtrl::GetTabLabel(index, label);
    }
    void OnChangeTabs() override { ++changes; }
    void OnDraw(CDC* dc) override {
        ++draws;
        CMFCTabCtrl::OnDraw(dc);
    }
    mutable int labels = 0;
    int changes = 0, draws = 0;
};

class Pane : public CDockablePane {
public:
    void OnBeforeChangeParent(CWnd* next, BOOL delay) override {
        ++leaving;
        CHECK(next);
        CDockablePane::OnBeforeChangeParent(next, delay);
    }
    void OnAfterChangeParent(CWnd* previous) override {
        ++moved;
        CDockablePane::OnAfterChangeParent(previous);
    }
    void OnAfterDock(CBasePane* target, LPCRECT bounds, AFX_DOCK_METHOD method) override {
        ++docked;
        CHECK(target == this && !bounds && method == DM_UNKNOWN);
        CDockablePane::OnAfterDock(target, bounds, method);
    }
    int leaving = 0, moved = 0, docked = 0;
};

void CheckDocking(Frame& frame) {
    Pane pane;
    CHECK(pane.Create(L"Docked", &frame, CRect(0, 0, 150, 150), TRUE, 41,
                      WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
    pane.EnableDocking(CBRS_ALIGN_ANY);
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.DockPane(&pane);
    // The parent window stays the frame, but the pane hears of it.
    CHECK(pane.leaving == 1 && pane.moved == 1 && pane.docked == 1);

    Pane below;
    CHECK(below.Create(L"Below", &frame, CRect(0, 0, 150, 150), TRUE, 42,
                       WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
    below.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(below.DockToWindow(&pane, CBRS_ALIGN_BOTTOM));
    CHECK(below.leaving == 1 && below.moved == 1 && below.docked == 1);
    below.DestroyWindow();
    pane.DestroyWindow();

    // An open frame switches to a new visual manager at once.
    const int colors = VisualManager::colors;
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VisualManager));
    CHECK(VisualManager::colors == colors + 1);
}

void CheckTabs(CWnd& parent) {
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VisualManager));
    CHECK(CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(VisualManager)) && VisualManager::colors);
    CWnd first, second;
    Tabs tabs;
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 300, 200), &parent, 20, CMFCTabCtrl::LOCATION_TOP));
    CHECK(first.Create(L"STATIC", L"", WS_CHILD, CRect(), &tabs, 21));
    CHECK(second.Create(L"STATIC", L"", WS_CHILD, CRect(), &tabs, 22));
    tabs.AddTab(&first, L"First");
    tabs.AddTab(&second, L"Second");
    CHECK(tabs.changes >= 2);
    tabs.labels = 0;
    tabs.ShowWindow(SW_SHOW);
    ::RedrawWindow(tabs.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(tabs.draws && VisualManager::drawn >= 2 && VisualManager::contents >= 2 && tabs.labels);
    CHECK(VisualManager::erased >= 2);
    tabs.DestroyWindow();

    CDockablePane pane;
    CHECK(pane.Create(L"Pane", &parent, CRect(0, 0, 200, 150), TRUE, 40,
                      WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
    ::RedrawWindow(pane.m_hWnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(VisualManager::captions);
    pane.DestroyWindow();
    CMFCVisualManager::SetDefaultManager(nullptr);
}

class Grid : public CMFCPropertyGridCtrl {
public:
    void OnDrawList(CDC* dc) override {
        ++lists;
        CMFCPropertyGridCtrl::OnDrawList(dc);
    }
    void OnFillBackground(CDC* dc, CRect client) override {
        ++fills;
        CMFCPropertyGridCtrl::OnFillBackground(dc, client);
    }
    int lists = 0, fills = 0;
};

void CheckGrid(CWnd& parent) {
    Grid grid;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 200), &parent, 30));
    grid.AddProperty(new CMFCPropertyGridProperty(L"Name", COleVariant(L"Value"), L"Description"));
    ::RedrawWindow(grid.m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(grid.lists && grid.fills);
    grid.DestroyWindow();
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CHECK(AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES | ICC_HOTKEY_CLASS};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC override tests");
    app.InitContextMenuManager();
    CheckApplication();

    auto* type = new Template;
    const int loads = type->loads;
    app.AddDocTemplate(type);
    CHECK(type->loads == loads + 1);
    CHECK(app.SaveAllModified() && type->saves == 1);
    app.CloseAllDocuments(FALSE);
    CHECK(type->closes == 1);

    Frame frame;
    CHECK(frame.Create(nullptr, L"Overrides", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    CheckControls(frame);
    CheckToolBar(frame);
    CheckTabs(frame);
    CheckDocking(frame);
    CheckGrid(frame);
    CheckMenus(frame);
    frame.DestroyWindow();
    std::puts("Override tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
