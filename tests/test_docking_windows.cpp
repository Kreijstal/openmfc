// The small windows of docking: the shade over the new place of a pane, a smart
// docking guide, the parameters of the guides, and the frame of a floating bar.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxpriv.h>
#include <afxdockingmanager.h>
#include <afxsmartdockingguide.h>
#include <afxsmartdockinghighlighterwnd.h>
#include <afxtabbedpane.h>
#include <cstdio>
#include <initializer_list>
#include <vector>

static int checks = 0, failures = 0;
#define CHECK(condition) \
    do { \
        ++checks; \
        if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } \
    } while (0)

struct App : CWinAppEx {
    App() { SetRegistryKey(L"OpenMFC tests"); }
} app;

static bool HasRegion(const CWnd& window, std::initializer_list<CRect> parts) {
    CRgn expected, actual;
    expected.CreateRectRgn(0, 0, 0, 0);
    actual.CreateRectRgn(0, 0, 0, 0);
    for (const CRect& part : parts) {
        CRgn next;
        next.CreateRectRgnIndirect(part);
        expected.CombineRgn(&expected, &next, RGN_OR);
    }
    return window.GetWindowRgn(actual) != ERROR && actual.EqualRgn(&expected);
}

static CRect RectOf(const CWnd& window) {
    CRect rect;
    window.GetWindowRect(rect);
    return rect;
}

struct Shade : CSmartDockingHighlighterWnd {
    using CSmartDockingHighlighterWnd::m_bShown;
    using CSmartDockingHighlighterWnd::m_bTabbed;
    using CSmartDockingHighlighterWnd::m_bUseThemeColorInShading;
    using CSmartDockingHighlighterWnd::m_pDockingWnd;
    using CSmartDockingHighlighterWnd::m_pWndOwner;
    using CSmartDockingHighlighterWnd::m_rectLast;
    using CSmartDockingHighlighterWnd::m_rectTab;
    int moves = 0;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_SHOWWINDOW || (message == WM_WINDOWPOSCHANGING &&
            (reinterpret_cast<WINDOWPOS*>(lParam)->flags & SWP_SHOWWINDOW))) ++moves;
        return CSmartDockingHighlighterWnd::WindowProc(message, wParam, lParam);
    }
};

static void TestShade(CWnd& owner) {
    Shade shade;
    CHECK(!shade.m_pWndOwner && !shade.m_pDockingWnd && !shade.m_bShown && !shade.m_bTabbed);
    shade.Hide();
    shade.Create(&owner);
    CHECK(shade.m_hWnd && shade.m_pWndOwner == &owner && ::GetWindow(shade, GW_OWNER) == owner);
    CHECK(!shade.IsWindowVisible() && (shade.GetStyle() & WS_POPUP));
    if (afxGlobalData.m_nBitsPerPixel > 8) {
        COLORREF key = 0;
        BYTE opacity = 0;
        DWORD flags = 0;
        CHECK((shade.GetExStyle() & WS_EX_LAYERED) && shade.GetLayeredWindowAttributes(&key, &opacity, &flags));
        CHECK(flags == LWA_ALPHA && opacity > 0 && opacity < 255);
    }
    shade.SetDockingWnd(&owner);
    CHECK(shade.m_pDockingWnd == &owner);

    const CRect place(100, 110, 200, 190);
    shade.ShowAt(place);
    CHECK(shade.m_bShown && !shade.m_bTabbed && shade.m_rectLast == place && shade.m_rectTab == CRect(0, 0, 0, 0));
    CHECK(shade.IsWindowVisible() && RectOf(shade) == place);
    const int moves = shade.moves;
    shade.ShowAt(place);
    CHECK(shade.moves == moves);   // it is already there

    // With the tab below, whose place is relative to the window.
    const CRect tab(10, 80, 40, 100);
    shade.ShowTabbedAt(place, tab);
    CHECK(shade.m_bTabbed && shade.m_rectLast == place && shade.m_rectTab == tab);
    CHECK(RectOf(shade) == CRect(100, 110, 200, 210));
    CHECK(HasRegion(shade, {CRect(0, 0, 100, 80), tab}));
    shade.ShowAt(place);
    CRgn region;
    region.CreateRectRgn(0, 0, 0, 0);
    CHECK(!shade.m_bTabbed && RectOf(shade) == place && shade.GetWindowRgn(region) == ERROR);

    // Tabs at the top: the window starts at the tab.
    CTabbedPane::m_bTabsAlwaysTop = TRUE;
    shade.ShowTabbedAt(place, CRect(0, 90, 30, 110));
    CHECK(RectOf(shade) == CRect(100, 90, 200, 190));
    CHECK(HasRegion(shade, {CRect(0, 0, 30, 20), CRect(0, 20, 100, 100)}));
    CTabbedPane::m_bTabsAlwaysTop = FALSE;

    shade.SendMessage(WM_CLOSE);
    CHECK(shade.m_hWnd && shade.IsWindowVisible());
    shade.Hide();
    CHECK(!shade.m_bShown && !shade.IsWindowVisible() && shade.m_rectLast == CRect(0, 0, 0, 0));
    shade.DestroyWindow();
}

static void TestParameters(CWnd& owner) {
    CSmartDockingInfo standard;
    CHECK(standard.m_sizeTotal == CSize(93, 93) && standard.m_nCentralGroupOffset == 5);
    CHECK(standard.m_clrTransparent == RGB(255, 0, 255) && standard.m_clrBaseBackground == CLR_INVALID);
    CHECK(!standard.m_bIsAlphaMarkers && !standard.m_bUseThemeColorInShading && standard.m_uiBaseBmpResID == 0);

    CSmartDockingInfo changed, copy;
    changed.m_sizeTotal = CSize(1, 2);
    changed.m_nCentralGroupOffset = 3;
    changed.m_clrTransparent = 4;
    changed.m_clrToneSrc = 5;
    changed.m_clrToneDest = 6;
    changed.m_clrBaseBackground = 7;
    changed.m_clrBaseBorder = 8;
    changed.m_uiBaseBmpResID = 0;
    changed.m_bUseThemeColorInShading = TRUE;
    changed.m_bIsAlphaMarkers = TRUE;
    changed.m_uiMarkerLightBmpResID[4] = 9;
    changed.CopyTo(copy);
    CHECK(copy.m_sizeTotal == CSize(1, 2) && copy.m_nCentralGroupOffset == 3 && copy.m_clrTransparent == 4);
    CHECK(copy.m_clrToneSrc == 5 && copy.m_clrToneDest == 6 && copy.m_clrBaseBackground == 7 && copy.m_clrBaseBorder == 8);
    CHECK(copy.m_bUseThemeColorInShading && copy.m_bIsAlphaMarkers && copy.m_uiMarkerLightBmpResID[4] == 9);

    CDockingManager::SetSmartDockingParams(changed);
    Shade shade;
    shade.Create(&owner);
    CHECK(shade.m_bUseThemeColorInShading);
    shade.DestroyWindow();
    CDockingManager::SetSmartDockingParams(standard);
}

struct Guide : CSmartDockingStandaloneGuideWnd {
    using CSmartDockingStandaloneGuideWnd::m_bIsDefaultImage;
    using CSmartDockingStandaloneGuideWnd::m_bIsHighlighted;
    using CSmartDockingStandaloneGuideWnd::m_bIsVert;
    using CSmartDockingStandaloneGuideWnd::m_clrFrame;
    using CSmartDockingStandaloneGuideWnd::m_hbmpFace;
    using CSmartDockingStandaloneGuideWnd::OnEraseBkgnd;
};

static void TestGuide(CWnd& owner) {
    CBitmap face, other;
    face.CreateBitmap(20, 30, 1, 32, nullptr);
    other.CreateBitmap(20, 30, 1, 32, nullptr);
    for (auto theme : {AFX_SDT_VS2005, AFX_SDT_VS2008}) {
        CDockingManager::SetDockingMode(DT_SMART, theme);
        Guide guide;
        CHECK(!guide.m_hbmpFace && !guide.m_bIsHighlighted);
        CRect place(50, 60, 70, 90);
        CHECK(guide.Create(place, face, ::CreateRectRgn(1, 1, 15, 15), &owner, TRUE, TRUE));
        CHECK(guide.m_bIsDefaultImage && guide.m_bIsVert && guide.m_hbmpFace == static_cast<HBITMAP>(face));
        CHECK(guide.m_clrFrame != CLR_INVALID);
        CHECK(RectOf(guide) == place && !guide.IsWindowVisible() && ::GetWindow(guide, GW_OWNER) == owner);
        CHECK(HasRegion(guide, {CRect(1, 1, 15, 15)}));
        guide.ShowWindow(SW_SHOWNOACTIVATE);
        guide.Highlight(TRUE);
        CHECK(guide.m_bIsHighlighted);
        guide.Highlight(FALSE);
        CHECK(!guide.m_bIsHighlighted);
        CHECK(guide.Assign(other, TRUE) && guide.m_hbmpFace == static_cast<HBITMAP>(other));
        CHECK(guide.Assign(nullptr, TRUE) && guide.m_hbmpFace == static_cast<HBITMAP>(other));
        guide.UpdateLayered();
        CHECK(guide.OnEraseBkgnd(nullptr));
        guide.SendMessage(WM_CLOSE);
        CHECK(guide.m_hWnd != nullptr);
        guide.DestroyWindow();
    }
    CDockingManager::SetDockingMode(DT_SMART, AFX_SDT_DEFAULT);
}

struct Context : CDockContext {
    explicit Context(CControlBar* bar) : CDockContext(bar) {}
    std::vector<int> calls;
    void StartDrag(CPoint) override { calls.push_back(HTCAPTION); }
    void StartResize(int hit, CPoint) override { calls.push_back(hit); }
    void ToggleDocking() override { calls.push_back(-1); }
};

struct Owner : CFrameWnd {
    using CFrameWnd::m_pFloatingFrameClass;
    void PostNcDestroy() override {}
};

static void TestFloatingBar() {
    Owner owner;
    CHECK(owner.Create(nullptr, L"Classic docking", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
    owner.EnableDocking(CBRS_ALIGN_ANY);
    owner.ShowWindow(SW_SHOWNA);
    CToolBar bar;
    CHECK(bar.CreateEx(&owner, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 0, 0, 0), 0xe880));
    const UINT buttons[]{101, 102, 103};
    CHECK(bar.SetButtons(buttons, 3));
    bar.SetWindowText(L"The bar");
    bar.EnableDocking(CBRS_ALIGN_ANY);
    delete bar.m_pDockContext;
    auto* context = new Context(&bar);
    bar.m_pDockContext = context;
    owner.DockControlBar(&bar);

    owner.FloatControlBar(&bar, CPoint(100, 100), CBRS_ALIGN_TOP);
    CHECK(bar.IsFloating());
    CHECK(bar.GetParentFrame()->GetRuntimeClass() == RUNTIME_CLASS(CMiniDockFrameWnd));
    auto& frame = *static_cast<CMiniDockFrameWnd*>(bar.GetParentFrame());
    CHECK(frame.m_wndDockBar.GetParent() == &frame && frame.m_wndDockBar.GetDlgCtrlID() == AFX_IDW_DOCKBAR_FLOAT);
    CHECK(frame.m_wndDockBar.m_bFloating && !frame.m_wndDockBar.m_bAutoDelete);
    CHECK(frame.IsWindowVisible() && ::GetWindow(frame, GW_OWNER) == owner);
    CHECK((frame.GetStyle() & MFS_MOVEFRAME) && (frame.GetStyle() & MFS_SYNCACTIVE) && (frame.GetStyle() & WS_CAPTION));
    CString title;
    frame.GetWindowText(title);
    CHECK(title == L"The bar");

    CMenu* menu = frame.GetSystemMenu(FALSE);
    CHECK(menu && menu->GetMenuState(SC_CLOSE, MF_BYCOMMAND) != UINT(-1));
    for (UINT command : {SC_SIZE, SC_MINIMIZE, SC_MAXIMIZE, SC_RESTORE})
        CHECK(menu && menu->GetMenuState(command, MF_BYCOMMAND) == UINT(-1));

    // The frame has the size of the bar again after a layout, and the title of the dock bar.
    const CSize size = RectOf(frame).Size();
    frame.SetWindowPos(nullptr, 0, 0, 400, 300, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    frame.m_wndDockBar.SetWindowText(L"Another title");
    frame.RecalcLayout();
    CHECK(RectOf(frame).Size() == size);
    frame.GetWindowText(title);
    CHECK(title == L"Another title");

    // The mouse works on the bar.
    for (UINT hit : {UINT(HTCAPTION), UINT(HTLEFT), UINT(HTBOTTOMRIGHT)}) frame.SendMessage(WM_NCLBUTTONDOWN, hit, 0);
    frame.SendMessage(WM_NCLBUTTONDBLCLK, HTCAPTION, 0);
    CHECK((context->calls == std::vector<int>{HTCAPTION, HTLEFT, HTBOTTOMRIGHT, -1}));
    CHECK(frame.SendMessage(WM_MOUSEACTIVATE, reinterpret_cast<WPARAM>(owner.m_hWnd),
        MAKELPARAM(HTRIGHT, WM_LBUTTONDOWN)) == MA_NOACTIVATE);

    // Closing hides the bar.
    frame.SendMessage(WM_CLOSE);
    CHECK(::IsWindow(frame) && !bar.IsVisible() && frame.m_wndDockBar.GetDockedCount() == 1);
    CHECK(frame.m_wndDockBar.GetDockedVisibleCount() == 0);
    owner.ShowControlBar(&bar, TRUE, FALSE);
    CHECK(bar.IsVisible());
    owner.DockControlBar(&bar);
    CHECK(!bar.IsFloating());

    // A bar that can change its shape gets a frame that can change its size.
    CMiniDockFrameWnd* sizable = new CMiniDockFrameWnd;
    CHECK(sizable->Create(&owner, CBRS_ALIGN_LEFT | CBRS_SIZE_DYNAMIC));
    CHECK(!(sizable->GetStyle() & MFS_MOVEFRAME) && !sizable->IsWindowVisible());
    CHECK((sizable->m_wndDockBar.GetStyle() & (CBRS_ALIGN_LEFT | CBRS_ALIGN_TOP)) == CBRS_ALIGN_LEFT);
    sizable->DestroyWindow();   // deletes the object
    owner.DestroyWindow();
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    CWnd owner;
    CHECK(owner.CreateEx(0, AfxRegisterWndClass(0), L"Owner", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400), nullptr, 0));
    TestShade(owner);
    TestParameters(owner);
    TestGuide(owner);
    TestFloatingBar();
    owner.DestroyWindow();

    std::printf("docking windows: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
