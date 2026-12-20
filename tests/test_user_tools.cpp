// SDK inline accessors exercise the actual command, list and manager layouts.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>

#include <cstdio>
#include <cstdlib>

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
    auto* first = tools->CreateNewTool();
    auto* second = tools->CreateNewTool();
    auto* third = tools->CreateNewTool();
    CHECK(first && second && third && !tools->CreateNewTool());
    CHECK(first->GetCommandId() == 4001 && second->GetCommandId() == 4002 && third->GetCommandId() == 4003);
    CHECK(!tools->FindTool(4000) && tools->FindTool(4003) == third && !tools->InvokeTool(4001));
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
