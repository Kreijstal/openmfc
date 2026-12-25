// Frame that logs its virtual functions and messages.
#pragma once
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <vector>

inline bool g_log = true;
inline int g_depth = 0;
inline void L(const char* f, ...) {
    if (!g_log) return;
    for (int i = 0; i < g_depth; ++i) printf("  ");
    va_list a; va_start(a, f); vprintf(f, a); va_end(a); printf("\n");
}
struct In { In() { ++g_depth; } ~In() { --g_depth; } };
inline LONG CALLBACK OnCrash(EXCEPTION_POINTERS* p) {
    static int n = 0;
    if (p->ExceptionRecord->ExceptionCode == 0xC0000005 || p->ExceptionRecord->ExceptionCode == 0xC0000409) {
        HMODULE m{}; wchar_t name[260]{};
        GetModuleHandleExW(6, (LPCWSTR)p->ExceptionRecord->ExceptionAddress, &m); GetModuleFileNameW(m, name, 260);
        wchar_t* s = wcsrchr(name, '\\');
        if (++n < 6) printf("CRASH in %ls+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)p->ExceptionRecord->ExceptionAddress - (char*)m));
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
inline const char* MsgName(UINT m) {
    static char b[32];
    switch (m) {
#define M(x) case x: return #x;
    M(WM_CREATE) M(WM_NCCREATE) M(WM_DESTROY) M(WM_NCDESTROY) M(WM_CLOSE) M(WM_SIZE) M(WM_ACTIVATE) M(WM_ACTIVATEAPP) M(WM_NCACTIVATE) M(WM_NCPAINT)
    M(WM_NCCALCSIZE) M(WM_SETTEXT) M(WM_GETTEXT) M(WM_WINDOWPOSCHANGED) M(WM_WINDOWPOSCHANGING) M(WM_COMMAND) M(WM_SYSCOMMAND) M(WM_MDIACTIVATE) M(WM_MDISETMENU) M(WM_MDIREFRESHMENU)
    M(WM_SETFOCUS) M(WM_KILLFOCUS) M(WM_SHOWWINDOW) M(WM_STYLECHANGED) M(WM_STYLECHANGING) M(WM_INITMENU) M(WM_PARENTNOTIFY) M(WM_GETMINMAXINFO) M(WM_QUERYENDSESSION) M(WM_SETREDRAW)
    M(WM_CONTEXTMENU) M(WM_MENUCHAR) M(WM_EXITSIZEMOVE) M(WM_POWERBROADCAST) M(WM_SYSCOLORCHANGE) M(WM_HSCROLL) M(WM_CAPTURECHANGED) M(WM_CANCELMODE) M(WM_ERASEBKGND) M(WM_MDICREATE) M(WM_MDIDESTROY) M(WM_MDIGETACTIVE)
    M(WM_KEYDOWN) M(WM_SYSKEYDOWN) M(WM_SYSKEYUP) M(WM_LBUTTONDOWN) M(WM_LBUTTONUP) M(WM_MOUSEMOVE) M(WM_NCMOUSEMOVE) M(WM_NCHITTEST) M(WM_MDITILE) M(WM_MDICASCADE)
    }
    if (m >= 0xC000) { char n[80]; if (GetClipboardFormatNameA(m, n, 80)) { static char c[100]; sprintf(c, "'%s'", n); return c; } }
    sprintf(b, "%#x", m); return b;
}
inline bool Quiet(UINT m) {
    switch (m) { case WM_GETTEXT: case WM_GETTEXTLENGTH: case WM_NCHITTEST: case WM_SETCURSOR: case WM_GETICON: case WM_ERASEBKGND: case WM_PAINT: case WM_WINDOWPOSCHANGING: case WM_NCPAINT: case WM_PARENTNOTIFY: case WM_GETMINMAXINFO: case WM_IME_SETCONTEXT: case WM_IME_NOTIFY: case WM_QUERYNEWPALETTE: case WM_SHOWWINDOW: case WM_MDIGETACTIVE: case WM_TIMER: return true; }
    return m == 0x128 || m == 0x0c0b || (m >= 0x3e0 && m <= 0x3f0);
}
inline std::string R(const RECT& r) { char b[64]; sprintf(b, "(%ld,%ld %ldx%ld)", r.left, r.top, r.right - r.left, r.bottom - r.top); return b; }

struct Frame : CMDIFrameWndEx {
    typedef CMDIFrameWndEx B;
    bool logMessages = true; bool hits = false;
    UINT only = 0;
    // protected members
    using B::m_strWindowsDlgMenuText; using B::m_hmenuWindow; using B::m_uiWindowsDlgMenuId; using B::m_bIsTlbCustMode; using B::m_bContextHelp; using B::m_bDoSubclass;
    using B::m_bShowWindowsDlgAlways; using B::m_bShowWindowsDlgHelpButton; using B::m_bCanConvertControlBarToMDIChild; using B::m_bWasMaximized; using B::m_bIsMinimized;
    using B::m_bClosing; using B::m_nFrameID; using B::m_pPrintPreviewFrame; using B::m_dockManager; using B::m_Impl; using B::m_wndClientArea;
    using B::GetInPlaceActiveItem; using B::GetWindowMenuPopup; using B::OnSetMenu; using B::ShowPopupMenu; using B::OnPaneCheck; using B::OnCommand; using B::PreCreateWindow; using B::OnCreateClient;
    using CFrameWnd::m_hMenuDefault; using CFrameWnd::m_hAccelTable; using CFrameWnd::m_pViewActive; using CFrameWnd::m_nWindow; using CFrameWnd::m_nIDHelp;
    LRESULT WindowProc(UINT m, WPARAM w, LPARAM l) override {
        if (!logMessages || Quiet(m)) return B::WindowProc(m, w, l);
        if (m == WM_SIZE) L("> %s %d %dx%d", MsgName(m), (int)w, LOWORD(l), HIWORD(l));
        else if (m == WM_COMMAND || m == WM_SYSCOMMAND || m >= 0xC000 || m == WM_ACTIVATE) L("> %s %x", MsgName(m), (UINT)w);
        else L("> %s", MsgName(m));
        In in; return B::WindowProc(m, w, l);
    }
#define V(...) L(__VA_ARGS__); In in
    void AdjustDockingLayout(HDWP h) override { V("AdjustDockingLayout"); B::AdjustDockingLayout(h); }
    BOOL OnMoveMiniFrame(CWnd* p) override { V("OnMoveMiniFrame"); return B::OnMoveMiniFrame(p); }
    void RecalcLayout(BOOL b = TRUE) override { V("RecalcLayout %d", b); B::RecalcLayout(b); }
    BOOL OnShowMDITabContextMenu(CPoint p, DWORD a, BOOL d) override { V("OnShowMDITabContextMenu %d,%d %lx %d", p.x, p.y, a, d); return B::OnShowMDITabContextMenu(p, a, d); }
    CMDIChildWndEx* ControlBarToTabbedDocument(CDockablePane* p) override { V("ControlBarToTabbedDocument"); return B::ControlBarToTabbedDocument(p); }
    BOOL TabbedDocumentToControlBar(CMDIChildWndEx* p) override { V("TabbedDocumentToControlBar"); return B::TabbedDocumentToControlBar(p); }
    BOOL CanConvertControlBarToMDIChild() override { V("CanConvert"); return B::CanConvertControlBarToMDIChild(); }
    BOOL OnSetMenu(HMENU h) override { V("OnSetMenu %d", h != nullptr); BOOL r = B::OnSetMenu(h); L("= %d", r); return r; }
    BOOL LoadFrame(UINT id, DWORD s = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* p = nullptr, CCreateContext* c = nullptr) override { V("LoadFrame"); return B::LoadFrame(id, s, p, c); }
    BOOL PreTranslateMessage(MSG* p) override { return B::PreTranslateMessage(p); }
    BOOL OnCreateClient(LPCREATESTRUCT s, CCreateContext* c) override { V("OnCreateClient"); BOOL r = B::OnCreateClient(s, c); L("= %d", r); return r; }
    BOOL OnCommand(WPARAM w, LPARAM l) override { V("OnCommand %x", (UINT)w); return B::OnCommand(w, l); }
    BOOL PreCreateWindow(CREATESTRUCT& c) override { V("PreCreateWindow style %lx ex %lx", c.style, c.dwExStyle); BOOL r = B::PreCreateWindow(c); L("= %d style %lx ex %lx class %d", r, c.style, c.dwExStyle, c.lpszClass != nullptr); return r; }
    HMENU GetWindowMenuPopup(HMENU h) override { V("GetWindowMenuPopup %d", h != nullptr); HMENU r = B::GetWindowMenuPopup(h); L("= %d", r != nullptr); return r; }
    void HtmlHelp(DWORD_PTR d, UINT c) override { V("HtmlHelp %d %d", (int)d, c); B::HtmlHelp(d, c); }
    void WinHelp(DWORD_PTR d, UINT c) override { V("WinHelp %d %d", (int)d, c); B::WinHelp(d, c); }
    BOOL OnShowPopupMenu(CMFCPopupMenu* p) override { V("OnShowPopupMenu %d", p != nullptr); return B::OnShowPopupMenu(p); }
    void OnClosePopupMenu(CMFCPopupMenu* p) override { V("OnClosePopupMenu %d", p != nullptr); B::OnClosePopupMenu(p); }
    void OnSizeMDIClient(const CRect& a, const CRect& b) override { V("OnSizeMDIClient %s", R(b).c_str()); }
    void OnUpdateFrameMenu(HMENU h) override { V("OnUpdateFrameMenu %d", h != nullptr); B::OnUpdateFrameMenu(h); }
    void OnUpdateFrameTitle(BOOL h) override { V("OnUpdateFrameTitle %d", h); B::OnUpdateFrameTitle(h); }
    void OnSetPreviewMode(BOOL b, CPrintPreviewState* s) override { V("OnSetPreviewMode %d", b); B::OnSetPreviewMode(b, s); }
    BOOL OnShowPanes(BOOL b) override { V("OnShowPanes %d", b); BOOL r = B::OnShowPanes(b); L("= %d", r); return r; }
    BOOL NegotiateBorderSpace(UINT c, LPRECT r) override { V("NegotiateBorderSpace %u", c); return B::NegotiateBorderSpace(c, r); }
    void AdjustClientArea() override { V("AdjustClientArea"); B::AdjustClientArea(); }
    BOOL OnCloseMiniFrame(CPaneFrameWnd* p) override { V("OnCloseMiniFrame"); return B::OnCloseMiniFrame(p); }
    BOOL OnCloseDockingPane(CDockablePane* p) override { V("OnCloseDockingPane"); return B::OnCloseDockingPane(p); }
    BOOL LoadMDIState(LPCTSTR s) override { V("LoadMDIState %ls", s ? s : L"(null)"); BOOL r = B::LoadMDIState(s); L("= %d", r); return r; }
    BOOL SaveMDIState(LPCTSTR s) override { V("SaveMDIState %ls", s ? s : L"(null)"); BOOL r = B::SaveMDIState(s); L("= %d", r); return r; }
    CMDIChildWndEx* CreateDocumentWindow(LPCTSTR s, CObject* o) override { V("CreateDocumentWindow %ls", s ? s : L"(null)"); return B::CreateDocumentWindow(s, o); }
    CMDIChildWndEx* CreateNewWindow(LPCTSTR s, CObject* o) override { V("CreateNewWindow %ls", s ? s : L"(null)"); return B::CreateNewWindow(s, o); }
    COleClientItem* GetInPlaceActiveItem() override { V("GetInPlaceActiveItem"); return B::GetInPlaceActiveItem(); }
    void DelayUpdateFrameMenu(HMENU h) override { V("DelayUpdateFrameMenu"); B::DelayUpdateFrameMenu(h); }
    BOOL SetMenuBarState(DWORD d) override { V("SetMenuBarState %lx", d); return B::SetMenuBarState(d); }
    void PostNcDestroy() override { L("PostNcDestroy"); }
    CFrameWnd* GetActiveFrame() override { return B::GetActiveFrame(); }
};
struct Child : CMDIChildWndEx {
    void PostNcDestroy() override {}
    BOOL Open(CMDIFrameWnd& f, const wchar_t* t, CRect r = CRect(10, 10, 210, 160)) { return Create(nullptr, t, WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, r, &f); }
};
struct App : CWinAppEx {
    BOOL InitInstance() override { return TRUE; }
    void PreLoadState() override { L("App::PreLoadState"); }
    void LoadCustomState() override { L("App::LoadCustomState"); }
    void SaveCustomState() override { L("App::SaveCustomState"); }
    BOOL LoadState(CMDIFrameWndEx* f, LPCTSTR s = nullptr) { return CWinAppEx::LoadState(f, s); }
    BOOL LoadState(LPCTSTR s, CFrameImpl* p) override { V("App::LoadState %ls impl %d", s ? s : L"(null)", p != nullptr); return CWinAppEx::LoadState(s, p); }
    BOOL SaveState(LPCTSTR s, CFrameImpl* p) override { V("App::SaveState %ls impl %d", s ? s : L"(null)", p != nullptr); return CWinAppEx::SaveState(s, p); }
    void OnClosingMainFrame(CFrameImpl* p) override { V("App::OnClosingMainFrame"); CWinAppEx::OnClosingMainFrame(p); }
    BOOL StoreWindowPlacement(const CRect& r, int f, int s) override { V("App::StoreWindowPlacement %s %d %d", R(r).c_str(), f, s); return CWinAppEx::StoreWindowPlacement(r, f, s); }
    BOOL LoadWindowPlacement(CRect& r, int& f, int& s) override { V("App::LoadWindowPlacement %s", R(r).c_str()); BOOL b = CWinAppEx::LoadWindowPlacement(r, f, s); L("= %d", b); return b; }
    using CWinApp::SetRegistryKey;
};
inline App app;

inline void Pump() { MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) if (!AfxPreTranslateMessage(&m)) { TranslateMessage(&m); DispatchMessageW(&m); } }

// A module with a menu, accelerators and a title with the given ID.
inline HMODULE MakeResources(UINT id) {
    wchar_t self[MAX_PATH], dir[MAX_PATH], file[MAX_PATH];
    GetModuleFileNameW(nullptr, self, MAX_PATH); GetTempPathW(MAX_PATH, dir); GetTempFileNameW(dir, L"res", 0, file);
    CopyFileW(self, file, FALSE);
    HANDLE h = BeginUpdateResourceW(file, FALSE);
    std::vector<WORD> m{0, 0};
    auto text = [&m](const wchar_t* t) { do m.push_back(*t); while (*t++); };
    auto popup = [&](const wchar_t* t, bool last) { m.push_back(MF_POPUP | (last ? MF_END : 0)); text(t); };
    auto item = [&](UINT i, const wchar_t* t, bool last = false) { m.push_back(last ? MF_END : 0); m.push_back((WORD)i); text(t); };
    popup(L"&File", false); item(ID_FILE_NEW, L"&New\tCtrl+N"); item(ID_FILE_CLOSE, L"&Close"); item(ID_APP_EXIT, L"E&xit", true);
    popup(L"&View", false); item(ID_VIEW_TOOLBAR, L"&Toolbar"); item(ID_VIEW_STATUS_BAR, L"&Status Bar"); item(0x7100, L"Panes", true);
    popup(L"&Window", true); item(ID_WINDOW_NEW, L"&New Window"); item(ID_WINDOW_CASCADE, L"&Cascade"); item(ID_WINDOW_TILE_HORZ, L"&Tile"); item(ID_WINDOW_ARRANGE, L"&Arrange", true);
    UpdateResourceW(h, RT_MENU, MAKEINTRESOURCEW(id), 0, m.data(), DWORD(m.size() * 2));
#pragma pack(push, 2)
    struct A { WORD f, k, c, p; } acc[] = {{FVIRTKEY | FCONTROL, 'N', ID_FILE_NEW, 0}, {FVIRTKEY, VK_F5, 0x7200, 0}, {FVIRTKEY | FCONTROL, 'A', 0x7201, 0}, {FVIRTKEY, 'Q', 0x7202, 0}, {FVIRTKEY | 0x80, VK_ESCAPE, 0x7203, 0}};
#pragma pack(pop)
    UpdateResourceW(h, RT_ACCELERATOR, MAKEINTRESOURCEW(id), 0, acc, sizeof acc);
    std::vector<WORD> s;
    for (UINT i = 0; i < 16; ++i) { if ((id & 15) != i) { s.push_back(0); continue; } const wchar_t* t = L"Program\nDoc\nDoc\n\n\nDoc.Document\nDoc Document"; s.push_back((WORD)wcslen(t)); while (*t) s.push_back(*t++); }
    UpdateResourceW(h, RT_STRING, MAKEINTRESOURCEW(id / 16 + 1), 0, s.data(), DWORD(s.size() * 2));
    EndUpdateResourceW(h, FALSE);
    HMODULE r = LoadLibraryExW(file, nullptr, LOAD_LIBRARY_AS_DATAFILE);
    AfxSetResourceHandle(r);
    return r;
}
constexpr UINT IDR = 200;
inline void Start(const wchar_t* company = L"OpenMfcProbe") {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AddVectoredExceptionHandler(1, OnCrash);
    AfxWinInit(GetModuleHandleW(nullptr), nullptr, GetCommandLineW(), SW_SHOWNORMAL);
    AfxOleInit();
    std::wstring key = std::wstring(L"Software\\") + company;
    RegDeleteTreeW(HKEY_CURRENT_USER, key.c_str());
    app.SetRegistryKey(company);
    if (!getenv("NORES")) MakeResources(IDR);
}
[[noreturn]] inline void Done() { printf("done\n"); TerminateProcess(GetCurrentProcess(), 0); for (;;); }
