
#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"
#include "detail/VirtualCall.h"

// This file's parameterized-constructor export thunk placement-constructs
// CPageSetupDialog by calling the C++ constructor implemented below.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#include <cstddef>
#include <cstring>
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" IMAGE_DOS_HEADER __ImageBase;
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);   // core/window/CWnd.cpp
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC hDC);                 // core/gdi/CDC.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPageSetupDialog__SAPEAUCRuntimeClass__XZ();
extern "C" unsigned int MS_ABI impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z(
    CPageSetupDialog* pThis, CDC* pDC, unsigned int nMessage, RECT* lpRect);
extern "C" unsigned int MS_ABI impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z(
    CPageSetupDialog* pThis, unsigned short wPaper, unsigned short wFlags, PAGESETUPDLGW* pPSD);

namespace {
PAGESETUPDLGW* PageSetupData(CPageSetupDialog* pThis) {
    return &pThis->m_psd;
}

const PAGESETUPDLGW* PageSetupData(const CPageSetupDialog* pThis) {
    return &pThis->m_psd;
}

CString PrinterName(HGLOBAL handle, WORD DEVNAMES::*offset) {
    const auto* names = handle ? static_cast<const DEVNAMES*>(::GlobalLock(handle)) : nullptr;
    if (!names) return CString();
    CString name(reinterpret_cast<const wchar_t*>(names) + names->*offset);
    ::GlobalUnlock(handle);
    return name;
}
}

extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog* pThis);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog* pThis);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void* hDevNames, void* hDevMode);

// Symbol: ?DoModal@CPageSetupDialog@@UEAA_JXZ
intptr_t CPageSetupDialog::DoModal() {
    m_psd.hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL accepted = ::PageSetupDlgW(&m_psd);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return accepted ? IDOK : IDCANCEL;
}
// Symbol: ?CreatePrinterDC@CPageSetupDialog@@QEAAPEAUHDC__@@XZ
extern "C" HDC MS_ABI impl__CreatePrinterDC_CPageSetupDialog__QEAAPEAUHDC____XZ(CPageSetupDialog* pThis) {
    if (pThis == nullptr) {
        return nullptr;
    }
    const PAGESETUPDLGW* psd = PageSetupData(pThis);
    return static_cast<HDC>(impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(
        psd->hDevNames, psd->hDevMode));
}
// Symbol: ?GetDeviceName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetDeviceName() const {
    return PrinterName(m_psd.hDevNames, &DEVNAMES::wDeviceOffset);
}
// Symbol: ?GetDriverName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetDriverName() const {
    return PrinterName(m_psd.hDevNames, &DEVNAMES::wDriverOffset);
}
// Symbol: ?GetPortName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetPortName() const {
    return PrinterName(m_psd.hDevNames, &DEVNAMES::wOutputOffset);
}
// Symbol: ?GetMargins@CPageSetupDialog@@QEBAXPEAUtagRECT@@0@Z
extern "C" void MS_ABI impl__GetMargins_CPageSetupDialog__QEBAXPEAUtagRECT__0_Z(
    const CPageSetupDialog* pThis, RECT* lpRectMargins, RECT* lpRectMinMargins) {
    const PAGESETUPDLGW* psd = pThis != nullptr ? PageSetupData(pThis) : nullptr;
    if (lpRectMargins != nullptr) {
        *lpRectMargins = psd != nullptr ? psd->rtMargin : RECT{};
    }
    if (lpRectMinMargins != nullptr) {
        *lpRectMinMargins = psd != nullptr ? psd->rtMinMargin : RECT{};
    }
}
// Symbol: ?GetRuntimeClass@CPageSetupDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CPageSetupDialog__UEBAPEAUCRuntimeClass__XZ(
    const CPageSetupDialog* pThis) {
    return CPageSetupDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CPageSetupDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPageSetupDialog__SAPEAUCRuntimeClass__XZ() {
    return CPageSetupDialog::GetThisClass();
}
// Symbol: ?OnDrawPage@CPageSetupDialog@@UEAAIPEAVCDC@@IPEAUtagRECT@@@Z
extern "C" unsigned int MS_ABI impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z(
    CPageSetupDialog* pThis, CDC* pDC, unsigned int nMessage, RECT* lpRect) {
    (void)pThis; (void)pDC; (void)nMessage; (void)lpRect;
    return 0;                    // Windows draws the sample
}
// Symbol: ?PaintHookProc@CPageSetupDialog@@KAIPEAUHWND__@@I_K_J@Z
extern "C" unsigned int MS_ABI impl__PaintHookProc_CPageSetupDialog__KAIPEAUHWND____I_K_J_Z(
    HWND hWnd, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    // The window is the sample page in the dialog.
    if (!hWnd) return 0;
    auto* window = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(hWnd)));
    if (!window || !window->IsKindOf(CPageSetupDialog::GetThisClass())) return 0;
    auto* dialog = static_cast<CPageSetupDialog*>(window);
    if (message == WM_PSD_PAGESETUPDLG)
        return dialog->PreDrawPage(LOWORD(wParam), HIWORD(wParam), reinterpret_cast<PAGESETUPDLGW*>(lParam));
    if (message >= WM_PSD_FULLPAGERECT && message <= WM_PSD_YAFULLPAGERECT)
        return dialog->OnDrawPage(impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wParam)), message, reinterpret_cast<RECT*>(lParam));
    return 0;
}
// Symbol: ?PreDrawPage@CPageSetupDialog@@UEAAIGGPEAUtagPSDW@@@Z
extern "C" unsigned int MS_ABI impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z(
    CPageSetupDialog* pThis, unsigned short wPaper, unsigned short wFlags, PAGESETUPDLGW* pPSD) {
    (void)pThis; (void)wPaper; (void)wFlags; (void)pPSD;
    return 0;
}
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" unsigned int MS_ABI impl__PaintHookProc_CPageSetupDialog__KAIPEAUHWND____I_K_J_Z(
    HWND hWnd, unsigned int message, unsigned __int64 wParam, __int64 lParam);
CPageSetupDialog::CPageSetupDialog(unsigned long dwFlags, CWnd* pParentWnd) : m_psd{} {
    m_pParentWnd = pParentWnd;
    m_psd.lStructSize = sizeof(m_psd);
    m_psd.Flags = dwFlags | PSD_ENABLEPAGESETUPHOOK | PSD_ENABLEPAGEPAINTHOOK;
    if (impl__AfxHelpEnabled__YAHXZ()) m_psd.Flags |= PSD_SHOWHELP;
    m_psd.lpfnPageSetupHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_psd.lpfnPagePaintHook = reinterpret_cast<LPPAGEPAINTHOOK>(impl__PaintHookProc_CPageSetupDialog__KAIPEAUHWND____I_K_J_Z);
}
// The caller owns the handles in PAGESETUPDLG.
CPageSetupDialog::~CPageSetupDialog() = default;
void CPageSetupDialog::GetMarginRect(RECT* pRect) const {
    if (pRect != nullptr) {
        *pRect = PageSetupData(this)->rtMargin;
    }
}
void CPageSetupDialog::GetPaperSize(SIZE* pSize) const {
    if (pSize != nullptr) {
        const POINT paperSize = PageSetupData(this)->ptPaperSize;
        pSize->cx = paperSize.x;
        pSize->cy = paperSize.y;
    }
}
// The memory stays locked for the caller.
void* CPageSetupDialog::GetDevMode() const {
    return m_psd.hDevMode ? ::GlobalLock(m_psd.hDevMode) : nullptr;
}
// Symbol: ??0CPageSetupDialog@@QEAA@KPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CPageSetupDialog__QEAA_KPEAVCWnd___Z(
        void* p, unsigned long dwFlags, CWnd* pParentWnd) {
    return new (p) CPageSetupDialog(dwFlags, pParentWnd);
}
