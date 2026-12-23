// CMFCRibbonLinkCtrl — ribbon hyperlink button.
#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonTextControls.h"
#include <shellapi.h>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton*, CWnd*, CAccessibilityData&);

void CMFCRibbonLinkCtrl::LoadLinkIcon() {
    if (!m_hIcon)
        m_hIcon = static_cast<HICON>(::LoadImageW(AfxGetResourceHandle(), MAKEINTRESOURCEW(0x42cc),
                                                     IMAGE_ICON, 16, 16, LR_SHARED));
}

// Symbol: ??0CMFCRibbonLinkCtrl@@QEAA@IPEB_W0@Z
extern "C" void* MS_ABI impl___0CMFCRibbonLinkCtrl__QEAA_IPEB_W0_Z(
    void* memory, UINT id, LPCWSTR caption, LPCWSTR link) {
    const openmfc::detail::tables::InstallOnReturn installTable(memory, openmfc::detail::tables::of::CMFCRibbonLinkCtrl);
    return new (memory) CMFCRibbonLinkCtrl(id, caption, link);
}

// Symbol: ??0CMFCRibbonLinkCtrl@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonLinkCtrl__QEAA_XZ(void* memory) {
    const openmfc::detail::tables::InstallOnReturn installTable(memory, openmfc::detail::tables::of::CMFCRibbonLinkCtrl);
    return new (memory) CMFCRibbonLinkCtrl();
}

// Symbol: ??1CMFCRibbonLinkCtrl@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonLinkCtrl__UEAA_XZ(CMFCRibbonLinkCtrl* self) {
    if (self) self->CMFCRibbonLinkCtrl::~CMFCRibbonLinkCtrl();
}

// Symbol: ?CopyFrom@CMFCRibbonLinkCtrl@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonLinkCtrl__UEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonLinkCtrl* self, const CMFCRibbonBaseElement* source) {
    if (!self || !source || self == source) return;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(self, *source);
    if (rs::IsKindOf(source, "CMFCRibbonLinkCtrl"))
        self->link = static_cast<const CMFCRibbonLinkCtrl*>(source)->link;
}

// Symbol: ?CreateObject@CMFCRibbonLinkCtrl@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonLinkCtrl__SAPEAVCObject__XZ() {
    return new (std::nothrow) CMFCRibbonLinkCtrl();
}

// Symbol: ?GetCompactSize@CMFCRibbonLinkCtrl@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLinkCtrl* self, CSize* result, CDC*) {
    if (!self || !result) return nullptr;
    self->LoadLinkIcon();
    const auto size = self->GetImageSize(CMFCRibbonBaseElement::RibbonImageSmall);
    *result = CSize(size.cx + 6, size.cy + 6);
    return result;
}

// Symbol: ?GetRegularSize@CMFCRibbonLinkCtrl@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLinkCtrl* self, CSize* result, CDC* dc) {
    if (!self || !result) return nullptr;
    const auto& state = rs::State(self);
    if (state.bCompactMode || state.bQuickAccessMode)
        return openmfc::detail::Virtual<65>(impl__GetCompactSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z)(self, result, dc);
    const auto size = rs::ControlTextSize(self, dc);
    *result = CSize(size.cx + 6, size.cy + 6);
    return result;
}

// Symbol: ?OnAccDefaultAction@CMFCRibbonLinkCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonLinkCtrl__MEAAXXZ(CMFCRibbonLinkCtrl* self) {
    impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(self);
}

// Symbol: ?OnDraw@CMFCRibbonLinkCtrl@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLinkCtrl__UEAAXPEAVCDC___Z(
    CMFCRibbonLinkCtrl* self, CDC* dc) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!self || !hdc) return;
    const auto& state = rs::State(self);
    RECT bounds = state.rect;
    if (::IsRectEmpty(&bounds)) return;
    if (state.bQuickAccessMode || state.bCompactMode) {
        self->LoadLinkIcon();
        self->DrawImage(dc, CMFCRibbonBaseElement::RibbonImageSmall, CRect(bounds));
        return;
    }
    const int saved = ::SaveDC(hdc);
    LOGFONTW font{};
    HFONT underline = nullptr;
    if (::GetObjectW(::GetCurrentObject(hdc, OBJ_FONT), sizeof(font), &font)) {
        font.lfUnderline = TRUE;
        underline = ::CreateFontIndirectW(&font);
        if (underline) ::SelectObject(hdc, underline);
    }
    ::SetBkMode(hdc, TRANSPARENT);
    ::SetTextColor(hdc, ::GetSysColor(state.bIsDisabled ? COLOR_GRAYTEXT : COLOR_HOTLIGHT));
    const auto caption = self->GetText();
    ::DrawTextW(hdc, caption.GetString(), -1, &bounds,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (state.bIsFocused) ::DrawFocusRect(hdc, &bounds);
    ::RestoreDC(hdc, saved);
    if (underline) ::DeleteObject(underline);
}

// Symbol: ?OnMouseMove@CMFCRibbonLinkCtrl@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonLinkCtrl__UEAAXVCPoint___Z(
    CMFCRibbonLinkCtrl* self, long long) {
    if (self && !rs::State(self).bIsDisabled)
        ::SetCursor(::LoadCursorW(nullptr, IDC_HAND));
}

// Symbol: ?OnSetIcon@CMFCRibbonLinkCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__OnSetIcon_CMFCRibbonLinkCtrl__UEAAXXZ(CMFCRibbonLinkCtrl* self) {
    if (self) self->LoadLinkIcon();
}

// Symbol: ?OpenLink@CMFCRibbonLinkCtrl@@QEAAHXZ
extern "C" int MS_ABI impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(CMFCRibbonLinkCtrl* self) {
    if (!self || self->link.IsEmpty() || rs::State(self).bIsDisabled) return FALSE;
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.lpFile = self->link.GetString();
    info.nShow = SW_SHOWNORMAL;
    return ::ShellExecuteExW(&info);
}

// Symbol: ?SetACCData@CMFCRibbonLinkCtrl@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonLinkCtrl__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonLinkCtrl* self, CWnd* window, CAccessibilityData* data) {
    if (!data || !impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                     self, window, *data)) return FALSE;
    data->m_nAccRole = 0x1e; // ROLE_SYSTEM_LINK
    data->m_strAccDefAction = L"Jump";
    data->m_bAccState = 0x400000; // STATE_SYSTEM_LINKED
    return TRUE;
}

// Symbol: ?SetLink@CMFCRibbonLinkCtrl@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetLink_CMFCRibbonLinkCtrl__QEAAXPEB_W_Z(
    CMFCRibbonLinkCtrl* self, LPCWSTR target) {
    if (self) self->link = target ? target : L"";
}
