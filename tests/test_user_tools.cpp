// SDK inline accessors exercise the actual command, list and manager layouts.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarstoolspropertypage.h>

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

class ToolProbe : public CUserTool {
    DECLARE_DYNCREATE(ToolProbe)
public:
    BOOL Invoke() override { ++invocations; return TRUE; }
    HICON SetToolIcon() override { ++icons; return nullptr; }
    void DeleteIcon() override { ++deletions; }
    int invocations = 0;
    int icons = 0;
    int deletions = 0;
};
IMPLEMENT_DYNCREATE(ToolProbe, CUserTool)

namespace {
class PageProbe : public CMFCToolBarsToolsPropertyPage {
public:
    using CMFCToolBarsToolsPropertyPage::CreateNewTool;
    using CMFCToolBarsToolsPropertyPage::GetThisMessageMap;
    using CMFCToolBarsToolsPropertyPage::OnUpdateTool;
    using CMFCToolBarsToolsPropertyPage::m_pParentSheet;
};

class SheetProbe : public CMFCToolBarsCustomizeDialog {
public:
    using CMFCToolBarsCustomizeDialog::CMFCToolBarsCustomizeDialog;
    void OnBeforeChangeTool(CUserTool*) override { ++before; }
    void OnAfterChangeTool(CUserTool* selected) override { ++after; active = selected; }
    int before = 0;
    int after = 0;
    CUserTool* active = nullptr;
};

void checkToolsPage(PageProbe& page, CUserTool* tool) {
    static_assert(sizeof(PageProbe) == 0x1f20);
    CHECK(page.m_wndToolsList.m_pParent == &page);
    const auto* entries = page.GetThisMessageMap()->lpEntries;
    const UINT ids[] = {0x421b, 0x425d, 0x4265, 0x421c, 0x421a, 0x421d};
    for (int i = 0; i != 6; ++i) {
        CHECK(entries[i].nMessage == WM_COMMAND && entries[i].nID == ids[i]);
        CHECK(entries[i].nCode == (i < 3 ? BN_CLICKED : EN_UPDATE));
    }
    CHECK(!entries[6].nMessage);
    CFrameWnd frame;
    SheetProbe sheet(&frame);
    CMenu menu;
    CHECK(menu.CreatePopupMenu());
    CHECK(menu.AppendMenu(MF_STRING, 4000, L"Tools"));
    tool->m_strLabel = L"Run &tool";
    sheet.AddMenuCommands(&menu, FALSE, L"Sample");
    const auto* label = sheet.GetCommandName(tool->GetCommandId());
    CHECK(label && wcscmp(label, L"Run tool") == 0);
    CHECK(!sheet.GetCommandName(4000));
    page.m_pParentSheet = &sheet;
    HWND parent = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 320, 240, nullptr, nullptr, nullptr, nullptr);
    CHECK(parent && page.Attach(parent));
    for (const int id : {0x4219, 0x421a, 0x421b, 0x421c, 0x421d, 0x425d, 0x4265}) {
        const auto* type = id == 0x4219 ? L"STATIC" : id == 0x421a || id == 0x421c || id == 0x421d ? L"EDIT" : L"BUTTON";
        CHECK(::CreateWindowW(type, L"", WS_CHILD | WS_VISIBLE, 0, 0, 200, 80, parent,
            reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), nullptr, nullptr));
    }
    CHECK(page.UpdateData(FALSE));
    CHECK(page.m_wndCommandEdit.GetSafeHwnd() == ::GetDlgItem(parent, 0x421a));
    CHECK(page.m_wndToolsList.AddItem(L"Tool", reinterpret_cast<DWORD_PTR>(tool)) == 0);
    CHECK(page.m_wndToolsList.SelectItem(0));
    page.m_wndToolsList.OnSelectionChanged();
    CHECK(sheet.before > 0 && sheet.before == sheet.after && sheet.active == tool);
    CHECK(::SetDlgItemTextW(parent, 0x421a, L"edit-command"));
    CHECK(::SetDlgItemTextW(parent, 0x421c, L"edit-arguments"));
    CHECK(::SetDlgItemTextW(parent, 0x421d, L"edit-directory"));
    page.OnUpdateTool();
    CHECK(tool->GetCommand() == L"edit-command" && tool->m_strArguments == L"edit-arguments");
    CHECK(tool->m_strInitialDirectory == L"edit-directory");
    CHECK(page.Detach() == parent);
    CHECK(::DestroyWindow(parent));
    page.m_pParentSheet = nullptr;
}

void checkSubclass() {
    CUserToolsManager manager(1000, 1001, 1001, RUNTIME_CLASS(ToolProbe));
    auto* tool = static_cast<ToolProbe*>(manager.CreateNewTool());
    CHECK(tool && tool->GetCommandId() == 1001 && !manager.CreateNewTool());
    tool->SetCommand(L"probe");
    tool->SetCommand(L"probe");
    tool->SetCommand(nullptr);
    CHECK(tool->icons == 1 && tool->deletions == 1 && tool->GetCommand() == L"probe");
    CHECK(manager.InvokeTool(1001) && tool->invocations == 1);
    CHECK(!manager.InvokeTool(1002) && tool->invocations == 1);
}

void checkArchive(CUserTool* source) {
    CObList original;
    original.AddTail(source);
    original.AddTail(static_cast<CObject*>(nullptr));
    original.AddTail(source);
    CMemFile file;
    {
        CArchive save(&file, CArchive::store);
        original.Serialize(save);
        save.Close();
    }
    file.SeekToBegin();
    CObList loaded;
    {
        CArchive restore(&file, CArchive::load);
        loaded.Serialize(restore);
        restore.Close();
    }
    CHECK(loaded.GetCount() == 3 && loaded.GetHead() == loaded.GetTail());
    CHECK(loaded.GetHead() != source && !loaded.GetAt(loaded.FindIndex(1)));
    auto* tool = static_cast<CUserTool*>(loaded.GetHead());
    CHECK(tool && tool->IsKindOf(RUNTIME_CLASS(CUserTool)));
    CHECK(tool->GetCommandId() == source->GetCommandId() && tool->GetCommand() == source->GetCommand());
    CHECK(tool->m_strLabel == source->m_strLabel && tool->m_strArguments == source->m_strArguments);
    CHECK(tool->m_strInitialDirectory == source->m_strInitialDirectory);
    delete tool;
}

void checkTools(CWinAppEx& app) {
    CHECK(app.GetUserToolsManager() == nullptr);
    CHECK(app.EnableUserTools(4000, 4001, 4003, RUNTIME_CLASS(CUserTool), 41, 42));
    CHECK(!app.EnableUserTools(5000, 5001, 5003));
    auto* tools = app.GetUserToolsManager();
    CHECK(tools && tools->GetToolsEntryCmd() == 4000 && tools->GetMaxTools() == 3);
    CHECK(tools->GetArgumentsMenuID() == 41 && tools->GetInitialDirMenuID() == 42);
    CHECK(tools->GetDefExt() == L"exe" && !tools->GetFilter().IsEmpty());
    PageProbe page;
    auto* first = page.CreateNewTool();
    auto* second = tools->CreateNewTool();
    auto* third = tools->CreateNewTool();
    CHECK(first && second && third && !tools->CreateNewTool());
    CHECK(first->GetCommandId() == 4001 && second->GetCommandId() == 4002 && third->GetCommandId() == 4003);
    CHECK(!tools->FindTool(4000) && tools->FindTool(4003) == third && !tools->InvokeTool(4001));
    checkToolsPage(page, first);
    const auto& list = tools->GetUserTools();
    CHECK(list.GetCount() == 3 && list.GetHead() == first && list.GetTail() == third);
    CHECK(!tools->MoveToolUp(first) && !tools->MoveToolDown(third));
    CHECK(tools->MoveToolDown(first) && list.GetHead() == second);
    CHECK(tools->MoveToolUp(third) && list.GetTail() == first);
    CHECK(tools->RemoveTool(second) && tools->FindTool(4002) == nullptr);
    auto* replacement = tools->CreateNewTool();
    CHECK(replacement && replacement->GetCommandId() == 4002 && list.GetTail() == replacement);
    first->m_strLabel = L"Test tool";
    first->m_strArguments = L"--sample";
    first->m_strInitialDirectory = L"C:\\";
    first->SetCommand(L"test-command");
    checkArchive(first);

    wchar_t path[128];
    swprintf_s(path, L"SOFTWARE\\OpenMFC-UserTools-%lu-%llu", ::GetCurrentProcessId(), ::GetTickCount64());
    CHECK(tools->SaveState(path));
    CHECK(tools->RemoveTool(first) && list.GetCount() == 2);
    CHECK(tools->LoadState(path));
    CHECK(::RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
    auto* restored = tools->FindTool(4001);
    CHECK(list.GetCount() == 3 && restored && restored->m_strLabel == L"Test tool");
    CHECK(restored->GetCommand() == L"test-command" && restored->m_strArguments == L"--sample");
    CHECK(restored->m_strInitialDirectory == L"C:\\" && list.GetAt(list.FindIndex(1)) == restored);
}
}

int main() {
    static_assert(sizeof(CUserTool) == 0x38 && sizeof(CUserToolsManager) == 0x70);
    CHECK(AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    CWinAppEx app;
    checkSubclass();
    checkTools(app);
    std::puts("User tools tests passed");
}
