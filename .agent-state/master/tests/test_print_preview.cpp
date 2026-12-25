// Print preview and printing from the command to the end, with the frame, the
// tool bar and the view of the program. A display DC stands in for the printer
// and replaced imports of the library take the print job.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxpreviewviewex.h>
#include <afxpriv.h>
#include <afxribbonres.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>

namespace {
struct Application : CWinAppEx { using CWinApp::SetRegistryKey; } app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string history;
void Log(const std::string& text) { history += text + ";"; }
std::string TakeLog() { return std::exchange(history, std::string()); }
#define CHECK_LOG(expected) do { const std::string found = TakeLog(); \
    if (found != (expected)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, found.c_str()); } } while (0)

// ---------------------------------------------------------------------------
// The printer
// ---------------------------------------------------------------------------
HDC printer = nullptr;
int WINAPI Caps(HDC dc, int index) {
    if (dc == printer) switch (index) {
    case HORZRES: return 2400;
    case VERTRES: return 3120;
    case LOGPIXELSX:
    case LOGPIXELSY: return 300;
    case PHYSICALWIDTH: return 2550;
    case PHYSICALHEIGHT: return 3300;
    case PHYSICALOFFSETX: return 75;
    case PHYSICALOFFSETY: return 90;
    }
    return ::GetDeviceCaps(dc, index);
}
int WINAPI PrinterEscape(HDC dc, int escape, int count, LPCSTR input, LPVOID output) {
    if (dc != printer || (escape != GETPHYSPAGESIZE && escape != GETPRINTINGOFFSET))
        return ::Escape(dc, escape, count, input, output);
    *static_cast<POINT*>(output) = escape == GETPHYSPAGESIZE ? POINT{2550, 3300} : POINT{75, 90};
    return 1;
}
int WINAPI BeginJob(HDC dc, const DOCINFOW* job) {
    CHECK(dc == printer && !wcscmp(job->lpszDocName, L"report") && !job->lpszOutput);
    Log("start");
    return 1;
}
int WINAPI BeginPage(HDC) { Log("page"); return 1; }
int WINAPI FinishPage(HDC) { return 1; }
int WINAPI FinishJob(HDC) { Log("finish"); return 1; }
int WINAPI CancelJob(HDC) { Log("abort"); return 1; }
int WINAPI SetAbort(HDC, ABORTPROC) { return 1; }

bool ReplaceImport(const char* name, void* replacement) {
    MEMORY_BASIC_INFORMATION memory{};
    ::VirtualQuery(RUNTIME_CLASS(CView), &memory, sizeof(memory));
    auto* base = static_cast<BYTE*>(memory.AllocationBase);
    auto* headers = reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    auto& directory = headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    bool found = false;
    for (auto* library = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress); library->Name; ++library) {
        auto* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->OriginalFirstThunk);
        auto* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->FirstThunk);
        for (; names->u1.AddressOfData; ++names, ++slots) {
            if (names->u1.Ordinal & IMAGE_ORDINAL_FLAG) continue;
            auto* import = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData);
            if (std::strcmp(reinterpret_cast<char*>(import->Name), name)) continue;
            DWORD old;
            ::VirtualProtect(&slots->u1.Function, sizeof(slots->u1.Function), PAGE_READWRITE, &old);
            slots->u1.Function = reinterpret_cast<ULONGLONG>(replacement);
            found = true;
        }
    }
    return found;
}

// ---------------------------------------------------------------------------
// The program
// ---------------------------------------------------------------------------
struct Document : CDocument {
    Document() {
        m_bAutoDelete = FALSE;
        SetTitle(L"report");
    }
};

// The dialog of the print job.
BOOL CALLBACK FindProgress(HWND window, LPARAM result) {
    if (!::GetDlgItem(window, AFX_IDC_PRINT_PAGENUM)) return TRUE;
    *reinterpret_cast<HWND*>(result) = window;
    return FALSE;
}

struct View : CView {
    bool accept = true;
    UINT cancelPage = 0;
    void PostNcDestroy() override {}
    void OnDraw(CDC*) override {}
    BOOL OnPreparePrinting(CPrintInfo* info) override {
        Log(info->m_bPreview ? "prepare preview" : "prepare");
        if (!accept) return FALSE;
        info->SetMaxPage(3);
        info->m_pPD->m_pd.nFromPage = 1;
        info->m_pPD->m_pd.nToPage = 3;
        info->m_nNumPreviewPages = 1;
        info->m_strPageDesc = L"Page %u\nPages %u-%u\n";
        printer = info->m_pPD->m_pd.hDC = ::CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
        return TRUE;
    }
    void OnBeginPrinting(CDC* dc, CPrintInfo* info) override {
        CHECK(dc->m_bPrinting && !dc->IsKindOf(RUNTIME_CLASS(CPreviewDC)) == !info->m_bPreview);
        Log("begin");
    }
    void OnPrint(CDC* dc, CPrintInfo* info) override {
        if (info->m_bPreview) return;
        Log("print " + std::to_string(info->m_nCurPage));
        CHECK(info->m_rectDraw.Width() == 2400 && info->m_rectDraw.Height() == 3120 && dc->m_hDC == printer);
        CHECK(!::IsWindowEnabled(AfxGetMainWnd()->m_hWnd));
        if (info->m_nCurPage == cancelPage) {
            HWND dialog = nullptr;
            ::EnumThreadWindows(::GetCurrentThreadId(), &FindProgress, reinterpret_cast<LPARAM>(&dialog));
            CHECK(dialog);
            if (dialog) ::SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0);
        }
    }
    void OnEndPrinting(CDC*, CPrintInfo*) override { Log("end"); }
    DECLARE_MESSAGE_MAP()
};
BEGIN_MESSAGE_MAP(View, CView)
    ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
    ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
END_MESSAGE_MAP()

struct Preview : CPreviewView {
    using CPreviewView::m_nCurrentPage;
    using CPreviewView::m_nPages;
    using CPreviewView::m_nZoomState;
    using CPreviewView::m_pToolBar;
};
struct PreviewEx : CPreviewViewEx {
    using CPreviewViewEx::m_pWndStatusBar;
    using CPreviewViewEx::m_wndToolBar;
};

template<class Base> struct FrameOf : Base {
    using Base::m_hAccelTable;
    using Base::m_hMenuDefault;
    using Base::m_lpfnCloseProc;
    Document document;
    View view;
    void PostNcDestroy() override {}
    void Start() {
        CHECK(this->Create(nullptr, L"preview", WS_OVERLAPPEDWINDOW, CRect(0, 0, 700, 500)));
        app.m_pMainWnd = this;
    }
    void AddView() {
        CCreateContext context;
        context.m_pCurrentDoc = &document;
        CHECK(view.Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), this, AFX_IDW_PANE_FIRST, &context));
        this->SetActiveView(&view);
        this->RecalcLayout();
        this->ShowWindow(SW_SHOWNOACTIVATE);
        this->UpdateWindow();
    }
    void Finish() {
        this->m_hMenuDefault = nullptr;
        app.m_pMainWnd = nullptr;
        this->DestroyWindow();
    }
    Preview* Shown() {
        CView* active = this->GetActiveView();
        return active && active->IsKindOf(RUNTIME_CLASS(CPreviewView)) ? static_cast<Preview*>(static_cast<CPreviewView*>(active)) : nullptr;
    }
    void Send(UINT command) { this->SendMessage(WM_COMMAND, command); }
};

bool Enabled(CWnd* bar, UINT id) {
    bar->SendMessage(WM_IDLEUPDATECMDUI, TRUE);
    CWnd* button = bar->GetDlgItem(id);
    CHECK(button);
    return button && button->IsWindowEnabled();
}

// ---------------------------------------------------------------------------
void TestClassicPreview() {
    FrameOf<CFrameWnd> frame;
    frame.Start();
    CMenu menu;
    CHECK(menu.CreateMenu() && menu.AppendMenu(MF_STRING, 1, L"Menu"));
    frame.SetMenu(&menu);
    ACCEL key{FVIRTKEY, VK_F5, 1};
    HACCEL keys = frame.m_hAccelTable = ::CreateAcceleratorTable(&key, 1);
    CToolBar tools;
    CStatusBar bar;
    UINT indicators[] = {ID_SEPARATOR};
    CHECK(tools.CreateEx(&frame) && bar.Create(&frame) && bar.SetIndicators(indicators, 1));
    frame.AddView();

    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT_PREVIEW);
    CHECK_LOG("prepare preview;begin;");
    Preview* preview = frame.Shown();
    CHECK(preview && preview->m_pToolBar);
    if (!preview || !preview->m_pToolBar) return;
    CDialogBar* buttons = preview->m_pToolBar;
    CHECK(preview->GetParent() == &frame && preview->GetDlgCtrlID() == AFX_IDW_PANE_FIRST);
    CHECK(!frame.view.IsWindowVisible() && frame.view.GetDlgCtrlID() == AFX_IDW_PANE_SAVE);
    CHECK(!frame.GetMenu() && frame.m_hAccelTable && frame.m_hAccelTable != keys && frame.m_lpfnCloseProc);
    CHECK(!tools.IsWindowVisible() && bar.IsWindowVisible() && buttons->GetDlgCtrlID() == AFX_IDW_PREVIEW_BAR);
    CString text;
    preview->UpdateWindow();
    bar.GetPaneText(0, text);
    CHECK(text == L"Page 1");

    CHECK(preview->m_nCurrentPage == 1 && preview->m_nPages == 1);
    CHECK(Enabled(buttons, AFX_ID_PREVIEW_NEXT) && !Enabled(buttons, AFX_ID_PREVIEW_PREV));
    CHECK(Enabled(buttons, AFX_ID_PREVIEW_ZOOMIN) && !Enabled(buttons, AFX_ID_PREVIEW_ZOOMOUT));
    CHECK(Enabled(buttons, AFX_ID_PREVIEW_PRINT) && Enabled(buttons, AFX_ID_PREVIEW_CLOSE));
    frame.Send(AFX_ID_PREVIEW_NEXT);
    frame.Send(AFX_ID_PREVIEW_NEXT);
    CHECK(preview->m_nCurrentPage == 3 && !Enabled(buttons, AFX_ID_PREVIEW_NEXT) && Enabled(buttons, AFX_ID_PREVIEW_PREV));
    frame.Send(AFX_ID_PREVIEW_PREV);
    frame.Send(AFX_ID_PREVIEW_NUMPAGE);
    CHECK(preview->m_nCurrentPage == 2 && preview->m_nPages == 2);
    frame.Send(AFX_ID_PREVIEW_ZOOMIN);
    CHECK(preview->m_nZoomState == 1 && preview->m_nPages == 1);
    CHECK(Enabled(buttons, AFX_ID_PREVIEW_ZOOMOUT) && !Enabled(buttons, AFX_ID_PREVIEW_NUMPAGE));
    frame.Send(AFX_ID_PREVIEW_ZOOMOUT);
    CHECK(!preview->m_nZoomState && preview->m_nPages == 2);

    const auto closed = [&] {
        CHECK(::IsWindow(frame.m_hWnd) && frame.GetActiveView() == &frame.view);
        CHECK(frame.view.IsWindowVisible() && frame.view.GetDlgCtrlID() == AFX_IDW_PANE_FIRST);
        CHECK(::GetMenu(frame.m_hWnd) == menu.m_hMenu && frame.m_hAccelTable == keys && !frame.m_lpfnCloseProc);
        CHECK(tools.IsWindowVisible() && bar.IsWindowVisible() && !frame.GetDlgItem(AFX_IDW_PREVIEW_BAR));
        CHECK(!frame.GetDlgItem(AFX_IDW_PANE_SAVE));
    };
    frame.SendMessage(WM_CLOSE);   // closes the preview, not the frame
    CHECK_LOG("end;");
    closed();

    frame.view.accept = false;     // the view has a reason that it told the user
    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT_PREVIEW);
    CHECK_LOG("prepare preview;end;");
    closed();
    frame.view.accept = true;

    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT_PREVIEW);
    TakeLog();
    frame.Send(AFX_ID_PREVIEW_PRINT);
    CHECK_LOG("end;prepare;begin;start;page;print 1;page;print 2;page;print 3;finish;end;");
    closed();
    CHECK(frame.IsWindowEnabled());

    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT_PREVIEW);
    CHECK(frame.Shown());
    TakeLog();
    frame.Finish();                // while the preview is shown
    menu.Detach();
    ::DestroyAcceleratorTable(keys);
}

void TestCancelledJob() {
    FrameOf<CFrameWnd> frame;
    frame.Start();
    frame.AddView();
    frame.view.cancelPage = 2;
    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT);
    CHECK_LOG("prepare;begin;start;page;print 1;page;print 2;abort;end;");
    CHECK(frame.IsWindowEnabled());
    frame.view.accept = false;
    frame.view.SendMessage(WM_COMMAND, ID_FILE_PRINT);
    CHECK_LOG("prepare;");
    frame.Finish();
}

// The view cannot be shown without the template of its bar.
void TestFailure() {
    struct Access : CView { using CView::DoPrintPreview; };
    FrameOf<CFrameWnd> frame;
    frame.Start();
    frame.AddView();
    CPrintPreviewState state;   // still belongs to the caller after a failure
    CHECK(state.nIDMainPane == AFX_IDW_PANE_FIRST && !state.hMenu && !state.pViewActiveOld && state.lpfnCloseProc && !state.hAccelTable);
    CHECK(state.dwStates == 1u << (AFX_IDW_STATUS_BAR - AFX_IDW_CONTROLBAR_FIRST));
    CHECK(!static_cast<Access&>(static_cast<CView&>(frame.view)).DoPrintPreview(999, &frame.view, RUNTIME_CLASS(CPreviewView), &state));
    CHECK(frame.GetActiveView() == &frame.view && frame.view.IsWindowVisible() && !frame.m_lpfnCloseProc);
    CHECK(frame.view.GetDlgCtrlID() == AFX_IDW_PANE_FIRST);
    CHECK_LOG("");
    frame.Finish();
}

void TestFeaturePackPreview() {
    FrameOf<CFrameWndEx> frame;
    frame.Start();
    CMFCStatusBar bar;
    UINT indicators[] = {ID_SEPARATOR};
    CHECK(bar.Create(&frame) && bar.SetIndicators(indicators, 1));
    frame.AddView();
    AFXPrintPreview(&frame.view);
    CHECK_LOG("prepare preview;begin;");
    Preview* shown = frame.Shown();
    CHECK(shown && shown->IsKindOf(RUNTIME_CLASS(CPreviewViewEx)));
    if (!shown) return;
    auto& preview = static_cast<PreviewEx&>(static_cast<CPreviewViewEx&>(static_cast<CPreviewView&>(*shown)));
    CMFCToolBar& tools = preview.m_wndToolBar;
    CHECK(preview.m_pWndStatusBar == &bar && tools.m_hWnd && tools.GetParent() == shown->m_pToolBar && tools.GetCount() == 7);
    CRect room, used;
    shown->m_pToolBar->GetClientRect(&room);
    tools.GetWindowRect(&used);
    CHECK(room.Size() == used.Size() && !room.IsRectEmpty());
    const UINT commands[] = {AFX_ID_PREVIEW_PRINT, AFX_ID_PREVIEW_NEXT, AFX_ID_PREVIEW_PREV, AFX_ID_PREVIEW_NUMPAGE,
                             AFX_ID_PREVIEW_ZOOMIN, AFX_ID_PREVIEW_ZOOMOUT, AFX_ID_PREVIEW_CLOSE};
    for (int i = 0; i < 7; ++i) CHECK(tools.GetItemID(i) == commands[i]);
    const auto update = [&] { tools.OnUpdateCmdUI(&frame, FALSE); };
    update();
    const auto disabled = [&](int index) { return (tools.GetButton(index)->m_nStyle & TBBS_DISABLED) != 0; };
    CHECK(!disabled(1) && disabled(2) && !disabled(3) && !disabled(4) && disabled(5));
    const int twoPages = tools.GetButton(3)->GetImage();
    frame.Send(AFX_ID_PREVIEW_NUMPAGE);
    update();
    CHECK(shown->m_nPages == 2 && tools.GetButton(3)->GetImage() != twoPages);
    frame.Send(AFX_ID_PREVIEW_NEXT);
    shown->UpdateWindow();
    CString text;
    bar.GetPaneText(0, text);
    CHECK(text == L"Pages 2-3");
    frame.Send(AFX_ID_PREVIEW_CLOSE);
    CHECK_LOG("end;");
    CHECK(frame.GetActiveView() == &frame.view && frame.view.IsWindowVisible() && !frame.GetDlgItem(AFX_IDW_PREVIEW_BAR));
    frame.Finish();
}

void TestRibbonPreview() {
    struct Ribbon : CMFCRibbonBar { using CMFCRibbonBar::m_bPrintPreviewMode; } ribbon;
    FrameOf<CFrameWndEx> frame;
    frame.Start();
    CHECK(ribbon.Create(&frame));
    ribbon.AddCategory(L"Home", 0, 0)->AddPanel(L"Panel")->Add(new CMFCRibbonButton(1234, L"Button"));
    frame.AddView();
    AFXPrintPreview(&frame.view);
    Preview* shown = frame.Shown();
    CHECK(shown && ribbon.m_bPrintPreviewMode && ribbon.FindByID(AFX_ID_PREVIEW_CLOSE));
    if (shown) {
        // The commands are on the ribbon, so there is no other bar to see.
        auto& preview = static_cast<PreviewEx&>(static_cast<CPreviewViewEx&>(static_cast<CPreviewView&>(*shown)));
        CRect room;
        shown->m_pToolBar->GetClientRect(&room);
        CHECK(!preview.m_wndToolBar.m_hWnd && !room.Height());
        frame.Send(AFX_ID_PREVIEW_CLOSE);
    }
    CHECK(!ribbon.m_bPrintPreviewMode && frame.GetActiveView() == &frame.view);
    TakeLog();
    frame.Finish();
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    app.SetRegistryKey(L"OpenMFC tests");
    CHECK(ReplaceImport("GetDeviceCaps", reinterpret_cast<void*>(&Caps)));
    CHECK(ReplaceImport("Escape", reinterpret_cast<void*>(&PrinterEscape)));
    CHECK(ReplaceImport("StartDocW", reinterpret_cast<void*>(&BeginJob)));
    CHECK(ReplaceImport("StartPage", reinterpret_cast<void*>(&BeginPage)));
    CHECK(ReplaceImport("EndPage", reinterpret_cast<void*>(&FinishPage)));
    CHECK(ReplaceImport("EndDoc", reinterpret_cast<void*>(&FinishJob)));
    CHECK(ReplaceImport("AbortDoc", reinterpret_cast<void*>(&CancelJob)));
    CHECK(ReplaceImport("SetAbortProc", reinterpret_cast<void*>(&SetAbort)));
    TestClassicPreview();
    TestCancelledJob();
    TestFailure();
    TestFeaturePackPreview();
    TestRibbonPreview();
    if (!failures) std::puts("Print preview checks passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
