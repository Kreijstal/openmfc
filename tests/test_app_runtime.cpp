// Verify application startup and recent-file behavior through SDK declarations.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxadv.h>

#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

BOOL AFXAPI AfxComparePath(LPCWSTR, LPCWSTR);

namespace {
class TestApp : public CWinApp {
public:
    using CWinApp::LoadStdProfileSettings;
    using CWinApp::SaveStdProfileSettings;
    using CWinApp::OnOpenRecentFile;
    using CWinApp::OnUpdateRecentFileMenu;
    using CWinApp::m_pRecentFileList;

    CDocument* OpenDocumentFile(LPCWSTR path) override {
        opened = path;
        return nullptr;
    }
    CString opened;
};

void checkPaths() {
    CHECK(AfxComparePath(L"C:\\Work\\Foo.txt", L"c:\\work\\foo.TXT") == TRUE);
    CHECK(!AfxComparePath(L"C:\\work", L"C:\\work\\"));
    CHECK(!AfxComparePath(L"C:/work", L"C:\\work"));
    CHECK(!AfxComparePath(L"first", L"second"));
}

void checkRecentFiles(TestApp& app) {
    CRecentFileList files(8, L"Entries", L"Item%d", 4, 20);
    CHECK(files.GetSize() == 4 && files.m_nStart == 8 && files[0].IsEmpty());
    files[0] = L"C:\\work\\parent\\doc\\note.txt";
    files[1] = L"C:\\work\\A&B.txt";
    files[2] = L"C:\\work\\z.txt";
    CString name;
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, TRUE) && name == L"C:\\work\\...\\note.txt");
    CHECK(files.GetDisplayName(name, 0, L"C:\\WORK\\parent\\doc\\", 19, TRUE) && name == L"note.txt");
    files.m_nMaxDisplayLength = 6;
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, FALSE) && name.IsEmpty());
    CHECK(files.GetDisplayName(name, 0, L"C:\\", 3, TRUE) && name == L"note.txt");
    CHECK(!files.GetDisplayName(name, 3, L"", 0, TRUE) && name == L"note.txt");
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
    CHECK(menu.GetMenuString(1, name, MF_BYPOSITION) && name == L"&9 C:\\work\\parent\\doc\\note.txt");
    CHECK(menu.GetMenuString(2, name, MF_BYPOSITION) && name == L"1&0 C:\\work\\A&&B.txt");
    CHECK(menu.GetMenuString(3, name, MF_BYPOSITION) && name == L"11 C:\\work\\z.txt");
    files.WriteList();
    CRecentFileList copy(0, L"Entries", L"Item%d", 4);
    copy.ReadList();
    CHECK(copy[0] == files[0] && copy[1] == files[1] && copy[2] == files[2] && copy[3].IsEmpty());
    files.Remove(1);
    files.WriteList();
    copy.ReadList();
    CHECK(copy[1] == L"C:\\work\\z.txt" && copy[2].IsEmpty());
    files.Add(L"C:\\WORK\\Z.txt");
    CHECK(files[0].CompareNoCase(copy[1]) == 0 && files[1] == copy[0] && files[2].IsEmpty());

    wchar_t current[MAX_PATH];
    CHECK(::GetModuleFileNameW(nullptr, current, MAX_PATH));
    app.AddToRecentFileList(current);
    CHECK(!app.m_pRecentFileList);
    CHECK(app.WriteProfileInt(L"Settings", L"PreviewPages", 3));
    CHECK(app.WriteProfileString(L"Recent File List", L"File1", L"C:\\missing.txt"));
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

int main() {
    TestApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    wchar_t directory[MAX_PATH], file[MAX_PATH];
    CHECK(::GetTempPathW(MAX_PATH, directory) && ::GetTempFileNameW(directory, L"omf", 0, file));
    std::free(const_cast<wchar_t*>(app.m_pszProfileName));
    app.m_pszProfileName = ::_wcsdup(file);
    checkPaths();
    checkRecentFiles(app);
    CHECK(::DeleteFileW(file));
    std::puts("Application runtime tests passed");
}
