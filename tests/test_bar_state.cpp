// CDockState and the bar state of a frame: saving and loading in the profile
// and in an archive, hidden and floating bars and another screen size. Runs
// against either library.
#include <afxwin.h>
#include <afxadv.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>

#include <cstdio>
#include <map>
#include <string>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

// The profile is kept in memory.
class App : public CWinApp {
public:
    UINT GetProfileInt(LPCWSTR section, LPCWSTR entry, int value) override {
        const auto found = values.find({section, entry});
        return found == values.end() ? value : found->second;
    }
    BOOL WriteProfileInt(LPCWSTR section, LPCWSTR entry, int value) override {
        values[{section, entry}] = value;
        return TRUE;
    }
    BOOL WriteProfileString(LPCWSTR section, LPCWSTR entry, LPCWSTR) override {
        if (entry) return TRUE;
        for (auto i = values.begin(); i != values.end();) i = i->first.first == section ? values.erase(i) : std::next(i);
        return TRUE;
    }
    int At(LPCWSTR section, LPCWSTR entry) const {
        const auto found = values.find({section, entry});
        return found == values.end() ? -9999 : found->second;
    }
    std::map<std::pair<std::wstring, std::wstring>, int> values;
} app;

class State : public CDockState {
public:
    using CDockState::m_bScaling;
    using CDockState::m_dwVersion;
    using CDockState::m_rectClip;
    using CDockState::m_rectDevice;
    CControlBarInfo& Info(int index) { return *static_cast<CControlBarInfo*>(m_arrBarInfo[index]); }
    int Count() const { return static_cast<int>(m_arrBarInfo.GetSize()); }
    CControlBarInfo& Add(UINT id, CPoint position) {
        auto* info = new CControlBarInfo;
        info->m_nBarID = id;
        info->m_bVisible = info->m_bHorz = TRUE;
        info->m_pointPos = position;
        m_arrBarInfo.Add(info);
        return *info;
    }
};

CSize Screen() { return CSize(::GetSystemMetrics(SM_CXVIRTUALSCREEN), ::GetSystemMetrics(SM_CYVIRTUALSCREEN)); }

void Scaling() {
    State state;
    CHECK(state.GetVersion() == 2 && !state.m_bScaling && state.GetScreenSize() == Screen());
    CHECK(state.m_rectDevice.Size() == Screen());
    CHECK(state.m_rectClip.TopLeft() == state.m_rectDevice.TopLeft());
    CHECK(state.m_rectClip.right < state.m_rectDevice.right && state.m_rectClip.bottom < state.m_rectDevice.bottom);

    CSize size = Screen();
    state.SetScreenSize(size);
    CHECK(!state.m_bScaling);
    CPoint point(100, 60);
    state.ScalePoint(point);
    CHECK(point == CPoint(100, 60));
    point = CPoint(100000, 100000);
    state.ScalePoint(point);
    CHECK(point == state.m_rectClip.BottomRight());

    size = CSize(size.cx * 2, size.cy * 4);
    state.SetScreenSize(size);
    CHECK(state.m_bScaling && state.GetScreenSize() == Screen());
    point = CPoint(200, 200);
    state.ScalePoint(point);
    CHECK(point == CPoint(100, 50));

    // A rectangle keeps its size and stays on the screen.
    state.m_rectDevice = CRect(0, 0, 1000, 800);
    state.m_rectClip = CRect(10, 20, 900, 700);
    size = CSize(500, 400);
    state.SetScreenSize(size);
    CRect rect(100, 50, 150, 70);
    state.ScaleRectPos(rect);
    CHECK(rect == CRect(200, 100, 250, 120));
    rect = CRect(480, 390, 580, 400);
    state.ScaleRectPos(rect);
    CHECK(rect == CRect(900, 700, 1000, 710));
    rect = CRect(-300, -5, -200, 15);
    state.ScaleRectPos(rect);
    CHECK(rect == CRect(10, 20, 110, 40));
}

void Profile() {
    app.values.clear();
    State state;
    state.Add(100, CPoint(30, 50)).m_bVisible = FALSE;
    state.Add(101, CPoint(-1, -1)).m_bDockBar = TRUE;    // An empty dock bar needs no entry.
    state.Add(102, CPoint(7, 9));
    state.SaveState(L"P");
    CHECK(app.At(L"P-Summary", L"Bars") == 2);
    CHECK(app.At(L"P-Summary", L"ScreenCX") == Screen().cx && app.At(L"P-Summary", L"ScreenCY") == Screen().cy);
    CHECK(app.At(L"P-Bar0", L"BarID") == 100 && app.At(L"P-Bar0", L"Visible") == 0);
    CHECK(app.At(L"P-Bar1", L"BarID") == 102 && app.At(L"P-Bar1", L"XPos") == 7);

    State loaded;
    loaded.Add(5, CPoint(0, 0));
    loaded.LoadState(L"P");
    CHECK(loaded.Count() == 2 && !loaded.m_bScaling);
    CHECK(loaded.Info(0).m_nBarID == 100 && !loaded.Info(0).m_bVisible && loaded.Info(0).m_pointPos == CPoint(30, 50));
    CHECK(loaded.Info(1).m_nBarID == 102 && loaded.Info(1).m_bVisible);

    app.values[{L"P-Summary", L"ScreenCX"}] = Screen().cx * 2;
    loaded.LoadState(L"P");
    CHECK(loaded.m_bScaling && loaded.Info(0).m_pointPos == CPoint(15, 50));
    loaded.LoadState(L"Unknown");
    CHECK(loaded.Count() == 0);
}

void Archive() {
    for (DWORD version : {1u, 2u}) {
        State state;
        state.m_dwVersion = version;
        state.Add(100, CPoint(30, 50)).m_nMRUWidth = 77;
        state.Add(102, CPoint(7, 9)).m_arrBarID.Add(3);
        CMemFile file;
        {
            CArchive archive(&file, CArchive::store);
            state.Serialize(archive);
        }
        file.SeekToBegin();
        CArchive archive(&file, CArchive::load);
        State loaded;
        loaded.Add(5, CPoint(0, 0));
        loaded.Serialize(archive);
        CHECK(loaded.Count() == 2 && loaded.GetVersion() == 2);
        CHECK(loaded.Info(0).m_nBarID == 100 && loaded.Info(0).m_pointPos == CPoint(30, 50));
        CHECK(loaded.Info(0).m_nMRUWidth == (version > 1 ? 77u : 32767u));
        CHECK(loaded.Info(1).m_arrBarID.GetSize() == 1 && loaded.Info(1).m_arrBarID[0] == 3);
    }

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        State state;
        state.Add(100, CPoint(30, 50));
        CDockState* pointer = &state;
        archive << pointer;
    }
    file.SeekToBegin();
    {
        CArchive archive(&file, CArchive::load);
        CDockState* pointer = nullptr;
        archive >> pointer;
        CHECK(pointer && pointer->m_arrBarInfo.GetSize() == 1);
        delete pointer;
    }
    // A file that ends too early.
    file.SetLength(file.GetLength() - 10);
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    bool thrown = false;
    try {
        CDockState* pointer = nullptr;
        archive >> pointer;
    } catch (CArchiveException* exception) {
        thrown = exception->m_cause == CArchiveException::endOfFile;
        exception->Delete();
    }
    archive.Abort();
    CHECK(thrown);
}

class ToolBar : public CToolBar {
public:
    void Make(CFrameWnd& frame, UINT id, int buttons) {
        static const UINT ids[] = {100, 101, ID_SEPARATOR, 102, 103, 104, ID_SEPARATOR, 105, 106, 107};
        const DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_SIZE_DYNAMIC;
        CHECK(CreateEx(&frame, TBSTYLE_FLAT, style, CRect(6, 1, 6, 1), id));
        CBitmap images;
        CHECK(images.CreateBitmap(16 * 8, 15, 1, 1, nullptr));
        CHECK(SetBitmap(static_cast<HBITMAP>(images.Detach())));
        CHECK(SetButtons(ids, buttons));
        EnableDocking(CBRS_ALIGN_ANY);
        frame.DockControlBar(this);
    }
    UINT Dock() const { return m_pDockBar ? m_pDockBar->GetDlgCtrlID() : 0; }
    CRect Rect() const {
        CRect rect;
        GetWindowRect(&rect);
        return rect;
    }
    CPoint FramePosition() const {
        CRect rect;
        GetParentFrame()->GetWindowRect(&rect);
        return rect.TopLeft();
    }
};

class Frame : public CFrameWnd {
public:
    void PostNcDestroy() override {}
};

void BarState() {
    app.values.clear();
    Frame frame;
    CHECK(frame.Create(nullptr, L"state", WS_OVERLAPPEDWINDOW, CRect(60, 60, 760, 560)));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    ToolBar bars[4];
    for (int i = 0; i < 4; ++i) bars[i].Make(frame, 400 + i, i == 2 ? 10 : 5);
    frame.ShowWindow(SW_SHOWNOACTIVATE);
    frame.DockControlBar(&bars[1], AFX_IDW_DOCKBAR_LEFT);
    frame.FloatControlBar(&bars[2], CPoint(240, 220));
    frame.ShowControlBar(&bars[3], FALSE, FALSE);
    frame.RecalcLayout();

    CRect saved[4];
    for (int i = 0; i < 4; ++i) saved[i] = bars[i].Rect();
    const CPoint framePosition = bars[2].FramePosition();
    frame.SaveBarState(L"S");
    CDockState kept;
    frame.GetDockState(kept);

    auto shuffle = [&] {
        frame.DockControlBar(&bars[0], AFX_IDW_DOCKBAR_BOTTOM);
        frame.DockControlBar(&bars[1]);
        frame.DockControlBar(&bars[2], AFX_IDW_DOCKBAR_RIGHT);
        frame.ShowControlBar(&bars[3], TRUE, FALSE);
        frame.RecalcLayout();
    };
    auto restored = [&] {
        frame.RecalcLayout();
        return bars[0].Dock() == AFX_IDW_DOCKBAR_TOP && bars[0].Rect() == saved[0] &&
            bars[1].Dock() == AFX_IDW_DOCKBAR_LEFT && bars[1].Rect() == saved[1] &&
            bars[2].IsFloating() && bars[2].FramePosition() == framePosition && bars[2].Rect() == saved[2] &&
            !bars[3].IsVisible() && bars[3].Dock() == AFX_IDW_DOCKBAR_TOP;
    };
    shuffle();
    CHECK(!restored());
    frame.LoadBarState(L"S");
    CHECK(restored());
    shuffle();
    frame.SetDockState(kept);
    CHECK(restored());
    // The user can resize a floating toolbar also after loading.
    CHECK(!(bars[2].GetParentFrame()->GetStyle() & MFS_MOVEFRAME));

    // Saved on a screen that was twice as large.
    app.values[{L"S-Summary", L"ScreenCX"}] = Screen().cx * 2;
    app.values[{L"S-Summary", L"ScreenCY"}] = Screen().cy * 2;
    frame.LoadBarState(L"S");
    frame.RecalcLayout();
    const CPoint scaled = bars[2].FramePosition();
    CHECK(bars[2].IsFloating() && scaled.x < framePosition.x && scaled.y < framePosition.y);

    // A double click on a bar that has not floated yet uses its place in the dock bar.
    const CRect docked = bars[0].Rect();
    bars[0].m_pDockContext->ToggleDocking();
    const CPoint first = bars[0].FramePosition();
    CHECK(bars[0].IsFloating() && first.x >= docked.left && first.x < docked.right);
    CHECK(first.y >= docked.top && first.y < docked.bottom);
    bars[0].m_pDockContext->ToggleDocking();
    CHECK(!bars[0].IsFloating());

    for (auto& bar : bars) bar.DestroyWindow();
    frame.DestroyWindow();
}
}  // namespace

int main() {
    ::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(::AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    Scaling();
    Profile();
    Archive();
    BarState();
    std::puts("bar state tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
