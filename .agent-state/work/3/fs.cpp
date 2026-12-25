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
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<void* (*)(void*)>("??0CMFCCustomizeButton@@QEAA@XZ")(button) == button);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<void**>(button + 0x160) && !*reinterpret_cast<void**>(button + 0x168));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<INT_PTR*>(button + 0x190) == 10);
    auto measure = load<SIZE* (*)(void*, SIZE*, void*, const SIZE*, BOOL)>(
        "?OnCalculateSize@CMFCCustomizeButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z");
    SIZE size{}, suggested{26, 22};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(measure(button, &size, nullptr, &suggested, TRUE) == &size && size.cx > 4 && size.cy == 22);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(measure(button, &size, nullptr, &suggested, FALSE) == &size && size.cx == 26 && size.cy > 4);
    load<void (*)(void*)>("??1CMFCCustomizeButton@@UEAA@XZ")(button);
    auto* descriptor = load<void* (*)()>("?GetThisClass@CMFCCustomizeButton@@SAPEAUCRuntimeClass@@XZ")();
    auto* created = load<void* (*)(void*)>("?CreateObject@CRuntimeClass@@QEAAPEAVCObject@@XZ")(descriptor);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(created && slot<void* (*)(void*)>(created, 0)(created) == descriptor);
    slot<void* (*)(void*, UINT)>(created, 1)(created, 1);

    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<void* (*)(void*)>("??0CMFCToolBar@@QEAA@XZ")(bar) == bar);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<BOOL (*)(void*, void*, DWORD, UINT)>("?Create@CMFCToolBar@@UEAAHPEAVCWnd@@KI@Z")(
        bar, frame, WS_CHILD | WS_VISIBLE, 0x8123));
    const UINT commands[]{101, 102};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<BOOL (*)(void*, const UINT*, int, BOOL)>("?SetButtons@CMFCToolBar@@UEAAHPEBIHH@Z")(
        bar, commands, 2, TRUE));
    auto getButton = load<BYTE* (*)(void*, int)>("?GetButton@CMFCToolBar@@QEBAPEAVCMFCToolBarButton@@H@Z");
    auto insertDefault = load<int (*)(void*, const void*, int)>(
        "?InsertResetStateButton@CMFCToolBar@@IEAAHAEBVCMFCToolBarButton@@H@Z");
    auto removeDefault = load<BOOL (*)(void*, UINT)>(
        "?RemoveResetStateButton@CMFCToolBar@@IEAAHI@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(removeDefault(bar, 102));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<void* (*)(void*, UINT, int, LPCWSTR, BOOL, BOOL)>(
        "??0CMFCToolBarButton@@QEAA@IHPEB_WHH@Z")(extra, 310, -1, L"Extra", FALSE, FALSE) == extra);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(insertDefault(bar, extra, -1) == 1);
    load<void (*)(void*)>("??1CMFCToolBarButton@@UEAA@XZ")(extra);

    auto enable = load<void (*)(void*, BOOL, int, UINT, BOOL)>("?EnableCustomizeButton@CMFCToolBar@@QEAAXHHIH@Z");
    enable(bar, TRUE, 902, 0, TRUE);
    auto* options = *reinterpret_cast<BYTE**>(bar + 0x1300);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(options && *reinterpret_cast<void**>(options + 0x140) == bar);
    auto active = load<BYTE* (*)()>("?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ");
    auto getItem = load<BYTE* (*)(void*, int)>(
        "?GetMenuItem@CMFCPopupMenu@@QEBAPEAVCMFCToolBarMenuButton@@H@Z");
    auto count = load<int (*)(void*)>("?GetMenuItemCount@CMFCPopupMenu@@QEBAHXZ");
    auto open = load<BOOL (*)(void*, void*)>("?OpenPopupMenu@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@@Z");
    auto close = load<void (*)(void*, BOOL)>("?CloseMenu@CMFCPopupMenu@@QEAAXH@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(open(options, bar));
    auto* root = active();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(root && count(root) == 1);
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
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(count(pane) == 5);
    auto present = load<BOOL (*)(UINT)>("?IsCommandExist@CMFCCustomizeMenuButton@@SAHI@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(present(101) && present(102) && !present(310));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<UINT*>(getItem(pane, 1) + 0x24) == 310);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<UINT*>(getItem(pane, 4) + 0x128) == 0x4278);
    auto click = load<BOOL (*)(void*)>("?OnClickMenuItem@CMFCCustomizeMenuButton@@MEAAHXZ");
    auto* visible = reinterpret_cast<BOOL*>(getButton(bar, 0) + 0x64);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*visible && click(getItem(pane, 0)) && !*visible);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(click(getItem(pane, 0)) && *visible);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(click(getItem(pane, 1)) && present(310));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<UINT*>(getButton(bar, 1) + 0x24) == 310);
    close(root, TRUE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!active());
    enable(bar, TRUE, 902, 0, FALSE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(open(options, bar));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(count(active()) == 1 && *reinterpret_cast<UINT*>(getItem(active(), 0) + 0x24) == 902);
    load<void (*)(void*)>("?OnCancelMode@CMFCCustomizeButton@@UEAAXXZ")(options);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!active());

    // The exported command handler resolves the popup index through the non-owning
    // invisible-button list and posts the toolbar command to its parent.
    auto add = load<void (*)(void*, void*)>("?AddTail@CObList@@QEAAXPEAV1@@Z");
    add(options + 0x160, bar + 0x11f8); // Borrow both reset buttons as overflow items.
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(open(options, bar) && count(active()) == 4);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<UINT*>(getItem(active(), 0) + 0x24) == 101);
    close(active(), TRUE);
    alignas(8) BYTE popupBar[0x1420]{};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<void* (*)(void*)>("??0CMFCPopupMenuBar@@QEAA@XZ")(popupBar) == popupBar);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<BOOL (*)(void*, const UINT*, int, BOOL)>("?SetButtons@CMFCToolBar@@UEAAHPEBIHH@Z")(
        popupBar, commands, 2, FALSE));
    auto invoke = load<BOOL (*)(void*, void*, void*)>(
        "?InvokeCommand@CMFCCustomizeButton@@UEAAHPEAVCMFCPopupMenuBar@@PEBVCMFCToolBarButton@@@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!invoke(options, popupBar, getButton(bar, 0)));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(invoke(options, popupBar, getButton(popupBar, 0)));
    MSG message{};
    HWND owner = *reinterpret_cast<HWND*>(static_cast<BYTE*>(frame) + 0x40);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(PeekMessageW(&message, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && message.wParam == 101);
    load<void (*)(void*)>("??1CMFCPopupMenuBar@@UEAA@XZ")(popupBar);
    load<void (*)(void*)>("??1CMFCToolBar@@UEAA@XZ")(bar);
}

void checkFrameInput(void* frame, HWND root) {
    alignas(8) BYTE impl[0x190]{};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<void* (*)(void*, void*)>("??0CFrameImpl@@QEAA@PEAVCFrameWnd@@@Z")(impl, frame) == impl);
    auto key = load<BOOL (*)(void*, int, BOOL*)>("?ProcessKeyboard@CFrameImpl@@IEAAHHPEAH@Z");
    auto move = load<BOOL (*)(void*, POINT)>("?ProcessMouseMove@CFrameImpl@@IEAAHUtagPOINT@@@Z");
    auto click = load<BOOL (*)(void*, UINT, POINT, HWND)>(
        "?ProcessMouseClick@CFrameImpl@@IEAAHIUtagPOINT@@PEAUHWND__@@@Z");
    BOOL accel = FALSE;
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!key(impl, VK_F4, &accel) && accel);
    HMENU items = CreatePopupMenu();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(items && AppendMenuW(items, MF_STRING, 101, L"First") && AppendMenuW(items, MF_STRING, 102, L"Second"));
    // A menu deletes itself when it closes.
    auto create = [] {
        auto* type = load<void* (*)()>("?GetThisClass@CMFCPopupMenu@@SAPEAUCRuntimeClass@@XZ")();
        return static_cast<BYTE*>(load<void* (*)(void*)>("?CreateObject@CRuntimeClass@@QEAAPEAVCObject@@XZ")(type));
    };
    BYTE* menu = create();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(menu);
    auto open = load<BOOL (*)(void*, void*, int, int, HMENU, BOOL, BOOL)>(
        "?Create@CMFCPopupMenu@@UEAAHPEAVCWnd@@HHPEAUHMENU__@@HH@Z");
    auto selected = load<BYTE* (*)(void*)>("?GetSelItem@CMFCPopupMenu@@QEAAPEAVCMFCToolBarMenuButton@@XZ");
    auto active = load<void* (*)()>("?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(open(menu, frame, 200, 200, items, FALSE, FALSE) && active() == menu);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(key(impl, VK_HOME, &accel) && accel);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(selected(menu) && *reinterpret_cast<UINT*>(selected(menu) + 0x24) == 101);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(key(impl, VK_DOWN, nullptr));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(selected(menu) && *reinterpret_cast<UINT*>(selected(menu) + 0x24) == 102);
    HWND popup = *reinterpret_cast<HWND*>(menu + 0x40);
    RECT bounds{};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(GetWindowRect(popup, &bounds));
    const POINT inside{bounds.left + 5, bounds.top + 5};
    const POINT outside{bounds.left - 10, bounds.top - 10};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!move(impl, inside) && move(impl, outside));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!click(impl, WM_LBUTTONDOWN, inside, popup) && active() == menu);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!click(impl, WM_LBUTTONDOWN, outside, root) && !active());
    // A closed menu destroys its menu handle.
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!IsMenu(items));
    items = CreatePopupMenu();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(items && AppendMenuW(items, MF_STRING, 101, L"First"));
    menu = create();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(menu && open(menu, frame, 200, 200, items, FALSE, FALSE));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(key(impl, VK_ESCAPE, nullptr) && !active());
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!IsMenu(items));
    load<void (*)(void*)>("??1CFrameImpl@@UEAA@XZ")(impl);
}

void checkControlFrame() {
    alignas(8) BYTE control[0x390]{};
    load<void* (*)(void*)>("??0COleControl@@QEAA@XZ")(control);
    auto* frame = static_cast<BYTE*>(load<void* (*)(void*)>(
        "?CreateFrameWindow@COleControl@@MEAAPEAVCControlFrameWnd@@XZ")(control));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(frame && *reinterpret_cast<void**>(frame + 0xe8) == control);
    HWND hwnd = *reinterpret_cast<HWND*>(frame + 0x40);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(IsWindow(hwnd) && (GetWindowLongW(hwnd, GWL_STYLE) & WS_SYSMENU));
    wchar_t className[40];
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(GetClassNameW(hwnd, className, 40) && !lstrcmpW(className, L"AfxWnd140u"));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(DestroyWindow(hwnd));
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
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!get(frame, 401) && add(frame, panes[0], TRUE));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(insert(frame, panes[1], panes[0], TRUE) && !insert(frame, panes[1], panes[0], FALSE));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(get(frame, 401) == panes[0] && get(frame, 402) == panes[1]);
    for (auto& pane : panes) {
        remove(frame, pane, FALSE, FALSE, FALSE, nullptr);
        CHECK(DestroyWindow(detach(pane)));
        load<void (*)(void*)>("??1CBasePane@@UEAA@XZ")(pane);
    }
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!get(frame, 401) && !get(frame, 402));
}

void checkWindowsDialog(BYTE* frame, HWND child) {
    auto enable = load<void (*)(void*, UINT, LPCWSTR, BOOL, BOOL)>(
        "?EnableWindowsDialog@CMDIFrameWndEx@@QEAAXIPEB_WHH@Z");
    enable(frame, 503, L"Windows...", TRUE, FALSE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<UINT*>(frame + 0x1f0) == 503);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(*reinterpret_cast<BOOL*>(frame + 0x200) && !*reinterpret_cast<BOOL*>(frame + 0x204));
    alignas(8) BYTE dialog[0x298]{};
    load<void* (*)(void*, void*, BOOL)>("??0CMFCWindowsManagerDialog@@QEAA@PEAVCMDIFrameWndEx@@H@Z")(
        dialog, frame, FALSE);
    HWND hwnd = CreateWindowExW(0, L"STATIC", L"Windows", WS_POPUP, 0, 0, 300, 240,
        nullptr, nullptr, nullptr, nullptr);
    HWND list = CreateWindowExW(0, L"LISTBOX", nullptr, WS_CHILD | WS_VISIBLE | LBS_MULTIPLESEL,
        0, 0, 260, 100, hwnd, reinterpret_cast<HMENU>(0x421b), nullptr, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(hwnd && list);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z")(dialog, hwnd));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(slot<BOOL (*)(void*)>(dialog, 96)(dialog));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(SendMessageW(list, LB_GETCOUNT, 0, 0) == 1);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(SendMessageW(list, LB_GETITEMDATA, 0, 0) == reinterpret_cast<LRESULT>(child));
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(detach(dialog) == hwnd && DestroyWindow(hwnd));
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
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!*reinterpret_cast<BOOL*>(app + 0x1bc));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(app[0x1c8] == 0xcd && frame[0x6f0] == 0xcd);
    HWND hwnd = CreateWindowExW(0, L"STATIC", L"Main", WS_OVERLAPPEDWINDOW,
        10, 10, 350, 240, nullptr, nullptr, nullptr, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(hwnd && load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z")(frame, hwnd));
    RECT before{}, after{};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(GetWindowRect(hwnd, &before));
    auto toggle = load<void (*)(void*)>("?ShowFullScreen@CFullScreenImpl@@QEAAXXZ");
    BYTE* fullScreen = frame + 0x1f0 + 0x128;
    auto& active = *reinterpret_cast<BOOL*>(fullScreen + 0x20);
    auto& command = *reinterpret_cast<UINT*>(fullScreen + 0x40);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(command == UINT(-1) && !active);
    toggle(fullScreen);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!active);
    command = 0x8141;
    toggle(fullScreen);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(active);
    MINMAXINFO info{};
    load<void (*)(void*, MINMAXINFO*)>("?OnGetMinMaxInfo@CFrameWndEx@@QEAAXPEAUtagMINMAXINFO@@@Z")(frame, &info);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(info.ptMaxSize.x > 0 && info.ptMaxSize.y > 0);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(info.ptMaxSize.x == info.ptMaxTrackSize.x && info.ptMaxSize.y == info.ptMaxTrackSize.y);
    toggle(fullScreen);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!active && GetWindowRect(hwnd, &after) && EqualRect(&before, &after));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ")(frame) == hwnd);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(DestroyWindow(hwnd));
    load<void (*)(void*)>("??1CFrameWndEx@@MEAA@XZ")(frame);
    load<void (*)(void*)>("??1CWinAppEx@@UEAA@XZ")(app);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(app[0x1c8] == 0xcd && frame[0x6f0] == 0xcd);
}

void checkTaskbar(void* app, void* frame, void* child, HWND window) {
    auto enable = load<BOOL (*)(void*, BOOL)>("?EnableTaskbarInteraction@CWinApp@@QEAAHH@Z");
    auto supported = load<BOOL (*)(void*)>("?IsTaskbarTabsSupportEnabled@CMDIChildWndEx@@QEAAHXZ");
    auto registered = load<BOOL (*)(void*)>("?IsRegisteredWithTaskbarTabs@CMDIChildWndEx@@QEAAHXZ");
    auto reg = load<void (*)(void*, void*)>("?RegisterTaskbarTab@CMDIChildWndEx@@UEAAXPEAV1@@Z");
    auto unreg = load<void (*)(void*, BOOL)>("?UnregisterTaskbarTab@CMDIChildWndEx@@QEAAXH@Z");
    auto invalidate = load<BOOL (*)(void*)>("?InvalidateIconicBitmaps@CMDIChildWndEx@@QEAAHXZ");
    auto count = load<int (*)(void*)>("?GetRegisteredWithTaskBarMDIChildCount@CMDIFrameWndEx@@QEAAHXZ");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(enable(app, FALSE));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!supported(child) && !registered(child));
    reg(child, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!registered(child));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(enable(app, TRUE) && supported(child));
    LONG style = GetWindowLongW(window, GWL_STYLE);
    SetWindowLongW(window, GWL_STYLE, style | WS_SYSMENU);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!supported(child));
    SetWindowLongW(window, GWL_STYLE, style);
    // The proxy remains usable if MFC cannot initialize a single-threaded
    // COM apartment for the shell. Keep this independent of Explorer.
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!load<void* (*)(void*)>("?GetITaskbarList3@CWinApp@@QEAAPEAUITaskbarList3@@XZ")(app));
    reg(child, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(registered(child) && count(frame) == 1 && invalidate(child));
    HWND proxy = FindWindowW(nullptr, L"OpenMFC frame test");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(proxy && !IsWindowVisible(proxy));
    reg(child, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(count(frame) == 1);
    load<void (*)(void*, LPCWSTR)>("?SetTaskbarTabText@CMDIChildWndEx@@MEAAXPEB_W@Z")(child, L"New title");
    wchar_t text[64]{};
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(GetWindowTextW(proxy, text, 64) && !lstrcmpW(text, L"New title"));
    HICON icon = LoadIconW(nullptr, IDI_INFORMATION);
    load<void (*)(void*, HICON)>("?UpdateTaskbarTabIcon@CMDIChildWndEx@@UEAAXPEAUHICON__@@@Z")(child, icon);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(SendMessageW(proxy, WM_GETICON, ICON_SMALL, 0) == reinterpret_cast<LRESULT>(icon));
    auto clip = load<void (*)(void*, BOOL)>("?EnableTaskbarThumbnailClipRect@CMDIChildWndEx@@QEAAXH@Z");
    clip(child, FALSE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(invalidate(child));
    clip(child, TRUE);
    load<void (*)(void*, WPARAM, LPARAM)>("?OnSendIconicLivePreviewBitmap@CMDIChildWndEx@@IEAAX_K_J@Z")(child, 0, 0);
    load<void (*)(void*, WPARAM, LPARAM)>("?OnSendIconicThumbnail@CMDIChildWndEx@@IEAAX_K_J@Z")(child, 0, MAKELPARAM(60, 100));
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(paints == 2);
    unreg(child, TRUE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(!IsWindow(proxy) && !registered(child) && !invalidate(child) && count(frame) == 0);
    unreg(child, FALSE);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(enable(app, FALSE) && !supported(child));
    CoUninitialize();
}
}

static LONG CALLBACK Trace(EXCEPTION_POINTERS* x) { if (x->ExceptionRecord->ExceptionCode != 0xe06d7363 && x->ExceptionRecord->ExceptionCode != 0xc0000005) return 0; void* s[50]; int n = RtlCaptureStackBackTrace(0, 50, s, nullptr); BYTE* b = (BYTE*)GetModuleHandleW(L"openmfc.dll"); printf("at"); for (int i = 0; i < n; ++i) if ((BYTE*)s[i] > b && (BYTE*)s[i] < b + 0x2000000) printf(" %llx", (ULONGLONG)((BYTE*)s[i] - b)); puts(""); fflush(stdout); return 0; }
int main() { AddVectoredExceptionHandler(1, Trace);
    dll = LoadLibraryW(L"openmfc.dll");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(dll);
    auto init = load<BOOL (*)(HINSTANCE, HINSTANCE, LPWSTR, int)>("?AfxWinInit@@YAHPEAUHINSTANCE__@@0PEA_WH@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(init(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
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
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(root && RegisterClassW(&cls));
    HWND client = CreateWindowExW(0, L"STATIC", nullptr, WS_CHILD, 0, 0, 300, 200, root, nullptr, nullptr, nullptr);
    HWND window = CreateWindowExW(0, cls.lpszClassName, L"OpenMFC frame test", WS_CHILD,
        0, 0, 160, 120, client, nullptr, cls.hInstance, nullptr);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(client && window);
    *reinterpret_cast<HWND*>(frame + 0x1d8) = client; // CMDIFrameWnd::m_hWndMDIClient
    auto attach = load<BOOL (*)(void*, HWND)>("?Attach@CWnd@@QEAAHPEAUHWND__@@@Z");
    auto detach = load<HWND (*)(void*)>("?Detach@CWnd@@QEAAPEAUHWND__@@XZ");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(attach(frame, root) && attach(child, window));
    checkTaskbar(app, frame, child, window);
    auto help = load<LRESULT (*)(void*, WPARAM, LPARAM)>("?OnCommandHelp@CMDIFrameWnd@@IEAA_J_K_J@Z");
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(help(frame, 0, 0x1002b) == TRUE);
    *reinterpret_cast<UINT*>(frame + 0x168) = 43;
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(help(frame, 0, 0) == TRUE);
    checkFrameInput(frame, root);
    checkToolbarCustomization(frame);
    checkFramePanes(frame, root);
    checkWindowsDialog(frame, window);
    checkControlFrame();
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(detach(child) == window && detach(frame) == root);
    std::fprintf(stdout,"%d\n",__LINE__); std::fflush(stdout); CHECK(DestroyWindow(root));
    load<void (*)(void*)>("??1CMDIChildWndEx@@MEAA@XZ")(child);
    load<void (*)(void*)>("??1CMDIFrameWndEx@@MEAA@XZ")(frame);
    load<void (*)(void*)>("??1CWinApp@@UEAA@XZ")(app);
    checkFullScreen();
    std::puts("Frame tests passed");
}
