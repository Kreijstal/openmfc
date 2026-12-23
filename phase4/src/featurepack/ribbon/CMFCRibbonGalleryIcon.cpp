// CMFCRibbonGalleryIcon — selectable palette entries and the scroll controls.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include "detail/RibbonGallery.h"
#include <oleacc.h>
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__NotifyHighlightListItem_CMFCRibbonColorButton__MEAAXH_Z(void*, int);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton*, const CMFCRibbonBaseElement&);
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void*, CMFCRibbonBaseElement*);
extern "C" CString* MS_ABI impl__GetIconDescription_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z(
    const CMFCRibbonGallery*, CString*, const CMFCRibbonGalleryIcon*);

CMFCRibbonGalleryIcon::CMFCRibbonGalleryIcon(CMFCRibbonGallery* gallery, int item)
    : owner(gallery), index(item) {
    if (!gallery) return;
    SetID(gallery->notifyPaletteID ? gallery->paletteID : gallery->GetID());
    SetParentCategory(gallery->GetParentCategory());
    SetParentRibbonBar(gallery->GetTopLevelRibbonBar());
    SetText(Tooltip());
}

CString CMFCRibbonGalleryIcon::Tooltip() const {
    if (!owner) return CString();
    if (index >= 0) {
        if (rs::IsKindOf(owner, "CMFCRibbonColorButton"))
            return static_cast<CMFCRibbonColorButton*>(owner)->ColorText(index);
        return index < owner->tooltips.GetCount() ? owner->tooltips[index] : CString();
    }
    CString label;
    if (index == -3) {
        if (!label.LoadString(0x42d5)) label = L"More";
    } else if (owner->imagesInColumn == 1) {
        label.Format(L"Row %d of %d", owner->scrollOffset + 1, owner->scrollTotal + 1);
    } else label = index == -1 ? L"Scroll up" : L"Scroll down";
    return label;
}

void CMFCRibbonGalleryIcon::Click() {
    if (!owner || bIsDisabled || rs::State(this).bIsDisabled) return;
    auto* entry = this;
    if (auto* original = GetOriginal(); rs::IsKindOf(original, "CMFCRibbonGalleryIcon"))
        entry = static_cast<CMFCRibbonGalleryIcon*>(original);
    if (!rs::IsOwnObject(owner)) rs::VSlot<void (*)(void*, void*)>(owner, 0x520)(owner, entry);
    else if (rs::IsKindOf(owner, "CMFCRibbonColorButton"))
        openmfc::detail::Virtual<164>(impl__OnClickPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCMFCRibbonGalleryIcon___Z)(
            static_cast<CMFCRibbonColorButton*>(owner), entry);
    else openmfc::detail::Virtual<164>(impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z)(owner, entry);
    if (index >= 0) impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(owner, FALSE);
}

void CMFCRibbonGalleryIcon::Draw(CDC* dc) {
    if (!owner || !dc || !dc->GetSafeHdc()) return;
    auto bounds = rs::Rect(this);
    if (::IsRectEmpty(&bounds)) return;
    auto& flags = rs::State(this);
    const auto hdc = dc->GetSafeHdc();
    const bool hot = bIsHighlighted || flags.bIsHighlighted || flags.bIsFocused;
    if (index < 0) {
        UINT style = index == -1 ? DFCS_SCROLLUP : DFCS_SCROLLDOWN;
        if (index == -3) style = DFCS_SCROLLCOMBOBOX;
        if (flags.bIsPressed) style |= DFCS_PUSHED;
        if (bIsDisabled) style |= DFCS_INACTIVE;
        ::DrawFrameControl(hdc, &bounds, DFC_SCROLL, style);
        return;
    }
    if (owner->defaultButtonStyle) {
        if (hot || bIsChecked) ::FillRect(hdc, &bounds, ::GetSysColorBrush(hot ? COLOR_HIGHLIGHT : COLOR_3DLIGHT));
        if (bIsChecked || flags.bIsPressed) ::FrameRect(hdc, &bounds, ::GetSysColorBrush(COLOR_3DSHADOW));
    }
    const auto color = ::GetSysColor(hot ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT);
    if (rs::IsOwnObject(owner))
        openmfc::detail::Virtual<171>(impl__OnDrawPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z)(
            owner, dc, CRect(bounds), index, this, color);
    else rs::VSlot<void (*)(void*, CDC*, CRect, int, void*, COLORREF)>(owner, 0x558)(
        owner, dc, CRect(bounds), index, this, color);
}

// Symbol: ??0CMFCRibbonGalleryIcon@@QEAA@PEAVCMFCRibbonGallery@@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonGalleryIcon__QEAA_PEAVCMFCRibbonGallery__H_Z(
    void* storage, CMFCRibbonGallery* owner, int index) {
    return storage ? new (storage) CMFCRibbonGalleryIcon(owner, index) : nullptr;
}

// Symbol: ?CopyFrom@CMFCRibbonGalleryIcon@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonGalleryIcon__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonGalleryIcon* self, const CMFCRibbonBaseElement* source) {
    if (!self || !source || self == source) return;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(self, *source);
    if (rs::IsKindOf(source, "CMFCRibbonGalleryIcon")) {
        const auto* icon = static_cast<const CMFCRibbonGalleryIcon*>(source);
        self->owner = icon->owner;
        self->index = icon->index;
        self->bIsChecked = rs::State(self).bIsChecked = icon->bIsChecked;
    }
}

// Symbol: ?CreateObject@CMFCRibbonGalleryIcon@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonGalleryIcon__SAPEAVCObject__XZ() {
    return new CMFCRibbonGalleryIcon;
}

extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonGalleryIcon*, CSize*, CDC*);
// Symbol: ?GetCompactSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    void* pThis, CSize* pResult, CDC* pDC) {
    return openmfc::detail::Virtual<64>(impl__GetRegularSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z)(
        static_cast<CMFCRibbonGalleryIcon*>(pThis), pResult, pDC);
}

// Symbol: ?GetDescription@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetDescription_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonGalleryIcon* self, CString* result) {
    return openmfc::detail::Virtual<167>(impl__GetIconDescription_CMFCRibbonGallery__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEBVCMFCRibbonGalleryIcon___Z)(
        self ? self->owner : nullptr, result, self);
}

// Symbol: ?GetRegularSize@CMFCRibbonGalleryIcon@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonGalleryIcon__MEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonGalleryIcon* self, CSize* result, CDC* /*dc*/) {
    if (!result) return nullptr;
    auto* owner = self ? self->owner : nullptr;
    *result = owner ? owner->IconSize() : CSize(0, 0);
    if (owner && !owner->smallIcons) {
        result->cx += 8;
        result->cy += 8;
    }
    return result;
}

// Symbol: ?GetToolTipText@CMFCRibbonGalleryIcon@@MEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonGalleryIcon__MEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonGalleryIcon* self, CString* result) {
    return result ? new (result) CString(self ? self->Tooltip() : CString()) : nullptr;
}

// Symbol: ?IsAutoRepeatMode@CMFCRibbonGalleryIcon@@MEBAHAEAH@Z
extern "C" int MS_ABI impl__IsAutoRepeatMode_CMFCRibbonGalleryIcon__MEBAHAEAH_Z(
    const CMFCRibbonGalleryIcon* self, int* /*delay*/) {
    return self && (self->index == -1 || self->index == -2);
}

// Symbol: ?IsFirst@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsFirst_CMFCRibbonGalleryIcon__QEBAHXZ(
    const CMFCRibbonGalleryIcon* self) {
    return self && self->index == -1;
}

// Symbol: ?IsLast@CMFCRibbonGalleryIcon@@QEBAHXZ
extern "C" int MS_ABI impl__IsLast_CMFCRibbonGalleryIcon__QEBAHXZ(
    const CMFCRibbonGalleryIcon* self) {
    return self && self->index == -3;
}

// Symbol: ?OnAddToQAToolbar@CMFCRibbonGalleryIcon@@MEAAHAEAVCMFCRibbonQuickAccessToolBar@@@Z
extern "C" int MS_ABI impl__OnAddToQAToolbar_CMFCRibbonGalleryIcon__MEAAHAEAVCMFCRibbonQuickAccessToolBar___Z(
    CMFCRibbonGalleryIcon* self, void* toolbar) {
    if (!self || !self->owner || !toolbar) return FALSE;
    impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(toolbar, self->owner);
    return TRUE;
}

// Symbol: ?OnAutoRepeat@CMFCRibbonGalleryIcon@@MEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CMFCRibbonGalleryIcon__MEAAHXZ(
    CMFCRibbonGalleryIcon* self) {
    if (!self || !self->owner || self->bIsDisabled) return FALSE;
    openmfc::detail::Virtual<164>(impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z)(self->owner, self);
    return TRUE;
}

// Symbol: ?OnClick@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    CMFCRibbonGalleryIcon* self, CPoint /*point*/) {
    if (self) self->Click();
}

// Symbol: ?OnDraw@CMFCRibbonGalleryIcon@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonGalleryIcon__MEAAXPEAVCDC___Z(
    CMFCRibbonGalleryIcon* self, CDC* dc) {
    if (self) self->Draw(dc);
}

// Symbol: ?OnHighlight@CMFCRibbonGalleryIcon@@MEAAXH@Z
extern "C" void MS_ABI impl__OnHighlight_CMFCRibbonGalleryIcon__MEAAXH_Z(
    CMFCRibbonGalleryIcon* self, int highlight) {
    if (!self || !self->owner) return;
    self->bIsHighlighted = rs::State(self).bIsHighlighted = highlight;
    const int item = highlight ? self->index : -1;
    if (rs::IsKindOf(self->owner, "CMFCRibbonColorButton"))
        openmfc::detail::Virtual<130>(impl__NotifyHighlightListItem_CMFCRibbonColorButton__MEAAXH_Z)(self->owner, item);
    else openmfc::detail::Virtual<130>(impl__NotifyHighlightListItem_CMFCRibbonBaseElement__UEAAXH_Z)(self->owner, item);
}

// Symbol: ?OnLButtonDown@CMFCRibbonGalleryIcon@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonGalleryIcon__MEAAXVCPoint___Z(
    CMFCRibbonGalleryIcon* self, CPoint /*point*/) {
    if (!self || !self->owner || self->bIsDisabled) return;
    auto& flags = rs::State(self);
    self->bIsPressed = flags.bIsPressed = self->index != -3;
    if (self->index == -3) {
        self->bIsHighlighted = flags.bIsHighlighted = FALSE;
        self->owner->ShowPalette();
    }
    rs::CallRedraw(self);
}

// Symbol: ?SetACCData@CMFCRibbonGalleryIcon@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonGalleryIcon__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonGalleryIcon* self, CWnd* parent, CAccessibilityData& data) {
    if (!self || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
        self, parent, data)) return FALSE;
    data.m_strAccName = self->Tooltip();
    data.m_nAccRole = self->index >= 0 ? ROLE_SYSTEM_LISTITEM : ROLE_SYSTEM_PUSHBUTTON;
    if (self->bIsChecked) data.m_bAccState |= STATE_SYSTEM_SELECTED;
    if (self->bIsDisabled) data.m_bAccState |= STATE_SYSTEM_UNAVAILABLE;
    data.m_strAccDefAction = self->index >= 0 ? L"Select" : L"Press";
    return TRUE;
}
