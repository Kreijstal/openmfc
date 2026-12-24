// CPaneFrameWnd: the floating mini frame of one pane. Passes with Microsoft's DLL and with OpenMFC's.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>

static int g_failed = 0, g_checks = 0;
#define CHECK(x) do { ++g_checks; if (!(x)) { ++g_failed; std::printf("FAILED line %d: %s\n", __LINE__, #x); } } while (0)

class TestApp : public CWinAppEx {
public:
    BOOL InitInstance() override { return TRUE; }
    using CWinApp::SetRegistryKey;
} theApp;

class MainFrame : public CFrameWndEx {
public:
    BOOL closeAllowed = TRUE;
    int closeRequests = 0;
    BOOL OnCloseMiniFrame(CPaneFrameWnd*) override { ++closeRequests; return closeAllowed; }
    CDockingManager& Manager() { return m_dockManager; }
};
static MainFrame* g_main;

class Pane : public CDockablePane {
public:
    int removedFromFrame = 0;
    void OnRemoveFromMiniFrame(CPaneFrameWnd* frame) override {
        ++removedFromFrame;
        CDockablePane::OnRemoveFromMiniFrame(frame);
    }
};

static int g_alive = 0;

class Frame : public CPaneFrameWnd {
    DECLARE_SERIAL(Frame)
public:
    Frame() { ++g_alive; }
    ~Frame() override { --g_alive; }

    int removeCalls = 0;
    void RemovePane(CBasePane* pane, BOOL destroy = FALSE, BOOL noDelayedDestroy = FALSE) override {
        ++removeCalls;
        CPaneFrameWnd::RemovePane(pane, destroy, noDelayedDestroy);
    }
    using CPaneFrameWnd::m_bDelayShow;
    using CPaneFrameWnd::m_bHostsToolbar;
    using CPaneFrameWnd::m_bPinned;
    using CPaneFrameWnd::m_bRolledUp;
    using CPaneFrameWnd::m_dwCaptionButtons;
    using CPaneFrameWnd::m_hEmbeddedBar;
    using CPaneFrameWnd::m_lstCaptionButtons;
    using CPaneFrameWnd::m_nRollTimerID;
    using CPaneFrameWnd::m_ptHot;
    using CPaneFrameWnd::m_rectRecentFloatingRect;
    using CPaneFrameWnd::m_mapFloatingBars;
    using CPaneFrameWnd::AddButton;
    using CPaneFrameWnd::FindButton;
    using CPaneFrameWnd::OnCheckRollState;
    using CPaneFrameWnd::RemoveAllCaptionButtons;
    using CPaneFrameWnd::RemoveButton;
    using CPaneFrameWnd::ReplaceButton;
    using CPaneFrameWnd::ShowButton;
    using CPaneFrameWnd::CalcBorderSize;
    using CPaneFrameWnd::m_pParentWndForSerialize;
};
IMPLEMENT_SERIAL(Frame, CPaneFrameWnd, VERSIONABLE_SCHEMA | 1)

static void Pump(DWORD time = 0) {
    const DWORD start = ::GetTickCount();
    do {
        MSG message;
        while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
            ::TranslateMessage(&message);
            ::DispatchMessage(&message);
        }
        if (time) ::Sleep(5);
    } while (::GetTickCount() - start < time);
}

static Pane* NewPane(UINT id, LPCTSTR title = L"Pane", DWORD controlStyle = AFX_CBRS_FLOAT | AFX_CBRS_CLOSE | AFX_CBRS_RESIZE) {
    Pane* pane = new Pane;
    CHECK(pane->Create(title, g_main, CRect(0, 0, 150, 120), TRUE, id,
                       WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT,
                       AFX_CBRS_REGULAR_TABS, controlStyle));
    pane->EnableDocking(CBRS_ALIGN_ANY);
    return pane;
}

static Frame* NewFrame(CBasePane* pane = nullptr) {
    Frame* frame = new Frame;
    CHECK(frame->Create(L"Frame", WS_POPUP, CRect(100, 110, 300, 260), g_main));
    if (pane) {
        pane->SetParent(frame);
        frame->AddPane(pane);
        frame->OnPaneRecalcLayout();
    }
    return frame;
}

static CRect WindowRect(CWnd* window) { CRect rect; window->GetWindowRect(rect); return rect; }
static CRect ClientOnScreen(CWnd* window) {
    CRect rect;
    window->GetClientRect(rect);
    window->ClientToScreen(rect);
    return rect;
}

static void TestInitialState() {
    Frame* frame = new Frame;
    CHECK(frame->m_bHostsToolbar);
    CHECK(!frame->m_bPinned && !frame->m_bRolledUp && !frame->m_bDelayShow);
    CHECK(frame->m_rectRecentFloatingRect == CRect(0, 0, 100, 100));
    CHECK(frame->m_ptHot == CPoint(-1, -1));
    CHECK(frame->GetPaneCount() == 0 && frame->GetPane() == nullptr);
    delete frame;

    // Without a parent the call throws.
    frame = new Frame;
    bool thrown = false;
    try { frame->Create(L"Frame", WS_POPUP, CRect(0, 0, 100, 100), nullptr); }
    catch (CInvalidArgException* error) { thrown = true; error->Delete(); }
    CHECK(thrown);
    if (frame->m_hWnd) frame->DestroyWindow();
}

static void TestPane() {
    Pane* pane = NewPane(101, L"First");
    Frame* frame = NewFrame();
    const HWND window = frame->m_hWnd;
    CHECK(Frame::m_mapFloatingBars.GetCount() == 0);

    bool thrown = false;
    try { frame->AddPane(nullptr); } catch (CException* error) { thrown = true; error->Delete(); }
    CHECK(thrown);

    pane->SetParent(frame);
    frame->AddPane(pane);
    CHECK(frame->m_hEmbeddedBar == pane->m_hWnd);
    CHECK(frame->GetPane() == pane && frame->GetPaneCount() == 1);
    CHECK(!frame->m_bHostsToolbar);
    CHECK(frame->GetCaptionText() == L"First");
    CString title;
    frame->GetWindowText(title);
    CHECK(title == L"First");

    // The caption belongs to the non-client area; the border depends on the pane.
    frame->SetWindowPos(nullptr, 0, 0, 0, 0,
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    frame->OnPaneRecalcLayout();
    CRect border;
    frame->CalcBorderSize(border);
    CHECK(border == CRect(4, 4, 4, 4));
    const CRect outside = WindowRect(frame), inside = ClientOnScreen(frame);
    CHECK(frame->GetCaptionHeight() > 0);
    CHECK(inside.top == outside.top + border.top + frame->GetCaptionHeight());
    CHECK(inside.left == outside.left + 4 && inside.right == outside.right - 4);
    CHECK(inside.bottom == outside.bottom - 4);
    CHECK(WindowRect(pane) == inside);

    // The pane hears that it leaves.
    frame->RemovePane(pane, FALSE);
    CHECK(frame->removeCalls == 1);
    CHECK(pane->removedFromFrame == 1);
    CHECK(frame->GetPaneCount() == 0 && frame->m_hEmbeddedBar == nullptr);
    pane->SetParent(g_main);

    // The empty frame goes away later and deletes its object.
    CHECK(::IsWindow(window));
    const int alive = g_alive;
    Pump(30);
    CHECK(!::IsWindow(window));
    CHECK(g_alive == alive - 1);
    pane->DestroyWindow();
    delete pane;
}

static void TestDestroy() {
    const int alive = g_alive;
    Frame* frame = NewFrame();
    CHECK(g_alive == alive + 1);
    frame->DestroyWindow();
    CHECK(g_alive == alive);
}

static void TestCaptionButtons() {
    Frame* frame = NewFrame();
    frame->SetCaptionButtons(AFX_CAPTION_BTN_CLOSE | AFX_CAPTION_BTN_PIN);
    CHECK(frame->m_dwCaptionButtons == (AFX_CAPTION_BTN_CLOSE | AFX_CAPTION_BTN_PIN));
    frame->RemoveAllCaptionButtons();
    CHECK(frame->m_lstCaptionButtons.IsEmpty());

    frame->AddButton(AFX_HTCLOSE);
    frame->AddButton(AFX_HTMAXBUTTON);
    CHECK(frame->m_lstCaptionButtons.GetCount() == 2);
    CHECK(((CMFCCaptionButton*)frame->m_lstCaptionButtons.GetHead())->GetHit() == AFX_HTMAXBUTTON);
    CMFCCaptionButton* close = frame->FindButton(AFX_HTCLOSE);
    CHECK(close != nullptr && frame->FindButton(777u) == nullptr);

    // TRUE hides the button.
    frame->ShowButton(AFX_HTCLOSE, TRUE);
    CHECK(close && close->m_bHidden);
    frame->ShowButton(AFX_HTCLOSE, FALSE);
    CHECK(close && !close->m_bHidden);

    frame->ReplaceButton(AFX_HTMAXBUTTON, AFX_HTMENU);
    CHECK(frame->FindButton(AFX_HTMAXBUTTON) == nullptr && frame->FindButton(AFX_HTMENU) != nullptr);
    frame->RemoveButton(AFX_HTMENU);
    CHECK(frame->m_lstCaptionButtons.GetCount() == 1);
    frame->DestroyWindow();
}

static void TestHitTest() {
    Pane* pane = NewPane(102);
    Frame* frame = NewFrame(pane);
    const CRect rect = WindowRect(frame);
    const int middleY = (rect.top + rect.bottom) / 2, middleX = (rect.left + rect.right) / 2;
    CHECK(frame->HitTest(CPoint(rect.left + 1, middleY), TRUE) == HTLEFT);
    CHECK(frame->HitTest(CPoint(rect.right - 2, middleY), TRUE) == HTRIGHT);
    CHECK(frame->HitTest(CPoint(middleX, rect.top + 1), TRUE) == HTTOP);
    CHECK(frame->HitTest(CPoint(middleX, rect.bottom - 2), TRUE) == HTBOTTOM);
    CHECK(frame->HitTest(CPoint(middleX, middleY), TRUE) == HTCLIENT);
    CHECK(frame->HitTest(CPoint(rect.left + 40, rect.top + 4 + frame->GetCaptionHeight() / 2), TRUE) == HTCAPTION);
    CHECK(frame->HitTest(CPoint(rect.left + 40, rect.top + 4 + frame->GetCaptionHeight() / 2), FALSE) == HTCLIENT);
    CHECK(CPaneFrameWnd::FrameFromPoint(CPoint(-3000, -3000), 5) == nullptr);
    frame->DestroyWindow();
}

static void TestDelayShow() {
    Pane* pane = NewPane(103);
    Frame* frame = NewFrame(pane);
    g_main->Manager().AddMiniFrame(frame);
    frame->ShowWindow(SW_HIDE);
    frame->SetDelayShow(TRUE);
    CHECK(frame->IsDelayShow() && frame->m_bDelayShow);
    g_main->Manager().ShowDelayShowMiniFrames(TRUE);
    CHECK(frame->IsWindowVisible());
    CHECK(!frame->m_bDelayShow);
    frame->DestroyWindow();
}

static void TestRollUp() {
    const DWORD plain = AFX_CBRS_FLOAT | AFX_CBRS_CLOSE | AFX_CBRS_RESIZE;
    Pane* pane = NewPane(104, L"Roll", plain);
    Frame* frame = NewFrame(pane);
    frame->OnSetRollUpTimer();
    CHECK(frame->m_nRollTimerID == 0);

    // The pin button comes and goes with the timer.
    pane->SetControlBarStyle(plain | AFX_CBRS_AUTO_ROLLUP);
    frame->OnSetRollUpTimer();
    CHECK(frame->m_nRollTimerID != 0);
    CHECK((frame->m_dwCaptionButtons & AFX_CAPTION_BTN_PIN) != 0);
    // A pane that rolls up keeps the timer.
    frame->OnKillRollUpTimer();
    CHECK(frame->m_nRollTimerID != 0);
    pane->SetControlBarStyle(plain);
    frame->OnKillRollUpTimer();
    CHECK(frame->m_nRollTimerID == 0);
    CHECK((frame->m_dwCaptionButtons & AFX_CAPTION_BTN_PIN) == 0);

    // A frame wants to roll up while the mouse is outside, unless it is pinned.
    const CRect before = WindowRect(frame);
    CPoint cursor;
    ::GetCursorPos(&cursor);
    frame->SetWindowPos(nullptr, cursor.x < 500 ? 600 : 20, 110, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    CHECK(frame->IsRollUp());
    frame->Pin(TRUE);
    CHECK(frame->m_bPinned);
    CHECK(!frame->IsRollUp());
    frame->Pin(FALSE);
    frame->OnCheckRollState();
    CHECK(frame->m_bRolledUp);
    CHECK(WindowRect(frame).Height() < before.Height() && WindowRect(frame).Width() == before.Width());
    frame->OnCheckRollState();
    CHECK(frame->m_bRolledUp);
    frame->DestroyWindow();
}

static void TestClose() {
    Pane* pane = NewPane(105);
    Frame* frame = NewFrame(pane);
    const HWND window = frame->m_hWnd;
    frame->ShowWindow(SW_SHOWNOACTIVATE);
    g_main->closeAllowed = FALSE;
    g_main->closeRequests = 0;
    frame->SendMessage(WM_CLOSE);
    CHECK(g_main->closeRequests == 1);
    CHECK(::IsWindow(window) && ::IsWindowVisible(window));
    g_main->closeAllowed = TRUE;
    frame->SendMessage(WM_CLOSE);
    CHECK(g_main->closeRequests == 2);
    CHECK(!::IsWindow(window) || !::IsWindowVisible(window));
    if (::IsWindow(window)) frame->DestroyWindow();
}

static void TestSerialize() {
    Pane* pane = NewPane(106);
    Frame* frame = NewFrame(pane);
    frame->Pin(TRUE);
    const CRect rect = WindowRect(frame);
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        frame->Serialize(archive);
    }
    CHECK(file.GetLength() == 36);
    file.SeekToBegin();
    Frame* copy = new Frame;
    copy->m_pParentWndForSerialize = g_main;
    {
        CArchive archive(&file, CArchive::load);
        copy->Serialize(archive);
    }
    CHECK(copy->m_hWnd != nullptr);
    if (copy->m_hWnd) {
        CHECK(WindowRect(copy) == rect);
        CHECK(copy->m_bPinned);
        CHECK(copy->GetPaneCount() == 0);
        copy->DestroyWindow();
    }
    frame->DestroyWindow();
}

static void TestFloatPane() {
    Pane* pane = NewPane(107);
    g_main->DockPane(pane);
    g_main->RecalcLayout();
    CHECK(pane->GetParentMiniFrame() == nullptr);
    pane->FloatPane(CRect(120, 130, 320, 280));
    CPaneFrameWnd* frame = pane->GetParentMiniFrame();
    CHECK(frame != nullptr);
    if (frame) {
        CHECK(WindowRect(frame) == CRect(120, 130, 320, 280));
        CHECK(frame->IsWindowVisible());
        CHECK(WindowRect(pane).top >= WindowRect(frame).top + frame->GetCaptionHeight());
        // Only the edge of the pane counts.
        const CRect area = WindowRect(pane);
        CHECK(CPaneFrameWnd::FrameFromPoint(CPoint(area.left + 60, area.top + 2), 5) == frame);
        CHECK(CPaneFrameWnd::FrameFromPoint(area.CenterPoint(), 5) == nullptr);
        CHECK(CPaneFrameWnd::FrameFromPoint(area.CenterPoint(), 0) == frame);
    }
    pane->ShowPane(FALSE, FALSE, FALSE);
    if (frame) CHECK(!frame->IsWindowVisible());
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0);
    AfxOleInit();
    theApp.SetRegistryKey(L"OpenMFC tests");
    g_main = new MainFrame;
    g_main->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(300, 200, 900, 700));
    theApp.m_pMainWnd = g_main;
    g_main->EnableDocking(CBRS_ALIGN_ANY);

    TestInitialState();
    TestPane();
    TestDestroy();
    TestCaptionButtons();
    TestHitTest();
    TestDelayShow();
    TestRollUp();
    TestClose();
    TestSerialize();
    TestFloatPane();

    std::printf("pane frame: %d checks, %d failed\n", g_checks, g_failed);
    ::TerminateProcess(::GetCurrentProcess(), g_failed ? 1 : 0);
    return 0;
}
