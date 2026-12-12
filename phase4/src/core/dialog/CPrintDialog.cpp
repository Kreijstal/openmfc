// CPrintDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/OleDialogAbi.h"
#include "detail/OleDocObjectPrintingSupport.h"
#include "detail/WindowActivationSupport.h"
#include <algorithm>
#include <array>
#include <cstddef>

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CPrintDialog* MS_ABI impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ(CPrintDialog*);
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPrintDialog__UEBAPEAUCRuntimeClass__XZ(const CPrintDialog*);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CPrintDialog__MEBAPEBUAFX_MSGMAP__XZ(const CPrintDialog*);
extern "C" __int64 MS_ABI impl__DoModal_CPrintDialog__UEAA_JXZ(CPrintDialog*);
extern "C" void MS_ABI impl___1CDialog__UEAA_XZ(CDialog*);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void*, void*);
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" int MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);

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

// Retail RVA 0x14bd50: resolve comdlg32 exports under the shared module
// context, independently of the caller's bypass flag.
FARPROC ResolvePrintDialog() {
    using namespace openmfc::detail;
    static HMODULE module = nullptr;
    ULONG_PTR cookie = 0;
    BOOL activated = FALSE;
    FARPROC result = nullptr;
    if (!windowActivation.unavailable) {
        activated = ActivateWindowContext(&cookie);
        if (!activated) return nullptr;
    }
    __try {
        if (!module) module = ::LoadLibraryW(L"Comdlg32.dll");
        if (module) result = ::GetProcAddress(module, "PrintDlgW");
    } __finally {
        if (!windowActivation.unavailable && activated) {
            const DWORD error = result ? 0 : ::GetLastError();
            ::DeactivateActCtx(0, cookie);
            if (!result) ::SetLastError(error);
        }
    }
    return result;
}

// Retail RVA 0x219418: activation failure skips both resolution and the API;
// failed calls retain LastError across context cleanup, including SEH unwind.
BOOL ContextPrintDialog(PRINTDLGW* parameters) {
    using namespace openmfc::detail;
    using Procedure = BOOL (WINAPI*)(PRINTDLGW*);
    static Procedure cached = nullptr;
    Procedure procedure = cached;
    ULONG_PTR cookie = 0;
    BOOL result = FALSE;
    if (!windowActivation.bypass && !windowActivation.unavailable &&
        !ActivateWindowContext(&cookie)) return FALSE;
    __try {
        if (!procedure) {
            procedure = reinterpret_cast<Procedure>(ResolvePrintDialog());
            if (procedure) cached = procedure;
        }
        if (procedure) result = procedure(parameters);
    } __finally {
        if (!windowActivation.bypass || !windowActivation.unavailable) {
            const DWORD error = result ? 0 : ::GetLastError();
            ::DeactivateActCtx(0, cookie);
            if (!result) ::SetLastError(error);
        }
    }
    return result;
}

// Retail afxdlgs.h, constructor 0x218f80: m_pd is a reference, not a copy.
using PrintDialogRetail = openmfc::detail::oledocobjectprinting::PrintDialogView;
static_assert(offsetof(PrintDialogRetail, pd) == 0x130);
static_assert(offsetof(PrintDialogRetail, actual) == 0x138);
static_assert(sizeof(PrintDialogRetail) == 0x1b0);
static_assert(sizeof(CPrintDialog) == sizeof(PrintDialogRetail));

PRINTDLGW& PrintParameters(CPrintDialog* dialog) {
    return *reinterpret_cast<PrintDialogRetail*>(dialog)->pd;
}
const PRINTDLGW& PrintParameters(const CPrintDialog* dialog) {
    return *reinterpret_cast<const PrintDialogRetail*>(dialog)->pd;
}

// Retail deleting destructor 0x218f30 only destroys the CDialog base; the
// PRINTDLG handles belong to the caller, including for a shared setup dialog.
void* MS_ABI DeleteSetupDialog(CPrintDialog* dialog, unsigned flags) {
    impl___1CDialog__UEAA_XZ(dialog);
    if ((flags & 1) && !(flags & 4)) impl___3_YAXPEAX_Z(dialog);
    return dialog;
}

void InstallPrintDialogTable(CPrintDialog* dialog) {
    // vtgen.py: CPrintDialog (0x328028) and CColorDialog (0x325268)
    // have identical inherited slots except 0, 1, 12, 95 and 101.
    static auto table = [] {
        std::array<void*, 103> result{};
        // Retail table[-1] (0x328020) identifies CPrintDialog. Capture our
        // compiler's matching locator, before Install can capture CDialog's.
        CPrintDialog native;
        result[0] = (*reinterpret_cast<void* const* const*>(&native))[-1];
        std::copy_n(g_retailVft_CColorDialog + 1, 102, result.begin() + 1);
        result[1] = reinterpret_cast<void*>(&impl__GetRuntimeClass_CPrintDialog__UEBAPEAUCRuntimeClass__XZ);
        result[2] = reinterpret_cast<void*>(&DeleteSetupDialog);
        result[13] = reinterpret_cast<void*>(&impl__GetMessageMap_CPrintDialog__MEBAPEBUAFX_MSGMAP__XZ);
        result[96] = reinterpret_cast<void*>(&impl__DoModal_CPrintDialog__UEAA_JXZ);
        result[102] = reinterpret_cast<void*>(&impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ);
        return result;
    }();
    openmfc::ole_dialog_abi::Install(dialog, table.data());
}
}

// Symbol: ??0CPrintDialog@@IEAA@AEAUtagPDW@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__IEAA_AEAUtagPDW___Z(CPrintDialog* pThis, tagPDW& pd) {
    // Retail RVA 0x218f80 constructs CDialog(NULL, NULL) and binds m_pd.
    new(pThis) CDialog(static_cast<const wchar_t*>(nullptr), nullptr);
    reinterpret_cast<PrintDialogRetail*>(pThis)->pd = &pd;
    InstallPrintDialogTable(pThis);
    return pThis;
}
// Symbol: ??0CPrintDialog@@QEAA@HKPEAVCWnd@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__QEAA_HKPEAVCWnd___Z(CPrintDialog* pThis, int bPrintSetupOnly, unsigned long dwFlags, CWnd* pParentWnd) {
    if (!pThis) return nullptr;
    new(pThis) CPrintDialog(bPrintSetupOnly, dwFlags, pParentWnd);
    InstallPrintDialogTable(pThis);
    return pThis;
}
// Symbol: ?AttachOnSetup@CPrintDialog@@MEAAPEAV1@XZ
extern "C" CPrintDialog* MS_ABI impl__AttachOnSetup_CPrintDialog__MEAAPEAV1_XZ(CPrintDialog* pThis) {
    // Retail RVA 0x218fc0: a new dialog shares the PRINTDLG and parent.
    auto* storage = static_cast<CPrintDialog*>(impl___2_YAPEAX_K_Z(sizeof(PrintDialogRetail)));
    CPrintDialog* setup = nullptr;
    if (storage) {
        try {
            setup = impl___0CPrintDialog__IEAA_AEAUtagPDW___Z(
                storage, *reinterpret_cast<PrintDialogRetail*>(pThis)->pd);
        } catch (...) {
            impl___3_YAXPEAX_Z(storage);
            throw;
        }
    }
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

    // Retail RVA 0x2190d0: always replace the DC in the referenced block.
    auto& pd = PrintParameters(pThis);
    pd.hDC = static_cast<HDC>(impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(pd.hDevNames, pd.hDevMode));
    return pd.hDC;
}
// Symbol: ?GetDefaults@CPrintDialog@@QEAAHXZ
extern "C" int MS_ABI impl__GetDefaults_CPrintDialog__QEAAHXZ(CPrintDialog* pThis) {
    // Retail RVA 0x219350 preserves the flags and passes m_pd itself.
    auto& pd = PrintParameters(pThis);
    pd.Flags |= PD_RETURNDEFAULT;
    return ContextPrintDialog(&pd);
}
// Symbol: ?GetDeviceName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDeviceName() const {
    const HGLOBAL names = PrintParameters(this).hDevNames;
    if (names == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(names));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDeviceOffset);
    return result;
}
// Symbol: ?GetDriverName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDriverName() const {
    const HGLOBAL names = PrintParameters(this).hDevNames;
    if (names == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(names));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDriverOffset);
    return result;
}
// Symbol: ?GetPortName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetPortName() const {
    const HGLOBAL names = PrintParameters(this).hDevNames;
    if (names == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(names));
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
    // Retail RVA 0x219020: AttachOnSetup is slot 101; Default invokes
    // the common dialog's setup command while the new object is hooked.
    auto* setup = openmfc::ole_dialog_abi::Call<101, CPrintDialog*>(pThis);
    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(setup);
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__AfxUnhookWindowCreate__YAHXZ();
    if (setup) openmfc::ole_dialog_abi::Call<1, void*>(setup, 1u);
}
CPrintDialog::CPrintDialog(int bPrintSetupOnly, unsigned long dwFlags, CWnd* pParentWnd)
    : CDialog(static_cast<const wchar_t*>(nullptr), pParentWnd) {
    // Retail RVA 0x218e40: the public constructor owns an embedded block;
    // the protected constructor binds the same reference to a caller's block.
    auto* state = reinterpret_cast<PrintDialogRetail*>(this);
    state->pd = &state->actual;
    auto& pd = *state->pd;
    memset(&pd, 0, sizeof(pd));
    pd.lStructSize = sizeof(pd);
    pd.Flags = dwFlags | PD_ENABLEPRINTHOOK | PD_ENABLESETUPHOOK;
    if (impl__AfxHelpEnabled__YAHXZ()) pd.Flags |= PD_SHOWHELP;
    pd.lpfnPrintHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    pd.lpfnSetupHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    if (bPrintSetupOnly) {
        m_nIDHelp = 0x7009;
        pd.Flags |= PD_PRINTSETUP;
    } else {
        m_nIDHelp = 0x7008;
        pd.Flags |= PD_RETURNDC;
    }
    pd.Flags &= ~PD_RETURNIC;
    InstallPrintDialogCallbacks(this);
}
// Retail deleting destructor 0x218f30 leaves the caller's handles alone.
CPrintDialog::~CPrintDialog() {}
intptr_t CPrintDialog::DoModal() {
    // Retail RVA 0x219080 uses the shared block, without changing its flags.
    const HWND owner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    PrintParameters(this).hwndOwner = owner;
    const BOOL result = ContextPrintDialog(&PrintParameters(this));
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result ? result : IDCANCEL;
}
int CPrintDialog::GetCopies() const {
    // Retail 0x219110 leaves driver-managed DEVMODE copies locked.
    const auto& pd = PrintParameters(this);
    if (!(pd.Flags & PD_USEDEVMODECOPIESANDCOLLATE)) return pd.nCopies;
    auto* mode = pd.hDevMode ? static_cast<DEVMODEW*>(::GlobalLock(pd.hDevMode)) : nullptr;
    if (!mode) impl__AfxThrowInvalidArgException__YAXXZ();
    return mode->dmCopies;
}
int CPrintDialog::GetFromPage() const {
    const auto& pd = PrintParameters(this);
    return (pd.Flags & PD_PAGENUMS) ? pd.nFromPage : -1;
}
int CPrintDialog::GetToPage() const {
    const auto& pd = PrintParameters(this);
    return (pd.Flags & PD_PAGENUMS) ? pd.nToPage : -1;
}
int CPrintDialog::GetPortrait() const {
    const HGLOBAL mode = PrintParameters(this).hDevMode;
    if (mode == nullptr) return TRUE;
    auto* pdm = static_cast<DEVMODEW*>(GlobalLock(mode));
    if (pdm == nullptr) return TRUE;
    const int result = (pdm->dmOrientation == DMORIENT_PORTRAIT);
    GlobalUnlock(mode);
    return result;
}
void* CPrintDialog::GetPrinterDC() const {
    return PrintParameters(this).hDC;
}
void* CPrintDialog::GetDevMode() const {
    // Retail RVA 0x219150 returns the locked pointer, not the HGLOBAL.
    const HGLOBAL mode = PrintParameters(this).hDevMode;
    return mode ? GlobalLock(mode) : nullptr;
}
