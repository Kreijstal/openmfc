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
    alignas(8) BYTE storage[0x478]{};
    auto* pane = load<void* (*)(void*)>("??0CDockablePane@@QEAA@XZ")(storage);
    auto create = load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, BOOL, UINT, DWORD, DWORD, DWORD, void*)>(
        "?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z");
    const RECT initial{10, 10, 310, 160};
    CHECK(create(pane, L"Dock panel", owner, &initial, TRUE, 123, WS_CHILD | WS_VISIBLE, 0, 0, nullptr));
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
    auto* close = byHit(pane, HTCLOSE);
    auto* pin = byHit(pane, 9);
    CHECK(close && close->hit == HTCLOSE && pin && !byHit(pane, 999));
    CHECK(height(pane) > 0);
    RECT frame{}, client{};
    CHECK(GetWindowRect(hwnd, &frame) && GetClientRect(hwnd, &client));
    CHECK(client.bottom + height(pane) == frame.bottom - frame.top);
    const RECT bounds = buttonRect(close);
    CHECK(!IsRectEmpty(&bounds) && buttonRect(pin).right <= bounds.left);
    const POINT screen{frame.left + (bounds.left + bounds.right) / 2, frame.top + (bounds.top + bounds.bottom) / 2};
    CHECK(byPoint(pane, screen) == close && !byPoint(pane, POINT{frame.left - 10, frame.top}));
    const LPARAM nonclientPoint = MAKELPARAM(screen.x, screen.y);
    CHECK(SendMessageW(hwnd, WM_NCHITTEST, 0, nonclientPoint) == HTCLOSE);
    enable(pane, HTCLOSE, FALSE);
    CHECK(!enabled(pane, HTCLOSE) && !close->enabled);
    enable(pane, HTCLOSE, TRUE);
    CHECK(enabled(pane, HTCLOSE) && close->enabled);
    enableGripper(pane, FALSE);
    CHECK(!height(pane) && close->hidden && !byPoint(pane, screen));
    enableGripper(pane, TRUE);

    POINT local = screen;
    CHECK(ScreenToClient(hwnd, &local));
    const LPARAM clientPoint = MAKELPARAM(local.x, local.y);
    SendMessageW(hwnd, WM_NCMOUSEMOVE, HTCLOSE, nonclientPoint);
    CHECK(close->focused && GetCapture() == hwnd);
    SendMessageW(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, clientPoint);
    CHECK(close->pushed);
    SendMessageW(hwnd, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(4, 20));
    CHECK(!close->focused && GetCapture() == hwnd);
    SendMessageW(hwnd, WM_LBUTTONUP, 0, MAKELPARAM(4, 20));
    CHECK(!close->pushed && GetCapture() != hwnd && IsWindowVisible(hwnd));
    SendMessageW(hwnd, WM_NCMOUSEMOVE, HTCLOSE, nonclientPoint);
    SendMessageW(hwnd, WM_CANCELMODE, 0, 0);
    CHECK(!close->focused && GetCapture() != hwnd);
    SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCLOSE, nonclientPoint);
    CHECK(close->pushed);
    SendMessageW(hwnd, WM_LBUTTONUP, 0, clientPoint);
    CHECK(!IsWindowVisible(hwnd));

    load<void (*)(void*)>("?RemoveCaptionButtons@CDockablePane@@IEAAXXZ")(pane);
    CHECK(!byHit(pane, HTCLOSE));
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
    CHECK(addGroup(pane, 0, L"Files", FALSE, FALSE, nullptr) == 0);
    CHECK(addTask(pane, 0, L"New", -1, 100, 0) == 0);
    CHECK(refresh(pane, 0, 4) == 0);

    alignas(8) BYTE storage[0x178]{};
    auto* app = load<void* (*)(void*, LPCWSTR)>("??0CWinApp@@QEAA@PEB_W@Z")(storage, L"Tasks");
    auto recent = load<void (*)(void*, LPCWSTR)>("?AddToRecentFileList@CWinApp@@UEAAXPEB_W@Z");
    recent(app, LR"(C:\older.txt)");
    recent(app, LR"(C:\newer.txt)");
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
        CHECK(byHit(pane, HTCLOSE) && back && forward && back->leftAlign && forward->leftAlign);
        auto* menu = byHit(pane, 0x19);
        CHECK(menu && !menu->leftAlign && menu->enabled);
        RECT rect = buttonRect(menu);
        CHECK(!IsRectEmpty(&rect) && menu->hit == 0x19);
    }
    checkRecentFiles(pane);
    load<void (*)(void*)>("??1CMFCTasksPane@@UEAA@XZ")(pane);
}

void checkContainers(HWND parent, void* owner) {
    auto make = load<void* (*)(void*)>("??0CDockablePane@@QEAA@XZ");
    auto create = load<BOOL (*)(void*, LPCWSTR, void*, const RECT*, BOOL, UINT, DWORD, DWORD, DWORD, void*)>(
        "?Create@CDockablePane@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@HIKKKPEAUCCreateContext@@@Z");
    alignas(8) BYTE first[0x478]{}, second[0x478]{};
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
    checkBitmapRegion();
    checkRow();
    checkDockablePane(parent, owner);
    checkTaskButtons();
    checkContainers(parent, owner);
    checkGuides(owner);
    CHECK(DestroyWindow(parent));
    std::puts("Docking tests passed");
}
