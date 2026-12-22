// Verify application startup and recent-file behavior through SDK declarations.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxadv.h>
#include <afxdatarecovery.h>

#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

BOOL AFXAPI AfxComparePath(LPCWSTR, LPCWSTR);
void AFXAPI AfxAutosaveTimerProc(HWND, UINT, UINT_PTR, DWORD);

namespace {
class TestApp : public CWinApp {
public:
    using CWinApp::LoadStdProfileSettings;
    using CWinApp::SaveStdProfileSettings;
    using CWinApp::OnOpenRecentFile;
    using CWinApp::OnUpdateRecentFileMenu;
    using CWinApp::m_pRecentFileList;
    using CWinApp::m_dwPolicies;

    CDocument* OpenDocumentFile(LPCWSTR path) override {
        opened = path;
        return document;
    }
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id == ID_FILE_NEW && code == CN_COMMAND && !info) {
            ++created;
            return TRUE;
        }
        return CWinApp::OnCmdMsg(id, code, extra, info);
    }
    BOOL Register() override { ++registered; return TRUE; }
    BOOL Unregister() override { ++unregistered; return TRUE; }
    BOOL RestartInstance() override {
        return forceRestart || CWinApp::RestartInstance();
    }
    CString opened;
    CDocument* document = nullptr;
    int created = 0;
    int registered = 0;
    int unregistered = 0;
    bool forceRestart = false;
    using CWinApp::RegisterWithRestartManager;
    using CWinApp::m_nAutosaveInterval;
    using CWinApp::m_pDataRecoveryHandler;
    using CWinApp::m_dwRestartManagerSupportFlags;
    using CWinApp::m_bIsWindows7;
    using CWinApp::m_bTaskbarInteractionEnabled;
    using CWinApp::m_pTaskbarList;
    using CWinApp::m_pTaskbarList3;

    HRESULT RegisterWithRestartManager(LPCWSTR command, DWORD flags, APPLICATION_RECOVERY_CALLBACK callback,
                                       LPVOID data, DWORD interval, DWORD callbackFlags) override {
        restart = command;
        notify = callback;
        context = data;
        ping = interval;
        CHECK(flags == RESTART_NO_PATCH && callbackFlags == 0);
        return S_FALSE;
    }
    DWORD GetApplicationRestartFlags() override { return RESTART_NO_PATCH; }
    LPVOID GetApplicationRecoveryParameter() override { return this; }
    DWORD GetApplicationRecoveryPingInterval() override { return 8000; }
    DWORD ApplicationRecoveryCallback(LPVOID data) override {
        CHECK(data == this);
        return 42;
    }
    CString restart;
    APPLICATION_RECOVERY_CALLBACK notify = nullptr;
    LPVOID context = nullptr;
    DWORD ping = 0;
};

void checkTaskbar(TestApp& app) {
    CHECK(app.IsWindows7() == app.m_bIsWindows7);
    CHECK(app.m_bTaskbarInteractionEnabled && app.IsTaskbarInteractionEnabled() == app.IsWindows7());
    CHECK(app.EnableTaskbarInteraction(FALSE));
    CHECK(!app.IsTaskbarInteractionEnabled() && !app.GetITaskbarList() && !app.GetITaskbarList3());
    CWnd main;
    app.m_pMainWnd = &main;
    CHECK(!app.EnableTaskbarInteraction(TRUE));
    app.m_pMainWnd = nullptr;
    CHECK(app.EnableTaskbarInteraction(TRUE));
    auto* list = app.GetITaskbarList();
    auto* tabs = app.GetITaskbarList3();
    CHECK(list == app.m_pTaskbarList && tabs == app.m_pTaskbarList3);
    CHECK(list == app.GetITaskbarList() && tabs == app.GetITaskbarList3());
    app.ReleaseTaskBarRefs();
    CHECK(!app.IsTaskbarInteractionEnabled() && !app.m_pTaskbarList && !app.m_pTaskbarList3);
}

void checkRecovery(TestApp& app) {
    CHECK(!app.m_dwRestartManagerSupportFlags && !app.m_pDataRecoveryHandler);
    app.m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART | AFX_RESTART_MANAGER_SUPPORT_RECOVERY;
    app.m_nAutosaveInterval = 12345;
    auto* handler = app.GetDataRecoveryHandler();
    CHECK(handler && handler == app.m_pDataRecoveryHandler && handler == app.GetDataRecoveryHandler());
    CHECK(handler->GetAutosaveInterval() == 12345 && !handler->GetSaveDocumentInfoOnIdle());
    AfxAutosaveTimerProc(nullptr, WM_TIMER, 0, 0);
    CHECK(handler->GetSaveDocumentInfoOnIdle());
    CHECK(app.OnIdle(0) && !handler->GetSaveDocumentInfoOnIdle() && !app.OnIdle(1));

    auto* original = app.m_lpCmdLine;
    wchar_t cmd[] = L"/options";
    app.m_lpCmdLine = cmd;
    CHECK(app.RegisterWithRestartManager(TRUE, L"example") == S_FALSE);
    CHECK(app.restart == L"/options /RestartByRestartManager:example");
    CHECK(handler->GetRestartIdentifier() == L"example");
    CHECK(app.notify && app.context == &app && app.ping == 8000 && app.notify(app.context) == 42);
    CString prior = app.restart;
    app.m_lpCmdLine = const_cast<LPWSTR>(prior.GetString());
    CHECK(app.RegisterWithRestartManager(FALSE, L"example") == S_FALSE);
    CHECK(app.restart == prior && !app.notify && !app.context && app.ping == 0);
    app.m_lpCmdLine = cmd;
    CHECK(app.RegisterWithRestartManager(FALSE, L"") == S_FALSE);
    CHECK(handler->GetRestartIdentifier().GetLength() == 36);
    app.m_lpCmdLine = original;

    struct Handler : CDataRecoveryHandler {
        Handler() : CDataRecoveryHandler(0, 0) {}
        BOOL ReadOpenDocumentList() override { calls += L'1'; return read; }
        BOOL ReopenPreviousDocuments() override { calls += L'2'; return FALSE; }
        BOOL RestoreAutosavedDocuments() override { calls += L'3'; return TRUE; }
        BOOL read = FALSE;
        CString calls;
    } test;
    app.m_pDataRecoveryHandler = &test;
    CHECK(!app.RestartInstance() && test.calls == L"1");
    test.read = TRUE;
    CHECK(!app.RestartInstance() && test.calls == L"1123");
    app.m_pDataRecoveryHandler = handler;
}

LRESULT CALLBACK recordPrint(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    if (message == WM_COMMAND && wp == ID_FILE_PRINT_DIRECT)
        *reinterpret_cast<CCommandLineInfo**>(data) = AfxGetApp()->m_pCmdInfo;
    return ::DefSubclassProc(window, message, wp, lp);
}

void checkCommands(TestApp& app, int argc, wchar_t** argv) {
    struct Info : CCommandLineInfo {
        int count = 0;
        BOOL last = FALSE;
        CString token;
        void ParseParam(LPCWSTR value, BOOL flag, BOOL final) override {
            CHECK(!last);
            ++count;
            token = value;
            last = final;
        }
    } args;
    app.ParseCommandLine(args);
    CHECK(args.count == argc - 1);
    if (argc > 1) {
        auto* last = argv[argc - 1];
        CHECK(args.last && args.token == (last + (*last == L'/' || *last == L'-')));
    }
    using Command = CCommandLineInfo;
    Command file;
    CHECK(file.m_nShellCommand == Command::FileNew && file.m_bShowSplash && !file.m_bRegisterPerUser);
    file.ParseParam(L"first", FALSE, FALSE);
    CHECK(file.m_nShellCommand == Command::FileNew && file.m_strFileName == L"first");
    file.ParseParam("second", FALSE, TRUE);
    CHECK(file.m_nShellCommand == Command::FileOpen && file.m_strFileName == L"first");
    CHECK(!app.ProcessShellCommand(file) && app.opened == L"first");

    Command print;
    print.ParseParam("pt", TRUE, FALSE);
    print.ParseParam(L"to print", FALSE, FALSE);
    print.ParseParam("printer", FALSE, FALSE);
    print.ParseParam(L"driver", FALSE, FALSE);
    print.ParseParam("port", FALSE, TRUE);
    CHECK(print.m_nShellCommand == Command::FilePrintTo);
    CHECK(print.m_strFileName == L"to print" && print.m_strPrinterName == L"printer" &&
          print.m_strDriverName == L"driver" && print.m_strPortName == L"port");

    struct Document : CDocument {} document;
    app.document = &document;
    CWnd main;
    HWND hwnd = ::CreateWindowW(L"STATIC", L"", WS_OVERLAPPEDWINDOW, 0, 0, 100, 100,
                                nullptr, nullptr, nullptr, nullptr);
    Command* printed = nullptr;
    CHECK(hwnd && main.Attach(hwnd));
    CHECK(::SetWindowSubclass(hwnd, recordPrint, 1, reinterpret_cast<DWORD_PTR>(&printed)));
    app.m_pMainWnd = &main;
    CHECK(app.ProcessShellCommand(file));
    CHECK(!app.ProcessShellCommand(print));
    CHECK(app.m_nCmdShow == SW_HIDE && app.opened == L"to print" && printed == &print && !app.m_pCmdInfo);
    Command create;
    CHECK(app.ProcessShellCommand(create) && app.created == 1);
    app.document = nullptr;
    app.m_pMainWnd = nullptr;
    CHECK(main.Detach() == hwnd && ::DestroyWindow(hwnd));

    Command restart;
    restart.ParseParam(L"RestartByRestartManager:01234567-89ab-cdef-0123-456789abcdef", TRUE, TRUE);
    CHECK(restart.m_nShellCommand == Command::RestartByRestartManager);
    CHECK(restart.m_strRestartIdentifier == L"01234567-89ab-cdef-0123-456789abcdef");
    app.forceRestart = true;
    CHECK(app.ProcessShellCommand(restart));
    CHECK(app.m_pDataRecoveryHandler->GetRestartIdentifier() == restart.m_strRestartIdentifier);
    app.forceRestart = false;

    AfxOleSetUserCtrl(TRUE);
    Command embedding;
    embedding.ParseParam(L"EmBeDdInG", TRUE, FALSE);
    CHECK(embedding.m_bRunEmbedded && !embedding.m_bShowSplash && !AfxOleGetUserCtrl());
    embedding.ParseParam("automation", TRUE, TRUE);
    CHECK(embedding.m_bRunAutomated && !embedding.m_bShowSplash);
    auto* original = app.m_lpCmdLine;
    wchar_t cmd[] = L"/Embedding -Automation /other";
    app.m_lpCmdLine = cmd;
    CHECK(app.RunEmbedded() && !app.RunEmbedded() && !wcscmp(cmd, L" -Automation /other"));
    CHECK(app.RunAutomated() && !app.RunAutomated() && !wcscmp(cmd, L"  /other"));
    app.m_lpCmdLine = original;
    Command dde;
    dde.ParseParam("ddenoshow", TRUE, TRUE);
    CHECK(dde.m_nShellCommand == Command::FileDDENoShow && dde.m_bShowSplash);
    app.m_nCmdShow = SW_SHOWNORMAL;
    CHECK(app.ProcessShellCommand(dde) && app.m_nCmdShow == SW_HIDE);
    CHECK(reinterpret_cast<INT_PTR>(app.m_pCmdInfo) == SW_SHOWNORMAL);
    app.m_pCmdInfo = nullptr;
    Command reg;
    reg.ParseParam(L"RegServerPerUser", TRUE, TRUE);
    CHECK(reg.m_nShellCommand == Command::AppRegister && reg.m_bRegisterPerUser);
    CHECK(!app.ProcessShellCommand(reg) && app.registered == 1);
    CHECK(app.m_pCmdInfo && app.m_pCmdInfo->m_nShellCommand == Command::AppUnregister);
    reg.ParseParam(L"Embedding", TRUE, FALSE);
    reg.ParseParam("UnregisterPerUser", TRUE, TRUE);
    CHECK(reg.m_nShellCommand == Command::AppUnregister && reg.m_bRegisterPerUser);
    CHECK(!app.ProcessShellCommand(reg) && app.unregistered == 1);
    AfxOleSetUserCtrl(TRUE);
}

void checkPaths() {
    CHECK(AfxComparePath(L"C:\\Work\\Foo.txt", L"c:\\work\\foo.TXT") == TRUE);
    CHECK(!AfxComparePath(L"C:\\work", L"C:\\work\\"));
    CHECK(!AfxComparePath(L"C:/work", L"C:\\work"));
    CHECK(!AfxComparePath(L"first", L"second"));
}

// Windows shows file names with or without the extension.
CString Title(const wchar_t* path) {
    wchar_t title[MAX_PATH]{};
    ::GetFileTitleW(path, title, MAX_PATH);
    return title;
}

void checkRecentFiles(TestApp& app) {
    CRecentFileList files(8, L"Entries", L"Item%d", 4, 20);
    CHECK(files.GetSize() == 4 && files.m_nStart == 8 && files[0].IsEmpty());
    // Without an extension, which Windows might hide. The length decides which folders are shown.
    files[0] = L"C:\\work\\parent\\doc\\notetext";
    files[1] = L"C:\\work\\A&Bee";
    files[2] = L"C:\\work\\zed";
    CString name;
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, TRUE) && name == L"C:\\work\\...\\notetext");
    CHECK(files.GetDisplayName(name, 0, L"C:\\WORK\\parent\\doc\\", 19, TRUE) && name == L"notetext");
    files.m_nMaxDisplayLength = 6;
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, FALSE) && name.IsEmpty());
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, TRUE) && name == L"notetext");
    CHECK(!files.GetDisplayName(name, 3, L"", 0, TRUE) && name == L"notetext");
    files.m_nMaxDisplayLength = -1;

    CMenu menu;
    CHECK(menu.CreatePopupMenu());
    CHECK(menu.AppendMenu(MF_STRING, 1, L"Before") && menu.AppendMenu(MF_STRING, ID_FILE_MRU_FILE1, L"Recent"));
    CHECK(menu.AppendMenu(MF_STRING, 2, L"After"));
    CCmdUI ui;
    ui.m_pMenu = &menu;
    ui.m_nID = ID_FILE_MRU_FILE1;
    ui.m_nIndex = 1;
    ui.m_nIndexMax = 3;
    files.UpdateMenu(&ui);
    CHECK(files.m_strOriginal == L"Recent" && ui.m_nIndex == 3 && ui.m_nIndexMax == 5 && ui.m_bEnableChanged);
    CHECK(menu.GetMenuItemID(4) == 2 && menu.GetMenuItemID(2) == ID_FILE_MRU_FILE2);
    CHECK(menu.GetMenuString(1, name, MF_BYPOSITION) && name == L"&9 C:\\work\\parent\\doc\\notetext");
    CHECK(menu.GetMenuString(2, name, MF_BYPOSITION) && name == L"1&0 C:\\work\\A&&Bee");
    CHECK(menu.GetMenuString(3, name, MF_BYPOSITION) && name == L"11 C:\\work\\zed");
    files.WriteList();
    CRecentFileList copy(0, L"Entries", L"Item%d", 4);
    copy.ReadList();
    CHECK(copy[0] == files[0] && copy[1] == files[1] && copy[2] == files[2] && copy[3].IsEmpty());
    files.Remove(1);
    files.WriteList();
    copy.ReadList();
    CHECK(copy[1] == L"C:\\work\\zed" && copy[2].IsEmpty());
    files.Add(L"C:\\WORK\\Zed");
    CHECK(files[0].CompareNoCase(copy[1]) == 0 && files[1] == copy[0] && files[2].IsEmpty());

    wchar_t current[MAX_PATH];
    CHECK(::GetModuleFileNameW(nullptr, current, MAX_PATH));
    app.AddToRecentFileList(current);
    CHECK(!app.m_pRecentFileList);
    CHECK(app.WriteProfileInt(L"Settings", L"PreviewPages", 3));
    CHECK(app.WriteProfileString(L"Recent File List", L"File1", L"C:\\missing.txt"));
    app.m_dwPolicies = 0;
    app.LoadStdProfileSettings(4);
    auto* list = app.m_pRecentFileList;
    CHECK(list && list->GetSize() == 4 && (*list)[0] == L"C:\\missing.txt" && app.m_nNumPreviewPages == 3);
    app.AddToRecentFileList(current);
    CHECK((*list)[0].CompareNoCase(current) == 0 && (*list)[1] == L"C:\\missing.txt");
    CHECK(app.OnOpenRecentFile(ID_FILE_MRU_FILE2));
    CHECK(app.opened == L"C:\\missing.txt" && (*list)[1].IsEmpty());
    app.m_nNumPreviewPages = 2;
    app.SaveStdProfileSettings();
    CHECK(app.GetProfileString(L"Recent File List", L"File1").CompareNoCase(current) == 0);
    CHECK(app.GetProfileInt(L"Settings", L"PreviewPages", 0) == 2);
}
}

int wmain(int argc, wchar_t** argv) {
    CHECK(SUCCEEDED(::OleInitialize(nullptr)));   // the shell needs it for recent documents
    TestApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    wchar_t directory[MAX_PATH], file[MAX_PATH];
    CHECK(::GetTempPathW(MAX_PATH, directory) && ::GetTempFileNameW(directory, L"omf", 0, file));
    std::free(const_cast<wchar_t*>(app.m_pszProfileName));
    app.m_pszProfileName = ::_wcsdup(file);
    checkPaths();
    checkRecentFiles(app);
    checkTaskbar(app);
    checkRecovery(app);
    checkCommands(app, argc, argv);
    CHECK(::DeleteFileW(file));
    std::puts("Application runtime tests passed");
}
