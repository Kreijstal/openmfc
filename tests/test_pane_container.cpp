// CPaneContainer: the tree of docked panes, its geometry and its bookkeeping.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <initializer_list>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("line %d: %s\n", __LINE__, #test); } } while (0)

CFrameWndEx* frame;

CRect ClientRect(const CWnd& window) {
    CRect rect;
    window.GetWindowRect(rect);
    frame->ScreenToClient(rect);
    return rect;
}

bool At(const CWnd& window, int x, int y, int width, int height) {
    const CRect rect = ClientRect(window);
    if (rect == CRect(x, y, x + width, y + height)) return true;
    std::printf("  at %d,%d size %dx%d\n", int(rect.left), int(rect.top), rect.Width(), rect.Height());
    return false;
}

bool Shown(const CWnd& window) { return (window.GetStyle() & WS_VISIBLE) != 0; }

class Pane : public CDockablePane {
public:
    CSize minimum{1, 1};
    int step = -1;
    using CDockablePane::m_nLastPercent;

    void GetMinSize(CSize& size) const override { size = minimum; }
    int GetResizeStep() const override { return step; }
    void Place(int x, int y, int width, int height, bool visible = true) {
        ::SetWindowPos(m_hWnd, nullptr, x, y, width, height,
                       SWP_NOZORDER | SWP_NOACTIVATE | (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
};

class Divider : public CPaneDivider {
public:
    void Place(int x, int y, int width, int height, bool visible = true) {
        m_nWidth = IsHorizontal() ? height : width;
        ::SetWindowPos(m_hWnd, nullptr, x, y, width, height,
                       SWP_NOZORDER | SWP_NOACTIVATE | (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
};

class Container : public CPaneContainer {
public:
    using CPaneContainer::CPaneContainer;
    using CPaneContainer::AddNode;
    using CPaneContainer::IsPaneDividerHorz;
    using CPaneContainer::SaveTabbedPane;
    using CPaneContainer::SetPaneContainerManager;
    using CPaneContainer::m_pContainerManager;
    using CPaneContainer::m_nRecentPercent;
    using CPaneContainer::m_nSavedLeftBarID;
    using CPaneContainer::m_nSavedRightBarID;
    using CPaneContainer::m_lstSavedSiblingBarIDsLeft;
    using CPaneContainer::m_lstSavedSiblingBarIDsRight;

    CRect Bounds(BOOL ignoreVisibility = FALSE) const {
        CRect rect;
        GetWindowRect(rect, ignoreVisibility);
        frame->ScreenToClient(rect);
        return rect;
    }
    CSize Minimum() const {
        CSize size;
        GetMinSize(size);
        return size;
    }
    void ResizeTo(int x, int y, int width, int height) {
        HDWP positions = nullptr;
        Resize(CRect(x, y, x + width, y + height), positions);
    }
};

class Manager : public CPaneContainerManager {
public:
    using CPaneContainerManager::m_pRootContainer;
    ~Manager() { m_pRootContainer = nullptr; }
};

template<class Function> bool Throws(Function function) {
    try {
        function();
    } catch (CException* error) {
        const bool invalid = error->IsKindOf(RUNTIME_CLASS(CInvalidArgException)) != FALSE;
        error->Delete();
        return invalid;
    }
    return false;
}

// a | b on the left side, e above f on the right side, and dividers between them.
struct Tree {
    Manager manager;
    Pane a, b, e, f;
    Divider left, right, middle;

    Tree() {
        manager.Create(frame, nullptr);
        UINT id = 100;
        for (Pane* pane : {&a, &b, &e, &f}) {
            CHECK(pane->Create(L"pane", frame, CRect(0, 0, 50, 50), TRUE, id++,
                               WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
        }
        CHECK(left.CreateEx(0, WS_CHILD | WS_VISIBLE | CPaneDivider::SS_VERT, CRect(0, 0, 4, 50), frame, id++, nullptr));
        CHECK(right.CreateEx(0, WS_CHILD | WS_VISIBLE | CPaneDivider::SS_HORZ, CRect(0, 0, 50, 4), frame, id++, nullptr));
        CHECK(middle.CreateEx(0, WS_CHILD | WS_VISIBLE | CPaneDivider::SS_VERT, CRect(0, 0, 6, 50), frame, id++, nullptr));
        Reset();
    }
    void Reset() {
        a.Place(10, 10, 100, 200);
        left.Place(110, 10, 4, 200);
        b.Place(114, 10, 200, 200);
        middle.Place(314, 10, 6, 200);
        e.Place(320, 10, 100, 90);
        right.Place(320, 100, 100, 4);
        f.Place(320, 104, 100, 106);
        a.minimum = CSize(20, 25);
        b.minimum = CSize(30, 35);
        e.minimum = CSize(40, 45);
        f.minimum = CSize(50, 55);
    }
};

// The containers of such a tree. They go without their dividers, which belong to the tree.
struct Nodes {
    Container one, two, root;
    explicit Nodes(Tree& tree)
        : one(&tree.manager, &tree.a, &tree.b, &tree.left), two(&tree.manager, &tree.e, &tree.f, &tree.right),
          root(&tree.manager, nullptr, nullptr, &tree.middle) {
        tree.Reset();
        root.SetPaneContainer(&one, TRUE);
        root.SetPaneContainer(&two, FALSE);
    }
    ~Nodes() {
        root.SetPaneContainer(nullptr, TRUE);
        root.SetPaneContainer(nullptr, FALSE);
        for (Container* node : {&one, &two, &root}) node->SetPaneDivider(nullptr);
    }
};

void CheckStructure(Tree& tree) {
    using C = CPaneContainer;
    Nodes nodes(tree);
    auto& [one, two, root] = nodes;

    Container empty;
    CHECK(empty.IsEmpty() && !empty.IsVisible() && empty.GetNodeCount() == 1 && empty.GetRefCount() == 0);
    CHECK(empty.GetRecentPercent() == 50 && !empty.IsDisposed() && !empty.GetParentPaneContainer());
    CHECK(empty.m_nSavedLeftBarID == UINT(-1) && empty.m_nSavedRightBarID == UINT(-1));
    CHECK(empty.IsLeftPaneContainer() && empty.GetResizeStep() == -1 && !empty.IsPaneDividerHorz());

    CHECK(root.GetNodeCount() == 3 && !root.IsEmpty() && root.IsVisible());
    CHECK(one.GetParentPaneContainer() == &root && one.IsLeftPaneContainer() && !two.IsLeftPaneContainer());
    CHECK(one.IsLeftPane(&tree.a) && !one.IsLeftPane(&tree.b) && !root.IsLeftPane(&tree.a));
    CHECK(!root.IsPaneDividerHorz() && two.IsPaneDividerHorz());

    CHECK(root.FindSubPaneContainer(&tree.a, C::BC_FIND_BY_LEFT_BAR) == &one);
    CHECK(!root.FindSubPaneContainer(&tree.a, C::BC_FIND_BY_RIGHT_BAR));
    CHECK(root.FindSubPaneContainer(&tree.f, C::BC_FIND_BY_RIGHT_BAR) == &two);
    CHECK(root.FindSubPaneContainer(&tree.right, C::BC_FIND_BY_SLIDER) == &two);
    CHECK(root.FindSubPaneContainer(&two, C::BC_FIND_BY_CONTAINER) == &two);
    CHECK(Throws([&] { root.FindSubPaneContainer(nullptr, C::BC_FIND_BY_LEFT_BAR); }));
    CHECK(Throws([&] { root.RemovePane(nullptr); }));

    one.AddRef();
    one.AddRef();
    two.AddRef();
    CHECK(root.GetTotalReferenceCount() == 3 && one.Release() == 1 && one.Release() == 0 && two.Release() == 0);
    CHECK(root.GetLeftPaneContainer() == &one && root.GetTotalReferenceCount() == 0);

    Manager other;
    root.SetPaneContainerManager(&other, FALSE);
    CHECK(root.m_pContainerManager == &other && one.m_pContainerManager == &tree.manager);
    root.SetPaneContainerManager(&other, TRUE);
    CHECK(one.m_pContainerManager == &other && two.m_pContainerManager == &other);
    root.SetPaneContainerManager(&tree.manager, TRUE);

    // The IDs of a saved tree.
    one.m_nSavedRightBarID = 901;
    two.m_nSavedLeftBarID = 902;
    CHECK(root.SetUpByID(902, &tree.b) && two.GetLeftPane() == &tree.b);
    CHECK(!root.SetUpByID(555, &tree.a));
    two.SetPane(&tree.e, TRUE);
    two.m_lstSavedSiblingBarIDsRight.AddTail(7);
    CHECK(root.FindTabbedPane(7) == &tree.f && !root.FindTabbedPane(8));
    CHECK(two.GetAssociatedSiblingPaneIDs(&tree.f) == &two.m_lstSavedSiblingBarIDsRight);
    CHECK(two.GetAssociatedSiblingPaneIDs(&tree.e) == &two.m_lstSavedSiblingBarIDsLeft);
    CHECK(!two.GetAssociatedSiblingPaneIDs(&tree.a));
}

void CheckInsertion(Tree& tree) {
    // A new node replaces the pane that it shares with the tree.
    Container node(&tree.manager, &tree.a, &tree.b, nullptr);
    Container joined(&tree.manager, &tree.b, &tree.e, nullptr);
    CHECK(Throws([&] { node.AddSubPaneContainer(&joined, TRUE); }));   // one of them needs a divider
    joined.SetPaneDivider(&tree.left);
    CHECK(!node.AddSubPaneContainer(&joined, FALSE) && node.GetRightPane() == &tree.b);
    CHECK(node.AddSubPaneContainer(&joined, TRUE));
    CHECK(!node.GetRightPane() && node.GetRightPaneContainer() == &joined && node.GetLeftPane() == &tree.a);
    CHECK(joined.GetParentPaneContainer() == &node);
    joined.SetPaneDivider(nullptr);
    node.SetPaneContainer(nullptr, FALSE);

    Container full(&tree.manager, &tree.a, &tree.b, nullptr), half(&tree.manager, &tree.e, nullptr, nullptr);
    CHECK(Throws([&] { full.AddNode(&half); }));
    CHECK(Throws([&] { half.AddNode(&full); }));
    Container empty(&tree.manager);
    empty.AddNode(&half);
    CHECK(empty.GetRightPaneContainer() == &half && half.GetParentPaneContainer() == &empty);
    empty.SetPaneContainer(nullptr, FALSE);
}

void CheckMeasures(Tree& tree) {
    Nodes nodes(tree);
    auto& [one, two, root] = nodes;
    CHECK(root.Bounds() == CRect(10, 10, 420, 210) && two.Bounds() == CRect(320, 10, 420, 210));
    CHECK(one.Minimum() == CSize(54, 35) && two.Minimum() == CSize(50, 104) && root.Minimum() == CSize(110, 104));
    CSize size;
    root.GetMinSizeRight(size);
    CHECK(size == CSize(50, 104));

    tree.a.step = 3;
    tree.f.step = 5;
    CHECK(one.GetResizeStep() == 3 && root.GetResizeStep() == 5);
    tree.a.step = tree.f.step = -1;

    root.CalculateRecentSize();
    CHECK(tree.a.m_nLastPercent == 32 && tree.b.m_nLastPercent == 68);
    CHECK(tree.e.m_nLastPercent == 45 && tree.f.m_nLastPercent == 55);
    CHECK(one.GetRecentPercent() == 74 && two.GetRecentPercent() == 26);

    tree.a.ShowWindow(SW_HIDE);
    CHECK(one.IsLeftPartEmpty(TRUE) && !one.IsLeftPartEmpty() && !one.IsRightPartEmpty(TRUE));
    CHECK(one.Bounds() == CRect(114, 10, 314, 210) && one.Bounds(TRUE) == CRect(10, 10, 314, 210));
    CHECK(one.Minimum() == CSize(34, 35));
    root.CheckPaneDividerVisibility();
    CHECK(!Shown(tree.left) && Shown(tree.right) && Shown(tree.middle) && one.Minimum() == CSize(30, 35));
    tree.b.ShowWindow(SW_HIDE);
    root.CheckPaneDividerVisibility();
    CHECK(!one.IsVisible() && root.IsVisible() && !Shown(tree.middle) && root.IsLeftPartEmpty(TRUE));
    CHECK(one.Minimum() == CSize(0, 0));

    tree.Reset();
    // Only the width is cut off at the minimum. A height that does not fit is refused.
    CHECK(one.CalcAvailableSpace(CSize(300, 0), FALSE) == CSize(250, 0));
    CHECK(one.CalcAvailableSpace(CSize(300, 0), TRUE) == CSize(300, 0));
    CHECK(one.CalcAvailableSpace(CSize(-300, -100), TRUE) == CSize(-250, -100));
    CHECK(one.CalcAvailableSpace(CSize(0, -166), TRUE) == CSize(0, 0));
    CHECK(one.CalcAvailablePaneSpace(9, nullptr, nullptr, TRUE) == 9);
    CHECK(root.CalcAvailablePaneSpace(-90, nullptr, &two, TRUE) == -50);
}

void CheckResize(Tree& tree) {
    Nodes nodes(tree);
    auto& [one, two, root] = nodes;
    // The smaller side gets more of the new space.
    one.ResizeTo(20, 20, 400, 200);
    CHECK(At(tree.a, 20, 20, 164, 200) && At(tree.left, 184, 20, 4, 200) && At(tree.b, 188, 20, 232, 200));
    one.ResizeTo(20, 20, 200, 100);
    CHECK(At(tree.a, 20, 20, 82, 100) && At(tree.left, 102, 20, 4, 100) && At(tree.b, 106, 20, 114, 100));

    tree.Reset();
    root.ResizeTo(50, 60, 450, 340);
    CHECK(At(tree.a, 50, 60, 106, 340) && At(tree.b, 160, 60, 204, 340) && At(tree.middle, 364, 60, 6, 340));
    CHECK(At(tree.e, 370, 60, 130, 167) && At(tree.f, 370, 231, 130, 169));

    tree.Reset();
    CPaneContainer::m_bMaintainPercentage = TRUE;
    one.ResizeTo(10, 10, 500, 200);
    CPaneContainer::m_bMaintainPercentage = FALSE;
    CHECK(At(tree.a, 10, 10, 164, 200));

    tree.Reset();
    CPaneContainer::m_bRetainInternalSliderPosition = TRUE;
    one.ResizeTo(10, 10, 500, 200);
    CPaneContainer::m_bRetainInternalSliderPosition = FALSE;
    CHECK(At(tree.a, 10, 10, 100, 200) && At(tree.b, 114, 10, 396, 200));

    tree.Reset();
    tree.a.ShowWindow(SW_HIDE);
    one.ResizeTo(10, 10, 280, 150);
    CHECK(At(tree.b, 10, 10, 280, 150) && At(tree.a, 10, 10, 100, 200));

    tree.Reset();
    root.Move(CPoint(30, 40));
    CHECK(At(tree.a, 30, 40, 100, 200) && At(tree.b, 134, 40, 200, 200) && At(tree.middle, 334, 40, 6, 200));
    CHECK(At(tree.e, 340, 40, 100, 90) && At(tree.f, 340, 134, 100, 106));

    Container undivided(&tree.manager, &tree.a, &tree.b, nullptr);
    CHECK(Throws([&] { undivided.ResizeTo(0, 0, 100, 100); }));
}

void CheckDividerMoves(Tree& tree) {
    Nodes nodes(tree);
    auto& [one, two, root] = nodes;
    HDWP positions = nullptr;
    CHECK(one.OnMoveInternalPaneDivider(10, positions) == 10);
    CHECK(At(tree.a, 10, 10, 110, 200) && At(tree.b, 124, 10, 190, 200));

    tree.Reset();
    root.OnMoveInternalPaneDivider(10, positions);
    CHECK(At(tree.b, 120, 10, 204, 200) && At(tree.e, 330, 10, 90, 90) && At(tree.f, 330, 104, 90, 106));

    // No side gets smaller than its minimum.
    tree.Reset();
    one.ResizePartOfPaneContainer(-95, TRUE, positions);
    CHECK(At(tree.a, 10, 10, 20, 200) && At(tree.b, 114, 10, 200, 200));
    two.ResizePartOfPaneContainer(200, FALSE, positions);
    CHECK(At(tree.f, 320, 155, 100, 55));

    // Across the divider both sides change.
    tree.Reset();
    CHECK(two.StretchPaneContainer(12, TRUE, TRUE, TRUE, positions) == 12);
    CHECK(At(tree.e, 320, 10, 100, 102) && At(tree.f, 320, 104, 100, 118) && At(tree.right, 320, 100, 112, 4));
    CHECK(two.StretchPaneContainer(0, TRUE, TRUE, TRUE, positions) == 0);
    // Along it only the outer one, and the divider goes half the way.
    tree.Reset();
    CHECK(one.StretchPaneContainer(10, TRUE, TRUE, TRUE, positions) == 10);
    CHECK(At(tree.a, 10, 10, 100, 200) && At(tree.b, 114, 10, 200, 210) && At(tree.left, 116, 10, 4, 200));
}

void CheckRemoval(Tree& tree) {
    {
        Nodes nodes(tree);
        auto& [one, two, root] = nodes;
        root.RemovePane(&tree.a);
        CHECK(!one.GetLeftPane() && one.GetRightPane() == &tree.b && At(tree.b, 10, 10, 304, 200));
        root.RemovePane(&tree.a);
        CHECK(root.GetNodeCount() == 3);
        one.DeletePane(&tree.b, CPaneContainer::BC_FIND_BY_LEFT_BAR);
        CHECK(one.GetRightPane() == &tree.b);
        root.RemovePane(&tree.b);
        CHECK(one.IsEmpty() && !root.IsEmpty() && root.IsLeftPartEmpty());
    }
    {
        // The visible pane takes the place of a hidden one.
        Nodes nodes(tree);
        nodes.one.OnShowPane(&tree.a, FALSE);
        CHECK(At(tree.b, 10, 10, 304, 200) && At(tree.a, 10, 10, 100, 200));
        nodes.one.OnShowPane(&tree.a, TRUE);
        CHECK(At(tree.b, 10, 10, 304, 200));
    }
    {
        // Empty nodes leave the tree when nothing refers to them, but not those below the root.
        tree.Reset();
        Container top(&tree.manager), middle(&tree.manager), used(&tree.manager, &tree.a, nullptr, nullptr);
        Container unused(&tree.manager), referred(&tree.manager);
        top.SetPaneContainer(&middle, TRUE);
        middle.SetPaneContainer(&unused, TRUE);
        middle.SetPaneContainer(&referred, FALSE);
        referred.AddRef();
        tree.manager.m_pRootContainer = &top;
        top.ReleaseEmptyPaneContainer();
        CHECK(top.GetLeftPaneContainer() == &middle && !middle.GetLeftPaneContainer() && unused.IsDisposed());
        CHECK(middle.GetRightPaneContainer() == &referred && !referred.IsDisposed());
        CHECK(referred.Release() == 0 && !middle.GetRightPaneContainer() && referred.IsDisposed());
        top.SetPaneContainer(nullptr, TRUE);
        tree.manager.m_pRootContainer = nullptr;
    }
}

void CheckAddPane(Tree& tree) {
    tree.Reset();
    tree.e.Place(500, 300, 40, 40);
    Container node(&tree.manager, nullptr, &tree.b, &tree.left);
    CHECK(node.AddPane(&tree.e) == &tree.e && node.GetLeftPane() == &tree.e);
    CHECK(At(tree.e, 114, 10, 100, 200) && At(tree.left, 214, 10, 4, 200) && At(tree.b, 218, 10, 96, 200));

    Container empty(&tree.manager);
    tree.f.minimum = CSize(77, 13);
    CHECK(empty.AddPane(&tree.f) == &tree.f && At(tree.f, 0, 0, 77, 30));
    node.SetPaneDivider(nullptr);
}

void CheckDocking() {
    Pane first, second;
    UINT id = 200;
    for (Pane* pane : {&first, &second}) {
        CHECK(pane->Create(L"docked", frame, CRect(0, 0, 150, 120), TRUE, id++,
                           WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | CBRS_LEFT | CBRS_FLOAT_MULTI));
        pane->EnableDocking(CBRS_ALIGN_ANY);
    }
    frame->DockPane(&first, AFX_IDW_DOCKBAR_LEFT);
    CHECK(second.DockToWindow(&first, CBRS_ALIGN_BOTTOM));
    frame->RecalcLayout();

    const auto adjacent = [&] {
        const CRect above = ClientRect(first), below = ClientRect(second);
        return above.left == below.left && above.right == below.right && above.Height() > 0 && below.Height() > 0 &&
               below.top - above.bottom == CPaneDivider::GetDefaultWidth();
    };
    CHECK(adjacent());
    const int total = ClientRect(second).bottom - ClientRect(first).top, upper = ClientRect(first).Height();
    CRect size;
    frame->GetWindowRect(size);
    frame->SetWindowPos(nullptr, 0, 0, size.Width(), size.Height() - 100, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    frame->RecalcLayout();
    CHECK(adjacent() && ClientRect(second).bottom - ClientRect(first).top == total - 100);
    CHECK(ClientRect(first).Height() == upper - int(100.0 * upper / total));
    second.FloatPane(CRect(200, 200, 400, 400));
    frame->RecalcLayout();
    CHECK(second.IsFloating() && ClientRect(first).Height() == total - 100);
    second.DestroyWindow();
    first.DestroyWindow();
}

class Frame : public CFrameWndEx {};

class App : public CWinAppEx {
public:
    BOOL InitInstance() override {
        CWinAppEx::InitInstance();
        SetRegistryKey(L"OpenMFC tests");
        InitContextMenuManager();
        InitKeyboardManager();
        InitTooltipManager();
        frame = new Frame;
        m_pMainWnd = frame;
        if (!frame->Create(nullptr, L"containers", WS_POPUP | WS_CLIPCHILDREN, CRect(50, 50, 950, 750))) return FALSE;
        frame->EnableDocking(CBRS_ALIGN_ANY);
        frame->ShowWindow(SW_SHOWNOACTIVATE);
        return TRUE;
    }
} app;
}

int wmain() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit() || !app.InitInstance()) {
        std::printf("cannot start\n");
        ::TerminateProcess(::GetCurrentProcess(), 1);
    }
    {
        Tree tree;
        CheckStructure(tree);
        CheckInsertion(tree);
        CheckMeasures(tree);
        CheckResize(tree);
        CheckDividerMoves(tree);
        CheckRemoval(tree);
        CheckAddPane(tree);
        for (CWnd* window : {(CWnd*)&tree.a, (CWnd*)&tree.b, (CWnd*)&tree.e, (CWnd*)&tree.f}) window->DestroyWindow();
    }
    CheckDocking();
    if (failures) std::printf("%d checks failed\n", failures);
    else std::printf("Pane container tests passed\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
