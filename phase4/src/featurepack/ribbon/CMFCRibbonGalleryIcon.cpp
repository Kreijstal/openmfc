// CMFCRibbonGalleryIcon — OpenMFC implementation.
// Sources: retail mfc140u disassembly; local layout below is pinned to those bodies.

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>

namespace {
template <typename Fn>
Fn RibbonVirtual(void* pThis, std::size_t byteOffset) {
    void** vtable = *reinterpret_cast<void***>(pThis);
    return reinterpret_cast<Fn>(vtable[byteOffset / sizeof(void*)]);
}
} // namespace

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(
    void* pThis, long long point);

// Retail mfc140u RVA 0x111720.
// Symbol: ??0CMFCRibbonGalleryIcon@@QEAA@PEAVCMFCRibbonGallery@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryIcon__QEAA_PEAVCMFCRibbonGallery__H_Z(
    void* pThis, void* pGallery, int flags) {
    auto* p = new(pThis) CMFCRibbonGalleryIcon();
    p->m_pOwner = static_cast<CMFCRibbonGallery*>(pGallery); p->m_nIndex = flags;
    if (p->m_pOwner) p->m_pParent = p->m_pOwner->m_pParent;
    return p;
}

// Retail mfc140u RVA 0x111db0.
// Symbol: ?CopyFrom@CMFCRibbonGalleryIcon@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryIcon__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource) {
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis, pSource);
    auto* destination = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    const auto* source = static_cast<const CMFCRibbonGalleryIcon*>(pSource);
    destination->m_nIndex = source->m_nIndex;
    destination->m_pOwner = source->m_pOwner;
    destination->m_bIsChecked = source->m_bIsChecked;
}

// Retail mfc140u RVA 0x1116e0.
// Symbol: ?CreateObject@CMFCRibbonGalleryIcon@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonGalleryIcon__SAPEAVCObject__XZ() {
    return new CMFCRibbonGalleryIcon();
}

// RVA 0xe0b0 (mfc140u) dispatches vtable byte offset 0x200 on this with the
// CSize result buffer and CDC argument, then returns that result buffer.
// Symbol: ?GetCompactSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, CSize* pResult, CDC* pDC) {
    using DispatchFn = void (MS_ABI *)(void*, CSize*, CDC*);
    RibbonVirtual<DispatchFn>(pThis, 0x200)(pThis, pResult, pDC);
    return pResult;
}

// Retail mfc140u RVA 0x112060.
// Symbol: ?GetDescription@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetDescription_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const void* pThis, void* pResult) {
    using DispatchFn = void (MS_ABI *)(void*, void*, const void*);
    void* pOwner = static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    RibbonVirtual<DispatchFn>(pOwner, 0x538)(pOwner, pResult, pThis);
    return pResult;
}

// Retail mfc140u RVA 0x111e00.
// Symbol: ?GetRegularSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, CSize* pResult, CDC* pDC) {
    void* pOwner = static_cast<CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, CSize*, CDC*);
    RibbonVirtual<DispatchFn>(pOwner, 0x528)(pOwner, pResult, pDC);
    if (static_cast<CMFCRibbonGallery*>(pOwner)->m_bSmallIcons == 0) {
        auto* components = reinterpret_cast<std::uint32_t*>(pResult);
        components[0] += 8;
        components[1] += 8;
    }
    return pResult;
}

// Retail mfc140u RVA 0x112030.
// Symbol: ?GetToolTipText@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__GetToolTipText_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const void* pThis, void* pResult) {
    using DispatchFn = void (MS_ABI *)(void*, void*, const void*);
    void* pOwner = static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    RibbonVirtual<DispatchFn>(pOwner, 0x530)(pOwner, pResult, pThis);
    return pResult;
}

// Retail mfc140u RVA 0x111e70.
// Symbol: ?IsAutoRepeatMode@CMFCRibbonGalleryIcon@@MEBAHAEAH@Z
extern "C" int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonGalleryIcon__MEBAHAEAH_Z(
    const void* pThis, int* nDelay) {
    (void)nDelay;
    const std::uint32_t adjusted =
        static_cast<std::uint32_t>(static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex) + 2U;
    return adjusted <= 1U;
}

// Retail mfc140u RVA 0x111e50.
// Symbol: ?IsFirst@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsFirst_CMFCRibbonGalleryIcon__QEBAHXZ(const void* pThis) {
    return static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex == -1;
}

// Retail mfc140u RVA 0x111e60.
// Symbol: ?IsLast@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsLast_CMFCRibbonGalleryIcon__QEBAHXZ(const void* pThis) {
    return static_cast<const CMFCRibbonGalleryIcon*>(pThis)->m_nIndex == -3;
}

// Retail mfc140u RVA 0x111ed0.
// Symbol: ?OnAddToQAToolbar@CMFCRibbonGalleryIcon@@MEAAHAEAVCMFCRibbonQuickAccessToolBar@@@Z
extern "C" int MS_ABI impl__OnAddToQAToolbar_CMFCRibbonGalleryIcon__MEAAHAEAVCMFCRibbonQuickAccessToolBar___Z(
    void* pThis, void* pQAT) {
    void* pOwner = static_cast<CMFCRibbonGalleryIcon*>(pThis)->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, void*);
    RibbonVirtual<DispatchFn>(pOwner, 0x370)(pOwner, pQAT);
    return 1;
}

// Retail mfc140u RVA 0x111e90.
// Symbol: ?OnAutoRepeat@CMFCRibbonGalleryIcon@@MEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CMFCRibbonGalleryIcon__MEAAHXZ(void* pThis) {
    auto* pIcon = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    if (pIcon->m_bIsDisabled != 0) {
        return 0;
    }
    void* pOwner = pIcon->m_pOwner;
    using DispatchFn = void (MS_ABI *)(void*, void*);
    RibbonVirtual<DispatchFn>(pOwner, 0x520)(pOwner, pThis);
    return 1;
}

// Stub: RVA 0x111c40 (mfc140u) performs a multi-stage gallery click, including
// palette hit-testing and popup/command dispatch; those gallery and popup
// behaviors are not modeled by the available thunks.
// Symbol: ?OnClick@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
}

// Stub: RVA 0x111a10 (mfc140u) performs visual-state checks, palette drawing,
// and multiple drawing/visual-manager dispatches; the relevant UI pipeline is
// not modeled by this file's available layouts and thunks.
// Symbol: ?OnDraw@CMFCRibbonGalleryIcon@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonGalleryIcon__MEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    (void)pThis;
    (void)pDC;
}

// Stub: the Unicode --u lookup did not resolve this export. Its ANSI twin at
// RVA 0x112c90 (mfc140.dll) has multi-path highlight and popup dispatch that
// depends on unmodeled gallery and menu state.
// Symbol: ?OnHighlight@CMFCRibbonGalleryIcon@@MEAAXH@Z
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonGalleryIcon__MEAAXH_Z(
    void* pThis, int highlight) {
    (void)pThis;
    (void)highlight;
}

// Retail mfc140u RVA 0x111d50.
// Symbol: ?OnLButtonDown@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    auto* icon = static_cast<CMFCRibbonGalleryIcon*>(pThis);
    if (icon->m_nIndex != -3) {
        impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(pThis, point);
        return;
    }

    icon->m_bIsPressed = 0;
    icon->m_bIsHighlighted = 0;
    using IconDispatchFn = void (MS_ABI *)(void*, long long);
    RibbonVirtual<IconDispatchFn>(pThis, 0x380)(pThis, point);
    void* owner = icon->m_pOwner;
    using OwnerDispatchFn = void (MS_ABI *)(void*);
    RibbonVirtual<OwnerDispatchFn>(owner, 0x288)(owner);
}

// Stub: the Unicode --u lookup did not resolve this export. Its ANSI twin at
// RVA 0x112570 (mfc140.dll) fills accessibility fields, creates/releases
// CString values, and queries several virtual properties; that path has not
// been faithfully transcribed in this thunk.
// Symbol: ?SetACCData@CMFCRibbonGalleryIcon@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonGalleryIcon__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, void* pParent, void* pData) {
    (void)pThis;
    (void)pParent;
    (void)pData;
    return 0;
}
