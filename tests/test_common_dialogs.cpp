// Independent x64 MFC SDK client. Exercise the DLL through its import library,
// including the client's own vtables, CString return slots and COM interfaces.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxdlgs.h>
#include <afxtaskdialog.h>
#include <cstdio>

namespace {
int failures;
void Check(bool ok, const char* text) {
    if (!ok) {
        std::fprintf(stderr, "FAILED %s\n", text);
        ++failures;
    }
}

struct FileProbe : CFileDialog {
    FileProbe() : CFileDialog(TRUE, L"txt", L"example.txt", OFN_FILEMUSTEXIST,
                              L"Text|*.txt|All|*.*||", nullptr, 0, TRUE) {}
    int order = 0;
    int notifications = 0;
    UINT filter = 0;
    bool veto = true;
    void UpdateOFNFromShellDialog() override { order = order * 10 + 1; }
    BOOL OnFileNameOK() override { order = order * 10 + 2; return veto; }
    void OnFileNameChange() override { notifications |= 1; }
    void OnFolderChange() override { notifications |= 2; }
    void OnTypeChange() override { filter = GetOFN().nFilterIndex; }
    void OnButtonClicked(DWORD id) override { if (id == 41) notifications |= 4; }
    void OnCheckButtonToggled(DWORD id, BOOL checked) override {
        if (id == 42 && checked) notifications |= 8;
    }
    void OnControlActivating(DWORD id) override { if (id == 43) notifications |= 16; }
    void OnItemSelected(DWORD id, DWORD item) override {
        if (id == 44 && item == 45) notifications |= 32;
    }
    UINT OnShareViolation(const wchar_t* path) override {
        if (path && *path) notifications |= 64;
        return FDESVR_REFUSE;
    }
    IFileDialogEvents* Events() {
        return reinterpret_cast<IFileDialogEvents*>(GetInterface(&__uuidof(IFileDialogEvents)));
    }
};

void ClassicDialog() {
    CFileDialog first(TRUE, nullptr, L"C:\\logs\\today.txt", OFN_ALLOWMULTISELECT, nullptr, nullptr, 0, FALSE);
    CFileDialog second(FALSE, nullptr, nullptr, 0, nullptr, nullptr, sizeof(OPENFILENAMEW) + 32, FALSE);
    OPENFILENAMEW& ofn = first.GetOFN();
    ofn.lpstrTitle = L"First";
    const CFileDialog& same = first;
    Check(&same.GetOFN() == &ofn && &second.GetOFN() != &ofn && same.GetOFN().lpstrTitle == ofn.lpstrTitle,
          "GetOFN returns independent, persistent records");
    Check(second.GetOFN().lStructSize == sizeof(OPENFILENAMEW) + 32, "custom OPENFILENAME size");
    Check(!first.GetIFileOpenDialog() && !first.GetResult() && !first.GetResults(), "classic dialog has no shell");
    Check(first.MakeProminent(7) == E_NOTIMPL, "classic customization");
    first.SetTemplate(MAKEINTRESOURCEW(17), MAKEINTRESOURCEW(18));
    Check(ofn.lpTemplateName == MAKEINTRESOURCEW(18) && (ofn.Flags & OFN_ENABLETEMPLATE), "Explorer template");
    ofn.Flags &= ~OFN_EXPLORER;
    first.SetTemplate(MAKEINTRESOURCEW(17), MAKEINTRESOURCEW(18));
    Check(ofn.lpTemplateName == MAKEINTRESOURCEW(17), "legacy template");
    ofn.Flags |= OFN_EXPLORER;
    Check(first.GetFileName().IsEmpty() && first.GetFileExt().IsEmpty(), "no selected file yet");
    wcscpy_s(ofn.lpstrFileTitle, ofn.nMaxFileTitle, L"today.txt");
    ofn.nFileOffset = 8;
    ofn.nFileExtension = 14;
    Check(first.GetPathName() == L"C:\\logs\\today.txt" && first.GetFileName() == L"today.txt" &&
          first.GetFileTitle() == L"today" && first.GetFileExt() == L"txt", "path getters and CString return ABI");

    wcscpy_s(ofn.lpstrFileTitle, ofn.nMaxFileTitle, L"other.ini");
    Check(first.GetFileName() == L"other.ini" && first.GetFileExt() == L"txt", "independent OFN title and extension");
    wchar_t legacy[] = L"C:\\logs first.txt second.log";
    ofn.lpstrFile = legacy;
    ofn.nMaxFile = _countof(legacy);
    ofn.Flags &= ~OFN_EXPLORER;
    POSITION old = first.GetStartPosition();
    Check(first.GetNextPathName(old) == L"C:\\logs\\first.txt" && old, "legacy first file");
    Check(first.GetNextPathName(old) == L"C:\\logs\\second.log" && !old, "legacy last file");
    ofn.Flags |= OFN_EXPLORER;

    wchar_t files[] = L"C:\\logs\0first.txt\0second.log\0";
    ofn.lpstrFile = files;
    ofn.nMaxFile = _countof(files);
    ofn.nFileOffset = 8;
    POSITION pos = first.GetStartPosition();
    Check(first.GetNextPathName(pos) == L"C:\\logs\\first.txt" && pos, "first multi-select path");
    Check(first.GetNextPathName(pos) == L"C:\\logs\\second.log" && !pos, "last multi-select path");
}

void ShellDialog() {
    FileProbe probe;
    IFileOpenDialog* open = probe.GetIFileOpenDialog();
    Check(open && !probe.GetIFileSaveDialog(), "open interface");
    if (!open) return;
    auto& ofn = probe.GetOFN();
    Check(ofn.lpstrFilter && !wcscmp(ofn.lpstrFilter, L"Text") && !wcscmp(ofn.lpstrFilter + 5, L"*.txt"),
          "filter delimiter conversion");
    ofn.nFilterIndex = 2;
    ofn.Flags |= OFN_ALLOWMULTISELECT;
    probe.ApplyOFNToShellDialog();
    probe.ApplyOFNToShellDialog();
    FILEOPENDIALOGOPTIONS options = 0;
    Check(SUCCEEDED(open->GetOptions(&options)) && (options & FOS_ALLOWMULTISELECT) &&
          (options & FOS_FILEMUSTEXIST), "shell dialog options");
    UINT index = 0;
    Check(SUCCEEDED(open->GetFileTypeIndex(&index)) && index == 2, "shell filter index on repeated apply");
    wchar_t* text = nullptr;
    Check(SUCCEEDED(open->GetFileName(&text)) && text && !wcscmp(text, L"example.txt"), "shell file name");
    CoTaskMemFree(text);

    auto* custom = probe.GetIFileDialogCustomize();
    BOOL checked = FALSE;
    Check(custom && SUCCEEDED(probe.AddCheckButton(42, CString(L"Extra"), TRUE)) &&
          SUCCEEDED(custom->GetCheckButtonState(42, &checked)) && checked, "controls reach shell");
    if (custom) {
        Check(SUCCEEDED(custom->SetCheckButtonState(42, FALSE)) &&
              SUCCEEDED(probe.GetCheckButtonState(42, checked)) && !checked, "shell updates reach MFC");
        custom->Release();
    }

    auto* events = probe.Events();
    IFileDialogControlEvents* controls = nullptr;
    Check(events && SUCCEEDED(events->QueryInterface(IID_PPV_ARGS(&controls))), "file and control event maps");
    if (events && controls) {
        Check(events->OnFileOk(open) == S_FALSE && probe.order == 12, "update before file veto");
        probe.veto = false;
        Check(events->OnFileOk(open) == S_OK && probe.order == 1212, "file accepted");
        events->OnSelectionChange(open);
        events->OnFolderChange(open);
        ofn.nFilterIndex = 0;
        events->OnTypeChange(open);
        Check(probe.filter == 2, "filter index available during notification");
        controls->OnButtonClicked(nullptr, 41);
        controls->OnCheckButtonToggled(nullptr, 42, TRUE);
        controls->OnControlActivating(nullptr, 43);
        controls->OnItemSelected(nullptr, 44, 45);
        wchar_t directory[MAX_PATH];
        GetWindowsDirectoryW(directory, MAX_PATH);
        IShellItem* item = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(directory, nullptr, IID_PPV_ARGS(&item)))) {
            FDE_SHAREVIOLATION_RESPONSE response = FDESVR_DEFAULT;
            Check(events->OnShareViolation(open, item, &response) == S_OK && response == FDESVR_REFUSE,
                  "share violation response");
            item->Release();
        }
        Check(probe.notifications == 127, "file and control notification dispatch");
        controls->Release();
    }
    open->Release();

    CFileDialog save(FALSE);
    IFileSaveDialog* saveInterface = save.GetIFileSaveDialog();
    Check(saveInterface && !save.GetIFileOpenDialog(), "save interface");
    if (saveInterface) saveInterface->Release();
    CFolderPickerDialog folders(nullptr, 0, nullptr, 0, TRUE);
    Check(folders.IsKindOf(RUNTIME_CLASS(CFileDialog)) && folders.IsKindOf(RUNTIME_CLASS(CCommonDialog)) &&
          folders.IsKindOf(RUNTIME_CLASS(CDialog)), "folder picker runtime-class chain");
    folders.ApplyOFNToShellDialog();
    auto* picker = folders.GetIFileOpenDialog();
    Check(picker && SUCCEEDED(picker->GetOptions(&options)) && (options & FOS_PICKFOLDERS) &&
          !(options & FOS_FORCEFILESYSTEM), "non-file-system folders");
    if (picker) picker->Release();
}

struct SetupProbe : CPrintDialog {
    SetupProbe() : CPrintDialog(FALSE, PD_PAGENUMS) {}
    using CPrintDialog::AttachOnSetup;
};

void PrintState() {
    SetupProbe dialog;
    auto& pd = dialog.m_pd;
    Check(pd.lStructSize == sizeof(pd) && (pd.Flags & PD_RETURNDC), "print dialog record");
    Check(pd.lpfnPrintHook && pd.lpfnSetupHook, "print and setup hooks");
    pd.nFromPage = 7;
    pd.nToPage = 11;
    pd.nCopies = 3;
    Check(dialog.GetFromPage() == 7 && dialog.GetToPage() == 11 && dialog.GetCopies() == 3,
          "ranges and copy count read the SDK record");
    CPrintDialog* setup = dialog.AttachOnSetup();
    Check(setup && setup != &dialog && &setup->m_pd == &pd, "setup dialog shares PRINTDLG");
    delete setup;
    pd.hDevMode = GlobalAlloc(GHND, sizeof(DEVMODEW));
    Check(pd.hDevMode != nullptr, "printer settings allocated");
    if (pd.hDevMode) {
        auto* mode = static_cast<DEVMODEW*>(GlobalLock(pd.hDevMode));
        mode->dmSize = sizeof(*mode);
        mode->dmCopies = 5;
        GlobalUnlock(pd.hDevMode);
        pd.Flags |= PD_USEDEVMODECOPIES;
        Check(dialog.GetCopies() == 5, "driver copy count");
        Check(dialog.GetDevMode() == mode, "printer settings lock");
        while (GlobalUnlock(pd.hDevMode)) {}
        GlobalFree(pd.hDevMode);
        pd.hDevMode = nullptr;
    }
    HDC owned = CreateCompatibleDC(nullptr);
    {
        CPrintInfo info;
        Check(info.m_pPD && info.m_bContinuePrinting && info.m_nCurPage == 1,
              "print info initialized for page one");
        Check(info.GetMinPage() == 1 && info.GetMaxPage() == 0xffff, "unbounded page range");
        info.SetMaxPage(19);
        Check(info.m_pPD->m_pd.nMaxPage == 19, "print info limits share the dialog record");
        info.m_pPD->m_pd.hDC = owned;
    }
    Check(owned && !GetCurrentObject(owned, OBJ_BITMAP), "print info released its printer DC");
}

struct PrintProbe : CPrintDialogEx {
    int order = 0;
    void PreInitDialog() override { order = order * 10 + 1; }
    BOOL OnInitDialog() override { order = order * 10 + 2; return TRUE; }
};

void PrintDialogEvents() {
    PrintProbe probe;
    Check(probe.m_pdex.lStructSize == sizeof(PRINTDLGEXW) &&
          probe.m_pdex.nStartPage == START_PAGE_GENERAL, "print parameter block");
    Check(probe.HandleInitDialog(0, 0) && probe.order == 12, "print initialization overrides");
    auto* callback = static_cast<IPrintDialogCallback*>(&probe);
    IObjectWithSite* site = nullptr;
    Check(callback->QueryInterface(IID_PPV_ARGS(&site)) == S_OK &&
          site == static_cast<IObjectWithSite*>(&probe), "print callback interface adjustment");
    if (site) {
        IUnknown* retrieved = nullptr;
        Check(site->GetSite(IID_PPV_ARGS(&retrieved)) == E_FAIL && !retrieved, "initial print site");
        Check(SUCCEEDED(site->SetSite(callback)) && SUCCEEDED(site->GetSite(IID_PPV_ARGS(&retrieved))) &&
              retrieved == callback, "print site round trip");
        if (retrieved) retrieved->Release();
        site->SetSite(nullptr);
        site->Release();
    }
    HWND window = CreateWindowW(L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, nullptr, nullptr);
    LRESULT result = -1;
    Check(callback->HandleMessage(window, WM_INITDIALOG, 0, 0, &result) == S_FALSE &&
          result == TRUE && probe.order == 1212, "print callback message map");
    probe.PostModal();
    DestroyWindow(window);
    const wchar_t names[] = L"driver\0device\0port";
    HGLOBAL data = GlobalAlloc(GMEM_MOVEABLE, sizeof(DEVNAMES) + sizeof(names));
    auto* dev = static_cast<DEVNAMES*>(GlobalLock(data));
    if (dev) {
        dev->wDriverOffset = sizeof(DEVNAMES) / sizeof(wchar_t);
        dev->wDeviceOffset = dev->wDriverOffset + 7;
        dev->wOutputOffset = dev->wDeviceOffset + 7;
        memcpy(dev + 1, names, sizeof(names));
        GlobalUnlock(data);
        probe.m_pdex.hDevNames = data;
        Check(probe.GetDeviceName() == L"device" && probe.GetDriverName() == L"driver" &&
              probe.GetPortName() == L"port", "wide DEVNAMES offsets");
        probe.m_pdex.hDevNames = nullptr;
    } else {
        Check(false, "DEVNAMES buffer");
    }
    GlobalFree(data);
}

struct TaskProbe : CTaskDialog {
    TaskProbe() : CTaskDialog(L"content", L"instruction", L"title", TDCBF_OK_BUTTON,
                              TDF_SHOW_PROGRESS_BAR, L"footer") {}
    using CTaskDialog::ClickCommandControl;
    using CTaskDialog::ClickRadioButton;
    int events = 0;
    HRESULT OnCreate() override { events |= 1; return S_OK; }
    HRESULT OnInit() override { events |= 2; return S_OK; }
    HRESULT OnDestroy() override { events |= 4; return S_OK; }
    HRESULT OnCommandControlClick(int id) override { if (id == 71) events |= 8; return S_FALSE; }
    HRESULT OnRadioButtonClick(int id) override { if (id == 72) events |= 16; return S_OK; }
    HRESULT OnVerificationCheckboxClick(BOOL flag) override { if (flag) events |= 32; return S_OK; }
    HRESULT OnTimer(long time) override { if (time == 321) events |= 64; return S_FALSE; }
    HRESULT OnHyperlinkClick(const CString& href) override { if (href == L"link") events |= 128; return S_OK; }
    HRESULT OnExpandButtonClick(BOOL expand) override { if (expand) events |= 256; return S_OK; }
    HRESULT OnNavigatePage() override { events |= 512; return S_OK; }
};

int messages;
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == TDM_CLICK_BUTTON && w == 71) messages |= 1;
    if (msg == TDM_CLICK_RADIO_BUTTON && w == 72) messages |= 2;
    if (msg == TDM_ENABLE_BUTTON && w == 71 && !l) messages |= 4;
    if (msg == TDM_SET_BUTTON_ELEVATION_REQUIRED_STATE && w == 71 && l) messages |= 8;
    if (msg == TDM_SET_PROGRESS_BAR_RANGE && l == MAKELPARAM(2, 200)) messages |= 16;
    if (msg == TDM_SET_PROGRESS_BAR_POS && w == 30) messages |= 32;
    if (msg == TDM_SET_ELEMENT_TEXT && w == TDE_CONTENT && !wcscmp(reinterpret_cast<LPCWSTR>(l), L"updated"))
        messages |= 64;
    return DefWindowProcW(hwnd, msg, w, l);
}

void TaskDialogEvents() {
    WNDCLASSW cls{};
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpfnWndProc = WindowProc;
    cls.lpszClassName = L"OpenMFCTaskDialogProbe";
    RegisterClassW(&cls);
    HWND hwnd = CreateWindowW(cls.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, cls.hInstance, nullptr);
    Check(hwnd != nullptr, "message-only test window");
    TaskProbe probe;
    probe.AddCommandControl(71, L"command", FALSE, TRUE);
    probe.AddRadioButton(72, L"radio", TRUE);
    probe.SetDefaultCommandControl(71);
    probe.SetDefaultRadioButton(72);
    probe.SetProgressBarRange(2, 200);
    probe.SetProgressBarPosition(30);
    Check(!probe.IsCommandControlEnabled(71) && probe.IsRadioButtonEnabled(72), "button state");
    using ConfigFn = void (*)(CTaskDialog*, TASKDIALOGCONFIG&);
    HMODULE dll = GetModuleHandleW(L"openmfc.dll");
    if (!dll) dll = GetModuleHandleW(L"mfc140u.dll");
    auto fill = reinterpret_cast<ConfigFn>(GetProcAddress(dll, MAKEINTRESOURCEA(4500)));
    auto freeConfig = reinterpret_cast<ConfigFn>(GetProcAddress(dll, MAKEINTRESOURCEA(4713)));
    Check(fill && freeConfig, "task configuration exports");
    if (fill && freeConfig) {
        TASKDIALOGCONFIG config{};
        fill(&probe, config);
        Check(config.cButtons == 1 && config.cRadioButtons == 1 && config.nDefaultButton == 71 &&
              config.nDefaultRadioButton == 72 && !wcscmp(config.pRadioButtons[0].pszButtonText, L"radio"),
              "task configuration arrays and defaults");
        Check(config.pfCallback && config.lpCallbackData == reinterpret_cast<LONG_PTR>(&probe), "callback identity");
        if (config.pfCallback) {
            auto send = [&](UINT msg, WPARAM wp = 0, LPARAM lp = 0) {
                return config.pfCallback(hwnd, msg, wp, lp, config.lpCallbackData);
            };
            send(TDN_DIALOG_CONSTRUCTED);
            send(TDN_CREATED);
            probe.ClickCommandControl(71);
            probe.ClickRadioButton(72);
            probe.SetContent(L"updated");
            Check(messages == 127, "initial options and live window messages");
            Check(send(TDN_BUTTON_CLICKED, 71) == S_FALSE, "button veto");
            send(TDN_RADIO_BUTTON_CLICKED, 72);
            send(TDN_VERIFICATION_CLICKED, TRUE);
            send(TDN_HYPERLINK_CLICKED, 0, reinterpret_cast<LPARAM>(L"link"));
            send(TDN_EXPANDO_BUTTON_CLICKED, TRUE);
            Check(send(TDN_TIMER, 321) == S_FALSE, "timer return code");
            send(TDN_NAVIGATED);
            Check(probe.GetSelectedCommandControlID() == 71 && probe.GetSelectedRadioButtonID() == 72 &&
                  probe.GetVerificationCheckboxState() && probe.GetOptions() == TDF_SHOW_PROGRESS_BAR,
                  "task callback state and creation options");
            send(TDN_DESTROYED);
            Check(probe.events == 1023, "task callback dispatch");
            messages = 0;
            probe.ClickCommandControl(71);
            Check(!messages, "window detached on destroy");
        }
        freeConfig(&probe, config);
    }
    DestroyWindow(hwnd);
}
}

int main() {
    ClassicDialog();
    ShellDialog();
    PrintState();
    PrintDialogEvents();
    TaskDialogEvents();
    std::printf("Common dialog failures: %d\n", failures);
    return failures != 0;
}
