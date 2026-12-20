// Verify workspace persistence through the real MFC SDK declarations.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxcommandmanager.h>
#include <afxcmdusagecount.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
class TestApp : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
    using CWinAppEx::LoadWindowPlacement;
    using CWinAppEx::StoreWindowPlacement;
    using CWinAppEx::ReloadWindowPlacement;
    using CWinAppEx::m_bSaveState;

    void PreSaveState() override { ++saves; }
    void SaveCustomState() override { CHECK(WriteInt(L"Sequence", saves)); }
    void PreLoadState() override { ++loads; }
    void LoadCustomState() override {
        sequence = GetInt(L"Sequence", -1);
        major = GetDataVersionMajor();
        minor = GetDataVersionMinor();
    }
    int saves = 0;
    int loads = 0;
    int sequence = -1;
    int major = 0;
    int minor = 0;
};

void checkProfile(TestApp& app) {
    CHECK(app.WriteProfileInt(L"Preferences", L"Size", -19));
    CHECK(app.WriteProfileString(L"Preferences", L"Label", L"hello"));
    CHECK(app.GetProfileInt(L"preferences", L"size", 0) == static_cast<UINT>(-19));
    CHECK(app.GetProfileString(L"Preferences", L"label", L"missing") == L"hello");
    BYTE bytes[] = {0, 0x7f, 0xff};
    CHECK(app.WriteProfileBinary(L"Preferences", L"Data", bytes, sizeof(bytes)));
    BYTE* copy = nullptr;
    UINT size = 0;
    CHECK(app.GetProfileBinary(L"Preferences", L"Data", &copy, &size));
    CHECK(size == sizeof(bytes) && std::memcmp(copy, bytes, size) == 0);
    delete[] copy;
    CHECK(app.WriteProfileString(L"Preferences", L"Label", nullptr));
    CHECK(app.GetProfileString(L"Preferences", L"Label", L"missing") == L"missing");
}

void checkEntries(TestApp& app) {
    CHECK(app.GetInt(L"Size", 83) == 83 && app.GetString(L"Label", L"missing") == L"missing");
    CHECK(app.WriteInt(L"Size", 11) && app.WriteString(L"Label", L"Workspace"));
    CHECK(app.WriteSectionInt(L"Pane", L"Size", 31));
    CHECK(app.WriteSectionString(L"Pane", L"Label", L"Pane"));
    CHECK(app.GetInt(L"size", 0) == 11 && app.GetSectionInt(L"pane", L"size", 0) == 31);
    CHECK(app.GetString(L"Label") == L"Workspace" && app.GetSectionString(L"Pane", L"Label") == L"Pane");
    CHECK(app.GetSectionInt(L"", L"Size", 0) == 11);
    BYTE bytes[] = {0x21, 0, 0, 0x9c};
    CHECK(app.WriteBinary(L"Bytes", bytes, sizeof(bytes)));
    CHECK(app.WriteSectionBinary(L"Pane", L"Bytes", bytes + 1, sizeof(bytes) - 1));
    BYTE* copy = nullptr;
    UINT count = 0;
    CHECK(app.GetBinary(L"Bytes", &copy, &count));
    CHECK(count == sizeof(bytes) && std::memcmp(copy, bytes, count) == 0);
    delete[] copy;
    CHECK(app.GetSectionBinary(L"Pane", L"Bytes", &copy, &count));
    CHECK(count == sizeof(bytes) - 1 && std::memcmp(copy, bytes + 1, count) == 0);
    delete[] copy;
    CStringList data;
    data.AddTail(L"one");
    data.AddTail(L"two");
    CHECK(app.WriteObject(L"List", data));
    data.RemoveHead();
    CHECK(app.WriteSectionObject(L"Pane", L"List", data));
    CStringList restored;
    CHECK(app.GetObject(L"List", restored) && restored.GetCount() == 2 && restored.GetHead() == L"one");
    restored.RemoveAll();
    CHECK(app.GetSectionObject(L"Pane", L"List", restored) && restored.GetCount() == 1 && restored.GetHead() == L"two");
    app.SetRegistryBase(L"OtherWorkspace");
    CHECK(app.GetInt(L"Size", 4) == 4 && app.GetSectionInt(L"Pane", L"Size", 7) == 7);
    app.SetRegistryBase(L"Workspace");
    CHECK(app.GetInt(L"Size") == 11);
    CHECK(app.GetProfileInt(L"Workspace\\Pane", L"Size", 0) == 31);
}

void checkPlacement(TestApp& app) {
    CRect normal(22, 38, 342, 278), loaded;
    int flags = -1, show = -1;
    CHECK(!app.LoadWindowPlacement(loaded, flags, show));
    CHECK(app.StoreWindowPlacement(normal, WPF_RESTORETOMAXIMIZED, SW_SHOWMINIMIZED));
    CHECK(app.LoadWindowPlacement(loaded, flags, show));
    CHECK(loaded == normal && flags == WPF_RESTORETOMAXIMIZED && show == SW_SHOWMINIMIZED);
    CHECK(app.GetSectionInt(L"WindowPlacement", L"Flags", 0) == WPF_RESTORETOMAXIMIZED);
    CHECK(app.GetSectionInt(L"WindowPlacement", L"ShowCmd", 0) == SW_SHOWMINIMIZED);
}

void checkCommands(TestApp& app) {
    static_assert(sizeof(CMFCCmdUsageCount) == 0x48 && sizeof(CCommandManager) == 0x120);
    CMFCCmdUsageCount usage;
    CHECK(CMFCCmdUsageCount::SetOptions(3, 35));
    CHECK(!CMFCCmdUsageCount::SetOptions(1, 100));
    usage.AddCmd(0);
    usage.AddCmd(0xe110);
    usage.AddCmd(0xe210);
    usage.AddCmd(0xff00);
    CHECK(!usage.HasEnoughInformation());
    usage.AddCmd(182);
    usage.AddCmd(183);
    usage.AddCmd(182);
    CHECK(usage.HasEnoughInformation() && usage.GetCount(182) == 2);
    CHECK(usage.IsFrequentlyUsedCmd(182) && !usage.IsFrequentlyUsedCmd(183));
    CHECK(app.WriteObject(L"Commands", usage));
    usage.Reset();
    CHECK(!usage.HasEnoughInformation() && !usage.GetCount(182));
    CHECK(app.GetObject(L"Commands", usage) && usage.HasEnoughInformation());
    CHECK(usage.GetCount(182) == 2 && usage.GetCount(183) == 1);

    auto* manager = GetCmdMgr();
    manager->SetCmdImage(752, 9, FALSE);
    manager->SetCmdImage(752, 11, TRUE);
    CHECK(manager->GetCmdImage(752) == 9 && manager->GetCmdImage(752, TRUE) < 0);
    manager->EnableMenuItemImage(752, FALSE);
    manager->EnableMenuItemImage(753, TRUE, 12);
    auto path = app.GetRegSectionPath();
    CHECK(manager->SaveState(path));
    manager->ClearAllCmdImages();
    CHECK(!manager->IsMenuItemWithoutImage(752) && manager->GetMenuUserImage(753) < 0);
    CHECK(manager->LoadState(path));
    CHECK(manager->IsMenuItemWithoutImage(752) && manager->GetMenuUserImage(753) == 12);
    CHECK(manager->GetCmdImage(752) < 0);
}

void checkState(TestApp& app) {
    CHECK(!app.IsStateExists(nullptr));
    app.m_bSaveState = FALSE;
    CHECK(!app.SaveState(L"Disabled") && !app.saves && !app.IsStateExists(nullptr));
    app.m_bSaveState = TRUE;
    CHECK(app.InitMouseManager());
    app.GetMouseManager()->SetCommandForDblClk(7, 42);
    CHECK(app.EnableUserTools(4000, 4001, 4003));
    auto* tools = app.GetUserToolsManager();
    auto* tool = tools->CreateNewTool();
    CHECK(tool);
    tool->m_strLabel = L"Saved tool";
    CHECK(app.SaveState(L"Preview") && app.saves == 1);
    CHECK(app.IsStateExists(nullptr) && wcscmp(app.GetRegistryBase(), L"Preview") == 0);
    GetCmdMgr()->ClearAllCmdImages();
    app.GetMouseManager()->SetCommandForDblClk(7, 0);
    CHECK(tools->RemoveTool(tool));
    CHECK(app.WriteSectionInt(L"ControlBarVersion", L"Major", 8));
    CHECK(app.WriteSectionInt(L"ControlBarVersion", L"Minor", 23));
    CHECK(app.LoadState() && app.loads == 1 && app.sequence == 1);
    CHECK(GetCmdMgr()->GetMenuUserImage(753) == 12 && GetCmdMgr()->IsMenuItemWithoutImage(752));
    CHECK(app.GetMouseManager()->GetViewDblClickCommand(7) == 42);
    CHECK(tools->FindTool(4001) && tools->FindTool(4001)->m_strLabel == L"Saved tool");
    CHECK(app.major == 8 && app.minor == 23);
    CHECK(app.GetDataVersionMajor() == 14 && app.GetDataVersionMinor() > 0);
    CHECK(app.CleanState() && !app.IsStateExists(nullptr));
    CHECK(app.GetInt(L"Sequence", 0) == 0);
    CHECK(app.CleanState(L"Workspace") && app.GetInt(L"Size", 0) == 0);
}

void checkFrame(TestApp& app) {
    struct Frame : CFrameWndEx {} frame;
    auto window = ::CreateWindowW(L"STATIC", L"", WS_OVERLAPPEDWINDOW, 50, 60, 400, 300,
        nullptr, nullptr, nullptr, nullptr);
    CHECK(window && frame.Attach(window));
    CHECK(app.SaveState(&frame, L"Frame"));
    CRect normal;
    int flags, show;
    CHECK(app.LoadWindowPlacement(normal, flags, show));
    CHECK(normal.Width() == 400 && normal.Height() == 300 && show == SW_SHOWNORMAL);
    CHECK(::MoveWindow(window, 80, 90, 500, 350, FALSE));
    CHECK(app.LoadState(&frame, L"Frame"));
    RECT bounds;
    CHECK(::GetWindowRect(window, &bounds));
    CHECK(bounds.right - bounds.left == 400 && bounds.bottom - bounds.top == 300);
    CHECK(frame.Detach() == window && ::DestroyWindow(window));
    CHECK(app.CleanState());
}
}

int main() {
    TestApp app;
    CHECK(AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOW));
    CHECK(app.m_pszAppName && app.m_pszExeName && app.m_pszProfileName);
    wchar_t temp[MAX_PATH], file[MAX_PATH];
    CHECK(::GetTempPathW(MAX_PATH, temp) && ::GetTempFileNameW(temp, L"omf", 0, file));
    std::free(const_cast<wchar_t*>(app.m_pszProfileName));
    app.m_pszProfileName = ::_wcsdup(file);
    checkProfile(app);
    CHECK(::DeleteFileW(file));
    wchar_t key[128];
    swprintf_s(key, L"OpenMFC-AppEx-%lu-%llu", ::GetCurrentProcessId(), ::GetTickCount64());
    app.SetRegistryKey(key);
    CHECK(app.m_pszRegistryKey && wcscmp(app.m_pszRegistryKey, key) == 0);
    CHECK(wcscmp(app.m_pszProfileName, app.m_pszAppName) == 0);
    CString expected;
    expected.Format(L"SOFTWARE\\%s\\%s\\Workspace\\Pane\\", key, app.m_pszProfileName);
    CHECK(app.GetRegSectionPath(L"Pane").CompareNoCase(expected) == 0);
    checkProfile(app);
    checkEntries(app);
    checkPlacement(app);
    checkCommands(app);
    checkState(app);
    checkFrame(app);
    CString path;
    path.Format(L"SOFTWARE\\%s", key);
    CHECK(::RegDeleteTreeW(HKEY_CURRENT_USER, path) == ERROR_SUCCESS);
    std::puts("Workspace persistence tests passed");
}
