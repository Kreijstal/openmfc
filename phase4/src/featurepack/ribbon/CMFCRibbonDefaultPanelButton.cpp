// CMFCRibbonDefaultPanelButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
extern "C" void impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButton*,const CMFCRibbonBaseElement*);

extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC);
extern "C" void* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
    void* pPanel, void* pButton);

// The retail constructor at RVA 0x115650 (mfc140u) stores the panel at +0x278
// and clears the icon handle at +0x270; CreateObject allocates 0x280 bytes
// (RVA 0x115610). Keep only this verified derived tail; inherited state stays
// opaque and current bodies do not access it.
struct CMFCRibbonDefaultPanelButtonRetailTail {
    unsigned char inheritedAndBaseState[0x270];
    HICON m_hIcon;
    void* m_pPanel;
};
static_assert(offsetof(CMFCRibbonDefaultPanelButtonRetailTail, m_hIcon) == 0x270,
              "retail CMFCRibbonDefaultPanelButton icon offset");
static_assert(offsetof(CMFCRibbonDefaultPanelButtonRetailTail, m_pPanel) == 0x278,
              "retail CMFCRibbonDefaultPanelButton panel offset");
static_assert(sizeof(CMFCRibbonDefaultPanelButtonRetailTail) == 0x280,
              "retail CMFCRibbonDefaultPanelButton size");

// Symbol: ??0CMFCRibbonDefaultPanelButton@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonDefaultPanelButton__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, void* pPanel) {
    // Retail 0x115650.
    openmfc::ribbon::ConstructEmbeddedElement(pThis,g_retailVft_CMFCRibbonDefaultPanelButton,0x280,true);
    openmfc::ribbon::Field<void*>(pThis,0x278)=pPanel;return pThis;
}

// Symbol: ?CopyFrom@CMFCRibbonDefaultPanelButton@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonDefaultPanelButton__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement& source) {
    // Retail 0x1156d0.
    using namespace openmfc::ribbon;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(static_cast<CMFCRibbonButton*>(pThis),&source);
    auto* panel=Field<CMFCRibbonPanel*>(&source,0x278);Field<void*>(pThis,0x278)=panel;
    Field<void*>(pThis,0xe0)=Field<void*>(&source,0xe0);
    if(panel) Field<CString>(pThis,0xb8)=panel->m_strName;
}

// Symbol: ?CreateObject@CMFCRibbonDefaultPanelButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonDefaultPanelButton__SAPEAVCObject__XZ() {
    // Retail 0x115610.
    return impl___0CMFCRibbonDefaultPanelButton__QEAA_PEAVCMFCRibbonPanel___Z(::operator new(0x280),nullptr);
}

// Retail RVA 0x1159c0 (mfc140u) dispatches to a qualifying original element;
// otherwise it uses the visual-manager path when the icon is null, or scales
// and draws the icon. The inherited button state and rendering infrastructure
// needed by those paths are not modeled here.
// TODO(clean-room): image drawing depends on missing ribbon-button/rendering state.
// Symbol: ?DrawImage@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    void* pThis, CDC* pDC, int type, const CRect* rectImage) {
    (void)pThis;
    (void)pDC;
    (void)type;
    (void)rectImage;
}

// Retail RVA 0x115690 (mfc140u) obtains the visual manager through its private
// lazy helper and dispatches slot +0x468 with pDC and this. Reuse the existing
// CMFCRibbonButton OnDraw thunk, which obtains OpenMFC's visual manager and
// calls OnDrawRibbonDefaultPaneButton. Its null guards and the local renderer
// are OpenMFC deviations from the retail dispatch.
// Symbol: ?OnDraw@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(
        static_cast<CMFCRibbonButton*>(pThis), pDC);
}

// Retail RVA 0x1158a0 (mfc140u) saves/clears the flag at +0x148, adjusts a
// rectangle, invokes the drawing virtuals, then restores the flag and releases
// a CString-related temporary. The required ribbon/button state is not modeled.
// TODO(clean-room): list rendering requires missing state and draw dispatch.
// Symbol: ?OnDrawOnList@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    (void)pThis;
    (void)pDC;
    (void)strText;
    (void)nTextOffset;
    (void)rect;
    (void)bIsSelected;
    (void)bHighlighted;
}

// The ANSI-twin entry RVA 0x116a40 (mfc140) dispatches through virtual slots
// +0x1c8 and +0x288, checks panel state at +0x278/+0x10c, and may call
// SendMessageA through IAT slot 0x1802c5378 (resolved USER32.dll!SendMessageA)
// on the HWND at +0x108/+0x40 with WM_KEYDOWN/VK_DOWN. Those inherited fields
// and dispatch targets are not modeled here, so keep this as a stub. The
// Unicode RVA map does not resolve this export; its argument is a key code.
// Symbol: ?OnKey@CMFCRibbonDefaultPanelButton@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(
    void* pThis, int nChar) {
    (void)pThis;
    (void)nChar;
    return 0;
}

// The ANSI-twin entry RVA 0x1164d0 (mfc140) calls the base-element mouse-down
// handler at RVA 0x10060 (mfc140), then dispatches vtable slot +0x288. The base
// handler uses additional unmodeled ribbon state. The Unicode RVA map does not
// resolve this export. CPoint is an 8-byte MS ABI aggregate and is represented
// by long long here, so this remains a stub rather than a partial interaction.
// Symbol: ?OnLButtonDown@CMFCRibbonDefaultPanelButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonDefaultPanelButton__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
}

// The ANSI-twin entry RVA 0x116500 (mfc140) tail-jumps to
// CMFCRibbonPanel::ShowPopup (entry RVA 0x11da30, mfc140), passing the panel
// at +0x278 as RCX and this as RDX. The Unicode RVA map does not resolve this
// export. Forward that exact call; OpenMFC's ShowPopup thunk currently returns
// null, so the popup itself remains unavailable in this build.
// Symbol: ?OnShowPopupMenu@CMFCRibbonDefaultPanelButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonDefaultPanelButton__UEAAXXZ(
    void* pThis) {
    auto* tail = static_cast<CMFCRibbonDefaultPanelButtonRetailTail*>(pThis);
    (void)impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
        tail->m_pPanel, pThis);
}

// The ANSI-twin entry RVA 0x116510 (mfc140) calls inherited
// CMFCRibbonButton::SetACCData (entry RVA 0xe8fb0, mfc140). If that call
// returns FALSE, the derived method skips its remaining writes but still
// returns TRUE; otherwise it fills accessibility role/state/location data
// using button/panel geometry and virtual state, then returns TRUE. The Unicode
// RVA map does not resolve this export. CAccessibilityData is modeled, but the
// required inherited state is not, so retain the stub rather than write bad data.
// Symbol: ?SetACCData@CMFCRibbonDefaultPanelButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonDefaultPanelButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParentWnd, CAccessibilityData& data) {
    (void)pThis;
    (void)pParentWnd;
    (void)data;
    return 0;
}

