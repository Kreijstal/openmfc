// Functions of the library that belong to no class: registration of OLE servers
// and controls, menu merging, bitmaps of disabled buttons, URLs, extension DLLs.
#include <afxwin.h>
#include <afxole.h>
#include <afxctl.h>
#include <afxpriv.h>
#include <afxstat_.h>
#include <afxinet.h>
#include <afxcontrolbars.h>
#include <afxregpath.h>
#include <prsht.h>
#include <shlobj.h>
#include <algorithm>
#include <cstdio>
#include <initializer_list>
#include <string>

HMENU AFXAPI AfxMergeMenus(HMENU, HMENU, LONG*, int, BOOL);
void AFXAPI AfxUnmergeMenus(HMENU, HMENU, HMENU);
int CALLBACK AfxPropSheetCallback(HWND, UINT, LPARAM);
BOOL AFXAPI AfxGetPropSheetFont(CString&, WORD&, BOOL);
BOOL AFXAPI AfxResolveShortcut(CWnd*, LPCWSTR, LPWSTR, int);
BOOL AFXAPI _AfxDeleteRegKey(LPCTSTR);
BOOL AFXAPI AfxGetInProcServer(LPCTSTR, CString&);
CString AFXAPI AfxStringFromCLSID(REFCLSID);
HWND AFXAPI ChWindowFromPoint(HWND, POINT);
HWND AFXAPI AfxGetDlgItemStartFromHWND(int, HWND);
BOOL AFXAPI IsHelpKey(LPMSG);

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; printf("FAILED line %d: %s\n", __LINE__, #x); } } while (0)

struct App : CWinApp {
    App() : CWinApp(L"ExportsTest") {}
} app;

static const CLSID classId = {0x11223344, 0x5566, 0x7788, {1, 2, 3, 4, 5, 6, 7, 8}};
static const GUID libraryId = {0xaabbccdd, 0x5566, 0x7788, {1, 2, 3, 4, 5, 6, 7, 8}};
#define CLASS_KEY L"CLSID\\{11223344-5566-7788-0102-030405060708}"

template<class Exception, class Action> static bool Throws(Action action) {
    try { action(); } catch (Exception* e) { e->Delete(); return true; }
    return false;
}

// --- registration, in private keys that stand in for the real ones ---
static HKEY base, classes, user, machine;
static void Clear() { for (HKEY key : {classes, user, machine}) RegDeleteTreeW(key, nullptr); }
static bool Has(HKEY root, const wchar_t* name) {
    HKEY key;
    if (RegOpenKeyExW(root, name, 0, KEY_READ, &key)) return false;
    RegCloseKey(key);
    return true;
}
static bool Has(const wchar_t* name) { return Has(classes, name); }
static CString Value(HKEY root, const wchar_t* name, const wchar_t* value = nullptr) {
    wchar_t text[1000]{};
    DWORD size = sizeof(text);
    return RegGetValueW(root, name, value, RRF_RT_REG_SZ, nullptr, text, &size) ? CString(L"<none>") : CString(text);
}
static CString Value(const wchar_t* name, const wchar_t* value = nullptr) { return Value(classes, name, value); }
static void Set(const wchar_t* name, const wchar_t* text = L"x") {
    RegSetValueW(HKEY_CLASSES_ROOT, name, REG_SZ, text, DWORD(wcslen(text) * sizeof(wchar_t)));
}

static void TestHelpers() {
    const wchar_t* symbols[] = {L"One", L"", nullptr, L"four"};
    const wchar_t* entries[] = {L"%1\\%4\0a%1b%2c%3d%5e%%f%0g%x", L"%1\\plain\0", L"old\0new", nullptr};
    Set(L"old", L"kept");
    CHECK(AfxOleRegisterHelper(entries, symbols, 4, FALSE));
    CHECK(Value(L"One\\four") == L"aOnebcd?e%%f%0g%x");
    CHECK(Value(L"One\\plain") == L"" && Value(L"old") == L"kept");
    CHECK(AfxOleRegisterHelper(entries, symbols, 4, TRUE) && Value(L"old") == L"new");
    Set(L"One\\plain\\mine");
    CHECK(AfxOleUnregisterHelper(entries, symbols, 4));
    CHECK(!Has(L"old") && !Has(L"One\\four") && Has(L"One\\plain\\mine"));
    Clear();

    // The first failure ends the registration.
    const wchar_t* broken[] = {L"a\0v", L"%2\\b\0v", L"c\0v", nullptr};
    CHECK(!AfxOleRegisterHelper(broken, symbols, 4, TRUE) && Has(L"a") && !Has(L"c"));
    Clear();

    Set(L"a\\b\\c");
    Set(L"a\\d");
    CHECK(_AfxDeleteRegKey(L"a\\b\\c") && !Has(L"a\\b") && Has(L"a\\d"));
    CHECK(_AfxDeleteRegKey(L"a") && Has(L"a\\d"));
    CHECK(_AfxDeleteRegKey(L"a\\d") && !Has(L"a") && !_AfxDeleteRegKey(nullptr));

    Set(L"t\\b\\c");
    CHECK(AfxDelRegTreeHelper(HKEY_CLASSES_ROOT, L"t") == ERROR_SUCCESS && !Has(L"t"));
    CHECK(AfxDelRegTreeHelper(HKEY_CLASSES_ROOT, L"t") == ERROR_FILE_NOT_FOUND);

    AfxSetPerUserRegistration(TRUE);
    const wchar_t* one[] = {L"mine\\sub\0v", nullptr};
    CHECK(AfxOleRegisterHelper(one, symbols, 4, TRUE));
    CHECK(!Has(L"mine") && Value(user, L"Software\\Classes\\mine\\sub") == L"v");
    CHECK(AfxOleUnregisterHelper(one, symbols, 4) && !Has(user, L"Software\\Classes\\mine"));
    AfxSetPerUserRegistration(FALSE);
    Clear();
}

static void TestServers() {
    auto* module = AfxGetModuleState();
    const BYTE library = module->m_bDLL;
    module->m_bDLL = FALSE;
    CHECK(AfxOleRegisterServerClass(classId, L"My.Class", L"Short", L"Long", OAT_INPLACE_SERVER));
    CHECK(Value(L"My.Class") == L"Long" && Value(CLASS_KEY L"\\ProgID") == L"My.Class");
    CHECK(Value(L"My.Class\\CLSID") == L"{11223344-5566-7788-0102-030405060708}");
    CHECK(Value(CLASS_KEY L"\\Verb\\1") == L"&Open,0,2" && Value(CLASS_KEY L"\\AuxUserType\\2") == L"Short");
    CHECK(Value(CLASS_KEY L"\\InprocHandler32") == L"ole32.dll" && Has(CLASS_KEY L"\\Insertable"));
    CHECK(Value(CLASS_KEY L"\\LocalServer32").Left(1) == L"\"" && Value(CLASS_KEY L"\\DefaultIcon").Right(3) == L"\",0");
    Set(L"My.Class\\extra");
    CHECK(AfxOleUnregisterServerClass(classId, L"My.Class", L"Short", L"Long", OAT_INPLACE_SERVER));
    CHECK(!Has(CLASS_KEY) && Has(L"My.Class\\extra") && !Has(L"My.Class\\CLSID"));
    Clear();

    CHECK(AfxOleRegisterServerClass(classId, L"C", L"S", L"L", OAT_SERVER) && !Has(CLASS_KEY L"\\Verb\\1"));
    Clear();
    CHECK(AfxOleRegisterServerClass(classId, L"C", L"S", L"L", OAT_CONTAINER));
    CHECK(!Has(L"C\\Insertable") && Has(CLASS_KEY L"\\DefaultIcon"));
    Clear();
    CHECK(AfxOleRegisterServerClass(classId, L"C", L"S", L"L", OAT_DISPATCH_OBJECT) && !Has(CLASS_KEY L"\\DefaultIcon"));
    Clear();
    CHECK(AfxOleRegisterServerClass(classId, L"C", L"S", L"L", OAT_DOC_OBJECT_SERVER, nullptr, nullptr, 0, L"Files (*.xyz)"));
    CHECK(Value(CLASS_KEY L"\\DefaultExtension") == L".xyz, Files (*.xyz)" && Value(L"C\\DocObject") == L"0");
    Clear();
    module->m_bDLL = TRUE;
    CHECK(AfxOleRegisterServerClass(classId, L"C", L"S", L"L", OAT_SERVER));
    CHECK(Has(CLASS_KEY L"\\InProcServer32") && !Has(CLASS_KEY L"\\LocalServer32") && !Has(CLASS_KEY L"\\InprocHandler32"));
    Clear();
    module->m_bDLL = library;

    LPCWSTR first[] = {L"A\0%2|%4|%5|%6|%7|%8|%9", nullptr}, second[] = {L"B\0%1", nullptr};
    CHECK(AfxOleRegisterServerClass(classId, L"C", nullptr, L"L", OAT_SERVER, first, second, 0, L"N", L".q"));
    CHECK(Value(L"A") == L"C||L|ExportsTest|0|N|.q" && Has(L"B") && !Has(L"C"));
    CHECK(!AfxOleUnregisterServerClass(classId, L"C", L"S", L"L", OAT_UNKNOWN, first, second) && Has(L"A"));
    CHECK(AfxOleUnregisterServerClass(classId, L"C", L"S", L"L", OAT_SERVER, first, second) && !Has(L"A") && !Has(L"B"));
    Clear();
}

static void TestControls() {
    const HINSTANCE self = GetModuleHandleW(nullptr);
    CHECK(AfxOleRegisterControlClass(self, classId, L"My.Ctl.1", 0, 5, afxRegInsertable | afxRegApartmentThreading,
                                     0xffffffff, libraryId, 1, 20));
    CHECK(Value(L"My.Ctl.1") == L"{11223344-5566-7788-0102-030405060708}" && Has(L"My.Ctl.1\\Insertable"));
    CHECK(Value(CLASS_KEY L"\\MiscStatus") == L"0" && Value(CLASS_KEY L"\\MiscStatus\\1") == L"-1");
    CHECK(Value(CLASS_KEY L"\\Version") == L"1.20" && Value(CLASS_KEY L"\\ToolboxBitmap32").Right(3) == L", 5");
    CHECK(Value(CLASS_KEY L"\\TypeLib") == L"{AABBCCDD-5566-7788-0102-030405060708}" && Has(CLASS_KEY L"\\Control"));
    CHECK(Value(CLASS_KEY L"\\InprocServer32", L"ThreadingModel") == L"Apartment" && Has(CLASS_KEY L"\\Insertable"));
    CHECK(AfxOleUnregisterClass(classId, L"My.Ctl.1") && !Has(CLASS_KEY) && !Has(L"My.Ctl.1"));
    CHECK(AfxOleUnregisterClass(classId, nullptr));

    CHECK(AfxOleRegisterPropertyPageClass(self, classId, 0, afxRegFreeThreading));
    CHECK(Value(CLASS_KEY L"\\InprocServer32", L"ThreadingModel") == L"Free");
    Clear();
    CHECK(AfxOleRegisterPropertyPageClass(self, classId, 0) && Has(CLASS_KEY L"\\InprocServer32"));
    CHECK(Value(CLASS_KEY L"\\InprocServer32", L"ThreadingModel") == L"<none>");
    Clear();

    HKEY program, control;
    RegCreateKeyW(classes, L"program", &program);
    RegCreateKeyW(classes, L"control", &control);
    auto* module = AfxGetModuleState();
    const BYTE library = module->m_bDLL;
    module->m_bDLL = FALSE;   // only a DLL needs the key of the server
    CHECK(AfxOleInprocRegisterHelper(program, control, afxRegApartmentThreading));
    module->m_bDLL = TRUE;
    CHECK(!AfxOleInprocRegisterHelper(program, control, afxRegApartmentThreading));
    CHECK(AfxOleInprocRegisterHelper(program, control, 0));
    module->m_bDLL = library;
    CHECK(!AfxOleInprocRegisterHelper(nullptr, control, afxRegInsertable) && !Has(L"control\\Insertable"));
    Set(L"control\\InprocServer32");
    CHECK(AfxOleInprocRegisterHelper(program, control, afxRegInsertable | afxRegApartmentThreading | afxRegFreeThreading));
    CHECK(Value(L"control\\InprocServer32", L"ThreadingModel") == L"Both");
    CHECK(Has(L"control\\Insertable") && Has(L"program\\Insertable"));
    RegCloseKey(program);
    RegCloseKey(control);
    Clear();

    CHECK(AfxRegisterPreviewHandler(L"{X}", L"Name", L".ext"));
    const wchar_t* handlers = L"Software\\Microsoft\\Windows\\CurrentVersion\\PreviewHandlers";
    CHECK(Value(machine, handlers, L"{X}") == L"Name Preview Handler");
    CHECK(Value(L".ext\\ShellEx\\{8895b1c6-b41f-4c1c-a562-0d564250836f}") == L"{X}");
    CHECK(AfxUnRegisterPreviewHandler(L"{X}") && Value(machine, handlers, L"{X}") == L"<none>");
    CHECK(AfxRegisterThumbnailHandler(L"{X}", L".ext", 2));
    DWORD treatment = 0, size = sizeof(treatment);
    CHECK(!RegGetValueW(classes, L".ext", L"Treatment", RRF_RT_REG_DWORD, nullptr, &treatment, &size) && treatment == 2);
    Clear();
}

// --- menus ---
// Popups for the letters, separators for '|', commands for the digits.
static HMENU MakeMenu(const char* items) {
    const HMENU menu = CreateMenu();
    for (; *items; ++items) {
        const wchar_t text[] = {wchar_t(*items), 0};
        if (*items == '|') AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        else if (*items >= '0' && *items <= '9') AppendMenuW(menu, MF_STRING, UINT(*items), text);
        else {
            const HMENU popup = CreatePopupMenu();
            AppendMenuW(popup, MF_STRING, 500, L"item");
            AppendMenuW(menu, MF_POPUP, UINT_PTR(popup), text);
        }
    }
    return menu;
}
static std::string Items(HMENU menu) {
    std::string result;
    for (int i = 0; i < GetMenuItemCount(menu); ++i) {
        wchar_t text[100]{};
        GetMenuStringW(menu, i, text, 100, MF_BYPOSITION);
        result += text[0] ? char(text[wcslen(text) - 1]) : '|';
    }
    return result;
}
static bool Widths(const LONG* actual, std::initializer_list<LONG> expected) {
    return std::equal(expected.begin(), expected.end(), actual);
}

static void TestMenus() {
    LONG widths[6]{};
    const HMENU shared = MakeMenu("");
    const HMENU frame = MakeMenu("FG|V|WH"), server = MakeMenu("E|OT|S");
    CHECK(!AfxMergeMenus(shared, frame, widths, 0, FALSE) && Items(shared) == "FGVWH" && Widths(widths, {2, 0, 1, 0, 2, 0}));
    CHECK(!AfxMergeMenus(shared, server, widths, 1, TRUE) && Items(shared) == "FGEVOTWHS" && Widths(widths, {2, 1, 1, 2, 2, 1}));
    AfxUnmergeMenus(shared, server, nullptr);
    CHECK(Items(shared) == "FGVWH" && Items(server) == "E|OT|S");
    AfxUnmergeMenus(shared, frame, nullptr);
    CHECK(Items(shared).empty());

    // Commands are copied and stay when the menus are separated again.
    LONG commands[6]{};
    CHECK(!AfxMergeMenus(shared, MakeMenu("1A|2"), commands, 0, FALSE) && Items(shared) == "1A2" && Widths(commands, {2, 0, 1, 0, 0, 0}));

    // One help menu of the container takes in that of the server.
    for (const char* help : {"X", "7XY"}) {
        const HMENU container = MakeMenu("FH"), source = MakeMenu((std::string("E|O|") + help).c_str());
        LONG groups[6] = {1, 0, 0, 0, 0, 1};
        const HMENU merged = AfxMergeMenus(container, source, groups, 1, TRUE);
        const bool more = help[1] != 0;
        CHECK(merged == GetSubMenu(source, more ? 5 : 4) && Widths(groups, {1, 1, 0, 1, 1, 0}));
        CHECK(Items(container) == (more ? "FEO7YH" : "FEOH"));
        const HMENU helpMenu = GetSubMenu(container, more ? 5 : 3);
        CHECK(GetMenuItemCount(helpMenu) == 2 && GetSubMenu(helpMenu, 1) == merged);
        AfxUnmergeMenus(container, source, merged);
        CHECK(Items(container) == (more ? "F7H" : "FH") && GetMenuItemCount(helpMenu) == 1);
    }
    LONG twoHelps[6] = {1, 0, 0, 0, 0, 2};
    const HMENU container = MakeMenu("FHI");
    CHECK(!AfxMergeMenus(container, MakeMenu("E|O|X"), twoHelps, 1, TRUE) && Items(container) == "FEOXHI");
}

// --- windows ---
static void TestWindows() {
    const HWND parent = CreateWindowW(L"STATIC", L"", WS_POPUP | WS_BORDER | WS_VSCROLL, 40, 40, 300, 300, nullptr, nullptr, nullptr, nullptr);
    const auto child = [&](int id, int x, int y, DWORD style) {
        return CreateWindowW(L"STATIC", L"", WS_CHILD | style, x, y, 50, 50, parent, HMENU(INT_PTR(id)), nullptr, nullptr);
    };
    const HWND a = child(5, 10, 10, WS_VISIBLE), b = child(6, 40, 40, WS_VISIBLE | WS_DISABLED), c = child(5, 150, 150, 0);
    CHECK(ChWindowFromPoint(parent, CPoint(45, 45)) == a && ChWindowFromPoint(parent, CPoint(70, 70)) == b);
    CHECK(!ChWindowFromPoint(parent, CPoint(160, 160)) && !ChWindowFromPoint(parent, CPoint(5, 5)));
    CHECK(Throws<CInvalidArgException>([] { ChWindowFromPoint(nullptr, CPoint(1, 1)); }));
    CHECK(AfxGetDlgItemStartFromHWND(5, a) == a && AfxGetDlgItemStartFromHWND(5, b) == c);
    CHECK(!AfxGetDlgItemStartFromHWND(6, c) && !AfxGetDlgItemStartFromHWND(5, parent));

    const auto area = [&](HWND window) {
        CRect r;
        GetWindowRect(window, &r);
        MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&r), 2);
        return r;
    };
    const CRect target(20, 30, 80, 70);
    AFX_SIZEPARENTPARAMS layout{};
    AfxRepositionWindow(&layout, a, &target);
    CHECK(area(a) == CRect(10, 10, 60, 60));
    layout.hDWP = BeginDeferWindowPos(1);
    AfxRepositionWindow(&layout, a, &target);
    CHECK(layout.hDWP && EndDeferWindowPos(layout.hDWP) && area(a) == target);
    AfxRepositionWindow(nullptr, b, &target);
    CHECK(area(b) == target);
    DestroyWindow(parent);

    auto* thread = AfxGetThreadState();
    thread->m_dwPropStyle = WS_POPUP | DS_SETFONT;
    thread->m_dwPropExStyle = WS_EX_TOPMOST;
    DLGTEMPLATE plain{WS_CHILD, 5, 0, 1, 2, 3, 4}, font{WS_CHILD | DS_SETFONT, 5, 0, 1, 2, 3, 4};
    CHECK(AfxPropSheetCallback(nullptr, PSCB_PRECREATE, LPARAM(&plain)) && plain.style == WS_POPUP);
    CHECK(AfxPropSheetCallback(nullptr, PSCB_PRECREATE, LPARAM(&font)) && font.style == (WS_POPUP | DS_SETFONT));
    CHECK(font.dwExtendedStyle == WS_EX_TOPMOST && font.x == 1 && font.cy == 4);
    CHECK(!AfxPropSheetCallback(nullptr, PSCB_INITIALIZED, LPARAM(&font)));
    CString face = L"?";
    WORD size = 0;
    InitCommonControls();
    CHECK(AfxGetPropSheetFont(face, size, FALSE) && face != L"?" && size > 0);

    AfxRegisterMFCCtrlClasses();
    WNDCLASSW type;
    for (const wchar_t* name : {L"MFCButton", L"MFCColorButton", L"MFCEditBrowse", L"MFCFontComboBox", L"MFCLink",
                                L"MFCMaskedEdit", L"MFCMenuButton", L"MFCPropertyGrid", L"MFCShellList",
                                L"MFCShellTree", L"MFCVSListBox"})
        CHECK(GetClassInfoW(GetModuleHandleW(nullptr), name, &type));

    MSG key{nullptr, WM_KEYDOWN, VK_F1, 0};
    BYTE keys[256]{};
    SetKeyboardState(keys);
    CHECK(IsHelpKey(&key));
    key.lParam = 0x40000000;
    CHECK(!IsHelpKey(&key));
    key.lParam = 0;
    keys[VK_SHIFT] = 0x80;
    SetKeyboardState(keys);
    CHECK(!IsHelpKey(&key));
    keys[VK_SHIFT] = 0;
    SetKeyboardState(keys);
}

// --- bitmaps ---
static void TestBitmaps() {
    const COLORREF gray = RGB(128, 128, 128), blue = RGB(0, 0, 255), white = RGB(255, 255, 255), back = RGB(16, 32, 48);
    CBitmap source, disabled, dithered;
    source.CreateBitmap(4, 3, 1, 32, nullptr);
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    CBitmap* old = dc.SelectObject(&source);
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 4; ++x) dc.SetPixel(x, y, gray);
    dc.SetPixel(1, 0, blue);
    dc.SetPixel(3, 0, white);
    dc.SelectObject(old);

    AfxGetGrayBitmap(source, &disabled, back);
    dc.SelectObject(&disabled);
    CHECK(dc.GetPixel(0, 0) == back && dc.GetPixel(1, 0) == GetSysColor(COLOR_BTNSHADOW));
    CHECK(dc.GetPixel(2, 1) == GetSysColor(COLOR_BTNHIGHLIGHT) && dc.GetPixel(3, 0) == back && dc.GetPixel(1, 1) == back);
    dc.SelectObject(old);

    AfxGetDitheredBitmap(source, &dithered, RGB(255, 0, 0), RGB(0, 255, 0));
    dc.SelectObject(&dithered);
    CHECK(dc.GetPixel(0, 0) == RGB(255, 0, 0) && dc.GetPixel(0, 1) == RGB(0, 255, 0) && dc.GetPixel(1, 1) == RGB(255, 0, 0));
    CHECK(dc.GetPixel(1, 0) == blue && dc.GetPixel(3, 0) == RGB(0, 255, 0));
    dc.SelectObject(old);
}

// --- texts and other functions ---
static void TestTexts() {
    DWORD service;
    CString host = L"h", object = L"o", name, password;
    INTERNET_PORT port = 7;
    CHECK(AfxParseURL(L"https://www.host.com:81/dir/file?a=b#c", service, host, object, port));
    CHECK(service == AFX_INET_SERVICE_HTTPS && host == L"www.host.com" && object == L"/dir/file?a=b#c" && port == 81);
    CHECK(AfxParseURLEx(L"ftp://me:secret@host/x", service, host, object, port, name, password));
    CHECK(service == AFX_INET_SERVICE_FTP && name == L"me" && password == L"secret" && port == 21);
    host = L"h";
    CHECK(!AfxParseURL(L"nothing", service, host, object, port));
    CHECK(service == AFX_INET_SERVICE_UNK && host == L"h" && object == L"/x" && port == 21);
    CHECK(AfxParseURL(L"mailto:me@x.y", service, host, object, port) && service == AFX_INET_SERVICE_MAILTO);

    CHECK(AfxStringFromCLSID(libraryId) == L"{AABBCCDD-5566-7788-0102-030405060708}");
    CHECK(AFXGetRegPath(L"Post", L"Profile") == L"Profile");
    CHECK(Throws<CInvalidArgException>([] { AFXGetRegPath(nullptr, L"Profile"); }));
    app.m_pszRegistryKey = _wcsdup(L"Company");
    app.m_pszProfileName = _wcsdup(L"App");
    CHECK(AFXGetRegPath(L"Post") == L"SOFTWARE\\Company\\App\\Post\\");

    wchar_t folder[MAX_PATH], text[MAX_PATH] = L"?";
    GetTempPathW(MAX_PATH, folder);
    const CString file = CString(folder) + L"omfc_target.txt", shortcut = CString(folder) + L"omfc_link.lnk";
    CloseHandle(CreateFileW(file, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr));
    IShellLinkW* link = nullptr;
    IPersistFile* store = nullptr;
    CHECK(SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, reinterpret_cast<void**>(&link))));
    if (link && SUCCEEDED(link->QueryInterface(&store))) {
        link->SetPath(file);
        store->Save(shortcut, TRUE);
        store->Release();
        CWnd window;
        CHECK(AfxResolveShortcut(&window, shortcut, text, MAX_PATH) && CString(text).Right(15) == L"omfc_target.txt");
        CHECK(!AfxResolveShortcut(nullptr, shortcut, text, MAX_PATH) && !*text);
        text[0] = L'?';
        CHECK(!AfxResolveShortcut(&window, file, text, MAX_PATH) && !*text);
    }
    if (link) link->Release();
    DeleteFileW(file);
    DeleteFileW(shortcut);
}

struct Factory : IClassFactory {
    LONG references = 1, locks = 0;
    ULONG STDMETHODCALLTYPE AddRef() override { return ++references; }
    ULONG STDMETHODCALLTYPE Release() override { return --references; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** object) override {
        *object = id == IID_IUnknown || id == IID_IClassFactory ? this : nullptr;
        if (!*object) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown*, REFIID, void**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL lock) override { locks += lock ? 1 : -1; return S_OK; }
};

static void TestModules() {
    static Factory factory;
    DWORD cookie = 0;
    CoRegisterClassObject(classId, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie);
    const LONG references = factory.references;
    CHECK(AfxOleLockControl(classId) && AfxOleLockControl(L"{11223344-5566-7788-0102-030405060708}"));
    CHECK(factory.locks == 2 && factory.references == references + 2 && !AfxOleLockControl(libraryId));
    CHECK(AfxOleUnlockControl(classId) && factory.locks == 0 && factory.references == references);
    CHECK(!AfxOleUnlockControl(classId));
    AfxOleLockControl(classId);
    AfxOleUnlockAllControls();
    CHECK(factory.locks == 0 && factory.references == references);
    CoRevokeClassObject(cookie);

    auto* module = AfxGetModuleState();
    const auto libraries = [&] {
        int count = 0;
        for (auto* library = module->m_libraryList.GetHead(); library; library = library->m_pNextDLL) ++count;
        return count;
    };
    const int before = libraries();
    AfxCoreInitModule();
    CHECK(libraries() == before + 1 && module->m_libraryList.GetHead()->m_bSystem);

    AFX_EXTENSION_MODULE extension{};
    const HMODULE instance = GetModuleHandleW(L"kernel32");
    CHECK(AfxInitExtensionModule(extension, instance) && extension.bInitialized && extension.hModule == instance);
    CHECK(AfxInitExtensionModule(extension, nullptr) && extension.hModule == instance);
    new CDynLinkLibrary(extension);
    CHECK(libraries() == before + 2);
    AfxTermExtensionModule(extension);
    CHECK(libraries() == before + 1 && extension.bInitialized);

    GetGlobalData()->UpdateFonts();
    AfxGlobalsAddRef();
    AfxGlobalsAddRef();
    AfxGlobalsRelease();
    CHECK(afxGlobalData.fontRegular.m_hObject);
    AfxGlobalsRelease();
    CHECK(!afxGlobalData.fontRegular.m_hObject);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_HIDE);
    CoInitialize(nullptr);
    TestMenus();
    TestWindows();
    TestBitmaps();
    TestTexts();
    TestModules();

    RegCreateKeyW(HKEY_CURRENT_USER, L"Software\\OpenMfcExportsTest", &base);
    RegCreateKeyW(base, L"classes", &classes);
    RegCreateKeyW(base, L"user", &user);
    RegCreateKeyW(base, L"machine", &machine);
    const bool redirected = !RegOverridePredefKey(HKEY_CLASSES_ROOT, classes) &&
        !RegOverridePredefKey(HKEY_LOCAL_MACHINE, machine) && !RegOverridePredefKey(HKEY_CURRENT_USER, user);
    CHECK(redirected);
    if (redirected) {
        TestHelpers();
        TestServers();
        TestControls();
    }
    for (HKEY key : {HKEY_CLASSES_ROOT, HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER}) RegOverridePredefKey(key, nullptr);
    RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMfcExportsTest");

    printf(failures ? "%d checks failed\n" : "all checks passed\n", failures);
    TerminateProcess(GetCurrentProcess(), failures != 0);
}
