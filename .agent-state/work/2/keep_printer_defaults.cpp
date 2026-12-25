// The printer of the application. It passes without a printer as well.
#include <afxwin.h>
#include <afxext.h>
#include <afxdlgs.h>
#include <cstdio>
#include <cstring>

#define CHECK(condition) do { ++checks; if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

namespace printer_defaults {
int checks, failures;

struct Application : CWinApp {
    using CWinApp::m_hDevMode;
    using CWinApp::m_hDevNames;
    using CWinApp::UpdatePrinterSelection;
};

CString Device(HGLOBAL names) {
    auto* data = names ? static_cast<const DEVNAMES*>(::GlobalLock(names)) : nullptr;
    if (!data) return CString();
    const CString device = reinterpret_cast<LPCWSTR>(data) + data->wDeviceOffset;
    ::GlobalUnlock(names);
    return device;
}

short Copies(HGLOBAL mode, short change = 0) {
    auto* data = static_cast<DEVMODE*>(::GlobalLock(mode));
    if (change) data->dmCopies = change;
    const short copies = data->dmCopies;
    ::GlobalUnlock(mode);
    return copies;
}

// A printer that the user chose, not the default one.
HGLOBAL Chosen(LPCWSTR device) {
    const LPCWSTR texts[] = {L"winspool", device, L"NUL:"};
    const WORD start = sizeof(DEVNAMES) / sizeof(WCHAR);
    HGLOBAL names = ::GlobalAlloc(GHND, (start + 200) * sizeof(WCHAR));
    auto* data = static_cast<DEVNAMES*>(::GlobalLock(names));
    WORD* offsets[] = {&data->wDriverOffset, &data->wDeviceOffset, &data->wOutputOffset};
    WORD position = start;
    for (int i = 0; i < 3; ++i) {
        *offsets[i] = position;
        wcscpy_s(reinterpret_cast<LPWSTR>(data) + position, 60, texts[i]);
        position = static_cast<WORD>(position + wcslen(texts[i]) + 1);
    }
    ::GlobalUnlock(names);
    return names;
}

struct Dialog : CPrintDialog {
    explicit Dialog(INT_PTR answer) : CPrintDialog(FALSE), result(answer) {}
    INT_PTR DoModal() override {
        device = Device(m_pd.hDevNames);
        return result;
    }
    CString device;
    INT_PTR result;
};

struct View : CView {
    void OnDraw(CDC*) override {}
    using CView::DoPreparePrinting;
};
}
using namespace printer_defaults;

Application application;

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    PRINTDLG system{};
    system.lStructSize = sizeof(system);
    system.Flags = PD_RETURNDEFAULT;
    const BOOL installed = ::PrintDlg(&system) && system.hDevNames;
    const CString device = Device(system.hDevNames);

    PRINTDLG defaults{};
    defaults.lStructSize = sizeof(defaults);
    CHECK(!application.m_hDevNames && application.GetPrinterDeviceDefaults(&defaults) == installed);
    CHECK(Device(defaults.hDevNames) == device && defaults.hDevNames == application.m_hDevNames && defaults.hDevMode == application.m_hDevMode);
    if (installed) {
        // The settings of the program stay as long as the default printer does.
        const HGLOBAL names = application.m_hDevNames;
        if (application.m_hDevMode) {
            Copies(application.m_hDevMode, 7);
            CHECK(application.GetPrinterDeviceDefaults(&defaults) && Copies(defaults.hDevMode) == 7);
        }
        application.UpdatePrinterSelection(FALSE);
        CHECK(application.m_hDevNames == names);
        application.DevModeChange(const_cast<LPTSTR>(L"Another printer"));
        CHECK(!application.m_hDevMode || Copies(application.m_hDevMode) == 7);
        application.UpdatePrinterSelection(TRUE);
        CHECK(Device(application.m_hDevNames) == device && (!application.m_hDevMode || Copies(application.m_hDevMode) != 7));

        View* view = new View;
        CPrintInfo info;
        info.m_bPreview = TRUE;
        CHECK(view->DoPreparePrinting(&info) && info.m_pPD->m_pd.hDC);
        if (info.m_pPD->m_pd.hDC) ::DeleteDC(info.m_pPD->m_pd.hDC);
        info.m_pPD->m_pd.hDC = nullptr;
        delete view;
    }

    // A chosen printer is not replaced by the default printer.
    const HGLOBAL chosen = Chosen(L"No such printer");
    application.SelectPrinter(chosen, nullptr);
    CHECK(application.m_hDevNames == chosen && !application.m_hDevMode);
    CHECK(application.GetPrinterDeviceDefaults(&defaults) && defaults.hDevNames == chosen && !defaults.hDevMode);
    CDC dc;
    CHECK(!application.CreatePrinterDC(dc) && !dc.m_hDC);
    {
        Dialog dialog(IDCANCEL);
        CHECK(application.DoPrintDialog(&dialog) == IDCANCEL && dialog.device == L"No such printer" && application.m_hDevNames == chosen);
    }
    application.UpdatePrinterSelection(TRUE);
    CHECK(Device(application.m_hDevNames) == device && !application.m_hDevNames == !installed);
    application.SelectPrinter(nullptr, nullptr);
    CHECK(!application.m_hDevNames && !application.m_hDevMode && !application.CreatePrinterDC(dc));
    {
        Dialog dialog(IDOK);
        CHECK(application.DoPrintDialog(&dialog) == IDOK && dialog.device == device);
    }
    application.DevModeChange(nullptr);
    if (system.hDevNames) ::GlobalFree(system.hDevNames);
    if (system.hDevMode) ::GlobalFree(system.hDevMode);
    std::printf("printer defaults: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
