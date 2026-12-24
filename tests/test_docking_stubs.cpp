// x64 MSVC ABI. Run with openmfc.dll beside the executable and link user32 and gdi32.
#include <windows.h>
#include <commctrl.h>
#include <cstdio>
#include <cstdlib>

namespace {
HMODULE dll;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "%s:%d: %s failed (Win32 %lu)\n", __FILE__, __LINE__, #test, GetLastError()); \
    std::exit(1); } } while (0)

template<class Fn> Fn load(const char* name) {
    auto entry = GetProcAddress(dll, name);
    if (!entry) {
        std::fprintf(stderr, "Missing export %s\n", name);
        std::exit(1);
    }
    return reinterpret_cast<Fn>(entry);
}

template<class Fn> Fn slot(void* object, unsigned index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}

void checkOutlook(HWND parent, void* owner) {
    auto attach = load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z");
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    alignas(8) BYTE tabs[0x2df8], dialog[0x508], pages[2][0xe8]{};
    FillMemory(tabs, sizeof(tabs), 0xcd);
    CHECK(load<void* (*)(void*)>("??0CMFCOutlookBarTabCtrl@@QEAA@XZ")(tabs) == tabs);
    auto* toolbar = tabs + 0x428;
    CHECK(*reinterpret_cast<void**>(toolbar + 0x1388) == tabs);
    CHECK(*reinterpret_cast<int*>(toolbar + 0x10b8) == TRUE);
    CHECK(*reinterpret_cast<int*>(toolbar + 0x1360) == 17);
    CHECK(*reinterpret_cast<int*>(tabs + 0x3c4) == -1);
    CHECK(*reinterpret_cast<int*>(tabs + 0x3d8) == TA_CENTER);
    RECT bounds{10, 10, 290, 300};
    CHECK(load<BOOL (*)(void*, const RECT*, void*, UINT)>(
        "?Create@CMFCOutlookBarTabCtrl@@UEAAHAEBVCRect@@PEAVCWnd@@I@Z")(tabs, &bounds, owner, 432));
    HWND control = GetDlgItem(parent, 432);
    CHECK(control && GetDlgItem(control, 0xe800));
    auto add = load<void (*)(void*, void*, LPCWSTR, int, BOOL, DWORD)>(
        "?AddControl@CMFCOutlookBarTabCtrl@@QEAAXPEAVCWnd@@PEB_WHHK@Z");
    HWND children[2]{};
    for (int i = 0; i < 2; ++i) {
        children[i] = CreateWindowW(L"STATIC", nullptr, WS_CHILD, 0, 0, 10, 10, control,
            reinterpret_cast<HMENU>(UINT_PTR(500 + i)), nullptr, nullptr);
        CHECK(children[i]);
        load<void* (*)(void*)>("??0CWnd@@QEAA@XZ")(pages[i]);
        CHECK(attach(pages[i], children[i]));
        add(tabs, pages[i], i ? L"Calendar" : L"Mail", -1, FALSE, 0);
    }
    CHECK(IsWindowVisible(children[0]) && !IsWindowVisible(children[1]));
    auto rect = load<BOOL (*)(void*, int, RECT*)>("?GetTabRect@CMFCBaseTabCtrl@@UEBAHHAEAVCRect@@@Z");
    RECT first{}, last{};
    CHECK(rect(tabs, 0, &first) && rect(tabs, 1, &last));
    CHECK(!IsRectEmpty(&first) && first.bottom < last.top);
    POINT hit{8, last.top + 4};
    CHECK(!load<void* (*)(void*, const POINT*)>(
        "?FindTargetWnd@CMFCOutlookBarTabCtrl@@UEAAPEAVCWnd@@AEBVCPoint@@@Z")(tabs, &hit));
    SendMessageW(control, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(hit.x, hit.y));
    SendMessageW(control, WM_LBUTTONUP, 0, MAKELPARAM(hit.x, hit.y));
    CHECK(!IsWindowVisible(children[0]) && IsWindowVisible(children[1]));
    auto scroll = load<void (*)(void*, int, int, int)>("?EnableScrollButtons@CMFCOutlookBarTabCtrl@@QEAAXHHH@Z");
    scroll(tabs, TRUE, TRUE, FALSE);
    HWND up = *reinterpret_cast<HWND*>(tabs + 0x17f8), down = *reinterpret_cast<HWND*>(tabs + 0x2318);
    CHECK(IsWindowVisible(up) && IsWindowVisible(down) && IsWindowEnabled(up) && !IsWindowEnabled(down));
    scroll(tabs, FALSE, FALSE, FALSE);
    CHECK(!IsWindowVisible(up) && !IsWindowVisible(down));

    FillMemory(dialog, sizeof(dialog), 0xcd);
    CHECK(load<void* (*)(void*, void*)>("??0COutlookOptionsDlg@@QEAA@AEAVCMFCOutlookBarTabCtrl@@@Z")(dialog, tabs)
          == dialog);
    CHECK(*reinterpret_cast<void**>(dialog + 0x500) == tabs);
    HWND host = CreateWindowW(L"STATIC", L"Options", WS_POPUP, 0, 0, 250, 140, nullptr, nullptr, nullptr, nullptr);
    HWND list = CreateWindowW(L"LISTBOX", nullptr, WS_CHILD | WS_VISIBLE,
        0, 0, 190, 100, host, reinterpret_cast<HMENU>(0x421b), nullptr, nullptr);
    const int buttons[] = {17025, 17026, 16613};
    for (auto id : buttons)
        CHECK(CreateWindowW(L"BUTTON", nullptr, WS_CHILD, 0, 0, 15, 15, host,
                            reinterpret_cast<HMENU>(UINT_PTR(id)), nullptr, nullptr));
    CHECK(host && list && attach(dialog, host));
    CHECK(slot<BOOL (*)(void*)>(dialog, 96)(dialog));
    CHECK(SendMessageW(list, LB_GETCOUNT, 0, 0) == 2);
    load<void (*)(void*)>("?OnDblclkList@COutlookOptionsDlg@@IEAAXXZ")(dialog);
    load<void (*)(void*)>("?OnMoveDown@COutlookOptionsDlg@@IEAAXXZ")(dialog);
    CHECK(SendMessageW(list, LB_GETITEMDATA, 0, 0) == 1 && SendMessageW(list, LB_GETITEMDATA, 1, 0) == 0);
    auto checked = load<int (*)(void*, int)>("?GetCheck@CCheckListBox@@QEAAHH@Z");
    CHECK(checked(dialog + 0x3e8, 0) && !checked(dialog + 0x3e8, 1));
    CHECK(detach(dialog) == host && DestroyWindow(host));
    slot<void* (*)(void*, unsigned)>(dialog, 1)(dialog, 0);
    CHECK(DestroyWindow(control));
    for (auto& page : pages) load<void (*)(void*)>("??1CWnd@@UEAA@XZ")(page);
    load<void (*)(void*)>("??1CMFCOutlookBarTabCtrl@@UEAA@XZ")(tabs);
}

void checkOutlookToolbar(HWND parent, void* owner) {
    alignas(8) BYTE bar[0x568]{}, pages[3][0xe8]{};
    CHECK(load<void* (*)(void*)>("??0CMFCOutlookBar@@QEAA@XZ")(bar) == bar);
    load<void (*)(void*, BOOL)>("?SetMode2003@CMFCOutlookBar@@QEAAXH@Z")(bar, TRUE);
    const RECT bounds{10, 10, 300, 330};
    CHECK(load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, UINT, DWORD, DWORD, void*)>(
        "?Create@CMFCOutlookBar@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@IKKPEAUCCreateContext@@@Z")(
            bar, L"Outlook", owner, &bounds, 510, WS_VISIBLE | WS_CHILD, 0, nullptr));
    auto* tabs = *reinterpret_cast<BYTE**>(bar + 0x4e8);
    CHECK(tabs && load<BOOL (*)(void*)>("?IsMode2003@CMFCOutlookBarTabCtrl@@QEBAHXZ")(tabs));
    auto* toolbar = tabs + 0x428;
    const auto add = load<BOOL (*)(void*, void*, BOOL, BOOL, BOOL)>(
        "?AddTab@CBaseTabbedPane@@UEAAHPEAVCWnd@@HHH@Z");
    HWND children[3]{};
    for (int i = 0; i < 3; ++i) {
        children[i] = CreateWindowW(L"STATIC", i == 0 ? L"Mail" : i == 1 ? L"Calendar" : L"Contacts", WS_CHILD,
            0, 0, 10, 10, parent, reinterpret_cast<HMENU>(UINT_PTR(511 + i)), nullptr, nullptr);
        load<void* (*)(void*)>("??0CWnd@@QEAA@XZ")(pages[i]);
        CHECK(load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z")(pages[i], children[i]));
        CHECK(add(bar, pages[i], TRUE, FALSE, FALSE));
    }
    auto more = load<BOOL (*)(void*)>("?CanShowMorePageButtons@CMFCOutlookBarTabCtrl@@UEBAHXZ");
    auto fewer = load<void (*)(void*)>("?OnShowFewerPageButtons@CMFCOutlookBarTabCtrl@@UEAAXXZ");
    CHECK(!more(tabs));
    fewer(tabs);
    CHECK(more(tabs));
    auto button = load<void* (*)(void*, int)>("?GetButton@CMFCToolBar@@QEBAPEAVCMFCToolBarButton@@H@Z");
    auto send = load<BOOL (*)(void*, void*)>("?OnSendCommand@CMFCOutlookBarToolBar@@UEAAHPEBVCMFCToolBarButton@@@Z");
    auto customize = [&] { return *reinterpret_cast<void**>(toolbar + 0x1300); };
    CHECK(button(toolbar, 0) && customize() && button(toolbar, 1) == customize());
    CHECK(!button(toolbar, 2));
    CHECK(send(toolbar, button(toolbar, 0)));
    CHECK(!IsWindowVisible(children[0]) && IsWindowVisible(children[2]));
    CHECK(!send(toolbar, button(toolbar, 0)));
    auto style = load<UINT (*)(void*, int)>("?GetButtonStyle@CMFCToolBar@@QEBAIH@Z");
    CHECK((style(toolbar, 0) & 0x10002) == 0x10002);
    load<void (*)(void*)>("?OnShowMorePageButtons@CMFCOutlookBarTabCtrl@@UEAAXXZ")(tabs);
    CHECK(!more(tabs) && button(toolbar, 0) == customize() && !button(toolbar, 1));
    CHECK(DestroyWindow(GetDlgItem(parent, 510)));
    load<void (*)(void*)>("??1CMFCOutlookBar@@UEAA@XZ")(bar);
    for (auto& page : pages) load<void (*)(void*)>("??1CWnd@@UEAA@XZ")(page);
}

void checkRow() {
    alignas(8) BYTE site[0x220]{}, row[0x70]{};
    load<void* (*)(void*)>("??0CDockSite@@QEAA@XZ")(site);
    *reinterpret_cast<DWORD*>(site + 0x104) = 0x2000 | WS_CHILD;
    FillMemory(row, sizeof(row), 0xcd);
    CHECK(load<void* (*)(void*, void*, int, int)>("??0CDockingPanesRow@@QEAA@PEAVCDockSite@@HH@Z")(
        row, site, 12, 35) == row);
    CHECK(*reinterpret_cast<int*>(row + 0x10) == 35 && *reinterpret_cast<int*>(row + 0x1c) == 12);
    CHECK(*reinterpret_cast<DWORD*>(row + 0x60) == 0x2000 && *reinterpret_cast<void**>(row + 0x68) == site);
    CHECK(slot<BOOL (*)(void*)>(row, 5)(row));
    CHECK(slot<int (*)(void*)>(row, 7)(row) == 0);
    CHECK(slot<BOOL (*)(void*)>(row, 18)(row) && slot<BOOL (*)(void*)>(row, 24)(row));
    load<void (*)(void*)>("??1CDockingPanesRow@@UEAA@XZ")(row);
    load<void (*)(void*)>("??1CDockSite@@UEAA@XZ")(site);
}

void checkBitmapRegion() {
    auto region = load<HRGN (*)(HBITMAP, COLORREF)>(
        "?CreateRegionFromImage@CMFCToolBarImages@@SAPEAUHRGN__@@PEAUHBITMAP__@@K@Z");
    CHECK(!region(nullptr, 0));
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = 4;
    info.bmiHeader.biHeight = -2;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    auto bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    CHECK(bitmap && bits);
    const DWORD pixels[] = {0, 0xff00ff, 0xff00ff, 0, 0xff00ff, 0, 0, 0xff00ff};
    CopyMemory(bits, pixels, sizeof(pixels));
    auto shape = region(bitmap, RGB(255, 0, 255));
    CHECK(shape);
    for (int i = 0; i < 8; ++i) CHECK(!!PtInRegion(shape, i % 4, i / 4) == (pixels[i] == 0));
    CHECK(DeleteObject(shape));
    ZeroMemory(bits, sizeof(pixels));
    shape = region(bitmap, 0);
    RECT bounds{};
    CHECK(shape && GetRgnBox(shape, &bounds) == NULLREGION);
    CHECK(DeleteObject(shape));
    CHECK(DeleteObject(bitmap));
}

struct CaptionButton {
    void** table;
    BOOL pushed, focused, hidden, enabled, droppedDown, leftAlign;
    UINT hit;
};

RECT buttonRect(CaptionButton* button) {
    RECT bounds{};
    auto getRect = slot<RECT* (*)(void*, RECT*)>(button, 5);
    CHECK(getRect(button, &bounds) == &bounds);
    return bounds;
}

void checkDockablePane(HWND parent, void* owner) {
    alignas(8) BYTE storage[0x4e0]{};
    auto* pane = load<void* (*)(void*)>("??0CDockablePane@@QEAA@XZ")(storage);
    auto create = load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, BOOL, UINT, DWORD, DWORD, DWORD, void*)>(
        "?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z");
    const RECT initial{10, 10, 310, 160};
    CHECK(create(pane, L"Dock panel", owner, &initial, TRUE, 123, WS_CHILD | WS_VISIBLE, 0,
                 0xa /* AFX_CBRS_CLOSE | AFX_CBRS_AUTOHIDE */, nullptr));
    CHECK(load<BOOL (*)(void*, void*)>("?OnEraseBkgnd@CBasePane@@IEAAHPEAVCDC@@@Z")(pane, nullptr));
    CHECK(load<BOOL (*)(void*, LONG)>("?OnSetAccData@CBasePane@@UEAAHJ@Z")(pane, 123));
    HWND hwnd = GetDlgItem(parent, 123);
    CHECK(hwnd && IsWindowVisible(hwnd));
    wchar_t title[32]{};
    CHECK(GetWindowTextW(hwnd, title, 32) == 10 && !lstrcmpW(title, L"Dock panel"));

    auto height = load<int (*)(void*)>("?GetCaptionHeight@CDockablePane@@UEBAHXZ");
    auto enableGripper = load<void (*)(void*, BOOL)>("?EnableGripper@CDockablePane@@UEAAXH@Z");
    auto byHit = load<CaptionButton* (*)(void*, UINT)>("?FindButtonByHit@CDockablePane@@IEBAPEAVCMFCCaptionButton@@I@Z");
    auto byPoint = load<CaptionButton* (*)(void*, POINT)>("?FindButton@CDockablePane@@IEBAPEAVCMFCCaptionButton@@VCPoint@@@Z");
    auto enable = load<void (*)(void*, UINT, BOOL)>("?EnableButton@CDockablePane@@IEAAXIH@Z");
    auto enabled = load<BOOL (*)(void*, UINT)>("?IsButtonEnabled@CDockablePane@@IEBAHI@Z");
    // AFX_HTCLOSE of afxmfc has the value of HTOBJECT.
    auto* close = byHit(pane, HTOBJECT);
    auto* pin = byHit(pane, 9);
    CHECK(close && close->hit == HTOBJECT && pin && !byHit(pane, 999));
    CHECK(height(pane) > 0);
    RECT frame{}, client{};
    CHECK(GetWindowRect(hwnd, &frame) && GetClientRect(hwnd, &client));
    CHECK(client.bottom + height(pane) == frame.bottom - frame.top);
    const RECT bounds = buttonRect(close);
    CHECK(!IsRectEmpty(&bounds) && buttonRect(pin).right <= bounds.left);
    const POINT screen{frame.left + (bounds.left + bounds.right) / 2, frame.top + (bounds.top + bounds.bottom) / 2};
    CHECK(byPoint(pane, screen) == close && !byPoint(pane, POINT{frame.left - 10, frame.top}));
    const LPARAM nonclientPoint = MAKELPARAM(screen.x, screen.y);
    CHECK(SendMessageW(hwnd, WM_NCHITTEST, 0, nonclientPoint) == HTOBJECT);
    enable(pane, HTOBJECT, FALSE);
    CHECK(!enabled(pane, HTOBJECT) && !close->enabled);
    enable(pane, HTOBJECT, TRUE);
    CHECK(enabled(pane, HTOBJECT) && close->enabled);
    enableGripper(pane, FALSE);
    CHECK(!height(pane) && close->hidden && !byPoint(pane, screen));
    enableGripper(pane, TRUE);

    POINT local = screen;
    CHECK(ScreenToClient(hwnd, &local));
    const LPARAM clientPoint = MAKELPARAM(local.x, local.y);
    SendMessageW(hwnd, WM_NCMOUSEMOVE, HTOBJECT, nonclientPoint);
    CHECK(close->focused && GetCapture() == hwnd);
    SendMessageW(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, clientPoint);
    CHECK(close->pushed);
    SendMessageW(hwnd, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(4, 20));
    CHECK(!close->focused && GetCapture() == hwnd);
    SendMessageW(hwnd, WM_LBUTTONUP, 0, MAKELPARAM(4, 20));
    CHECK(!close->pushed && GetCapture() != hwnd && IsWindowVisible(hwnd));
    SendMessageW(hwnd, WM_NCMOUSEMOVE, HTOBJECT, nonclientPoint);
    SendMessageW(hwnd, WM_CANCELMODE, 0, 0);
    CHECK(!close->focused && GetCapture() != hwnd);
    SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTOBJECT, nonclientPoint);
    CHECK(close->pushed);
    SendMessageW(hwnd, WM_LBUTTONUP, 0, clientPoint);
    CHECK(!IsWindowVisible(hwnd));

    load<void (*)(void*)>("?RemoveCaptionButtons@CDockablePane@@IEAAXXZ")(pane);
    CHECK(!byHit(pane, HTOBJECT));
    CHECK(DestroyWindow(hwnd));
    load<void (*)(void*)>("??1CDockablePane@@UEAA@XZ")(pane);
}

void checkRecentFiles(void* pane) {
    auto addGroup = load<int (*)(void*, int, LPCWSTR, BOOL, BOOL, HICON)>(
        "?AddGroup@CMFCTasksPane@@QEAAHHPEB_WHHPEAUHICON__@@@Z");
    auto addTask = load<int (*)(void*, int, LPCWSTR, int, UINT, ULONGLONG)>(
        "?AddTask@CMFCTasksPane@@QEAAHHPEB_WHI_K@Z");
    auto refresh = load<int (*)(void*, int, int)>("?AddMRUFilesList@CMFCTasksPane@@QEAAHHH@Z");
    auto locate = load<BOOL (*)(void*, UINT, int*, int*)>("?GetTaskLocation@CMFCTasksPane@@QEBAHIAEAH0@Z");
    CHECK(refresh(pane, 0, 4) == -1);
    CHECK(load<int (*)(void*, LPCWSTR)>("?AddPage@CMFCTasksPane@@QEAAHPEB_W@Z")(pane, L"Files") == 0);
    CHECK(addGroup(pane, 0, L"Files", FALSE, FALSE, nullptr) == 0);
    CHECK(addTask(pane, 0, L"New", -1, 100, 0) == 0);
    CHECK(refresh(pane, 0, 4) == 0);

    alignas(8) BYTE storage[0x178]{};
    auto* app = load<void* (*)(void*, LPCWSTR)>("??0CWinApp@@QEAA@PEB_W@Z")(storage, L"Tasks");
    load<void (*)(void*, UINT)>("?LoadStdProfileSettings@CWinApp@@IEAAXI@Z")(app, 4);
    auto* recentList = *reinterpret_cast<void**>(storage + 0x118);
    CHECK(recentList);
    auto recent = load<void (*)(void*, LPCWSTR)>("?Add@CRecentFileList@@UEAAXPEB_W@Z");
    recent(recentList, LR"(C:\older.txt)");
    recent(recentList, LR"(C:\newer.txt)");
    CHECK(refresh(pane, 0, 1) == 1);
    CHECK(addTask(pane, 0, L"Exit", -1, 101, 0) == 2);
    CHECK(refresh(pane, 0, 4) == 3);
    int group = -1, task = -1;
    CHECK(locate(pane, 0xe110, &group, &task) && group == 0 && task == 1);
    CHECK(locate(pane, 0xe111, &group, &task) && group == 0 && task == 2);
    CHECK(locate(pane, 101, &group, &task) && task == 3);
    CHECK(refresh(pane, 0, 0) == 1);
    CHECK(!locate(pane, 0xe110, &group, &task) && group == -1 && task == -1);
    CHECK(locate(pane, 101, &group, &task) && task == 1);
    load<void (*)(void*)>("??1CWinApp@@UEAA@XZ")(app);
}

void checkTaskButtons() {
    alignas(8) BYTE storage[0x1b18]{};
    auto* pane = load<void* (*)(void*)>("??0CMFCTasksPane@@QEAA@XZ")(storage);
    auto byHit = load<CaptionButton* (*)(void*, UINT)>("?FindButtonByHit@CDockablePane@@IEBAPEAVCMFCCaptionButton@@I@Z");
    auto install = load<void (*)(void*)>("?SetCaptionButtons@CMFCTasksPane@@MEAAXXZ");
    for (int pass = 0; pass < 2; ++pass) {
        install(pane);
        auto* back = byHit(pane, 0x17);
        auto* forward = byHit(pane, 0x18);
        CHECK(byHit(pane, HTOBJECT) && back && forward && back->leftAlign && forward->leftAlign);
        auto* menu = byHit(pane, 0x19);
        CHECK(menu && !menu->leftAlign && menu->enabled);
        RECT rect = buttonRect(menu);
        CHECK(!IsRectEmpty(&rect) && menu->hit == 0x19);
    }
    checkRecentFiles(pane);
    load<void (*)(void*)>("??1CMFCTasksPane@@UEAA@XZ")(pane);
}

void checkTasksWindow(HWND parent, void* owner) {
    alignas(8) BYTE pane[0x1b18];
    FillMemory(pane, sizeof(pane), 0xcd);
    load<void* (*)(void*)>("??0CMFCTasksPane@@QEAA@XZ")(pane);
    auto create = load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, BOOL, UINT, DWORD, DWORD, DWORD, void*)>(
        "?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z");
    auto enable = load<void (*)(void*, BOOL, UINT, SIZE, SIZE)>(
        "?EnableNavigationToolbar@CMFCTasksPane@@QEAAXHIVCSize@@0@Z");
    auto addGroup = load<int (*)(void*, int, LPCWSTR, BOOL, BOOL, HICON)>(
        "?AddGroup@CMFCTasksPane@@QEAAHHPEB_WHHPEAUHICON__@@@Z");
    auto addTask = load<int (*)(void*, int, LPCWSTR, int, UINT, ULONGLONG)>(
        "?AddTask@CMFCTasksPane@@QEAAHHPEB_WHI_K@Z");
    auto getTask = load<BYTE* (*)(void*, int, int)>(
        "?GetTask@CMFCTasksPane@@QEBAPEAVCMFCTasksPaneTask@@HH@Z");
    auto repos = load<int (*)(void*, BOOL)>("?ReposTasks@CMFCTasksPane@@MEAAHH@Z");
    auto hit = load<void* (*)(void*, POINT)>("?TaskHitTest@CMFCTasksPane@@IEBAPEAVCMFCTasksPaneTask@@VCPoint@@@Z");
    // Before there is a window the settings are kept, and the call reports an error.
    bool early = false;
    try {
        enable(pane, TRUE, 123, {16, 16}, {22, 22});
    } catch (...) {
        early = true;
    }
    CHECK(early);
    CHECK(*reinterpret_cast<BOOL*>(pane + 0x4e4) && *reinterpret_cast<UINT*>(pane + 0x54c) == 123);
    CHECK(reinterpret_cast<SIZE*>(pane + 0x598)->cx == 22 && !repos(pane, TRUE));
    RECT bounds{10, 10, 330, 305};
    CHECK(create(pane, L"Tasks", owner, &bounds, FALSE, 151, WS_CHILD | WS_VISIBLE, 0, 0, nullptr));
    HWND hwnd = GetDlgItem(parent, 151);
    HWND toolbar = *reinterpret_cast<HWND*>(pane + 0x7f8);
    CHECK(hwnd && IsWindow(toolbar) && GetParent(toolbar) == hwnd && !IsWindowVisible(toolbar));
    CHECK(IsWindow(*reinterpret_cast<HWND*>(pane + 0x6c0)));
    CHECK(SendMessageW(toolbar, TB_BUTTONCOUNT, 0, 0) == 6);
    CHECK(addGroup(pane, 0, L"Commands", FALSE, TRUE, nullptr) == 0);
    CHECK(addTask(pane, 0, L"Open", -1, 2001, 0x1234) == 0);
    BYTE* task = getTask(pane, 0, 0);
    CHECK(task && *reinterpret_cast<UINT*>(task + 0x30) == 2001);
    auto* rect = reinterpret_cast<RECT*>(task + 0x18);
    CHECK(!IsRectEmpty(rect));
    RECT saved = *rect;
    CHECK(repos(pane, TRUE) >= rect->bottom && EqualRect(rect, &saved));
    CHECK(hit(pane, {rect->left + 1, rect->top + 1}) == task);
    POINT screen{rect->left + 1, rect->top + 1};
    CHECK(ClientToScreen(hwnd, &screen));
    const auto mouse = MAKELPARAM(rect->left + 1, rect->top + 1);
    SendMessageW(hwnd, WM_MOUSEMOVE, 0, mouse);
    SendMessageW(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, mouse);
    CHECK(*reinterpret_cast<void**>(pane + 0x600) == task);
    CHECK(load<BOOL (*)(void*, LONG)>("?OnSetAccData@CMFCTasksPane@@UEAAHJ@Z")(pane, MAKELONG(screen.x, screen.y)));
    CHECK(!lstrcmpW(*reinterpret_cast<LPCWSTR*>(pane + 0x150), L"Open"));
    CHECK(*reinterpret_cast<UINT*>(pane + 0x180) == 0x1e && (*reinterpret_cast<UINT*>(pane + 0x184) & 4));
    SendMessageW(hwnd, WM_LBUTTONUP, 0, mouse);
    MSG command{};
    CHECK(PeekMessageW(&command, parent, WM_COMMAND, WM_COMMAND, PM_REMOVE) && command.wParam == 2001);
    CHECK(GetCapture() != hwnd && !*reinterpret_cast<void**>(pane + 0x600));
    alignas(8) BYTE dc[0x20]{};
    load<void* (*)(void*)>("??0CDC@@QEAA@XZ")(dc);
    HDC image = CreateCompatibleDC(nullptr);
    HDC screenDC = GetDC(nullptr);
    HBITMAP buffer = CreateCompatibleBitmap(screenDC, 320, 295);
    ReleaseDC(nullptr, screenDC);
    auto oldBitmap = SelectObject(image, buffer);
    CHECK(load<BOOL (*)(void*, HDC)>("?Attach@CDC@@QEAAHPEAUHDC__@@@Z")(dc, image));
    CHECK(PatBlt(image, 0, 0, 320, 295, BLACKNESS));
    load<void (*)(void*, void*)>("?DoPaint@CMFCTasksPane@@MEAAXPEAVCDC@@@Z")(pane, dc);
    CHECK(GetPixel(image, 3, 3) == GetSysColor(COLOR_WINDOW));
    auto* group = load<BYTE* (*)(void*, int)>(
        "?GetTaskGroup@CMFCTasksPane@@QEBAPEAVCMFCTasksPaneTaskGroup@@H@Z")(pane, 0);
    CHECK(group);
    const auto& caption = *reinterpret_cast<RECT*>(group + 0x5c);
    CHECK(GetPixel(image, caption.left + 2, caption.top + 2) == GetSysColor(COLOR_HIGHLIGHT));
    CHECK(load<HDC (*)(void*)>("?Detach@CDC@@QEAAPEAUHDC__@@XZ")(dc) == image);
    SelectObject(image, oldBitmap);
    DeleteObject(buffer);
    DeleteDC(image);
    load<void (*)(void*)>("??1CDC@@UEAA@XZ")(dc);
    HWND edit = CreateWindowW(L"EDIT", L"", WS_CHILD, 0, 0, 0, 0, hwnd, nullptr, GetModuleHandleW(nullptr), nullptr);
    CHECK(edit && load<int (*)(void*, int, HWND, int, BOOL, ULONGLONG)>(
        "?AddWindow@CMFCTasksPane@@QEAAHHPEAUHWND__@@HH_K@Z")(pane, 0, edit, 24, FALSE, 0) == 1);
    RECT control{};
    CHECK(IsWindowVisible(edit) && GetWindowRect(edit, &control) && control.bottom - control.top == 24);
    auto collapse = [&](BOOL collapsed) {
        const LPARAM groupPoint = MAKELPARAM(caption.left + 1, caption.top + 1);
        SendMessageW(hwnd, WM_MOUSEMOVE, 0, groupPoint);
        SendMessageW(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, groupPoint);
        SendMessageW(hwnd, WM_LBUTTONUP, 0, groupPoint);
        for (int i = 0; i < 40 && *reinterpret_cast<void**>(pane + 0x7b0); ++i) {
            Sleep(30);  // the animation follows the clock
            SendMessageW(hwnd, WM_TIMER, 0xec0b, 0);
        }
        CHECK(*reinterpret_cast<BOOL*>(group + 0x58) == collapsed);
        CHECK(!*reinterpret_cast<void**>(pane + 0x7b0));
        CHECK(IsWindowVisible(edit) == !collapsed);
    };
    collapse(TRUE);
    collapse(FALSE);
    CHECK(load<int (*)(void*, LPCWSTR)>("?AddPage@CMFCTasksPane@@QEAAHPEB_W@Z")(pane, L"More") == 1);
    CHECK(addGroup(pane, 1, L"Other", FALSE, FALSE, nullptr) == 1);
    CHECK(addTask(pane, 1, L"Close", -1, 2002, 0) == 0);
    auto activate = load<void (*)(void*, int)>("?SetActivePage@CMFCTasksPane@@QEAAXH@Z");
    activate(pane, 1);
    CHECK(!IsWindowVisible(edit) && IsWindowVisible(toolbar));
    CHECK(SendMessageW(toolbar, TB_ISBUTTONENABLED, 0x427c, 0));
    SendMessageW(hwnd, WM_COMMAND, 0x427c, 0);
    CHECK(IsWindowVisible(edit));
    load<void (*)(void*, BOOL)>("?EnableHistoryMenuButtons@CMFCTasksPane@@QEAAXH@Z")(pane, TRUE);
    CHECK(*reinterpret_cast<void**>(pane + 0x1b08) && *reinterpret_cast<void**>(pane + 0x1b10));
    for (int i = 0; i < 20; ++i) CHECK(addTask(pane, 0, L"More", -1, 2020 + i, 0) == 2 + i);
    CHECK(*reinterpret_cast<int*>(pane + 0x514) > 0);
    SendMessageW(hwnd, WM_MOUSEWHEEL, MAKEWPARAM(0, -WHEEL_DELTA), 0);
    CHECK(*reinterpret_cast<int*>(pane + 0x510) == 1);
    SendMessageW(hwnd, WM_MOUSEWHEEL, MAKEWPARAM(0, WHEEL_DELTA), 0);
    CHECK(*reinterpret_cast<int*>(pane + 0x510) == 0);
    CHECK(RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW));
    load<void (*)(void*, int)>("?RemoveAllTasks@CMFCTasksPane@@QEAAXH@Z")(pane, 0);
    CHECK(!getTask(pane, 0, 0) && getTask(pane, 1, 0));
    CHECK(DestroyWindow(hwnd));
    load<void (*)(void*)>("??1CMFCTasksPane@@UEAA@XZ")(pane);
}

void checkContainers(HWND parent, void* owner) {
    auto make = load<void* (*)(void*)>("??0CDockablePane@@QEAA@XZ");
    auto create = load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, BOOL, UINT, DWORD, DWORD, DWORD, void*)>(
        "?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z");
    alignas(8) BYTE first[0x4e0]{}, second[0x4e0]{};
    const RECT target{5, 5, 405, 205}, incoming{5, 210, 145, 330};
    CHECK(create(make(first), L"A", owner, &target, FALSE, 131, WS_CHILD | WS_VISIBLE, 0, 0, nullptr));
    CHECK(create(make(second), L"B", owner, &incoming, FALSE, 132, WS_CHILD | WS_VISIBLE, 0, 0, nullptr));
    HWND a = GetDlgItem(parent, 131), b = GetDlgItem(parent, 132);
    CHECK(a && b);
    alignas(8) BYTE manager[0xa0]{}, branch[0xf8]{};
    load<void* (*)(void*)>("??0CPaneContainerManager@@QEAA@XZ")(manager);
    CHECK(load<BOOL (*)(void*, void*, void*, void*)>(
        "?Create@CPaneContainerManager@@UEAAHPEAVCWnd@@PEAVCPaneDivider@@PEAUCRuntimeClass@@@Z")(
            manager, owner, nullptr, nullptr));
    load<void (*)(void*, void*)>("?AddPane@CPaneContainerManager@@UEAAXPEAVCDockablePane@@@Z")(manager, first);
    load<void* (*)(void*, void*, void*, void*, void*)>(
        "??0CPaneContainer@@QEAA@PEAVCPaneContainerManager@@PEAVCDockablePane@@1PEAVCPaneDivider@@@Z")(
            branch, manager, second, nullptr, nullptr);
    auto stretch = load<int (*)(void*, int, BOOL, BOOL, BOOL, void**)>(
        "?StretchPaneContainer@CPaneContainer@@UEAAHHHHHAEAPEAX@Z");
    void* batch = nullptr;
    RECT before{}, after{};
    CHECK(GetWindowRect(b, &before));
    CHECK(stretch(branch, 12, FALSE, TRUE, FALSE, &batch) == 12);
    CHECK(GetWindowRect(b, &after) && after.right == before.right + 12 && after.top == before.top);
    CHECK(stretch(branch, 0, FALSE, TRUE, FALSE, &batch) == 0);

    auto insert = load<BOOL (*)(void*, void*, void*, DWORD)>(
        "?AddPaneAndPaneContainer@CPaneContainerManager@@IEAAHPEAVCDockablePane@@PEAVCPaneContainer@@K@Z");
    CHECK(!insert(manager, first, branch, 0));
    CHECK(insert(manager, first, branch, 0x4000 /* CBRS_ALIGN_RIGHT */));
    CHECK(!insert(manager, first, branch, 0x4000));
    CHECK(GetWindowRect(a, &before) && GetWindowRect(b, &after));
    CHECK(before.right < after.left && before.top == after.top && before.bottom == after.bottom);
    auto locate = load<void* (*)(void*, void*, BOOL*)>(
        "?FindPaneContainer@CPaneContainerManager@@UEAAPEAVCPaneContainer@@PEAVCDockablePane@@AEAH@Z");
    BOOL left = FALSE;
    CHECK(locate(manager, second, &left) == branch && left);
    load<void (*)(void*)>("?AddRef@CPaneContainer@@QEAAXXZ")(branch);
    CHECK(load<ULONG (*)(void*)>("?Release@CPaneContainer@@QEAAKXZ")(branch) == 0);
    void* joined = locate(manager, first, &left);
    CHECK(joined && left && joined != branch);
    CHECK(locate(manager, second, &left) == joined && !left);
    load<void (*)(void*)>("??1CPaneContainer@@UEAA@XZ")(branch);
    load<void (*)(void*)>("??1CPaneContainerManager@@UEAA@XZ")(manager);
    CHECK(DestroyWindow(a) && DestroyWindow(b));
    auto release = load<void (*)(void*)>("??1CDockablePane@@UEAA@XZ");
    release(second);
    release(first);
}

void checkGuides(void* owner) {
    auto* group = load<void* (*)()>("?CreateObject@CSmartDockingGroupGuidesManager@@SAPEAVCObject@@XZ")();
    CHECK(group);
    auto getGuide = slot<void* (*)(void*, int)>(group, 9);
    auto create = slot<void (*)(void*, void*)>(group, 5);
    auto destroy = slot<void (*)(void*)>(group, 6);
    auto show = slot<void (*)(void*, BOOL)>(group, 7);
    auto position = slot<BOOL (*)(void*, const RECT*, int)>(group, 8);
    auto bounds = load<void (*)(void*, RECT*)>("?GetWindowRect@CSmartDockingGroupGuidesManager@@QEAAXAEAVCRect@@@Z");
    auto visible = load<void (*)(void*, int, BOOL, BOOL)>(
        "?ShowGuide@CSmartDockingGroupGuidesManager@@QEAAXW4SDMarkerPlace@CSmartDockingStandaloneGuide@@HH@Z");
    auto hit = load<BOOL (*)(void*, POINT)>("?IsPtIn@CSmartDockingGroupGuide@@UEBAHVCPoint@@@Z");
    CHECK(!getGuide(group, 3) && getGuide(group, 4) && !getGuide(group, 9));
    const RECT host{30, 50, 630, 450};
    for (int pass = 0; pass < 2; ++pass) {
        create(group, owner);
        CHECK(position(group, &host, TRUE));
        CHECK(!position(group, &host, -1));
        RECT rect{};
        bounds(group, &rect);
        CHECK(!IsRectEmpty(&rect));
        const POINT center{330, 250};
        CHECK((rect.left + rect.right + 1) / 2 == center.x && (rect.top + rect.bottom + 1) / 2 == center.y);
        show(group, TRUE);
        auto* middle = getGuide(group, 8);
        CHECK(middle && hit(middle, center) && !hit(middle, POINT{rect.left, rect.top}));
        visible(group, 8, FALSE, TRUE);
        CHECK(!hit(middle, center));
        visible(group, 8, TRUE, TRUE);
        CHECK(hit(middle, center));
        show(group, FALSE);
        destroy(group);
        bounds(group, &rect);
        CHECK(IsRectEmpty(&rect));
    }
    slot<void* (*)(void*, UINT)>(group, 1)(group, 1);

    // Check that the default runtime descriptors instantiate both classes.
    alignas(8) BYTE manager[0x1c0]{};
    load<void* (*)(void*)>("??0CSmartDockingManager@@QEAA@XZ")(manager);
    load<void (*)(void*, void*, void*, void*)>(
        "?Create@CSmartDockingManager@@QEAAXPEAVCWnd@@PEAUCRuntimeClass@@1@Z")(manager, owner, nullptr, nullptr);
    CHECK(*reinterpret_cast<BOOL*>(manager + 0x0c));
    for (int i = 0; i < 9; ++i) CHECK(reinterpret_cast<void**>(manager + 0x168)[i]);
    load<void (*)(void*, const RECT*)>("?SetOuterRect@CSmartDockingManager@@QEAAXVCRect@@@Z")(manager, &host);
    load<void (*)(void*, void*)>("?Start@CSmartDockingManager@@QEAAXPEAVCWnd@@@Z")(manager, nullptr);
    CHECK(*reinterpret_cast<BOOL*>(manager + 8));
    load<void (*)(void*)>("?Destroy@CSmartDockingManager@@QEAAXXZ")(manager);
    CHECK(!*reinterpret_cast<BOOL*>(manager + 0x0c));
    for (int i = 0; i < 9; ++i) CHECK(!reinterpret_cast<void**>(manager + 0x168)[i]);
    load<void (*)(void*)>("??1CSmartDockingManager@@UEAA@XZ")(manager);
}
} // namespace

int main() {
    dll = LoadLibraryW(L"openmfc.dll");
    CHECK(dll);
    InitCommonControls();
    auto init = load<BOOL (*)(HINSTANCE, HINSTANCE, LPWSTR, int)>("?AfxWinInit@@YAHPEAUHINSTANCE__@@0PEA_WH@Z");
    CHECK(init(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    auto parent = CreateWindowW(L"STATIC", L"Parent", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 640, 480,
                                nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    CHECK(parent);
    void* owner = load<void* (*)(HWND)>("?FromHandle@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(parent);
    CHECK(owner);
    checkOutlook(parent, owner);
    checkOutlookToolbar(parent, owner);
    checkBitmapRegion();
    checkRow();
    checkDockablePane(parent, owner);
    checkTaskButtons();
    checkTasksWindow(parent, owner);
    checkContainers(parent, owner);
    checkGuides(owner);
    CHECK(DestroyWindow(parent));
    std::puts("Docking tests passed");
}
