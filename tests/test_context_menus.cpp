// Build with the Microsoft SDK headers and run with either mfc140u or OpenMFC.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
// afxmenuhash.h leaves its data export undecorated.
#define afxMenuHash afxMenuHashStatic
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarsmenupropertypage.h>
#include <afxtoolbarsystemmenubutton.h>
#include <afxtoolbarmenubuttonsbutton.h>
#include <initializer_list>
#include <afxmenuhash.h>
#undef afxMenuHash
extern __declspec(dllimport) CMenuHash afxMenuHash;

#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

static LONG WINAPI Report(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode == 0x406d1388 || e->ExceptionRecord->ExceptionCode == 0x40010006) return EXCEPTION_CONTINUE_SEARCH;
    printf("@exception %lx at %p address %p\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress, (void*)e->ExceptionRecord->ExceptionInformation[1]);
    void* frames[40]; const int n = CaptureStackBackTrace(0, 40, frames, nullptr);
    for (int i = 0; i < n; ++i) { HMODULE m = nullptr; wchar_t name[MAX_PATH]{}; GetModuleHandleExW(6, (LPCWSTR)frames[i], &m); GetModuleFileNameW(m, name, MAX_PATH); printf("@  %ls+%llx\n", wcsrchr(name, 92) ? wcsrchr(name, 92) + 1 : name, (unsigned long long)((BYTE*)frames[i] - (BYTE*)m)); }
    return EXCEPTION_CONTINUE_SEARCH;
}
static int reporting = (setvbuf(stdout, nullptr, _IONBF, 0), AddVectoredExceptionHandler(1, Report), 1);
namespace {
class TestApp : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
    using CWinAppEx::ShowPopupMenu;
    using CWinAppEx::m_bSaveState;
};

class Manager : public CContextMenuManager {
public:
    using CContextMenuManager::CopyOriginalMenuItemsFromMenu;
    using CContextMenuManager::CopyOriginalMenuItemsToMenu;
    using CContextMenuManager::ShowPopupMenu;
    using CContextMenuManager::m_Menus;
    using CContextMenuManager::m_MenuNames;
    using CContextMenuManager::m_MenuOriginalItems;

    CMFCPopupMenu* ShowPopupMenu(HMENU popup, int x, int y, CWnd* owner, BOOL own, BOOL destroy, BOOL right) override {
        if (!intercept)
            return CContextMenuManager::ShowPopupMenu(popup, x, y, owner, own, destroy, right);
        shown = popup;
        location = CPoint(x, y);
        aligned = right;
        CHECK(destroy && !own);
        return &preview;
    }
    bool intercept = true;
    HMENU shown = nullptr;
    CPoint location;
    BOOL aligned = FALSE;
    CMFCPopupMenu preview;
};

struct Resources {
    wchar_t path[MAX_PATH]{};
    HINSTANCE previous = AfxGetResourceHandle(), module = nullptr;
    Resources() {
        wchar_t file[MAX_PATH], dir[MAX_PATH];
        CHECK(::GetTempPathW(MAX_PATH, dir) && ::GetTempFileNameW(dir, L"ctx", 0, path));
        CHECK(::GetModuleFileNameW(nullptr, file, MAX_PATH) && ::CopyFileW(file, path, FALSE));
        HANDLE update = ::BeginUpdateResourceW(path, TRUE);
        CHECK(update);
        // MENU with two commands, a separator and a submenu.
        WORD menu[] = {0, 0, MF_POPUP | MF_END, 'F', 0,
                       0, 301, 'O', 'n', 'e', 0,
                       MF_SEPARATOR, 0, 0,
                       0, 302, 'T', 'w', 'o', 0,
                       MF_POPUP | MF_END, 'M', 0, MF_END, 303, 'X', 0};
        for (UINT id = 100; id <= 101; ++id)
            CHECK(::UpdateResourceW(update, RT_MENU, MAKEINTRESOURCEW(id), 0, menu, sizeof(menu)));
        WORD names[21] = {5, 'F', 'i', 'l', 'e', 's'};
        CHECK(::UpdateResourceW(update, RT_STRING, MAKEINTRESOURCEW(13), 0, names, sizeof(names)));
        WORD prompt[25] = {0, 9, 'R', 'e', 's', 'e', 't', ' ', '%', 's', '?'};
        CHECK(::UpdateResourceW(update, RT_STRING, MAKEINTRESOURCEW(0x3f0), 0, prompt, sizeof(prompt)));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module = ::LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        CHECK(module);
        AfxSetResourceHandle(module);
    }
    ~Resources() {
        AfxSetResourceHandle(previous);
        ::FreeLibrary(module);
        ::DeleteFileW(path);
    }
};

class Hash : public CMenuHash {
public:
    using CMenuHash::m_StoredMenues;
};

class ArchiveProbe : public CMFCToolBar {
public:
    explicit ArchiveProbe(Hash& hash) : cache(hash) {}
    void Serialize(CArchive& ar) override {
        CHECK(cache.IsActive());
        if (ar.IsStoring()) ar << value;
        else ar >> value;
    }
    Hash& cache;
    int value = 0;
};

void checkHash(HMENU menu) {
    Hash cache;
    CHECK(!cache.IsActive());
    ArchiveProbe target(cache);
    CHECK(!cache.LoadMenuBar(menu, &target));
    CHECK(!cache.SaveMenuBar(menu, &target));
    {
        ArchiveProbe source(cache);
        CHECK(source.InsertButton(CMFCToolBarButton(307, 0, L"Save")) == 0);
        source.value = 52;
        CHECK(cache.SaveMenuBar(menu, &source));
        CHECK(!cache.IsActive() && cache.m_StoredMenues.GetCount() == 1);
    }
    HANDLE file = nullptr;
    CHECK(cache.m_StoredMenues.Lookup(menu, file));
    CHECK(file && file != INVALID_HANDLE_VALUE);
    CHECK(cache.LoadMenuBar(menu, &target) && target.value == 52);
    target.value = 0;
    CHECK(cache.LoadMenuBar(menu, &target) && target.value == 52);
    CHECK(cache.RemoveMenu(menu) && !cache.RemoveMenu(menu));
    CHECK(!cache.LoadMenuBar(menu, &target));
    CHECK(::GetFileType(file) == FILE_TYPE_UNKNOWN && ::GetLastError() == ERROR_INVALID_HANDLE);
    CHECK(!cache.IsActive() && cache.m_StoredMenues.IsEmpty());
}

void checkOriginals(Manager& manager) {
    CMFCPopupMenuBar source, copy;
    CHECK(!source.BuildOrigItems(490));
    CHECK(source.BuildOrigItems(100));
    const auto& original = source.GetOrigButtons();
    CHECK(original.GetCount() == 4);
    CHECK(static_cast<const CMFCToolBarButton*>(original.GetHead())->m_nID == 301);
    CHECK(static_cast<const CMFCToolBarButton*>(original.GetAt(original.FindIndex(1)))->m_nStyle & TBBS_SEPARATOR);
    CHECK(original.GetTail()->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)));
    manager.CopyOriginalMenuItemsFromMenu(100, source);
    CHECK(manager.m_MenuOriginalItems.GetCount() == 1);
    CObList* saved = nullptr;
    CHECK(manager.m_MenuOriginalItems.Lookup(100, saved) && saved->GetCount() == 4);
    CHECK(saved->GetHead() != original.GetHead());
    manager.CopyOriginalMenuItemsToMenu(100, copy);
    CHECK(copy.GetOrigButtons().GetCount() == 4 && copy.GetOrigButtons().GetHead() != saved->GetHead());
    CHECK(!source.BuildOrigItems(490) && original.IsEmpty());
    manager.CopyOriginalMenuItemsFromMenu(100, source);
    CHECK(manager.m_MenuOriginalItems.IsEmpty() && copy.GetOrigButtons().GetCount() == 4);
}

void checkPopup() {
    class Popup : public CMFCPopupMenu {
    public:
        void RecalcLayout(BOOL = TRUE) override { ++layouts; }
        using CMFCPopupMenu::get_accName;
        using CMFCPopupMenu::get_accRole;
        using CMFCPopupMenu::get_accState;
        using CMFCPopupMenu::get_accChild;
        using CMFCPopupMenu::get_accChildCount;
        int layouts = 0;
    } popup;
    auto* popupClass = RUNTIME_CLASS(CMFCPopupMenu);
    CHECK(popupClass->m_nObjectSize == sizeof(CMFCPopupMenu) && popupClass->m_wSchema == 0x80000001);
    auto* dynamic = popupClass->CreateObject();
    CHECK(dynamic && dynamic->GetRuntimeClass() == popupClass);
    delete dynamic;
    popup.EnableMenuLogo(17, CMFCPopupMenu::MENU_LOGO_LEFT);
    CHECK(popup.layouts == 1);
    CHECK(!popup.GetHMenu() && !popup.GetMessageWnd() && !popup.IsRightAlign());
    auto* bar = popup.CMFCPopupMenu::GetMenuBar();
    CHECK(bar && !bar->GetSafeHwnd() && bar->GetCount() == 0);
    CHECK(popup.InsertItem(CMFCToolBarMenuButton(410, nullptr, -1, L"First")) == 0);
    CHECK(popup.InsertItem(CMFCToolBarMenuButton(411, nullptr, -1, L"Last")) == 1);
    CHECK(popup.InsertSeparator(1) == 1);
    CHECK(popup.GetMenuItemCount() == 3 && bar->GetCount() == 3);
    CHECK(popup.GetMenuItem(0) == bar->GetButton(0) && bar->GetButton(2)->m_nID == 411);
    long count = 0;
    CHECK(popup.Popup::get_accChildCount(&count) == S_OK && count == 0);
    VARIANT child{}, role{}, state{};
    child.vt = VT_I4;
    CHECK(popup.Popup::get_accRole(child, &role) == S_OK && role.vt == VT_I4 && role.lVal == ROLE_SYSTEM_MENUPOPUP);
    child.lVal = 1;
    BSTR name = nullptr;
    CHECK(popup.Popup::get_accName(child, &name) == S_FALSE && !name);
    CHECK(popup.Popup::get_accState(child, &state) == S_OK && state.vt == VT_I4 && !state.lVal);
    IDispatch* accessible = nullptr;
    CHECK(popup.Popup::get_accChild(child, &accessible) == S_FALSE && !accessible);
    for (int i = 0; i < 3; ++i)
        popup.GetMenuItem(i)->SetRect(CRect(0, i * 18, 60, i * 18 + 18));
    CHECK(popup.Popup::get_accChildCount(&count) == S_OK && count == 2);
    for (long i : {1, 2}) {
        child.lVal = i;
        name = nullptr;
        CHECK(popup.Popup::get_accName(child, &name) == S_OK && name);
        CHECK(!wcscmp(name, i == 1 ? L"First" : L"Last"));
        ::SysFreeString(name);
        CHECK(popup.Popup::get_accRole(child, &role) == S_OK && role.vt == VT_I4 && role.lVal == ROLE_SYSTEM_MENUITEM);
        CHECK(popup.Popup::get_accState(child, &state) == S_OK && state.vt == VT_I4 &&
              state.lVal == (STATE_SYSTEM_FOCUSED | STATE_SYSTEM_FOCUSABLE));
    }
    CHECK(popup.RemoveItem(1) && bar->GetCount() == 2);
    popup.RemoveAllItems();
    CHECK(bar->GetCount() == 0 && popup.GetMenuItemCount() == 0);

    struct OwnedPopup : CMFCPopupMenu {
        explicit OwnedPopup(bool& flag) : destroyed(flag) {}
        ~OwnedPopup() override { destroyed = true; }
        using CMFCPopupMenu::PostNcDestroy;
        bool& destroyed;
    };
    bool destroyed = false;
    (new OwnedPopup(destroyed))->OwnedPopup::PostNcDestroy();
    CHECK(destroyed);
}

LRESULT CALLBACK recordCommand(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    if (message == WM_COMMAND) *reinterpret_cast<UINT*>(data) = LOWORD(wp);
    return ::DefSubclassProc(window, message, wp, lp);
}

void checkToolbarAccessibility() {
    struct Bar : CMFCToolBar {
        using CMFCToolBar::AccGetChildIdByButtonIndex;
        using CMFCToolBar::get_accChildCount;
        using CMFCToolBar::accDoDefaultAction;
        using CMFCToolBar::accHitTest;
        using CMFCToolBar::accNavigate;
    } bar;
    auto owner = ::CreateWindowW(L"STATIC", L"", WS_OVERLAPPEDWINDOW, 20, 20, 320, 220,
                                 nullptr, nullptr, nullptr, nullptr);
    UINT command = 0;
    CHECK(owner && ::SetWindowSubclass(owner, recordCommand, 1, reinterpret_cast<DWORD_PTR>(&command)));
    auto window = ::CreateWindowW(L"STATIC", L"", WS_CHILD, 0, 0, 280, 25, owner, nullptr, nullptr, nullptr);
    CHECK(window && bar.Attach(window));
    for (int i = 0; i < 3; ++i) {
        CHECK(bar.InsertButton(CMFCToolBarButton(410 + i, 0, L"Item")) == i);
        bar.GetButton(i)->SetRect(CRect(i * 42, 0, 42 * (i + 1), 20));
    }
    bar.GetButton(1)->SetVisible(FALSE);
    long count = 0;
    CHECK(bar.Bar::get_accChildCount(&count) == S_OK && count == 2);
    CHECK(bar.AccGetChildIdByButtonIndex(1) == 0 && bar.AccGetChildIdByButtonIndex(2) == 2);
    VARIANT child{}, next{};
    child.vt = VT_I4;
    CHECK(bar.Bar::accNavigate(NAVDIR_LASTCHILD, child, &next) == S_OK && next.vt == VT_I4 && next.lVal == 2);
    POINT point{90, 8};
    CHECK(::ClientToScreen(window, &point));
    CHECK(bar.Bar::accHitTest(point.x, point.y, &child) == S_OK && child.vt == VT_I4 && child.lVal == 2);
    CHECK(bar.Bar::accNavigate(NAVDIR_NEXT, child, &next) == S_FALSE && next.vt == VT_EMPTY);
    CHECK(bar.Bar::accDoDefaultAction(child) == S_OK && command == 412);
    bar.Detach();
    ::DestroyWindow(owner);
}

HMENU trackedMenu = nullptr;
CWnd* trackedOwner = nullptr;
bool chooseCommand = false;
class LogoFrame : public CFrameWndEx {
public:
    void OnDrawMenuLogo(CDC* dc, CMFCPopupMenu* menu, const CRect& logo) override {
        CHECK(dc && menu && logo.Width() >= 24 && logo.Height() > 0);
        last = menu;
        dc->FillSolidRect(logo, RGB(64, 128, 24));
    }
    CMFCPopupMenu* last = nullptr;
};
int attempts = 0;
void CALLBACK menuTimer(HWND, UINT, UINT_PTR, DWORD) {
    CHECK(++attempts < 40);
    auto* menu = CMFCPopupMenu::GetSafeActivePopupMenu();
    if (!menu || !::IsWindow(menu->GetSafeHwnd())) return;
    if (!menu->CMFCPopupMenu::IsIdle()) return;
    CHECK(menu->IsShown());
    CHECK(menu->GetHMenu() == trackedMenu && menu->GetMessageWnd() == trackedOwner);
    CHECK(menu->IsRightAlign() && menu->CMFCPopupMenu::GetMenuBar()->GetCount() == 4);
    auto* bar = menu->CMFCPopupMenu::GetMenuBar();
    CHECK(::IsWindow(bar->GetSafeHwnd()) && ::GetParent(bar->GetSafeHwnd()) == menu->GetSafeHwnd());
    CHECK(::GetDlgCtrlID(bar->GetSafeHwnd()) == 1);
    CHECK(bar->GetButton(0)->GetParentWnd() == bar);
    menu->EnableMenuLogo(24, CMFCPopupMenu::MENU_LOGO_LEFT);
    RECT client{}, barBounds{};
    CHECK(::GetClientRect(menu->GetSafeHwnd(), &client) && ::GetWindowRect(bar->GetSafeHwnd(), &barBounds));
    POINT logo{12, client.bottom / 2};
    CHECK(::ClientToScreen(menu->GetSafeHwnd(), &logo));
    CHECK(menu->CheckArea(CPoint(logo)) == CMFCPopupMenu::LOGO);
    CHECK(menu->CheckArea(CPoint(barBounds.left + 5, barBounds.top + 5)) == CMFCPopupMenu::MENU);
    CHECK(menu->CheckArea(CPoint(0, 0)) == CMFCPopupMenu::OUTSIDE);
    ::RedrawWindow(menu->GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(static_cast<LogoFrame*>(trackedOwner)->last == menu);
    menu->EnableMenuLogo(0);
    if (chooseCommand) {
        menu->PostMessage(WM_KEYDOWN, VK_HOME);
        menu->PostMessage(WM_KEYDOWN, VK_RETURN);
    } else {
        menu->PostMessage(WM_KEYDOWN, VK_ESCAPE);
    }
}

void checkTracking(Manager& manager, HMENU menu) {
    HWND owner = ::CreateWindowExW(0, L"STATIC", L"Owner", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        20, 20, 400, 300, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    CHECK(owner);
    LogoFrame window;
    CHECK(window.Attach(owner));
    CHECK(CMFCPopupMenu::GetAnimationSpeed() == 15 && CMFCPopupMenu::GetForceShadow());
    manager.intercept = false;
    trackedMenu = menu;
    trackedOwner = &window;
    for (auto animation : {CMFCPopupMenu::FADE, CMFCPopupMenu::UNFOLD, CMFCPopupMenu::SLIDE,
                           CMFCPopupMenu::NO_ANIMATION}) {
        CMFCPopupMenu::SetAnimationType(animation);
        window.last = nullptr;
        attempts = 0;
        chooseCommand = animation == CMFCPopupMenu::FADE;
        const auto timer = ::SetTimer(nullptr, 0, 40, menuTimer);
        CHECK(timer);
        const auto command = manager.TrackPopupMenu(menu, 220, 100, &window, TRUE);
        ::KillTimer(nullptr, timer);
        CHECK(command == (chooseCommand ? 301u : 0u));
        CHECK(attempts && !CMFCPopupMenu::GetSafeActivePopupMenu());
        MSG message{};
        CHECK(!::PeekMessageW(&message, owner, WM_COMMAND, WM_COMMAND, PM_REMOVE));
    }
    window.Detach();
    ::DestroyWindow(owner);
}

class MenuPageProbe : public CMFCToolBarsMenuPropertyPage {
public:
    using CMFCToolBarsMenuPropertyPage::CMFCToolBarsMenuPropertyPage;
    using CMFCToolBarsMenuPropertyPage::GetThisMessageMap;
    using CMFCToolBarsMenuPropertyPage::OnSelchangeContextMenuList;
    using CMFCToolBarsMenuPropertyPage::OnResetMenu;
    using CMFCToolBarsMenuPropertyPage::m_pContextMenu;
    using CMFCToolBarsMenuPropertyPage::m_uiContextMenuResId;
};

void CALLBACK resetQuestion(HWND, UINT, UINT_PTR, DWORD) {
    CHECK(++attempts < 40);
    const HWND dialog = ::GetActiveWindow();
    wchar_t type[20]{};
    if (::GetClassNameW(dialog, type, 20) && wcscmp(type, L"#32770") == 0 && ::GetDlgItem(dialog, IDYES))
        ::PostMessageW(dialog, WM_COMMAND, IDYES, 0);
}

void checkMenuPage(Manager& manager, HMENU menu) {
    static_assert(sizeof(MenuPageProbe) == 0xac0);
    CFrameWnd frame;
    HWND owner = ::CreateWindowW(L"STATIC", L"Menu owner", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        20, 20, 440, 340, nullptr, nullptr, nullptr, nullptr);
    printf("@360 ");
    CHECK(owner && frame.Attach(owner));
    MenuPageProbe page(&frame);
    printf("@362 ");
    CHECK(page.GetRuntimeClass()->m_nObjectSize == sizeof(page));
    printf("@363 ");
    CHECK(page.GetThisMessageMap()->lpEntries->nMessage);
    HWND parent = ::CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE, 0, 0, 400, 280, owner,
        nullptr, nullptr, nullptr);
    printf("@366 ");
    CHECK(parent && page.Attach(parent));
    for (int id : {0x407a, 0x407b, 0x407c, 0x4087, 0x4088, 0x409f,
                   0x40ed, 0x40ee, 0x40ef, 0x40f0, 0x40f1, 0x40f2}) {
        const bool combo = id == 0x40ed || id == 0x40ee || id == 0x40f1;
        const bool button = id == 0x4088 || id == 0x40ef || id == 0x40f0 || id == 0x40f2;
        const auto* type = combo ? L"COMBOBOX" : button ? L"BUTTON" : L"STATIC";
        CHECK(::CreateWindowW(type, L"", WS_CHILD | WS_VISIBLE | (combo ? CBS_DROPDOWNLIST : 0),
            0, 0, 220, 90, parent, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), nullptr, nullptr));
    }
    printf("@375 ");
    CHECK(page.UpdateData(FALSE));
    auto& names = page.m_wndContextMenus;
    auto& reset = page.m_wndResetMenuButton;
    printf("@378 ");
    CHECK(names.GetSafeHwnd() == ::GetDlgItem(parent, 0x40ee));
    printf("@379 ");
    CHECK(names.AddString(L"None") == 0 && names.AddString(L"Files") == 1 && names.AddString(L"Tools") == 2);
    CMFCToolBar::SetCustomizeMode(TRUE);
    auto select = [&](int index) {
        CHECK(names.SetCurSel(index) == index);
        page.OnSelchangeContextMenuList();
    };
    printf("@385 ");
    select(0);
    printf("@386 ");
    CHECK(!page.m_pContextMenu && !reset.IsWindowEnabled());
    printf("@387 ");
    select(1);
    auto* popup = page.m_pContextMenu;
    printf("@389 ");
    CHECK(popup && ::IsWindow(popup->GetSafeHwnd()) && popup->GetHMenu() == menu);
    printf("@390 ");
    CHECK(page.m_uiContextMenuResId == 100 && page.m_strContextMenuName == L"Files");
    printf("@391 ");
    CHECK(reset.IsWindowEnabled() && popup->GetMenuItemCount() == 4);
    printf("@392 ");
    CHECK(popup->RemoveItem(0) && popup->GetMenuItemCount() == 3);
    printf("@393 ");
    select(2);
    printf("@394 ");
    CHECK(page.m_pContextMenu && page.m_uiContextMenuResId == 101);
    printf("@395 ");
    CHECK(page.m_pContextMenu->GetHMenu() == ::GetSubMenu(manager.GetMenuById(101), 0));
    printf("@396 ");
    select(1);
    printf("@397 ");
    CHECK(page.m_pContextMenu && page.m_pContextMenu->GetMenuItemCount() == 3);
    attempts = 0;
    const auto timer = ::SetTimer(nullptr, 0, 50, resetQuestion);
    printf("@400 ");
    CHECK(timer);
    printf("@401 ");
    page.OnResetMenu();
    printf("@402 ");
    ::KillTimer(nullptr, timer);
    printf("@403 ");
    CHECK(attempts && page.m_pContextMenu && page.m_pContextMenu->GetMenuItemCount() == 4);
    printf("@404 ");
    CHECK(page.m_pContextMenu->GetMenuItem(0)->m_nID == 301);
    printf("@405 ");
    page.m_pContextMenu->SendMessage(WM_CLOSE);
    printf("@406 ");
    CHECK(!page.m_pContextMenu && page.m_uiContextMenuResId == 0);
    printf("@407 ");
    CHECK(names.GetCurSel() == 0 && !reset.IsWindowEnabled());
    CMFCToolBar::SetCustomizeMode(FALSE);
    printf("@409 ");
    CHECK(page.Detach() == parent);
    printf("@410 ");
    CHECK(frame.Detach() == owner);
    printf("@411 ");
    CHECK(::DestroyWindow(owner));
    printf("@412 ");
    CHECK(::IsMenu(menu));
    printf("@413 ");
    CHECK(manager.ResetState());
}

class BarProbe : public CMFCMenuBar {
public:
    using CMFCMenuBar::BuildOrigItems;
    using CMFCMenuBar::LoadState;
    using CMFCMenuBar::RestoreOriginalState;
    using CMFCMenuBar::SaveState;
    using CMFCMenuBar::m_pMenuButtonRTC;
    void OnDefaultMenuLoaded(HMENU menu) override { loaded = menu; }
    HMENU loaded = nullptr;
};

void checkGlobalData() {
    static_assert(sizeof(AFX_GLOBAL_DATA) == 720);
    auto* global = GetGlobalData();
    CHECK(global && global->m_bInitialized);
    const auto& horizontal = CMFCMenuBar::GetMenuFont(TRUE);
    const auto& vertical = CMFCMenuBar::GetMenuFont(FALSE);
    CHECK(&horizontal == &global->fontRegular && &vertical == &global->fontVert);
    CHECK(horizontal.IsKindOf(RUNTIME_CLASS(CFont)) && vertical.IsKindOf(RUNTIME_CLASS(CFont)));
    CHECK(horizontal.GetSafeHandle() && vertical.GetSafeHandle());
    CHECK(CFont::FromHandle(static_cast<HFONT>(horizontal.GetSafeHandle())) == &horizontal);
    LOGFONTW saved{};
    CHECK(::GetObjectW(horizontal.GetSafeHandle(), sizeof(saved), &saved));
    auto changed = saved;
    changed.lfHeight = -31;
    CHECK(CMFCMenuBar::SetMenuFont(&changed, TRUE));
    LOGFONTW actual{};
    CHECK(::GetObjectW(horizontal.GetSafeHandle(), sizeof(actual), &actual) && actual.lfHeight == -31);
    CHECK(CMFCMenuBar::SetMenuFont(&saved, TRUE));

    HFONT font = nullptr;
    {
        AFX_GLOBAL_DATA local;
        CHECK(!local.m_bInitialized && !local.fontRegular.GetSafeHandle());
        CHECK(local.m_bUseBuiltIn32BitIcons && local.m_nDragFrameThicknessFloat == 4);
        CHECK(local.m_nDragFrameThicknessDock == 3 && local.m_nAutoHideToolBarSpacing == 14);
        CHECK(local.m_nAutoHideToolBarMargin == 4 && local.m_nCoveredMainWndClientAreaPercent == 50);
        CHECK(local.m_nMaxToolTipWidth == -1);
        local.Initialize();
        CHECK(local.m_nBitsPerPixel > 0 && local.m_bEnableAccessibility);
        CHECK(local.brBtnFace.IsKindOf(RUNTIME_CLASS(CBrush)) && local.penBarFace.IsKindOf(RUNTIME_CLASS(CPen)));
        CHECK(local.brBtnFace.GetSafeHandle() && local.penBarFace.GetSafeHandle());
        CHECK(local.fontRegular.IsKindOf(RUNTIME_CLASS(CFont)) && local.fontVert.GetSafeHandle());
        font = static_cast<HFONT>(local.fontRegular.GetSafeHandle());
        CHECK(font && font != horizontal.GetSafeHandle() && CFont::FromHandle(font) == &local.fontRegular);
    }
    LOGFONTW deleted;
    CHECK(!::GetObjectW(font, sizeof(deleted), &deleted) && horizontal.GetSafeHandle());

    CString expected;
    HINSTANCE instance = AfxGetInstanceHandle();
    HCURSOR cursor = ::LoadCursorW(nullptr, IDC_ARROW);
    expected.Format(L"OpenMfc:Test:%x:%x:%x:%x", static_cast<UINT>(reinterpret_cast<UINT_PTR>(instance)),
                    CS_DBLCLKS, static_cast<UINT>(reinterpret_cast<UINT_PTR>(cursor)), COLOR_BTNFACE + 1);
    CString cls = global->RegisterWindowClass(L"OpenMfc:Test");
    CHECK(cls == expected && global->RegisterWindowClass(L"OpenMfc:Test") == cls);
    WNDCLASSW info{};
    CHECK(::GetClassInfoW(instance, cls, &info) && info.hCursor == cursor && info.style == CS_DBLCLKS);
    CHECK(info.hbrBackground == reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1));
    CHECK(::UnregisterClassW(cls, instance));

    CString buffer(L"pre<V>  first<V>next</V>last  </V>post<V>  </V>"), value(L"old");
    CHECK(!global->ExcludeTag(buffer, L"v", value) && value == L"old");
    CHECK(global->ExcludeTag(buffer, L"V", value) && value == L"first<V>next</V>last");
    CHECK(buffer == L"prepost<V>  </V>");
    CHECK(global->ExcludeTag(buffer, L"V", value) && value.IsEmpty() && buffer == L"prepost");
    buffer = L"<V><V>broken</V>";
    CHECK(!global->ExcludeTag(buffer, L"V", value) && buffer == L"<V><V>broken</V>" && value.IsEmpty());
    buffer = L"<V>  \"LT\\t\\n\\r\\bGTAMP\" </V>";
    CHECK(global->ExcludeTag(buffer, L"V", value, TRUE) && value == L"<\t\n\r\b>&" && buffer.IsEmpty());

    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    CBitmap image;
    CHECK(image.CreateBitmap(80, 20, 1, 1, nullptr));
    auto previous = ::SelectObject(dc.GetSafeHdc(), image.GetSafeHandle());
    CHECK(previous && ::PatBlt(dc.GetSafeHdc(), 0, 0, 80, 20, WHITENESS));
    CString text(L"Test");
    CHECK(!global->DrawTextOnGlass(nullptr, &dc, 0, 0, text, CRect(0, 0, 80, 20), DT_SINGLELINE, 2, RGB(255,255,255)));
    bool painted = false;
    for (int y = 0; y < 20 && !painted; ++y)
        for (int x = 0; x < 80; ++x)
            if (::GetPixel(dc.GetSafeHdc(), x, y) == RGB(0,0,0)) { painted = true; break; }
    CHECK(painted && text == L"Test");
    CHECK(::SelectObject(dc.GetSafeHdc(), previous) == image.GetSafeHandle());
}

void checkMenuBar(TestApp& app, HINSTANCE resources) {
    struct Frame : CFrameWndEx {} frame;
    app.m_pMainWnd = &frame;
    HWND window = ::CreateWindowW(L"STATIC", L"Main menu", WS_OVERLAPPEDWINDOW,
        20, 20, 410, 260, nullptr, nullptr, nullptr, nullptr);
    CHECK(window && frame.Attach(window));
    HMENU original = ::LoadMenuW(resources, MAKEINTRESOURCEW(100));
    HMENU other = ::LoadMenuW(resources, MAKEINTRESOURCEW(101));
    CHECK(original && other);
    HMENU restored = nullptr;
    {
        CMFCBaseToolBar base;
        CHECK(base.GetRuntimeClass() == RUNTIME_CLASS(CMFCBaseToolBar));
        CHECK(base.IsKindOf(RUNTIME_CLASS(CPane)) && !base.GetSafeHwnd());
        CObject* plain = RUNTIME_CLASS(CMFCBaseToolBar)->CreateObject();
        CHECK(plain && plain->GetRuntimeClass() == base.GetRuntimeClass());
        delete plain;
        auto* barClass = RUNTIME_CLASS(CMFCMenuBar);
        CHECK(barClass->m_nObjectSize == sizeof(CMFCMenuBar) && barClass->m_wSchema == 0x80000001);
        CObject* created = barClass->CreateObject();
        CHECK(created && created->GetRuntimeClass() == barClass);
        CHECK(created->IsKindOf(RUNTIME_CLASS(CMFCToolBar)));
        CHECK(created->IsKindOf(RUNTIME_CLASS(CMFCBaseToolBar)));
        delete created;
        auto* popupClass = RUNTIME_CLASS(CMFCPopupMenuBar);
        CHECK(popupClass->m_nObjectSize == sizeof(CMFCPopupMenuBar) && popupClass->m_wSchema == 1);
        created = popupClass->CreateObject();
        CHECK(created && created->GetRuntimeClass() == popupClass);
        CHECK(created->IsKindOf(RUNTIME_CLASS(CMFCToolBar)));
        delete created;
        BarProbe bar;
        CHECK(bar.m_pMenuButtonRTC == RUNTIME_CLASS(CMFCToolBarMenuButton));
        CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE, 0x8100));
        CHECK(!bar.BuildOrigItems(490));
        CHECK(bar.BuildOrigItems(100));
        const auto& items = bar.GetOrigButtons();
        CHECK(items.GetCount() == 1 && items.GetHead()->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)));
        auto* button = static_cast<const CMFCToolBarMenuButton*>(items.GetHead());
        CHECK(button->m_nID == 0 && button->m_strText.IsEmpty() && button->GetCommands().GetCount() == 4);
        bar.SetDefaultMenuResId(100);
        bar.CreateFromMenu(original, TRUE, TRUE);
        CHECK(bar.GetHMenu() == original && bar.GetDefaultMenu() == original);
        CHECK(bar.GetCount() == 1 && bar.GetMenuItem(0) == bar.GetButton(0));
        CHECK(bar.GetButton(0)->m_nID == 0 && bar.GetButton(0)->m_strText == L"F");
        const HMENU system = ::GetSystemMenu(window, FALSE);
        CHECK(system && ::EnableMenuItem(system, SC_CLOSE, MF_GRAYED) != UINT(-1));
        bar.SetMaximizeMode(TRUE, &frame, FALSE);
        CHECK(bar.GetCount() == 5 && bar.GetSystemButtonsCount() == 3);
        CHECK(bar.GetSystemMenu() && bar.GetSystemMenu()->GetSysMenu() == system);
        CHECK(bar.GetSystemButton(0, FALSE)->m_uiSystemCommand == SC_MINIMIZE);
        CHECK(bar.GetSystemButton(1, FALSE)->m_uiSystemCommand == SC_RESTORE);
        CHECK(bar.GetSystemButton(2, FALSE)->m_uiSystemCommand == SC_CLOSE);
        CHECK(bar.GetSystemButton(2, FALSE)->m_nStyle & TBBS_DISABLED);
        CHECK(!bar.GetSystemButton(3, FALSE));
        bar.SetMaximizeMode(FALSE, nullptr, FALSE);
        CHECK(!bar.GetSystemMenu() && bar.GetSystemButtonsCount() == 0 && bar.GetCount() == 1);
        CHECK(bar.InsertButton(CMFCToolBarButton(506, -1, L"Extra")) == 1);
        bar.CreateFromMenu(other, FALSE);
        CHECK(bar.GetHMenu() == other && bar.GetDefaultMenu() == original && bar.GetCount() == 1);
        bar.CreateFromMenu(original, FALSE);
        CHECK(bar.GetCount() == 2 && bar.GetMenuItem(1)->m_nID == 506);
        CHECK(bar.SaveState(L"MenuOverrides", 61, 0));
        CHECK(afxMenuHash.RemoveMenu(original));
        CHECK(bar.RemoveButton(1) && bar.GetCount() == 1);
        CHECK(bar.LoadState(L"MenuOverrides", 61, 0));
        CHECK(bar.GetCount() == 2 && bar.GetMenuItem(1)->m_nID == 506);
        CHECK(bar.RestoreOriginalState());
        restored = bar.GetDefaultMenu();
        CHECK(restored && restored != original && ::IsMenu(restored) && bar.loaded == restored);
        CHECK(bar.GetHMenu() == restored && bar.GetCount() == 1 && bar.GetMenuItem(0)->m_strText == L"F");
        CHECK(!::IsMenu(original));
        CHECK(bar.DestroyWindow());
    }
    app.m_pMainWnd = nullptr;
    CHECK(frame.Detach() == window && ::DestroyWindow(window));
    for (auto menu : {original, other, restored}) {
        if (menu) afxMenuHash.RemoveMenu(menu);
        if (::IsMenu(menu)) ::DestroyMenu(menu);
    }
}

void checkWorkspace(Manager& manager, HMENU menu) {
    CHECK(manager.LoadState(nullptr));
    CMFCPopupMenuBar stored;
    CHECK(stored.InsertButton(CMFCToolBarMenuButton(301, nullptr, -1, L"Edited")) == 0);
    CHECK(afxMenuHash.SaveMenuBar(menu, &stored));
    CHECK(manager.SaveState(nullptr));
    CHECK(manager.ResetState());
    CMFCPopupMenuBar restored;
    CHECK(!restored.LoadFromHash(menu));
    CHECK(manager.m_MenuOriginalItems.IsEmpty() && manager.GetMenuById(100));
    CHECK(manager.LoadState(nullptr));
    CHECK(restored.LoadFromHash(menu));
    CHECK(restored.GetCount() == 1 && restored.GetButton(0)->m_nID == 301);
    CHECK(restored.GetButton(0)->m_strText == L"Edited");
    CHECK(manager.ResetState());
}
}

int main() {
    TestApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    app.m_bSaveState = FALSE;
    wchar_t key[128];
    swprintf_s(key, L"OpenMFC-Context-%lu-%llu", ::GetCurrentProcessId(), ::GetTickCount64());
    app.SetRegistryKey(key);
    CHECK(!app.ShowPopupMenu(100, CPoint(0, 0), nullptr));
    Resources resources;
    HMENU root;
    {
        Manager manager;
        CHECK(app.GetContextMenuManager() == &manager);
        CHECK(!manager.AddMenu(L"Missing", 490));
        CHECK(manager.AddMenu(192, 100));
        CHECK(!manager.AddMenu(L"Duplicate", 100));
        CHECK(manager.AddMenu(L"Tools", 101));
        CHECK(manager.m_Menus.GetCount() == 2 && manager.m_MenuNames.GetCount() == 2);
        root = manager.GetMenuById(100);
        HMENU first = ::GetSubMenu(root, 0), found = nullptr;
        CHECK(first && ::GetMenuItemCount(first) == 4);
        CHECK(manager.m_Menus.Lookup(100, found) && found == root);
        CHECK(manager.m_MenuNames.Lookup(L"Files", found) && found == root);
        UINT id = 7;
        CHECK(!manager.GetMenuByName(L"files", &id) && id == 7);
        CHECK(manager.GetMenuByName(L"Files", &id) == root && id == 100);
        CStringList names;
        names.AddTail(L"old");
        manager.GetMenuNames(names);
        CHECK(names.GetCount() == 2 && names.Find(L"Files") && names.Find(L"Tools"));
        CHECK(manager.ShowPopupMenu(100, 17, 22, nullptr, FALSE, TRUE));
        CHECK(manager.shown == first && manager.location == CPoint(17, 22) && manager.aligned);
        CHECK(app.ShowPopupMenu(100, CPoint(31, 40), nullptr));
        CHECK(manager.shown == first && manager.location == CPoint(31, 40) && !manager.aligned);
        checkPopup();
        checkToolbarAccessibility();
        checkHash(first);
        checkOriginals(manager);
        checkWorkspace(manager, first);
        checkTracking(manager, first);
        checkMenuPage(manager, first);
        checkMenuBar(app, resources.module);
        checkGlobalData();
    }
    CHECK(!::IsMenu(root));
    CString path;
    path.Format(L"SOFTWARE\\%s", key);
    CHECK(::RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
    std::puts("Context menu tests passed");
}
