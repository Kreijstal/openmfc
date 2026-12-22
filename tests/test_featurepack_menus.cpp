// Split buttons, menu routing and feature pack toolbars.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxmenubutton.h>
#include <afxdropdowntoolbar.h>
#include <afxshowallbutton.h>
#include <afxtoolbarmenubuttonsbutton.h>
#include <afxtoolbarsystemmenubutton.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct TestApp : CWinAppEx {
    using CWinApp::SetRegistryKey;
};

struct CommandSource : CMFCToolBarButton {
    HWND child = nullptr;
    HWND GetHwnd() override { return child; }
};

struct Frame : CWnd {
    int clicks = 0;
    UINT prompt = 0;
    int toolbarUpdates = 0;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* handler) override {
        if (id == 632 && code == CN_UPDATE_COMMAND_UI) {
            ++toolbarUpdates;
            static_cast<CCmdUI*>(extra)->Enable(TRUE);
            return TRUE;
        }
        return CWnd::OnCmdMsg(id, code, extra, handler);
    }
    int toolbarResets = 0;
    CommandSource command;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == 0x0362) { prompt = static_cast<UINT>(wp); return 0; }
        if (message == AFX_WM_RESETTOOLBAR) ++toolbarResets;
        if (message == WM_APP + 16) return CMFCToolBar::IsLastCommandFromButton(&command);
        if (message == WM_COMMAND && LOWORD(wp) == 312 && HIWORD(wp) == BN_CLICKED)
            ++clicks;
        return CWnd::WindowProc(message, wp, lp);
    }
};
struct Menu : CMFCMenuButton {
    int opens = 0;
    void OnShowMenu() override {
        CHECK(m_bClickOnMenu);
        ++opens;
    }
    void check(Frame& frame) {
        CHECK(!m_bRightArrow && m_bOSMenu && !m_bDefaultClick && !m_hMenu && !m_nMenuResult);
        CHECK(!m_bMenuIsActive && !m_bClickOnMenu && !m_bStayPressed);
        CHECK(Create(L"Menu", WS_VISIBLE | WS_CHILD, CRect(0, 0, 120, 26), &frame, 312));
        CHECK(SendMessage(WM_GETDLGCODE) == DLGC_WANTARROWS);
        SendMessage(WM_KEYDOWN, VK_SPACE);
        SendMessage(WM_KEYDOWN, VK_DOWN);
        MSG msg{m_hWnd, WM_KEYDOWN, VK_RETURN};
        CHECK(PreTranslateMessage(&msg));
        CHECK(opens == 3);
        m_bDefaultClick = TRUE;
        m_nMenuResult = 100;
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(4, 10));
        CHECK(!m_bClickOnMenu && m_nMenuResult == 0);
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(4, 10));
        CHECK(opens == 3 && frame.clicks == 1);
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(117, 10));
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(117, 10));
        CHECK(opens == 4 && frame.clicks == 1);
        CSize size = SizeToContent(FALSE);
        CRect bounds;
        GetWindowRect(&bounds);
        CHECK(bounds.Size() == size && size.cx > 10 && size.cy > 10);
        DestroyWindow();
    }
};

void CheckMenuButton(Frame& frame) {
    Menu probe;
    probe.check(frame);
    CMFCMenuButton button;
    CHECK(button.IsKindOf(RUNTIME_CLASS(CMFCMenuButton)));
    CHECK(button.Create(L"Direct", WS_VISIBLE | WS_CHILD, CRect(0, 0, 120, 26), &frame, 312));
    CHECK(button.SendMessage(WM_GETDLGCODE) == DLGC_WANTARROWS);
    frame.command.child = button.m_hWnd;
    CHECK(!frame.SendMessage(WM_APP + 16));
    CHECK(frame.SendMessage(WM_APP + 16, 0, reinterpret_cast<LPARAM>(button.m_hWnd)));
    frame.command.child = nullptr;
    button.m_hMenu = ::CreatePopupMenu();
    CHECK(button.m_hMenu && ::AppendMenuW(button.m_hMenu, MF_STRING, 101, L"&First"));
    button.m_bStayPressed = TRUE;
    CHECK(button.PostMessage(WM_CHAR, 'f'));
    UINT_PTR timer = ::SetTimer(nullptr, 0, 1000, [](HWND, UINT, UINT_PTR, DWORD) { ::EndMenu(); });
    button.SendMessage(WM_KEYDOWN, VK_DOWN);
    ::KillTimer(nullptr, timer);
    CHECK(button.m_nMenuResult == 101 && frame.clicks == 2);
    ::DestroyMenu(button.m_hMenu);
    button.m_hMenu = nullptr;
    button.DestroyWindow();
}

struct DropBar : CMFCDropDownToolBar {
    void check(Frame& frame) {
        CHECK(m_bLocked && m_sizeCurButtonLocked == CSize(23, 22));
        CHECK(CMFCToolBar::Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 311));
        SetWindowPos(nullptr, 10, 10, 180, 60, SWP_NOZORDER);
        const UINT commands[] = {101, 102, 0, 103, 104, 105};
        CHECK(CMFCToolBar::SetButtons(commands, 6, TRUE));
        CHECK(GetCount() == 6 && m_Buttons.GetCount() == 6);
        CHECK(GetButton(3)->GetImage() == 2);
        GetButton(3)->m_strText = L"Third";
        CHECK(GetButtonText(3) == L"Third");
        CHECK(CMFCToolBar::CalcSize(FALSE) == CSize(124, 22));
        CHECK(CMFCToolBar::CalcSize(TRUE) == CSize(23, 119));
        CMFCToolBar::AdjustLocations();
        CHECK(GetButton(0)->Rect() == CRect(1, 0, 24, 22));
        CHECK(GetButton(2)->Rect() == CRect(47, 0, 55, 22));
        CHECK(WrapToolBar(50) == 3 && GetButton(2)->m_bWrap && GetButton(4)->m_bWrap);
        CHECK(CMFCToolBar::CalcSize(FALSE) == CSize(47, 76));
        CHECK(CMFCToolBar::StretchPane(50, TRUE) == CSize(70, 49));
        CHECK(WrapToolBar(150) == 1);
    }
};

struct Popup : CMFCDropDownFrame {
    static int destroyed;
    ~Popup() override { ++destroyed; }
    void check(DropBar& bar, CMFCDropDownToolbarButton& owner) {
        CHECK(m_bAutoDestroyParent && m_bAutoDestroy && !m_pParentBtn && !m_pWndOriginToolbar);
        m_pParentBtn = &owner;   // told about the end of the frame
        CHECK(CMFCDropDownFrame::Create(&bar, 40, 55, &bar));
        CHECK(m_pWndOriginToolbar == &bar && !GetParentMenuBar() && !GetParentPopupMenu());
        CHECK(m_wndToolBar.GetCount() == bar.GetCount());
        CHECK(m_wndToolBar.GetButton(3) == bar.GetButton(3));
        CHECK(m_wndToolBar.GetButton(3)->Rect() == CRect(0, 53, 23, 75));
        CHECK(::GetCapture() == m_wndToolBar.m_hWnd);
        CRect bounds;
        GetWindowRect(&bounds);
        CHECK(bounds == CRect(40, 55, 69, 180));
        CHECK(SendMessage(WM_MOUSEACTIVATE) == MA_NOACTIVATE);
    }
};
int Popup::destroyed = 0;

struct DropButton : CMFCDropDownToolbarButton {
    using CMFCDropDownToolbarButton::CMFCDropDownToolbarButton;
    void check(DropBar& bar, CMFCToolBar& host, Frame& frame) {
        CHECK(m_nID == 101 && m_strName == L"Colors" && m_iSelectedImage == 0);
        CHECK(!m_uiTimer && !IsDropDown() && GetDropDownToolBar() == &bar);
        SetDefaultCommand(103);
        CHECK(m_nID == 103 && m_iSelectedImage == 2);
        OnChangeParentWnd(&host);
        CHECK(!OnClick(&host, TRUE) && m_uiTimer && !OnClickUp() && !m_uiTimer);
        CHECK(DropDownToolbar(&host) && IsDropDown());
        CHECK(!DropDownToolbar(&host) && OnClickUp() && !IsDropDown());
        CHECK(DropDownToolbar(&host));
        HWND child = ::GetCapture();
        CHECK(child && ::GetParent(child) == m_pPopupMenu->m_hWnd);
        auto* menu = static_cast<CMFCDropDownToolBar*>(CWnd::FromHandlePermanent(child));
        CHECK(menu && menu->GetButton(1) == bar.GetButton(1));
        CRect bounds;
        menu->GetWindowRect(&bounds);
        CHECK(bounds.Size() == CSize(25, 121));
        ::SendMessageW(child, WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(10, 30));
        CHECK(menu->GetButton(1)->m_nStyle & TBBS_PRESSED);
        CHECK(menu->CMFCDropDownToolBar::OnSendCommand(menu->GetButton(1)));
        CHECK(!IsDropDown() && m_nID == 102 && m_iSelectedImage == 1);
        MSG msg{};
        CHECK(::PeekMessageW(&msg, frame.m_hWnd, WM_COMMAND, WM_COMMAND, PM_REMOVE));
        CHECK(msg.wParam == 102 && !msg.lParam);
    }
};

void CheckDropDown(Frame& frame) {
    auto* created = RUNTIME_CLASS(CMFCDropDownToolbarButton)->CreateObject();
    CHECK(created && created->IsKindOf(RUNTIME_CLASS(CMFCDropDownToolbarButton)));
    delete created;
    DropBar bar;
    bar.check(frame);
    auto* popup = new Popup;
    CMFCDropDownToolbarButton owner(L"Owner", &bar);
    popup->check(bar, owner);
    popup->DestroyWindow();
    CHECK(Popup::destroyed == 1);
    DropButton button(L"Colors", &bar);
    CMFCToolBar host;
    CHECK(host.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 312));
    button.check(bar, host, frame);
    host.DestroyWindow();
    bar.DestroyWindow();
}

struct ToolbarResources {
    wchar_t path[MAX_PATH]{};
    HINSTANCE previous = AfxGetResourceHandle(), module = nullptr;
    ToolbarResources() {
        wchar_t file[MAX_PATH], dir[MAX_PATH];
        CHECK(::GetTempPathW(MAX_PATH, dir));
        CHECK(::GetTempFileNameW(dir, L"bar", 0, path));
        CHECK(::GetModuleFileNameW(nullptr, file, MAX_PATH));
        CHECK(::CopyFileW(file, path, FALSE));
        HANDLE update = ::BeginUpdateResourceW(path, TRUE);
        CHECK(update);
        WORD toolbar[] = {1, 12, 10, 4, 110, 111, 0, 112};
        struct {
            BITMAPINFOHEADER info;
            DWORD pixels[36 * 10];
        } bitmap{};
        bitmap.info.biSize = sizeof(bitmap.info);
        bitmap.info.biWidth = 36;
        bitmap.info.biHeight = 10;
        bitmap.info.biPlanes = 1;
        bitmap.info.biBitCount = 32;
        for (auto& pixel : bitmap.pixels) pixel = 0xff0000ff;
        for (UINT id = 123; id <= 125; ++id) {
            CHECK(::UpdateResourceW(update, MAKEINTRESOURCEW(241), MAKEINTRESOURCEW(id), 0,
                                    toolbar, sizeof(toolbar)));
            if (id != 125)
                CHECK(::UpdateResourceW(update, RT_BITMAP, MAKEINTRESOURCEW(id), 0, &bitmap, sizeof(bitmap)));
        }
        CHECK(::EndUpdateResourceW(update, FALSE));
        module = ::LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        CHECK(module);
        AfxSetResourceHandle(module);
    }
    ~ToolbarResources() {
        AfxSetResourceHandle(previous);
        ::FreeLibrary(module);
        ::DeleteFileW(path);
    }
};

struct ResourceBar : CMFCToolBar {
    void check(Frame& frame, BOOL locked, UINT id, int offset) {
        CHECK(CMFCToolBar::Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 321));
        int resets = frame.toolbarResets;
        CHECK(!CMFCToolBar::LoadToolBar(126, 0, 0, locked));
        if (locked) CHECK(CMFCToolBar::LoadToolBar(125, 0, 0, TRUE) && !GetResourceID() && !GetCount());
        CMFCToolBarInfo info;
        if (locked) info.m_uiColdResID = info.m_uiDisabledResID = info.m_uiMenuResID = 124;
        CHECK(CMFCToolBar::LoadToolBarEx(id, info, locked));
        CHECK(info.m_uiHotResID == id && GetResourceID() == id);
        CHECK(frame.toolbarResets == resets + 1);
        CHECK(m_bLocked == locked && m_iImagesOffset == offset);
        CHECK(GetCount() == 4 && m_OrigButtons.GetCount() == 4 && m_OrigResetButtons.GetCount() == 4);
        CHECK(GetButton(3)->m_nID == 112 && GetButton(3)->GetImage() == offset + 2);
        if (locked) {
            CHECK(m_sizeButtonLocked == CSize(18, 16) && m_sizeImageLocked == CSize(12, 10));
            CHECK(m_ImagesLocked.GetCount() == 3 && m_ColdImagesLocked.GetCount() == 3);
            CHECK(m_DisabledImagesLocked.GetCount() == 3 && m_MenuImagesLocked.GetCount() == 3);
        } else {
            CHECK(m_sizeButton == CSize(18, 16) && m_sizeImage == CSize(12, 10));
            CHECK(m_Images.GetCount() >= offset + 3);
            const UINT custom[] = {112, 0, 110};
            CHECK(CMFCToolBar::SetButtons(custom, 3, FALSE));
            CHECK(GetCount() == 3 && GetButton(0)->GetImage() == offset + 2);
        }
        DestroyWindow();
    }
};

struct ResourceImages : CMFCToolBarImages {
    void check(HINSTANCE module) {
        SetImageSize(CSize(12, 10));
        CHECK(Load(123) && GetCount() == 3 && GetResourceOffset(123) == -1);
        CHECK(Load(124, module, TRUE) && GetCount() == 6 && GetResourceOffset(124) == 3);
        CHECK(m_lstOrigResInstances.GetCount() == 1 && m_lstOrigResInstances.GetHead() == module);
        ResourceImages copy;
        CHECK(CopyTo(copy) && copy.GetResourceOffset(124) == 3);
        OnSysColorChange();
        CHECK(GetCount() == 3 && GetResourceOffset(124) == 3);
        Clear();
        CHECK(m_lstOrigResIds.IsEmpty() && m_lstOrigResInstances.IsEmpty());
        CHECK(GetResourceOffset(124) == -1 && copy.GetResourceOffset(124) == 3);
        CHECK(Load(123, nullptr, TRUE) && GetResourceOffset(123) == 0);
        CHECK(Load(124, module, TRUE) && GetResourceOffset(124) == 3);
        CHECK(Load(123, module, TRUE) && GetCount() == 6);
        CHECK(m_lstOrigResIds.GetCount() == 2 && m_lstOrigResInstances.GetHead() == module);
        CHECK(Load(123) && GetCount() == 3 && m_lstOrigResIds.IsEmpty());
    }
};

void CheckToolbarResources(Frame& frame) {
    ToolbarResources resources;
    ResourceImages().check(resources.module);
    ResourceBar().check(frame, TRUE, 123, 0);
    ResourceBar().check(frame, FALSE, 123, 0);
    ResourceBar().check(frame, FALSE, 124, 3);
    ResourceBar().check(frame, FALSE, 123, 0);
}

void CheckUsage() {
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(201));
    CMFCToolBar::AddBasicCommand(200);
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(200));
    CHECK(CMFCToolBar::IsCommandRarelyUsed(201));
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(0xe110));
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(0xe210));
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(0x427c));
    CMFCToolBar::AddCommandUsage(201);
    CHECK(!CMFCToolBar::IsCommandRarelyUsed(201));
}

__declspec(noinline) void CheckButtonDispatch(CMFCToolBarButton& button, CMFCToolBarButton& other) {
    CHECK(button.CompareWith(other));
    button.SetStyle(TBBS_DISABLED);
    CHECK(button.m_nStyle == TBBS_DISABLED);
    button.SetImage(26);
    CHECK(button.GetImage() == 26 && GetCmdMgr()->GetCmdImage(button.m_nID, FALSE) == 26);
    other.SetImage(-1);
    CHECK(other.GetImage() == 26);
    button.SetRect(CRect(1, 2, 20, 23));
    CHECK(button.GetInvalidateRect() == button.Rect());
    CHECK(button.GetAccCount() == 1);
    button.SetStyle(TBBS_SEPARATOR);
    CHECK(button.GetAccCount() == 0);
    CHECK(!button.IsOwnerOf(nullptr) && !button.HasFocus());
}

void CheckToolbarButtons() {
    CMFCToolBarButton first(410, 7, L"First"), second(410, -1, L"Second");
    CHECK(second.GetImage() == 7);
    CheckButtonDispatch(first, second);
    HMENU one = ::CreatePopupMenu(), two = ::CreatePopupMenu();
    CHECK(one && two);
    CHECK(::AppendMenuW(one, MF_STRING, 101, L"Before"));
    CHECK(::AppendMenuW(two, MF_STRING, 101, L"After"));
    {
        CMFCToolBarMenuButton left(UINT(-1), one, -1, L"Left");
        CMFCToolBarMenuButton right(UINT(-1), two, -1, L"Right");
        CHECK(left.CompareWith(right) && right.CompareWith(left));
        CHECK(::AppendMenuW(two, MF_STRING, 102, L"Inserted"));
        right.CreateFromMenu(two);
        CHECK(!left.CompareWith(right));
    }
    ::DestroyMenu(one);
    ::DestroyMenu(two);
}

void CheckMenuCommands() {
    HMENU menu = ::CreatePopupMenu(), child = ::CreatePopupMenu();
    CHECK(menu && child);
    CHECK(::AppendMenuW(child, MF_STRING, 700, L"Child"));
    CHECK(::AppendMenuW(menu, MF_STRING | MF_CHECKED, 701, L"First"));
    CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
    CHECK(::AppendMenuW(menu, MF_STRING | MF_DISABLED, 702, L"Second"));
    CHECK(::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(child), L"Submenu"));
    CHECK(::SetMenuDefaultItem(menu, 701, FALSE));
    CMFCToolBarMenuButton item(UINT(-1), menu, 6, L"Commands");
    item.SetMenuPaletteMode(TRUE, 3);
    CHECK(::DestroyMenu(menu));
    CHECK(item.GetImage() == 6 && item.GetCommands().GetCount() == 4);
    auto* nested = static_cast<const CMFCToolBarMenuButton*>(item.GetCommands().GetTail());
    CHECK(nested->m_nID == UINT(-1) && nested->GetCommands().GetCount() == 1);
    auto* first = static_cast<const CMFCToolBarMenuButton*>(item.GetCommands().GetHead());
    CHECK(first->m_nID == 701 && (first->m_nStyle & TBBS_CHECKED));
    CHECK(!first->CreateMenu());
    CMFCToolBarMenuButton copy(item);
    CHECK(copy.IsMenuPaletteMode() && copy.GetPaletteRows() == 3 && copy.CompareWith(item));
    CHECK(copy.GetCommands().GetHead() != first && copy.GetCommands().GetTail() != nested);
    auto* leaf = static_cast<const CMFCToolBarMenuButton*>(nested->GetCommands().GetHead());
    CHECK(leaf->m_nID == 700);
    const_cast<CMFCToolBarMenuButton*>(leaf)->m_nID = 703;
    CHECK(!copy.CompareWith(item));
    menu = item.CreateMenu();
    CHECK(menu && ::GetMenuItemCount(menu) == 4);
    CHECK(::GetMenuDefaultItem(menu, FALSE, 0) == 701);
    CHECK(::GetMenuState(menu, 2, MF_BYPOSITION) & MFS_DISABLED);
    CHECK(::GetMenuItemID(::GetSubMenu(menu, 3), 0) == 703);
    CHECK(::DestroyMenu(menu));
    CMemFile file;
    {
        CArchive save(&file, CArchive::store);
        item.Serialize(save);
        save.Close();
    }
    file.SeekToBegin();
    {
        CArchive load(&file, CArchive::load);
        copy.Serialize(load);
        load.Close();
    }
    CHECK(copy.IsMenuPaletteMode() && copy.GetPaletteRows() == 3 && copy.CompareWith(item));
    copy.CreateFromMenu(nullptr);
    CHECK(copy.GetCommands().IsEmpty() && !item.GetCommands().IsEmpty());
}

void CheckSystemMenuButtons() {
    CMFCToolBarMenuButtonsButton close(SC_CLOSE);
    CHECK(close.m_nID == 0 && close.m_uiSystemCommand == SC_CLOSE);
    CHECK(!close.CanBeStored() && !close.HaveHotBorder());
    CHECK(!close.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton)));
    auto* caption = static_cast<CMFCToolBarMenuButtonsButton*>(
        RUNTIME_CLASS(CMFCToolBarMenuButtonsButton)->CreateObject());
    CHECK(caption);
    caption->CopyFrom(close);
    CHECK(caption->m_uiSystemCommand == SC_CLOSE);
    SIZE size = caption->OnCalculateSize(nullptr, CSize(13, 33), TRUE);
    CHECK(size.cx == ::GetSystemMetrics(SM_CXMENUSIZE) && size.cy == ::GetSystemMetrics(SM_CYMENUSIZE));
    delete caption;

    HMENU menu = ::CreatePopupMenu();
    HICON icon = ::LoadIconW(nullptr, IDI_APPLICATION);
    CHECK(menu && icon);
    CHECK(::AppendMenuW(menu, MF_STRING, SC_RESTORE, L"Restore"));
    CHECK(::AppendMenuW(menu, MF_STRING, SC_CLOSE, L"Close"));
    {
        CMFCToolBarSystemMenuButton system(menu, icon);
        CHECK(system.GetSysMenuIcon() == icon && system.GetSysMenu() == menu);
        CHECK(!system.CanBeStored() && !system.HaveHotBorder() && !system.IsBorder());
        CHECK(system.GetCommands().GetCount() == 2);
        auto* copy = static_cast<CMFCToolBarSystemMenuButton*>(
            RUNTIME_CLASS(CMFCToolBarSystemMenuButton)->CreateObject());
        CHECK(copy && copy->IsKindOf(RUNTIME_CLASS(CMFCToolBarSystemMenuButton)));
        copy->CopyFrom(system);
        CHECK(copy->GetSysMenuIcon() == icon && copy->GetSysMenu() == menu);
        size = copy->OnCalculateSize(nullptr, CSize(13, 33), TRUE);
        CHECK(size.cx == ::GetSystemMetrics(SM_CXMENUSIZE) && size.cy == 33);
        CHECK(::EnableMenuItem(menu, SC_CLOSE, MF_GRAYED) != UINT(-1));
        HMENU view = copy->CreateMenu();
        CHECK(view && view != menu && (::GetMenuState(view, SC_CLOSE, MF_BYCOMMAND) & MF_GRAYED));
        CHECK(::DestroyMenu(view));
        delete copy;
    }
    CHECK(::DestroyMenu(menu));
}

struct SavedToolbar : CMFCToolBar {
    void check(Frame& frame, const wchar_t* profile) {
        CHECK(CMFCToolBar::Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 340));
        const UINT commands[] = {501, 502, 0, 503, 504, 505};
        CHECK(CMFCToolBar::SetButtons(commands, 6, TRUE));
        EnableCustomizeButton(TRUE, 333, L"Edit", TRUE);
        CHECK(GetCount() == 7 && GetButton(6)->m_nID == 0);
        EnableCustomizeButton(TRUE, 334, L"Modify", TRUE);
        CHECK(GetCount() == 7 && m_Buttons.GetCount() == 7);
        CHECK(CMFCToolBar::SetButtons(commands, 6, TRUE));
        CHECK(GetCount() == 7 && m_OrigResetButtons.GetCount() == 7);
        EnableCustomizeButton(FALSE, 334, L"");
        CHECK(m_bQuickCustomize && !m_pCustomizeBtn && GetCount() == 6 && m_Buttons.GetCount() == 6);
        CHECK(CMFCToolBar::InsertButton(CMFCToolBarButton(501, 2)) == 6);
        CHECK(ReplaceButton(501, CMFCToolBarButton(566, 3), TRUE) == 2);
        CHECK(CMFCToolBar::SaveState(profile, 340, 5));

        const UINT update[] = {501, 506, 0, 503, 504, 505};
        CHECK(CMFCToolBar::SetButtons(update, 6, TRUE));
        CHECK(CMFCToolBar::LoadState(profile, 340, 5));
        CHECK(m_bResourceWasChanged && GetCount() == 7 && m_Buttons.GetCount() == 7);
        CHECK(GetButton(0)->m_nID == 566 && GetButton(6)->m_nID == 566);
        CHECK(GetButton(1)->m_nID == 506 && GetButton(1)->GetImage() == 1);
        CHECK(CommandToIndex(502) == -1 && m_OrigResetButtons.GetCount() == 7);
        auto* added = static_cast<CMFCToolBarButton*>(m_OrigResetButtons.GetAt(m_OrigResetButtons.FindIndex(1)));
        CHECK(added->m_nID == 506);
        CHECK(!CMFCToolBar::SmartUpdate(m_OrigButtons) && !m_bResourceWasChanged);
        CObList reordered;
        CMFCToolBarButton last(505, 4), middle(504, 3), first(501, 0);
        CMFCToolBarButton extra(506, 1), separator(0, -1), group(503, 2);
        reordered.AddTail(&last);
        reordered.AddTail(&middle);
        reordered.AddTail(&separator);
        reordered.AddTail(&group);
        reordered.AddTail(&extra);
        reordered.AddTail(&first);
        CHECK(CMFCToolBar::SmartUpdate(reordered) && m_bResourceWasChanged);
        CHECK(GetCount() == 7 && GetButton(0)->m_nID == 566);
        DestroyWindow();
    }
};

struct PopupBar : CMFCPopupMenuBar {
    void check() {
        HMENU menu = ::CreatePopupMenu(), child = ::CreatePopupMenu();
        CHECK(menu && child);
        CHECK(::AppendMenuW(child, MF_STRING, 604, L"Nested"));
        CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
        CHECK(::AppendMenuW(menu, MF_STRING | MF_CHECKED, 200, L"&One"));
        CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
        CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
        CHECK(::AppendMenuW(menu, MF_STRING | MF_DISABLED, 602, L"&Two\tCtrl+C"));
        CHECK(::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(child), L"Children"));
        CHECK(::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr));
        CHECK(::SetMenuDefaultItem(menu, 200, FALSE));
        CHECK(CMFCPopupMenuBar::ImportFromMenu(menu, TRUE));
        CHECK(GetCount() == 4 && m_Buttons.GetCount() == 4 && m_bAreAllCommandsShown);
        CHECK(GetButton(0)->m_nID == 200 && (GetButton(0)->m_nStyle & TBBS_CHECKED));
        CHECK(GetButton(1)->m_nStyle & TBBS_SEPARATOR);
        CHECK(GetButton(2)->m_nID == 602 && (GetButton(2)->m_nStyle & TBBS_DISABLED));
        CHECK(GetButton(3)->m_nID == UINT(-1) && m_uiDefaultMenuCmdId == 200);
        CHECK(GetGutterWidth() > 0);
        CSize size = CMFCPopupMenuBar::CalcSize(FALSE);
        CHECK(size.cx > 50 && size.cy > 45 && m_arColumns.GetSize() == 1);
        m_iMinWidth = 250;
        CHECK(CMFCPopupMenuBar::CalcSize(FALSE).cx >= 250);
        m_iMinWidth = -1;
        m_iMaxWidth = 85;
        m_bDisableSideBarInXPMode = TRUE;
        CHECK(GetGutterWidth() == 0 && CMFCPopupMenuBar::CalcSize(FALSE).cx <= 85);
        HMENU exported = CMFCPopupMenuBar::ExportToMenu();
        CHECK(exported && ::GetMenuItemCount(exported) == 4);
        CHECK(::GetMenuDefaultItem(exported, FALSE, 0) == 200);
        CHECK(::GetMenuItemID(::GetSubMenu(exported, 3), 0) == 604);
        ::DestroyMenu(exported);
        CHECK(CMFCPopupMenuBar::ImportFromMenu(menu, FALSE));
        CHECK(GetCount() == 3 && !m_bAreAllCommandsShown);
        UINT command;
        CHECK(m_HiddenItemsAccel.Lookup('T', command) && command == 602);
        CHECK(!CMFCPopupMenuBar::ImportFromMenu(nullptr) && GetCount() == 0);
        ::DestroyMenu(menu);
    }
};

struct CommandFrame : CFrameWnd {
    int calls = 0;
    BOOL OnCmdMsg(UINT id, int code, void* data, AFX_CMDHANDLERINFO* handler) override {
        if (code != CN_UPDATE_COMMAND_UI || id < 631 || id > 633) return FALSE;
        auto& ui = *static_cast<CCmdUI*>(data);
        CHECK(ui.m_nIndexMax == 7 && ui.m_nID == id);
        CHECK(ui.m_pOther && !ui.m_pMenu && !ui.m_pSubMenu);
        ++calls;
        ui.Enable(id != 632);
        if (id == 631) {
            ui.SetCheck(2);
            ui.SetText(L"&Build\tCtrl+B");
        } else if (id == 633) {
            ui.SetRadio(TRUE);
        }
        return TRUE;
    }
};

struct UpdatingToolbar : CMFCToolBar {
    void check(Frame& parent) {
        CHECK(CMFCToolBar::Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP, 337));
        const UINT commands[] = {631, 632, 0, 633, 634, SC_CLOSE, 0xff07};
        CHECK(CMFCToolBar::SetButtons(commands, 7, TRUE));
        CommandFrame target;
        SetIgnoreSetText(FALSE);
        CMFCToolBar::OnUpdateCmdUI(&target, TRUE);
        CHECK(target.calls == 3);
        CHECK(GetButton(0)->m_nStyle & TBBS_INDETERMINATE);
        CHECK(GetButton(0)->m_strText == L"&Build");
        CHECK(GetButton(1)->m_nStyle & TBBS_DISABLED);
        CHECK(GetButton(3)->m_nStyle & TBBS_CHECKED);
        CHECK(GetButton(4)->m_nStyle & TBBS_DISABLED);
        CHECK(!(GetButton(5)->m_nStyle & TBBS_DISABLED));
        CHECK(!(GetButton(6)->m_nStyle & TBBS_DISABLED));
        SetIgnoreSetText(TRUE);
        GetButton(0)->m_strText = L"&Make";
        CMFCToolBar::OnUpdateCmdUI(&target, FALSE);
        CHECK(GetButton(0)->m_strText == L"&Make");
        m_bRouteCommandsViaFrame = FALSE;
        parent.toolbarUpdates = 0;
        UpdateButton(1);
        CHECK(parent.toolbarUpdates == 1 && !(GetButton(1)->m_nStyle & TBBS_DISABLED));
        GetButton(0)->m_bText = TRUE;
        RebuildAccelerationKeys();
        CHECK(!CMFCToolBar::TranslateChar('Q'));
        CHECK(CMFCToolBar::TranslateChar('M'));
        MSG msg{};
        CHECK(::PeekMessageW(&msg, parent.m_hWnd, WM_COMMAND, WM_COMMAND, PM_REMOVE));
        CHECK(msg.wParam == 631);
        ShowCommandMessageString(631);
        CHECK(parent.prompt == 631);
        ShowCommandMessageString(SC_CLOSE);
        CHECK(parent.prompt == 0xef06);
        ShowCommandMessageString(UINT(-1));
        CHECK(parent.prompt == 0xe001);
        CHECK(DestroyWindow());
    }
};

struct TipToolbar : CMFCToolBar {
    mutable int callbacks = 0;
    BOOL OnUserToolTip(CMFCToolBarButton* button, CString& text) const override {
        ++callbacks;
        if (button->m_nID != 750) return FALSE;
        text = L"Run command";
        return TRUE;
    }
    void check(Frame& frame) {
        CHECK(CMFCToolBar::Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 338));
        CHECK(m_pToolTip && m_pToolTip->m_hWnd);
        CHECK(::SetWindowPos(m_hWnd, nullptr, 1, 120, 310, 35, SWP_NOZORDER));
        const UINT commands[]{750, 0, 751};
        CHECK(CMFCToolBar::SetButtons(commands, 3));
        CMFCToolBar::AdjustLocations();
        UpdateTooltips();
        CHECK(m_nTooltipsCount == 2 && m_pToolTip->GetToolCount() == 2);
        CToolInfo tool{};
        CHECK(m_pToolTip->GetToolInfo(tool, this, 1));
        CHECK(!m_pToolTip->GetToolInfo(tool, this, 2));
        CHECK(m_pToolTip->GetToolInfo(tool, this, 3));
        CHECK(tool.lpszText == LPSTR_TEXTCALLBACKW);
        CRect first, last;
        CMFCToolBar::GetItemRect(0, first);
        CMFCToolBar::GetItemRect(2, last);
        CHECK(!first.IsRectEmpty() && !last.IsRectEmpty() && ::EqualRect(last, &tool.rect));

        TOOLINFOW info{};
        info.cbSize = offsetof(TOOLINFOW, lpReserved);
        callbacks = 0;
        CHECK(CMFCToolBar::OnToolHitTest(first.CenterPoint(), nullptr) == 750);
        CHECK(callbacks == 0);
        CHECK(CMFCToolBar::OnToolHitTest(first.CenterPoint(), &info) == 750 && callbacks == 1);
        CHECK(info.hwnd == m_hWnd && info.uId == 750 && ::EqualRect(&info.rect, first));
        CHECK(info.lpszText && wcscmp(info.lpszText, L"Run command") == 0);
        std::free(info.lpszText);
        info.lpszText = nullptr;
        GetButton(2)->m_bUserButton = TRUE;
        GetButton(2)->m_strText = L"&Release";
        CHECK(CMFCToolBar::OnToolHitTest(last.CenterPoint(), &info) == 751 && callbacks == 2);
        CHECK(info.lpszText && wcscmp(info.lpszText, L"Release") == 0);
        std::free(info.lpszText);
        info.lpszText = nullptr;
        SetShowTooltips(FALSE);
        CHECK(CMFCToolBar::OnToolHitTest(first.CenterPoint(), &info) == -1 && callbacks == 2);
        SetShowTooltips(TRUE);
        CHECK(DestroyWindow());
        CHECK(!m_pToolTip);
    }
};

void CheckShowAll() {
    auto* button = static_cast<CMFCShowAllButton*>(RUNTIME_CLASS(CMFCShowAllButton)->CreateObject());
    CHECK(button && button->IsKindOf(RUNTIME_CLASS(CMFCShowAllButton)));
    CClientDC dc(nullptr);
    SIZE size = button->OnCalculateSize(&dc, CSize(22, 22), TRUE);
    CHECK(size.cx == 50 && size.cy == 15);
    CHECK(!button->OnClick(nullptr, FALSE));
    TOOLINFOW info{sizeof(info)};
    CHECK(button->OnToolHitTest(nullptr, &info) && info.lpszText && info.lpszText[0]);
    std::free(info.lpszText);
    delete button;
}
} // namespace

int main() {
    TestApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    wchar_t key[128];
    swprintf_s(key, L"OpenMFC-Bar-%lu-%llu", ::GetCurrentProcessId(), ::GetTickCount64());
    app.SetRegistryKey(key);
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&init));
    Frame frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
                         CRect(0, 0, 320, 200), nullptr, 0));
    CheckMenuButton(frame);
    CheckDropDown(frame);
    CheckToolbarResources(frame);
    CheckUsage();
    CheckToolbarButtons();
    CheckMenuCommands();
    CheckSystemMenuButtons();
    SavedToolbar().check(frame, app.GetRegSectionPath(L"Toolbars"));
    PopupBar().check();
    CheckShowAll();
    UpdatingToolbar().check(frame);
    TipToolbar().check(frame);
    CString path;
    path.Format(L"SOFTWARE\\%s", key);
    CHECK(::RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
    std::puts("Feature pack menu tests passed");
}
