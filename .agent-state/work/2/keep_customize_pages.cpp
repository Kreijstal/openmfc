// The customization sheet of a program that has no dialogs of its own: every page
// comes up, and the Mouse and Menu pages do their work. The mouse manager keeps its commands.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxmousepropertypage.h>
#include <afxtoolbarsmenupropertypage.h>
#include <cstdio>
#include <vector>

#define CHECK(condition) do { ++checks; if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

namespace customize_pages {
int checks, failures;
constexpr LPCWSTR registryKey = L"OpenMFC customize pages test";

struct Application : CWinAppEx {
    using CWinAppEx::SetRegistryKey;
};

// The menus and texts that a program has: 100 and 101, a menu "First 100" or "First 101" with one command.
struct Resources {
    wchar_t path[MAX_PATH]{};
    HINSTANCE previous = AfxGetResourceHandle(), module = nullptr;
    static void Text(std::vector<WORD>& data, LPCWSTR text) {
        do data.push_back(*text); while (*text++);
    }
    Resources() {
        wchar_t file[MAX_PATH], folder[MAX_PATH];
        ::GetTempPath(MAX_PATH, folder);
        CHECK(::GetTempFileName(folder, L"cpg", 0, path) && ::GetModuleFileName(nullptr, file, MAX_PATH) && ::CopyFile(file, path, FALSE));
        const HANDLE update = ::BeginUpdateResource(path, TRUE);
        std::vector<WORD> strings;
        for (WORD id = 96; id < 112; ++id) {
            CString text;
            if (id == 100 || id == 101) {
                text.Format(L"First %d", id);
                std::vector<WORD> menu{0, 0, MF_POPUP | MF_END};
                Text(menu, text);
                menu.push_back(MF_END);
                menu.push_back(static_cast<WORD>(id + 800));
                Text(menu, L"Command");
                CHECK(::UpdateResource(update, RT_MENU, MAKEINTRESOURCE(id), 0, menu.data(), static_cast<DWORD>(menu.size() * sizeof(WORD))));
                text.Format(L"Title\nDocument\nType %d\nFilter\n.x\nId\nDescription %d", id, id);
            }
            strings.push_back(static_cast<WORD>(text.GetLength()));
            for (int i = 0; i < text.GetLength(); ++i) strings.push_back(text[i]);
        }
        CHECK(::UpdateResource(update, RT_STRING, MAKEINTRESOURCE(7), 0, strings.data(), static_cast<DWORD>(strings.size() * sizeof(WORD))));
        CHECK(::EndUpdateResource(update, FALSE));
        module = ::LoadLibraryEx(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        CHECK(module != nullptr);
        AfxSetResourceHandle(module);
    }
    ~Resources() {
        AfxSetResourceHandle(previous);
        ::FreeLibrary(module);
        ::DeleteFile(path);
    }
};

class Document : public CDocument {
    DECLARE_DYNCREATE(Document)
};
IMPLEMENT_DYNCREATE(Document, CDocument)

struct Frame : CMDIFrameWndEx {
    CMFCMenuBar menuBar;
    CMFCToolBar toolBar;
    void GetMessageString(UINT id, CString& text) const override { text.Format(L"Prompt %u", id); }
};

struct MousePage : CMFCMousePropertyPage {
    using CMFCMousePropertyPage::m_wndListOfCommands;
    using CMFCMousePropertyPage::m_wndListOfViews;
    CString View(int index) { return m_wndListOfViews.GetItemText(index, 0); }
    void SelectView(int index) {
        m_wndListOfViews.SetItemState(index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    void ChooseCommand(int index) {
        m_wndListOfCommands.SetCurSel(index);
        SendMessage(WM_COMMAND, MAKEWPARAM(IDC_AFXBARRES_LIST_OF_COMMANDS, LBN_SELCHANGE), reinterpret_cast<LPARAM>(m_wndListOfCommands.m_hWnd));
    }
    CString Description() {
        CString text;
        GetDlgItemText(IDC_AFXBARRES_COMMAND_DESCRIPTION, text);
        return text;
    }
};

struct MenuPage : CMFCToolBarsMenuPropertyPage {
    using CMFCToolBarsMenuPropertyPage::m_hmenuSelected;
    using CMFCToolBarsMenuPropertyPage::m_pContextMenu;
    void Choose(CComboBox& list, int index) {
        list.SetCurSel(index);
        SendMessage(WM_COMMAND, MAKEWPARAM(list.GetDlgCtrlID(), CBN_SELCHANGE), reinterpret_cast<LPARAM>(list.m_hWnd));
    }
    CString Description() {
        CString text;
        GetDlgItemText(IDC_AFXBARRES_MENU_DESCRIPTION, text);
        return text;
    }
};

struct Sheet : CMFCToolBarsCustomizeDialog {
    explicit Sheet(CFrameWnd* frame)
        : CMFCToolBarsCustomizeDialog(frame, TRUE, AFX_CUSTOMIZE_MENU_SHADOWS | AFX_CUSTOMIZE_MENU_ANIMATIONS) {}
    MousePage& Mouse() { return static_cast<MousePage&>(*m_pMousePage); }
    MenuPage& Menu() { return static_cast<MenuPage&>(*m_pMenuPage); }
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

void CheckManager() {
    {
        CMouseManager manager;
        CHECK(Throws([] { CMouseManager second; }));
        CHECK(manager.AddView(5, L"Five", 50) && manager.AddView(5, L"Also five") && manager.AddView(-7, L"Minus"));
        CHECK(!manager.AddView(6, L"Five", 60) && Throws([&manager] { manager.AddView(8, static_cast<LPCTSTR>(nullptr)); }));
        CHECK(manager.GetViewIdByName(L"Five") == 5 && manager.GetViewIdByName(L"FIVE") == -1 && manager.GetViewIdByName(L"Minus") == -7);
        CHECK(manager.GetViewIconId(5) == 50 && !manager.GetViewIconId(-7) && !manager.GetViewIconId(99));
        manager.SetCommandForDblClk(5, 1234);
        manager.SetCommandForDblClk(88, 4321);
        manager.SetCommandForDblClk(-7, 1);
        manager.SetCommandForDblClk(-7, 0);
        CHECK(manager.GetViewDblClickCommand(5) == 1234 && !manager.GetViewDblClickCommand(-7));
        CStringList names;
        names.AddTail(L"old");
        manager.GetViewNames(names);
        CHECK(names.GetCount() == 3 && names.Find(L"Five") && names.Find(L"Also five") && names.Find(L"Minus"));
        CHECK(manager.SaveState());
    }
    CMouseManager manager;
    manager.AddView(5, L"Again");
    manager.SetCommandForDblClk(6, 77);
    CHECK(!manager.LoadState(L"Software\\OpenMFC customize pages test\\missing") && manager.GetViewDblClickCommand(6) == 77);
    CHECK(manager.LoadState() && manager.GetViewDblClickCommand(5) == 1234 && manager.GetViewDblClickCommand(88) == 4321);
    CHECK(!manager.GetViewDblClickCommand(6) && manager.GetViewIdByName(L"Five") == -1);
}

void CheckMousePage(Sheet& sheet, CMouseManager& manager) {
    auto& page = sheet.Mouse();
    CHECK(sheet.SetActivePage(&page) && page.m_wndListOfViews.GetItemCount() == 3);
    CHECK(page.View(0) == L"Beta" && page.View(1) == L"Gamma" && page.View(2) == L"alpha");
    CHECK(page.m_wndListOfViews.GetNextItem(-1, LVNI_SELECTED) == 0);
    auto& commands = page.m_wndListOfCommands;
    int known = -1;
    for (int i = 0; i < commands.GetCount(); ++i)
        if (commands.GetItemData(i) == 902) known = i;
    CHECK(known >= 0 && commands.GetCurSel() < 0 && !commands.IsWindowEnabled() && page.IsDlgButtonChecked(IDC_AFXBARRES_NO_DBLCLIICK));

    page.SelectView(1);                       // this view has the command already
    CHECK(commands.IsWindowEnabled() && commands.GetCurSel() == known && page.IsDlgButtonChecked(IDC_AFXBARRES_USE_DBLCLIICK) && page.Description() == L"Prompt 902");
    page.SelectView(2);
    CHECK(!commands.IsWindowEnabled() && commands.GetCurSel() < 0 && page.Description().IsEmpty());
    ::SendMessage(::GetDlgItem(page.m_hWnd, IDC_AFXBARRES_USE_DBLCLIICK), BM_CLICK, 0, 0);
    CHECK(commands.IsWindowEnabled() && !manager.GetViewDblClickCommand(3));
    page.ChooseCommand(known);
    CHECK(manager.GetViewDblClickCommand(3) == 902 && page.Description() == L"Prompt 902");
    ::SendMessage(::GetDlgItem(page.m_hWnd, IDC_AFXBARRES_NO_DBLCLIICK), BM_CLICK, 0, 0);
    CHECK(!manager.GetViewDblClickCommand(3) && !commands.IsWindowEnabled() && manager.GetViewDblClickCommand(2) == 902);
}

void CheckMenuPage(Sheet& sheet, Frame& frame, CMultiDocTemplate& type) {
    auto& page = sheet.Menu();
    CHECK(sheet.SetActivePage(&page));
    const auto First = [&frame] { return frame.menuBar.GetCount() ? frame.menuBar.GetButton(0)->m_strText : CString(); };
    auto& menus = page.m_wndMenuesList;
    CHECK(menus.GetCount() == 2 && menus.GetItemDataPtr(0) == &type && !menus.GetItemDataPtr(1) && menus.GetCurSel() == 1);
    CHECK(First() == L"First 100" && page.m_hmenuSelected == frame.menuBar.GetDefaultMenu() && page.m_wndIcon.GetIcon());
    CHECK(page.m_wndMenuAnimations.GetCount() == 5 && page.m_wndMenuAnimations.GetCurSel() == page.m_iMenuAnimationType);
    page.Choose(menus, 0);
    CHECK(First() == L"First 101" && page.m_strMenuName == L"Type 101" && page.Description() == L"Description 101" && page.m_hmenuSelected == type.m_hMenuShared);
    CHECK(page.SelectMenu(nullptr) && menus.GetCurSel() == 1 && First() == L"First 100");
    CHECK(!page.SelectMenu(reinterpret_cast<CDocTemplate*>(&page)));

    // The first entry stands for no menu.
    auto& shortcuts = page.m_wndContextMenus;
    CHECK(shortcuts.GetCount() == 3 && shortcuts.GetCurSel() == 0 && !page.m_wndResetMenuButton.IsWindowEnabled());
    CString text;
    shortcuts.GetLBText(1, text);
    CHECK(text == L"!Early" && !page.m_pContextMenu);
    page.Choose(shortcuts, 1);
    CMFCPopupMenu* const popup = page.m_pContextMenu;
    CHECK(popup && page.m_strContextMenuName == L"!Early" && page.m_wndResetMenuButton.IsWindowEnabled());
    page.Choose(shortcuts, 2);
    CHECK(page.m_pContextMenu && shortcuts.GetCurSel() == 2 && page.m_strContextMenuName == L"Late");
    CHECK(Throws([&page] { page.CloseContextMenu(nullptr); }) && page.m_pContextMenu);
    page.CloseContextMenu(page.m_pContextMenu);
    CHECK(!page.m_pContextMenu && shortcuts.GetCurSel() == 0 && !page.m_wndResetMenuButton.IsWindowEnabled());
}
}
using namespace customize_pages;

Application application;

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    application.SetRegistryKey(registryKey);
    CHECK(application.InitApplication() && AfxOleInit());
    ::InitCommonControls();
    CheckManager();
    {
        Resources resources;
        CHECK(application.InitContextMenuManager() && application.InitKeyboardManager() && application.InitTooltipManager() &&
              application.EnableUserTools(500, 501, 510));
        application.GetContextMenuManager()->AddMenu(L"Late", 101);
        application.GetContextMenuManager()->AddMenu(L"!Early", 100);
        CMouseManager& manager = *application.GetMouseManager();
        manager.AddView(2, L"Gamma");
        manager.AddView(3, L"alpha");
        manager.AddView(1, L"Beta");
        manager.SetCommandForDblClk(2, 902);

        auto* frame = new Frame;
        frame->m_hMenuDefault = ::LoadMenu(resources.module, MAKEINTRESOURCE(100));
        CHECK(frame->Create(nullptr, L"frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 700, 500)));
        application.m_pMainWnd = frame;
        ACCEL key{FVIRTKEY, VK_F5, 902};
        if (frame->m_hAccelTable) ::DestroyAcceleratorTable(frame->m_hAccelTable);
        frame->m_hAccelTable = ::CreateAcceleratorTable(&key, 1);
        CHECK(frame->menuBar.Create(frame) && frame->toolBar.Create(frame));
        frame->menuBar.CreateFromMenu(frame->m_hMenuDefault, TRUE, TRUE);
        auto* type = new CMultiDocTemplate(101, RUNTIME_CLASS(Document), RUNTIME_CLASS(CMDIChildWndEx), RUNTIME_CLASS(CView));
        application.AddDocTemplate(type);
        frame->ShowWindow(SW_SHOW);

        auto* sheet = new Sheet(frame);
        sheet->AddButton(L"Commands", CMFCToolBarButton(902, -1, L"Second"));
        sheet->AddButton(L"Commands", CMFCToolBarButton(903, -1, L"Third"));
        CHECK(sheet->Create() && sheet->GetPageCount() == 7);
        for (int i = 0; i < sheet->GetPageCount(); ++i) {
            CHECK(sheet->SetActivePage(i) && sheet->GetPage(i)->m_hWnd && ::GetWindow(sheet->GetPage(i)->m_hWnd, GW_CHILD));
            CRect page, tab;
            sheet->GetPage(i)->GetWindowRect(page);
            sheet->GetWindowRect(tab);
            CHECK((page & tab) == page);      // no page is larger than the sheet
        }
        CheckMousePage(*sheet, manager);
        CheckMenuPage(*sheet, *frame, *type);
        sheet->DestroyWindow();
        CHECK(!CMFCToolBar::IsCustomizeMode());
        frame->DestroyWindow();
        application.m_pMainWnd = nullptr;
    }
    ::RegDeleteTree(HKEY_CURRENT_USER, CString(L"Software\\") + registryKey);
    std::printf("customize pages: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
