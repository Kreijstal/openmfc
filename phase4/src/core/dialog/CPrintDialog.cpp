// CPrintDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include <memory>
#include "detail/MessageMapEntries.h"

extern "C" HWND MS_ABI impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(HWND, HWND*);

namespace {
thread_local CPrintDialog* activeDialog = nullptr;

UINT_PTR CALLBACK PrintHook(HWND window, UINT message, WPARAM, LPARAM) {
    if (activeDialog) {
        if (message == WM_INITDIALOG) activeDialog->m_hWnd = window;
        if (message == WM_NCDESTROY && activeDialog->m_hWnd == window) activeDialog->m_hWnd = nullptr;
    }
    return FALSE; // Let the common dialog handle standard controls.
}
}

// Symbol: ??0CPrintDialog@@IEAA@AEAUtagPDW@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__IEAA_AEAUtagPDW___Z(CPrintDialog* pThis, tagPDW& pd) {
    if (!pThis) return nullptr;

    return new (pThis) CPrintDialog(pd);
}
// Symbol: ??0CPrintDialog@@QEAA@HKPEAVCWnd@@@Z
extern "C" CPrintDialog* MS_ABI impl___0CPrintDialog__QEAA_HKPEAVCWnd___Z(CPrintDialog* pThis, int bPrintSetupOnly, unsigned long dwFlags, CWnd* pParentWnd) {
    if (!pThis) return nullptr;
    return new(pThis) CPrintDialog(bPrintSetupOnly, dwFlags, pParentWnd);
}
// Symbol: ?CreatePrinterDC@CPrintDialog@@QEAAPEAUHDC__@@XZ
extern "C" HDC MS_ABI impl__CreatePrinterDC_CPrintDialog__QEAAPEAUHDC____XZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return nullptr;
    }

    auto& pd = pThis->m_pd;
    if (pd.hDC != nullptr) {
        return static_cast<HDC>(pd.hDC);
    }
    if (pd.hDevMode == nullptr || pd.hDevNames == nullptr) {
        return nullptr;
    }

    DEVMODEW* pDevMode = static_cast<DEVMODEW*>(GlobalLock(pd.hDevMode));
    DEVNAMES* pDevNames = static_cast<DEVNAMES*>(GlobalLock(pd.hDevNames));
    if (pDevMode == nullptr || pDevNames == nullptr) {
        if (pDevMode != nullptr) {
            GlobalUnlock(pd.hDevMode);
        }
        if (pDevNames != nullptr) {
            GlobalUnlock(pd.hDevNames);
        }
        return nullptr;
    }

    const wchar_t* pDriver = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDriverOffset;
    const wchar_t* pDevice = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wDeviceOffset;
    const wchar_t* pOutput = reinterpret_cast<const wchar_t*>(pDevNames) + pDevNames->wOutputOffset;
    HDC hDC = CreateDCW(pDriver, pDevice, pOutput, pDevMode);

    GlobalUnlock(pd.hDevNames);
    GlobalUnlock(pd.hDevMode);

    pd.hDC = hDC;
    return hDC;
}
// Symbol: ?GetDefaults@CPrintDialog@@QEAAHXZ
extern "C" int MS_ABI impl__GetDefaults_CPrintDialog__QEAAHXZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return FALSE;
    }

    pThis->m_pd.Flags |= PD_RETURNDEFAULT;
    return ::PrintDlgW(&pThis->m_pd);
}
// Symbol: ?GetDeviceName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDeviceName() const {
    if (m_pd.hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(m_pd.hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDeviceOffset);
    GlobalUnlock(m_pd.hDevNames);
    return result;
}
// Symbol: ?GetDriverName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetDriverName() const {
    if (m_pd.hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(m_pd.hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDriverOffset);
    GlobalUnlock(m_pd.hDevNames);
    return result;
}
// Symbol: ?GetPortName@CPrintDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPrintDialog::GetPortName() const {
    if (m_pd.hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(m_pd.hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    CString result(reinterpret_cast<const wchar_t*>(pdn) + pdn->wOutputOffset);
    GlobalUnlock(m_pd.hDevNames);
    return result;
}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CCommonDialog__KAPEBUAFX_MSGMAP__XZ();
namespace {
const AFX_MSGMAP messageMapCPrintDialog = {
    impl__GetThisMessageMap_CCommonDialog__KAPEBUAFX_MSGMAP__XZ, openmfc::message_maps::Entries(openmfc::message_maps::CPrintDialog)
};
}
// Symbol: ?GetMessageMap@CPrintDialog@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CPrintDialog__MEBAPEBUAFX_MSGMAP__XZ(
    const CPrintDialog* pThis) {
    (void)pThis;
    return &messageMapCPrintDialog;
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
    return &messageMapCPrintDialog;
}
CPrintDialog::CPrintDialog(int setup, DWORD flags, CWnd* parent)
    : m_pd(m_pdActual) {
    m_pParentWnd = parent;
    m_nIDHelp = setup ? 0x7009 : 0x7008;
    m_pd.lStructSize = sizeof(m_pd);
    m_pd.Flags = (flags | PD_ENABLEPRINTHOOK | PD_ENABLESETUPHOOK |
                  (setup ? PD_PRINTSETUP : PD_RETURNDC)) & ~PD_RETURNIC;
    m_pd.lpfnPrintHook = PrintHook;
    m_pd.lpfnSetupHook = PrintHook;
}

CPrintDialog::CPrintDialog(PRINTDLGW& shared) : m_pd(shared) {
    m_nIDHelp = 0x7009;
}

// The caller owns the handles in PRINTDLG. Setup dialogs share the same record.
CPrintDialog::~CPrintDialog() = default;

// Symbol: ?AttachOnSetup@CPrintDialog@@MEAAPEAV1@XZ
CPrintDialog* CPrintDialog::AttachOnSetup() {
    auto* setup = new CPrintDialog(m_pd);
    setup->m_pParentWnd = m_pParentWnd;
    return setup;
}

// Symbol: ?OnPrintSetup@CPrintDialog@@IEAAXXZ
void CPrintDialog::OnPrintSetup() {
    std::unique_ptr<CPrintDialog> setup(AttachOnSetup());
    if (!setup) return;
    const DWORD saved = m_pd.Flags;
    m_pd.Flags |= PD_PRINTSETUP;
    setup->DoModal();
    m_pd.Flags = saved;
}

intptr_t CPrintDialog::DoModal() {
    m_pd.hwndOwner = impl__GetSafeOwner__CWnd__SAPEAUHWND____PEAU2_PEAPEAU2__Z(
        m_pParentWnd ? m_pParentWnd->GetSafeHwnd() : m_pd.hwndOwner, nullptr);
    m_pd.Flags &= ~PD_RETURNDEFAULT;
    auto* previous = activeDialog;
    activeDialog = this;
    const BOOL success = ::PrintDlgW(&m_pd);
    activeDialog = previous;
    m_hWnd = nullptr;
    return success ? IDOK : IDCANCEL;
}

int CPrintDialog::GetCopies() const {
    if (!(m_pd.Flags & PD_USEDEVMODECOPIES)) return m_pd.nCopies;
    auto* mode = static_cast<DEVMODEW*>(GetDevMode());
    if (!mode) AfxThrowInvalidArgException();
    const int copies = mode->dmCopies;
    ::GlobalUnlock(m_pd.hDevMode);
    return copies;
}

int CPrintDialog::GetFromPage() const {
    return m_pd.Flags & PD_PAGENUMS ? m_pd.nFromPage : -1;
}

int CPrintDialog::GetToPage() const {
    return m_pd.Flags & PD_PAGENUMS ? m_pd.nToPage : -1;
}

int CPrintDialog::GetPortrait() const {
    auto* mode = static_cast<DEVMODEW*>(GetDevMode());
    if (!mode) return TRUE;
    const bool portrait = mode->dmOrientation == DMORIENT_PORTRAIT;
    ::GlobalUnlock(m_pd.hDevMode);
    return portrait;
}

void* CPrintDialog::GetPrinterDC() const {
    return m_pd.hDC;
}

void* CPrintDialog::GetDevMode() const {
    return m_pd.hDevMode ? ::GlobalLock(m_pd.hDevMode) : nullptr;
}

// The message map stores plain functions; the exported OnPrintSetup is a member function.
extern "C" void PrintSetup(CPrintDialog* dialog) {
    struct Access : CPrintDialog { using CPrintDialog::OnPrintSetup; };
    (dialog->*static_cast<void (CPrintDialog::*)()>(&Access::OnPrintSetup))();
}
