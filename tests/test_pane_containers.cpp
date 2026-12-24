// The tree of panes and dividers that CPaneContainerManager keeps for an edge
// of the frame window or for a floating frame.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <string>
#include <vector>

namespace {
int failures = 0;
#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            printf("%s:%d: %s failed\n", __FILE__, __LINE__, #condition); \
            ++failures; \
        } \
    } while (0)

class Application : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {
    void PostNcDestroy() override {}
};

class Pane : public CDockablePane {
public:
    Pane(char name, CWnd& parent, const CRect& bounds) : name(name) {
        CHECK(CDockablePane::Create(CString(name), &parent, bounds, TRUE, 100 + name,
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI));
    }
    BOOL CanFloat() const override { return canFloat; }
    BOOL CanBeAttached() const override { return canAttach; }

    const char name;
    BOOL canFloat = TRUE;
    BOOL canAttach = TRUE;
};

class Container : public CPaneContainer {
public:
    using CPaneContainer::m_bDisposed;
};

class Manager : public CPaneContainerManager {
public:
    using CPaneContainerManager::AddPaneAndPaneContainer;
    using CPaneContainerManager::CreatePaneDivider;
    using CPaneContainerManager::m_lstControlBars;
    using CPaneContainerManager::m_lstSliders;
    using CPaneContainerManager::m_pRootContainer;

    static char Name(const CDockablePane* pane) { return pane ? static_cast<const Pane*>(pane)->name : ' '; }

    // The halves of every container, with - or | between them for the divider.
    static std::string Describe(const CPaneContainer* container) {
        const auto half = [](const CPaneContainer* child, const CDockablePane* pane) {
            return pane ? std::string(1, Name(pane)) : child ? "(" + Describe(child) + ")" : std::string();
        };
        const auto* divider = container->GetPaneDivider();
        return half(container->GetLeftPaneContainer(), container->GetLeftPane()) +
            (!divider ? "" : divider->IsHorizontal() ? "-" : "|") +
            half(container->GetRightPaneContainer(), container->GetRightPane());
    }
    std::string Tree() const { return Describe(m_pRootContainer); }

    std::string Panes() const {
        std::string names;
        for (POSITION position = m_lstControlBars.GetHeadPosition(); position;)
            names += Name(static_cast<const CDockablePane*>(m_lstControlBars.GetNext(position)));
        return names;
    }
    CPaneDivider* Divider(int index) {
        return static_cast<CPaneDivider*>(m_lstSliders.GetAt(m_lstSliders.FindIndex(index)));
    }
    CPaneContainer* Of(CDockablePane* pane) {
        BOOL left;
        return FindPaneContainer(pane, left);
    }
};

CRect Bounds(const CWnd& window, const CWnd& site) {
    CRect rect;
    window.GetWindowRect(rect);
    site.ScreenToClient(rect);
    return rect;
}

// a | (b - c)
struct Setup {
    explicit Setup(Frame& frame)
        : site(frame), a('a', frame, CRect(0, 0, 400, 300)), b('b', frame, CRect(0, 0, 100, 100)),
          c('c', frame, CRect(0, 0, 80, 60)), d('d', frame, CRect(0, 0, 50, 40)) {
        CHECK(manager.Create(&frame, nullptr));
        CHECK(manager.IsEmpty() && !manager.GetFirstPane() && !manager.IsRootPaneContainerVisible());
        manager.AddPane(&a);
        CHECK(manager.InsertPane(&b, &a, CBRS_ALIGN_RIGHT));
        CHECK(manager.InsertPane(&c, &b, CBRS_ALIGN_BOTTOM));
    }
    ~Setup() {
        for (Pane* pane : {&a, &b, &c, &d}) pane->DestroyWindow();
    }
    Frame& site;
    Manager manager;
    Pane a, b, c, d;
};

void CheckSplit() {
    Manager manager;
    const int width = CPaneDivider::GetDefaultWidth();
    const auto split = [&](CRect original, CRect inserted, DWORD alignment, CSize minimum, CRect left, CRect right, CRect bar) {
        CRect divider;
        DWORD style = 0;
        manager.CalcRects(original, inserted, divider, style, alignment, CSize(500, 500), minimum);
        const bool leading = alignment == CBRS_ALIGN_LEFT || alignment == CBRS_ALIGN_TOP;
        const bool vertical = alignment == CBRS_ALIGN_LEFT || alignment == CBRS_ALIGN_RIGHT;
        CHECK((leading ? inserted : original) == left && (leading ? original : inserted) == right && divider == bar);
        CHECK(style == static_cast<DWORD>(vertical ? CPaneDivider::SS_VERT : CPaneDivider::SS_HORZ));
    };
    const CRect space(10, 20, 210, 320);
    // The inserted pane keeps its size,
    split(space, CRect(0, 0, 50, 60), CBRS_ALIGN_LEFT, CSize(0, 0),
        CRect(10, 20, 60, 320), CRect(60 + width, 20, 210, 320), CRect(60, 20, 60 + width, 320));
    split(space, CRect(0, 0, 50, 60), CBRS_ALIGN_BOTTOM, CSize(0, 0),
        CRect(10, 20, 210, 260 - width), CRect(10, 260, 210, 320), CRect(10, 260 - width, 210, 260));
    // or gets its minimum size,
    split(space, CRect(0, 0, 50, 60), CBRS_ALIGN_TOP, CSize(70, 80),
        CRect(10, 20, 210, 100), CRect(10, 100 + width, 210, 320), CRect(10, 100, 210, 100 + width));
    // but never more than half of the space.
    split(space, CRect(0, 0, 50, 60), CBRS_ALIGN_RIGHT, CSize(170, 0),
        CRect(10, 20, 110 - width, 320), CRect(110, 20, 210, 320), CRect(110 - width, 20, 110, 320));
}

void CheckTree(Frame& frame) {
    Setup test(frame);
    auto& manager = test.manager;
    const int width = CPaneDivider::GetDefaultWidth();
    CHECK(manager.Tree() == "(a|(b-c))" && manager.Panes() == "abc");
    CHECK(manager.GetPaneCount() == 3 && manager.GetVisiblePaneCount() == 3 && manager.GetNodeCount() == 3);
    CHECK(Bounds(test.a, frame) == CRect(0, 0, 300 - width, 300));
    CHECK(Bounds(test.b, frame) == CRect(300, 0, 400, 240 - width) && Bounds(test.c, frame) == CRect(300, 240, 400, 300));
    CHECK(Bounds(*manager.Divider(0), frame) == CRect(300 - width, 0, 300, 300));
    CRect whole;
    manager.GetWindowRect(whole);
    frame.ScreenToClient(whole);
    CHECK(whole == CRect(0, 0, 400, 300));
    manager.GetAvailableSpace(whole);
    CHECK(whole.IsRectEmpty());

    // Only one of the four sides of a pane in the tree is a place.
    CHECK(!manager.InsertPane(&test.d, &test.a, 0) && !manager.InsertPane(&test.d, &test.a, CBRS_ALIGN_ANY));
    CHECK(!manager.InsertPane(&test.d, &test.d, CBRS_ALIGN_LEFT) && manager.Panes() == "abc");
    BOOL left = 5;
    CHECK(!manager.FindPaneContainer(&test.d, left) && !left);
    CHECK(manager.FindPaneContainer(&test.a, left) && left);
    CHECK(manager.FindPaneContainer(&test.c, left) == manager.Of(&test.b) && !left);

    CHECK(manager.InsertPane(&test.d, &test.a, CBRS_ALIGN_TOP));
    CHECK(manager.Tree() == "((d-a)|(b-c))" && manager.Panes() == "dabc" && manager.GetFirstPane() == &test.d);

    // An empty half remains until the containers are cleaned up.
    CHECK(manager.RemovePaneFromPaneContainer(&test.b) && !manager.RemovePaneFromPaneContainer(&test.b));
    CHECK(manager.Tree() == "((d-a)|(-c))" && !manager.Divider(1)->IsWindowVisible());
    manager.ReleaseEmptyPaneContainers();
    CHECK(manager.Tree() == "((d-a)|c)" && manager.m_lstSliders.GetCount() == 2);

    CHECK(manager.ReplacePane(&test.c, &test.b) && manager.Tree() == "((d-a)|b)" && manager.Panes() == "dab");

    bool thrown = false;
    try {
        manager.RemovePaneFromPaneContainer(nullptr);
    } catch (CInvalidArgException* exception) {
        exception->Delete();
        thrown = true;
    }
    CHECK(thrown);
}

void CheckVisibility(Frame& frame) {
    Setup test(frame);
    auto& manager = test.manager;
    test.a.CWnd::ShowWindow(SW_HIDE);
    CHECK(manager.OnShowPane(&test.a, FALSE));
    CHECK(manager.GetPaneCount() == 3 && manager.GetVisiblePaneCount() == 2);
    CHECK(manager.GetFirstPane() == &test.a && manager.GetFirstVisiblePane() == &test.b);
    CHECK(!(manager.Divider(0)->GetStyle() & WS_VISIBLE) && (manager.Divider(1)->GetStyle() & WS_VISIBLE));

    // The list for a copy of the tree has only visible windows.
    CObList panes, dividers;
    manager.AddPanesToList(&panes, &dividers);
    CHECK(panes.GetCount() == 2 && panes.GetHead() == &test.b && dividers.GetCount() == 1);
    manager.AddPanesToList(nullptr, nullptr);

    manager.HideAll();
    CHECK(!manager.IsRootPaneContainerVisible() && !manager.GetVisiblePaneCount() && !manager.GetFirstVisiblePane());
    CHECK(!manager.OnShowPane(&test.a, FALSE) && !manager.IsEmpty());

    CHECK(manager.DoesContainFloatingPane() && manager.CanBeAttached());
    test.a.canFloat = test.b.canFloat = FALSE;
    CHECK(manager.DoesContainFloatingPane());
    test.c.canFloat = test.b.canAttach = FALSE;
    CHECK(!manager.DoesContainFloatingPane() && !manager.CanBeAttached());

    CHECK(manager.CheckAndRemoveNonValidPane(&test.a) && !manager.CheckAndRemoveNonValidPane(nullptr));
    test.b.DestroyWindow();
    manager.RemoveNonValidPanes();
    CHECK(manager.Panes() == "ac" && manager.Tree() == "(a|(-c))");
}

void CheckDividerMoves(Frame& frame) {
    Setup test(frame);
    auto& manager = test.manager;
    const int width = CPaneDivider::GetDefaultWidth();
    test.a.SetMinSize(CSize(40, 10));
    test.b.SetMinSize(CSize(20, 30));
    int least = 0, most = 0, step = 0;
    manager.GetMinMaxOffset(manager.Divider(0), least, most, step);
    CHECK(least == 40 - (300 - width) && step == -1);
    manager.GetMinMaxOffset(manager.Divider(1), least, most, step);
    CHECK(least == 30 - (240 - width) + 1 && step == -1);

    HDWP positions = nullptr;
    CHECK(manager.OnPaneDividerMove(manager.Divider(1), 0, -40, positions) == -40);
    CHECK(Bounds(test.b, frame) == CRect(300, 0, 400, 200 - width) && Bounds(test.c, frame) == CRect(300, 200, 400, 300));
    CPaneDivider unknown;
    CHECK(manager.OnPaneDividerMove(&unknown, 0, 10, positions) == 0);
    manager.GetMinMaxOffset(&unknown, least, most, step);
    CHECK(least == 0 && most == 0 && step == -1);
}

// The divider between the panes and the client area of the frame.
void CheckEdge(Frame& frame) {
    CPaneDivider& edge = *new CPaneDivider(TRUE, &frame);   // destroyed with the frame
    const int width = CPaneDivider::GetDefaultWidth();
    CHECK(edge.Create(WS_CHILD | WS_VISIBLE | CPaneDivider::SS_VERT, CRect(300, 0, 300 + width, 200), &frame, 901));
    edge.SetPaneAlignment(CBRS_ALIGN_LEFT);
    Pane pane('p', frame, CRect(0, 0, 300, 200));
    pane.SetMinSize(CSize(70, 50));
    Manager manager;
    CHECK(manager.Create(&frame, &edge));
    manager.AddPane(&pane);
    int least = 0, most = 0, step = 0;
    manager.GetMinMaxOffset(&edge, least, most, step);
    CRect client;
    frame.GetClientRect(client);
    CHECK(least == 70 + 1 - 300 && most == client.right - (300 + width) - width - 1 && step == -1);
    // The move resizes all panes. The divider follows in the next layout.
    HDWP positions = nullptr;
    CHECK(manager.OnPaneDividerMove(&edge, 0, -40, positions) == 0 && Bounds(pane, frame) == CRect(0, 0, 260, 200));
    CHECK(manager.OnPaneDividerMove(&edge, 0, -1000, positions) == 0 && Bounds(pane, frame) == CRect(0, 0, 70, 200));
    pane.DestroyWindow();
}

void CheckHitTest(Frame& frame) {
    Setup test(frame);
    auto& manager = test.manager;
    CPoint origin(0, 0);
    frame.ClientToScreen(&origin);
    const auto at = [&](int x, int y, int sensitivity, BOOL exact) {
        BOOL tabs = TRUE, caption = FALSE;
        CDockablePane* pane = manager.PaneFromPoint(origin + CPoint(x, y), sensitivity, exact, tabs, caption);
        CHECK(!tabs);
        return caption ? '^' : Manager::Name(pane);
    };
    CHECK(at(150, 150, 0, TRUE) == 'a' && at(150, 150, 0, FALSE) == 'a' && at(150, 150, 5, FALSE) == 'a');
    CHECK(at(150, 150, 5, TRUE) == ' ' && at(2, 150, 5, TRUE) == 'a');   // only the border
    CHECK(at(403, 270, 0, FALSE) == ' ' && at(403, 270, 5, FALSE) == 'c' && at(403, 270, 5, TRUE) == ' ');
    CHECK(at(500, 150, 5, FALSE) == ' ');
    CHECK(at(30, 10, 5, TRUE) == '^');
    test.a.CWnd::ShowWindow(SW_HIDE);
    CHECK(at(150, 150, 0, TRUE) == ' ' && at(150, 150, 5, FALSE) == 'a' && at(150, 150, 0, FALSE) == 'a');
    CDockablePane* target = &test.a;
    CHECK(!manager.CheckForMiniFrameAndCaption(origin + CPoint(30, 10), &target) && !target);
}

void CheckRecentPlace(Frame& frame) {
    Setup test(frame);
    auto& manager = test.manager;
    auto* place = manager.Of(&test.b);
    place->AddRef();
    CHECK(manager.GetTotalRefCount() == 1);
    CHECK(manager.RemovePaneFromPaneContainer(&test.b));
    manager.ReleaseEmptyPaneContainers();
    CHECK(manager.Tree() == "(a|(-c))");   // the reference keeps the place
    CHECK(manager.AddPaneToRecentPaneContainer(&test.b, place) == &test.b);
    CHECK(manager.Tree() == "(a|(b-c))" && manager.Panes() == "bac");

    CHECK(manager.RemovePaneFromPaneContainer(&test.b) && place->Release() == 0);
    CHECK(manager.Tree() == "(a|c)" && place->IsDisposed() && manager.m_lstSliders.GetCount() == 1);
    CHECK(!manager.AddPaneToRecentPaneContainer(&test.b, place) && manager.Panes() == "ac");
}

void CheckMerge(Frame& frame) {
    Setup test(frame);
    Pane e('e', frame, CRect(0, 0, 120, 90)), f('f', frame, CRect(0, 0, 60, 60));
    Manager other, empty;
    CHECK(other.Create(&frame, nullptr) && empty.Create(&frame, nullptr));
    other.AddPane(&e);
    CHECK(other.InsertPane(&f, &e, CBRS_ALIGN_BOTTOM));
    f.CWnd::ShowWindow(SW_HIDE);
    other.OnShowPane(&f, FALSE);
    // Visible panes move, hidden panes stay.
    CHECK(!test.manager.AddPaneContainerManager(&test.d, CBRS_ALIGN_LEFT, other, TRUE));
    CHECK(!test.manager.AddPaneContainerManager(other, TRUE));
    CHECK(test.manager.AddPaneContainerManager(&test.a, CBRS_ALIGN_LEFT, other, TRUE));
    CHECK(test.manager.Panes() == "eabc" && other.Panes() == "f");
    CHECK(test.manager.Of(&e) && !other.Of(&e) && other.Of(&f));
    for (Pane* pane : {&e, &f}) pane->DestroyWindow();
}

void CheckArchive(Frame& frame) {
    Setup test(frame);
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        test.manager.Serialize(archive);
    }
    std::vector<int> stored(static_cast<size_t>(file.GetLength() / sizeof(int)));
    file.SeekToBegin();
    file.Read(stored.data(), static_cast<UINT>(stored.size() * sizeof(int)));
    CHECK(stored.size() == 47 && stored[3] == 1 && stored[4] == 100 + 'a' && stored[5] == 0);
    CHECK(stored[43] == 3 && stored[44] == 100 + 'a' && stored[45] == 100 + 'b' && stored[46] == 100 + 'c');

    // The tree returns; the panes come back by their IDs.
    CPaneDivider& edge = *new CPaneDivider(TRUE, &frame);   // destroyed with the frame
    CHECK(edge.Create(WS_CHILD | CPaneDivider::SS_VERT, CRect(500, 0, 504, 300), &frame, 900));
    Manager loaded;
    CHECK(loaded.Create(&frame, &edge));
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    loaded.Serialize(archive);
    CHECK(loaded.Tree() == "(|(-))" && loaded.m_lstSliders.GetCount() == 2);
    CHECK(loaded.m_pRootContainer->SetUpByID(100 + 'a', &test.a) && loaded.m_pRootContainer->SetUpByID(100 + 'c', &test.c));
    CHECK(!loaded.m_pRootContainer->SetUpByID(9999, &test.b));
    CHECK(loaded.Tree() == "(a|(-c))");
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 1;
    app.SetRegistryKey(L"OpenMfcPaneContainerTest");
    Frame& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Pane containers", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620)));
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    CheckSplit();
    CheckTree(frame);
    CheckVisibility(frame);
    CheckDividerMoves(frame);
    CheckEdge(frame);
    CheckHitTest(frame);
    CheckRecentPlace(frame);
    CheckMerge(frame);
    CheckArchive(frame);
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMfcPaneContainerTest");
    if (failures) printf("%d checks failed\n", failures);
    else puts("Pane container tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
