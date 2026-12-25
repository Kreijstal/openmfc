// x64 MSVC ABI. Run with openmfc.dll beside the executable and link user32, gdi32 and ole32.
#include <windows.h>
#include <objbase.h>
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

void checkToolbarCustomization(void* frame) {
    alignas(8) BYTE bar[0x1350]{}, extra[0x88]{}, button[0x198]{};
    FillMemory(button, sizeof(button), 0xcd);
    CHECK(load<void* (*)(void*)>("??0CMFCCustomizeButton@@QEAA@XZ")(button) == button);
    CHECK(*reinterpret_cast<void**>(button + 0x160) && !*reinterpret_cast<void**>(button + 0x168));
    CHECK(*reinterpret_cast<INT_PTR*>(button + 0x190) == 10);
    auto measure = load<SIZE* (*)(void*, SIZE*, void*, const SIZE*, BOOL)>(
        "?OnCalculateSize@CMFCCustomizeButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z");
    SIZE size{}, suggested{26, 22};
    CHECK(measure(button, &size, nullptr, &suggested, TRUE) == &size && size.cx > 4 && size.cy == 22);
    CHECK(measure(button, &size, nullptr, &suggested, FALSE) == &size && size.cx == 26 && size.cy > 4);
    load<void (*)(void*)>("??1CMFCCustomizeButton@@UEAA@XZ")(button);
    auto* descriptor = load<void* (*)()>("?GetThisClass@CMFCCustomizeButton@@SAPEAUCRuntimeClass@@XZ")();
    auto* created = load<void* (*)(void*)>("?CreateObject@CRuntimeClass@@QEAAPEAVCObject@@XZ")(descriptor);
    CHECK(created && slot<void* (*)(void*)>(created, 0)(created) == descriptor);
    slot<void* (*)(void*, UINT)>(created, 1)(created, 1);

    CHECK(load<void* (*)(void*)>("??0CMFCToolBar@@QEAA@XZ")(bar) == bar);
    CHECK(load<BOOL (*)(void*, void*, DWORD, UINT)>("?Create@CMFCToolBar@@UEAAHPEAVCWnd@@KI@Z")(
        bar, frame, WS_CHILD | WS_VISIBLE, 0x8123));
    const UINT commands[]{101, 102};
    CHECK(load<BOOL (*)(void*, const UINT*, int, BOOL)>("?SetButtons@CMFCToolBar@@UEAAHPEBIHH@Z")(
        bar, commands, 2, TRUE));
    auto getButton = load<BYTE* (*)(void*, int)>("?GetButton@CMFCToolBar@@QEBAPEAVCMFCToolBarButton@@H@Z");
    auto insertDefault = load<int (*)(void*, const void*, int)>(
        "?InsertResetStateButton@CMFCToolBar@@IEAAHAEBVCMFCToolBarButton@@H@Z");
    auto removeDefault = load<BOOL (*)(void*, UINT)>(
        "?RemoveResetStateButton@CMFCToolBar@@IEAAHI@Z");
    CHECK(removeDefault(bar, 102));
    CHECK(load<void* (*)(void*, UINT, int, LPCWSTR, BOOL, BOOL)>(
        "??0CMFCToolBarButton@@QEAA@IHPEB_WHH@Z")(extra, 310, -1, L"Extra", FALSE, FALSE) == extra);
    CHECK(insertDefault(bar, extra, -1) == 1);
    load<void (*)(void*)>("??1CMFCToolBarButton@@UEAA@XZ")(extra);

    auto enable = load<void (*)(void*, BOOL, int, UINT, BOOL)>("?EnableCustomizeButton@CMFCToolBar@@QEAAXHHIH@Z");
    enable(bar, TRUE, 902, 0, TRUE);
    auto* options = *reinterpret_cast<BYTE**>(bar + 0x1300);
    CHECK(options && *reinterpret_cast<void**>(options + 0x140) == bar);
    auto active = load<BYTE* (*)()>("?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ");
    auto getItem = load<BYTE* (*)(void*, int)>(
        "?GetMenuItem@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@H@Z");
    auto count = load<int (*)(void*)>("?GetMenuItemCount@CMFCPopupMenu@@QEBAHXZ");
    auto open = load<BOOL (*)(void*, void*)>("?OpenPopupMenu@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@@Z");
    auto close = load<void (*)(void*, BOOL)>("?CloseMenu@CMFCPopupMenu@@QEAAXH@Z");
    CHECK(open(options, bar));
    auto* root = active();
    CHECK(root && count(root) == 1);
    auto descend = [&] {
        auto* menu = active();
        HWND window = *reinterpret_cast<HWND*>(menu + 0x40);
        SendMessageW(window, WM_KEYDOWN, VK_HOME, 0);
        SendMessageW(window, WM_KEYDOWN, VK_RIGHT, 0);
        CHECK(active() && active() != menu);
    };
    descend();
    descend();
    auto* pane = active();
    CHECK(count(pane) == 5);
    auto present = load<BOOL (*)(UINT)>("?IsCommandExist@CMFCCustomizeMenuButton@@SAHI@Z");
    CHECK(present(101) && present(102) && !present(310));
    CHECK(*reinterpret_cast<UINT*>(getItem(pane, 1) + 0x24) == 310);
    CHECK(*reinterpret_cast<UINT*>(getItem(pane, 4) + 0x128) == 0x4278);
    auto click = load<BOOL (*)(void*)>("?OnClickMenuItem@CMFCCustomizeMenuButton@@MEAAHXZ");
    auto* visible = reinterpret_cast<BOOL*>(getButton(bar, 0) + 0x64);
    CHECK(*visible && click(getItem(pane, 0)) && !*visible);
    CHECK(click(getItem(pane, 0)) && *visible);
    CHECK(click(getItem(pane, 1)) && present(310));
    CHECK(*reinterpret_cast<UINT*>(getButton(bar, 1) + 0x24) == 310);
    close(root, TRUE);
    CHECK(!active());
    enable(bar, TRUE, 902, 0, FALSE);
    CHECK(open(options, bar));
    CHECK(count(active()) == 1 && *reinterpret_cast<UINT*>(getItem(active(), 0) + 0x24) == 902);
    load<void (*)(void*)>("?OnCancelMode@CMFCCustomizeButton@@UEAAXXZ")(options);
    CHECK(!active());

    // The exported command handler resolves the popup index through the non-owning
    // invisible-button list and posts the toolbar command to its parent.
    auto add = load<void (*)(void*, void*)>("?AddTail@CObList@@QEAAXPEAV1@@Z");
    add(options + 0x160, bar + 0x11f8); // Borrow both reset buttons as overflow items.
    CHECK(open(options, bar) && count(active()) == 4);
    CHECK(*reinterpret_cast<UINT*>(getItem(active(), 0) + 0x24) == 101);
    close(active(), TRUE);
    alignas(8) BYTE popupBar[0x1420]{};
    CHECK(load<void* (*)(void*)>("??0CMFCPopupMenuBar@@QEAA@XZ")(popupBar) == popupBar);
    CHECK(load<BOOL (*)(void*, const UINT*, int, BOOL)>("?SetButtons@CMFCToolBar@@UEAAHPEBIHH@Z")(
        popupBar, commands, 2, FALSE));
    auto invoke = load<BOOL (*)(void*, void*, void*)>(
        "?InvokeCommand@CMFCCustomizeButton@@UEAAHPEAVCMFCPopupMenuBar@@PEBVCMFCToolBarButton@@@Z");
    CHECK(!invoke(options, popupBar, getButton(bar, 0)));
    CHECK(invoke(options, popupBar, getButton(popupBar, 0)));
    MSG message{};
    HWND owner = *reinterpret_cast<HWND*>(static_cast<BYTE*>(frame) + 0x40);
    CHECK(PeekMessageW(&message, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && message.wParam == 101);
    load<void (*)(void*)>("??1CMFCPopupMenuBar@@UEAA@XZ")(popupBar);
    load<void (*)(void*)>("??1CMFCToolBar@@UEAA@XZ")(bar);
}

void checkFrameInput(void* frame, HWND root) {
    alignas(8) BYTE impl[0x190]{};
    CHECK(load<void* (*)(void*, void*)>("??0CFrameImpl@@QEAA@PEAVCFrameWnd@@@Z")(impl, frame) == impl);
    auto key = load<BOOL (*)(void*, int, BOOL*)>("?ProcessKeyboard@CFrameImpl@@IEAAHHPEAH@Z");
    auto move = load<BOOL (*)(void*, POINT)>("?ProcessMouseMove@CFrameImpl@@IEAAHUtagPOINT@@@Z");
    auto click = load<BOOL (*)(void*, UINT, POINT, HWND)>(
        "?ProcessMouseClick@CFrameImpl@@IEAAHIUtagPOINT@@PEAUHWND__@@@Z");
    BOOL accel = FALSE;
    CHECK(!key(impl, VK_F4, &accel) && accel);
    HMENU items = CreatePopupMenu();
    CHECK(items && AppendMenuW(items, MF_STRING, 101, L"First") && AppendMenuW(items, MF_STRING, 102, L"Second"));
    // A menu deletes itself when it closes.
    auto create = [] {
        auto* type = load<void* (*)()>("?GetThisClass@CMFCPopupMenu@@SAPEAUCRuntimeClass@@XZ")();
        return static_cast<BYTE*>(load<void* (*)(void*)>("?CreateObject@CRuntimeClass@@QEAAPEAVCObject@@XZ")(type));
    };
    BYTE* menu = create();
    CHECK(menu);
    auto open = load<BOOL (*)(void*, void*, int, int, HMENU, BOOL, BOOL)>(
        "?Create@CMFCPopupMenu@@UEAAHPEAVCWnd@@HHPEAUHMENU__@@HH@Z");
    auto selected = load<BYTE* (*)(void*)>("?GetSelItem@CMFCPopupMenu@@QEAAPEAVCMFCToolBarMenuButton@@XZ");
    auto active = load<void* (*)()>("?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ");
    CHECK(open(menu, frame, 200, 200, items, FALSE, FALSE) && active() == menu);
    CHECK(key(impl, VK_HOME, &accel) && accel);
    CHECK(selected(menu) && *reinterpret_cast<UINT*>(selected(menu) + 0x24) == 101);
    CHECK(key(impl, VK_DOWN, nullptr));
    CHECK(selected(menu) && *reinterpret_cast<UINT*>(selected(menu) + 0x24) == 102);
    HWND popup = *reinterpret_cast<HWND*>(menu + 0x40);
    RECT bounds{};
    CHECK(GetWindowRect(popup, &bounds));
    const POINT inside{bounds.left + 5, bounds.top + 5};
    const POINT outside{bounds.left - 10, bounds.top - 10};
    CHECK(!move(impl, inside) && move(impl, outside));
    CHECK(!click(impl, WM_LBUTTONDOWN, inside, popup) && active() == menu);
    CHECK(!click(impl, WM_LBUTTONDOWN, outside, root) && !active());
    // A closed menu destroys its menu handle.
    CHECK(!IsMenu(items));
    items = CreatePopupMenu();
    CHECK(items && AppendMenuW(items, MF_STRING, 101, L"First"));
    menu = create();
    CHECK(menu && open(menu, frame, 200, 200, items, FALSE, FALSE));
    CHECK(key(impl, VK_ESCAPE, nullptr) && !active());
    CHECK(!IsMenu(items));
    load<void (*)(void*)>("??1CFrameImpl@@UEAA@XZ")(impl);
}

void checkControlFrame() {
    alignas(8) BYTE control[0x390]{};
    load<void* (*)(void*)>("??0COleControl@@QEAA@XZ")(control);
    auto* frame = static_cast<BYTE*>(load<void* (*)(void*)>(
        "?CreateFrameWindow@COleControl@@MEAAPEAVCControlFrameWnd@@XZ")(control));
    CHECK(frame && *reinterpret_cast<void**>(frame + 0xe8) == control);
    HWND hwnd = *reinterpret_cast<HWND*>(frame + 0x40);
    CHECK(IsWindow(hwnd) && (GetWindowLongW(hwnd, GWL_STYLE) & WS_SYSMENU));
    wchar_t className[40];
    CHECK(GetClassNameW(hwnd, className, 40) && !lstrcmpW(className, L"AfxWnd140u"));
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

void checkFullScreen() {
    // Include a guard after each SDK object. The imported constructors write
    // into storage supplied by the caller, including a derived class's base.
    alignas(8) BYTE app[0x1c8 + 0x40]{}, frame[0x6f0 + 8]{};
    FillMemory(app + 0x1c8, 0x40, 0xcd);
    FillMemory(frame + 0x6f0, 8, 0xcd);
    load<void* (*)(void*, BOOL)>("??0CWinAppEx@@QEAA@H@Z")(app, FALSE);
    load<void* (*)(void*)>("??0CFrameWndEx@@IEAA@XZ")(frame);
    CHECK(!*reinterpret_cast<BOOL*>(app + 0x1bc));
    CHECK(app[0x1c8] == 0xcd && frame[0x6f0] == 0xcd);
    HWND hwnd = CreateWindowExW(0, L"STATIC", L"Main", WS_OVERLAPPEDWINDOW,
        10, 10, 350, 240, nullptr, nullptr, nullptr, nullptr);
    CHECK(hwnd && load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z")(frame, hwnd));
    RECT before{}, after{};
    CHECK(GetWindowRect(hwnd, &before));
    auto toggle = load<void (*)(void*)>("?ShowFullScreen@CFullScreenImpl@@QEAAXXZ");
    BYTE* fullScreen = frame + 0x1f0 + 0x128;
    auto& active = *reinterpret_cast<BOOL*>(fullScreen + 0x20);
    auto& command = *reinterpret_cast<UINT*>(fullScreen + 0x40);
    CHECK(command == UINT(-1) && !active);
    toggle(fullScreen);
    CHECK(!active);
    command = 0x8141;
    toggle(fullScreen);
    CHECK(active);
    MINMAXINFO info{};
    load<void (*)(void*, MINMAXINFO*)>("?OnGetMinMaxInfo@CFrameWndEx@@QEAAXPEAUtagMINMAXINFO@@@Z")(frame, &info);
    CHECK(info.ptMaxSize.x > 0 && info.ptMaxSize.y > 0);
    CHECK(info.ptMaxSize.x == info.ptMaxTrackSize.x && info.ptMaxSize.y == info.ptMaxTrackSize.y);
    toggle(fullScreen);
    CHECK(!active && GetWindowRect(hwnd, &after) && EqualRect(&before, &after));
    CHECK(load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ")(frame) == hwnd);
    CHECK(DestroyWindow(hwnd));
    load<void (*)(void*)>("??1CFrameWndEx@@MEAA@XZ")(frame);
    load<void (*)(void*)>("??1CWinAppEx@@UEAA@XZ")(app);
    CHECK(app[0x1c8] == 0xcd && frame[0x6f0] == 0xcd);
}

void checkTaskbar(void* app, void* frame, void* child, HWND window) {
    auto enable = load<BOOL (*)(void*, BOOL)>("?EnableTaskbarInteraction@CWinApp@@QEAAHH@Z");
    auto supported = load<BOOL (*)(void*)>("?IsTaskbarTabsSupportEnabled@CMDIChildWndEx@@QEAAHXZ");
    auto registered = load<BOOL (*)(void*)>("?IsRegisteredWithTaskbarTabs@CMDIChildWndEx@@QEAAHXZ");
    auto reg = load<void (*)(void*, void*)>("?RegisterTaskbarTab@CMDIChildWndEx@@UEAAXPEAV1@@Z");
    auto unreg = load<void (*)(void*, BOOL)>("?UnregisterTaskbarTab@CMDIChildWndEx@@QEAAXH@Z");
    auto invalidate = load<BOOL (*)(void*)>("?InvalidateIconicBitmaps@CMDIChildWndEx@@QEAAHXZ");
    auto count = load<int (*)(void*)>("?GetRegisteredWithTaskBarMDIChildCount@CMDIFrameWndEx@@QEAAHXZ");
    CHECK(enable(app, FALSE));
    CHECK(!supported(child) && !registered(child));
    reg(child, nullptr);
    CHECK(!registered(child));
    CHECK(enable(app, TRUE) && supported(child));
    LONG style = GetWindowLongW(window, GWL_STYLE);
    SetWindowLongW(window, GWL_STYLE, style | WS_SYSMENU);
    CHECK(!supported(child));
    SetWindowLongW(window, GWL_STYLE, style);
    // The proxy remains usable if MFC cannot initialize a single-threaded
    // COM apartment for the shell. Keep this independent of Explorer.
    CHECK(SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)));
    CHECK(!load<void* (*)(void*)>("?GetITaskbarList3@CWinApp@@QEAAPEAUITaskbarList3@@XZ")(app));
    reg(child, nullptr);
    CHECK(registered(child) && count(frame) == 1 && invalidate(child));
    HWND proxy = FindWindowW(nullptr, L"OpenMFC frame test");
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
    load<void (*)(void*, WPARAM, LPARAM)>("?OnSendIconicThumbnail@CMDIChildWndEx@@IEAAX_K_J@Z")(child, 0, MAKELPARAM(60, 100));
    CHECK(paints == 2);
    unreg(child, TRUE);
    CHECK(!IsWindow(proxy) && !registered(child) && !invalidate(child) && count(frame) == 0);
    unreg(child, FALSE);
    CHECK(enable(app, FALSE) && !supported(child));
    CoUninitialize();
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
    checkFrameInput(frame, root);
    checkToolbarCustomization(frame);
    checkFramePanes(frame, root);
    checkWindowsDialog(frame, window);
    checkControlFrame();
    CHECK(detach(child) == window && detach(frame) == root);
    CHECK(DestroyWindow(root));
    load<void (*)(void*)>("??1CMDIChildWndEx@@MEAA@XZ")(child);
    load<void (*)(void*)>("??1CMDIFrameWndEx@@MEAA@XZ")(frame);
    load<void (*)(void*)>("??1CWinApp@@UEAA@XZ")(app);
    checkFullScreen();
    std::puts("Frame tests passed");
}
