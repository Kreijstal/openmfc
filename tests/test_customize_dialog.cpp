// The toolbar customization sheet: its categories of commands, pages and window.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxribbonres.h>

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stdout, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace customize_dialog {
std::string events;

struct App : CWinAppEx { using CWinAppEx::SetRegistryKey; };

class Spy : public CMFCToolBarButton {
    DECLARE_SERIAL(Spy)
public:
    Spy() { ++alive; }
    Spy(UINT id, LPCWSTR text, int image = 1) : CMFCToolBarButton(id, image, text) { ++alive; }
    ~Spy() override { --alive; }
    void CopyFrom(const CMFCToolBarButton& source) override {
        events += "copy ";
        CMFCToolBarButton::CopyFrom(source);
    }
    void OnAddToCustomizePage() override { events += "added "; }
    BOOL IsEditable() const override { return editable; }
    BOOL editable = TRUE;
    static int alive;
};
int Spy::alive;

class Page : public CPropertyPage {
    DECLARE_DYNCREATE(Page)
public:
    Page() : CPropertyPage(140) { ++alive; }
    ~Page() override { --alive; }
    static int alive;
};
int Page::alive;

class Fixed : public CMFCToolBarButton {
    DECLARE_DYNAMIC(Fixed)
public:
    Fixed() : CMFCToolBarButton(12, 1, L"Fixed") {}
};
}
using namespace customize_dialog;
namespace customize_dialog {
IMPLEMENT_SERIAL(Spy, CMFCToolBarButton, 1)
IMPLEMENT_DYNCREATE(Page, CPropertyPage)
IMPLEMENT_DYNAMIC(Fixed, CMFCToolBarButton)

struct Frame : CFrameWndEx {
    std::vector<WPARAM> modes;
    WPARAM helpPage = 99;
    LPARAM helpSheet = 0;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_CUSTOMIZETOOLBAR) modes.push_back(wp);
        if (message == AFX_WM_CUSTOMIZEHELP) {
            helpPage = wp;
            helpSheet = lp;
        }
        return CFrameWndEx::WindowProc(message, wp, lp);
    }
    void PostNcDestroy() override {}
};

struct Bar : CMFCToolBar {
    BOOL customize = FALSE;
    void OnCustomizeMode(BOOL on) override {
        customize = on;
        CMFCToolBar::OnCustomizeMode(on);
    }
};

struct Sheet : CMFCToolBarsCustomizeDialog {
    using CMFCToolBarsCustomizeDialog::CMFCToolBarsCustomizeDialog;
    using CMFCToolBarsCustomizeDialog::AddUserTools;
    using CMFCToolBarsCustomizeDialog::m_bAutoSetFromMenus;
    using CMFCToolBarsCustomizeDialog::m_btnHelp;
    using CMFCToolBarsCustomizeDialog::m_nPaneMenuEntryID;
    using CMFCToolBarsCustomizeDialog::OnHelpInfo;
    ~Sheet() override { events += "deleted "; }
    BOOL CheckToolsValidity(const CObList&) override {
        ++validated;
        return TRUE;
    }
    BOOL OnInitDialog() override {
        CHECK(!CMFCToolBar::IsCustomizeMode());
        return CMFCToolBarsCustomizeDialog::OnInitDialog();
    }
    // The buttons of a category as "id:text:custom text,...", or "-" without the category.
    CString Commands(LPCWSTR category) const {
        CObList* buttons = nullptr;
        if (!m_ButtonsByCategory.Lookup(category, buttons)) return L"-";
        CString result;
        for (POSITION position = buttons->GetHeadPosition(); position;) {
            const auto* button = static_cast<const CMFCToolBarButton*>(buttons->GetNext(position));
            CString item;
            item.Format(button->m_strTextCustom.IsEmpty() ? L"%d:%s," : L"%d:%s:%s,", static_cast<int>(button->m_nID),
                        button->m_strText.GetString(), button->m_strTextCustom.GetString());
            result += item;
        }
        return result;
    }
    CString Categories() const {
        CString result;
        for (POSITION position = m_strCategoriesList.GetHeadPosition(); position;) result += m_strCategoriesList.GetNext(position) + L",";
        return result;
    }
    CString All() const { return Commands(m_strAllCommands); }
    LPCWSTR AllName() const { return m_strAllCommands; }
    int validated = 0;
};

template<class Function>
bool Throws(Function function) {
    try {
        function();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return true;
    }
    return false;
}

struct Resources {
    wchar_t path[MAX_PATH]{};
    HINSTANCE previous = AfxGetResourceHandle(), module = nullptr;
    static void Text(std::vector<WORD>& data, LPCWSTR text) {
        do data.push_back(*text); while (*text++);
    }
    static void Item(std::vector<WORD>& data, WORD flags, WORD id, LPCWSTR text) {
        data.push_back(flags);
        if (!(flags & MF_POPUP)) data.push_back(id);
        Text(data, text);
    }
    void Put(HANDLE update, LPCWSTR type, UINT id, std::vector<WORD>& data) {
        CHECK(::UpdateResourceW(update, type, MAKEINTRESOURCEW(id), 0, data.data(), static_cast<DWORD>(data.size() * sizeof(WORD))));
    }
    Resources() {
        wchar_t file[MAX_PATH], dir[MAX_PATH];
        CHECK(::GetTempPathW(MAX_PATH, dir) && ::GetTempFileNameW(dir, L"cst", 0, path));
        CHECK(::GetModuleFileNameW(nullptr, file, MAX_PATH) && ::CopyFileW(file, path, FALSE));
        HANDLE update = ::BeginUpdateResourceW(path, TRUE);
        CHECK(update);
        std::vector<WORD> menu{0, 0};
        Item(menu, MF_POPUP, 0, L"&File");
        Item(menu, 0, 301, L"&Open...\tCtrl+O");
        Item(menu, MF_SEPARATOR, 0, L"");
        Item(menu, MF_END, 302, L"&Close");
        Item(menu, MF_POPUP, 0, L"&View");
        Item(menu, 0, 303, L"&One");
        Item(menu, MF_POPUP | MF_END, 0, L"&Bars && more");
        Item(menu, MF_END, 304, L"&save as type");
        Item(menu, MF_END, 305, L"&Top");
        Put(update, RT_MENU, 100, menu);
        std::vector<WORD> bar{1, 16, 15, 4, 301, 0, 302, 305};
        Put(update, MAKEINTRESOURCEW(241), 120, bar);
        std::vector<WORD> strings;
        for (int id = 288; id < 304; ++id) {
            const CString text = id == 301 ? L"Opens a file\nOpen" : id == 302 ? L"No tip" : id == 299 ? L"Named" : L"";
            strings.push_back(static_cast<WORD>(text.GetLength()));
            for (int i = 0; i < text.GetLength(); ++i) strings.push_back(text[i]);
        }
        Put(update, RT_STRING, 19, strings);
        const DWORD style = WS_CHILD | WS_DISABLED | WS_CAPTION;
        std::vector<WORD> dialog{LOWORD(style), HIWORD(style), 0, 0, 0, 0, 0, 220, 130, 0, 0};
        Text(dialog, L"Extra");
        Put(update, RT_DIALOG, 140, dialog);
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

void CheckButtons(Frame& frame) {
    {
        Sheet sheet(&frame);
        const CString first = sheet.Categories();
        CHECK(sheet.All() == L"0:" + first);
        events.clear();
        sheet.AddButton(L"A", Spy(1, L"  &One\tCtrl+1"));
        // The list of all commands gets a button of its own.
        CHECK(events == "copy copy added added " && Spy::alive == 2);
        sheet.AddButton(L"A", Spy(1, L"Again"));
        sheet.AddButton(L"A", Spy(2, L"Two"), 0);
        sheet.AddButton(L"A", Spy(3, L"Three"), 1);
        sheet.AddButton(L"A", Spy(4, L"Four"), 50);
        sheet.AddButton(L"A", Spy(5, L"Five"), -5);
        CHECK(sheet.Commands(L"A") == L"2:Two,3:Three,1:One,4:Four,5:Five,");
        events.clear();
        sheet.AddButton(L"a", Spy(1, L"Other case"));
        CHECK(events == "copy added " && sheet.Commands(L"a") == L"1:Other case,");
        CHECK(sheet.Categories() == first + L"A,a,");
        CHECK(!wcscmp(sheet.GetCommandName(1), L"One") && !sheet.GetCommandName(77));

        // Buttons with the ID of a submenu differ by their text.
        sheet.AddButton(L"S", Spy(UINT(-1), L"x"));
        sheet.AddButton(L"S", Spy(UINT(-1), L"y"));
        sheet.AddButton(L"S", Spy(UINT(-1), L"x"));
        CHECK(sheet.Commands(L"S") == L"-1:x,-1:y,");

        // Without a text the tip of the command is the name.
        sheet.AddButton(L"T", Spy(301, L""));
        sheet.AddButton(L"T", Spy(302, L""));
        sheet.AddButton(L"T", Spy(303, L"&"));
        CHECK(sheet.Commands(L"T") == L"301:Open,");
        Spy locked(6, L"Locked");
        locked.editable = FALSE;
        sheet.AddButton(L"N", locked);
        CList<UINT, UINT> forbidden;
        forbidden.AddTail(7);
        CMFCToolBar::SetNonPermittedCommands(forbidden);
        sheet.AddButton(L"N", Spy(7, L"Forbidden"));
        forbidden.RemoveAll();
        CMFCToolBar::SetNonPermittedCommands(forbidden);
        CHECK(sheet.m_nPaneMenuEntryID == 801);
        sheet.AddButton(L"N", Spy(801, L"Panes"));
        CHECK(sheet.Commands(L"N") == L"-");
        CHECK(Throws([&] { sheet.AddButton(static_cast<LPCWSTR>(nullptr), Spy(8, L"x")); }));
        CHECK(Throws([&] { sheet.AddButton(777, Spy(8, L"x")); }));
        CHECK(Throws([&] { sheet.AddButton(L"N", Fixed()); }));
        sheet.AddButton(299, Spy(8, L"By ID"));
        CHECK(sheet.Commands(L"Named") == L"8:By ID,");

        CHECK(sheet.RemoveButton(L"A", 3) == 1 && sheet.RemoveButton(L"A", 3) == -1);
        CHECK(sheet.RemoveButton(L"none", 3) == -1 && sheet.RemoveButton(299, 8) == 0);
        CHECK(sheet.Commands(L"Named").IsEmpty() && sheet.GetCommandName(3));

        sheet.ReplaceButton(1, Spy(9, L"&Nine\tN"));
        sheet.ReplaceButton(4, Spy(4, L""));
        CHECK(sheet.Commands(L"A") == L"2:Two,9:&Nine\tN,4:Four,5:Five," && sheet.Commands(L"a") == L"9:&Nine\tN,");
        CHECK(!sheet.GetCommandName(1) && sheet.GetCommandName(9));

        CHECK(sheet.RenameCategory(L"A", L"B") && !sheet.RenameCategory(L"A", L"C") && !sheet.RenameCategory(L"B", L"a"));
        CHECK(!sheet.RenameCategory(L"B", L"B") && !sheet.RenameCategory(sheet.AllName(), L"C"));
        CHECK(sheet.Categories() == first + L"B,a,S,T,N,Named," && sheet.Commands(L"A") == L"-");
        CHECK(sheet.SetUserCategory(L"B") && !sheet.SetUserCategory(L"A") && sheet.SetUserCategory(sheet.AllName()));

        // Lists of categories refer to the buttons. Submenus alone do not count as commands.
        CListBox list;
        CHECK(list.Create(WS_CHILD | LBS_HASSTRINGS, CRect(0, 0, 100, 100), &frame, 1));
        list.AddString(L"Before");
        sheet.FillCategoriesListBox(list, FALSE);
        CString names, name;
        for (int i = 0; i < list.GetCount(); ++i) {
            list.GetText(i, name);
            names += name + L",";
        }
        CHECK(names == CString(L"Before,B,a,T,") + sheet.AllName() + L",");
        const auto& buttons = *static_cast<CObList*>(list.GetItemDataPtr(1));
        CHECK(buttons.GetCount() == 4 && sheet.GetCountInCategory(L"Two", buttons) == 1);
        CHECK(!sheet.GetCountInCategory(L"TWO", buttons));
        sheet.FillAllCommandsList(list);
        list.GetText(1, name);
        CHECK(name == L"&Nine\tN" && list.GetItemData(1) == 9);
        list.DestroyWindow();
        CComboBox combo;
        CHECK(combo.Create(WS_CHILD | CBS_DROPDOWNLIST, CRect(0, 0, 100, 100), &frame, 2));
        sheet.FillCategoriesComboBox(combo);
        CHECK(combo.GetCount() == 8 && combo.GetItemDataPtr(1) == &buttons);
        combo.DestroyWindow();
    }
    CHECK(!Spy::alive);
    Sheet ampersands(&frame, FALSE, AFX_CUSTOMIZE_MENUAMPERS);
    ampersands.AddButton(L"A", Spy(1, L"&One\tCtrl+1"));
    CHECK(ampersands.Commands(L"A") == L"1:&One," && ampersands.GetFlags() == AFX_CUSTOMIZE_MENUAMPERS);
}

void CheckMenus(Frame& frame) {
    CMenu menu;
    CHECK(menu.LoadMenu(100));
    {
        // The commands of submenus have no category of their own.
        Sheet sheet(&frame);
        const CString all = sheet.All(), first = sheet.Categories();
        CHECK(Throws([&] { sheet.AddMenuCommands(nullptr, FALSE); }));
        sheet.AddMenuCommands(&menu, TRUE, L"Menu", L"My path");
        CHECK(sheet.Categories() == first + L"Menu," && sheet.Commands(L"Menu") == L"305:Top:MyPathTop,");
        CHECK(sheet.All() == all + L"301:Open...,302:Close,303:One,304:save as type,305:Top:MyPathTop,");
        CHECK(!sheet.AddMenu(101));
    }
    {
        Sheet sheet(&frame);
        const CString first = sheet.Categories();
        sheet.m_bAutoSetFromMenus = TRUE;
        CHECK(sheet.AddMenu(100));
        CHECK(sheet.Categories() == first + L"File,View,");
        CHECK(sheet.Commands(L"File") == L"301:Open...:FileOpen...,302:Close:FileClose,");
        CHECK(sheet.Commands(L"View") == L"303:One:ViewOne,304:save as type:ViewBarsMoresaveAsType,");
    }
    {
        Sheet sheet(&frame);
        sheet.m_bAutoSetFromMenus = TRUE;
        sheet.AddMenuCommands(&menu, TRUE);
        CHECK(sheet.Commands(L"View") == L"-1:View,303:One:ViewOne,-1:Bars  more,304:save as type:ViewBarsMoresaveAsType,");
        sheet.AddMenuCommands(&menu, FALSE, L"Everything");
        CHECK(sheet.Commands(L"Everything").Left(20) == L"301:Open...:FileOpen");
    }
    {
        Sheet sheet(&frame);
        CHECK(sheet.AddToolBar(L"Bar", 120) && !sheet.AddToolBar(L"None", 121) && sheet.AddToolBar(299, 120));
        CHECK(sheet.Commands(L"Bar") == L"301:Open," && sheet.Commands(L"Named") == L"301:Open,");
        CHECK(sheet.Commands(L"None") == L"-");
    }
}

void CheckTools(App& app, Frame& frame) {
    CHECK(app.EnableUserTools(1000, 1001, 1004, RUNTIME_CLASS(CUserTool), 0, 0));
    auto* tools = app.GetUserToolsManager();
    tools->CreateNewTool()->m_strLabel = L"&Tool\tx";
    tools->CreateNewTool()->m_strLabel = L"";
    Sheet sheet(&frame);
    const CString all = sheet.All();
    CMenu menu;
    CHECK(menu.CreatePopupMenu());
    menu.AppendMenu(MF_STRING, 5, L"Before");
    menu.AppendMenu(MF_STRING, 1000, L"Tools");
    menu.AppendMenu(MF_STRING, 1003, L"Unused");
    menu.AppendMenu(MF_STRING, 6, L"After");
    sheet.AddMenuCommands(&menu, FALSE);
    CHECK(sheet.All() == all + L"5:Before,6:After,");
    sheet.AddMenuCommands(&menu, FALSE, L"A");
    CHECK(sheet.Commands(L"A") == L"5:Before,1001:Tool,6:After,");
    sheet.AddButton(L"B", Spy(1001, L"Not the label"));
    sheet.AddUserTools(L"B");
    CHECK(sheet.Commands(L"B") == L"1001:Tool,");
    CHECK(Throws([&] { sheet.AddUserTools(nullptr); }));
}

void CheckPages(Frame& frame) {
    CList<CRuntimeClass*, CRuntimeClass*> types;
    types.AddTail(RUNTIME_CLASS(Page));
    types.AddTail(RUNTIME_CLASS(Page));
    {
        Sheet sheet(&frame, FALSE, 0, &types);
        const int count = sheet.GetPageCount();
        CHECK(Page::alive == 2 && sheet.GetPage(count - 3)->IsKindOf(RUNTIME_CLASS(Page)));
        CHECK(sheet.GetPage(0)->IsKindOf(RUNTIME_CLASS(CMFCToolBarsCommandsPropertyPage)));
        CHECK(sheet.GetPage(1)->IsKindOf(RUNTIME_CLASS(CMFCToolBarsListPropertyPage)));
        CHECK(sheet.GetPage(count - 1)->IsKindOf(RUNTIME_CLASS(CMFCToolBarsOptionsPropertyPage)));
        Sheet noTools(&frame, FALSE, AFX_CUSTOMIZE_NOTOOLS, &types);
        CHECK(noTools.GetPageCount() == count - 1);
    }
    CHECK(!Page::alive);
    CHECK(Throws([&] { Sheet sheet(nullptr); }));
    types.AddTail(RUNTIME_CLASS(CPropertyPage));
    CHECK(Throws([&] { Sheet sheet(&frame, FALSE, 0, &types); }));
    Page::alive = 0; // The pages of the failed constructor may be lost.
}

Sheet* Open(CFrameWnd& frame, UINT flags) {
    CList<CRuntimeClass*, CRuntimeClass*> types;
    types.AddTail(RUNTIME_CLASS(Page));
    types.AddTail(RUNTIME_CLASS(Page));
    auto* sheet = new Sheet(&frame, FALSE, flags, &types);
    // Only the pages of this file: the others need the resources of the library.
    for (int i = sheet->GetPageCount(); i--;)
        if (!sheet->GetPage(i)->IsKindOf(RUNTIME_CLASS(Page))) sheet->RemovePage(i);
    CHECK(sheet->GetPageCount() == 2);
    CHECK(static_cast<CMFCToolBarsCustomizeDialog*>(sheet)->Create());
    return sheet;
}

BOOL Enabled(const CWnd& window) { return !(window.GetStyle() & WS_DISABLED); }

void CheckWindow(Frame& frame) {
    Bar bar, inPane;
    CHECK(bar.Create(&frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 200));
    CWnd view, inView;
    CHECK(view.CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 90, 90), &frame, AFX_IDW_PANE_FIRST));
    CHECK(inView.CreateEx(0, L"BUTTON", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 20, 20), &view, 5));
    HWND plain = ::CreateWindowW(L"EDIT", L"", WS_CHILD | WS_DISABLED, 0, 0, 10, 10, frame.m_hWnd, nullptr, nullptr, nullptr);
    CDockablePane pane;
    CHECK(pane.Create(L"Pane", &frame, CRect(0, 0, 90, 90), TRUE, 210, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    CHECK(inPane.Create(&pane, WS_CHILD | WS_VISIBLE | CBRS_TOP, 201));

    for (const UINT flags : {0u, UINT(AFX_CUSTOMIZE_CONTEXT_HELP | AFX_CUSTOMIZE_NOHELP)}) {
        frame.modes.clear();
        Sheet* sheet = Open(frame, flags);
        const HWND window = sheet->m_hWnd;
        CHECK(frame.modes == std::vector<WPARAM>{TRUE} && CMFCToolBar::IsCustomizeMode());
        CHECK(bar.customize && inPane.customize && ::GetWindow(window, GW_OWNER) == frame.m_hWnd);
        CHECK(Enabled(bar) && !Enabled(view) && Enabled(inView) && !Enabled(pane) && Enabled(inPane));
        CHECK(::GetWindowLongW(plain, GWL_STYLE) & WS_DISABLED);
        CHECK(!(sheet->GetExStyle() & WS_EX_CONTEXTHELP) == !(flags & AFX_CUSTOMIZE_CONTEXT_HELP));

        CWnd* close = sheet->GetDlgItem(IDCANCEL);
        CRect client, button;
        sheet->GetClientRect(&client);
        close->GetWindowRect(&button);
        sheet->ScreenToClient(&button);
        CHECK(Enabled(*close) && (close->GetStyle() & (WS_VISIBLE | BS_TYPEMASK)) == (WS_VISIBLE | BS_DEFPUSHBUTTON));
        CHECK(button.right == client.right - 8 && button.bottom < client.bottom);
        CHECK(!(sheet->GetDlgItem(IDOK)->GetStyle() & WS_VISIBLE));
        const bool help = !(flags & AFX_CUSTOMIZE_NOHELP);
        CHECK((sheet->m_btnHelp.m_hWnd != nullptr) == help);
        if (help) {
            CHECK(sheet->GetDlgItem(IDHELP) == &sheet->m_btnHelp && Enabled(sheet->m_btnHelp));
            CHECK((sheet->m_btnHelp.GetStyle() & WS_VISIBLE) && !sheet->m_btnHelp.GetWindowTextLength());
            sheet->m_btnHelp.GetWindowRect(&button);
            sheet->ScreenToClient(&button);
            CHECK(button.left == 8);
        }

        CHECK(sheet->SetActivePage(1));
        frame.helpPage = 99;
        CHECK(sheet->SendMessage(WM_COMMAND, IDHELP) == TRUE);
        CHECK(frame.helpPage == WPARAM(sheet->GetActiveIndex()) && frame.helpSheet == reinterpret_cast<LPARAM>(sheet));
        frame.helpSheet = 0;
        CHECK(sheet->OnHelpInfo(nullptr) && frame.helpSheet == reinterpret_cast<LPARAM>(sheet));

        events.clear();
        CHECK(sheet->validated == 0 && ::IsWindow(window));
        CHECK(sheet->SendMessage(WM_COMMAND, IDCANCEL) == TRUE);
        CHECK(events == "deleted " && !::IsWindow(window) && !Page::alive);
        CHECK(frame.modes == (std::vector<WPARAM>{TRUE, FALSE}) && !CMFCToolBar::IsCustomizeMode());
        CHECK(!bar.customize && Enabled(view) && Enabled(pane));
        // The previous state of a window is not remembered.
        CHECK(!(::GetWindowLongW(plain, GWL_STYLE) & WS_DISABLED));
    }

    // Destroying the frame closes the sheet, too.
    auto* other = new CFrameWnd;
    CHECK(other->Create(nullptr, L"Other", WS_OVERLAPPEDWINDOW));
    CWnd child;
    CHECK(child.CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 90, 90), other, 5));
    const HWND window = Open(*other, 0)->m_hWnd;
    CHECK(!Enabled(child) && Enabled(view));
    events.clear();
    other->DestroyWindow();
    CHECK(events == "deleted " && !::IsWindow(window) && !CMFCToolBar::IsCustomizeMode());
}
}

int main() {
    App app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFCCustomizeDialog");
    {
        const Resources resources;
        Frame frame;
        CHECK(frame.Create(nullptr, L"Customize", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 500, 400)));
        app.m_pMainWnd = &frame;
        frame.EnablePaneMenu(TRUE, 800, L"Customize", 801);
        CheckButtons(frame);
        CheckMenus(frame);
        CheckTools(app, frame);
        CheckPages(frame);
        CheckWindow(frame);
        frame.DestroyWindow();
    }
    std::puts("Customization sheet tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
