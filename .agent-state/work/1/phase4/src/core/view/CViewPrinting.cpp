// Printing and print preview of CView.
#define OPENMFC_APPCORE_IMPL
#include "detail/CPreviewViewSupport.h"
#include "detail/CommandLineInfo.h"
#include "detail/PrintPreviewState.h"
#include "detail/VirtualCall.h"
#include <algorithm>
#include <memory>
#include <string>

using openmfc::detail::Virtual;

extern "C" {
CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT prompt, UINT type, UINT help);
void MS_ABI impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(
    CString* text, UINT id, const wchar_t* argument);
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ();
}

namespace {
// Identifiers of afxres.h.
constexpr UINT filePrintDirect = 0xe108;         // ID_FILE_PRINT_DIRECT
constexpr UINT previewBar = 0xe802;              // AFX_IDW_PREVIEW_BAR
constexpr UINT previewTemplate = 30723;          // AFX_IDD_PREVIEW_TOOLBAR
constexpr UINT printingTemplate = 30722;         // AFX_IDD_PRINTDLG
constexpr UINT documentText = 201, printerText = 202, portText = 203, pageText = 204;   // AFX_IDC_PRINT_*
constexpr UINT idleMessage = 0xe001;             // AFX_IDS_IDLEMESSAGE
constexpr UINT onPort = 0xf040, pageNumber = 0xf043, defaultExtension = 0xf045, defaultFile = 0xf046,
               fileFilter = 0xf047, fileCaption = 0xf048, toFile = 0xf049;               // AFX_IDS_PRINT*
constexpr UINT cannotStartPrinting = 0xf106;     // AFX_IDP_FAILED_TO_START_PRINT
constexpr UINT commandFailed = 0xf109;           // AFX_IDP_COMMAND_FAILURE
constexpr UINT setMessageString = 0x362, idleUpdate = 0x363;   // WM_SETMESSAGESTRING, WM_IDLEUPDATECMDUI

// Shows the progress of a print job. The main window cannot be used meanwhile.
class PrintingDialog final : public CDialog {
public:
    explicit PrintingDialog(HWND mainWindow) : mainWindow_(mainWindow) {
        cancelled = false;
        if (mainWindow_) ::EnableWindow(mainWindow_, FALSE);
        CDialog::Create(printingTemplate, CWnd::FromHandle(mainWindow_));
    }
    // The main window can be used again before the dialog goes. Otherwise
    // Windows would activate another program.
    ~PrintingDialog() override {
        EnableMainWindow();
        if (m_hWnd) DestroyWindow();
    }
    void EnableMainWindow() {
        if (mainWindow_) ::EnableWindow(mainWindow_, TRUE);
        mainWindow_ = nullptr;
    }
    void SetText(UINT control, LPCWSTR text) {
        if (m_hWnd) ::SetDlgItemTextW(m_hWnd, control, text);
    }

    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        CenterWindow(nullptr);
        return TRUE;
    }
    void OnCancel() override {
        cancelled = true;
        EnableMainWindow();
        DestroyWindow();
    }

    // Called by GDI and after each page, so that the user can cancel the job.
    static BOOL CALLBACK Continue(HDC, int) {
        MSG message;
        while (!cancelled && ::PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE)) {
            if (!AfxGetThread()->PumpMessage()) {
                ::PostQuitMessage(static_cast<int>(message.wParam));
                return FALSE;
            }
        }
        return !cancelled;
    }
    static thread_local bool cancelled;

private:
    HWND mainWindow_;
};
thread_local bool PrintingDialog::cancelled = false;

CString LoadText(UINT id) {
    CString text;
    text.LoadString(id);
    return text;
}

CString WindowText(HWND window) {
    std::wstring text(::GetWindowTextLengthW(window) + 1, L'\0');
    ::GetWindowTextW(window, text.data(), static_cast<int>(text.size()));
    return CString(text.c_str());
}

CString FormatText(UINT id, const CString& argument) {
    CString text;
    impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(
        &text, id, argument.GetString());
    return text;
}

// The options of a program that was started to print one document.
void ApplyCommandLine(CPrintInfo& info) {
    const MSG* message = CWnd::GetCurrentMessage();
    if (!message || LOWORD(message->wParam) != filePrintDirect) return;
    info.m_bDirect = TRUE;
    auto* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    const auto* options = app ? app->m_pCmdInfo : nullptr;
    if (options && options->m_nShellCommand == CCommandLineInfo::FilePrintTo) {
        info.m_pPD->m_pd.hDC = ::CreateDCW(options->m_strDriverName.GetString(), options->m_strPrinterName.GetString(),
                                           options->m_strPortName.GetString(), nullptr);
    }
}

// Asks for the file that takes the output instead of the printer.
bool AskOutputFile(CString& path, CString& title) {
    const CString extension = LoadText(defaultExtension), name = LoadText(defaultFile);
    const CString filter = LoadText(fileFilter), caption = LoadText(fileCaption);
    CFileDialog dialog(FALSE, extension.GetString(), name.GetString(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
                       filter.GetString());
    dialog.GetOFN().lpstrTitle = caption.GetString();
    if (dialog.DoModal() != IDOK) return false;
    path = dialog.GetPathName();
    title = dialog.GetFileTitle();
    return true;
}

UINT Clamp(UINT page, const PRINTDLGW& options) {
    return std::max<UINT>(options.nMinPage, std::min<UINT>(page, options.nMaxPage));
}

// The attribute state is reset by StartPage, so a page is prepared twice: first
// to learn if there is a page at all, then to draw it.
bool PrintPages(CView& view, CDC& dc, CPrintInfo& info, PrintingDialog& dialog) {
    const PRINTDLGW& options = info.m_pPD->m_pd;
    UINT last = Clamp(options.nToPage, options);
    info.m_nCurPage = Clamp(options.nFromPage, options);
    const int step = last >= info.m_nCurPage ? 1 : -1;
    const CString format = LoadText(pageNumber);
    for (;; info.m_nCurPage += step) {
        if (step > 0 ? info.m_nCurPage > last : info.m_nCurPage < last || info.m_nCurPage > options.nMaxPage) return true;
        view.OnPrepareDC(&dc, &info);
        if (!info.m_bContinuePrinting) return true;

        CString text;
        text.Format(format.GetString(), info.m_nCurPage);
        dialog.SetText(pageText, text.GetString());
        info.m_rectDraw.SetRect(0, 0, ::GetDeviceCaps(dc.m_hAttribDC, HORZRES), ::GetDeviceCaps(dc.m_hAttribDC, VERTRES));
        ::DPtoLP(dc.m_hAttribDC, reinterpret_cast<POINT*>(&info.m_rectDraw), 2);

        if (::StartPage(dc.m_hDC) < 0) return false;
        view.OnPrepareDC(&dc, &info);
        view.OnPrint(&dc, &info);
        ::EndPage(dc.m_hDC);
        if (!PrintingDialog::Continue(dc.m_hDC, 0)) return false;
        // The view may learn the number of pages while it prints.
        if (step > 0) last = std::min<UINT>(last, options.nMaxPage);
    }
}

// Runs the job after the view has prepared it. Returns false if it could not start.
bool RunPrintJob(CView& view, CDC& dc, CPrintInfo& info, PrintingDialog& dialog, const CString& outputFile, const CString& port) {
    CString title;
    if (CDocument* document = view.GetDocument()) title = document->GetTitle();
    else if (CFrameWnd* frame = view.GetParentFrame()) title = WindowText(frame->m_hWnd);

    dialog.SetText(documentText, title.GetString());
    dialog.SetText(printerText, info.m_pPD->GetDeviceName().GetString());
    dialog.SetText(portText, port.GetString());
    if (dialog.m_hWnd) {
        dialog.ShowWindow(SW_SHOW);
        ::UpdateWindow(dialog.m_hWnd);
    }

    DOCINFOW job{sizeof(job)};
    job.lpszDocName = title.GetString();
    if (!outputFile.IsEmpty()) job.lpszOutput = outputFile.GetString();
    info.m_nJobNumber = ::StartDocW(dc.m_hDC, &job);
    if (info.m_nJobNumber == SP_ERROR) return false;

    // A job that an exception interrupts must not reach the printer.
    struct Job {
        HDC dc;
        bool complete = false;
        ~Job() {
            if (complete) ::EndDoc(dc);
            else ::AbortDoc(dc);
        }
    } started{dc.m_hDC};
    started.complete = PrintPages(view, dc, info, dialog);
    return true;
}
}

// Symbol: ?OnFilePrint@CView@@IEAAXXZ
extern "C" void MS_ABI impl__OnFilePrint_CView__IEAAXXZ(CView* view) {
    CPrintInfo info;
    ApplyCommandLine(info);
    if (!view->OnPreparePrinting(&info)) return;

    CString outputFile, port;
    if (info.m_pPD->m_pd.Flags & PD_PRINTTOFILE) {
        CString fileTitle;
        if (!AskOutputFile(outputFile, fileTitle)) return;
        port = FormatText(toFile, fileTitle);
    } else {
        port = FormatText(onPort, info.m_pPD->GetPortName());
    }

    CDC dc;
    // The print dialog in the print information owns the printer DC.
    struct Detach {
        CDC& dc;
        ~Detach() { dc.Detach(); }
    } detach{dc};
    dc.Attach(info.m_pPD->m_pd.hDC);
    dc.m_bPrinting = TRUE;
    view->OnBeginPrinting(&dc, &info);
    ::SetAbortProc(dc.m_hDC, &PrintingDialog::Continue);
    bool started;
    {
        CWnd* main = AfxGetMainWnd();
        PrintingDialog dialog(main ? main->m_hWnd : nullptr);
        started = RunPrintJob(*view, dc, info, dialog, outputFile, port);
        dialog.EnableMainWindow();
        view->OnEndPrinting(&dc, &info);
    }
    if (!started) impl__AfxMessageBox__YAHIII_Z(cannotStartPrinting, MB_OK, static_cast<UINT>(-1));
}

namespace {
BOOL ShowPreview(CView& view, UINT toolBarTemplate, CView* printed, CRuntimeClass* previewClass, CPrintPreviewState* state) {
    CFrameWnd* frame = view.GetParentFrame();
    if (!frame || !previewClass || !state) return FALSE;
    auto* created = previewClass->CreateObject();
    if (!created) return FALSE;
    if (!created->IsKindOf(impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ())) {
        delete created;
        return FALSE;
    }
    auto* preview = static_cast<CPreviewView*>(created);

    frame->OnSetPreviewMode(TRUE, state);
    auto toolBar = std::make_unique<CDialogBar>();
    if (!toolBar->Create(frame, toolBarTemplate, CBRS_TOP, previewBar)) {
        frame->OnSetPreviewMode(FALSE, state);
        delete preview;
        return FALSE;
    }
    toolBar->m_bAutoDelete = TRUE;
    preview->m_pToolBar = toolBar.release();

    CCreateContext context{};
    context.m_pCurrentDoc = view.GetDocument();
    context.m_pCurrentFrame = frame;
    context.m_pLastView = &view;
    CDialogBar* bar = preview->m_pToolBar;
    // A view that cannot be created deletes itself. The state still belongs to the caller then.
    if (!preview->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE | WS_BORDER, RECT{}, frame,
                         AFX_IDW_PANE_FIRST, &context)) {
        frame->OnSetPreviewMode(FALSE, state);
        bar->DestroyWindow();
        return FALSE;
    }
    preview->m_pPreviewState = state;
    CView* active = state->pViewActiveOld = frame->GetActiveView();
    if (active) active->OnActivateView(FALSE, active, active);

    BOOL ready = FALSE;
    try {
        ready = preview->SetPrintView(printed);
    } catch (...) {
        preview->OnPreviewClose();   // otherwise the frame would stay without its menu
        throw;
    }
    if (!ready) {
        // The view has told the user the reason, so this is no failure.
        preview->OnPreviewClose();
        return TRUE;
    }
    frame->SetActiveView(preview);
    bar->SendMessageW(idleUpdate, TRUE, 0);
    frame->RecalcLayout();
    ::UpdateWindow(frame->m_hWnd);
    return TRUE;
}
}

// Symbol: ?OnFilePrintPreview@CView@@IEAAXXZ
extern "C" void MS_ABI impl__OnFilePrintPreview_CView__IEAAXXZ(CView* view) {
    // The preview view owns the state from here on, unless it cannot start.
    auto state = std::make_unique<CPrintPreviewState>();
    if (ShowPreview(*view, previewTemplate, view, impl__GetThisClass_CPreviewView__SAPEAUCRuntimeClass__XZ(), state.get()))
        state.release();
    else
        impl__AfxMessageBox__YAHIII_Z(commandFailed, MB_OK, static_cast<UINT>(-1));
}

// Symbol: ?DoPrintPreview@CView@@QEAAHIPEAV1@PEAUCRuntimeClass@@PEAUCPrintPreviewState@@@Z
extern "C" int MS_ABI impl__DoPrintPreview_CView__QEAAHIPEAV1_PEAUCRuntimeClass__PEAUCPrintPreviewState___Z(
    CView* self, UINT toolBarTemplate, CView* printed, CRuntimeClass* previewClass, CPrintPreviewState* state) {
    return self ? ShowPreview(*self, toolBarTemplate, printed, previewClass, state) : FALSE;
}

void CView::OnEndPrintPreview(CDC* dc, void* info, POINT, CPreviewView* preview) {
    if (preview->m_pPrintView) preview->m_pPrintView->OnEndPrinting(dc, info);
    CFrameWnd* frame = preview->GetParentFrame();
    if (!frame) return;
    CView* previous = nullptr;
    if (CPrintPreviewState* state = preview->m_pPreviewState) {
        frame->OnSetPreviewMode(FALSE, state);
        previous = state->pViewActiveOld;
    }
    frame->SetActiveView(previous);
    preview->DestroyWindow();   // deletes the view
    frame->RecalcLayout();
    frame->SendMessageW(setMessageString, idleMessage, 0);
    ::UpdateWindow(frame->m_hWnd);
}
// Symbol: ?OnEndPrintPreview@CView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@UtagPOINT@@PEAVCPreviewView@@@Z
extern "C" void MS_ABI impl__OnEndPrintPreview_CView__MEAAXPEAVCDC__PEAUCPrintInfo__UtagPOINT__PEAVCPreviewView___Z(
    CView* self, CDC* dc, void* info, POINT point, CPreviewView* preview) {
    self->CView::OnEndPrintPreview(dc, info, point, preview);
}
