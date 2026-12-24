#include <stdio.h>
// CDockablePane: creation, caption, docking, floating, tabs, automatic hiding and the saved state.
// Runs with OpenMFC and with Microsoft's DLL.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <stdio.h>
#include <string>

namespace {
int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #condition); } } while (0)

class Pane : public CDockablePane {
public:
    std::string calls;
    int slides = 0;

    using CDockablePane::CalcCorrectOffset;
    using CDockablePane::CalcRectForSliding;
    using CDockablePane::CheckAutoHideCondition;
    using CDockablePane::CheckStopSlideCondition;
    using CDockablePane::EnableButton;
    using CDockablePane::FindButton;
    using CDockablePane::FindButtonByHit;
    using CDockablePane::IsButtonEnabled;
    using CDockablePane::OffsetRectForSliding;
    using CDockablePane::RemoveCaptionButtons;
    using CDockablePane::m_ahSlideMode;
    using CDockablePane::m_bActive;
    using CDockablePane::m_bEnableAutoHideAll;
    using CDockablePane::m_bHasGripper;
    using CDockablePane::m_bIsResizing;
    using CDockablePane::m_cyGripper;
    using CDockablePane::m_nID;
    using CDockablePane::m_nSlideDelta;
    using CDockablePane::m_nSlideTimer;
    using CDockablePane::m_rectRestored;
    using CDockablePane::m_sizeMin;

    BOOL Make(CWnd& parent, UINT id, LPCWSTR name, DWORD style = CBRS_LEFT | CBRS_FLOAT_MULTI, BOOL caption = TRUE) {
        const BOOL created = Create(name, &parent, CRect(0, 0, 120, 100), caption, id, WS_CHILD | WS_VISIBLE | style);
        EnableDocking(CBRS_ALIGN_ANY);
        return created;
    }
    void OnBeforeChangeParent(CWnd* parent, BOOL delay = FALSE) override {
        calls += "before ";
        CDockablePane::OnBeforeChangeParent(parent, delay);
    }
    void OnAfterChangeParent(CWnd* parent) override {
        calls += "after ";
        CDockablePane::OnAfterChangeParent(parent);
    }
    void UndockPane(BOOL delay = FALSE) override {
        calls += "undock ";
        CDockablePane::UndockPane(delay);
    }
    void OnAfterDock(CBasePane* pane, LPCRECT rect, AFX_DOCK_METHOD method) override {
        calls += "docked ";
        CDockablePane::OnAfterDock(pane, rect, method);
    }
    void OnSlide(BOOL out) override {
        ++slides;
        CDockablePane::OnSlide(out);
    }
    CRect Bounds() const {
        CRect rect;
        GetWindowRect(rect);
        ::MapWindowPoints(nullptr, ::GetParent(m_hWnd), reinterpret_cast<POINT*>(&rect), 2);
        return rect;
    }
    CPoint ScreenOrigin() const {
        CRect rect;
        GetWindowRect(rect);
        return rect.TopLeft();
    }
    // Runs the animation without waiting for its timer.
    void FinishSliding() {
        for (int i = 0; i < 1000 && m_nSlideTimer; ++i) SendMessage(WM_TIMER, m_nSlideTimer);
    }
};

class Frame : public CFrameWndEx {
public:
    BOOL keepPane = FALSE;
    int closeMessages = 0;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == AFX_WM_ON_PRESS_CLOSE_BUTTON) {
            ++closeMessages;
            return keepPane;
        }
        return CFrameWndEx::WindowProc(message, wParam, lParam);
    }
};

class App : public CWinAppEx {
public:
    BOOL InitInstance() override {
        CWinAppEx::InitInstance();
        SetRegistryKey(L"OpenMfcDockablePaneTest");
        InitContextMenuManager();
        InitTooltipManager();
        return TRUE;
    }
} app;

void Pump() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
    }
}

void CheckCreation(Frame& frame) {
    Pane pane;
    CHECK(pane.GetLastPercentInPaneContainer() == 100 && pane.IsAutohideAllEnabled() && !pane.IsAutoHideMode());
    CHECK(!pane.CanAutoHide() && pane.IsDocked() && !pane.IsVisible() && !pane.GetDefaultPaneDivider());
    bool thrown = false;
    try {
        pane.Create(L"No parent", nullptr, CRect(0, 0, 9, 9), TRUE, 1, WS_CHILD);
    } catch (CException* error) {
        error->Delete();
        thrown = true;
    }
    CHECK(thrown && !pane.m_hWnd);

    CHECK(pane.Make(frame, 100, L"Created"));
    CHECK(pane.m_nID == 100 && pane.GetDlgCtrlID() == 100 && pane.m_bHasGripper && pane.GetDockSiteFrameWnd() == &frame);
    CHECK((pane.GetStyle() & (WS_CLIPSIBLINGS | WS_CLIPCHILDREN)) == (WS_CLIPSIBLINGS | WS_CLIPCHILDREN));
    CHECK(pane.GetCurrentAlignment() == CBRS_ALIGN_LEFT && pane.IsVisible());
    CHECK(pane.m_rectRestored == CRect(0, 0, 120, 100) && pane.m_sizeMin == CSize(1, 1));
    CString text;
    pane.GetWindowText(text);
    CHECK(text == L"Created");

    const int height = pane.GetCaptionHeight();
    CHECK(height == afxGlobalData.GetTextHeight() + 5);
    CRect client;
    pane.GetClientRect(client);
    CHECK(client.Height() == 100 - height);
    pane.EnableGripper(FALSE);
    CHECK(!pane.GetCaptionHeight() && pane.m_bHasGripper);
    pane.EnableGripper(TRUE);
    CHECK(pane.GetCaptionHeight() == height);

    // The caption button
    auto* close = pane.FindButtonByHit(AFX_HTCLOSE);
    CHECK(close && !pane.FindButtonByHit(999) && !pane.IsButtonEnabled(999));
    const CPoint origin = pane.ScreenOrigin(), button = origin + close->GetRect().CenterPoint();
    CHECK(pane.FindButton(button) == close && !pane.FindButton(origin - CSize(5, 5)));
    pane.EnableButton(AFX_HTCLOSE, FALSE);
    CHECK(!pane.IsButtonEnabled(AFX_HTCLOSE));
    pane.EnableButton(AFX_HTCLOSE, TRUE);

    const CPoint caption = origin + CSize(10, height / 2), inside = origin + CSize(60, 60);
    CHECK(pane.HitTest(button) == AFX_HTCLOSE && pane.HitTest(button, TRUE) == AFX_HTCLOSE);
    CHECK(pane.HitTest(caption) == HTCLIENT && pane.HitTest(caption, TRUE) == HTCAPTION);
    CHECK(pane.HitTest(origin + CSize(10, 0), TRUE) == HTERROR);
    CHECK(pane.HitTest(inside, TRUE) == HTCLIENT && pane.HitTest(origin - CSize(1, 1), TRUE) == HTNOWHERE);
    CHECK(pane.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(button.x, button.y)) == AFX_HTCLOSE);

    // A tab at the caption, nothing in the middle, a side near the border and outside
    CHECK(pane.GetDockingStatus(caption, 10) == CS_DELAY_DOCK_TO_TAB);
    CHECK(pane.GetDockingStatus(inside, 10) == CS_NOTHING);
    CHECK(pane.GetDockingStatus(origin + CSize(3, 60), 10) == CS_DELAY_DOCK);
    CHECK(pane.GetDockingStatus(origin - CSize(40, 0), 10) == CS_DELAY_DOCK);
    pane.RemoveCaptionButtons();
    CHECK(!pane.FindButtonByHit(AFX_HTCLOSE));
    pane.DestroyWindow();

    Pane plain;
    CHECK(plain.Make(frame, 101, L"Plain", CBRS_RIGHT, FALSE));
    plain.EnableGripper(TRUE);
    CHECK(!plain.m_bHasGripper && !plain.GetCaptionHeight());
    CHECK(plain.HitTest(plain.ScreenOrigin(), TRUE) == HTCLIENT);
}

void CheckState(Pane& pane, Frame& frame) {
    pane.SetLastPercentInPaneContainer(33);
    pane.EnableAutohideAll(FALSE);
    pane.m_rectRestored.SetRect(1, 2, 3, 4);
    pane.m_ahSlideMode = AFX_AHSM_STRETCH;
    Pane copy;
    copy.CopyState(&pane);
    CHECK(copy.GetLastPercentInPaneContainer() == 33 && !copy.m_bEnableAutoHideAll);
    CHECK(copy.m_rectRestored == CRect(1, 2, 3, 4) && copy.GetAHSlideMode() == AFX_AHSM_STRETCH);
    pane.EnableAutohideAll(TRUE);
    pane.m_ahSlideMode = AFX_AHSM_MOVE;

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        pane.Serialize(archive);
    }
    CHECK(file.GetLength() == 44);
    file.SeekToBegin();
    Pane loaded;
    CHECK(loaded.Make(frame, 110, L"Loaded"));
    CArchive archive(&file, CArchive::load);
    loaded.Serialize(archive);
    CHECK(loaded.GetRecentVisibleState());
    CHECK(loaded.m_recentDockInfo.m_recentSliderInfo.m_rectDockedRect == pane.Bounds());
    CHECK(loaded.m_recentDockInfo.m_rectRecentFloatingRect == pane.m_recentDockInfo.m_rectRecentFloatingRect);
}

void CheckDocking(Frame& frame, Pane& pane) {
    CHECK(!pane.CanAutoHide());
    pane.calls.clear();
    CHECK(pane.DockToFrameWindow(CBRS_ALIGN_LEFT) && pane.calls == "before after docked ");
    CHECK(pane.GetDefaultPaneDivider() && pane.GetParent() == &frame && pane.Bounds().TopLeft() == CPoint(0, 0));
    CHECK(pane.CanAutoHide());
    pane.SetControlBarStyle(AFX_CBRS_CLOSE);
    CHECK(!pane.CanAutoHide());
    pane.SetControlBarStyle(AFX_DEFAULT_DOCKING_PANE_STYLE);

    pane.ShowPane(FALSE, FALSE, FALSE);
    CHECK(!pane.IsVisible() && !pane.IsWindowVisible() && pane.GetDefaultPaneDivider());
    pane.ShowPane(TRUE, FALSE, TRUE);
    CHECK(pane.IsVisible() && pane.IsWindowVisible());

    // The frame can keep the pane open.
    frame.closeMessages = 0;
    frame.keepPane = TRUE;
    CHECK(pane.IsWindowVisible());
    const CPoint button = pane.FindButtonByHit(AFX_HTCLOSE)->GetRect().CenterPoint();
    const CPoint screen = pane.ScreenOrigin() + button;
    const LPARAM client = MAKELPARAM(button.x, button.y - pane.GetCaptionHeight());
    for (int i = 0; i < 2; ++i) {
        pane.SendMessage(WM_NCMOUSEMOVE, AFX_HTCLOSE, MAKELPARAM(screen.x, screen.y));
        pane.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, client);
        pane.SendMessage(WM_LBUTTONUP, 0, client);
        CHECK(frame.closeMessages == i + 1 && pane.IsWindowVisible() == (i == 0));
        frame.keepPane = FALSE;
    }
    pane.ShowPane(TRUE, FALSE, TRUE);
}

void CheckFloating(Frame& frame, Pane& pane) {
    pane.calls.clear();
    CHECK(pane.FloatPane(CRect(300, 300, 500, 450)) && pane.calls == "before undock after ");
    auto* mini = pane.GetParentMiniFrame();
    CHECK(mini && pane.IsInFloatingMultiPaneFrameWnd() && !pane.IsDocked() && !pane.GetCaptionHeight());
    CHECK(!pane.GetDefaultPaneDivider() && !pane.CanAutoHide());
    CHECK(pane.HitTest(pane.ScreenOrigin(), TRUE) == HTCLIENT);
    if (!mini) return;
    pane.ShowPane(FALSE, FALSE, FALSE);
    CHECK(!pane.IsVisible() && !mini->IsWindowVisible());
    pane.ShowPane(TRUE, FALSE, TRUE);
    CHECK(pane.IsVisible() && mini->IsWindowVisible());
    mini->SendMessage(WM_CLOSE);
    Pump();
    CHECK(!mini->IsWindowVisible());
    pane.ShowPane(TRUE, FALSE, TRUE);
    CHECK(pane.IsWindowVisible() && mini->IsWindowVisible());
    CHECK(pane.DockToRecentPos());
    CHECK(pane.GetParent() == &frame && pane.GetDefaultPaneDivider() && pane.GetCaptionHeight() > 0);
    CHECK(pane.Bounds().left == 0 && pane.IsWindowVisible());
}

void CheckTabs(Frame& frame, Pane& pane) {
    Pane other; puts("t1");
    CHECK(other.Make(frame, 120, L"Other")); puts("t2");
    CDockablePane* group = nullptr; puts("t3");
    CHECK(other.AttachToTabWnd(&pane, DM_SHOW, TRUE, &group) == &other); puts("t4");
    CHECK(group && group->IsKindOf(RUNTIME_CLASS(CTabbedPane)) && other.IsTabbed() && pane.IsTabbed()); puts("t5");
    if (!group) return; puts("t6");
    CHECK(other.GetParentTabbedPane() == group && pane.GetParentTabbedPane() == group); puts("t7");
    CHECK(group->GetDefaultPaneDivider() && !pane.GetDefaultPaneDivider() && !other.GetDefaultPaneDivider()); puts("t8");
    CHECK(group->GetCaptionHeight() > 0 && !other.GetCaptionHeight() && !pane.GetCaptionHeight()); puts("t9");
    CHECK(other.IsVisible() && pane.IsVisible() && other.IsWindowVisible() && !pane.IsWindowVisible()); puts("t10");
    auto* tabs = static_cast<CTabbedPane*>(group)->GetUnderlyingWindow(); puts("t11");
    CString label; puts("t12");
    other.SetWindowText(L"Renamed"); puts("t13");
    CHECK(tabs->GetTabLabel(tabs->GetTabFromHwnd(other), label) && label == L"Renamed"); puts("t14");
    CHECK(!pane.ReplacePane(&other, DM_SHOW)); puts("t15");

    CHECK(other.FloatPane(CRect(300, 300, 500, 450)) && other.m_hWnd && !other.IsTabbed()); puts("t16");
    other.DestroyWindow(); puts("t17");
    CHECK(pane.DockToFrameWindow(CBRS_ALIGN_LEFT) && !pane.IsTabbed() && pane.GetCaptionHeight() > 0); puts("t18");
    Pump(); puts("t19");
}

void CheckAutoHide(Frame& frame, Pane& pane) {
    CRect rect(10, 20, 110, 220), divider(110, 20, 114, 220);
    pane.m_nSlideDelta = 16;
    pane.CalcRectForSliding(rect, divider, FALSE);
    pane.OffsetRectForSliding(rect, FALSE, FALSE);
    CHECK(rect == CRect(10, 20, 110, 220) && divider == CRect(110, 20, 114, 220));   // only for hidden panes
    pane.Slide(TRUE);
    CHECK(!pane.m_nSlideTimer);

    pane.SetAutoHideMode(TRUE, CBRS_ALIGN_LEFT);
    CHECK(pane.IsAutoHideMode() && !pane.IsVisible() && pane.CanAutoHide() && pane.GetCaptionHeight() > 0);
    CHECK(pane.GetDefaultPaneDivider() && pane.m_nSlideTimer);
    pane.FinishSliding();
    CHECK(!pane.IsWindowVisible() && pane.CheckStopSlideCondition(FALSE) && !pane.CheckStopSlideCondition(TRUE));

    const int width = pane.Bounds().Width();
    pane.slides = 0;
    pane.Slide(TRUE);
    CHECK(pane.IsWindowVisible() && pane.m_nSlideTimer && pane.m_nSlideDelta == __max(width / CDockablePane::m_nSlideSteps, 1));
    const int edge = pane.Bounds().right;   // of the dock site with the button
    CHECK(edge > 0);
    pane.FinishSliding();
    CHECK(pane.slides >= CDockablePane::m_nSlideSteps && pane.Bounds().left == edge && pane.Bounds().Width() == width);
    CHECK(pane.CheckStopSlideCondition(TRUE) && !pane.CheckStopSlideCondition(FALSE));
    CHECK(pane.CalcCorrectOffset(CRect(edge + 30, 0, edge + 90, 9), FALSE) == CPoint(-30, 0));
    CHECK(pane.CalcCorrectOffset(CRect(0, 0, 9, 9), FALSE) == CPoint(0, 0));

    pane.m_nSlideDelta = 16;
    pane.m_rectRestored.SetRect(0, 0, 100, 90);
    pane.CalcRectForSliding(rect, divider, FALSE);
    CHECK(rect == CRect(10, 20, 94, 220) && divider == CRect(94, 20, 98, 220));
    pane.CalcRectForSliding(rect, divider, TRUE);
    pane.CalcRectForSliding(rect, divider, TRUE);
    CHECK(rect == CRect(10, 20, 110, 220) && divider == CRect(110, 20, 114, 220));
    pane.OffsetRectForSliding(rect, FALSE, FALSE);
    CHECK(rect == CRect(-6, 20, 94, 220));
    pane.OffsetRectForSliding(rect, FALSE, TRUE);
    CHECK(rect == CRect(10, 20, 110, 220));

    // A pane that is used stays.
    pane.SetResizeMode(TRUE);
    CHECK(pane.m_bIsResizing && !pane.CheckAutoHideCondition());
    pane.SetResizeMode(FALSE);
    pane.m_bActive = TRUE;
    CHECK(!pane.CheckAutoHideCondition());
    pane.m_bActive = FALSE;

    pane.Slide(TRUE, FALSE);   // without the timer it can only disappear
    CHECK(!pane.IsWindowVisible());
    pane.SetAutoHideMode(FALSE, CBRS_ALIGN_LEFT);
    CHECK(!pane.IsAutoHideMode() && pane.IsVisible() && pane.IsWindowVisible() && pane.GetParent() == &frame);
}
}

int main() { printf("BASE %p\n",GetModuleHandleA("openmfc.dll")); setvbuf(stdout,0,_IONBF,0);
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    app.InitInstance();
    Frame& frame = *new Frame;   // deletes itself
    CHECK(frame.Create(nullptr, L"Dockable pane test", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620)));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.EnableAutoHidePanes(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    puts("CheckCreation"); CheckCreation(frame);
    {
        Pane pane;
        CHECK(pane.Make(frame, 200, L"Pane"));
        puts("CheckDocking"); CheckDocking(frame, pane);
        puts("CheckState"); CheckState(pane, frame);
        puts("CheckFloating"); CheckFloating(frame, pane);
        puts("CheckAutoHide"); CheckAutoHide(frame, pane);
        puts("CheckTabs"); CheckTabs(frame, pane);

        // The frame forgets a pane that is destroyed.
        Pane next;
        CHECK(next.Make(frame, 201, L"Next", CBRS_TOP));
        const HWND divider = pane.GetDefaultPaneDivider() ? pane.GetDefaultPaneDivider()->m_hWnd : nullptr;
        pane.DestroyWindow();
        CHECK(!pane.GetDefaultPaneDivider());
        frame.DockPane(&next);
        frame.RecalcLayout();
        CHECK(next.GetDefaultPaneDivider() && !::IsWindowVisible(divider));
        next.RemoveFromDefaultPaneDivider();
        CHECK(!next.GetDefaultPaneDivider());
        next.DestroyWindow();
    }
    Pump();
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMfcDockablePaneTest");
    if (failures) printf("%d checks failed\n", failures);
    else puts("Dockable pane tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
