#include "detail/RibbonRetailVtables.h"
// CMFCRibbonColorButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>

// These are existing method thunks, not C++ member calls: CString storage in the
// retail object is manipulated through its CSimpleStringT/CStringT exports.
extern "C" void MS_ABI impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
    void* pThis, const wchar_t* psz);
extern "C" int MS_ABI impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
    void* pThis, wchar_t ch);
extern "C" void* MS_ABI impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(
    void* pThis);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement* pThis, CWnd* pParent, CAccessibilityData& data);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
    CMFCRibbonBaseElement* pThis, int index);

// Retail mfc140u RVA 0xf3f70.
extern double OpenMfcRibbonImageScale();
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(void*, long long);

// Retail mfc140u RVA 0xf3f70.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHHHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHHHK_Z(
    void* pThis, int id, const wchar_t* text, int red, int green, int blue, int alpha) {
    auto* p=new(pThis) CMFCRibbonColorButton();
    p->m_nID=id; p->SetText(text); p->m_nSmallImageIndex=red; p->m_nLargeImageIndex=green;
    p->m_bSimpleButtonLook=blue; p->m_Color=static_cast<COLORREF>(alpha); return p;
}

// Retail mfc140u RVA 0xf3df0.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@IPEB_WHK@Z
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_IPEB_WHK_Z(
    void* pThis, UINT id, const wchar_t* text, BOOL simpleLook, COLORREF color) {
    auto* p = new(pThis) CMFCRibbonColorButton();
    p->m_nID = id; p->SetText(text); p->m_bSimpleButtonLook = simpleLook; p->m_Color = color;
    return p;
}

// Retail mfc140u RVA 0xf3c30.
// Symbol: ??0CMFCRibbonColorButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonColorButton__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCRibbonColorButton();
}

// Retail mfc140u RVA 0xf41b0.
// Symbol: ??1CMFCRibbonColorButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonColorButton__UEAA_XZ(void* pThis) { static_cast<CMFCRibbonColorButton*>(pThis)->CMFCRibbonColorButton::~CMFCRibbonColorButton(); }

// RVA 0xf52d0 (mfc140u) returns immediately for an empty list; otherwise it
// appends colors, calls CMFCRibbonGallery::AddGroup(name, count), records the
// group's icon range, and marks groups present. AddGroup only updates gallery
// group state when its +0x4e0 built flag is set; that sibling thunk is currently
// a stub, so the gallery-group registration is absent here.
// Symbol: ?AddColorsGroup@CMFCRibbonColorButton@@QEAAXPEB_WAEBV?$CList@KK@@H@Z
extern "C" void MS_ABI impl__AddColorsGroup_CMFCRibbonColorButton__QEAAXPEB_WAEBV__CList_KK__H_Z(
    void* /*pThis*/, const wchar_t* /*name*/, const void* /*colors*/, int /*contiguousColumns*/) {}

// RVA 0xf4100 (mfc140u) initializes color/flag defaults and delegates remaining
// array and size initialization to internal helpers; the gallery/base layout is
// not modeled.
// Symbol: ?CommonInit@CMFCRibbonColorButton@@IEAAXXZ
extern "C" int MS_ABI impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(void*, void*);
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonColorButton__IEAAXXZ(void* pThis) {
    auto* p = static_cast<CMFCRibbonColorButton*>(pThis);
    p->m_ColorAutomatic = 0; p->m_ColorHighlighted = COLORREF(-1);
    p->m_bIsAutomaticButtonOnTop = TRUE; p->m_bIsAutomaticButtonBorder = FALSE;
    p->m_bIsDefaultCommand = TRUE; p->m_bIsOwnerDraw = TRUE; p->m_bDefaultButtonStyle = FALSE;
    p->m_bIsButtonMode = TRUE; p->m_bSmallIcons = TRUE; p->m_nIconsInRow = 5;
    p->m_bIsAutomaticButton = p->m_bIsOtherButton = p->m_bHasGroups = p->m_bSimpleButtonLook = FALSE;
    p->m_Colors.RemoveAll();
    impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(nullptr, &p->m_Colors);
    p->m_pOtherButton = p->m_pAutoButton = nullptr;
        CSize box(22,22); long long packed; std::memcpy(&packed,&box,sizeof(packed));
    impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(p,packed);
}

// RVA 0xf48d0 (mfc140u) first calls CMFCRibbonGallery::CopyFrom, then copies
// color-button members only when the source passes the runtime-class check;
// otherwise it returns after the base call. The gallery CopyFrom thunk is a
// stub, and its source/base layouts and array ownership are not modeled here.
// Symbol: ?CopyFrom@CMFCRibbonColorButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonColorButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    void* /*pThis*/, const void* /*source*/) {}

// Retail mfc140u RVA 0xf3be0.
// Symbol: ?CreateObject@CMFCRibbonColorButton@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCRibbonColorButton__SAPEAVCObject__XZ() {
    return new CMFCRibbonColorButton();
}

// RVA 0xf42d0 (mfc140u) immediately forwards to CMFCRibbonButton::DrawImage
// when the simple-button-look flag at +0x594 is set. Otherwise it adjusts the
// rectangle for DPI/RTL state, draws palette content, and calls this object's
// vtable entry at byte offset +0x1c8 (slot 57); the full drawing state is not modeled.
// Symbol: ?DrawImage@CMFCRibbonColorButton@@MEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonColorButton__MEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    void* /*pThis*/, void* /*pDC*/, int /*imageType*/, const void* /*rectImage*/) {}

// Retail mfc140u RVA 0xf4760.
// Symbol: ?EnableAutomaticButton@CMFCRibbonColorButton@@QEAAXPEB_WKH0HH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCRibbonColorButton__QEAAXPEB_WKH0HH_Z(
    void* pThis, const wchar_t* label, unsigned long colorAutomatic,
    int enable, const wchar_t* toolTip, int onTop, int drawBorder) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    const wchar_t* effectiveLabel = label ? label : L"";
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strAutomaticButtonLabel, effectiveLabel);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strAutomaticButtonToolTip, toolTip ? toolTip : effectiveLabel);
    impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
        &self->m_strAutomaticButtonToolTip, L'&');
    self->m_ColorAutomatic = static_cast<std::uint32_t>(colorAutomatic);
    self->m_bIsAutomaticButton = enable;
    self->m_bIsAutomaticButtonOnTop = onTop;
    self->m_bIsAutomaticButtonBorder = drawBorder;
}

// Retail mfc140u RVA 0xf4830.
// Symbol: ?EnableOtherButton@CMFCRibbonColorButton@@QEAAXPEB_W0@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCRibbonColorButton__QEAAXPEB_W0_Z(
    void* pThis, const wchar_t* label, const wchar_t* toolTip) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    self->m_bIsOtherButton = label != nullptr;
    const wchar_t* effectiveLabel = label ? label : L"";
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strOtherButtonLabel, effectiveLabel);
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(
        &self->m_strOtherButtonToolTip, toolTip ? toolTip : effectiveLabel);
    impl__Remove___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAH_W_Z(
        &self->m_strOtherButtonToolTip, L'&');
}

// Retail mfc140u RVA 0xf5280.
// Symbol: ?GetColorByIndex@CMFCRibbonColorButton@@IEBAKH@Z
extern "C" unsigned long MS_ABI impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(
    const void* pThis, int index) {
    const auto* self = static_cast<const CMFCRibbonColorButton*>(pThis);
    if (index < 0) return 0xffffffffUL;
    if (static_cast<std::int64_t>(index) < self->m_Colors.GetSize()) {
        return self->m_Colors.GetData()[index];
    }
    const std::int64_t documentIndex =
        static_cast<std::int64_t>(index) - self->m_Colors.GetSize();
    if (documentIndex >= self->m_DocumentColors.GetSize()) return 0xffffffffUL;
    return self->m_DocumentColors.GetData()[documentIndex];
}

// Retail mfc140u RVA 0xf4bd0.
// Symbol: ?GetHighlightedColor@CMFCRibbonColorButton@@QEBAKXZ
extern "C" unsigned long MS_ABI impl__GetHighlightedColor_CMFCRibbonColorButton__QEBAKXZ(
    const void* pThis) {
    return static_cast<const CMFCRibbonColorButton*>(pThis)->m_ColorHighlighted;
}

// RVA 0xf5640 (mfc140u) maps the icon index to a color, looks up the color-name
// table or formats an RGB fallback, and otherwise delegates to the base tooltip.
// The color-name table and full CString/base-gallery behavior are unavailable;
// this conservative stub constructs an empty CString result.
// Symbol: ?GetIconToolTip@CMFCRibbonColorButton@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEBVCMFCRibbonGalleryIcon@@@Z
extern "C" void* MS_ABI impl__GetIconToolTip_CMFCRibbonColorButton__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    void* pRet, const void* /*pThis*/, const void* /*pIcon*/) {
    return impl___0__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAA_XZ(pRet);
}

// Retail mfc140u RVA 0xf5610.
// Symbol: ?NotifyHighlightListItem@CMFCRibbonColorButton@@MEAAXH@Z
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonColorButton__MEAAXH_Z(
    void* pThis, int index) {
    auto* self = static_cast<CMFCRibbonColorButton*>(pThis);
    self->m_ColorHighlighted = static_cast<std::uint32_t>(
        impl__GetColorByIndex_CMFCRibbonColorButton__IEBAKH_Z(pThis, index));
    impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(
        static_cast<CMFCRibbonBaseElement*>(pThis), index);
}

// RVA 0xf5240 (mfc140u) updates the selected color for valid icon indices and
// then forwards the click to CMFCRibbonGallery; that sibling thunk is a stub.
// Symbol: ?OnClickPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCMFCRibbonGalleryIcon@@@Z
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    void* /*pThis*/, void* /*icon*/) {}

// RVA 0xf5120 (mfc140u) recognizes the stored other/automatic button objects;
// the other-button path runs a temporary menu-command selection flow and returns
// TRUE, while the automatic-button path updates its selection state but returns
// FALSE. The popup/menu and temporary command-routing infrastructure is absent.
// Symbol: ?OnClickPaletteSubItem@CMFCRibbonColorButton@@MEAAHPEAVCMFCRibbonButton@@PEAVCMFCRibbonPanelMenuBar@@@Z
extern "C" int MS_ABI impl__OnClickPaletteSubItem_CMFCRibbonColorButton__MEAAHPEAVCMFCRibbonButton__PEAVCMFCRibbonPanelMenuBar___Z(
    void* /*pThis*/, void* /*button*/, void* /*menuBar*/) {
    return 0;
}

// RVA 0xf4c70 (mfc140u) distinguishes palette icons from special-button paths,
// queries the icon at vtable byte offset +0x1b0 (slot 54), adjusts the icon
// rectangle for selection/group state, then dispatches through byte offset
// +0x5a0 (slot 180) on the object returned by the helper at RVA 0x9774
// (mfc140u). Those objects and drawing state are not modeled here.
// Symbol: ?OnDrawPaletteIcon@CMFCRibbonColorButton@@MEAAXPEAVCDC@@VCRect@@HPEAVCMFCRibbonGalleryIcon@@K@Z
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    void* /*pThis*/, void* /*pDC*/, const void* /*rect*/, int /*iconIndex*/,
    void* /*icon*/, unsigned long /*textColor*/) {}

// The Unicode symbol is absent from the --u map; its ANSI twin at RVA 0xf59f0
// (mfc140) builds palette icons and automatic/other popup buttons, then updates
// gallery layout. Those gallery/menu layouts and callback paths are not modeled.
// Symbol: ?OnShowPopupMenu@CMFCRibbonColorButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ(void* /*pThis*/) {}

// Retail mfc140u RVA 0xf5430.
// Symbol: ?RemoveAllColorGroups@CMFCRibbonColorButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllColorGroups_CMFCRibbonColorButton__QEAAXXZ(
    void* pThis) {
    auto* p = static_cast<CMFCRibbonColorButton*>(pThis);
    p->m_Colors.RemoveAll(); p->m_arContColumnsRanges.RemoveAll(); p->m_bHasGroups = FALSE;
    reinterpret_cast<void (MS_ABI*)(void*)>((*static_cast<void***>(pThis))[0x510/8])(pThis);
}

// Retail mfc140u RVA 0xf46b0.
// Symbol: ?SetACCData@CMFCRibbonColorButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonColorButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParent, CAccessibilityData* pData) {
    if (!pThis || !pData) return FALSE;

    (void)impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        static_cast<CMFCRibbonBaseElement*>(pThis), pParent, *pData);

    const auto color = static_cast<const CMFCRibbonColorButton*>(pThis)->m_Color;
    wchar_t rgb[32];
    std::swprintf(rgb, sizeof(rgb) / sizeof(rgb[0]), L"RGB(%u, %u, %u)",
        color & 0xffu, (color >> 8) & 0xffu, (color >> 16) & 0xffu);
    pData->m_nAccRole = 0x3a;
    impl__SetString___CSimpleStringT__W_00_ATL__QEAAXPEB_W_Z(&pData->m_strAccName, rgb);
    return TRUE;
}

// The Unicode symbol is absent from the --u map; the ANSI twin at RVA 0xf6070
// (mfc140) scales CSize using module DPI state, writes +0x5d0 and updates gallery
// sizing fields at +0x350/+0x354. The DPI state and gallery sizing path are not
// modeled here.
// Symbol: ?SetColorBoxSize@CMFCRibbonColorButton@@QEAAXVCSize@@@Z
extern "C" void MS_ABI impl__SetColorBoxSize_CMFCRibbonColorButton__QEAAXVCSize___Z(
    void* pThis, long long sizeBox) {

    auto* p=static_cast<CMFCRibbonColorButton*>(pThis);
    CSize size; std::memcpy(&size,&sizeBox,sizeof(size));
    double scale=OpenMfcRibbonImageScale();
    if (scale!=1.) { size.cx=static_cast<int>(size.cx*scale+.5); size.cy=static_cast<int>(size.cy*scale+.5); }
    p->m_sizeBox=size;
    if (p->m_bHasGroups && p->m_arContColumnsRanges.GetSize()>0) size.cy-=3;
    *reinterpret_cast<CSize*>(reinterpret_cast<char*>(&p->m_imagesPalette)+0x68)=size;
}

// The ANSI twin at RVA 0xf57a0 (mfc140) stores the label and replaces the
// document-color array. This class's constructors are currently no-op thunks,
// so its CString/CArray subobjects are not initialized for safe mutation here.
// Keep this entry stubbed rather than calling CString/CArray operations on
// potentially uninitialized storage.
// Symbol: ?SetDocumentColors@CMFCRibbonColorButton@@QEAAXPEB_WAEAV?$CList@KK@@@Z
extern "C" void MS_ABI impl__SetDocumentColors_CMFCRibbonColorButton__QEAAXPEB_WAEAV__CList_KK___Z(
    void* /*pThis*/, const wchar_t* /*label*/, void* /*colors*/) {}

// The Unicode symbol is absent from the --u map; the ANSI twin at RVA 0xf5730
// (mfc140) optionally sets a default box size, clears the regular-color array,
// and copies palette entries. The CPalette-to-array path is not modeled here.
// Symbol: ?SetPalette@CMFCRibbonColorButton@@QEAAXPEAVCPalette@@@Z
extern "C" void MS_ABI impl__SetPalette_CMFCRibbonColorButton__QEAAXPEAVCPalette___Z(
    void* /*pThis*/, void* /*palette*/) {}

// The Unicode symbol is absent from the --u map; the ANSI twin at RVA 0xf5100
// (mfc140) updates the selected color, propagates it to related ribbon elements,
// and invalidates the owning UI. Those parent and element layouts are not modeled.
// Symbol: ?UpdateColor@CMFCRibbonColorButton@@QEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(
    void* /*pThis*/, unsigned long /*color*/) {}
