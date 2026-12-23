#define OPENMFC_APPCORE_IMPL
#include "detail/RibbonPanelSupport.h"
#include "detail/RibbonDrawSupport.h"
#include "detail/ClassTables.h"

namespace rs = openmfc::ribbon_side;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton*, CWnd*, CAccessibilityData&);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonDefaultPanelButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton*, const CMFCRibbonBaseElement&);

namespace {
struct DefaultPanelButton final : CMFCRibbonButton {
    HICON icon;
    CMFCRibbonPanel* panel;

    explicit DefaultPanelButton(CMFCRibbonPanel* parent = nullptr, HICON image = nullptr)
        : icon(image), panel(parent) {
        if (panel) SetText(panel->GetName());
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCRibbonDefaultPanelButton);
    }

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonDefaultPanelButton__SAPEAUCRuntimeClass__XZ();
    }

    CSize GetImageSize(RibbonImageType) const override { return CSize(16, 16); }
    void DrawImage(CDC* dc, RibbonImageType, CRect area) override {
        if (!dc || !dc->GetSafeHdc() || area.IsRectEmpty()) return;
        const int edge = std::min(16, std::min(area.Width(), area.Height()));
        const auto center = area.CenterPoint();
        ::DrawIconEx(dc->GetSafeHdc(), center.x - edge / 2, center.y - edge / 2,
                     icon ? icon : ::LoadIconW(nullptr, MAKEINTRESOURCEW(32512)), edge, edge, 0, nullptr, DI_NORMAL);
    }

    void Show() {
        if (!panel || rs::State(this).bIsDisabled || rs::State(this).bIsDroppedDown) return;
        impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
            panel, reinterpret_cast<CMFCRibbonDefaultPanelButton*>(this));
    }

    // The virtual functions that this class overrides.
    CString GetToolTipText() const override { return rs::RectIsEmpty(rect) ? CString() : m_strText; }
    CMFCRibbonPanel* GetParentPanel() const override { return panel; }
    BOOL CanBeAddedToQuickAccessToolBar() const override { return TRUE; }
    BOOL IsDefaultPanelButton() const override { return TRUE; }
    void OnClick(CPoint) override { OnShowPopupMenu(); }
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
    void OnShowPopupMenu() override;
    void CopyFrom(const CMFCRibbonBaseElement& source) override;
    void OnDraw(CDC* dc) override;
    BOOL OnKey(BOOL menu) override;
    void OnLButtonDown(CPoint point) override;
};
static_assert(offsetof(DefaultPanelButton, panel) == 0x278);
static_assert(sizeof(DefaultPanelButton) == 0x280);
}

CMFCRibbonButton* OpenMfcNewDefaultPanelButton(CMFCRibbonPanel* panel, HICON icon) {
    return new DefaultPanelButton(panel, icon);
}

// Symbol: ??0CMFCRibbonDefaultPanelButton@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonDefaultPanelButton__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, void* pPanel) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonDefaultPanelButton);
    return pThis ? new (pThis) DefaultPanelButton(static_cast<CMFCRibbonPanel*>(pPanel)) : nullptr;
}
// Symbol: ?CopyFrom@CMFCRibbonDefaultPanelButton@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonDefaultPanelButton__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement& source) {
    if (!pThis || pThis == &source) return;
    auto* button = static_cast<DefaultPanelButton*>(pThis);
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(button, source);
    if (!rs::IsKindOf(&source, "CMFCRibbonDefaultPanelButton")) return;
    const auto& src = static_cast<const DefaultPanelButton&>(source);
    button->icon = src.icon;
    button->panel = src.panel;
}

// Symbol: ?CreateObject@CMFCRibbonDefaultPanelButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonDefaultPanelButton__SAPEAVCObject__XZ() {
    return new DefaultPanelButton();
}

// Symbol: ?DrawImage@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    void* pThis, CDC* pDC, int type, const CRect* rectImage) {
    if (!pThis || !rectImage) return;
    static_cast<DefaultPanelButton*>(pThis)->DefaultPanelButton::DrawImage(pDC,
        static_cast<CMFCRibbonBaseElement::RibbonImageType>(type), *rectImage);
}

// Symbol: ?OnDraw@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    if (pThis) rs::DrawContent(static_cast<DefaultPanelButton*>(pThis), pDC);
}

// Symbol: ?OnDrawOnList@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    rs::DrawListItem(static_cast<DefaultPanelButton*>(pThis), pDC, strText, nTextOffset,
                     rect, bIsSelected, bHighlighted);
}

// Symbol: ?OnKey@CMFCRibbonDefaultPanelButton@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(
    void* pThis, int /*bIsMenu*/) {
    if (!pThis) return FALSE;
    auto* button = static_cast<DefaultPanelButton*>(pThis);
    button->Show();
    auto* popup = rs::State(button).pPopupMenu;
    if (popup && popup->GetSafeHwnd()) ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_DOWN, 0);
    return FALSE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonDefaultPanelButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonDefaultPanelButton__UEAAXVCPoint___Z(
    void* pThis, long long /*point*/) {
    if (!pThis) return;
    auto* button = static_cast<DefaultPanelButton*>(pThis);
    auto& flags = rs::State(button);
    if (flags.bIsDisabled) return;
    flags.bIsPressed = TRUE;
    button->Show();
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonDefaultPanelButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonDefaultPanelButton__UEAAXXZ(
    void* pThis) {
    if (pThis) static_cast<DefaultPanelButton*>(pThis)->Show();
}

// Symbol: ?SetACCData@CMFCRibbonDefaultPanelButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonDefaultPanelButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParentWnd, CAccessibilityData& data) {
    if (!pThis) return FALSE;
    auto* button = static_cast<DefaultPanelButton*>(pThis);
    if (impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(button, pParentWnd, data)) {
        data.m_nAccRole = 0x38; // ROLE_SYSTEM_BUTTONDROPDOWN
        data.m_bAccState |= 0x40000000; // STATE_SYSTEM_HASPOPUP
        data.m_strAccDefAction = L"Open";
        if (button->panel) data.m_strAccName = button->panel->GetName();
    }
    return TRUE;
}

namespace {
BOOL DefaultPanelButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCRibbonDefaultPanelButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, data);
}

void DefaultPanelButton::OnShowPopupMenu() {
    impl__OnShowPopupMenu_CMFCRibbonDefaultPanelButton__UEAAXXZ(this);
}

void DefaultPanelButton::CopyFrom(const CMFCRibbonBaseElement& source) {
    impl__CopyFrom_CMFCRibbonDefaultPanelButton__UEAAXAEBVCMFCRibbonBaseElement___Z(this, source);
}

void DefaultPanelButton::OnDraw(CDC* dc) {
    impl__OnDraw_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC___Z(this, dc);
}

BOOL DefaultPanelButton::OnKey(BOOL menu) {
    return impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(this, menu);
}

void DefaultPanelButton::OnLButtonDown(CPoint point) {
    impl__OnLButtonDown_CMFCRibbonDefaultPanelButton__UEAAXVCPoint___Z(this, rs::PackPoint(point));
}
}
