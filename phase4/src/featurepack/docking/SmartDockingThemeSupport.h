#pragma once
// Shared by the CSmartDocking*.cpp marker files only (CSmartDockingStandaloneGuide,
// CSmartDockingStandaloneGuideWnd, CSmartDockingGroupGuide,
// CSmartDockingGroupGuidesManager, CSmartDockingGroupGuidesWnd).
//
// SdTheme() is retail's unexported "current smart-docking theme" helper, entry
// RVA 0x12ee88 (mfc140u), transcribed:
//     if (CDockingManager::m_SDParams.m_uiMarkerBmpResID[0] != 0)  // VA 0x1803c15d8 = m_SDParams + 0x28
//         return 0;                                                 // AFX_SDT_DEFAULT
//     if (m_SDTheme != 0) return m_SDTheme;                         // unexported int, VA 0x1803be20c
//     return CMFCVisualManager::GetInstance()->GetSmartDockingTheme();   // 0x9774, vslot 120 (+0x3c0)
// m_SDTheme is the value CDockingManager::SetDockingMode stores (mfc140.dll twin
// 0x4da50 writes the same global, VA 0x1803b6f6c, that the mfc140 twin of this
// helper reads); OpenMFC keeps it
// in openmfc::docking_state::DockingSmartTheme() (detail/DockingState.h), which
// CDockingManager.cpp's SetDockingMode writes.
//
// Visual-manager slot 120, read from the retail vftables (mfc140u): CMFCVisualManager
// 0x18031c128, Office2003 0x18031c770, VS2005 0x18031dbd0, Windows 0x18031e908 and
// Windows7 0x18031ef80 all hold 0x3a60 (`mov $1,%eax; ret`); VS2008 0x18031e268 (and
// Office2007, see CMFCVisualManagerOffice2007.cpp) hold 0x1ad0d0 =
// ?GetSmartDockingTheme@CMFCVisualManagerOffice2007@@.
// DEVIATIONS: (1) OpenMFC's visual managers are OpenMFC C++ objects whose vtables do
// not follow the retail slot order, so slot 120 is resolved by runtime class
// (CMFCVisualManagerOffice2007 / CMFCVisualManagerVS2008 -> the 0x1ad0d0 thunk,
// anything else -> 1); a client-derived manager overriding GetSmartDockingTheme is
// not reached.  (2) GetInstance()'s lazy creation of a default manager is not
// reproduced; with no manager the answer is the one the default (base) manager
// would give, 1.

#include "detail/CSmartDockingInfoSupport.h"
#include "detail/DockingState.h"

#include <cstring>
#include "detail/VirtualCall.h"

extern "C" S_Csmartdockinginfo impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A;   // CDockingManager.cpp
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;                         // core/runtime/StaticData.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__GetSmartDockingTheme_CMFCVisualManagerOffice2007__UEAA_AW4AFX_SMARTDOCK_THEME__XZ(void* pThis);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerVS2005__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCVisualManagerWindows7__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z(
    CMFCVisualManager* pThis, unsigned long& clrBaseGroupBackground, unsigned long& clrBaseGroupBorder);
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z(
    CMFCVisualManagerOffice2003* pThis, unsigned long& clrBaseGroupBackground, unsigned long& clrBaseGroupBorder);
extern "C" void MS_ABI impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z(
    CMFCVisualManagerOfficeXP* pThis, unsigned long* pclrBaseGroupBackground, unsigned long* pclrBaseGroupBorder);

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];   // featurepack/CMFC_misc_stubs.cpp
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);   // core/runtime/AFX_GLOBAL_DATA.cpp

namespace {

// The inlined GetGlobalData() prologue retail repeats before afxGlobalData reads:
//     if (!afxGlobalData.m_bInitialized) { afxGlobalData.Initialize(); afxGlobalData.m_bInitialized = TRUE; }
inline void SdEnsureGlobalData() {
    int bInit = 0;
    std::memcpy(&bInit, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, sizeof bInit);
    if (bInit == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        bInit = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, &bInit, sizeof bInit);
    }
}

inline int SdVisualManagerTheme() {
    CObject* pVM = static_cast<CObject*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVM == nullptr) return 1;   // deviation (2)
    CRuntimeClass* pOffice2007 = impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ();
    CRuntimeClass* pVS2008 = impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ();
    if ((pOffice2007 != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pVM, pOffice2007)) ||
        (pVS2008 != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pVM, pVS2008))) {
        return openmfc::detail::Virtual<120>(impl__GetSmartDockingTheme_CMFCVisualManagerOffice2007__UEAA_AW4AFX_SMARTDOCK_THEME__XZ)(pVM);
    }
    return 1;
}

inline bool SdVmIs(CObject* pVM, CRuntimeClass* pClass) {
    return pClass != nullptr && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pVM, pClass) != 0;
}

// CMFCVisualManager::GetInstance()->GetSmartDockingBaseGuideColors(bg, border):
// vslot 118 (+0x3b0).  Retail vftables (mfc140u): base 0x18031c128 -> 0x18b080;
// Office2003 0x18031c770, VS2005 0x18031dbd0, VS2008 0x18031e268, Office2007
// 0x18031ce98 -> 0x197160 (Office2003 body); OfficeXP 0x18031d588, Windows
// 0x18031e908, Windows7 0x18031ef80 -> 0x1b3200 (OfficeXP body).  Resolved by
// runtime class (every retail class named explicitly, since OpenMFC's class
// hierarchy need not match retail's), with the same two deviations as SdTheme(); with no manager the
// colours are left unwritten (the base thunk needs an object).
inline void SdGetBaseGuideColors(unsigned long& clrBackground, unsigned long& clrBorder) {
    CObject* pVM = static_cast<CObject*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVM == nullptr) return;
    if (SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerOffice2003__SAPEAUCRuntimeClass__XZ()) ||
        SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerVS2005__SAPEAUCRuntimeClass__XZ()) ||
        SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerVS2008__SAPEAUCRuntimeClass__XZ()) ||
        SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerOffice2007__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<118>(impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOffice2003__UEAAXAEAK0_Z)(
            reinterpret_cast<CMFCVisualManagerOffice2003*>(pVM), clrBackground, clrBorder);
    } else if (SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerOfficeXP__SAPEAUCRuntimeClass__XZ()) ||
               SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerWindows__SAPEAUCRuntimeClass__XZ()) ||
               SdVmIs(pVM, impl__GetThisClass_CMFCVisualManagerWindows7__SAPEAUCRuntimeClass__XZ())) {
        openmfc::detail::Virtual<118>(impl__GetSmartDockingBaseGuideColors_CMFCVisualManagerOfficeXP__MEAAXAEAK0_Z)(
            reinterpret_cast<CMFCVisualManagerOfficeXP*>(pVM), &clrBackground, &clrBorder);
    } else {
        openmfc::detail::Virtual<118>(impl__GetSmartDockingBaseGuideColors_CMFCVisualManager__UEAAXAEAK0_Z)(
            reinterpret_cast<CMFCVisualManager*>(pVM), clrBackground, clrBorder);
    }
}

inline int SdTheme() {
    if (impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A.m_uiMarkerBmpResID[0] != 0) return 0;
    const int theme = openmfc::docking_state::DockingSmartTheme();
    if (theme != 0) return theme;
    return SdVisualManagerTheme();
}

inline S_Csmartdockinginfo& SdParams() {
    return impl__m_SDParams_CDockingManager__1VCSmartDockingInfo__A;
}

} // namespace
