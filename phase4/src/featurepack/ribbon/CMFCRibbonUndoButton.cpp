#include "detail/RibbonRetailVtables.h"
// CMFCRibbonUndoButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(CMFCRibbonButton*,CMFCRibbonBaseElement*,int);
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    void* pThis, long long point);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement* pSource);
extern "C" void MS_ABI impl__Copy_CStringArray__QEAAXAEBV1__Z(
    CStringArray* pThis, const CStringArray* pSource);
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JPEB_W_Z(
    CStringArray* pThis, long long nIndex, const wchar_t* value);
extern "C" void MS_ABI impl__SetSize_CStringArray__QEAAX_J0_Z(
    CStringArray* pThis, long long nNewSize, long long nGrowBy);

// Retail mfc140u RVA 0x128810.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WHH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WHH_Z(
    void* pThis, int id, const wchar_t* text, int width, int height) {
    auto* p = new(pThis) CMFCRibbonUndoButton();
    p->m_nID = id; p->SetText(text); p->m_nSmallImageIndex = width; p->m_nLargeImageIndex = height;
    return p;
}

// Retail mfc140u RVA 0x128920.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@IPEB_WPEAUHICON__@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_IPEB_WPEAUHICON_____Z(
    void* pThis, int id, const wchar_t* text, void* icon) {
    auto* p = new(pThis) CMFCRibbonUndoButton();
    p->m_nID = id; p->SetText(text); p->m_hIcon = static_cast<HICON>(icon); return p;
}

// Retail mfc140u RVA 0x1286e0.
// Symbol: ??0CMFCRibbonUndoButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonUndoButton__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonUndoButton();
}

// Retail mfc140u RVA 0x128b90.
// Symbol: ??1CMFCRibbonUndoButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonUndoButton__UEAA_XZ(void* pThis) {
    static_cast<CMFCRibbonUndoButton*>(pThis)->CMFCRibbonUndoButton::~CMFCRibbonUndoButton();
}

// Retail mfc140u RVA 0x128c40.
// Symbol: ?AddUndoAction@CMFCRibbonUndoButton@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__AddUndoAction_CMFCRibbonUndoButton__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* lpszLabel) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
    p->m_arLabels.Add(CString(lpszLabel)); p->m_nIcons = static_cast<int>(p->m_arLabels.GetSize());
    p->m_sizeMaxText = CSize(0,0);
}

// Retail mfc140u RVA 0x128ca0.
// Symbol: ?CleanUpUndoList@CMFCRibbonUndoButton@@QEAAXXZ
extern "C" void MS_ABI impl__CleanUpUndoList_CMFCRibbonUndoButton__QEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
    p->m_arLabels.RemoveAll(); p->m_sizeMaxText = CSize(0,0);
}

// Retail mfc140u RVA 0x128a40.
// Symbol: ?CommonInit@CMFCRibbonUndoButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonUndoButton__IEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis);
    p->m_nActionNumber = -1; p->m_nIconsInRow = p->m_bIsButtonMode = p->m_bIsDefaultCommand = TRUE;
    p->m_sizeMaxText = CSize(0,0);
    if (!p->m_strCancel.LoadString(0x42cd)) p->m_strCancel = L"Cancel";
    if (!p->m_strUndoOne.LoadString(0x42cf)) p->m_strUndoOne = L"Undo 1 Action";
    if (!p->m_strUndoFmt.LoadString(0x42ce)) p->m_strUndoFmt = L"Undo %d Actions";
    auto* label = new CMFCRibbonButton(0, p->m_strCancel);
    OpenMfcInstallRetailVft_CRibbonUndoLabel(label);
    label->m_szMargin = CSize(0,0); label->m_bIsOnPaletteTop = FALSE;
    impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(p,label,-1);
}

// Retail mfc140u RVA 0x128e00.
// Symbol: ?CopyFrom@CMFCRibbonUndoButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonUndoButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const void* pSource) {
    impl__CopyFrom_CMFCRibbonGallery__MEAAXAEBVCMFCRibbonBaseElement___Z(pThis, static_cast<const CMFCRibbonBaseElement*>(pSource));
    auto* p = static_cast<CMFCRibbonUndoButton*>(pThis); const auto* src = static_cast<const CMFCRibbonUndoButton*>(pSource);
    p->m_arLabels.Copy(src->m_arLabels); p->m_nActionNumber = src->m_nActionNumber;
    p->m_nIcons = src->m_nIcons; p->m_sizeMaxText = src->m_sizeMaxText;
}

// Retail mfc140u RVA 0x1286a0.
// Symbol: ?CreateObject@CMFCRibbonUndoButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonUndoButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonUndoButton();
}

// Symbol: ?GetIconSize@CMFCRibbonUndoButton@@MEBA?AVCSize@@XZ
extern "C" void* MS_ABI impl__GetIconSize_CMFCRibbonUndoButton__MEBA_AVCSize__XZ(
    const void* pThis, void* pResult) {
    // Retail RVA 0x128e90 (mfc140u) reads eight bytes from this+0x4fc
    // into the hidden return buffer and returns that buffer.
    std::memcpy(pResult, static_cast<const std::uint8_t*>(pThis) + 0x4fc, sizeof(std::uint64_t));
    return pResult;
}

// Stub: retail at RVA 0x128ce0 (mfc140u) updates the action index, adjusts the
// selected gallery item, uses popup/panel state and then delegates to the base
// highlight handler. Those gallery and popup objects are not modeled here.
// STUB: needs constructed CString members (+0x508/+0x510/+0x518), the popup at +0x108 (CMFCRibbonPanelMenu +0x2f28 bar) and then tail-calls CMFCRibbonBaseElement::NotifyHighlightListItem (RVA 0x11ab0); the members it reads are not modeled.
// Symbol: ?NotifyHighlightListItem@CMFCRibbonUndoButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonUndoButton__MEAAXH_Z(
    void* pThis, int nIndex) {
    (void)pThis;
    (void)nIndex;
}

// Retail mfc140u RVA 0x128e80.
// Symbol: ?OnClick@CMFCRibbonUndoButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonUndoButton__MEAAXVCPoint___Z(
    void* pThis, long long point) {
    static_cast<CMFCRibbonUndoButton*>(pThis)->m_nActionNumber = -1;
    impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(pThis, point);
}

// Retail RVA 0x129000 (mfc140u) checks pButton with CObject::IsKindOf
// against the CMFCRibbonButton descriptor, dispatches this object's vtable
// slot 0x340 on a match, and returns 1; otherwise it returns 0. Both the
// runtime-class getter and IsKindOf thunk are available in OpenMFC.
// Symbol: ?OnClickPaletteSubItem@CMFCRibbonUndoButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonUndoButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    void* pThis, void* pButton, void* pMenuBar) {
    (void)pMenuBar;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            static_cast<const CObject*>(static_cast<CMFCRibbonButton*>(pButton)),
            impl__GetThisClass_CMFCRibbonButton__SAPEAUCRuntimeClass__XZ())) {
        return 0;
    }
    void** vtable = *reinterpret_cast<void***>(pThis);
    using DispatchFn = void (MS_ABI *)(void*);
    reinterpret_cast<DispatchFn>(vtable[0x340 / sizeof(void*)])(pThis);
    return 1;
}

// Stub: retail at RVA 0x128ea0 (mfc140u) manipulates CDC and gallery-icon
// state, calls multiple virtual drawing methods, and reads the undo-label
// array. Those drawing objects and virtual dispatches are not modeled.
// STUB: reads the labels through the retail CArray data/size (+0x528/+0x530), which OpenMFC's 8-byte CStringArray wrapper at +0x520 does not provide; also needs CDC/visual-manager virtual dispatch.
// Symbol: ?OnDrawPaletteIcon@CMFCRibbonUndoButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    void* pThis, void* pDC, const void* rectIcon, int nIconIndex,
    void* pIcon, unsigned long clrText) {
    (void)pThis;
    (void)pDC;
    (void)rectIcon;
    (void)nIconIndex;
    (void)pIcon;
    (void)clrText;
}

// Retail mfc140u RVA 0x129050 (ANSI twin 0x129db0 in mfc140) first calls a helper, then zeroes +0x4d4. If either cached CSize
// dimension at +0x4fc/+0x500 is nonzero, it skips the measurement path; if both
// are zero, it measures every m_arLabels entry (+0x520), then also measures the
// three CString members at +0x508/+0x510/+0x518. It caches the maximum dimensions
// and adds 10 to the width. Both paths set +0x4f8 to -1 and tail-jump to
// CMFCRibbonGallery::OnShowPopupMenu at RVA 0x114f70 (mfc140). This popup/layout
// pipeline is not modeled here.
// STUB: measures retail-CArray labels (+0x528/+0x530) and unconstructed CStrings (+0x508..+0x518), then tail-calls CMFCRibbonGallery::OnShowPopupMenu (RVA 0x1141e0), whose gallery state is not modeled.
// Symbol: ?OnShowPopupMenu@CMFCRibbonUndoButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ(
    void* pThis) {
    (void)pThis;
}

