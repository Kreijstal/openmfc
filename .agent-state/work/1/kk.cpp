// CPane: sizes, docking, floating, dragging, the pane menu and the saved state.
// Runs with OpenMFC and with Microsoft's DLL.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <shlwapi.h>
#include <stdio.h>
#include <string>

namespace {
int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #condition); } } while (0)

constexpr wchar_t settingsKey[] = L"Software\\OpenMfcPaneTest";
const std::wstring profile = std::wstring(settingsKey) + L"\\State\\";

class Pane : public CPane {
public:
    CSize wanted{100, 24};
    std::string calls;
    BOOL allowDock = TRUE, allowFloat = TRUE;
    int menuItems = 0;
    UINT dockItemState = 0, floatItemState = 0;

    using CPane::EnterDragMode;
    using CPane::m_bCaptured;
    using CPane::m_nID;
    using CPane::m_rectVirtual;

    BOOL Make(CWnd& parent, UINT id, DWORD extra = 0) {
        return Create(nullptr, WS_CHILD | WS_VISIBLE | CBRS_TOP | extra, CRect(0, 0, 100, 24), &parent, id);
    }
    CSize CalcFixedLayout(BOOL, BOOL horizontal) override { return horizontal ? wanted : CSize(wanted.cy, wanted.cx); }
    BOOL OnBeforeDock(CBasePane** site, LPCRECT rect, AFX_DOCK_METHOD method) override {
        calls += "beforeDock ";
        return CPane::OnBeforeDock(site, rect, method) && allowDock;
    }
    BOOL Dock(CBasePane* site, LPCRECT rect, AFX_DOCK_METHOD method) override {
        calls += "dock ";
        return CPane::Dock(site, rect, method);
    }
    void PrepareToDock(CDockSite* site, AFX_DOCK_METHOD method) override {
        calls += "prepare ";
        CPane::PrepareToDock(site, method);
    }
    void OnAfterDock(CBasePane*, LPCRECT, AFX_DOCK_METHOD) override { calls += "afterDock "; }
    void OnBeforeChangeParent(CWnd* parent, BOOL delay) override {
        calls += "beforeParent ";
        CPane::OnBeforeChangeParent(parent, delay);
    }
    void OnAfterChangeParent(CWnd* parent) override {
        calls += "afterParent ";
        CPane::OnAfterChangeParent(parent);
    }
    BOOL OnBeforeFloat(CRect& rect, AFX_DOCK_METHOD method) override {
        calls += "beforeFloat ";
        return CPane::OnBeforeFloat(rect, method) && allowFloat;
    }
    void OnAfterFloat() override {
        calls += "afterFloat ";
        CPane::OnAfterFloat();
    }
    CPaneFrameWnd* CreateDefaultMiniframe(CRect rect) override {
        calls += "miniFrame ";
        return CPane::CreateDefaultMiniframe(rect);
    }
    void StoreRecentDockSiteInfo() override {
        calls += "recent ";
        CPane::StoreRecentDockSiteInfo();
    }
    BOOL OnBeforeShowPaneMenu(CMenu& menu) override {
        menuItems = menu.GetMenuItemCount();
        floatItemState = menu.GetMenuState(0, MF_BYPOSITION);
        dockItemState = menu.GetMenuState(1, MF_BYPOSITION);
        return FALSE;
    }
    CSize Size() const {
        CRect rect;
        GetWindowRect(rect);
        return rect.Size();
    }
    CRect Bounds() const {
        CRect rect;
        GetWindowRect(rect);
        ::MapWindowPoints(nullptr, ::GetParent(m_hWnd), reinterpret_cast<POINT*>(&rect), 2);
        return rect;
    }
};

class Frame : public CFrameWndEx {
public:
    using CFrameWndEx::m_dockManager;
    CDockSite* Site(DWORD alignment) { return m_dockManager.FindDockSite(alignment, TRUE); }
};

class App : public CWinAppEx {
public:
    BOOL InitInstance() override {
        CWinAppEx::InitInstance();
        SetRegistryKey(L"OpenMfcPaneTest");
        InitContextMenuManager();
        return TRUE;
    }
} app;

template<class Function> bool Throws(Function function) {
    try {
        function();
    } catch (CException* error) {
        error->Delete();
        return true;
    }
    return false;
}

void Pump() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
    }
}

void CheckValues() {
    Pane pane;
    CHECK(pane.m_cxLeftBorder == 6 && pane.m_cxRightBorder == 6 && pane.m_cyTopBorder == 2 && pane.m_cyBottomBorder == 2);
    CHECK(pane.m_cxDefaultGap == 2 && pane.m_nMRUWidth == 32767 && pane.m_nCount == 0 && !pane.m_pData);
    CHECK(pane.m_bFirstInGroup && pane.m_bLastInGroup && pane.m_bActiveInGroup);
    CSize smallest;
    pane.GetMinSize(smallest);
    CHECK(smallest == CSize(1, 1));

    pane.SetBorders(1, 2, 3, 4);
    CHECK(pane.GetBorders() == CRect(1, 2, 3, 4));
    CRect inside(0, 0, 100, 50);
    pane.CalcInsideRect(inside, TRUE);
    CHECK(inside == CRect(1, 2, 97, 46));
    pane.SetPaneStyle(CBRS_GRIPPER | CBRS_BORDER_ANY);
    inside.SetRect(0, 0, 100, 50);
    pane.CalcInsideRect(inside, TRUE);
    CHECK(inside == CRect(9, 3, 96, 45));
    inside.SetRect(0, 0, 100, 50);
    pane.CalcInsideRect(inside, FALSE);
    CHECK(inside == CRect(3, 9, 95, 46));
    pane.SetPaneStyle(CBRS_GRIPPER | CBRS_FLOATING);
    inside.SetRect(0, 0, 100, 50);
    pane.CalcInsideRect(inside, TRUE);
    CHECK(inside == CRect(1, 2, 97, 46));

    CHECK(pane.AllocElements(3, 8) && pane.m_nCount == 3 && pane.m_pData);
    CHECK(Throws([&] { pane.AllocElements(-1, 8); }) && Throws([&] { pane.AllocElements(5, 0); }));
    CHECK(pane.m_nCount == 3);
    CHECK(pane.AllocElements(0, 8) && pane.m_nCount == 0 && !pane.m_pData);
}

void CheckGeometry(Pane& pane) {
    pane.SetVirtualRect(CRect(3, 4, 50, 60), FALSE);
    pane.UpdateVirtualRect(CPoint(10, 20));
    CHECK(pane.m_rectVirtual == CRect(13, 24, 60, 80));
    pane.UpdateVirtualRect(CSize(33, 44));
    CHECK(pane.m_rectVirtual == CRect(pane.Bounds().TopLeft(), CSize(33, 44)));
    pane.UpdateVirtualRect();
    CHECK(pane.m_rectVirtual == CRect(pane.Bounds().TopLeft(), pane.wanted));

    const CPoint start = pane.Bounds().TopLeft();
    CHECK(!pane.MoveByAlignment(CBRS_ALIGN_LEFT, 7) && pane.Bounds().TopLeft() == start + CSize(7, 0));
    CHECK(!pane.MoveByAlignment(CBRS_ALIGN_BOTTOM, 5) && pane.Bounds().TopLeft() == start + CSize(7, 5));
    CHECK(pane.m_rectVirtual.TopLeft() == start + CSize(7, 5));

    pane.SetMinSize(CSize(30, 10));
    CHECK(pane.CalcAvailableSize(CRect(0, 0, 200, 100)) == CSize(100, 76));
    CHECK(pane.CalcAvailableSize(CRect(0, 0, 5, 3)) == CSize(-70, -14));
    CHECK(pane.GetAvailableExpandSize() == 0 && pane.GetAvailableStretchSize() == 70);

    HDWP positions = nullptr;
    CHECK(pane.StretchPaneDeferWndPos(-20, positions) == -20 && pane.Size() == CSize(80, 24));
    CHECK(pane.GetAvailableExpandSize() == 20);
    CHECK(pane.StretchPaneDeferWndPos(1000, positions) == 20 && pane.Size() == CSize(100, 24));
    CHECK(pane.StretchPaneDeferWndPos(5, positions) == 0);
    CHECK(pane.StretchPaneDeferWndPos(-1000, positions) == -70 && pane.Size() == CSize(30, 24));

    // Screen coordinates. A pane that would be too small keeps an edge.
    CRect now;
    pane.GetWindowRect(now);
    CHECK(pane.MovePane(CRect(now.TopLeft(), CSize(60, 30)), FALSE, positions) == CSize(30, 6));
    CHECK(pane.Size() == CSize(60, 30));
    CHECK(pane.MovePane(CRect(now.TopLeft(), CSize(10, 30)), FALSE, positions) == CSize(30, 0));
    CHECK(pane.Size() == CSize(30, 30));
    CHECK(pane.MovePane(CRect(now.TopLeft(), CSize(10, 5)), TRUE, positions) == CSize(-20, -25));
    CHECK(pane.Size() == CSize(10, 5));
}

void CheckDocking(Frame& frame, Pane& pane) {
    CDockSite *top = frame.Site(CBRS_ALIGN_TOP), *left = frame.Site(CBRS_ALIGN_LEFT);
    CHECK(top && left);
    pane.EnableDocking(CBRS_ALIGN_LEFT);
    CHECK(!pane.DockPane(top, nullptr, DM_RECT) && !pane.GetParentDockSite());
    pane.EnableDocking(CBRS_ALIGN_ANY);
    pane.allowDock = FALSE;
    pane.calls.clear();
    CHECK(!pane.DockPane(top, nullptr, DM_RECT) && pane.calls == "beforeDock ");
    pane.allowDock = TRUE;

    pane.calls.clear();
    CHECK(pane.DockPane(top, nullptr, DM_RECT));
    CHECK(pane.calls == "beforeDock dock prepare beforeParent afterParent afterDock ");
    CHECK(pane.GetParentDockSite() == top && pane.GetDockSiteRow() && ::GetParent(pane.m_hWnd) == top->m_hWnd);
    CHECK(pane.IsHorizontal() && !pane.IsFloating() && (pane.GetPaneStyle() & CBRS_BORDER_ANY) == CBRS_BORDER_ANY);
    CHECK(pane.Size() == CSize(100, 24));

    pane.UndockPane(TRUE);
    CHECK(!pane.GetDockSiteRow());
    CHECK(pane.DockPane(left, nullptr, DM_RECT));
    CHECK(pane.GetParentDockSite() == left && !pane.IsHorizontal() && pane.Size() == CSize(24, 100));
    pane.UndockPane(TRUE);
    CHECK(pane.DockPane(top, nullptr, DM_RECT));
}

void CheckFloating(Frame& frame, Pane& pane) {
    CDockSite* top = frame.Site(CBRS_ALIGN_TOP);
    const CRect place(300, 300, 450, 360);
    pane.SetControlBarStyle(0);
    CHECK(!pane.FloatPane(place) && !pane.IsFloating());
    pane.SetControlBarStyle(AFX_DEFAULT_PANE_STYLE);
    pane.allowFloat = FALSE;
    CHECK(!pane.FloatPane(place) && !pane.IsFloating());
    pane.allowFloat = TRUE;

    pane.calls.clear();
    CHECK(pane.FloatPane(place, DM_STANDARD));
    CHECK(pane.calls == "beforeFloat miniFrame recent beforeParent afterParent afterFloat ");
    CPaneFrameWnd* mini = pane.GetParentMiniFrame();
    CHECK(mini && mini->IsWindowVisible() && pane.IsFloating());
    CHECK(!pane.GetParentDockSite() && !pane.GetDockSiteRow() && pane.GetDockSiteFrameWnd() == &frame);
    CHECK((pane.GetPaneStyle() & CBRS_FLOATING) && pane.Size() == CSize(100, 24));
    CHECK(pane.m_recentDockInfo.m_pRecentDockBar == top);
    CHECK(pane.FloatPane(CRect(0, 0, 50, 50)) && pane.GetParentMiniFrame() == mini);
    CHECK(pane.OnShowControlBarMenu(CPoint(10, 10)) == FALSE && pane.menuItems == 5);
    CHECK((pane.floatItemState & MF_CHECKED) && !(pane.dockItemState & (MF_CHECKED | MF_GRAYED)));

    pane.OnPressCloseButton();
    CHECK(!pane.IsWindowVisible() && pane.m_hWnd);
    pane.ShowPane(TRUE, FALSE, TRUE);
    CHECK(pane.IsWindowVisible());

    // The pane is the target itself when it returns to the last site.
    CHECK(pane.DockPane(&pane, nullptr, DM_DBL_CLICK));
    CHECK(pane.GetParentDockSite() == top && pane.GetDockSiteRow() && !(pane.GetPaneStyle() & CBRS_FLOATING));
    CHECK(pane.OnShowControlBarMenu(CPoint(10, 10)) == FALSE);
    CHECK(!(pane.floatItemState & (MF_CHECKED | MF_GRAYED)) && (pane.dockItemState & MF_CHECKED));
}

void CheckDragMode(Pane& pane) {
    pane.SetDockingMode(DT_STANDARD);
    CHECK(!pane.IsDragMode());
    for (UINT message : {UINT(WM_CANCELMODE), UINT(WM_CHAR), UINT(WM_LBUTTONUP)}) {
        pane.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(4, 5)); printf("at 258\n");
        CHECK(pane.IsDragMode() && pane.m_bCaptured && ::GetCapture() == pane.m_hWnd); printf("at 259\n");
        pane.SendMessage(message, message == WM_CHAR ? VK_ESCAPE : 0, 0); printf("at 260\n");
        CHECK(!pane.IsDragMode() && !pane.m_bCaptured && ::GetCapture() != pane.m_hWnd); printf("at 261\n");
        CHECK(pane.GetDockSiteRow() != nullptr); printf("at 262\n");
    }
    pane.SetControlBarStyle(0); printf("at 264\n");
    pane.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(4, 5)); printf("at 265\n");
    CHECK(!pane.IsDragMode()); printf("at 266\n");
    pane.SetControlBarStyle(AFX_DEFAULT_PANE_STYLE); printf("at 267\n");
}

void CheckState(Frame& frame, Pane& pane) {
    pane.m_nMRUWidth = 321; printf("at 271\n");
    pane.m_recentDockInfo.m_rectRecentFloatingRect = CRect(11, 22, 133, 144); printf("at 272\n");
    CHECK(pane.SaveState(profile.c_str(), 7)); printf("at 273\n");

    Pane other; printf("at 275\n");
    CHECK(other.Make(frame, 201)); printf("at 276\n");
    CHECK(!other.LoadState((profile + L"Missing\\").c_str(), 7)); printf("at 277\n");
    CHECK(other.LoadState(profile.c_str(), 7) && other.IsRestoredFromRegistry()); printf("at 278\n");
    CHECK(other.m_nID == pane.m_nID && other.m_nMRUWidth == 321 && !other.m_bRecentFloatingState); printf("at 279\n");
    CHECK(other.m_recentDockInfo.m_rectRecentFloatingRect == CRect(11, 22, 133, 144)); printf("at 280\n");
    CHECK(other.m_recentDockInfo.m_dwRecentAlignmentToFrame == CBRS_ALIGN_TOP); printf("at 281\n");
    CHECK(other.m_rectSavedDockedRect == pane.Bounds()); printf("at 282\n");
    CHECK(other.m_recentDockInfo.m_recentSliderInfo.m_rectDockedRect == pane.Bounds()); printf("at 283\n");

    Pane copy; printf("at 285\n");
    pane.SetMinSize(CSize(12, 13)); printf("at 286\n");
    copy.CopyState(&pane); printf("at 287\n");
    CSize smallest; printf("at 288\n");
    copy.GetMinSize(smallest); printf("at 289\n");
    CHECK(smallest == CSize(12, 13) && copy.GetPaneStyle() == pane.GetPaneStyle()); printf("at 290\n");
    CHECK(copy.m_recentDockInfo.m_rectRecentFloatingRect == CRect(11, 22, 133, 144)); printf("at 291\n");

    CString name; printf("at 293\n");
    pane.SetWindowText(L"Name of the pane"); printf("at 294\n");
    pane.GetPaneName(name); printf("at 295\n");
    CHECK(name == L"Name of the pane"); printf("at 296\n");
    CHECK(!pane.CanBeTabbedDocument() && !pane.IsTabbed()); printf("at 297\n");
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0); printf("at 302\n");
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1; printf("at 303\n");
    ::SHDeleteKeyW(HKEY_CURRENT_USER, settingsKey); printf("at 304\n");
    app.InitInstance(); printf("at 305\n");
    CheckValues(); printf("at 306\n");
    {
        Frame frame; printf("at 308\n");
        CHECK(frame.Create(nullptr, L"Pane test", WS_OVERLAPPEDWINDOW, CRect(20, 20, 820, 620))); printf("at 309\n");
        frame.EnableDocking(CBRS_ALIGN_ANY); printf("at 310\n");
        frame.ShowWindow(SW_SHOWNOACTIVATE); printf("at 311\n");
        Pane single, pane; printf("at 312\n");
        CHECK(single.Make(frame, 100) && single.m_nID == 100); printf("at 313\n");
        CheckGeometry(single); printf("at 314\n");
        single.DestroyWindow(); printf("at 315\n");

        CHECK(pane.Make(frame, 101, CBRS_GRIPPER)); printf("at 317\n");
        CheckDocking(frame, pane); printf("at 318\n");
        CheckFloating(frame, pane); printf("at 319\n");
        CheckDragMode(pane); printf("at 320\n");
        CheckState(frame, pane); printf("at 321\n");
        Pump(); printf("at 322\n");
        CHECK(pane.FloatPane(CRect(300, 300, 450, 360), DM_STANDARD)); printf("at 323\n");
        const HWND mini = pane.GetParentMiniFrame()->m_hWnd; printf("at 324\n");
        pane.DestroyWindow(); printf("at 325\n");
        Pump(); printf("at 326\n");
        CHECK(!::IsWindow(mini)); printf("at 327\n");
        frame.DestroyWindow(); printf("at 328\n");
    }
    ::SHDeleteKeyW(HKEY_CURRENT_USER, settingsKey); printf("at 330\n");
    ::RegDeleteKeyW(HKEY_CURRENT_USER, L"Software\\OpenMfcPaneTest"); printf("at 331\n");
    if (failures) printf("%d checks failed\n", failures);
    else puts("Pane docking tests passed"); printf("at 333\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0); printf("at 334\n");
}
