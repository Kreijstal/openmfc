// CPrintDialog — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/OleDocObjectPrintingSupport.h"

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
    return pThis;
}
// Symbol: ?CreatePrinterDC@CPrintDialog@@QEAAPEAUHDC__@@XZ
extern "C" HDC MS_ABI impl__CreatePrinterDC_CPrintDialog__QEAAPEAUHDC____XZ(CPrintDialog* pThis) {
    if (pThis == nullptr) {
        return nullptr;
    }

    auto& pd = PrintData(pThis);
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

    auto& pd = PrintData(pThis);
    // Retail 0x219350 sets PD_RETURNDEFAULT in the referenced block.
    pd.Flags |= PD_RETURNDEFAULT;
    return PrintDlgW(&pd);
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
    GlobalUnlock(PrintData(this).hDevNames);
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
    GlobalUnlock(PrintData(this).hDevNames);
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
    GlobalUnlock(PrintData(this).hDevNames);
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

    auto& pd = PrintData(pThis);
    const DWORD oldFlags = pd.Flags;
    pd.Flags |= PD_PRINTSETUP;
    pThis->DoModal();
    pd.Flags = (pd.Flags & ~PD_PRINTSETUP) | (oldFlags & PD_PRINTSETUP);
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
}
// Retail deleting destructor 0x218f30 only destroys the CDialog base;
// printer handles belong to the caller (CPrintInfo separately deletes its DC).
CPrintDialog::~CPrintDialog() {}
intptr_t CPrintDialog::DoModal() {
    auto& pd = PrintData(this);
    pd.hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL result = PrintDlgW(&pd);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result ? result : IDCANCEL;
}
int CPrintDialog::GetCopies() const {
    return PrintData(this).nCopies;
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
    return PrintData(this).hDevMode;
}
