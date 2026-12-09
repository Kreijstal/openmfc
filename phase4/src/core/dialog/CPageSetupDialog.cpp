// CPageSetupDialog — OpenMFC implementation.
// Layout and modal flow cross-checked against retail mfc140u.dll.

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"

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
// Retail CPageSetupDialog embeds PAGESETUPDLGW at +0x130; constructor RVA
// 0x2189d0 (mfc140u) initializes that 0x80-byte block. The current public
// class declaration's convenience fields do not match these retail offsets.
constexpr size_t kPageSetupDataOffset = 0x130;
static_assert(sizeof(PAGESETUPDLGW) == 0x80, "PAGESETUPDLGW retail size");
static_assert(offsetof(PAGESETUPDLGW, hDevMode) == 0x10, "PAGESETUPDLGW hDevMode offset");
static_assert(offsetof(PAGESETUPDLGW, hDevNames) == 0x18, "PAGESETUPDLGW hDevNames offset");
static_assert(offsetof(PAGESETUPDLGW, Flags) == 0x20, "PAGESETUPDLGW Flags offset");
static_assert(offsetof(PAGESETUPDLGW, rtMinMargin) == 0x2c, "PAGESETUPDLGW rtMinMargin offset");
static_assert(offsetof(PAGESETUPDLGW, rtMargin) == 0x3c, "PAGESETUPDLGW rtMargin offset");

PAGESETUPDLGW* PageSetupData(CPageSetupDialog* pThis) {
    return reinterpret_cast<PAGESETUPDLGW*>(
        reinterpret_cast<unsigned char*>(pThis) + kPageSetupDataOffset);
}

const PAGESETUPDLGW* PageSetupData(const CPageSetupDialog* pThis) {
    return reinterpret_cast<const PAGESETUPDLGW*>(
        reinterpret_cast<const unsigned char*>(pThis) + kPageSetupDataOffset);
}
}

extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog* pThis);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog* pThis);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" void* MS_ABI impl__AfxCreateDC__YAPEAUHDC____PEAX0_Z(void* hDevNames, void* hDevMode);


















// Symbol: ?DoModal@CPageSetupDialog@@UEAA_JXZ
// Matches the retail pre/post-modal bracket (mfc140u RVA 0x218a70). OpenMFC
// lacks retail's private page-setup wrapper, so this calls PageSetupDlgW directly.
intptr_t CPageSetupDialog::DoModal() {
    PAGESETUPDLGW* psd = PageSetupData(this);
    psd->hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL result = PageSetupDlgW(psd);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return result ? IDOK : IDCANCEL;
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
// Retail's three name accessors GlobalLock DEVNAMES and do not GlobalUnlock
// after copying the string (mfc140u RVAs 0x218b70, 0x218ae0, and 0x218c00).
// Symbol: ?GetDeviceName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetDeviceName() const {
    HGLOBAL hDevNames = PageSetupData(this)->hDevNames;
    if (hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    return CString(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDeviceOffset);
}
// Symbol: ?GetDriverName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetDriverName() const {
    HGLOBAL hDevNames = PageSetupData(this)->hDevNames;
    if (hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    return CString(reinterpret_cast<const wchar_t*>(pdn) + pdn->wDriverOffset);
}
// Symbol: ?GetPortName@CPageSetupDialog@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
CString CPageSetupDialog::GetPortName() const {
    HGLOBAL hDevNames = PageSetupData(this)->hDevNames;
    if (hDevNames == nullptr) {
        return CString();
    }

    DEVNAMES* pdn = static_cast<DEVNAMES*>(GlobalLock(hDevNames));
    if (pdn == nullptr) {
        return CString();
    }

    return CString(reinterpret_cast<const wchar_t*>(pdn) + pdn->wOutputOffset);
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
// Retail mfc140u: folded RVA 0x71e0 (`xor %eax,%eax; ret`).
extern "C" unsigned int MS_ABI impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z(
    CPageSetupDialog* pThis, CDC* pDC, unsigned int nMessage, RECT* lpRect) {
    (void)pThis;
    (void)pDC;
    (void)nMessage;
    (void)lpRect;
    return 0;
}
// Symbol: ?PaintHookProc@CPageSetupDialog@@KAIPEAUHWND__@@I_K_J@Z
// Retail mfc140u RVA 0x218d60:
//   if (!hWnd) return 0;
//   pDlg = DYNAMIC_DOWNCAST(CPageSetupDialog, CWnd::FromHandlePermanent(::GetParent(hWnd)));
//   if (!pDlg) return 0;
//   WM_PSD_PAGESETUPDLG (0x400): return pDlg->PreDrawPage(LOWORD(wParam), wParam >> 16,
//                                       (LPPAGESETUPDLG)lParam);            // vslot +0x328
//   WM_PSD_FULLPAGERECT..WM_PSD_YAFULLPAGERECT (0x401..0x406):
//       return pDlg->OnDrawPage(CDC::FromHandle((HDC)wParam), message, (LPRECT)lParam); // vslot +0x330
//   otherwise return 0.
// Both virtuals are reached through their slots for client-built dialogs; a dialog
// object built by this DLL gets the base bodies (retail 0x71e0, `return 0`).
extern "C" unsigned int MS_ABI impl__PaintHookProc_CPageSetupDialog__KAIPEAUHWND____I_K_J_Z(
    HWND hWnd, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    if (!hWnd) return 0;
    CWnd* pParent = impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(hWnd));
    if (!pParent) return 0;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pParent, impl__GetThisClass_CPageSetupDialog__SAPEAUCRuntimeClass__XZ()))
        return 0;
    void* pDlg = pParent;
    const unsigned char* vptr = *static_cast<const unsigned char* const*>(pDlg);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(&__ImageBase);
    const IMAGE_NT_HEADERS* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const bool bOwn = vptr >= base && vptr < base + nt->OptionalHeader.SizeOfImage;
    void* const* vtbl = *static_cast<void* const* const*>(pDlg);
    switch (message) {
    case 0x400: {   // WM_PSD_PAGESETUPDLG
        WORD wPaper = LOWORD(wParam);
        WORD wFlags = static_cast<WORD>(wParam >> 16);
        if (bOwn) return impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z(
                      static_cast<CPageSetupDialog*>(pDlg), wPaper, wFlags, reinterpret_cast<PAGESETUPDLGW*>(lParam));
        using PreDrawPageFn = unsigned int (MS_ABI*)(void*, WORD, WORD, PAGESETUPDLGW*);
        return reinterpret_cast<PreDrawPageFn>(vtbl[0x328 / 8])(pDlg, wPaper, wFlags, reinterpret_cast<PAGESETUPDLGW*>(lParam));
    }
    case 0x401: case 0x402: case 0x403: case 0x404: case 0x405: case 0x406: {
        CDC* pDC = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wParam));
        if (bOwn) return impl__OnDrawPage_CPageSetupDialog__UEAAIPEAVCDC__IPEAUtagRECT___Z(
                      static_cast<CPageSetupDialog*>(pDlg), pDC, message, reinterpret_cast<RECT*>(lParam));
        using OnDrawPageFn = unsigned int (MS_ABI*)(void*, CDC*, unsigned int, RECT*);
        return reinterpret_cast<OnDrawPageFn>(vtbl[0x330 / 8])(pDlg, pDC, message, reinterpret_cast<RECT*>(lParam));
    }
    }
    return 0;
}
// Symbol: ?PreDrawPage@CPageSetupDialog@@UEAAIGGPEAUtagPSDW@@@Z
// Retail mfc140u: folded RVA 0x71e0 (`xor %eax,%eax; ret`).
extern "C" unsigned int MS_ABI impl__PreDrawPage_CPageSetupDialog__UEAAIGGPEAUtagPSDW___Z(
    CPageSetupDialog* pThis, unsigned short wPaper, unsigned short wFlags, PAGESETUPDLGW* pPSD) {
    (void)pThis;
    (void)wPaper;
    (void)wFlags;
    (void)pPSD;
    return 0;
}
CPageSetupDialog::CPageSetupDialog(unsigned long dwFlags, CWnd* pParentWnd)
    : CDialog() {
    (void)pParentWnd;
    auto* psd = PageSetupData(this);
    memset(psd, 0, sizeof(*psd));
    psd->lStructSize = sizeof(*psd);
    // Retail installs private MFC setup/paint hooks and enables both flags.
    // The OpenMFC class has no corresponding virtual slots or setup-hook body,
    // so clear those flags instead of passing an invalid or mis-dispatched hook.
    psd->Flags = dwFlags & ~0x42000UL;
    if (impl__AfxHelpEnabled__YAHXZ()) {
        psd->Flags |= PSD_SHOWHELP;
    }
}
CPageSetupDialog::~CPageSetupDialog() {
    auto* psd = PageSetupData(this);
    if (psd->hDevMode != nullptr) {
        GlobalFree(psd->hDevMode);
        psd->hDevMode = nullptr;
    }
    if (psd->hDevNames != nullptr) {
        GlobalFree(psd->hDevNames);
        psd->hDevNames = nullptr;
    }
}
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
// Retail GetDevMode returns GlobalLock(hDevMode), not the HGLOBAL handle
// (mfc140u RVA 0x218ac0).
void* CPageSetupDialog::GetDevMode() const {
    HGLOBAL hDevMode = PageSetupData(this)->hDevMode;
    return hDevMode != nullptr ? GlobalLock(hDevMode) : nullptr;
}
// Symbol: ??0CPageSetupDialog@@QEAA@KPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CPageSetupDialog__QEAA_KPEAVCWnd___Z(
        void* p, unsigned long dwFlags, CWnd* pParentWnd) {
    return new (p) CPageSetupDialog(dwFlags, pParentWnd);
}
