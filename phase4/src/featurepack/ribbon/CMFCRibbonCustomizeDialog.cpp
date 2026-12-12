// CMFCRibbonCustomizeDialog — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
#include <new>

extern void* const g_retailVft_CMFCRibbonCustomizeDialog[];
extern "C" void* MS_ABI impl___0CMFCPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(void*, const wchar_t*, CWnd*, unsigned int);
extern "C" void MS_ABI impl___1CMFCPropertySheet__UEAA_XZ(void*);
extern "C" void MS_ABI impl__AddPage_CMFCPropertySheet__QEAAXPEAVCPropertyPage___Z(void*, CPropertyPage*);
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizePropertyPage__QEAA_PEAVCMFCRibbonBar___Z(void*, void*);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);

namespace {
struct S_CMFCRibbonCustomizeDialog {
    unsigned char m_basePrefix[0xec];
    DWORD m_pshFlags;
    unsigned char m_baseRest[0x7230 - 0xf0];
    void* m_pPage;
};
static_assert(offsetof(S_CMFCRibbonCustomizeDialog, m_pshFlags) == 0xec);
static_assert(offsetof(S_CMFCRibbonCustomizeDialog, m_pPage) == 0x7230,
              "CMFCRibbonCustomizeDialog::m_pPage offset from mfc140u RVA 0xf9840");
static_assert(sizeof(S_CMFCRibbonCustomizeDialog) == 29240,
              "CMFCRibbonCustomizeDialog size from RuntimeClasses.cpp");
}

// Symbol: ??0CMFCRibbonCustomizeDialog@@QEAA@PEAVCWnd@@PEAVCMFCRibbonBar@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizeDialog__QEAA_PEAVCWnd__PEAVCMFCRibbonBar___Z(
    void* pThis, CWnd* parent, CMFCRibbonBar* ribbon) {
    // Retail mfc140u RVA 0xf9770: empty caption, PSH_NOAPPLYNOW, one owned page.
    impl___0CMFCPropertySheet__QEAA_PEB_WPEAVCWnd__I_Z(pThis, L"", parent, 0);
    *static_cast<void* const**>(pThis) = g_retailVft_CMFCRibbonCustomizeDialog;
    static_cast<S_CMFCRibbonCustomizeDialog*>(pThis)->m_pshFlags |= 0x80;
    try {
        // Retail RVA 0xf97af: null still reaches the store and AddPage below.
        void* page = impl___2_YAPEAX_K_Z(0x1cd0);
        try {
            if (page) impl___0CMFCRibbonCustomizePropertyPage__QEAA_PEAVCMFCRibbonBar___Z(page, ribbon);
        } catch (...) {
            ::operator delete(page);
            throw;
        }
        static_cast<S_CMFCRibbonCustomizeDialog*>(pThis)->m_pPage = page;
        impl__AddPage_CMFCPropertySheet__QEAAXPEAVCPropertyPage___Z(pThis, static_cast<CPropertyPage*>(page));
    } catch (...) {
        impl___1CMFCPropertySheet__UEAA_XZ(pThis);
        throw;
    }
    return pThis;
}
// Retail mfc140u RVA 0xf9840.
// Symbol: ??1CMFCRibbonCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCustomizeDialog__UEAA_XZ(void* pThis) {
    *static_cast<void* const**>(pThis) = g_retailVft_CMFCRibbonCustomizeDialog;
    if (void* page = static_cast<S_CMFCRibbonCustomizeDialog*>(pThis)->m_pPage)
        openmfc::ribbon::Call<void*>(page, 8, 1u);
    impl___1CMFCPropertySheet__UEAA_XZ(pThis);
}
