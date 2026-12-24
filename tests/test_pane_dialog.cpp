// Panes with a dialog template, panes around another window, and the strips
// with the buttons of hidden panes.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxpanedialog.h>
#include <afxdockablepaneadapter.h>
#include <afxautohidedocksite.h>
#include <afxautohidebar.h>
#include <afxdockingpanesrow.h>
#include <afxtabbedpane.h>
#include <cstdio>
#include <initializer_list>
#include <string>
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

struct Frame : CFrameWndEx {
    void PostNcDestroy() override {}
};
static Frame frame;

constexpr UINT comboId = 501, buttonId = 502;

// A module with dialog templates, made from a copy of this program.
class Resources {
public:
    Resources() {
        wchar_t program[MAX_PATH], folder[MAX_PATH], name[MAX_PATH];
        ::GetModuleFileNameW(nullptr, program, MAX_PATH);
        ::GetTempPathW(MAX_PATH, folder);
        ::GetTempFileNameW(folder, L"dlg", 0, name);
        path_ = name;
        ::CopyFileW(program, name, FALSE);
        const HANDLE update = ::BeginUpdateResourceW(name, FALSE);

        Dword(WS_CHILD | WS_VISIBLE);
        Dword(0);
        for (WORD value : {2, 0, 0, 120, 90, 0, 0}) Word(value);   // two controls, the place, no menu, no class
        Text(L"Title of the dialog");
        Control(CBS_DROPDOWNLIST | WS_TABSTOP, 5, 5, 60, 60, comboId, 0x85, L"");
        Control(BS_PUSHBUTTON | WS_TABSTOP, 5, 40, 60, 14, buttonId, 0x80, L"Button");
        const DWORD size = static_cast<DWORD>(data_.size() * sizeof(WORD));
        CHECK(::UpdateResourceW(update, RT_DIALOG, MAKEINTRESOURCEW(101), 0, data_.data(), size));
        CHECK(::UpdateResourceW(update, RT_DIALOG, L"NAMED", 0, data_.data(), size));

        // Two lines for the combo box.
        std::vector<BYTE> lines;
        const auto word = [&lines](WORD value) { lines.push_back(LOBYTE(value)); lines.push_back(HIBYTE(value)); };
        for (const char* text : {"one", "two"}) {
            word(comboId);
            word(0x403);
            word(4);
            word(0);
            for (int i = 0; i < 4; ++i) lines.push_back(static_cast<BYTE>(text[i]));
        }
        word(0);
        CHECK(::UpdateResourceW(update, MAKEINTRESOURCEW(240) /* RT_DLGINIT */, MAKEINTRESOURCEW(101), 0,
            lines.data(), static_cast<DWORD>(lines.size())));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module_ = ::LoadLibraryExW(name, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        CHECK(module_ != nullptr);
        previous_ = AfxGetResourceHandle();
        AfxSetResourceHandle(module_);
    }
    ~Resources() {
        AfxSetResourceHandle(previous_);
        ::FreeLibrary(module_);
        ::DeleteFileW(path_.c_str());
    }

private:
    void Word(WORD value) { data_.push_back(value); }
    void Dword(DWORD value) { Word(LOWORD(value)); Word(HIWORD(value)); }
    void Text(const wchar_t* text) {
        while (*text) Word(*text++);
        Word(0);
    }
    void Control(DWORD style, WORD x, WORD y, WORD cx, WORD cy, UINT id, WORD kind, const wchar_t* text) {
        if (data_.size() % 2) Word(0);
        Dword(style | WS_CHILD | WS_VISIBLE);
        Dword(0);
        for (WORD value : {x, y, cx, cy, static_cast<WORD>(id), static_cast<WORD>(0xffff), kind}) Word(value);
        Text(text);
        Word(0);
    }

    std::vector<WORD> data_;
    std::wstring path_;
    HMODULE module_ = nullptr;
    HINSTANCE previous_ = nullptr;
};

struct Dialog : CPaneDialog {
    using CBasePane::m_dwControlBarStyle;
    using CPane::m_sizeMin;
    int hit = HTNOWHERE, doubleClicks = 0, toWindow = 0, fromWindow = 0;
    int HitTest(CPoint, BOOL) override { return hit; }
    void OnProcessDblClk() override { ++doubleClicks; }
    void DoDataExchange(CDataExchange* data) override { ++(data->m_bSaveAndValidate ? fromWindow : toWindow); }
    void PostNcDestroy() override {}
};

static void TestDialog() {
    const Resources resources;
    Dialog pane;
    CHECK(pane.CPaneDialog::Create(L"Pane", &frame, TRUE, 101, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI, 601));
    wchar_t type[16] = L"";
    ::GetClassNameW(pane, type, 16);
    CHECK(std::wstring(type) == L"#32770");
    CString title;
    pane.GetWindowText(title);
    CHECK(title == L"Pane" && pane.GetDlgCtrlID() == 601 && pane.GetParent() == &frame);
    CHECK((pane.GetStyle() & WS_CHILD) && pane.GetDlgItem(buttonId));
    CHECK(pane.SendDlgItemMessage(comboId, CB_GETCOUNT) == 2);
    CHECK(pane.toWindow == 1 && pane.fromWindow == 0);

    // The background.
    CRect client;
    pane.GetClientRect(client);
    CHECK(!client.IsRectEmpty());
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    CBitmap bitmap;
    BITMAPINFO info{{sizeof(BITMAPINFOHEADER), client.Width() + 5, client.Height() + 5, 1, 32}};
    void* bits = nullptr;
    bitmap.Attach(::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0));
    CBitmap* old = dc.SelectObject(&bitmap);
    constexpr COLORREF other = RGB(1, 2, 3);
    LOGBRUSH face{};
    afxGlobalData.brBtnFace.GetLogBrush(&face);
    const auto clear = [&dc, &client] { dc.FillSolidRect(0, 0, client.right + 5, client.bottom + 5, other); };
    clear();
    CHECK(pane.OnEraseBkgnd(&dc));
    CHECK(dc.GetPixel(0, 0) == face.lbColor && dc.GetPixel(client.right - 1, client.bottom - 1) == face.lbColor);
    CHECK(dc.GetPixel(client.right, client.bottom) == other);
    clear();
    CHECK(pane.OnPrintClient(&dc, PRF_CLIENT) == 0 && dc.GetPixel(0, 0) == other);
    CHECK(pane.OnPrintClient(&dc, PRF_CLIENT | PRF_ERASEBKGND) == 0 && dc.GetPixel(0, 0) == face.lbColor);
    dc.SelectObject(old);

    // The mouse belongs to the dialog, except at the caption.
    pane.hit = HTCLIENT;
    pane.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, MAKELPARAM(5, 5));
    CHECK(pane.doubleClicks == 0);
    pane.hit = HTCAPTION;
    pane.SendMessage(WM_LBUTTONDBLCLK, MK_LBUTTON, MAKELPARAM(5, 5));
    CHECK(pane.doubleClicks == 1);

    // A button without a handler.
    CWnd& button = *pane.GetDlgItem(buttonId);
    pane.OnUpdateCmdUI(&frame, FALSE);
    CHECK(button.IsWindowEnabled());
    pane.OnUpdateCmdUI(&frame, TRUE);
    CHECK(!button.IsWindowEnabled());

    // A pane of a fixed size keeps its least width.
    pane.m_sizeMin = CSize(80, 70);
    WINDOWPOS position{pane, nullptr, 1, 2, 10, 10, 0};
    pane.OnWindowPosChanging(&position);
    CHECK(position.cx == 10 && position.cy == 10);
    pane.m_dwControlBarStyle &= ~AFX_CBRS_RESIZE;
    pane.OnWindowPosChanging(&position);
    CHECK(position.cx == 80 && position.cy == 10);
    position.cx = 200;
    pane.OnWindowPosChanging(&position);
    CHECK(position.cx == 200 && position.x == 1 && position.y == 2 && position.flags == 0);

    BYTE anything[8]{};
    CHECK(pane.SetOccDialogInfo(reinterpret_cast<_AFX_OCC_DIALOG_INFO*>(anything)));
    CHECK(static_cast<void*>(pane.m_pOccDialogInfo) == anything);
    pane.SetOccDialogInfo(nullptr);
    pane.DestroyWindow();

    Dialog named;
    CHECK(named.CPaneDialog::Create(L"Named", &frame, FALSE, L"NAMED", WS_CHILD | WS_VISIBLE | CBRS_RIGHT, 602));
    CHECK(named.GetDlgItem(buttonId) && named.SendDlgItemMessage(comboId, CB_GETCOUNT) == 0);
    named.DestroyWindow();

    Dialog missing;
    CHECK(!missing.CPaneDialog::Create(L"Missing", &frame, TRUE, 999, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 603));
    CHECK(!missing.m_hWnd);
    bool thrown = false;
    try {
        missing.CPaneDialog::Create(L"No parent", nullptr, TRUE, 101, WS_CHILD | WS_VISIBLE | CBRS_LEFT, 604);
    } catch (CInvalidArgException* error) {
        error->Delete();
        thrown = true;
    }
    CHECK(thrown && !missing.m_hWnd);

    CObject* object = CPaneDialog::CreateObject();
    CHECK(object->GetRuntimeClass() == RUNTIME_CLASS(CPaneDialog) && object->IsKindOf(RUNTIME_CLASS(CDockablePane)));
    delete object;
}

struct Adapter : CDockablePaneAdapter {
    void PostNcDestroy() override {}
};

static void TestAdapter() {
    Adapter pane;
    CHECK(pane.m_dwEnabledAlignmentInitial == CBRS_ALIGN_ANY && pane.m_rectInitial == CRect(30, 30, 180, 180));
    CHECK(!pane.GetWrappedWnd());
    CHECK(pane.Create(L"Adapter", &frame, CRect(0, 0, 150, 160), TRUE, 701,
        WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));

    CWnd first, second;
    const auto type = AfxRegisterWndClass(0);
    CHECK(first.Create(type, L"First", WS_CHILD | WS_VISIBLE, CRect(1, 2, 30, 40), &frame, 77));
    CHECK(second.Create(type, L"Second", WS_CHILD | WS_VISIBLE, CRect(1, 2, 30, 40), &frame, 78));
    CHECK(pane.SetWrappedWnd(&first) && pane.GetWrappedWnd() == &first && first.GetParent() == &pane);
    CHECK(pane.SetWrappedWnd(&second) && pane.GetWrappedWnd() == &second && second.GetParent() == &pane);
    CHECK(first.GetParent() == &pane);   // it stays, but no longer follows the size

    pane.SetWindowPos(nullptr, 0, 0, 111, 122, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    CRect client, window;
    pane.GetClientRect(client);
    second.GetWindowRect(window);
    pane.ScreenToClient(window);
    CHECK(client.Width() == 111 && window == client);
    first.GetWindowRect(window);
    CHECK(window.Size() == CSize(29, 38));

    // The title is a part of the state.
    const wchar_t* key = L"Software\\OpenMFC tests\\Adapter\\";
    ::RegDeleteTreeW(HKEY_CURRENT_USER, key);
    CString title;
    CHECK(!pane.LoadState(key));
    CHECK(pane.SaveState(key));
    pane.SetWindowText(L"Other");
    CHECK(!pane.LoadState(key, 5));
    pane.GetWindowText(title);
    CHECK(title == L"Other");
    CHECK(pane.LoadState(key));
    pane.GetWindowText(title);
    CHECK(title == L"Adapter");
    CHECK(pane.LoadState(key, 701));   // the number of the window is the default
    pane.SetWindowText(L"With an ID");
    CHECK(pane.SaveState(key, 5, 6));
    HKEY saved = nullptr;
    CHECK(::RegOpenKeyExW(HKEY_CURRENT_USER, (std::wstring(key) + L"DockablePaneAdapter-56").c_str(), 0, KEY_READ, &saved) == ERROR_SUCCESS);
    wchar_t text[40] = L"";
    DWORD size = sizeof(text);
    CHECK(::RegQueryValueExW(saved, L"BarName", nullptr, nullptr, reinterpret_cast<BYTE*>(text), &size) == ERROR_SUCCESS);
    CHECK(std::wstring(text) == L"With an ID");
    if (saved) ::RegCloseKey(saved);
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMFC tests\\Adapter");
    pane.DestroyWindow();
}

struct Pane : CDockablePane {
    int number = 0;
    static std::vector<int> restored;   // the pane, and the first pane of its group or -1
    void UnSetAutoHideMode(CDockablePane* first) override {
        restored.push_back(number);
        restored.push_back(first ? static_cast<Pane*>(first)->number : -1);
        CDockablePane::UnSetAutoHideMode(first);
    }
};
std::vector<int> Pane::restored;

struct Site : CAutoHideDockSite {
    using CAutoHideDockSite::m_nExtraSpace;
    using CAutoHideDockSite::m_nOffsetLeft;
    using CAutoHideDockSite::m_nOffsetRight;
};

static Site* SiteAt(DWORD side) {
    for (CWnd* child = frame.GetWindow(GW_CHILD); child; child = child->GetNextWindow()) {
        if (child->IsKindOf(RUNTIME_CLASS(CAutoHideDockSite)) &&
            (static_cast<CBasePane*>(child)->GetCurrentAlignment() & CBRS_ALIGN_ANY) == side) return static_cast<Site*>(child);
    }
    return nullptr;
}

static CRect RectIn(const CWnd& window, const CWnd& parent) {
    CRect rect;
    window.GetWindowRect(rect);
    parent.ScreenToClient(rect);
    return rect;
}

static std::vector<CMFCAutoHideBar*> Bars(const Site& site) {
    std::vector<CMFCAutoHideBar*> bars;
    if (site.GetDockSiteRowsList().IsEmpty()) return bars;
    const auto& list = static_cast<const CDockingPanesRow*>(site.GetDockSiteRowsList().GetHead())->GetPaneList();
    for (POSITION pos = list.GetHeadPosition(); pos;) bars.push_back(static_cast<CMFCAutoHideBar*>(const_cast<CObject*>(list.GetNext(pos))));
    return bars;
}

static void TestAutoHideSites() {
    auto* panes = new Pane[7];
    const DWORD sides[]{CBRS_LEFT, CBRS_LEFT, CBRS_LEFT, CBRS_LEFT, CBRS_RIGHT, CBRS_TOP, CBRS_BOTTOM};
    for (int i = 0; i < 7; ++i) {
        panes[i].number = i;
        CString name;
        name.Format(L"Pane %d", i);
        CHECK(panes[i].Create(name, &frame, CRect(0, 0, 120, 120), TRUE, 801 + i,
            WS_CHILD | WS_VISIBLE | sides[i] | CBRS_FLOAT_MULTI));
        panes[i].EnableDocking(CBRS_ALIGN_ANY);
        if (i != 1 && i != 2) frame.DockPane(&panes[i]);
    }
    CDockablePane* group = nullptr;
    panes[1].AttachToTabWnd(&panes[0], DM_SHOW, TRUE, &group);
    panes[2].AttachToTabWnd(&panes[0], DM_SHOW, TRUE, &group);
    CHECK(group != nullptr);
    frame.RecalcLayout();

    Site& left = *SiteAt(CBRS_ALIGN_LEFT);
    CHECK(left.GetPaneList().IsEmpty() && !(left.GetStyle() & WS_VISIBLE));
    CHECK(!left.AllowShowOnPaneMenu() && Site::m_nExtraSpace == 2);
    CMFCAutoHideBar bar;
    CMFCToolBar toolbar;
    CHECK(left.CanAcceptPane(&bar) && !left.CanAcceptPane(&toolbar) && !left.CanAcceptPane(&panes[0]));

    // The three tabs have three bars, one after the other.
    if (group) group->ToggleAutoHide();
    panes[3].ToggleAutoHide();
    frame.RecalcLayout();
    CHECK(left.GetStyle() & WS_VISIBLE);
    CHECK(left.GetDockSiteRowsList().GetCount() == 1 && left.GetPaneList().GetCount() == 4);
    std::vector<CMFCAutoHideBar*> bars = Bars(left);
    CHECK(bars.size() == 4);
    int previousEnd = 0;
    for (size_t i = 0; i < bars.size(); ++i) {
        CHECK(bars[i]->GetFirstAHWindow() == &panes[i]);
        CHECK(bars[i]->m_bFirstInGroup == (i == 0 || i == 3) && bars[i]->m_bLastInGroup == (i >= 2));
        const CRect rect = RectIn(*bars[i], left);
        CHECK(rect.left == 0 && rect.top >= previousEnd - 1 && rect.Height() > 0);
        previousEnd = rect.bottom;
    }
    if (bars.empty()) return;
    const CRect strip = RectIn(left, frame);
    CHECK(strip.Width() == RectIn(*bars[0], left).Width() + Site::m_nExtraSpace);

    // The strips at the other sides. The free space is always at the view.
    for (int i = 4; i < 7; ++i) panes[i].ToggleAutoHide();
    frame.RecalcLayout();
    Site& right = *SiteAt(CBRS_ALIGN_RIGHT);
    Site& top = *SiteAt(CBRS_ALIGN_TOP);
    Site& bottom = *SiteAt(CBRS_ALIGN_BOTTOM);
    CHECK(Bars(right).size() == 1 && Bars(top).size() == 1 && Bars(bottom).size() == 1);
    CHECK(RectIn(*Bars(right)[0], right).left == Site::m_nExtraSpace);
    CHECK(RectIn(*Bars(top)[0], top).top == 0);
    CHECK(RectIn(*Bars(bottom)[0], bottom).top == Site::m_nExtraSpace);

    // The horizontal strips begin and end beside the vertical ones.
    CHECK(top.m_nOffsetLeft == strip.Width() && top.m_nOffsetRight == RectIn(right, frame).Width());
    CHECK(RectIn(*Bars(top)[0], top).left > top.m_nOffsetLeft);
    CRect window, inner;
    top.GetWindowRect(window);
    top.GetAlignRect(inner);
    CHECK(inner == CRect(window.left + top.m_nOffsetLeft, window.top, window.right - top.m_nOffsetRight, window.bottom));

    // Other offsets move the buttons.
    const int before = RectIn(*Bars(left)[0], left).top;
    const int oldOffset = left.m_nOffsetLeft;
    left.SetOffsetLeft(oldOffset + 30);
    left.SetOffsetRight(50);
    CRect area(1, 2, 3, 4);
    left.RepositionPanes(area);
    CHECK(area == CRect(1, 2, 3, 4));
    CHECK(RectIn(*Bars(left)[0], left).top == before + 30);
    left.GetWindowRect(window);
    left.GetAlignRect(inner);
    CHECK(inner == CRect(window.left, window.top + oldOffset + 30, window.right, window.bottom - 50));
    left.SetOffsetLeft(0);
    left.SetOffsetRight(0);
    left.RepositionPanes(area);

    // All tabs of a group come back together, whatever tab was clicked.
    Pane::restored.clear();
    left.UnSetAutoHideMode(Bars(left)[1]);
    CHECK((Pane::restored == std::vector<int>{0, -1, 1, 0, 2, 0}));
    for (int i = 0; i < 7; ++i) CHECK(!panes[i].IsAutoHideMode() == (i < 3));
    CHECK(Bars(left).size() == 1 && Bars(left)[0]->GetFirstAHWindow() == &panes[3]);

    // Without buttons the strip has no width.
    left.UnSetAutoHideMode(Bars(left)[0]);
    frame.RecalcLayout();
    CHECK(!panes[3].IsAutoHideMode() && left.GetDockSiteRowsList().IsEmpty() && left.GetPaneList().IsEmpty());
    CHECK(RectIn(left, frame).Width() == 0);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, L"", 0) || !AfxOleInit()) return 1;
    CHECK(frame.Create(nullptr, L"Panes", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CRect(0, 0, 900, 600)));
    frame.EnableDocking(CBRS_ALIGN_ANY);
    frame.EnableAutoHidePanes(CBRS_ALIGN_ANY);
    frame.ShowWindow(SW_SHOWNA);

    TestDialog();
    TestAdapter();
    TestAutoHideSites();

    std::printf("pane dialogs, adapters and hidden panes: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
