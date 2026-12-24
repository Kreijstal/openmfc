// x64 ABI tests for ribbon objects created by the public DLL exports.
#include <windows.h>
#include <commctrl.h>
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

void CheckPanelFactories() {
    auto* labelType = method<void*()>("?GetThisClass@CMFCRibbonLabel@@SAPEAUCRuntimeClass@@XZ")();
    auto* checkType = method<void*()>("?GetThisClass@CMFCRibbonCheckBox@@SAPEAUCRuntimeClass@@XZ")();
    auto* panelType = method<void*()>("?GetThisClass@CMFCRibbonPanel@@SAPEAUCRuntimeClass@@XZ")();
    auto replace = method<void*(void*, int, void*)>(
        "?SetElementRTC@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@HPEAUCRuntimeClass@@@Z");
    auto replaceID = method<void*(void*, UINT, void*)>(
        "?SetElementRTCByID@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonBaseElement@@IPEAUCRuntimeClass@@@Z");
    auto find = method<void*(void*, UINT)>("?FindByID@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@I@Z");
    auto* button = method<void*()>("?CreateObject@CMFCRibbonButton@@SAPEAVCObject@@XZ")();
    auto* panel = method<void*()>("?CreateObject@CMFCRibbonPanel@@SAPEAVCObject@@XZ")();
    CHECK(panel && button);
    method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z")(button, 119);
    method<void(void*, void*)>("?Add@CMFCRibbonPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z")(panel, button);
    CHECK(field<INT_PTR>(panel, 0x6e0) == 1 && field<void**>(panel, 0x6d8)[0] == button);
    auto* inserted = method<void*()>("?CreateObject@CMFCRibbonCheckBox@@SAPEAVCObject@@XZ")();
    CHECK(method<int(void*, void*, int)>(
        "?Insert@CMFCRibbonPanel@@UEAAHPEAVCMFCRibbonBaseElement@@H@Z")(panel, inserted, 0));
    CHECK(field<INT_PTR>(panel, 0x6e0) == 2);
    CHECK(field<void**>(panel, 0x6d8)[0] == inserted && field<void**>(panel, 0x6d8)[1] == button);
    CHECK(method<int(void*, int, int)>("?Remove@CMFCRibbonPanel@@QEAAHHH@Z")(panel, 0, TRUE));
    CHECK(field<INT_PTR>(panel, 0x6e0) == 1 && field<void**>(panel, 0x6d8)[0] == button);
    CHECK(find(panel, 119) == button);
    CHECK(!replace(panel, 0, panelType) && !replace(panel, 1, checkType));
    CHECK(find(panel, 119) == button);
    auto* label = replace(panel, 0, labelType);
    CHECK(label && find(panel, 119) == label);
    auto* check = replaceID(panel, 119, checkType);
    CHECK(check && find(panel, 119) == check);
    CHECK(field<void**>(panel, 0x6d8)[0] == check);
    CHECK(!replaceID(panel, 120, labelType));
    method<void(void*)>("?RemoveAll@CMFCRibbonPanel@@QEAAXXZ")(panel);
    CHECK(!field<INT_PTR>(panel, 0x6e0) && !find(panel, 119));
    method<void(void*)>("??1CMFCRibbonPanel@@UEAA@XZ")(panel);
    ::operator delete(panel);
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
    CHECK(!std::wcscmp(field<LPCWSTR>(panel, 0x140), L"Edit"));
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
    auto replace = method<BOOL(void*, UINT, void*)>("?ReplaceByID@CMFCRibbonPanel@@QEAAHIPEAVCMFCRibbonBaseElement@@@Z");
    void* replacement = makeButton();
    CHECK(replace(panel, 102, replacement));
    CHECK(find(other, 102) == replacement && parent(replacement) == panel);
    auto insertSeparator = method<BOOL(void*, int)>("?InsertSeparator@CMFCRibbonPanel@@UEAAHH@Z");
    auto element = method<void*(void*, int)>("?GetElement@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@H@Z");
    auto remove = method<BOOL(void*, int, BOOL)>("?Remove@CMFCRibbonPanel@@QEAAHHH@Z");
    CHECK(!insertSeparator(panel, -1) && insertSeparator(panel, 1));
    CHECK(element(panel, 1) && !field<BOOL>(element(panel, 1), 0x180));
    CHECK(remove(panel, 1, TRUE) && element(panel, 1) == other);

    auto launch = method<void(void*, UINT, int, LPCWSTR)>("?EnableLaunchButton@CMFCRibbonPanel@@QEAAXIHPEB_W@Z");
    auto findPanel = method<void*(void*, UINT)>("?FindByID@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@I@Z");
    auto menu = method<void*(void*, void*)>("??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonPanel@@@Z");
    auto freeMenu = method<void(void*)>("??1CMFCRibbonPanelMenu@@UEAA@XZ");
    auto menuParent = method<void*(void*)>("?GetParentWnd@CMFCRibbonPanel@@MEBAPEAVCWnd@@XZ");
    auto parentButton = method<void*(void*)>("?GetParentButton@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@XZ");
    auto popup = method<void*(void*, void*)>("?ShowPopup@CMFCRibbonPanel@@QEAAPEAVCMFCRibbonPanelMenu@@PEAVCMFCRibbonDefaultPanelButton@@@Z");
    auto cancel = method<void(void*)>("?CancelMode@CMFCRibbonPanel@@IEAAXXZ");
    alignas(16) BYTE popupMenu[0x2f60];
    std::memset(popupMenu, 0xcc, sizeof popupMenu);
    launch(panel, 109, -1, L"ED");
    CHECK(findPanel(panel, 109));
    CHECK(menu(popupMenu, panel) == popupMenu);
    auto* clone = field<void*>(popupMenu, 0x2f28);
    CHECK(clone && clone != panel && menuParent(clone) == popupMenu + 0x19c8);
    CHECK(findPanel(clone, 109) && findPanel(clone, 109) != findPanel(panel, 109));
    CHECK(findPanel(clone, 103) && findPanel(clone, 103) != right);
    CHECK(!parentButton(clone));
    launch(panel, 0, -1, nullptr);
    CHECK(!findPanel(panel, 109) && findPanel(clone, 109));
    freeMenu(popupMenu);
    CHECK(findPanel(panel, 103) == right);

    collapse(panel, nullptr);
    auto* expanded = popup(panel, nullptr);
    CHECK(expanded);
    clone = field<void*>(expanded, 0x2f28);
    CHECK(clone && parentButton(clone) && findPanel(clone, 103) != right);
    CHECK(::IsWindow(field<HWND>(expanded, 0x40)));
    cancel(panel);
    CHECK(findPanel(panel, 103) == right);
    reposition(panel, nullptr, &bounds);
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
    method<void(void*, int, int)>("?EnableSpinButtons@CMFCRibbonEdit@@QEAAXHH@Z")(owner, 1, 90);
    auto createSpin = method<BOOL(void*, void*, void*)>(
        "?CreateSpinButton@CMFCRibbonEdit@@IEAAHPEAVCMFCRibbonRichEditCtrl@@PEAVCWnd@@@Z");
    CHECK(createSpin(owner, edit, bar));
    void* spin = field<void*>(owner, 0x2a8);
    CHECK(spin && field<void*>(spin, 0x108) == owner);
    HWND arrows = field<HWND>(spin, 0x40);
    CHECK(::IsWindow(arrows) && ::GetDlgCtrlID(arrows) == 202);
    CHECK(reinterpret_cast<HWND>(::SendMessageW(arrows, UDM_GETBUDDY, 0, 0)) == window);
    CHECK(::SetWindowTextW(window, L"47"));
    NMUPDOWN delta{{arrows, 202, UDN_DELTAPOS}, 47, 1};
    CHECK(::SendMessageW(::GetParent(arrows), WM_NOTIFY, 202, reinterpret_cast<LPARAM>(&delta)) == 0);
    CHECK(!std::wcscmp(field<LPCWSTR>(owner, 0x298), L"47"));
    dtor(owner);
    CHECK(!::IsWindow(window) && !::IsWindow(arrows));

    auto* group = method<void*()>("?CreateObject@CMFCRibbonButtonsGroup@@SAPEAVCObject@@XZ")();
    auto* nested = method<void*()>("?CreateObject@CMFCRibbonEdit@@SAPEAVCObject@@XZ")();
    auto show = method<void(void*, BOOL)>("?OnShow@CMFCRibbonButtonsGroup@@MEAAXH@Z");
    auto rtl = method<void(void*, BOOL)>("?OnRTLChanged@CMFCRibbonButtonsGroup@@MEAAXH@Z");
    method<void(void*, void*)>(
        "?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z")(group, nested);
    auto* child = create(nested, bar, ES_AUTOHSCROLL);
    CHECK(child);
    HWND nestedWindow = field<HWND>(child, 0x40);
    show(group, TRUE);
    CHECK(::GetWindowLongPtrW(nestedWindow, GWL_STYLE) & WS_VISIBLE);
    rtl(group, TRUE);
    CHECK(::GetWindowLongPtrW(nestedWindow, GWL_EXSTYLE) & WS_EX_RTLREADING);
    rtl(group, FALSE);
    CHECK(!(::GetWindowLongPtrW(nestedWindow, GWL_EXSTYLE) & WS_EX_RTLREADING));
    show(group, FALSE);
    CHECK(!(::GetWindowLongPtrW(nestedWindow, GWL_STYLE) & WS_VISIBLE));
    method<void(void*)>("??1CMFCRibbonButtonsGroup@@UEAA@XZ")(group);
    ::operator delete(group);
    CHECK(!::IsWindow(nestedWindow));
}

HWND AddControl(HWND window, LPCWSTR type, UINT id, DWORD style = 0) {
    auto handle = ::CreateWindowExW(0, type, L"", WS_CHILD | style, 0, 0, 120, 80, window,
        reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), ::GetModuleHandleW(nullptr), nullptr);
    CHECK(handle);
    return handle;
}

void CheckCustomize(void* bar, void* commands) {
    alignas(8) BYTE sheet[0x7238]{};
    auto create = method<void*(void*, void*, void*)>("??0CMFCRibbonCustomizeDialog@@QEAA@PEAVCWnd@@PEAVCMFCRibbonBar@@@Z");
    CHECK(create(sheet, nullptr, bar) == sheet);
    auto* page = field<BYTE*>(sheet, 0x7230);
    CHECK(page && field<void*>(page, 0x1c90) == bar);
    method<void(void*, LPCWSTR, const void*)>(
        "?AddCustomCategory@CMFCRibbonCustomizePropertyPage@@QEAAXPEB_WAEBV?$CList@II@@@Z")(page, L"Suggested", commands);
    CHECK(field<INT_PTR>(page, 0x1cb0) == 1);
    auto window = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 300, 240, nullptr, nullptr, nullptr, nullptr);
    CHECK(window);
    auto combo = AddControl(window, L"COMBOBOX", 0x40d9, CBS_DROPDOWNLIST);
    auto available = AddControl(window, L"LISTBOX", 0x4101);
    auto selected = AddControl(window, L"LISTBOX", 0x42b5);
    auto add = AddControl(window, L"BUTTON", 0x42b3);
    AddControl(window, L"BUTTON", 0x4106);
    AddControl(window, L"BUTTON", 0x4281);
    AddControl(window, L"BUTTON", 0x4282);
    std::memcpy(page + 0x40, &window, sizeof window);
    CHECK(method<int(void*)>("?OnInitDialog@CMFCRibbonCustomizePropertyPage@@MEAAHXZ")(page));
    CHECK(::SendMessageW(combo, CB_GETCOUNT, 0, 0) >= 3);
    CHECK(::SendMessageW(available, LB_GETCOUNT, 0, 0) == 4);
    CHECK(::SendMessageW(selected, LB_GETCOUNT, 0, 0) == 3);
    auto first = ::SendMessageW(selected, LB_GETITEMDATA, 0, 0);
    ::SendMessageW(available, LB_SETCURSEL, 1, 0);
    method<void(void*)>("?OnSelchangeCommandsList@CMFCRibbonCustomizePropertyPage@@IEAAXXZ")(page);
    CHECK(!::IsWindowEnabled(add));
    method<void(void*)>("?OnRemove@CMFCRibbonCustomizePropertyPage@@IEAAXXZ")(page);
    CHECK(::IsWindowEnabled(add) && ::SendMessageW(selected, LB_GETCOUNT, 0, 0) == 2);
    method<void(void*)>("?OnAdd@CMFCRibbonCustomizePropertyPage@@IEAAXXZ")(page);
    CHECK(::SendMessageW(selected, LB_GETCOUNT, 0, 0) == 3);
    method<void(void*)>("?OnUp@CMFCRibbonCustomizePropertyPage@@IEAAXXZ")(page);
    CHECK(::SendMessageW(selected, LB_GETITEMDATA, 1, 0) == first);
    method<void(void*)>("?OnToolbarReset@CMFCRibbonCustomizePropertyPage@@IEAAXXZ")(page);
    CHECK(::SendMessageW(selected, LB_GETITEMDATA, 0, 0) == first);
    method<void(void*)>("?OnOK@CMFCRibbonCustomizePropertyPage@@UEAAXXZ")(page);
    ::DestroyWindow(window);
    std::memset(page + 0x40, 0, sizeof window);
    method<void(void*)>("??1CMFCRibbonCustomizeDialog@@UEAA@XZ")(sheet);
}

void CheckKeyboardCustomize(void* bar) {
    alignas(8) BYTE dialog[0xa30]{};
    CHECK(method<void*(void*, void*, void*)>(
        "??0CMFCRibbonKeyboardCustomizeDialog@@QEAA@PEAVCMFCRibbonBar@@PEAVCWnd@@@Z")(dialog, bar, nullptr) == dialog);
    auto window = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 300, 240, nullptr, nullptr, nullptr, nullptr);
    CHECK(window);
    std::memcpy(dialog + 0x40, &window, sizeof window);
    AddControl(window, L"LISTBOX", 0x40d9);
    auto commands = AddControl(window, L"LISTBOX", 0x4101);
    auto keys = AddControl(window, L"LISTBOX", 0x4103);
    auto assign = AddControl(window, L"BUTTON", 0x4105);
    auto remove = AddControl(window, L"BUTTON", 0x4106);
    AddControl(window, L"EDIT", 0x4104);
    AddControl(window, L"COMBOBOX", 0x4102, CBS_DROPDOWNLIST);
    CHECK(method<int(void*)>("?OnInitDialog@CMFCRibbonKeyboardCustomizeDialog@@MEAAHXZ")(dialog));
    CHECK(::SendMessageW(commands, LB_GETCOUNT, 0, 0) > 0);
    CHECK(field<void*>(dialog, 0xa28) != nullptr);
    auto shortcut = method<void(void*)>("?OnUpdateNewShortcutKey@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ");
    ACCEL accel{FVIRTKEY | FCONTROL, 'M', 0};
    std::memcpy(dialog + 0x7d8 + 0xec, &accel, sizeof accel);
    shortcut(dialog);
    CHECK(::IsWindowEnabled(assign));
    method<void(void*)>("?OnAssign@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ")(dialog);
    CHECK(field<int>(dialog, 0xa08) == 1 && ::SendMessageW(keys, LB_GETCOUNT, 0, 0) == 1);
    std::memcpy(dialog + 0x7d8 + 0xec, &accel, sizeof accel);
    shortcut(dialog);
    CHECK(!::IsWindowEnabled(assign));
    ::SendMessageW(keys, LB_SETCURSEL, 0, 0);
    method<void(void*)>("?OnSelchangeCurrentKeysList@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ")(dialog);
    CHECK(::IsWindowEnabled(remove));
    method<void(void*)>("?OnRemove@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ")(dialog);
    CHECK(field<int>(dialog, 0xa08) == 0 && ::SendMessageW(keys, LB_GETCOUNT, 0, 0) == 0);
    ::DestroyWindow(window);
    std::memset(dialog + 0x40, 0, sizeof window);
    method<void(void*)>("??1CMFCRibbonKeyboardCustomizeDialog@@UEAA@XZ")(dialog);
}

void CheckQuickAccess(BYTE* bar) {
    auto init = method<void*(void*)>("??0CMFCRibbonQuickAccessToolBarDefaultState@@QEAA@XZ");
    auto addCommand = method<void(void*, UINT, int)>("?AddCommand@CMFCRibbonQuickAccessToolBarDefaultState@@QEAAXIH@Z");
    auto clear = method<void(void*)>("?RemoveAll@CMFCRibbonQuickAccessToolBarDefaultState@@QEAAXXZ");
    auto apply = method<void(void*, const void*)>(
        "?SetQuickAccessDefaultState@CMFCRibbonBar@@QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState@@@Z");
    auto get = method<void(void*, void*)>("?GetQuickAccessCommands@CMFCRibbonBar@@QEAAXAEAV?$CList@II@@@Z");
    auto find = method<void*(void*, UINT, int, int)>("?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z");
    auto remove = method<void(void*, void*)>("?Remove@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto reset = method<void(void*)>("?ResetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXXZ");
    auto getSize = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonQuickAccessToolBar@@MEAA?AVCSize@@PEAVCDC@@@Z");
    alignas(16) BYTE defaults[0x50]{};
    CHECK(init(defaults) == defaults);
    addCommand(defaults, 101, TRUE);
    addCommand(defaults, 0, TRUE);
    addCommand(defaults, 102, TRUE);
    addCommand(defaults, 103, FALSE);
    apply(bar, defaults);
    clear(defaults);
    auto* qat = bar + 0x1380;
    CHECK(field<INT_PTR>(qat, 0x190) == 4); // two commands, separator, customize button
    SIZE size{};
    CHECK(getSize(qat, &size, nullptr) == &size && size.cx > 0 && size.cy > 0);
    auto* original = find(bar, 101, FALSE, TRUE);
    CHECK(original && find(bar, 101, FALSE, FALSE) != original);
    struct Node { Node* next; Node* prev; UINT value; };
    struct CommandList {
        void* vfptr;
        Node* head;
        Node* tail;
        INT_PTR count;
        void* freeList;
        void* blocks;
        INT_PTR blockSize = 10;
    } commands{};
    get(bar, &commands);
    CHECK(commands.count == 3 && commands.head->value == 101 && commands.head->next->value == 0);
    CHECK(commands.tail->value == 102);
    alignas(8) BYTE mini[0x2f70]{};
    auto setCommands = method<void(void*, void*, const void*)>(
        "?SetCommands@CMFCRibbonMiniToolBar@@QEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@@Z");
    auto show = method<int(void*, int, int)>("?Show@CMFCRibbonMiniToolBar@@QEAAHHH@Z");
    auto count = method<int(void*)>("?GetCount@CMFCRibbonPanel@@QEBAHXZ");
    CHECK(method<void*(void*)>("??0CMFCRibbonMiniToolBar@@QEAA@XZ")(mini) == mini);
    CHECK(!show(mini, 200, 200));
    setCommands(mini, bar, &commands);
    CHECK(field<void*>(mini, 0x2f20) == bar);
    CHECK(count(field<void*>(mini, 0x2f28)) == 2); // separators are omitted
    POINT pointer{};
    CHECK(::GetCursorPos(&pointer));
    CHECK(show(mini, pointer.x, pointer.y));
    auto miniWindow = field<HWND>(mini, 0x40);
    CHECK(::IsWindow(miniWindow));
    CHECK(::GetWindowLongPtrW(miniWindow, GWL_EXSTYLE) & WS_EX_LAYERED);
    ::SendMessageW(miniWindow, WM_TIMER, 0xec06, 0);
    ::UpdateWindow(miniWindow);
    method<void(void*)>("??1CMFCRibbonMiniToolBar@@UEAA@XZ")(mini);
    CHECK(!::IsWindow(miniWindow));

    CheckCustomize(bar, &commands);
    CheckKeyboardCustomize(bar);
    auto saveState = method<int(void*, LPCWSTR, int, UINT)>("?SaveState@CMFCRibbonBar@@MEAAHPEB_WHI@Z");
    auto loadState = method<int(void*, LPCWSTR, int, UINT)>("?LoadState@CMFCRibbonBar@@MEAAHPEB_WHI@Z");
    auto setPosition = method<void(void*, int)>("?SetQuickAccessToolbarOnTop@CMFCRibbonBar@@QEAAXH@Z");
    auto toggle = method<void(void*)>("?ToggleMimimizeState@CMFCRibbonBar@@QEAAXXZ");
    wchar_t profile[128];
    swprintf_s(profile, L"Software\\OpenMFC-Ribbon-Test-%lu-", ::GetCurrentProcessId());
    auto top = field<int>(bar, 0x434);
    auto minimized = field<DWORD>(bar, 0x478) & 1;
    CHECK(saveState(bar, profile, 3, 0xabc));
    remove(qat, original);
    setPosition(bar, !top);
    toggle(bar);
    CHECK((field<DWORD>(bar, 0x478) & 1) != minimized);
    CHECK(loadState(bar, profile, 3, 0xabc));
    CHECK(field<int>(bar, 0x434) == top && (field<DWORD>(bar, 0x478) & 1) == minimized);
    CHECK(field<INT_PTR>(qat, 0x190) == 4);
    wcscat_s(profile, L"MFCRibbonBar-3abc");
    CHECK(::RegDeleteKeyW(HKEY_CURRENT_USER, profile) == ERROR_SUCCESS);

    remove(qat, original);
    CHECK(find(bar, 101, FALSE, FALSE) == original);
    reset(qat);
    CHECK(find(bar, 101, FALSE, FALSE) != original);
    apply(bar, defaults);
    get(bar, &commands);
    CHECK(commands.count == 0 && !commands.blocks);
}

void CheckCategoryScroll(BYTE* menu, void* category) {
    auto layout = method<void(void*)>("?AdjustLocations@CMFCRibbonPanelMenuBar@@UEAAXXZ");
    auto hit = method<void*(void*, POINT)>(
        "?HitTestScrollButtons@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z");
    auto move = method<void(void*, POINT)>("?OnMouseMove@CRibbonCategoryScroll@@EEAAXVCPoint@@@Z");
    auto repeat = method<int(void*)>("?OnAutoRepeat@CRibbonCategoryScroll@@EEAAHXZ");
    auto popup = ::CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 24, 90, nullptr, nullptr, nullptr, nullptr);
    CHECK(popup);
    std::memcpy(menu + 0x40, &popup, sizeof popup);
    layout(menu);
    auto* right = hit(category, {21, 20});
    CHECK(right && field<void*>(right, 0xe0) == category && !field<BOOL>(right, 0x270));
    CHECK(!hit(category, {1, 20}));
    move(right, {21, 20});
    CHECK(field<BOOL>(right, 0x13c));
    move(right, {2, 20});
    CHECK(!field<BOOL>(right, 0x13c));
    CHECK(repeat(right));
    auto* left = hit(category, {1, 20});
    CHECK(left && field<BOOL>(left, 0x270));
    alignas(8) BYTE temporary[0x278]{};
    CHECK(method<void*(void*)>("??0CRibbonCategoryScroll@@AEAA@XZ")(temporary) == temporary);
    method<void(void*, void*)>("?CopyFrom@CRibbonCategoryScroll@@EEAAXAEBVCMFCRibbonBaseElement@@@Z")(temporary, left);
    CHECK(field<BOOL>(temporary, 0x270));
    method<void(void*)>("??1CMFCRibbonButton@@UEAA@XZ")(temporary);
    CHECK(repeat(left));
    CHECK(!hit(category, {1, 20}) && !repeat(left));
    std::memset(menu + 0x40, 0, sizeof popup);
    ::DestroyWindow(popup);
}

void CheckCategory(void* bar, void* category) {
    auto create = method<void*()>("?CreateObject@CMFCRibbonButton@@SAPEAVCObject@@XZ");
    auto setID = method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z");
    auto hidden = method<void(void*, void*)>("?AddHidden@CMFCRibbonCategory@@QEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto find = method<void*(void*, UINT, int)>("?FindByID@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@IH@Z");
    auto findBar = method<void*(void*, UINT, int, int)>("?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z");
    auto location = method<HRESULT(void*, LONG*, LONG*, LONG*, LONG*, VARIANT)>(
        "?accLocation@CMFCRibbonCategory@@UEAAJPEAJ000UtagVARIANT@@@Z");
    auto hit = method<HRESULT(void*, LONG, LONG, VARIANT*)>("?accHitTest@CMFCRibbonCategory@@UEAAJJJPEAUtagVARIANT@@@Z");
    auto panel = method<void*(void*, POINT)>("?GetPanelFromPoint@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonPanel@@VCPoint@@@Z");
    auto key = method<int(void*, UINT)>("?OnKey@CMFCRibbonCategory@@UEAAHI@Z");
    auto focused = method<void*(void*)>("?GetFocused@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ");
    auto size = method<int(void*, void*)>("?GetMinWidth@CMFCRibbonCategory@@IEAAHPEAVCDC@@@Z");
    auto makeMenu = method<void*(void*, void*, SIZE)>("??0CMFCRibbonPanelMenu@@QEAA@PEAVCMFCRibbonCategory@@VCSize@@@Z");
    auto freeMenu = method<void(void*)>("??1CMFCRibbonPanelMenu@@UEAA@XZ");
    void* extra = create();
    setID(extra, 955);
    hidden(category, extra);
    CHECK(find(category, 955, FALSE) == extra && !find(category, 955, TRUE));
    CHECK(findBar(bar, 955, FALSE, TRUE) == extra && !findBar(bar, 955, TRUE, TRUE));
    CHECK(size(category, nullptr) > 2);
    VARIANT child{};
    child.vt = VT_I4;
    child.lVal = 1;
    LONG x, y, width, height;
    CHECK(location(category, &x, &y, &width, &height, child) == S_OK && width > 0 && height > 0);
    CHECK(panel(category, {x - 10 + 3, y - 20 + 3}));
    CHECK(hit(category, x + 3, y + 3, &child) == S_OK && child.vt == VT_I4 && child.lVal == 1);
    auto panelDispatch = method<HRESULT(void*, VARIANT, IDispatch**)>(
        "?get_accChild@CMFCRibbonCategory@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z");
    IDispatch* dispatch = nullptr;
    CHECK(panelDispatch(category, child, &dispatch) == S_OK && dispatch);
    IAccessible* accessible = nullptr;
    CHECK(dispatch->QueryInterface(__uuidof(IAccessible), reinterpret_cast<void**>(&accessible)) == S_OK);
    LONG count = 0;
    CHECK(accessible->get_accChildCount(&count) == S_OK && count >= 2);
    BSTR label = nullptr;
    VARIANT self{};
    self.vt = VT_I4;
    CHECK(accessible->get_accName(self, &label) == S_OK && lstrcmpW(label, L"Edit") == 0);
    ::SysFreeString(label);
    IDispatch* parent = nullptr;
    CHECK(accessible->get_accParent(&parent) == S_OK && parent);
    parent->Release();
    accessible->Release();
    dispatch->Release();
    CHECK(key(category, VK_TAB) && focused(category));
    auto* first = focused(category);
    CHECK(key(category, VK_RIGHT) && focused(category) != first);
    CHECK(!key(category, VK_F2));
    alignas(16) BYTE popupMenu[0x2f60]{};
    CHECK(makeMenu(popupMenu, category, {300, 100}) == popupMenu);
    auto* copy = field<void*>(popupMenu, 0x2f48);
    CHECK(copy && copy != category);
    CHECK(find(copy, 955, FALSE) && find(copy, 955, FALSE) != extra);
    CHECK(find(copy, 103, TRUE) && find(copy, 103, TRUE) != find(category, 103, TRUE));
    CheckCategoryScroll(popupMenu + 0x19c8, copy);
    freeMenu(popupMenu);
    CHECK(find(category, 955, FALSE) == extra);
}

void CheckPanelMenu(void* bar, void* button, void* child) {
    void* items[] = {button, child};
    struct {
        void* vtable;
        void** data;
        INT_PTR count, capacity, grow;
    } array{nullptr, items, 2, 2, 0};
    alignas(8) BYTE popup[0x1598]{};
    popup[0x1590] = 0x5a;
    auto create = method<void*(void*, void*, const void*, BOOL)>(
        "??0CMFCRibbonPanelMenuBar@@QEAA@PEAVCMFCRibbonBar@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@H@Z");
    auto size = method<SIZE*(void*, SIZE*, BOOL)>("?CalcSize@CMFCRibbonPanelMenuBar@@UEAA?AVCSize@@H@Z");
    auto find = method<void*(const void*, void*)>(
        "?FindByOrigin@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBaseElement@@PEAV2@@Z");
    auto hit = method<void*(const void*, POINT)>(
        "?HitTest@CMFCRibbonPanelMenuBar@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z");
    CHECK(create(popup, bar, &array, FALSE) == popup);
    auto* clone = find(popup, button);
    CHECK(clone && clone != button);
    SIZE dimensions{};
    CHECK(size(popup, &dimensions, FALSE) == &dimensions);
    CHECK(dimensions.cx > 10 && dimensions.cy > 10);
    popup[0x1428] = TRUE;
    method<void(void*, SIZE)>("?SetPreferedSize@CMFCRibbonPanelMenuBar@@IEAAXVCSize@@@Z")(popup, {250, 0});
    CHECK(size(popup, &dimensions, FALSE) == &dimensions);
    CHECK(dimensions.cx >= 250 && dimensions.cy > 10);
    CHECK(hit(popup, {5, 5}) == clone);
    CHECK(hit(popup, {5, dimensions.cy - 1}) == find(popup, child));
    HWND window = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, dimensions.cx, dimensions.cy,
                                   nullptr, nullptr, nullptr, nullptr);
    CHECK(window);
    std::memcpy(popup + 0x40, &window, sizeof window);
    method<void(void*, UINT, POINT)>("?OnMouseMove@CMFCRibbonPanelMenuBar@@IEAAXIVCPoint@@@Z")(popup, 0, {5, 5});
    CHECK(field<void*>(popup, 0x1578) == clone);
    method<void(void*, UINT_PTR)>("?OnTimer@CMFCRibbonPanelMenuBar@@IEAAX_K@Z")(popup, 0xec1b);
    CHECK(!field<void*>(popup, 0x1578));
    ::DestroyWindow(window);
    std::memset(popup + 0x40, 0, sizeof window);
    method<void(void*)>("??1CMFCRibbonPanelMenuBar@@UEAA@XZ")(popup);
    CHECK(popup[0x1590] == 0x5a);
}

void CheckCommands(void* bar, void* category) {
    auto find = method<void*(void*, UINT, int)>("?FindByID@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@IH@Z");
    auto findData = method<void*(void*, DWORD_PTR)>("?FindByData@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z");
    auto setMenu = method<void(void*, HMENU, int, int)>("?SetMenu@CMFCRibbonButton@@QEAAXPEAUHMENU__@@HH@Z");
    auto subItem = method<int(void*, UINT)>("?FindSubItemIndexByID@CMFCRibbonButton@@QEBAHI@Z");
    auto show = method<void(void*)>("?OnShowPopupMenu@CMFCRibbonButton@@MEAAXXZ");
    auto close = method<void(void*)>("?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ");
    auto dropped = method<void*(void*)>("?GetDroppedDown@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ");
    void* button = find(category, 103, TRUE);
    CHECK(button);
    HMENU menu = ::CreatePopupMenu();
    HMENU sub = ::CreatePopupMenu();
    CHECK(::AppendMenuW(menu, MF_STRING, 405, L"&Paste special"));
    CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
    CHECK(::AppendMenuW(sub, MF_STRING, 406, L"Plain text"));
    CHECK(::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sub), L"Format"));
    MENUITEMINFOW info{sizeof info};
    info.fMask = MIIM_DATA;
    info.dwItemData = 0xabcdef012345ULL;
    CHECK(::SetMenuItemInfoW(sub, 0, TRUE, &info));
    setMenu(button, menu, TRUE, FALSE);
    ::DestroyMenu(menu);
    CHECK(subItem(button, 405) == 0 && subItem(button, 406) == -1);
    auto* nested = find(category, 406, TRUE);
    CHECK(nested && findData(button, info.dwItemData) == nested);
    CheckPanelMenu(bar, button, nested);

    alignas(8) BYTE cmdUI[72]{};
    method<void*(void*)>("??0CMFCRibbonCmdUI@@QEAA@XZ")(cmdUI);
    std::memcpy(cmdUI + 64, &button, sizeof button);
    auto enable = method<void(void*, int)>("?Enable@CMFCRibbonCmdUI@@UEAAXH@Z");
    enable(cmdUI, FALSE);
    show(button);
    CHECK(!dropped(bar));
    enable(cmdUI, TRUE);
    show(button);
    CHECK(dropped(bar) == button);
    close(button);
    CHECK(!dropped(bar));

    auto listCtor = method<void*(void*, void*, int, int, int)>(
        "??0CMFCRibbonCommandsListBox@@QEAA@PEAVCMFCRibbonBar@@HHH@Z");
    auto listDtor = method<void(void*)>("??1CMFCRibbonCommandsListBox@@UEAA@XZ");
    auto populate = method<void(void*, void*)>("?FillFromCategory@CMFCRibbonCommandsListBox@@QEAAXPEAVCMFCRibbonCategory@@@Z");
    auto index = method<int(void*, UINT)>("?GetCommandIndex@CMFCRibbonCommandsListBox@@QEBAHI@Z");
    auto selected = method<void*(void*)>("?GetSelected@CMFCRibbonCommandsListBox@@QEBAPEAVCMFCRibbonBaseElement@@XZ");
    auto add = method<int(void*, void*, int, int)>("?AddCommand@CMFCRibbonCommandsListBox@@QEAAHPEAVCMFCRibbonBaseElement@@HH@Z");
    alignas(8) BYTE box[0x108]{};
    CHECK(listCtor(box, bar, TRUE, TRUE, FALSE) == box);
    HWND window = ::CreateWindowW(L"LISTBOX", L"", WS_POPUP | LBS_HASSTRINGS, 0, 0, 180, 400,
                                   nullptr, nullptr, nullptr, nullptr);
    CHECK(window);
    std::memcpy(box + 0x40, &window, sizeof window);
    populate(box, category);
    CHECK(index(box, 103) >= 0 && index(box, 955) >= 0);
    CHECK(index(box, 406) >= 0 && !add(box, button, TRUE, TRUE));
    ::SendMessageW(window, LB_SETCURSEL, index(box, 406), 0);
    CHECK(selected(box) == nested);
    ::DestroyWindow(window);
    std::memset(box + 0x40, 0, sizeof window);
    listDtor(box);
    setMenu(button, nullptr, FALSE, FALSE);
    CHECK(!find(category, 406, TRUE));
}

void CheckApplication(void* bar) {
    auto addMain = method<void*(void*, LPCWSTR, UINT, UINT, SIZE, SIZE, void*)>(
        "?AddMainCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonMainPanel@@PEB_WIIVCSize@@1PEAUCRuntimeClass@@@Z");
    auto create = method<void*()>("?CreateObject@CMFCRibbonApplicationButton@@SAPEAVCObject@@XZ");
    auto set = method<void(void*, void*, SIZE)>(
        "?SetApplicationButton@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonApplicationButton@@VCSize@@@Z");
    auto createItem = method<void*()>("?CreateObject@CMFCRibbonMainPanelButton@@SAPEAVCObject@@XZ");
    auto add = method<void(void*, void*)>("?Add@CMFCRibbonMainPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto bottom = method<void(void*, void*)>(
        "?AddToBottom@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonMainPanelButton@@@Z");
    auto recent = method<void(void*, LPCWSTR, int)>("?AddRecentFilesList@CMFCRibbonMainPanel@@QEAAXPEB_WH@Z");
    auto count = method<int(void*)>("?GetMenuElements@CMFCRibbonMainPanel@@IEBAHXZ");
    auto layout = method<void(void*, void*, const RECT*)>("?Reposition@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z");
    auto frame = method<RECT*(void*, RECT*)>("?GetCommandsFrame@CMFCRibbonMainPanel@@QEBA?AVCRect@@XZ");
    auto location = method<int(void*, RECT*)>("?GetPreferedMenuLocation@CMFCRibbonMainPanel@@MEAAHAEAVCRect@@@Z");
    auto setID = method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z");
    auto setText = method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z");
    auto show = method<int(void*)>("?ShowMainMenu@CMFCRibbonApplicationButton@@IEAAHXZ");
    auto close = method<void(void*)>("?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ");
    auto dropped = method<void*(void*)>("?GetDroppedDown@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ");
    auto* panel = addMain(bar, L"File", 0, 0, {16,16}, {32,32}, nullptr);
    auto* app = create();
    CHECK(panel && app && field<void*>(bar, 0xb18));
    set(bar, app, {28,28});
    BOOL owned = TRUE;
    std::memcpy(static_cast<BYTE*>(bar) + 0x464, &owned, sizeof owned);
    auto* exit = createItem();
    setID(exit, 702);
    setText(exit, L"Exit");
    bottom(panel, exit);
    recent(panel, L"History", 120);
    auto* item = createItem();
    setID(item, 701);
    setText(item, L"Open");
    add(panel, item);
    CHECK(count(panel) == 1 && field<INT_PTR>(panel, 0x6e0) == 3 && field<int>(panel, 0x6f8) == 1);
    auto** items = field<void**>(panel, 0x6d8);
    CHECK(items && items[0] == item && items[1] == field<void*>(panel, 0x720) && items[2] == exit);
    RECT bounds{0,0,350,240};
    layout(panel, nullptr, &bounds);
    RECT commands{}, side{};
    CHECK(frame(panel, &commands) == &commands && location(panel, &side));
    CHECK(commands.left < side.left && commands.right > side.right && side.bottom < bounds.bottom);
    CHECK(show(app) && dropped(bar) == app);
    close(app);
    CHECK(!dropped(bar));
}

void CheckKeyboard(void* bar, void* home, void* edit, void* tab) {
    auto keys = method<int(void*, UINT, LPCWSTR, LPCWSTR)>(
        "?SetElementKeys@CMFCRibbonBar@@QEAAHIPEB_W0@Z");
    auto set = method<void(void*, LPCWSTR, LPCWSTR)>("?SetKeys@CMFCRibbonBaseElement@@UEAAXPEB_W0@Z");
    auto key = method<int(void*, MSG*)>("?PreTranslateMessage@CMFCRibbonBar@@UEAAHPEAUtagMSG@@@Z");
    auto focus = method<void*(void*)>("?GetFocused@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ");
    auto wheel = method<int(void*, UINT, short, POINT)>("?OnMouseWheel@CMFCRibbonBar@@IEAAHIFVCPoint@@@Z");
    CHECK(keys(bar, 101, L"AY", nullptr) && !keys(bar, 8097, L"W", nullptr));
    set(tab, L"HH", nullptr);
    MSG message{field<HWND>(bar, 0x40), WM_KEYDOWN, VK_F10, 0};
    CHECK(key(bar, &message) && field<int>(bar, 0x414) == 0 && field<INT_PTR>(bar, 0xb88) >= 2);
    message.wParam = 'H';
    CHECK(key(bar, &message) && field<int>(bar, 0x418) == 'H');
    message.wParam = VK_ESCAPE;
    CHECK(key(bar, &message) && !field<int>(bar, 0x418));
    message.wParam = VK_HOME;
    CHECK(key(bar, &message) && focus(bar) == tab);
    message.wParam = VK_RIGHT;
    CHECK(key(bar, &message) && focus(bar) != tab);
    message.wParam = 'E';
    CHECK(key(bar, &message) && field<void*>(bar, 0xb08) == edit && field<int>(bar, 0x414) == 1);
    message.wParam = VK_ESCAPE;
    CHECK(key(bar, &message) && field<int>(bar, 0x414) == 0);
    CHECK(key(bar, &message) && field<int>(bar, 0x414) == -1 && !field<INT_PTR>(bar, 0xb88));
    CHECK(wheel(bar, 0, WHEEL_DELTA, {12,22}) && field<void*>(bar, 0xb08) == home);
}

void CheckContexts(void* bar, void* home) {
    auto add = method<void*(void*, LPCWSTR, LPCWSTR, UINT, int, UINT, UINT, SIZE, SIZE, void*)>(
        "?AddContextCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_W0IW4AFX_RibbonCategoryColor@@IIVCSize@@2PEAUCRuntimeClass@@@Z");
    auto qat = method<void*(void*, LPCWSTR, UINT, SIZE)>(
        "?AddQATOnlyCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIVCSize@@@Z");
    auto visible = method<int(void*)>("?GetVisibleCategoryCount@CMFCRibbonBar@@QEBAHXZ");
    auto count = method<int(void*)>("?GetVisibleContextCaptionCount@CMFCRibbonBar@@QEAAHXZ");
    auto children = method<int(void*)>("?GetContextCategoryCount@CMFCRibbonContextCaption@@QEAAHXZ");
    auto show = method<void(void*, UINT, int)>("?ShowContextCategories@CMFCRibbonBar@@QEAAXIH@Z");
    auto activate = method<int(void*, UINT)>("?ActivateContextCategory@CMFCRibbonBar@@QEAAHI@Z");
    auto hide = method<int(void*)>("?HideAllContextCategories@CMFCRibbonBar@@QEAAHXZ");
    auto caption = method<void*(void*, UINT)>(
        "?FindContextCaption@CMFCRibbonBar@@IEBAPEAVCMFCRibbonContextCaption@@I@Z");
    auto action = method<HRESULT(void*, VARIANT)>(
        "?accDoDefaultAction@CMFCRibbonContextCaption@@MEAAJUtagVARIANT@@@Z");
    auto find = method<int(void*, DWORD)>("?FindCategoryIndexByData@CMFCRibbonBar@@QEBAHK@Z");
    CHECK(qat(bar, L"Extra", 0, {16,16}));
    auto* a = add(bar, L"Draw", L"Shapes", 37, 3, 0, 0, {16,16}, {32,32}, nullptr);
    auto* b = add(bar, L"Brushes", L"Shapes", 37, 3, 0, 0, {16,16}, {32,32}, nullptr);
    CHECK(a && b && field<INT_PTR>(bar, 0xb60) == 4);
    CHECK(field<void**>(bar, 0xb58)[3] == b && field<UINT>(a, 0xac) == 37);
    DWORD_PTR data = 925;
    std::memcpy(static_cast<BYTE*>(b) + 0xb8, &data, sizeof data);
    CHECK(find(bar, 925) == 3 && find(bar, 11) == -1);
    void* group = caption(bar, 37);
    CHECK(group && !caption(bar, 36) && field<UINT>(group, 0x274) == 37);
    CHECK(visible(bar) == 1 && count(bar) == 0 && children(group) == 0 && !activate(bar, 37));
    show(bar, 37, TRUE);
    CHECK(visible(bar) == 3 && count(bar) == 1 && children(group) == 2);
    auto accessible = method<IAccessible*(void*)>("?GetAccessibleDispatch@CMFCRibbonBar@@QEAAPEAUIDispatch@@XZ");
    auto byIndex = method<void*(void*, long)>(
        "?AccessibleObjectByIndex@CMFCRibbonBar@@QEAAPEAVCMFCBaseAccessibleObject@@J@Z");
    auto* proxy = accessible(bar);
    LONG childCount = 0;
    CHECK(proxy && proxy->get_accChildCount(&childCount) == S_OK && childCount >= 3);
    CHECK(!byIndex(bar, 0) && !byIndex(bar, childCount + 1));
    VARIANT id{};
    id.vt = VT_I4;
    for (id.lVal = 1; id.lVal <= childCount && byIndex(bar, id.lVal) != group; ++id.lVal) {}
    CHECK(id.lVal <= childCount);
    BSTR captionName{};
    CHECK(proxy->get_accName(id, &captionName) == S_OK && !wcscmp(captionName, L"Shapes"));
    ::SysFreeString(captionName);
    IDispatch* dispatch = nullptr;
    CHECK(proxy->get_accChild(id, &dispatch) == S_OK && dispatch);
    IAccessible* context = nullptr;
    CHECK(dispatch->QueryInterface(__uuidof(IAccessible), reinterpret_cast<void**>(&context)) == S_OK);
    CHECK(context->get_accChildCount(&childCount) == S_OK && childCount == 2);
    context->Release();
    dispatch->Release();
    proxy->Release();
    CHECK(activate(bar, 37) && field<void*>(bar, 0xb08) == a);
    VARIANT child{};
    child.vt = VT_I4;
    child.lVal = 2;
    CHECK(action(group, child) == S_OK && field<void*>(bar, 0xb08) == b);
    CHECK(hide(bar) && !hide(bar));
    CHECK(visible(bar) == 1 && count(bar) == 0 && field<void*>(bar, 0xb08) == home);
}

void CheckPreview(void* bar, void* active) {
    auto count = method<int(void*)>("?GetCategoryCount@CMFCRibbonBar@@QEBAHXZ");
    auto visible = method<int(void*)>("?GetVisibleCategoryCount@CMFCRibbonBar@@QEBAHXZ");
    auto enable = method<void(void*, BOOL)>("?EnablePrintPreview@CMFCRibbonBar@@QEAAXH@Z");
    auto preview = method<void*(void*)>("?AddPrintPreviewCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@XZ");
    auto mode = method<void(void*, BOOL)>("?SetPrintPreviewMode@CMFCRibbonBar@@IEAAXH@Z");
    auto panel = method<void*(void*, int)>("?GetPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@H@Z");
    auto find = method<void*(void*, UINT)>("?FindByID@CMFCRibbonPanel@@QEBAPEAVCMFCRibbonBaseElement@@I@Z");
    auto layout = method<SIZE*(void*, SIZE*, BOOL, BOOL)>("?CalcFixedLayout@CMFCRibbonBar@@MEAA?AVCSize@@HH@Z");
    enable(bar, FALSE);
    CHECK(!preview(bar) && count(bar) == 2);
    enable(bar, TRUE);
    auto* category = preview(bar);
    CHECK(category && count(bar) == 3 && visible(bar) == 2);
    CHECK(method<int(void*)>("?GetPanelCount@CMFCRibbonCategory@@QEBAHXZ")(category) == 3);
    CHECK(find(panel(category, 0), 0xe304));
    CHECK(find(panel(category, 1), 0xe305) && find(panel(category, 1), 0xe301));
    CHECK(find(panel(category, 2), 0xe300) && find(panel(category, 2), 0xe302));
    mode(bar, TRUE);
    CHECK(visible(bar) == 1 && field<void*>(bar, 0xb08) == category && field<void*>(bar, 0xb10) == active);
    SIZE size{};
    CHECK(layout(bar, &size, TRUE, TRUE) == &size && size.cx == 0x7fff && size.cy > 30);
    mode(bar, FALSE);
    CHECK(visible(bar) == 2 && field<void*>(bar, 0xb08) == active);
    enable(bar, FALSE);
    CHECK(!field<void*>(bar, 0xb20) && count(bar) == 2);
}

void CheckRibbonSystemMenu(void* bar, HWND owner) {
    alignas(8) BYTE manager[0xc0]{};
    CHECK(method<void*(void*)>("??0CContextMenuManager@@QEAA@XZ")(manager) == manager);
    auto active = method<void*()>("?GetSafeActivePopupMenu@CMFCPopupMenu@@SAPEAV1@XZ");
    auto count = method<int(void*)>("?GetMenuItemCount@CMFCPopupMenu@@QEBAHXZ");
    auto show = method<void(void*, const POINT*)>("?ShowSysMenu@CMFCRibbonBar@@IEAAXAEBVCPoint@@@Z");
    auto system = ::GetSystemMenu(owner, FALSE);
    CHECK(system);
    const POINT point{60, 75};
    show(bar, &point);
    // Without a frame of the library no menu becomes the active one.
    CHECK(!active());
    struct Search { HWND owner, found; } search{owner, nullptr};
    ::EnumThreadWindows(::GetCurrentThreadId(), [](HWND candidate, LPARAM data) -> BOOL {
        auto& search = *reinterpret_cast<Search*>(data);
        if (::GetWindow(candidate, GW_OWNER) != search.owner || !::IsWindowVisible(candidate)) return TRUE;
        search.found = candidate;
        return FALSE;
    }, reinterpret_cast<LPARAM>(&search));
    CHECK(search.found);
    auto* popup = method<void*(HWND)>("?FromHandlePermanent@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(search.found);
    CHECK(popup && count(popup) > 0);
    CHECK(::GetMenuDefaultItem(system, FALSE, 0) == SC_CLOSE);
    CHECK(::GetMenuState(system, SC_MINIMIZE, MF_BYCOMMAND) == static_cast<UINT>(-1));
    CHECK(::GetMenuState(system, SC_RESTORE, MF_BYCOMMAND) & MF_GRAYED);
    auto window = field<HWND>(popup, 0x40);
    CHECK(window && ::IsWindow(window));
    ::SendMessageW(window, WM_CLOSE, 0, 0);
    CHECK(!::IsWindow(window));
    CHECK(::IsMenu(system));
    method<void(void*)>("??1CContextMenuManager@@UEAA@XZ")(manager);
}

void CheckRibbonWindow() {
    HWND owner = ::CreateWindowW(L"STATIC", L"Ribbon owner", WS_POPUP | WS_SYSMENU | WS_MAXIMIZEBOX, 10, 10, 520, 200,
                                 nullptr, nullptr, nullptr, nullptr);
    CHECK(owner);
    auto* parent = method<void*(HWND)>("?FromHandle@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(owner);
    alignas(16) BYTE bar[8400]{};
    CHECK(method<void*(void*, int)>("??0CMFCRibbonBar@@QEAA@H@Z")(bar, FALSE));
    CHECK(method<int(void*, void*, DWORD, UINT)>("?Create@CMFCRibbonBar@@QEAAHPEAVCWnd@@KI@Z")(
        bar, parent, WS_CHILD | WS_VISIBLE, 0x7f01));
    auto window = field<HWND>(bar, 0x40);
    CHECK(window && ::IsWindow(window));
    wchar_t text[64]{};
    CHECK(::GetWindowTextW(window, text, 64) && std::wcscmp(text, L"Ribbon owner") == 0);
    auto* tool = field<void*>(bar, 0xc00);
    CHECK(tool && ::IsWindow(field<HWND>(tool, 0x40)));
    auto add = method<void*(void*, LPCWSTR, UINT, UINT, SIZE, SIZE, int, void*)>(
        "?AddCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIIVCSize@@1HPEAUCRuntimeClass@@@Z");
    auto* first = add(bar, L"&Home", 0, 0, {16,16}, {32,32}, -1, nullptr);
    auto* next = add(bar, L"&View", 0, 0, {16,16}, {32,32}, -1, nullptr);
    auto* button = method<void*()>("?CreateObject@CMFCRibbonButton@@SAPEAVCObject@@XZ")();
    method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z")(button, 1273);
    method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z")(button, L"Help");
    method<void(void*, LPCWSTR)>("?SetToolTipText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z")(button, L"Help topics");
    method<void(void*, void*)>("?AddToTabs@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z")(bar, button);
    CHECK(first && next && ::MoveWindow(window, 0, 0, 520, 175, FALSE));
    auto hit = method<void*(void*, POINT, int, int)>(
        "?HitTest@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z");
    auto* tab = hit(bar, {2, 3}, FALSE, FALSE);
    CHECK(tab);
    int secondX = 0, buttonX = 0;
    for (int x = 3; x < 520; ++x) {
        auto* item = hit(bar, {x, 5}, FALSE, FALSE);
        if (!secondX && item && item != tab) secondX = x;
        if (item == button) { buttonX = x + 1; break; }
    }
    CHECK(secondX && buttonX > secondX);
    POINT previous{}, target{buttonX, 5};
    if (::GetCursorPos(&previous) && ::ClientToScreen(window, &target) && ::SetCursorPos(target.x, target.y)) {
        NMTTDISPINFOW notification{};
        notification.hdr = {field<HWND>(tool, 0x40), 1, TTN_GETDISPINFOW};
        ::SendMessageW(window, WM_NOTIFY, 1, reinterpret_cast<LPARAM>(&notification));
        ::SetCursorPos(previous.x, previous.y);
        CHECK(notification.lpszText && std::wcscmp(notification.lpszText, L"Help topics") == 0);
    }
    auto keyDown = method<BOOL(void*, void*, WPARAM, LPARAM)>(
        "?OnSysKeyDown@CMFCRibbonBar@@QEAAHPEAVCFrameWnd@@_K_J@Z");
    CHECK(keyDown(bar, nullptr, VK_MENU, 0));
    ::SendMessageW(window, WM_TIMER, 0xec1a, 0);
    CHECK(field<int>(bar, 0x414) == 0);
    ::SendMessageW(window, WM_CANCELMODE, 0, 0);
    CHECK(field<int>(bar, 0x414) == -1);
    ::SendMessageW(window, WM_MOUSEMOVE, 0, MAKELPARAM(secondX, 5));
    CHECK(field<void*>(bar, 0x488) == hit(bar, {secondX, 5}, FALSE, FALSE));
    ::SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(secondX, 5));
    ::SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(secondX, 5));
    CHECK(field<void*>(bar, 0xb08) == next);
    const auto point = MAKELPARAM(buttonX, 5);
    ::SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON, point);
    CHECK(field<void*>(bar, 0x490) == button && ::GetCapture() == window);
    ::SendMessageW(window, WM_CANCELMODE, 0, 0);
    CHECK(!field<void*>(bar, 0x490) && !field<void*>(bar, 0x488) && ::GetCapture() != window);
    MSG command{};
    CHECK(!::PeekMessageW(&command, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE));
    ::SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON, point);
    ::SendMessageW(window, WM_LBUTTONUP, 0, point);
    CHECK(::PeekMessageW(&command, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE) && command.wParam == 1273);
    CheckPreview(bar, next);
    CheckRibbonSystemMenu(bar, owner);
    method<void(void*)>("?ForceRecalcLayout@CMFCRibbonBar@@QEAAXXZ")(bar);
    CHECK(hit(bar, {2, 3}, FALSE, FALSE) == tab);
    CHECK(::MoveWindow(window, 0, 0, 200, 150, FALSE));
    CHECK(!hit(bar, {2, 3}, TRUE, FALSE) && (field<DWORD>(bar, 0x478) & 2));
    CHECK(::MoveWindow(window, 0, 0, 520, 175, FALSE));
    CHECK(hit(bar, {2, 3}, TRUE, FALSE) == tab && !(field<DWORD>(bar, 0x478) & 2));
    CHECK(::DestroyWindow(window));
    CHECK(!field<HWND>(bar, 0x40) && !field<void*>(bar, 0xc00));
    method<void(void*)>("??1CMFCRibbonBar@@UEAA@XZ")(bar);
    ::DestroyWindow(owner);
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
    CheckCategory(bar, home);
    CheckCommands(bar, home);
    CheckKeyboard(bar, home, edit, tab);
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

    CheckQuickAccess(bar);
    CheckContexts(bar, home);
    CheckApplication(bar);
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
    method<void(void*, UINT)>("?LoadStdProfileSettings@CWinApp@@IEAAXI@Z")(app, 4);
    auto* recentList = *reinterpret_cast<void**>(storage + 0x118);
    CHECK(recentList);
    auto add = method<void(void*, LPCWSTR)>("?Add@CRecentFileList@@UEAAXPEB_W@Z");
    add(recentList, LR"(C:\logs\File)");
    add(recentList, LR"(C:\work\Just&Me)");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 3);
    auto** items = field<void**>(list, 0x188);
    CHECK(items && !wcscmp(field<LPCWSTR>(items[0], 0xa0), L"History"));
    CHECK(items[1] == find(list, 0xe110) && field<UINT>(items[1], 0x118) == 0xe110);
    CHECK(items[2] == find(list, 0xe111) && !find(list, 0xe112));
    CHECK(!wcscmp(field<LPCWSTR>(items[1], 0xa0), LR"(&1 C:\work\Just&&Me)"));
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
    add(recentList, LR"(C:\logs\File)");
    fill(list);
    CHECK(field<INT_PTR>(list, 0x190) == 3);
    CHECK(!wcscmp(field<LPCWSTR>(find(list, 0xe110), 0xa0), LR"(&1 C:\logs\File)"));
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

void CheckStatusBar() {
    auto ctor = method<void*(void*)>("??0CMFCRibbonStatusBar@@QEAA@XZ");
    auto dtor = method<void(void*)>("??1CMFCRibbonStatusBar@@UEAA@XZ");
    auto create = method<void*()>("?CreateObject@CMFCRibbonStatusBarPane@@SAPEAVCObject@@XZ");
    auto setID = method<void(void*, UINT)>("?SetID@CMFCRibbonBaseElement@@UEAAXI@Z");
    auto setText = method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z");
    auto add = method<void(void*, void*, LPCWSTR, int)>(
        "?AddElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z");
    auto extended = method<void(void*, void*, LPCWSTR, int)>(
        "?AddExtendedElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z");
    auto layout = method<void(void*)>("?RecalcLayout@CMFCRibbonStatusBar@@UEAAXXZ");
    auto fixed = method<SIZE*(void*, SIZE*, int, int)>("?CalcFixedLayout@CMFCRibbonStatusBar@@MEAA?AVCSize@@HH@Z");
    auto size = method<SIZE*(void*, SIZE*, void*)>("?GetIntermediateSize@CMFCRibbonStatusBarPane@@MEAA?AVCSize@@PEAVCDC@@@Z");
    auto area = method<int(void*, RECT*)>("?GetExtendedArea@CMFCRibbonStatusBar@@UEBAHAEAVCRect@@@Z");
    auto hit = method<void*(void*, POINT, int, int)>(
        "?HitTest@CMFCRibbonStatusBar@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z");
    auto info = method<void(void*, LPCWSTR)>("?SetInformation@CMFCRibbonStatusBar@@QEAAXPEB_W@Z");
    auto remove = method<int(void*, UINT)>("?RemoveElement@CMFCRibbonStatusBar@@QEAAHI@Z");
    alignas(16) BYTE bar[0x2220]{};
    bar[0x2218] = 0x5a;
    CHECK(ctor(bar) == bar);
    CHECK(field<int>(bar, 0x20d4) == -1 && bar[0x2218] == 0x5a);
    auto owner = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 10, 20, 400, 30, nullptr, nullptr, nullptr, nullptr);
    CHECK(owner);
    auto* parent = method<void*(HWND)>("?FromHandle@CWnd@@SAPEAV1@PEAUHWND__@@@Z")(owner);
    CHECK(method<int(void*, void*, DWORD, UINT)>("?Create@CMFCRibbonStatusBar@@QEAAHPEAVCWnd@@KI@Z")(
        bar, parent, WS_CHILD | WS_VISIBLE, 0x7f02));
    auto window = field<HWND>(bar, 0x40);
    CHECK(window && ::MoveWindow(window, 0, 0, 400, 30, FALSE));
    void* left = create();
    void* right = create();
    setID(left, 411);
    setID(right, 412);
    setText(left, L"Ready");
    setText(right, L"100%");
    add(bar, left, L"Status", TRUE);
    extended(bar, right, L"Zoom", TRUE);
    CHECK(field<void*>(left, 0xd8) == bar && field<void*>(right, 0xd8) == bar);
    CHECK(!field<BOOL>(left, 0x274) && field<BOOL>(right, 0x274));
    CHECK(field<INT_PTR>(bar, 0x2178) == 1 && field<void**>(bar, 0x2170)[0] == left);
    CHECK(field<INT_PTR>(bar, 0x21a0) == 1 && field<void**>(bar, 0x2198)[0] == right);
    CHECK(field<INT_PTR>(bar, 0x2128) == 1 && !std::wcscmp(field<LPCWSTR*>(bar, 0x2120)[0], L"Status"));
    SIZE bounds{};
    CHECK(fixed(bar, &bounds, TRUE, TRUE) == &bounds && bounds.cx == 0x7fff && bounds.cy >= 24);
    CHECK(size(left, &bounds, nullptr) == &bounds && bounds.cx > 20);
    CHECK(::MoveWindow(window, 0, 0, 320, 30, FALSE));
    auto narrow = field<RECT>(right, 0xc8);
    CHECK(narrow.left > 0 && narrow.right <= 320);
    CHECK(::MoveWindow(window, 0, 0, 400, 30, FALSE));
    CHECK(field<RECT>(right, 0xc8).right == narrow.right + 80);
    RECT ex{};
    CHECK(area(bar, &ex) && ex.left > 200 && ex.right == 400);
    CHECK(hit(bar, {3, 10}, FALSE, FALSE) == left);
    CHECK(hit(bar, {ex.left + 8, 10}, FALSE, FALSE) == right);
    info(bar, L"Saving");
    CHECK(!hit(bar, {3, 10}, FALSE, FALSE) && hit(bar, {ex.left + 8, 10}, FALSE, FALSE) == right);
    info(bar, nullptr);
    CHECK(hit(bar, {3, 10}, FALSE, FALSE) == left);
    CHECK(remove(bar, 412) && !remove(bar, 412));
    CHECK(!field<INT_PTR>(bar, 0x21a0) && !field<INT_PTR>(bar, 0x2150));
    layout(bar);
    CHECK(!area(bar, &ex));
    auto* progress = create();
    setID(progress, 413);
    method<void(void*, void*)>("?AddDynamicElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z")(bar, progress);
    CHECK(field<INT_PTR>(bar, 0x2178) == 2 && field<INT_PTR>(bar, 0x21f8) == 1);
    auto setImages = method<void(void*, HBITMAP, int, COLORREF)>(
        "?SetAnimationList@CMFCRibbonStatusBarPane@@QEAAXPEAUHBITMAP__@@HK@Z");
    auto start = method<void(void*, UINT, UINT)>("?StartAnimation@CMFCRibbonStatusBarPane@@QEAAXII@Z");
    auto tick = method<void(HWND, UINT, UINT_PTR, DWORD)>("?AnimTimerProc@CMFCRibbonStatusBarPane@@KAXPEAUHWND__@@I_KK@Z");
    DWORD pixels[16 * 8]{};
    HBITMAP strip = ::CreateBitmap(16, 8, 1, 32, pixels);
    CHECK(strip);
    setImages(progress, strip, 8, RGB(255, 0, 255));
    ::DeleteObject(strip);
    CHECK(size(progress, &bounds, nullptr) == &bounds && bounds.cx == 26 && bounds.cy == 8);
    start(progress, 1000, 2000);
    auto timer = field<UINT>(progress, 0x284);
    CHECK(timer && field<int>(progress, 0x280) == 0);
    auto started = field<DWORD>(progress, 0x28c);
    tick(nullptr, WM_TIMER, timer, started + 1);
    CHECK(field<int>(progress, 0x280) == 1);
    tick(nullptr, WM_TIMER, timer, started + 2001);
    CHECK(!field<UINT>(progress, 0x284) && field<int>(progress, 0x280) == -1);
    CHECK(remove(bar, 413) && !field<INT_PTR>(bar, 0x21f8));
    ::DestroyWindow(window);
    dtor(bar);
    CHECK(bar[0x2218] == 0x5a);
    ::DestroyWindow(owner);
}

void CheckButtonDescriptions() {
    auto create = method<void*(void*, UINT, LPCWSTR, int, int, BOOL)>(
        "??0CMFCRibbonButton@@QEAA@IPEB_WHHH@Z");
    auto destroy = method<void(void*)>("??1CMFCRibbonButton@@UEAA@XZ");
    auto size = method<SIZE*(void*, SIZE*, void*)>("?GetIntermediateSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z");
    auto describe = method<void(void*, LPCWSTR)>("?SetDescription@CMFCRibbonButton@@UEAAXPEB_W@Z");
    auto allowed = method<BOOL(void*)>("?CanBeAddedToQuickAccessToolBar@CMFCRibbonBaseElement@@UEBAHXZ");
    alignas(8) BYTE first[0x270]{}, second[0x270]{};
    CHECK(create(first, 735, L"Print", -1, -1, TRUE) && create(second, 735, L"Print", -1, -1, TRUE));
    SIZE initial{}, larger{}, unchanged{};
    CHECK(size(first, &initial, nullptr) == &initial && initial.cy > 0);
    describe(first, L"Print the active document");
    CHECK(size(first, &larger, nullptr) == &larger && larger.cx > initial.cx && larger.cy > initial.cy);
    CHECK(size(second, &unchanged, nullptr) == &unchanged && unchanged.cx == initial.cx && unchanged.cy == initial.cy);
    describe(first, L"");
    CHECK(size(first, &larger, nullptr) == &larger && larger.cx == initial.cx && larger.cy == initial.cy);
    CHECK(allowed(first));

    alignas(8) BYTE tools[0x70]{};
    void* type = method<void*()>("?GetThisClass@CUserTool@@SAPEAUCRuntimeClass@@XZ")();
    CHECK(method<void*(void*, UINT, UINT, UINT, void*, UINT, UINT)>(
        "??0CUserToolsManager@@QEAA@IIIPEAUCRuntimeClass@@II@Z")(tools, 735, 736, 750, type, 0, 0));
    CHECK(!allowed(first));
    method<void(void*)>("??1CUserToolsManager@@UEAA@XZ")(tools);
    CHECK(allowed(first));
    destroy(second);
    destroy(first);
}

void CheckTextControls() {
    alignas(8) BYTE label[0x270]{}, check[0x270]{}, link[0x278]{}, copy[0x278]{};
    auto labelSize = method<SIZE*(void*, SIZE*, void*)>("?GetIntermediateSize@CMFCRibbonLabel@@MEAA?AVCSize@@PEAVCDC@@@Z");
    auto checkSize = method<SIZE*(void*, SIZE*, void*)>("?GetIntermediateSize@CMFCRibbonCheckBox@@UEAA?AVCSize@@PEAVCDC@@@Z");
    auto linkSize = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonLinkCtrl@@UEAA?AVCSize@@PEAVCDC@@@Z");
    auto setText = method<void(void*, LPCWSTR)>("?SetText@CMFCRibbonBaseElement@@UEAAXPEB_W@Z");
    auto setLink = method<void(void*, LPCWSTR)>("?SetLink@CMFCRibbonLinkCtrl@@QEAAXPEB_W@Z");
    auto destroyLink = method<void(void*)>("??1CMFCRibbonLinkCtrl@@UEAA@XZ");

    method<void*(void*, LPCWSTR, int)>("??0CMFCRibbonLabel@@QEAA@PEB_WH@Z")(label, L"Caption", TRUE);
    method<void*(void*, UINT, LPCWSTR)>("??0CMFCRibbonCheckBox@@QEAA@IPEB_W@Z")(check, 450, L"Enable");
    method<void*(void*, UINT, LPCWSTR, LPCWSTR)>("??0CMFCRibbonLinkCtrl@@QEAA@IPEB_W0@Z")(
        link, 451, L"Click here", L"https://example.invalid/");
    method<void*(void*)>("??0CMFCRibbonLinkCtrl@@QEAA@XZ")(copy);
    SIZE size{};
    CHECK(labelSize(label, &size, nullptr) == &size && size.cx > 20 && size.cy > 10);
    const auto width = size.cx;
    setText(label, L"Caption with additional text");
    CHECK(labelSize(label, &size, nullptr) == &size && size.cx > width);
    CHECK(checkSize(check, &size, nullptr) == &size && size.cx > 28 && size.cy >= 16);
    CHECK(linkSize(link, &size, nullptr) == &size && size.cx > 20);
    method<void(void*, void*)>("?CopyFrom@CMFCRibbonLinkCtrl@@UEAAXAEBVCMFCRibbonBaseElement@@@Z")(copy, link);
    setLink(link, L"");
    CHECK(!std::wcscmp(field<LPCWSTR>(copy, 0x270), L"https://example.invalid/"));
    CHECK(!method<int(void*)>("?OpenLink@CMFCRibbonLinkCtrl@@QEAAHXZ")(link));
    auto previous = ::GetCursor();
    method<void(void*, POINT)>("?OnMouseMove@CMFCRibbonLinkCtrl@@UEAAXVCPoint@@@Z")(copy, POINT{});
    CHECK(::GetCursor() == ::LoadCursorW(nullptr, MAKEINTRESOURCEW(32649)));
    ::SetCursor(previous);
    destroyLink(copy);
    destroyLink(link);
    method<void(void*)>("??1CMFCRibbonCheckBox@@UEAA@XZ")(check);
    method<void(void*)>("??1CMFCRibbonLabel@@UEAA@XZ")(label);
}

void CheckGallery() {
    auto create = method<void*(void*, UINT, LPCWSTR, int, int, SIZE, int, BOOL)>(
        "??0CMFCRibbonGallery@@QEAA@IPEB_WHHVCSize@@HH@Z");
    auto destroy = method<void(void*)>("??1CMFCRibbonGallery@@UEAA@XZ");
    auto add = method<void(void*, LPCWSTR, int)>("?AddGroup@CMFCRibbonGallery@@QEAAXPEB_WH@Z");
    auto rename = method<void(void*, int, LPCWSTR)>("?SetGroupName@CMFCRibbonGallery@@QEAAXHPEB_W@Z");
    auto name = method<LPCWSTR(void*, int)>("?GetGroupName@CMFCRibbonGallery@@QEBAPEB_WH@Z");
    auto setTip = method<void(void*, int, LPCWSTR)>("?SetItemToolTip@CMFCRibbonGallery@@QEAAXHPEB_W@Z");
    auto tip = method<LPCWSTR(void*, int)>("?GetItemToolTip@CMFCRibbonGallery@@QEBAPEB_WH@Z");
    auto size = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z");
    auto build = method<void(void*)>("?CreateIcons@CMFCRibbonGallery@@IEAAXXZ");
    auto click = method<void(void*, POINT)>("?OnClick@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z");
    auto selected = method<int(UINT)>("?GetLastSelectedItem@CMFCRibbonGallery@@SAHI@Z");
    auto copy = method<void(void*, const void*)>("?CopyFrom@CMFCRibbonGallery@@MEAAXAEBVCMFCRibbonBaseElement@@@Z");
    auto clear = method<void(void*)>("?Clear@CMFCRibbonGallery@@UEAAXXZ");
    alignas(16) BYTE gallery[0x4f8]{}, clone[0x4f8]{};
    CHECK(create(gallery, 1205, L"Shapes", 2, 4, {18,20}, 0, TRUE) == gallery);
    CHECK(create(clone, 1206, L"Clone", -1, -1, {8,8}, 0, TRUE) == clone);
    add(gallery, L"First", 2);
    add(gallery, L"Second", 3);
    setTip(gallery, 3, L"Circle");
    build(gallery);
    rename(gallery, 1, L"Round");
    CHECK(!wcscmp(name(gallery, 1), L"Round") && !name(gallery, 2));
    CHECK(!wcscmp(tip(gallery, 3), L"Circle") && !tip(gallery, -1));
    CHECK(field<int>(gallery, 0x4c8) == 5 && field<INT_PTR>(gallery, 0x280) == 10);
    auto** entries = field<void**>(gallery, 0x278);
    auto* icon = entries[5];
    CHECK(field<void*>(icon, 0x270) == gallery && field<int>(icon, 0x278) == 3);
    SIZE extent{};
    CHECK(size(icon, &extent, nullptr) == &extent && extent.cx == 26 && extent.cy == 28);
    click(icon, {0,0});
    CHECK(selected(1205) == 3 && field<int>(gallery, 0x4c0) == 3 && field<BOOL>(icon, 0x14c));
    copy(clone, gallery);
    clear(gallery);
    CHECK(selected(1205) == -1 && !field<INT_PTR>(gallery, 0x280) && !tip(gallery, 3));
    CHECK(!wcscmp(tip(clone, 3), L"Circle") && !wcscmp(name(clone, 1), L"Round"));
    CHECK(field<INT_PTR>(clone, 0x280) == 10);
    destroy(clone);
    destroy(gallery);
}

void CheckColors() {
    auto create = method<void*(void*, UINT, LPCWSTR, int, COLORREF)>("??0CMFCRibbonColorButton@@QEAA@IPEB_WHK@Z");
    auto destroy = method<void(void*)>("??1CMFCRibbonColorButton@@UEAA@XZ");
    auto group = method<void(void*, LPCWSTR, const void*, BOOL)>(
        "?AddColorsGroup@CMFCRibbonColorButton@@QEAAXPEB_WAEBV?$CList@KK@@H@Z");
    auto document = method<void(void*, LPCWSTR, void*)>(
        "?SetDocumentColors@CMFCRibbonColorButton@@QEAAXPEB_WAEAV?$CList@KK@@@Z");
    auto color = method<COLORREF(void*, int)>("?GetColorByIndex@CMFCRibbonColorButton@@IEBAKH@Z");
    auto highlight = method<void(void*, int)>("?NotifyHighlightListItem@CMFCRibbonColorButton@@MEAAXH@Z");
    auto hot = method<COLORREF(void*)>("?GetHighlightedColor@CMFCRibbonColorButton@@QEBAKXZ");
    auto update = method<void(void*, COLORREF)>("?UpdateColor@CMFCRibbonColorButton@@QEAAXK@Z");
    auto box = method<void(void*, SIZE)>("?SetColorBoxSize@CMFCRibbonColorButton@@QEAAXVCSize@@@Z");
    auto clear = method<void(void*)>("?RemoveAllColorGroups@CMFCRibbonColorButton@@QEAAXXZ");
    struct Node { Node* next; Node* previous; COLORREF value; };
    struct ColorList { void* vptr; Node* head; Node* tail; INT_PTR count; void* free; void* blocks; INT_PTR blockSize; };
    Node first{}, second{};
    first = {&second, nullptr, RGB(210,30,90)};
    second = {nullptr, &first, RGB(30,120,240)};
    ColorList colors{nullptr, &first, &second, 2, nullptr, nullptr, 10};
    alignas(16) BYTE button[0x5d8]{};
    CHECK(create(button, 1122, L"Fill", 1, RGB(20,40,60)) == button);
    CHECK(field<COLORREF>(button, 0x4f8) == RGB(20,40,60) && field<INT_PTR>(button, 0x518) > 0);
    group(button, L"Theme", &colors, TRUE);
    CHECK(field<INT_PTR>(button, 0x518) == 2 && color(button, 1) == second.value);
    first.value = RGB(222,222,222);
    document(button, L"Used", &colors);
    CHECK(color(button, 2) == first.value && color(button, 4) == CLR_INVALID);
    highlight(button, 2);
    CHECK(hot(button) == first.value);
    update(button, second.value);
    CHECK(field<COLORREF>(button, 0x4f8) == second.value);
    box(button, {14,19});
    CHECK(field<SIZE>(button, 0x5d0).cx == 14 && field<SIZE>(button, 0x5d0).cy == 19);
    clear(button);
    CHECK(!field<INT_PTR>(button, 0x518) && !field<INT_PTR>(button, 0x568));
    destroy(button);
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
void CheckRangeControls() {
    auto create = method<void*(void*, UINT, int, int)>("??0CMFCRibbonProgressBar@@QEAA@IHH@Z");
    auto destroy = method<void(void*)>("??1CMFCRibbonProgressBar@@UEAA@XZ");
    auto size = method<SIZE*(void*, SIZE*, void*)>("?GetRegularSize@CMFCRibbonProgressBar@@UEAA?AVCSize@@PEAVCDC@@@Z");
    alignas(8) BYTE first[0x1a0]{}, second[0x1a0]{};
    first[0x198] = second[0x198] = 0x5a;
    create(first, 413, 125, 22);
    create(second, 413, 140, 22);
    SIZE value{};
    CHECK(size(first, &value, nullptr) == &value);
    CHECK(value.cx == 125 && value.cy == 22);
    method<void(void*, int, int)>("?SetRange@CMFCRibbonProgressBar@@QEAAXHH@Z")(first, 7, 37);
    method<void(void*, int, int)>("?SetPos@CMFCRibbonProgressBar@@QEAAXHH@Z")(first, 50, FALSE);
    method<void(void*, BOOL)>("?SetInfiniteMode@CMFCRibbonProgressBar@@QEAAXH@Z")(first, TRUE);
    CHECK(field<int>(first, 0x188) == 37);
    CHECK(field<int>(second, 0x188) == 0);
    CHECK(field<BOOL>(first, 0x194) && !field<BOOL>(second, 0x194));
    method<void(void*, const void*)>(
        "?CopyFrom@CMFCRibbonProgressBar@@MEAAXAEBVCMFCRibbonBaseElement@@@Z")(second, first);
    CHECK(field<int>(second, 0x188) == 37);
    CHECK(field<int>(second, 0x18c) == 125);
    destroy(second);
    destroy(first);
    CHECK(first[0x198] == 0x5a && second[0x198] == 0x5a);

    auto* slider = method<void*()>("?CreateObject@CMFCRibbonSlider@@SAPEAVCObject@@XZ")();
    CHECK(slider && field<int>(slider, 0x190) == 100);
    method<void(void*, int, int)>("?SetRange@CMFCRibbonSlider@@QEAAXHH@Z")(slider, 15, 68);
    method<void(void*, int, int)>("?SetPos@CMFCRibbonSlider@@QEAAXHH@Z")(slider, 120, FALSE);
    CHECK(field<int>(slider, 0x188) == 68);
    method<void(void*)>("??1CMFCRibbonSlider@@UEAA@XZ")(slider);
    ::operator delete(slider);
}
} // namespace

int main() {
    dll = ::LoadLibraryW(L"openmfc.dll");
    if (!dll) {
        std::printf("Failed to load openmfc.dll (%lu)\n", ::GetLastError());
        return 2;
    }
    CheckPanelFactories();
    CheckRangeControls();
    CheckTextControls();
    CheckButtonDescriptions();
    CheckGallery();
    CheckColors();
    CheckUndo();
    CheckTabs();
    CheckRibbonWindow();
    CheckStatusBar();
    CheckRecentFiles();
    std::puts("Ribbon checks passed");
    return 0;
}
