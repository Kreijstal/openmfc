// CPaneDivider: life of the object, layout, hiding, moving, dragging, painting
// and storing. Passes with Microsoft's DLL and with OpenMFC.
#include <afxwin.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <initializer_list>

namespace {
int failures = 0;

void Check(bool passed, const char* text, int line) {
    if (passed) return;
    ++failures;
    printf("line %d: %s\n", line, text);
}
#define CHECK(condition) Check(!!(condition), #condition, __LINE__)

class Application : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {
protected:
    void PostNcDestroy() override {}
};

CRect InParent(const CWnd& window) {
    CRect rect;
    window.GetWindowRect(rect);
    ::MapWindowPoints(nullptr, ::GetParent(window.m_hWnd), reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

bool Shown(const CWnd& window) { return (window.GetStyle() & WS_VISIBLE) != 0; }

class Pane : public CDockablePane {
public:
    Pane(Frame& frame, UINT id, int width, int height) {
        CHECK(Create(L"Pane", &frame, CRect(0, 0, width, height), TRUE, id,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
        EnableDocking(CBRS_ALIGN_ANY);
    }
    void GetMinSize(CSize& size) const override { size = CSize(20, 20); }
};

}

class Manager : public CPaneContainerManager {
    DECLARE_DYNCREATE(Manager)
public:
    static int created, destroyed, removedDividers, resizeOn, resizeOff;
    Manager() { ++created; }
    ~Manager() override { ++destroyed; }
    void RemovePaneDivider(CPaneDivider* divider) override {
        ++removedDividers;
        CPaneContainerManager::RemovePaneDivider(divider);
    }
    void SetResizeMode(BOOL on) override {
        ++(on ? resizeOn : resizeOff);
        CPaneContainerManager::SetResizeMode(on);
    }
};
int Manager::created, Manager::destroyed, Manager::removedDividers, Manager::resizeOn, Manager::resizeOff;
IMPLEMENT_DYNCREATE(Manager, CPaneContainerManager)

class Divider : public CPaneDivider {
    DECLARE_DYNCREATE(Divider)
public:
    static int destroyed;
    int moves = 0;
    CPoint moved;
    CRect placed;

    Divider() = default;
    Divider(BOOL atEdge, CWnd* parent) : CPaneDivider(atEdge, parent) {}
    ~Divider() override { ++destroyed; }

    void Move(CPoint& offset, BOOL adjustLayout) override {
        ++moves;
        moved = offset;
        CPaneDivider::Move(offset, adjustLayout);
    }
    HDWP SetWindowPos(const CWnd* after, int x, int y, int cx, int cy, UINT flags, HDWP positions) override {
        placed = CRect(CPoint(x, y), CSize(cx, cy));
        return CPaneDivider::SetWindowPos(after, x, y, cx, cy, flags, positions);
    }

    // The window messages of a drag with the left button.
    void Mouse(UINT message, int x, int y) {
        CPoint screen(x, y);
        ClientToScreen(&screen);
        ::SetCursorPos(screen.x, screen.y);
        SendMessage(message, message == WM_LBUTTONUP ? 0 : MK_LBUTTON, MAKELPARAM(x, y));
    }

    using CPaneDivider::m_bCaptured;
    using CPaneDivider::m_nID;
    using CPaneDivider::m_nMaxOffset;
    using CPaneDivider::m_nMinOffset;
    using CPaneDivider::m_nStep;
    using CPaneDivider::m_nWidth;
    using CPaneDivider::m_pContainerManager;
    using CPaneDivider::m_pWndTrack;
    using CPaneDivider::m_rectDragBounds;
    using CPaneDivider::m_rectLastDragRect;
    using CPaneDivider::StopTracking;
};
int Divider::destroyed;
IMPLEMENT_DYNCREATE(Divider, CPaneDivider)

class Visuals : public CMFCVisualManager {
    DECLARE_DYNCREATE(Visuals)
public:
    static int calls;
    static CRect rect;
    static BOOL autoHide;
    void OnDrawPaneDivider(CDC* dc, CPaneDivider* divider, CRect bounds, BOOL autoHideMode) override {
        ++calls;
        rect = bounds;
        autoHide = autoHideMode;
        CHECK(dc && dc->GetDeviceCaps(BITSPIXEL) > 0);
        CMFCVisualManager::OnDrawPaneDivider(dc, divider, bounds, autoHideMode);
    }
};
int Visuals::calls;
CRect Visuals::rect;
BOOL Visuals::autoHide;
IMPLEMENT_DYNCREATE(Visuals, CMFCVisualManager)

namespace {
Divider* MakeEdge(Frame& frame, DWORD style = CPaneDivider::SS_VERT, CRect rect = CRect(200, 0, 204, 300),
                  DWORD side = CBRS_ALIGN_LEFT) {
    auto* divider = new Divider(TRUE, &frame);
    CHECK(divider->Create(style | WS_VISIBLE, rect, &frame, 50));
    divider->SetPaneAlignment(side);
    return divider;
}

Divider* InnerOf(Divider& edge) {
    CObList dividers;
    edge.GetPaneDividers(dividers);
    CHECK(dividers.GetCount() == 1);
    return dividers.IsEmpty() ? nullptr : static_cast<Divider*>(dividers.GetHead());
}

void CheckLife(Frame& frame) {
    auto* divider = new Divider;
    CHECK(!divider->IsDefault() && !divider->IsAutoHideMode() && !divider->IsHorizontal());
    CHECK(divider->GetWidth() == 0 && divider->m_nID == UINT(-1) && divider->m_nStep == -1);
    divider->Init(TRUE, &frame);
    CHECK(divider->IsDefault() && !divider->m_pContainerManager);
    CHECK(divider->Create(CPaneDivider::SS_HORZ, CRect(10, 20, 60, 27), &frame, 77));
    CHECK(divider->IsHorizontal() && divider->GetWidth() == 7 && divider->GetDlgCtrlID() == 77);
    CHECK((divider->GetStyle() & (WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_VISIBLE)) ==
          (WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN));
    CHECK(Manager::created == 1 && divider->m_pContainerManager &&
          divider->m_pContainerManager->IsKindOf(RUNTIME_CLASS(Manager)));
    CHECK(divider->GetDockSiteFrameWnd() == &frame);
    CHECK(!divider->GetFirstPane() && !divider->CheckVisibility() && divider->GetRootContainerRect().IsRectNull());
    divider->ShowWindow(SW_SHOW);
    CHECK(Shown(*divider));
    // The object goes with its window and takes the manager along.
    divider->DestroyWindow();
    CHECK(Divider::destroyed == 1 && Manager::removedDividers == 1 && Manager::destroyed == 1);

    // Only the divider at an edge has its own manager.
    divider = new Divider(FALSE, &frame);
    CHECK(divider->Create(CPaneDivider::SS_VERT, CRect(1, 2, 6, 90), &frame, 78));
    CHECK(!divider->m_pContainerManager && divider->GetWidth() == 5 && divider->CalcFixedLayout(TRUE, TRUE) == CSize(5, 88));
    CHECK(!divider->CheckVisibility() && !divider->DoesContainFloatingPane() && divider->DoesAllowDynInsertBefore());
    divider->DestroyWindow();
    CHECK(Divider::destroyed == 2 && Manager::created == 1);
}

void CheckLayout(Frame& frame) {
    auto* first = new Pane(frame, 101, 200, 300);
    auto* below = new Pane(frame, 102, 150, 120);
    auto* stranger = new Pane(frame, 103, 50, 50);
    auto* edge = MakeEdge(frame);
    edge->AddPane(first);
    CHECK(edge->InsertPane(below, first, CBRS_ALIGN_BOTTOM));
    CHECK(!edge->InsertPane(stranger, stranger, CBRS_ALIGN_BOTTOM) && !edge->InsertPane(stranger, first, 0));
    auto* inner = InnerOf(*edge);
    CHECK(inner->IsHorizontal() && !inner->IsDefault() && inner->GetWidth() == CPaneDivider::GetDefaultWidth());
    CHECK(InParent(*first) == CRect(0, 0, 200, 176) && InParent(*below) == CRect(0, 180, 200, 300));
    CHECK(InParent(*inner) == CRect(0, 176, 200, 180));
    CHECK(edge->GetFirstPane() == first && edge->CheckVisibility() && edge->DoesContainFloatingPane());
    BOOL left = 5;
    CHECK(edge->FindPaneContainer(first, left) && left && edge->FindPaneContainer(below, left) && !left);
    CHECK(!edge->FindPaneContainer(stranger, left));
    CObList panes;
    edge->GetPanes(panes);
    CHECK(panes.GetCount() == 2);
    CHECK(edge->CalcFixedLayout(FALSE, FALSE) == CSize(204, 600));
    CHECK(!edge->AddRecentPane(stranger));

    // Hiding a pane gives its space to the neighbour.
    below->CWnd::ShowWindow(SW_HIDE);
    edge->OnShowPane(below, FALSE);
    CHECK(InParent(*first) == CRect(0, 0, 200, 300) && !Shown(*inner) && Shown(*edge));
    first->CWnd::ShowWindow(SW_HIDE);
    edge->OnShowPane(first, FALSE);
    CHECK(!Shown(*edge) && !edge->CheckVisibility());
    first->CWnd::ShowWindow(SW_SHOWNA);
    below->CWnd::ShowWindow(SW_SHOWNA);
    edge->OnShowPane(below, TRUE);
    CHECK(Shown(*edge) && Shown(*inner));

    // An auto-hide divider does not follow its pane.
    edge->SetAutoHideMode(TRUE);
    CHECK(!edge->CheckVisibility());
    first->CWnd::ShowWindow(SW_HIDE);
    below->CWnd::ShowWindow(SW_HIDE);
    edge->OnShowPane(first, FALSE);
    CHECK(Shown(*edge));
    first->CWnd::ShowWindow(SW_SHOWNA);
    below->CWnd::ShowWindow(SW_SHOWNA);
    edge->SetAutoHideMode(FALSE);

    CHECK(edge->ReplacePane(below, stranger));
    CHECK(stranger->GetDefaultPaneDivider() == edge);
    CHECK(edge->FindPaneContainer(stranger, left) && !edge->FindPaneContainer(below, left));

    edge->RemovePane(stranger);
    CHECK(!edge->FindPaneContainer(stranger, left) && !Shown(*inner) && edge->GetFirstPane() == first);
    const HWND window = inner->m_hWnd;
    edge->DestroyWindow();
    CHECK(!::IsWindow(window));
    for (auto* pane : {first, below, stranger}) {
        pane->SetDefaultPaneDivider(nullptr);
        pane->DestroyWindow();
        delete pane;
    }
}

void CheckReposition(Frame& frame) {
    auto* pane = new Pane(frame, 111, 200, 300);
    const struct {
        DWORD side;
        CRect pane, divider;
    } cases[] = {
        {CBRS_ALIGN_LEFT, CRect(100, 50, 296, 250), CRect(296, 50, 300, 250)},
        {CBRS_ALIGN_RIGHT, CRect(104, 50, 300, 250), CRect(100, 50, 104, 250)},
        {CBRS_ALIGN_TOP, CRect(100, 50, 300, 246), CRect(100, 246, 300, 250)},
        {CBRS_ALIGN_BOTTOM, CRect(100, 54, 300, 250), CRect(100, 50, 300, 54)},
    };
    auto* edge = MakeEdge(frame);
    edge->AddPane(pane);
    for (const auto& item : cases) {
        for (const bool deferred : {false, true}) {
            CRect rect(100, 50, 300, 250);
            frame.ClientToScreen(rect);
            edge->SetPaneAlignment(item.side);
            HDWP positions = deferred ? ::BeginDeferWindowPos(4) : nullptr;
            edge->RepositionPanes(rect, positions);
            CHECK((positions != nullptr) == deferred);
            if (positions) ::EndDeferWindowPos(positions);
            CHECK(rect == CRect(100, 50, 300, 250));
            CHECK(InParent(*pane) == item.pane && InParent(*edge) == item.divider);
        }
    }
    edge->DestroyWindow();
    pane->SetDefaultPaneDivider(nullptr);
    pane->DestroyWindow();
    delete pane;
}

void CheckDrag(Frame& frame) {
    auto* pane = new Pane(frame, 121, 200, 300);
    auto* next = new Pane(frame, 122, 80, 80);
    CHECK(pane->DockToFrameWindow(CBRS_ALIGN_LEFT) && next->DockToWindow(pane, CBRS_ALIGN_BOTTOM));
    frame.RecalcLayout();
    auto* edge = static_cast<Divider*>(pane->GetDefaultPaneDivider());
    CHECK(edge && edge->IsKindOf(RUNTIME_CLASS(Divider)) && next->GetDefaultPaneDivider() == edge);
    auto* inner = InnerOf(*edge);

    // The bar keeps its middle at the mouse and stays in the bounds.
    const CRect start = InParent(*edge);
    CHECK(start.left == InParent(*pane).right && start.Width() == CPaneDivider::GetDefaultWidth());
    Manager::resizeOn = Manager::resizeOff = 0;
    edge->Mouse(WM_LBUTTONDOWN, 1, 3);
    CHECK(edge->m_bCaptured && ::GetCapture() == edge->m_hWnd && edge->m_pWndTrack && Manager::resizeOn == 1);
    CRect screen;
    edge->GetWindowRect(screen);
    CHECK(edge->m_rectLastDragRect == screen);
    CHECK(edge->m_rectDragBounds == CRect(screen.left + edge->m_nMinOffset, screen.top, screen.right + edge->m_nMaxOffset, screen.bottom));
    CHECK(edge->m_nMinOffset < 0 && edge->m_nMaxOffset > 100);
    edge->Mouse(WM_MOUSEMOVE, 32, 3);
    CHECK(edge->m_rectLastDragRect.left == screen.left + 30 && edge->m_rectLastDragRect.top == screen.top);
    edge->Mouse(WM_MOUSEMOVE, -start.left - 5, 3);
    CHECK(edge->m_rectLastDragRect.left == edge->m_rectDragBounds.left && edge->m_rectLastDragRect.Width() == screen.Width());
    CHECK(edge->moves == 0 && InParent(*edge) == start);

    // Cancelled: nothing moves.
    edge->SendMessage(WM_CANCELMODE);
    CHECK(!edge->m_bCaptured && ::GetCapture() != edge->m_hWnd && !edge->m_pWndTrack && Manager::resizeOff == 1);
    CHECK(edge->moves == 0 && edge->m_rectLastDragRect.IsRectNull() && InParent(*edge) == start);

    // Panes and divider move together.
    edge->Mouse(WM_LBUTTONDOWN, 2, 3);
    edge->Mouse(WM_MOUSEMOVE, 42, 9);
    edge->Mouse(WM_LBUTTONUP, 42, 9);
    CHECK(edge->moves == 1 && edge->moved == CPoint(40, 0) && !edge->m_bCaptured && !edge->m_pWndTrack);
    CHECK(InParent(*edge) == start + CPoint(40, 0) && edge->placed == InParent(*edge));
    CHECK(InParent(*pane).right == start.left + 40 && InParent(*next).right == start.left + 40);
    CHECK(InParent(*inner).right == start.left + 40);
    frame.RecalcLayout();
    CHECK(InParent(*edge) == start + CPoint(40, 0) && InParent(*pane).right == start.left + 40);

    const CRect between = InParent(*inner);
    CHECK(between.top == InParent(*pane).bottom && between.bottom == InParent(*next).top);
    inner->Mouse(WM_LBUTTONDOWN, 5, 2);
    inner->Mouse(WM_MOUSEMOVE, 9, -28);
    inner->Mouse(WM_LBUTTONUP, 9, -28);
    CHECK(inner->moves == 1 && inner->moved == CPoint(0, -30));
    CHECK(InParent(*inner) == between + CPoint(0, -30) && inner->placed == InParent(*inner));
    CHECK(InParent(*pane).bottom == between.top - 30 && InParent(*next).top == between.bottom - 30);

    // Only one direction counts.
    CPoint offset(-10, 25);
    edge->Move(offset, TRUE);
    CHECK(offset == CPoint(-10, 25) && InParent(*edge) == start + CPoint(30, 0) && InParent(*pane).right == start.left + 30);
    CHECK(InParent(*inner).right == start.left + 30);

    for (auto* item : {next, pane}) {
        item->DestroyWindow();
        delete item;
    }
}

void CheckCursorAndPaint(Frame& frame) {
    for (const DWORD style : {DWORD(CPaneDivider::SS_HORZ), DWORD(CPaneDivider::SS_VERT)}) {
        auto* divider = new Divider(FALSE, &frame);
        CHECK(divider->Create(style | WS_VISIBLE, CRect(20, 20, 60, 50), &frame, 90));
        divider->BringWindowToTop();
        ::SetCursor(nullptr);
        CHECK(divider->SendMessage(WM_SETCURSOR, WPARAM(divider->m_hWnd), MAKELPARAM(HTCLIENT, WM_MOUSEMOVE)) == TRUE);
        const HCURSOR expected = style == CPaneDivider::SS_HORZ ? afxGlobalData.m_hcurStretchVert : afxGlobalData.m_hcurStretch;
        CHECK(expected && ::GetCursor() == expected);

        Visuals::calls = 0;
        divider->SetAutoHideMode(TRUE);
        divider->SendMessage(WM_PAINT);
        divider->Invalidate();
        divider->UpdateWindow();
        CHECK(Visuals::calls > 0 && Visuals::rect == CRect(0, 0, 40, 30) && Visuals::autoHide);
        divider->DestroyWindow();
    }
}

void CheckArchive(Frame& frame) {
    auto* first = new Pane(frame, 131, 200, 300);
    auto* below = new Pane(frame, 132, 150, 120);
    auto* edge = MakeEdge(frame);
    edge->AddPane(first);
    CHECK(edge->InsertPane(below, first, CBRS_ALIGN_BOTTOM));
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        edge->Serialize(archive);
    }
    // Alignment, visible, ID, step, rectangle, visible, style, width, at the edge, least and largest offset
    int head[14] = {};
    file.SeekToBegin();
    CHECK(file.Read(head, sizeof(head)) == sizeof(head));
    CHECK(head[0] == CBRS_ALIGN_LEFT && head[1] == 1 && head[2] == 50 && head[3] == -1);
    CHECK(CRect(head[4], head[5], head[6], head[7]) == CRect(200, 0, 204, 300) && head[8] == 1);
    CHECK(DWORD(head[9]) == (CPaneDivider::SS_VERT | WS_VISIBLE) && head[10] == 4 && head[11] == 1);
    CHECK(head[12] == 0 && head[13] == 0);

    file.SeekToBegin();
    auto* copy = new Divider(FALSE, &frame);
    {
        CArchive archive(&file, CArchive::load);
        copy->Serialize(archive);
    }
    CHECK(copy->m_hWnd && copy->IsDefault() && !copy->IsHorizontal() && copy->GetDlgCtrlID() == 50 && Shown(*copy));
    CHECK(InParent(*copy) == CRect(200, 0, 204, 300) && copy->CBasePane::GetCurrentAlignment() == CBRS_ALIGN_LEFT);
    auto* inner = InnerOf(*copy);
    CHECK(inner && inner->IsHorizontal() && InParent(*inner) == CRect(0, 176, 200, 180));
    copy->DestroyWindow();

    // An archive that ends too early
    file.SetLength(20);
    file.SeekToBegin();
    copy = new Divider(FALSE, &frame);
    bool thrown = false;
    try {
        CArchive archive(&file, CArchive::load);
        copy->Serialize(archive);
    } catch (CArchiveException* error) {
        thrown = true;
        error->Delete();
    }
    CHECK(thrown && !copy->m_hWnd);
    delete copy;

    edge->DestroyWindow();
    for (auto* pane : {first, below}) {
        pane->SetDefaultPaneDivider(nullptr);
        pane->DestroyWindow();
        delete pane;
    }
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 1;
    app.SetRegistryKey(L"OpenMfcPaneDividerTest");
    CPaneDivider::m_pSliderRTC = RUNTIME_CLASS(Divider);
    CPaneDivider::m_pContainerManagerRTC = RUNTIME_CLASS(Manager);
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Visuals));

    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Pane divider", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620)));
    CWnd view;
    CHECK(view.Create(nullptr, L"view", WS_CHILD | WS_VISIBLE, CRect(0, 0, 9, 9), &frame, AFX_IDW_PANE_FIRST));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNOACTIVATE);

    CheckLife(frame);
    CheckLayout(frame);
    CheckReposition(frame);
    CheckDrag(frame);
    CheckCursorAndPaint(frame);
    CheckArchive(frame);

    frame.DestroyWindow();
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMfcPaneDividerTest");
    if (failures) printf("%d checks failed\n", failures);
    else puts("Pane divider tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
