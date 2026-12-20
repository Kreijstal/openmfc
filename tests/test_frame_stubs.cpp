// x64 MSVC ABI. Run with openmfc.dll beside the executable and link user32 and gdi32.
#include <windows.h>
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

template<class Fn> Fn slot(void* object, int index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}

void checkControlFrame() {
    alignas(8) BYTE control[0x390]{};
    load<void* (*)(void*)>("??0COleControl@@QEAA@XZ")(control);
    auto* frame = static_cast<BYTE*>(load<void* (*)(void*)>(
        "?CreateFrameWindow@COleControl@@MEAAPEAVCControlFrameWnd@@XZ")(control));
    CHECK(frame && *reinterpret_cast<void**>(frame + 0xe8) == control);
    HWND hwnd = *reinterpret_cast<HWND*>(frame + 0x40);
    CHECK(IsWindow(hwnd) && (GetWindowLongW(hwnd, GWL_STYLE) & WS_SYSMENU));
    CHECK(DestroyWindow(hwnd));
    load<void (*)(void*)>("??1COleControl@@UEAA@XZ")(control);
}

void checkFramePanes(void* frame, HWND root) {
    auto add = load<BOOL (*)(void*, void*, BOOL)>("?AddPane@CMDIFrameWndEx@@QEAAHPEAVCBasePane@@H@Z");
    auto insert = load<BOOL (*)(void*, void*, void*, BOOL)>("?InsertPane@CMDIFrameWndEx@@QEAAHPEAVCBasePane@@0H@Z");
    auto get = load<void* (*)(void*, UINT)>("?GetPane@CMDIFrameWndEx@@QEAAPEAVCBasePane@@I@Z");
    auto remove = load<void (*)(void*, void*, BOOL, BOOL, BOOL, void*)>(
        "?RemovePaneFromDockManager@CMDIFrameWndEx@@QEAAXPEAVCBasePane@@HHH0@Z");
    auto attach = load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z");
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    alignas(8) BYTE panes[2][0x1d8]{};
    for (UINT i = 0; i != 2; ++i) {
        load<void* (*)(void*)>("??0CBasePane@@QEAA@XZ")(panes[i]);
        HWND hwnd = CreateWindowExW(0, L"STATIC", nullptr, WS_CHILD, 0, 0, 50, 50,
            root, reinterpret_cast<HMENU>(UINT_PTR(401 + i)), nullptr, nullptr);
        CHECK(hwnd && attach(panes[i], hwnd));
    }
    CHECK(!get(frame, 401) && add(frame, panes[0], TRUE));
    CHECK(insert(frame, panes[1], panes[0], TRUE) && !insert(frame, panes[1], panes[0], FALSE));
    CHECK(get(frame, 401) == panes[0] && get(frame, 402) == panes[1]);
    for (auto& pane : panes) {
        remove(frame, pane, FALSE, FALSE, FALSE, nullptr);
        CHECK(DestroyWindow(detach(pane)));
        load<void (*)(void*)>("??1CBasePane@@UEAA@XZ")(pane);
    }
    CHECK(!get(frame, 401) && !get(frame, 402));
}

void checkWindowsDialog(BYTE* frame, HWND child) {
    auto enable = load<void (*)(void*, UINT, LPCWSTR, BOOL, BOOL)>(
        "?EnableWindowsDialog@CMDIFrameWndEx@@QEAAXIPEB_WHH@Z");
    enable(frame, 503, L"Windows...", TRUE, FALSE);
    CHECK(*reinterpret_cast<UINT*>(frame + 0x1f0) == 503);
    CHECK(*reinterpret_cast<BOOL*>(frame + 0x200) && !*reinterpret_cast<BOOL*>(frame + 0x204));
    alignas(8) BYTE dialog[0x298]{};
    load<void* (*)(void*, void*, BOOL)>("??0CMFCWindowsManagerDialog@@QEAA@PEAVCMDIFrameWndEx@@H@Z")(
        dialog, frame, FALSE);
    HWND hwnd = CreateWindowExW(0, L"STATIC", L"Windows", WS_POPUP, 0, 0, 300, 240,
        nullptr, nullptr, nullptr, nullptr);
    HWND list = CreateWindowExW(0, L"LISTBOX", nullptr, WS_CHILD | WS_VISIBLE | LBS_MULTIPLESEL,
        0, 0, 260, 100, hwnd, reinterpret_cast<HMENU>(0x421b), nullptr, nullptr);
    CHECK(hwnd && list);
    CHECK(load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z")(dialog, hwnd));
    CHECK(slot<BOOL (*)(void*)>(dialog, 96)(dialog));
    CHECK(SendMessageW(list, LB_GETCOUNT, 0, 0) == 1);
    CHECK(SendMessageW(list, LB_GETITEMDATA, 0, 0) == reinterpret_cast<LRESULT>(child));
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    CHECK(detach(dialog) == hwnd && DestroyWindow(hwnd));
    slot<void* (*)(void*, unsigned)>(dialog, 1)(dialog, 0);
}

int paints;
LRESULT CALLBACK childProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PRINTCLIENT && (lp & PRF_CLIENT)) {
        auto dc = reinterpret_cast<HDC>(wp);
        CHECK(GetCurrentObject(dc, OBJ_BITMAP));
        ++paints;
        return 0;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

void checkTaskbar(void* app, void* frame, void* child, HWND window) {
    auto enable = load<BOOL (*)(void*, BOOL)>("?EnableTaskbarInteraction@CWinApp@@QEAAHH@Z");
    auto supported = load<BOOL (*)(void*)>("?IsTaskbarTabsSupportEnabled@CMDIChildWndEx@@QEAAHXZ");
    auto registered = load<BOOL (*)(void*)>("?IsRegisteredWithTaskbarTabs@CMDIChildWndEx@@QEAAHXZ");
    auto reg = load<void (*)(void*, void*)>("?RegisterTaskbarTab@CMDIChildWndEx@@UEAAXPEAV1@@Z");
    auto unreg = load<void (*)(void*, BOOL)>("?UnregisterTaskbarTab@CMDIChildWndEx@@QEAAXH@Z");
    auto invalidate = load<BOOL (*)(void*)>("?InvalidateIconicBitmaps@CMDIChildWndEx@@QEAAHXZ");
    auto count = load<int (*)(void*)>("?GetRegisteredWithTaskBarMDIChildCount@CMDIFrameWndEx@@QEAAHXZ");
    CHECK(!supported(child) && !registered(child));
    reg(child, nullptr);
    CHECK(!registered(child));
    CHECK(enable(app, TRUE) && supported(child));
    LONG style = GetWindowLongW(window, GWL_STYLE);
    SetWindowLongW(window, GWL_STYLE, style | WS_SYSMENU);
    CHECK(!supported(child));
    SetWindowLongW(window, GWL_STYLE, style);
    // No COM initialization. The off-screen proxy also works without Explorer.
    reg(child, nullptr);
    CHECK(registered(child) && count(frame) == 1 && invalidate(child));
    HWND proxy = FindWindowW(L"AFX_SUPERBAR_TAB", L"OpenMFC frame test");
    CHECK(proxy && !IsWindowVisible(proxy));
    reg(child, nullptr);
    CHECK(count(frame) == 1);
    load<void (*)(void*, LPCWSTR)>("?SetTaskbarTabText@CMDIChildWndEx@@MEAAXPEB_W@Z")(child, L"New title");
    wchar_t text[64]{};
    CHECK(GetWindowTextW(proxy, text, 64) && !lstrcmpW(text, L"New title"));
    HICON icon = LoadIconW(nullptr, IDI_INFORMATION);
    load<void (*)(void*, HICON)>("?UpdateTaskbarTabIcon@CMDIChildWndEx@@UEAAXPEAUHICON__@@@Z")(child, icon);
    CHECK(SendMessageW(proxy, WM_GETICON, ICON_SMALL, 0) == reinterpret_cast<LRESULT>(icon));
    auto clip = load<void (*)(void*, BOOL)>("?EnableTaskbarThumbnailClipRect@CMDIChildWndEx@@QEAAXH@Z");
    clip(child, FALSE);
    CHECK(invalidate(child));
    clip(child, TRUE);
    load<void (*)(void*, WPARAM, LPARAM)>("?OnSendIconicLivePreviewBitmap@CMDIChildWndEx@@IEAAX_K_J@Z")(child, 0, 0);
    load<void (*)(void*, WPARAM, LPARAM)>("?OnSendIconicThumbnail@CMDIChildWndEx@@IEAAX_K_J@Z")(child, 0, 0);
    CHECK(paints == 2);
    unreg(child, TRUE);
    CHECK(!IsWindow(proxy) && !registered(child) && !invalidate(child) && count(frame) == 0);
    unreg(child, FALSE);
    CHECK(enable(app, FALSE) && !supported(child));
}
}

int main() {
    dll = LoadLibraryW(L"openmfc.dll");
    CHECK(dll);
    auto init = load<BOOL (*)(HINSTANCE, HINSTANCE, LPWSTR, int)>("?AfxWinInit@@YAHPEAUHINSTANCE__@@0PEA_WH@Z");
    CHECK(init(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    alignas(8) BYTE app[0x178]{}, frame[0x4710]{}, child[0x818]{};
    load<void* (*)(void*, LPCWSTR)>("??0CWinApp@@QEAA@PEB_W@Z")(app, L"Frame test");
    load<void* (*)(void*)>("??0CMDIFrameWndEx@@IEAA@XZ")(frame);
    load<void* (*)(void*)>("??0CMDIChildWndEx@@IEAA@XZ")(child);
    HWND root = CreateWindowExW(0, L"STATIC", L"Frame", WS_OVERLAPPEDWINDOW,
        0, 0, 400, 300, nullptr, nullptr, nullptr, nullptr);
    WNDCLASSW cls{};
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpfnWndProc = childProc;
    cls.lpszClassName = L"OpenMFCFrameTest";
    CHECK(root && RegisterClassW(&cls));
    HWND client = CreateWindowExW(0, L"STATIC", nullptr, WS_CHILD, 0, 0, 300, 200, root, nullptr, nullptr, nullptr);
    HWND window = CreateWindowExW(0, cls.lpszClassName, L"OpenMFC frame test", WS_CHILD,
        0, 0, 160, 120, client, nullptr, cls.hInstance, nullptr);
    CHECK(client && window);
    *reinterpret_cast<HWND*>(frame + 0x1d8) = client; // CMDIFrameWnd::m_hWndMDIClient
    auto attach = load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z");
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    CHECK(attach(frame, root) && attach(child, window));
    checkTaskbar(app, frame, child, window);
    auto help = load<LRESULT (*)(void*, WPARAM, LPARAM)>("?OnCommandHelp@CMDIFrameWnd@@IEAA_J_K_J@Z");
    CHECK(help(frame, 0, 0x1002b) == TRUE);
    *reinterpret_cast<UINT*>(frame + 0x168) = 43;
    CHECK(help(frame, 0, 0) == TRUE);
    checkFramePanes(frame, root);
    checkWindowsDialog(frame, window);
    checkControlFrame();
    CHECK(detach(child) == window && detach(frame) == root);
    CHECK(DestroyWindow(root));
    load<void (*)(void*)>("??1CMDIChildWndEx@@MEAA@XZ")(child);
    load<void (*)(void*)>("??1CMDIFrameWndEx@@MEAA@XZ")(frame);
    load<void (*)(void*)>("??1CWinApp@@UEAA@XZ")(app);
    std::puts("Frame tests passed");
}
