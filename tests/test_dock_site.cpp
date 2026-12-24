// CDockSite and CDockingPanesRow without a docking manager: where bars go when they are docked,
// moved, hidden, squeezed and removed.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxdocksite.h>
#include <afxdockingpanesrow.h>
#include <cstdio>
#include <memory>
#include <vector>

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; printf("line %d: %s\n", __LINE__, #x); } } while (0)

struct App : CWinAppEx {
    using CWinAppEx::SetRegistryKey;
} app;

struct Row : CDockingPanesRow {
    using CDockingPanesRow::m_bVisible;
    using CDockingPanesRow::m_lstControlBars;
    using CDockingPanesRow::m_nRowHeight;
    using CDockingPanesRow::m_nRowOffset;
};

struct Site : CDockSite {
    static int alive;
    Site() { ++alive; }
    ~Site() { --alive; }
    using CDockSite::m_lstControlBars;
    using CDockSite::m_lstDockBarRows;

    Row* At(int index) {
        const POSITION pos = m_lstDockBarRows.FindIndex(index);
        return pos ? static_cast<Row*>(static_cast<CDockingPanesRow*>(m_lstDockBarRows.GetAt(pos))) : nullptr;
    }
    int Rows() { return static_cast<int>(m_lstDockBarRows.GetCount()); }
    CSize Size() const {
        CRect rect;
        GetWindowRect(rect);
        return rect.Size();
    }
};
int Site::alive = 0;

struct Bar : CPane {
    CSize size;
    CSize CalcFixedLayout(BOOL, BOOL horizontal) override { return horizontal ? size : CSize(size.cy, size.cx); }
    CRect Place() const {
        CRect rect;
        GetWindowRect(rect);
        GetParent()->ScreenToClient(rect);
        return rect;
    }
    Row* InRow() const { return static_cast<Row*>(reinterpret_cast<CDockingPanesRow*>(m_pDockBarRow)); }
};

struct Frame : CFrameWndEx {
    UINT command = 0;
    BOOL OnCommand(WPARAM wParam, LPARAM) override {
        command = LOWORD(wParam);
        return TRUE;
    }
};
static Frame* frame;

static Site* NewSite(DWORD alignment) {
    auto* site = new Site;
    CHECK(site->Create(alignment | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), frame, 0, nullptr));
    site->ResizeDockSite(600, 400);
    return site;
}

static std::unique_ptr<Bar> NewBar(int length, int thickness) {
    static UINT id = 100;
    auto bar = std::make_unique<Bar>();
    bar->size = CSize(length, thickness);
    CHECK(bar->Create(AfxRegisterWndClass(0), WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 0, length, thickness), frame, ++id));
    bar->EnableDocking(CBRS_ALIGN_ANY);
    return bar;
}

static void Dock(Site* site, Bar& bar) {
    bar.PrepareToDock(site, DM_STANDARD);
    site->DockPane(&bar, DM_STANDARD, nullptr);
}

static void TestDocking() {
    auto* site = NewSite(CBRS_ALIGN_TOP);
    CHECK(site->GetDockSiteID() == AFX_IDW_DOCKBAR_TOP && site->GetDlgCtrlID() == AFX_IDW_DOCKBAR_TOP);
    CHECK(site->Size() == CSize(600, 0) && site->Rows() == 0);
    auto a = NewBar(100, 20), b = NewBar(80, 30), c = NewBar(60, 24);
    CHECK(a->GetOwner() == frame);
    Dock(site, *a);
    Dock(site, *b);
    CHECK(a->GetParent() == site && a->GetOwner() == frame && a->GetParentDockSite() == site);
    CHECK(site->Rows() == 2 && site->Size() == CSize(600, 50));
    CHECK(a->Place() == CRect(0, 0, 100, 20) && b->Place() == CRect(0, 20, 80, 50));
    CHECK(site->FindRowIndex(b->InRow()) == 1 && site->FindPaneByID(b->GetDlgCtrlID()) == b.get());

    // To the left of the other one, which makes room. The row grows with its bars.
    CHECK(site->DockPaneLeftOf(c.get(), a.get()));
    CHECK(c->InRow() == a->InRow() && site->Size() == CSize(600, 54));
    CHECK(c->Place() == CRect(0, 0, 60, 24) && a->Place() == CRect(60, 0, 160, 20) && b->Place() == CRect(0, 24, 80, 54));

    // It shrinks when they leave, and goes away with the last one.
    c->UndockPane(FALSE);
    CHECK(site->Size() == CSize(600, 50) && !c->InRow() && b->Place() == CRect(0, 20, 80, 50));
    a->UndockPane(FALSE);
    CHECK(site->Rows() == 1 && site->Size() == CSize(600, 30) && b->Place() == CRect(0, 0, 80, 30));
    b->UndockPane(FALSE);
    CHECK(site->Rows() == 0 && site->Size() == CSize(600, 0) && site->m_lstControlBars.IsEmpty());
    for (auto* bar : {a.get(), b.get(), c.get()}) bar->DestroyWindow();
    site->DestroyWindow();
    CHECK(Site::alive == 0);
}

static void TestMoving(bool horizontal) {
    auto* site = NewSite(horizontal ? CBRS_ALIGN_TOP : CBRS_ALIGN_LEFT);
    const auto offset = [&](int along, int across) { return horizontal ? CPoint(along, across) : CPoint(across, along); };
    const auto lead = [&](const Bar& bar) { return horizontal ? bar.Place().left : bar.Place().top; };
    auto a = NewBar(55, 20), b = NewBar(55, 20), c = NewBar(55, 20);
    for (auto* bar : {a.get(), b.get(), c.get()}) Dock(site, *bar);
    // For two thirds of its thickness a bar stays in its row.
    site->MovePane(b.get(), 0, offset(30, 13));
    CHECK(site->Rows() == 3 && lead(*b) == 30);
    site->MovePane(b.get(), 0, offset(70, -14));
    CHECK(site->Rows() == 2 && b->InRow() == a->InRow() && site->At(0) == a->InRow() && lead(*a) == 0);
    // Away from the others of its row it gets a row of its own.
    site->MovePane(b.get(), 0, offset(0, 14));
    CHECK(site->Rows() == 3 && b->InRow() == site->At(1) && c->InRow() == site->At(2));
    // An exclusive bar changes places with the next row.
    a->SetExclusiveRowMode(TRUE);
    site->MovePane(a.get(), 0, offset(0, 20));
    CHECK(site->Rows() == 3 && b->InRow() == site->At(0) && a->InRow() == site->At(1));
    CHECK(b->InRow()->m_nRowOffset == 0 && a->InRow()->m_nRowOffset == 20);
    // Only neighbors can be swapped.
    site->SwapRows(site->At(0), site->At(2));
    CHECK(b->InRow() == site->At(0) && c->InRow() == site->At(2));
    for (auto* bar : {a.get(), b.get(), c.get()}) bar->DestroyWindow();
    site->DestroyWindow();
}

static void TestVisibility() {
    auto* site = NewSite(CBRS_ALIGN_TOP);
    auto a = NewBar(100, 20), b = NewBar(80, 30), c = NewBar(60, 24);
    for (auto* bar : {a.get(), b.get(), c.get()}) Dock(site, *bar);
    CHECK(site->Size().cy == 74);
    CHECK(site->ShowPane(b.get(), FALSE, FALSE, FALSE));
    CHECK(!b->InRow()->m_bVisible && !b->InRow()->GetVisibleCount() && site->Size().cy == 44 && c->Place().top == 20);
    // Rows on both sides of a hidden one are neighbors, and a hidden row takes no part in the size.
    CHECK(b->InRow()->CalcFixedLayout(FALSE, TRUE).cy == 0 && site->ResizeRow(b->InRow(), 40, TRUE) == 0);
    CHECK(b->InRow()->m_nRowHeight == 40 && site->Size().cy == 44);
    CHECK(site->ShowPane(b.get(), TRUE, FALSE, FALSE));
    CHECK(b->InRow()->m_bVisible && site->Size().cy > 44 && c->Place().top > 44);
    CHECK(!site->ShowPane(nullptr, TRUE, FALSE, FALSE));
    site->ShowPane(c.get(), FALSE, FALSE, FALSE);
    const int height = site->Size().cy;
    c->UndockPane(FALSE);
    CHECK(site->Rows() == 2 && site->Size().cy == height);
    for (auto* bar : {a.get(), b.get(), c.get()}) bar->DestroyWindow();
    site->DestroyWindow();
}

static void TestSqueezing() {
    auto* site = NewSite(CBRS_ALIGN_TOP);
    auto a = NewBar(100, 20), b = NewBar(100, 20);
    Dock(site, *a);
    CHECK(site->DockPaneLeftOf(b.get(), a.get()));
    site->MovePane(a.get(), 0, CPoint(200, 0));
    CHECK(b->Place().left == 0 && a->Place() == CRect(300, 0, 400, 20));
    site->FixupVirtualRects();
    const auto resize = [&](int width) {
        CRect area(0, 0, width, site->Size().cy);
        site->RepositionPanes(area);
        site->ResizeDockSite(width, site->Size().cy);
    };
    resize(250);
    CHECK(b->Place() == CRect(0, 0, 100, 20) && a->Place() == CRect(150, 0, 250, 20));
    // The virtual rectangle remembers where the bar belongs.
    CRect home;
    a->GetVirtualRect(home);   // on the screen
    site->ScreenToClient(home);
    CHECK(home.left == 300 && home.right == 400);
    resize(600);
    a->InRow()->FixupVirtualRects(true);   // back to the virtual rectangles
    CHECK(a->Place() == CRect(300, 0, 400, 20));
    // Extra space of a row belongs to its thickness.
    a->InRow()->SetExtra(8, AFX_ROW_ALIGN_TOP);
    CHECK(a->InRow()->GetExtraSpace() == 8 && a->InRow()->GetMaxPaneSize() == 28);
    CHECK(a->InRow()->GetAvailableLength() == 400);
    for (auto* bar : {a.get(), b.get()}) bar->DestroyWindow();
    site->DestroyWindow();
}

static void TestPoints() {
    const CRect rect(0, 0, 100, 100);
    auto* site = NewSite(CBRS_ALIGN_BOTTOM);
    CHECK(site->GetDockSiteID() == AFX_IDW_DOCKBAR_BOTTOM);
    auto a = NewBar(100, 20);
    Dock(site, *a);
    CRect screen;
    a->GetWindowRect(screen);
    CHECK(site->PaneFromPoint(screen.CenterPoint()) == a.get() && !site->PaneFromPoint(screen.BottomRight() + CPoint(50, 50)));
    CHECK(site->CanAcceptPane(a.get()) && !site->CanAcceptPane(nullptr) && !site->IsDragMode());
    site->SendMessage(WM_COMMAND, 77);
    a->GetOwner()->SendMessage(WM_COMMAND, 78);
    CHECK(frame->command == 78);
    a->DestroyWindow();
    site->DestroyWindow();
}

int main() {
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0);
    AfxOleInit();
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&controls);
    app.SetRegistryKey(L"OpenMFC probes");
    frame = new Frame;
    CHECK(frame->Create(nullptr, L"Dock site", WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 600, 400)));
    app.m_pMainWnd = frame;
    TestDocking();
    TestMoving(true);
    TestMoving(false);
    TestVisibility();
    TestSqueezing();
    TestPoints();
    if (failures) printf("%d dock site checks failed\n", failures);
    else puts("Dock site checks passed");
    fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
