// CPrintDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/OleDocObjectPrintingSupport.h"
#include "detail/WindowActivationSupport.h"
#include "detail/WindowMessageSupport.h"

using namespace openmfc::detail::oledocobjectprinting;
// Use the retail image over the existing 0x80-byte dialog tail. The legacy
// named members in afxwin.h are not the ABI layout and must not be accessed.
static_assert(sizeof(CDialog) == 0x130 && sizeof(CPrintDialog) == sizeof(PrintDialogView),
              "PRINTDLG image must fit the dialog tail");
static PRINTDLGW& PrintData(CPrintDialog* dialog) { return *PrintDialogStorage(dialog).pd; }
static const PRINTDLGW& PrintData(const CPrintDialog* dialog) { return *PrintDialogStorage(dialog).pd; }
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void*, void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" BOOL MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" CPrintDialog* MS_ABI impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ(CPrintDialog*);

namespace {
void InstallPrintDialogCallbacks(CPrintDialog* dialog) {
    // Retail vftable 0x328028 appends AttachOnSetup at slot 101.
    struct CallbackTable {
        void* entries[103]; // RTTI locator and 102 virtual functions.
        explicit CallbackTable(void** native) {
            memcpy(entries, native - 1, 102 * sizeof(void*));
            entries[102] = reinterpret_cast<void*>(&impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ);
        }
    };
    auto** object = reinterpret_cast<void***>(dialog);
    static const CallbackTable table(*object);
    *object = const_cast<void**>(table.entries + 1);
}

void FinishPrintContext(ULONG_PTR cookie, BOOL failed) {
    const DWORD error = failed ? ::GetLastError() : 0;
    ::DeactivateActCtx(0, cookie);
    if (failed) ::SetLastError(error);
}

FARPROC ResolvePrintDialog() {
    // Retail 0x14bd50 resolves comdlg procedures under a nested activation.
    using namespace openmfc::detail;
    ULONG_PTR cookie = 0;
    BOOL activated = FALSE;
    FARPROC result = nullptr;
    if (!windowActivation.unavailable) {
        activated = ActivateWindowContext(&cookie);
        if (!activated) return nullptr;
    }
    __try {
        static HMODULE module = nullptr;
        if (!module) module = ::LoadLibraryW(L"Comdlg32.dll");
        if (module) result = ::GetProcAddress(module, "PrintDlgW");
    } __finally {
        if (!windowActivation.unavailable && activated)
            FinishPrintContext(cookie, result == nullptr);
    }
    return result;
}

BOOL ContextPrintDialog(PRINTDLGW* pd) {
    // Retail 0x219418: activation failure skips the API; failed calls retain
    // their last-error value across deactivation (also during unwinding).
    using namespace openmfc::detail;
    ULONG_PTR cookie = 0;
    BOOL result = FALSE;
    if (!windowActivation.bypass && !windowActivation.unavailable &&
        !ActivateWindowContext(&cookie)) return FALSE;
    __try {
        using Procedure = BOOL (WINAPI*)(PRINTDLGW*);
        static Procedure procedure = nullptr;
        if (!procedure) procedure = reinterpret_cast<Procedure>(ResolvePrintDialog());
        if (procedure) result = procedure(pd);
    } __finally {
        if (!windowActivation.bypass || !windowActivation.unavailable)
            FinishPrintContext(cookie, !result);
    }
    return result;
}
}

// Symbol: ??0CPrintDialog@@IEAA@AEAUtagPDW@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__IEAA_AEAUtagPDW___Z(CPrintDialog* pThis, tagPDW& pd) {
    if (!pThis) return nullptr;

    // Retail 0x218fa1 aliases the caller's block, without copying or changing it.
    auto* p = new(pThis) CPrintDialog;
    PrintDialogStorage(p).pd = &pd;
    p->m_nIDHelp = 0;
    return p;
}
// Symbol: ??0CPrintDialog@@QEAA@HKPEAVCWnd@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__QEAA_HKPEAVCWnd___Z(CPrintDialog* pThis, int bPrintSetupOnly, unsigned long dwFlags, CWnd* pParentWnd) {
    if (!pThis) return nullptr;
    return new(pThis) CPrintDialog(bPrintSetupOnly, dwFlags, pParentWnd);
}
// Symbol: ?AttachOnSetup@CPrintDialog@@MEAAPEAV1@XZ
extern "C" CPrintDialog* MS_ABI impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ(CPrintDialog* pThis) {
    // Retail 0x218fc0 allocates a separate dialog aliasing the same PRINTDLG.
    auto* setup = new CPrintDialog;
    PrintDialogStorage(setup).pd = PrintDialogStorage(pThis).pd;
    setup->m_hWnd = nullptr;
    setup->m_pParentWnd = pThis->m_pParentWnd;
    setup->m_nIDHelp = 0x7009;
    return setup;
}
// Symbol: ?CreatePrinterDC@CPrintDialog@@QEAAPEAUHDC__@@XZ
extern "C" HDC MS_ABI impl__CreatePrinterDC_CPrintDialog__QEAAPEAUHDC____XZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return nullptr;
    }

    auto& pd = PrintData(pThis);
    // Retail 0x2190e8 always creates a DC, including when hDC is already set.
    pd.hDC = static_cast<HDC>(impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(pd.hDevNames, pd.hDevMode));
    return pd.hDC;
}
// Symbol: ?GetDefaults@CPrintDialog@@QEAAHXZ
extern "C" int MS_ABI impl__GetDefaults_CPrintDialog__QEAAHXZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return FALSE;
    }

    auto& pd = PrintData(pThis);
    // Retail 0x219350 sets PD_RETURNDEFAULT in the referenced block.
    pd.Flags |= PD_RETURNDEFAULT;
    return ContextPrintDialog(&pd);
}
// Symbol: ?GetDeviceName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDeviceName() const {
    if (PrintData(this).hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(PrintData(this).hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDeviceOffset);
    return result;
}
// Symbol: ?GetDriverName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDriverName() const {
    if (PrintData(this).hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(PrintData(this).hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDriverOffset);
    return result;
}
// Symbol: ?GetPortName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetPortName() const {
    if (PrintData(this).hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(PrintData(this).hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wOutputOffset);
    return result;
}
// Symbol: ?GetMessageMap@CPrintDialog@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CPrintDialog__MEBAPEBUAFX_MSGMAP__XZ(
    const CPrintDialog* pThis) {
    (void)pThis;
    return CDialog::GetThisMessageMap();
}
// Symbol: ?GetRuntimeClass@CPrintDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPrintDialog__UEBAPEAUCRuntimeClass__XZ(
    const CPrintDialog* pThis) {
    return CPrintDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CPrintDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPrintDialog__SAPEAUCRuntimeClass__XZ() {
    return CPrintDialog::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CPrintDialog@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CPrintDialog__KAPEBUAFX_MSGMAP__XZ() {
    return CDialog::GetThisMessageMap();
}
// Symbol: ?OnPrintSetup@CPrintDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnPrintSetup_CPrintDialog__IEAAXXZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return;
    }

    // Retail 0x219020: the setup window is attached during default processing.
    using openmfc::detail::WindowSlot;
    auto* setup = WindowSlot<CPrintDialog* (MS_ABI*)(CPrintDialog*)>(pThis, 101)(pThis);
    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(setup);
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__AfxUnhookWindowCreate__YAHXZ();
    if (setup) WindowSlot<void* (MS_ABI*)(CPrintDialog*, unsigned int)>(setup, 1)(setup, 1);
}
CPrintDialog::CPrintDialog(int bPrintSetupOnly, unsigned long dwFlags, CWnd* pParentWnd)
    : CDialog() {
    // Retail 0x218e71-0x218f0b: reference +0x130, backing block +0x138.
    auto& image = PrintDialogStorage(this);
    image.pd = &image.actual;
    image.actual = {};
    auto& pd = *image.pd;
    pd.lStructSize = sizeof(pd);
    pd.Flags = (dwFlags | PD_ENABLEPRINTHOOK | PD_ENABLESETUPHOOK) & ~PD_RETURNIC;
    if (impl__AfxHelpEnabled__YAHXZ()) pd.Flags |= PD_SHOWHELP;
    pd.lpfnPrintHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    pd.lpfnSetupHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_pParentWnd = pParentWnd;
    m_nIDHelp = bPrintSetupOnly ? 0x7009 : 0x7008;
    pd.Flags |= bPrintSetupOnly ? PD_PRINTSETUP : PD_RETURNDC;
    InstallPrintDialogCallbacks(this);
}
// Retail deleting destructor 0x218f30 only destroys the CDialog base;
// printer handles belong to the caller (CPrintInfo separately deletes its DC).
CPrintDialog::~CPrintDialog() {}
intptr_t CPrintDialog::DoModal() {
    auto& pd = PrintData(this);
    pd.hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL result = ContextPrintDialog(&pd);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result ? result : IDCANCEL;
}
int CPrintDialog::GetCopies() const {
    // Retail 0x219110 leaves driver-managed DEVMODE copies locked.
    const auto& pd = PrintData(this);
    if (!(pd.Flags & PD_USEDEVMODECOPIESANDCOLLATE)) return pd.nCopies;
    auto* mode = pd.hDevMode ? static_cast<DEVMODEW*>(::GlobalLock(pd.hDevMode)) : nullptr;
    if (!mode) impl__AfxThrowInvalidArgException__YAXXZ();
    return mode->dmCopies;
}
int CPrintDialog::GetFromPage() const {
    return PrintData(this).nFromPage;
}
int CPrintDialog::GetToPage() const {
    return PrintData(this).nToPage;
}
int CPrintDialog::GetPortrait() const {
    if (PrintData(this).hDevMode == nullptr) {
        return TRUE;
    }

    DEVMODEW* pdm = static_cast<DEVMODEW*>(GlobalLock(PrintData(this).hDevMode));
    if (pdm == nullptr) {
        return TRUE;
    }

    int result = (pdm->dmOrientation == DMORIENT_PORTRAIT);
    GlobalUnlock(PrintData(this).hDevMode);
    return result;
}
void* CPrintDialog::GetPrinterDC() const {
    return PrintData(this).hDC;
}
void* CPrintDialog::GetDevMode() const {
    // Retail 0x219163 returns the locked address to the caller.
    const auto handle = PrintData(this).hDevMode;
    return handle ? ::GlobalLock(handle) : nullptr;
}
