// x64 ABI tests for ribbon objects created by the public DLL exports.
#include <windows.h>
#include <oleauto.h>
#include <oleacc.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

namespace {
HMODULE dll;

template<class Fn>
Fn* method(const char* name) {
    auto entry = ::GetProcAddress(dll, name);
    if (!entry) {
        std::printf("Missing export %s\n", name);
        std::exit(2);
    }
    return reinterpret_cast<Fn*>(entry);
}

#define CHECK(expr) do { if (!(expr)) { std::printf("FAIL line %d, %s\n", __LINE__, #expr); std::exit(1); } } while (0)

template<class T>
T field(const void* object, size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const BYTE*>(object) + offset, sizeof value);
    return value;
}

void CheckButtons(void* category) {
    auto addPanel = method<void*(void*, LPCWSTR, HICON, void*)>(
        "?AddPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEB_WPEAUHICON__@@PEAUCRuntimeClass@@@Z");
    auto makeButton = method<void*()>("?CreateObject@CMFCRibbonButton@@SAPEAVCObject@@XZ");
    auto makeGroup = method<void*()>("?CreateObject@CMFCRibbonButtonsGroup@@SAPEAVCObject@@XZ");
    auto setID = method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z");
    auto setText = method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z");
    auto addButton = method<void(void*, void*)>("?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto add = method<void(void*, void*)>("?Add@CMFCRibbonPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto find = method<void*(void*, UINT)>("?FindByID@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@I@Z");
    auto parent = method<void*(void*)>("?GetParentPanel@CMFCRibbonBaseElement@@UEBAPEAVCMFCRibbonPanel@@XZ");
    auto getSize = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonButtonsGroup@@UEAA?AVCSize@@PEAVCDC@@@Z");
    auto reposition = method<void(void*, void*, const RECT*)>("?RepositionMenu@CMFCRibbonPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z");
    auto hit = method<void*(void*, POINT, int)>("?HitTest@CMFCRibbonPanel@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z");
    auto first = method<void*(void*)>("?GetFirstTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ");
    auto last = method<void*(void*)>("?GetLastTabStop@CMFCRibbonPanel@@IEBAPEAVCMFCRibbonBaseElement@@XZ");
    auto onKey = method<int(void*, UINT)>("?OnKey@CMFCRibbonPanel@@UEAAHI@Z");
    auto focus = method<void*(void*)>("?GetFocused@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ");
    auto collapse = method<void(void*, void*)>("?ShowDefaultButton@CMFCRibbonPanel@@IEAAXPEAVCDC@@@Z");
    auto collapsed = method<int(void*)>("?IsCollapsed@CMFCRibbonPanel@@QEBAHXZ");
    auto copy = method<void(void*, void*)>("?CopyFrom@CMFCRibbonButtonsGroup@@MEAAXAEBVCMFCRibbonBaseElement@@@Z");

    void* panel = addPanel(category, L"Edit", nullptr, nullptr);
    void* group = makeGroup();
    void* left = makeButton();
    void* right = makeButton();
    CHECK(panel && group && left && right);
    setID(left, 101);
    setID(right, 102);
    setText(left, L"Cut");
    setText(right, L"Paste");
    addButton(group, left);
    addButton(group, right);
    add(panel, group);
    CHECK(find(group, 101) == left && find(group, 102) == right && !find(group, 103));
    CHECK(parent(right) == panel);
    SIZE size{};
    CHECK(getSize(group, &size, nullptr) == &size && size.cx > 0 && size.cy > 0);
    const RECT bounds{8, 4, 400, 120};
    reposition(panel, nullptr, &bounds);
    CHECK(hit(panel, {10, 7}, FALSE) == left);
    CHECK(hit(panel, {-1, -1}, FALSE) == nullptr);
    CHECK(first(panel) == left && last(panel) == right);
    CHECK(onKey(panel, VK_HOME) && focus(panel) == left);
    CHECK(onKey(panel, VK_RIGHT) && focus(panel) == right);
    CHECK(!onKey(panel, VK_F12));

    auto setKeys = method<void(void*, LPCWSTR, LPCWSTR)>("?SetKeys@CMFCRibbonBaseElement@@UEAAXPEB_W0@Z");
    auto keySize = method<SIZE*(void*, SIZE*, void*)>("?GetKeyTipSize@CMFCRibbonBaseElement@@UEAA?AVCSize@@PEAVCDC@@@Z");
    auto keyRect = method<RECT*(void*, RECT*, void*, int)>("?GetKeyTipRect@CMFCRibbonButton@@MEAA?AVCRect@@PEAVCDC@@H@Z");
    setKeys(right, L"PA", L"PM");
    CHECK(keySize(right, &size, nullptr) == &size && size.cx > 0 && size.cy > 0);
    RECT tip{};
    CHECK(keyRect(right, &tip, nullptr, FALSE) == &tip);
    CHECK(tip.right - tip.left == size.cx && tip.bottom - tip.top == size.cy);

    collapse(panel, nullptr);
    CHECK(collapsed(panel));
    reposition(panel, nullptr, &bounds);
    CHECK(!collapsed(panel) && first(panel) == left);
    void* other = makeGroup();
    copy(other, group);
    add(panel, other);
    CHECK(find(other, 102) && find(other, 102) != right);
    setID(right, 103);
    CHECK(find(other, 102) && !find(other, 103));
}

void CheckEdit(void* bar) {
    auto ctor = method<void*(void*, UINT, int, LPCWSTR, int)>("??0CMFCRibbonEdit@@QEAA@IHPEB_WH@Z");
    auto dtor = method<void(void*)>("??1CMFCRibbonEdit@@UEAA@XZ");
    auto create = method<void*(void*, void*, DWORD)>(
        "?CreateEdit@CMFCRibbonEdit@@UEAAPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@K@Z");
    auto focus = method<void(void*, void*)>("?OnSetFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z");
    auto blur = method<void(void*, void*)>("?OnKillFocus@CMFCRibbonRichEditCtrl@@IEAAXPEAVCWnd@@@Z");
    auto key = method<int(void*, MSG*)>("?PreTranslateMessage@CMFCRibbonRichEditCtrl@@UEAAHPEAUtagMSG@@@Z");
    auto change = method<void(void*)>("?OnChange@CMFCRibbonRichEditCtrl@@IEAAXXZ");
    alignas(16) BYTE owner[0x2b0]{};
    CHECK(ctor(owner, 202, 110, L"Search", -1) == owner);
    CHECK(field<int>(owner, 0x270) == 110);
    void* edit = create(owner, bar, ES_AUTOHSCROLL);
    CHECK(edit && field<void*>(owner, 0x2a0) == edit);
    HWND window = field<HWND>(edit, 0x40);
    CHECK(::IsWindow(window));
    CHECK(::SetWindowTextW(window, L"before"));
    focus(edit, nullptr);
    CHECK(field<BOOL>(owner, 0x290));
    CHECK(::SetWindowTextW(window, L"edited"));
    change(edit);
    CHECK(!wcscmp(field<LPCWSTR>(owner, 0x298), L"edited"));
    MSG message{window, WM_KEYDOWN, VK_ESCAPE};
    CHECK(key(edit, &message));
    CHECK(!wcscmp(field<LPCWSTR>(owner, 0x298), L"before"));
    blur(edit, nullptr);
    CHECK(!field<BOOL>(owner, 0x290));
    dtor(owner);
    CHECK(!::IsWindow(window));
}

void CheckTabs() {
    auto ctor = method<void*(void*, int)>("??0CMFCRibbonBar@@QEAA@H@Z");
    auto dtor = method<void(void*)>("??1CMFCRibbonBar@@UEAA@XZ");
    auto add = method<void*(void*, LPCWSTR, UINT, UINT, SIZE, SIZE, int, void*)>(
        "?AddCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIIVCSize@@1HPEAUCRuntimeClass@@@Z");
    auto hit = method<void*(void*, POINT, int, int)>(
        "?HitTest@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z");
    auto click = method<void(void*, POINT)>("?OnLButtonDown@CMFCRibbonTab@@UEAAXVCPoint@@@Z");
    auto doubleClick = method<void(void*, POINT)>("?OnLButtonDblClk@CMFCRibbonTab@@UEAAXVCPoint@@@Z");
    auto action = method<void(void*)>("?OnAccDefaultAction@CMFCRibbonTab@@UEAAXXZ");
    auto location = method<HRESULT(void*, LONG*, LONG*, LONG*, LONG*, VARIANT)>(
        "?accLocation@CMFCRibbonTab@@UEAAJPEAJ000UtagVARIANT@@@Z");
    alignas(16) BYTE bar[8400]{};
    CHECK(ctor(bar, FALSE) == bar);
    HWND window = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 10, 20, 400, 160, nullptr, nullptr, nullptr, nullptr);
    CHECK(window);
    std::memcpy(bar + 0x40, &window, sizeof window);
    void* home = add(bar, L"&Home", 0, 0, {16,16}, {32,32}, -1, nullptr);
    void* edit = add(bar, L"&Edit", 0, 0, {16,16}, {32,32}, -1, nullptr);
    CHECK(home && edit && field<void*>(bar, 0xb08) == home);
    CheckButtons(home);
    CheckEdit(bar);
    void* tab = hit(bar, {2, 2}, TRUE, FALSE);
    CHECK(tab);
    LONG x, y, width, height;
    VARIANT child{};
    child.vt = VT_I4;
    CHECK(location(tab, nullptr, &y, &width, &height, child) == E_INVALIDARG);
    CHECK(location(tab, &x, &y, &width, &height, child) == S_OK);
    CHECK(x == 10 && y == 20 && width > 0 && height > 0);
    POINT point{width + 2, 2};
    void* next = hit(bar, point, FALSE, FALSE);
    CHECK(next && next != tab);
    click(next, point);
    CHECK(field<void*>(bar, 0xb08) == edit);
    doubleClick(next, point);
    CHECK(field<DWORD>(bar, 0x478) & 1);
    action(tab);
    CHECK(field<void*>(bar, 0xb08) == home && !(field<DWORD>(bar, 0x478) & 1));
    auto count = method<HRESULT(void*, LONG*)>("?get_accChildCount@CMFCRibbonTabsGroup@@MEAAJPEAJ@Z");
    auto navigate = method<HRESULT(void*, LONG, VARIANT, VARIANT*)>(
        "?accNavigate@CMFCRibbonTab@@UEAAJJUtagVARIANT@@PEAU2@@Z");
    auto parent = method<HRESULT(void*, IDispatch**)>("?get_accParent@CMFCRibbonTab@@UEAAJPEAPEAUIDispatch@@@Z");
    auto remove = method<int(void*, int)>("?RemoveCategory@CMFCRibbonBar@@QEAAHH@Z");
    LONG children = 0;
    CHECK(count(bar + 0x1a58, &children) == S_OK && children == 2);
    IDispatch* group = nullptr;
    CHECK(parent(tab, &group) == S_OK && group);
    IAccessible* accessible = nullptr;
    CHECK(group->QueryInterface(__uuidof(IAccessible), reinterpret_cast<void**>(&accessible)) == S_OK);
    CHECK(accessible->get_accChildCount(&children) == S_OK && children == 2);
    VARIANT hitChild{};
    CHECK(accessible->accHitTest(x + 2, y + 2, &hitChild) == S_OK && hitChild.vt == VT_I4 && hitChild.lVal == 1);
    accessible->Release();
    group->Release();
    VARIANT adjacent{};
    CHECK(navigate(tab, NAVDIR_PREVIOUS, child, &adjacent) == S_FALSE && adjacent.vt == VT_EMPTY);
    CHECK(navigate(tab, NAVDIR_NEXT, child, &adjacent) == S_OK && adjacent.vt == VT_DISPATCH);
    CHECK(adjacent.pdispVal->QueryInterface(__uuidof(IAccessible), reinterpret_cast<void**>(&accessible)) == S_OK);
    BSTR name = nullptr;
    CHECK(accessible->get_accName(child, &name) == S_OK && name && !wcscmp(name, L"Edit"));
    ::SysFreeString(name);
    CHECK(accessible->accDoDefaultAction(child) == S_OK && field<void*>(bar, 0xb08) == edit);
    CHECK(remove(bar, 1));
    CHECK(field<void*>(bar, 0xb08) == home);
    CHECK(count(bar + 0x1a58, &children) == S_OK && children == 1);
    CHECK(accessible->get_accName(child, &name) == RPC_E_DISCONNECTED);
    accessible->Release();
    ::VariantClear(&adjacent);

    std::memset(bar + 0x40, 0, sizeof window);
    ::DestroyWindow(window);
    dtor(bar);
}

void CheckRecentFiles() {
    auto create = method<void*()>("?CreateObject@CMFCRibbonRecentFilesList@@SAPEAVCObject@@XZ");
    auto setText = method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z");
    auto fill = method<void(void*)>("?FillList@CMFCRibbonRecentFilesList@@QEAAXXZ");
    auto find = method<void*(void*, UINT)>("?FindByID@CMFCRibbonButtonsGroup@@MEAAPEAVCMFCRibbonBaseElement@@I@Z");
    auto key = method<int(void*, UINT)>("?OnMenuKey@CMFCRibbonRecentFilesList@@MEAAHI@Z");
    auto size = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonRecentFilesList@@MEAA?AVCSize@@PEAVCDC@@@Z");
    auto clear = method<void(void*)>("?RemoveAll@CMFCRibbonButtonsGroup@@QEAAXXZ");
    auto* list = create();
    CHECK(list);
    setText(list, L"History");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 1 && !find(list, 0xe110));
    alignas(8) BYTE storage[0x178]{};
    auto* app = method<void*(void*, LPCWSTR)>("??0CWinApp@@QEAA@PEB_W@Z")(storage, L"History");
    auto add = method<void(void*, LPCWSTR)>("?AddToRecentFileList@CWinApp@@UEAAXPEB_W@Z");
    add(app, LR"(C:\logs\File.txt)");
    add(app, LR"(C:\work\Just&Me.txt)");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 3);
    auto** items = field<void**>(list, 0x188);
    CHECK(items && !wcscmp(field<LPCWSTR>(items[0], 0xa0), L"History"));
    CHECK(items[1] == find(list, 0xe110) && field<UINT>(items[1], 0x118) == 0xe110);
    CHECK(items[2] == find(list, 0xe111) && !find(list, 0xe112));
    CHECK(!wcscmp(field<LPCWSTR>(items[1], 0xa0), LR"(&1 C:\work\Just&&Me.txt)"));
    alignas(16) BYTE bar[8400]{};
    CHECK(method<void*(void*, int)>("??0CMFCRibbonBar@@QEAA@H@Z")(bar, FALSE) == bar);
    HWND owner = CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr);
    HWND ribbon = CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 0, 0, owner, nullptr, nullptr, nullptr);
    CHECK(owner && ribbon);
    std::memcpy(bar + 0x40, &ribbon, sizeof ribbon);
    method<void(void*, void*)>("?SetParentRibbonBar@CMFCRibbonButtonsGroup@@MEAAXPEAVCMFCRibbonBar@@@Z")(list, bar);
    CHECK(key(list, '1') && !key(list, '3'));
    MSG msg{};
    CHECK(PeekMessageW(&msg, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && msg.wParam == 0xe110);
    method<void(void*, POINT)>("?OnClick@CMFCRibbonButton@@UEAAXVCPoint@@@Z")(items[2], POINT{});
    CHECK(PeekMessageW(&msg, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && msg.wParam == 0xe111);
    method<void(void*, void*)>("?SetOriginal@CMFCRibbonBaseElement@@UEAAXPEAV1@@Z")(items[2], items[1]);
    CHECK(method<void*(void*, void*)>("?FindByOriginal@CMFCRibbonBaseElement@@UEAAPEAV1@PEAV1@@Z")(
        items[2], items[1]) == items[2]);
    method<void(void*)>("?OnAccDefaultAction@CMFCRibbonButton@@UEAAXXZ")(items[2]);
    CHECK(PeekMessageW(&msg, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && msg.wParam == 0xe110);
    SIZE measured{};
    CHECK(size(list, &measured, nullptr) == &measured && measured.cx == 300 && measured.cy > 24);
    add(app, LR"(C:\logs\File.txt)");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 3);
    CHECK(!wcscmp(field<LPCWSTR>(find(list, 0xe110), 0xa0), LR"(&1 C:\logs\File.txt)"));
    clear(list);
    CHECK(!field<INT_PTR>(list, 0x190) && !field<void*>(list, 0x188));
    method<void(void*)>("??1CWinApp@@UEAA@XZ")(app);
    app = method<void*(void*, LPCWSTR)>("??0CWinApp@@QEAA@PEB_W@Z")(storage, L"New app");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 1 && !find(list, 0xe110));
    method<void(void*)>("??1CWinApp@@UEAA@XZ")(app);
    method<void(void*)>("??1CMFCRibbonButtonsGroup@@UEAA@XZ")(list);
    ::operator delete(list);
    std::memset(bar + 0x40, 0, sizeof ribbon);
    DestroyWindow(owner);
    method<void(void*)>("??1CMFCRibbonBar@@UEAA@XZ")(bar);
}

void CheckUndo() {
    auto ctor = method<void*(void*, UINT, LPCWSTR, int, int)>("??0CMFCRibbonUndoButton@@QEAA@IPEB_WHH@Z");
    auto dtor = method<void(void*)>("??1CMFCRibbonUndoButton@@UEAA@XZ");
    auto add = method<void(void*, LPCWSTR)>("?AddUndoAction@CMFCRibbonUndoButton@@QEAAXPEB_W@Z");
    auto clear = method<void(void*)>("?CleanUpUndoList@CMFCRibbonUndoButton@@QEAAXXZ");
    auto copy = method<void(void*, void*)>("?CopyFrom@CMFCRibbonUndoButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z");
    auto popup = method<void(void*)>("?OnShowPopupMenu@CMFCRibbonUndoButton@@MEAAXXZ");
    auto size = method<SIZE*(void*, SIZE*)>("?GetIconSize@CMFCRibbonUndoButton@@MEBA?AVCSize@@XZ");
    auto factory = method<void*()>("?CreateObject@CMFCRibbonUndoButton@@SAPEAVCObject@@XZ");
    alignas(16) BYTE button[0x550]{};
    button[0x548] = 0x5a;
    CHECK(ctor(button, 301, L"Undo", 3, 5) == button);
    CHECK(field<int>(button, 0x4f8) == -1 && field<int>(button, 0x1b8) == 3);
    add(button, L"Delete");
    add(button, L"Insert paragraph");
    CHECK(field<INT_PTR>(button, 0x530) == 2 && field<int>(button, 0x4c8) == 2);
    CHECK(field<void*>(button, 0x528));
    SIZE measured{};
    popup(button);  // With no parent it measures the labels without showing a menu.
    CHECK(size(button, &measured) == &measured && measured.cx > 10 && measured.cy > 0);
    void* clone = factory();
    CHECK(clone);
    copy(clone, button);
    CHECK(field<void*>(button, 0x528) != field<void*>(clone, 0x528));
    clear(button);
    CHECK(field<INT_PTR>(button, 0x530) == 0 && field<int>(button, 0x4c8) == 0);
    CHECK(field<INT_PTR>(clone, 0x530) == 2);
    CHECK(size(button, &measured) == &measured && !measured.cx && !measured.cy);
    dtor(button);
    CHECK(button[0x548] == 0x5a);
    dtor(clone);
    ::operator delete(clone);
}
} // namespace

int main() {
    dll = ::LoadLibraryW(L"openmfc.dll");
    if (!dll) {
        std::printf("Failed to load openmfc.dll (%lu)\n", ::GetLastError());
        return 2;
    }
    CheckUndo();
    CheckTabs();
    CheckRecentFiles();
    std::puts("Ribbon checks passed");
    return 0;
}
