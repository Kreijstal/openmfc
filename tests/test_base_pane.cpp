// CBasePane: the windows, states and messages of dockable panes. Runs against
// either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxglobalutils.h>
#include <afxole.h>
#include <afxpriv.h>
#include <afxregpath.h>
#include <oleacc.h>

#include <cstdio>
#include <cwchar>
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


class BasePaneManager : public CMFCVisualManager {
    DECLARE_DYNCREATE(BasePaneManager)
public:
    static CRect client, clip;
    void OnFillBarBackground(CDC* dc, CBasePane*, CRect bounds, CRect region, BOOL) override {
        client = bounds;
        clip = region;
        dc->FillSolidRect(bounds, RGB(1, 2, 3));
    }
};
IMPLEMENT_DYNCREATE(BasePaneManager, CMFCVisualManager)
CRect BasePaneManager::client, BasePaneManager::clip;

namespace {
using Manager = BasePaneManager;
#define CHECK_(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

class App : public CWinAppEx {
public:
    using CWinAppEx::SetRegistryKey;
} app;

std::string calls;
std::string Take() {
    std::string result;
    result.swap(calls);
    return result;
}

template<class Base> class Frame : public Base {
public:
    using Base::m_bHelpMode;
    const char* name = "frame ";
    CMenu* bar = nullptr;
    bool eatKeys = false;
    WPARAM menuPane = 0;
    LPARAM menuPoint = 0;

    BOOL PreCreateWindow(CREATESTRUCT& create) override {
        if (bar) create.hMenu = *bar;
        return Base::PreCreateWindow(create);
    }
    void AdjustDockingLayout(HDWP positions) override {
        calls += "layout ";
        Base::AdjustDockingLayout(positions);
    }
    BOOL PreTranslateMessage(MSG* message) override {
        calls += name;
        return eatKeys || Base::PreTranslateMessage(message);
    }
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_TOOLBARMENU) {
            menuPane = wp;
            menuPoint = lp;
            return 0;
        }
        return Base::WindowProc(message, wp, lp);
    }
    bool Has(CBasePane& pane) {
        CObList panes;
        afxGlobalUtils.GetDockingManager(this)->GetPaneList(panes);
        return panes.Find(&pane) != nullptr;
    }
};

class Pane : public CBasePane {
public:
    using CBasePane::m_AccData;
    using CBasePane::m_bIsDlgControl;
    using CBasePane::m_bIsRestoredFromRegistry;
    using CBasePane::m_bRecentVisibleState;
    using CBasePane::m_dwControlBarStyle;
    using CBasePane::m_dwEnabledAlignment;
    using CBasePane::m_dwStyle;
    using CBasePane::m_pDockBarRow;
    using CBasePane::m_pDockSite;
    using CBasePane::m_rectBar;

    BOOL Open(CWnd* parent, UINT id, DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP, DWORD barStyle = 0) {
        return CreateEx(0, nullptr, L"Pane", style, CRect(10, 10, 110, 60), parent, id, barStyle);
    }
    BOOL IsFloating() const override { calls += "floating? "; return CBasePane::IsFloating(); }
    BOOL IsTabbed() const override { calls += "tabbed? "; return CBasePane::IsTabbed(); }
    BOOL IsVisible() const override { calls += "visible? "; return CBasePane::IsVisible(); }
    void SetPaneStyle(DWORD style) override { calls += "style "; CBasePane::SetPaneStyle(style); }
    void AdjustDockingLayout(HDWP positions) override { calls += "adjust "; CBasePane::AdjustDockingLayout(positions); }
    void DoPaint(CDC* dc) override { ++paints; CBasePane::DoPaint(dc); }
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disable) override { updated = target; disabled = disable; }
    void DoDataExchange(CDataExchange* exchange) override { calls += exchange->m_bSaveAndValidate ? "save " : "load "; }
    INT_PTR OnToolHitTest(CPoint point, TOOLINFO*) const override { return point.x == 3 && point.y == -4 ? 0x37 : -1; }
    BOOL OnSetAccData(long child) override { lastChild = child; return CBasePane::OnSetAccData(child); }
    BOOL IsAccessibilityCompatible() override { return compatible; }

    int paints = 0;
    CFrameWnd* updated = nullptr;
    BOOL disabled = -1, compatible = TRUE;
    long lastChild = -1;
};

class Row : public CDockingPanesRow {
public:
    explicit Row(CDockSite* site) : CDockingPanesRow(site, 0, 0) {}
    void OnResizePane(CBasePane* pane) override { resized = pane; }
    CBasePane* resized = nullptr;
};

VARIANT Child(long id) {
    VARIANT result;
    ::VariantInit(&result);
    result.vt = VT_I4;
    result.lVal = id;
    return result;
}

using TextFunction = HRESULT (CBasePane::*)(VARIANT, BSTR*);
std::wstring Text(Pane& pane, TextFunction function, long child) {
    BSTR text = nullptr;
    if ((pane.*function)(Child(child), &text) != S_OK) return L"-";
    const std::wstring result(text ? text : L"null");
    ::SysFreeString(text);
    return result;
}

void CheckState(Frame<CFrameWndEx>& frame) {
    void* memory = std::malloc(sizeof(Pane));
    std::memset(memory, 0x5a, sizeof(Pane));
    Pane& fresh = *new (memory) Pane;
    CHECK(!fresh.m_dwStyle && !fresh.m_dwEnabledAlignment && !fresh.m_dwControlBarStyle && !fresh.m_pDockSite);
    CHECK(!fresh.IsDialogControl() && !fresh.IsMDITabbed() && fresh.IsDocked() && !fresh.GetPaneRow());
    CHECK(fresh.GetDockingMode() == DT_STANDARD);
    fresh.SetDockingMode(DT_IMMEDIATE);
    CHECK(fresh.GetDockingMode() == DT_IMMEDIATE);
    fresh.SetMDITabbed(TRUE);
    CHECK(fresh.IsMDITabbed());
    fresh.SetPaneStyle(0x12345678);
    CHECK(fresh.GetCurrentAlignment() == 0x5000 && fresh.IsHorizontal() == 0x0000);
    HWND tab = reinterpret_cast<HWND>(1);
    CHECK(!fresh.GetParentTabWnd(tab) && !tab && !fresh.GetParentMiniFrame());

    CHECK(!fresh.CreateEx(0, L"no such class", L"", WS_CHILD | CBRS_TOP, CRect(0, 0, 9, 9), &frame, 5, 3));
    CHECK(fresh.m_dwControlBarStyle == 3 && !fresh.m_pDockSite);

    Pane pane;
    pane.m_dwStyle = 0x0fff;
    Take();
    CHECK(pane.CreateEx(WS_EX_CLIENTEDGE, nullptr, L"Title", WS_CHILD | WS_VISIBLE | CBRS_LEFT, CRect(10, 10, 110, 60),
                        &frame, 20, AFX_CBRS_FLOAT | AFX_CBRS_CLOSE));
    CHECK(Take() == "style ");
    CHECK(pane.GetPaneStyle() == (0x0fff | WS_CHILD | WS_VISIBLE | CBRS_LEFT) && pane.GetStyle() == (WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CHECK((pane.GetExStyle() & WS_EX_CLIENTEDGE) && pane.GetDockSiteFrameWnd() == &frame);
    CHECK(pane.CanFloat() && pane.CanBeClosed() && !pane.CanAutoHide());

    pane.m_dwEnabledAlignment = CBRS_ALIGN_LEFT;
    pane.m_bRecentVisibleState = 2;
    pane.m_bIsRestoredFromRegistry = 3;
    pane.m_bIsDlgControl = 4;
    pane.m_rectBar = CRect(5, 6, 70, 80);
    Pane copy;
    copy.CopyState(&pane);
    CHECK(copy.GetEnabledAlignment() == CBRS_ALIGN_LEFT && copy.GetRecentVisibleState() == 2 && copy.IsRestoredFromRegistry() == 3);
    CHECK(copy.IsDialogControl() == 4 && copy.GetDockSiteFrameWnd() == &frame && copy.GetPaneRect() == CRect(5, 6, 70, 80));
    CHECK(copy.GetPaneStyle() == pane.GetPaneStyle() && copy.GetControlBarStyle() == pane.GetControlBarStyle());

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        pane.Serialize(archive);
    }
    CHECK(file.GetLength() == 8);
    file.SeekToBegin();
    Pane loaded;
    loaded.m_dwStyle = 0x2410;
    {
        CArchive archive(&file, CArchive::load);
        loaded.Serialize(archive);
    }
    CHECK(loaded.m_dwStyle == 0x3410 && loaded.GetRecentVisibleState() == TRUE);
    pane.DestroyWindow();
    fresh.~Pane();
    std::free(memory);
}

void CheckSettings(Frame<CFrameWndEx>& frame) {
    Pane pane;
    CHECK(pane.Open(&frame, 77));
    const CString section = AFXGetRegPath(L"BasePanes") + L"BasePane-";
    const auto stored = [&](LPCWSTR suffix) {
        DWORD value = 99, size = sizeof(value);
        ::RegGetValue(HKEY_CURRENT_USER, section + suffix, L"IsVisible", RRF_RT_REG_DWORD, nullptr, &value, &size);
        return value;
    };
    CHECK(pane.SaveState() && stored(L"77") == 1);
    CHECK(pane.SaveState(nullptr, 5, 0x1f) && stored(L"51f") == 1);
    pane.ShowWindow(SW_HIDE);
    CHECK(pane.SaveState() && stored(L"77") == 0);
    pane.m_bRecentVisibleState = 9;
    CHECK(!pane.LoadState(nullptr, 6) && !pane.IsRestoredFromRegistry() && pane.GetRecentVisibleState() == 9);
    CHECK(pane.LoadState() && pane.IsRestoredFromRegistry() && !pane.GetRecentVisibleState());
    ::RegDeleteTree(HKEY_CURRENT_USER, AFXGetRegPath(L"BasePanes"));
    pane.DestroyWindow();
}

void CheckWindow(Frame<CFrameWndEx>& frame) {
    Pane pane;
    CHECK(pane.Open(&frame, 21));
    Take();
    pane.ShowPane(FALSE, FALSE, FALSE);
    CHECK(Take() == "floating? tabbed? adjust layout " && !pane.IsVisible());
    pane.ShowPane(TRUE, TRUE, TRUE);
    CHECK(pane.IsVisible() && pane.IsPaneVisible());

    const auto place = [&pane] {
        CRect bounds;
        pane.GetWindowRect(bounds);
        pane.GetParent()->ScreenToClient(bounds);
        return bounds;
    };
    CHECK(!pane.MoveWindow(CRect(20, 20, 140, 80)) && place() == CRect(20, 20, 140, 80));
    HDWP positions = pane.MoveWindow(CRect(30, 20, 140, 80), TRUE, ::BeginDeferWindowPos(1));
    CHECK(positions && place().left == 20 && ::EndDeferWindowPos(positions) && place().left == 30);
    CHECK(!pane.SetWindowPos(nullptr, 1, 2, 60, 70, SWP_NOZORDER) && place() == CRect(1, 2, 61, 72));
    positions = pane.SetWindowPos(nullptr, 5, 6, 50, 60, SWP_NOZORDER, ::BeginDeferWindowPos(1));
    CHECK(positions && place().left == 1 && ::EndDeferWindowPos(positions) && place() == CRect(5, 6, 55, 66));

    CDockSite site;
    CHECK(site.CreateEx(0, WS_CHILD, CRect(0, 0, 10, 10), &frame, 0));
    Row row(&site);
    pane.m_pDockBarRow = &row;
    pane.SetWindowPos(nullptr, 5, 6, 80, 60, SWP_NOZORDER);
    CHECK(row.resized == &pane);
    pane.m_pDockBarRow = nullptr;

    pane.paints = 0;
    ::RedrawWindow(pane, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(pane.paints == 1 && Manager::client == CRect(0, 0, 80, 60));
    ::RedrawWindow(pane, CRect(10, 10, 30, 30), nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(pane.paints == 2 && Manager::client == CRect(0, 0, 80, 60) && Manager::clip == CRect(10, 10, 30, 30));
    {
        CClientDC dc(&pane);
        pane.SendMessage(WM_PRINTCLIENT, reinterpret_cast<WPARAM>(dc.m_hDC), PRF_NONCLIENT);
        CHECK(pane.paints == 2);
        pane.SendMessage(WM_PRINTCLIENT, reinterpret_cast<WPARAM>(dc.m_hDC), PRF_CLIENT);
        CHECK(pane.paints == 3);
        CHECK(pane.SendMessage(WM_ERASEBKGND, reinterpret_cast<WPARAM>(dc.m_hDC)) == TRUE);
    }

    pane.SendMessage(WM_IDLEUPDATECMDUI, TRUE);
    CHECK(pane.updated == &frame && pane.disabled == TRUE);
    pane.updated = nullptr;
    pane.ShowWindow(SW_HIDE);
    pane.SendMessage(WM_IDLEUPDATECMDUI, TRUE);
    CHECK(!pane.updated);
    pane.ShowWindow(SW_SHOWNA);

    CHECK(pane.SendMessage(WM_HELPHITTEST, 0, MAKELPARAM(3, -4)) == HID_BASE_COMMAND + 0x37);
    CHECK(pane.SendMessage(WM_HELPHITTEST, 0, 0) == HID_BASE_CONTROL + 21);
    Take();
    CHECK(pane.SendMessage(WM_INITDIALOG) == TRUE && Take() == "load ");
    const HICON icon = ::LoadIcon(nullptr, IDI_ERROR);
    CHECK(!pane.SendMessage(WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon)));
    CHECK(reinterpret_cast<HICON>(pane.SendMessage(WM_SETICON, ICON_SMALL)) == icon);
    pane.OnPaneContextMenu(&frame, CPoint(-1, 0x22));
    CHECK(reinterpret_cast<HWND>(frame.menuPane) == pane.m_hWnd && static_cast<DWORD>(frame.menuPoint) == 0x22ffff);

    GetGlobalData()->m_bMenuAnimation = 77;
    pane.SendMessage(WM_SETTINGCHANGE);
    CHECK(GetGlobalData()->m_bMenuAnimation != 77);
    CBasePane::m_bMultiThreaded = TRUE;
    CHECK(pane.SendMessage(WM_HELPHITTEST) == HID_BASE_CONTROL + 21);
    CBasePane::m_bMultiThreaded = FALSE;

    // Keys go to the frames first, then to the controls in the pane.
    CButton one, two;
    CHECK(one.Create(L"1", WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 10, 10), &pane, 1));
    CHECK(two.Create(L"2", WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(20, 0, 30, 10), &pane, 2));
    const auto send = [&](UINT message, WPARAM key) {
        MSG input{one, message, key, 1};
        one.SetFocus();
        Take();
        return pane.PreTranslateMessage(&input);
    };
    CHECK(send(WM_KEYDOWN, VK_TAB) && Take() == "frame " && ::GetFocus() == two.m_hWnd);
    CHECK(!send(WM_TIMER, 0) && !send(WM_MOUSEWHEEL, 0));
    frame.eatKeys = true;
    CHECK(send(WM_KEYDOWN, VK_TAB) && ::GetFocus() == one.m_hWnd);
    frame.eatKeys = false;
    frame.m_bHelpMode = TRUE;
    CHECK(!send(WM_KEYDOWN, VK_TAB) && Take().empty() && ::GetFocus() == one.m_hWnd);
    frame.m_bHelpMode = FALSE;
    pane.DestroyWindow();
}

void CheckAccessibility(Frame<CFrameWndEx>& frame) {
    Pane pane;
    CHECK(pane.Open(&frame, 22));
    CHECK(Text(pane, &CBasePane::get_accName, 0) == L"Pane" && Text(pane, &CBasePane::get_accDescription, 0) == L"Pane");
    CHECK(Text(pane, &CBasePane::get_accHelp, 0) == L"ControlPane" && Text(pane, &CBasePane::get_accKeyboardShortcut, 0).empty());
    CHECK(Text(pane, &CBasePane::get_accValue, 0) == L"-" && Text(pane, &CBasePane::get_accDefaultAction, 0) == L"-");
    CHECK(pane.lastChild == -1);
    CHECK(Text(pane, &CBasePane::get_accName, 5) == L"-" && pane.lastChild == 5);

    pane.m_AccData.m_strAccName = L"name";
    pane.m_AccData.m_strAccValue = L"value";
    pane.m_AccData.m_strDescription = L"description";
    pane.m_AccData.m_strAccHelp = L"help";
    pane.m_AccData.m_strAccKeys = L"keys";
    pane.m_AccData.m_strAccDefAction = L"action";
    pane.m_AccData.m_nAccRole = 11;
    pane.m_AccData.m_bAccState = 12;
    pane.m_AccData.m_rectAccLocation = CRect(1, 2, 30, 50);
    CHECK(Text(pane, &CBasePane::get_accName, 1) == L"name" && Text(pane, &CBasePane::get_accValue, 1) == L"value");
    CHECK(Text(pane, &CBasePane::get_accDescription, 1) == L"description" && Text(pane, &CBasePane::get_accHelp, 1) == L"help");
    CHECK(Text(pane, &CBasePane::get_accKeyboardShortcut, 1) == L"keys" && Text(pane, &CBasePane::get_accDefaultAction, 1) == L"action");

    VARIANT result;
    CHECK(pane.get_accRole(Child(0), &result) == S_OK && result.vt == VT_I4 && result.lVal == ROLE_SYSTEM_CLIENT);
    CHECK(pane.get_accRole(Child(2), &result) == S_OK && result.lVal == 11 && pane.lastChild == 2);
    CHECK(pane.get_accState(Child(0), &result) == S_OK && result.lVal == STATE_SYSTEM_DEFAULT);
    CHECK(pane.get_accState(Child(3), &result) == S_OK && result.lVal == 12 && pane.lastChild == 3);
    CHECK(pane.get_accRole(Child(0), nullptr) == E_INVALIDARG && pane.get_accState(Child(0), nullptr) == E_INVALIDARG);
    long left = 0, top = 0, width = 0, height = 0;
    CRect bounds;
    pane.GetWindowRect(bounds);
    CHECK(pane.accLocation(&left, &top, &width, &height, Child(0)) == S_OK && left == bounds.left && top == bounds.top &&
          width == bounds.Width() && height == bounds.Height());
    CHECK(pane.accLocation(&left, &top, &width, &height, Child(1)) == S_OK && left == 1 && top == 2 && width == 29 && height == 48);
    CHECK(pane.accLocation(&left, nullptr, &width, &height, Child(1)) == E_INVALIDARG);

    CHECK(pane.accHitTest(5, 6, &result) == S_OK && result.vt == VT_I4 && result.lVal == CHILDID_SELF && pane.lastChild == MAKELONG(5, 6));
    pane.m_AccData.m_nAccHit = 3;
    CHECK(pane.accHitTest(5, 6, &result) == S_OK && result.lVal == MAKELONG(5, 6));
    long count = 9;
    CHECK(pane.get_accChildCount(&count) == S_OK && !count && pane.get_accChildCount(nullptr) == E_INVALIDARG);
    CHECK(pane.get_accFocus(&result) == DISP_E_MEMBERNOTFOUND && pane.get_accSelection(&result) == DISP_E_MEMBERNOTFOUND);
    CHECK(pane.get_accFocus(nullptr) == E_INVALIDARG && pane.get_accHelpTopic(nullptr, Child(0), nullptr) == S_FALSE);
    CHECK(pane.accSelect(SELFLAG_TAKEFOCUS, Child(0)) == E_INVALIDARG);
    CComPtr<IDispatch> parent;
    CHECK(pane.get_accParent(&parent) == S_OK && parent);
    CComQIPtr<IAccessible> window(parent);
    CComBSTR name;
    CHECK(window && window->get_accName(Child(0), &name) == S_OK && !std::wcscmp(name, L"Panes"));

    CHECK(pane.SendMessage(WM_GETOBJECT, 0, OBJID_CLIENT) > 0);
    pane.compatible = FALSE;
    CHECK(!pane.SendMessage(WM_GETOBJECT, 0, OBJID_CLIENT));
    pane.DestroyWindow();
}

template<class Window> void CheckManager(Window& frame) {
    Pane first, second;
    CHECK(first.Open(&frame, 30) && second.Open(&frame, 31) && first.GetDockSiteFrameWnd() == &frame);
    CHECK(!first.InsertPane(&second, &first) && !frame.Has(second));
    first.AddPane(&first);
    CHECK(frame.Has(first) && first.InsertPane(&second, &first, FALSE) && frame.Has(second));
    Take();
    first.CBasePane::AdjustDockingLayout();
    CHECK(Take().compare(0, 7, "layout ") == 0);
    CRect client;
    frame.GetClientRect(client);
    frame.ClientToScreen(client);
    DWORD alignment = 0;
    BOOL outer = FALSE;
    CHECK(first.IsPointNearDockSite(CPoint(client.left + 1, client.top + 100), alignment, outer) && alignment == CBRS_ALIGN_LEFT);
    first.RemovePaneFromDockManager(&second, FALSE);
    first.RemovePaneFromDockManager(&first, FALSE);
    CHECK(!frame.Has(first) && !frame.Has(second));
    first.DestroyWindow();
    second.DestroyWindow();
}

void CheckOtherParents(Frame<CFrameWndEx>& frame) {
    struct Plain : CFrameWnd {
        void PostNcDestroy() override {}
    } plain;
    CHECK(plain.Create(nullptr, L"Plain", WS_OVERLAPPEDWINDOW));
    Pane pane;
    CHECK(pane.Open(&plain, 40) && pane.GetDockSiteFrameWnd() == &plain);
    pane.AddPane(&pane);
    pane.RemovePaneFromDockManager(&pane);
    pane.DockPaneUsingRTTI(TRUE);
    DWORD alignment = 5;
    BOOL outer = 6;
    CHECK(!pane.InsertPane(&pane, &pane) && !pane.IsPointNearDockSite(CPoint(1, 1), alignment, outer) && alignment == 5);
    pane.m_pDockSite = nullptr;
    CHECK(pane.InsertPane(&pane, &pane) && pane.IsPointNearDockSite(CPoint(1, 1), alignment, outer));

    BYTE memory[64]{};
    auto* sheet = reinterpret_cast<DLGTEMPLATE*>(memory);
    sheet->style = WS_POPUP | WS_CAPTION;
    sheet->cx = sheet->cy = 80;
    CDialog dialog;
    CHECK(dialog.CreateIndirect(sheet, &frame));
    Pane control;
    CHECK(control.Open(&dialog, 41) && control.IsDialogControl() && control.GetDockSiteFrameWnd() == &frame);
    dialog.DestroyWindow();

    // Tabs of a control without a pane around it.
    CMFCTabCtrl tabs;
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D, CRect(200, 100, 400, 200), &frame, 700));
    Pane one, two;
    CHECK(one.Open(&tabs, 701) && two.Open(&tabs, 702) && one.IsTabbed() && !one.IsVisible());
    tabs.AddTab(&one, L"one");
    tabs.AddTab(&two, L"two");
    HWND tab = nullptr;
    CHECK(one.GetParentTabWnd(tab) == &tabs && tab == one.m_hWnd && !one.GetParentTabbedPane());
    CHECK(one.IsVisible() && two.IsVisible() && !two.IsPaneVisible());
    one.ShowPane(FALSE, FALSE, FALSE);
    CHECK(!one.IsVisible() && !tabs.IsTabVisible(0));
    one.ShowPane(TRUE, FALSE, FALSE);
    CHECK(one.IsVisible() && tabs.IsTabVisible(0));
    CHECK(!tabs.GetTabHicon(1));
    two.SendMessage(WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(::LoadIcon(nullptr, IDI_ERROR)));
    CHECK(tabs.GetTabHicon(1));
    two.m_dwControlBarStyle = AFX_CBRS_FLOAT;
    tabs.EnableTabDetach(1, TRUE);
    CHECK(two.CanFloat());
    tabs.EnableTabDetach(1, FALSE);
    CHECK(!two.CanFloat());
    tabs.DestroyWindow();
}

void CheckMiniFrame(Frame<CFrameWndEx>& frame) {
    CDockablePane host;
    CHECK(host.Create(L"Host", &frame, CRect(0, 0, 150, 120), TRUE, 50,
                      WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
    host.EnableDocking(CBRS_ALIGN_ANY);
    CHECK(host.FloatPane(CRect(200, 200, 350, 330)));
    CPaneFrameWnd* mini = host.GetParentMiniFrame();
    CHECK(mini && !host.IsDocked() && mini->IsWindowVisible());
    host.CBasePane::ShowPane(FALSE, FALSE, FALSE);
    CHECK(!host.IsPaneVisible() && !mini->IsWindowVisible());
    host.CBasePane::ShowPane(TRUE, TRUE, FALSE);   // the frame appears later
    CHECK(host.IsPaneVisible() && !mini->IsWindowVisible());
    host.CBasePane::ShowPane(TRUE, FALSE, FALSE);
    CHECK(mini->IsWindowVisible());

    // The search passes other windows, and the owners of popups.
    Pane inner;
    CHECK(inner.Open(&host, 51) && inner.GetParentMiniFrame() == mini && !inner.IsDocked() && inner.GetDockSiteFrameWnd() == &frame);
    inner.updated = nullptr;
    inner.SendMessage(WM_IDLEUPDATECMDUI);
    CHECK(inner.updated == &frame && inner.disabled == FALSE);
    CWnd popup;
    CHECK(popup.CreateEx(0, AfxRegisterWndClass(0), L"", WS_POPUP, CRect(0, 0, 50, 50), mini, 0));
    Pane owned;
    CHECK(owned.Open(&popup, 52) && owned.GetParentMiniFrame() == mini);
    popup.DestroyWindow();
    host.DestroyWindow();
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC base pane tests");
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(BasePaneManager));

    auto& frame = *new Frame<CFrameWndEx>;
    CHECK(frame.Create(nullptr, L"Panes", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    CheckState(frame);
    CheckSettings(frame);
    CheckWindow(frame);
    CheckAccessibility(frame);
    CheckManager(frame);
    CheckOtherParents(frame);
    CheckMiniFrame(frame);

    CMDIFrameWndEx::m_bDisableSetRedraw = TRUE;
    CMenu bar, windows;
    CHECK(bar.CreateMenu() && windows.CreatePopupMenu());
    windows.AppendMenu(MF_STRING, 101, L"Tile");
    bar.AppendMenu(MF_POPUP, reinterpret_cast<UINT_PTR>(windows.m_hMenu), L"Window");
    auto& main = *new Frame<CMDIFrameWndEx>;
    main.bar = &bar;
    CHECK(main.Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 500, 400)));
    main.EnableDocking(CBRS_ALIGN_ANY);
    CheckManager(main);
    auto& child = *new Frame<CMDIChildWndEx>;
    child.name = "child ";
    CHECK(child.Create(nullptr, L"Child", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(0, 0, 300, 250), &main));
    child.EnableDocking(CBRS_ALIGN_ANY);
    CheckManager(child);
    Pane pane;
    CHECK(pane.Open(&child, 60));
    MSG input{pane, WM_KEYDOWN, 'A', 1};
    Take();
    CHECK(pane.PreTranslateMessage(&input) && Take().compare(0, 12, "child frame ") == 0);
    main.m_bHelpMode = TRUE;   // only the outermost frame counts
    CHECK(!pane.PreTranslateMessage(&input));

    std::puts("Base pane checks passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
    return 0;
}
