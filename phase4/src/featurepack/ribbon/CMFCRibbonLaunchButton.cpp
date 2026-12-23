#define OPENMFC_APPCORE_IMPL
#include "detail/RibbonPanelSupport.h"
#include "detail/RibbonDrawSupport.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton*, CWnd*, CAccessibilityData&);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(CMFCRibbonButton*, POINT);
extern "C" void MS_ABI impl__OnClickButton_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z(
    void*, CMFCRibbonButton*, long long);

namespace {
struct LaunchButton final : CMFCRibbonButton {
    CMFCRibbonPanel* panel;
    explicit LaunchButton(CMFCRibbonPanel* parent = nullptr) : panel(parent) {}
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonLaunchButton__SAPEAUCRuntimeClass__XZ();
    }
    CSize GetImageSize(RibbonImageType type) const override {
        if (GetImageIndex(FALSE) < 0 && panel) return CSize(12, 12);
        return CMFCRibbonButton::GetImageSize(type);
    }
    void DrawImage(CDC* dc, RibbonImageType type, CRect area) override {
        if (GetImageIndex(FALSE) >= 0 || !panel) {
            CMFCRibbonButton::DrawImage(dc, type, area);
            return;
        }
        if (!dc || !dc->GetSafeHdc()) return;
        HDC hdc = dc->GetSafeHdc();
        const int saved = ::SaveDC(hdc);
        const auto mid = area.CenterPoint();
        const auto color = ::GetSysColor(rs::State(this).bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT);
        ::SelectObject(hdc, ::GetStockObject(DC_PEN));
        ::SetDCPenColor(hdc, color);
        ::MoveToEx(hdc, mid.x - 4, mid.y + 3, nullptr);
        ::LineTo(hdc, mid.x - 4, mid.y - 4);
        ::LineTo(hdc, mid.x + 3, mid.y - 4);
        ::MoveToEx(hdc, mid.x - 1, mid.y - 1, nullptr);
        ::LineTo(hdc, mid.x + 5, mid.y + 5);
        ::MoveToEx(hdc, mid.x, mid.y + 4, nullptr);
        ::LineTo(hdc, mid.x + 4, mid.y + 4);
        ::LineTo(hdc, mid.x + 4, mid.y);
        if (saved) ::RestoreDC(hdc, saved);
    }

    // The virtual functions that this class overrides.
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
    CSize GetRegularSize(CDC* dc) override;
    void OnDraw(CDC* dc) override;
    CRect GetKeyTipRect(CDC* dc, BOOL menu) override;
    void OnClick(CPoint point) override;
};
static_assert(offsetof(LaunchButton, panel) == 0x270);
static_assert(sizeof(LaunchButton) == 0x278);
}

CMFCRibbonButton* OpenMfcNewLaunchButton(CMFCRibbonPanel* panel) {
    return new LaunchButton(panel);
}

// Symbol: ??0CMFCRibbonLaunchButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonLaunchButton__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonLaunchButton);
    return pThis ? new (pThis) LaunchButton() : nullptr;
}
// Symbol: ?CreateObject@CMFCRibbonLaunchButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonLaunchButton__SAPEAVCObject__XZ() {
    return new LaunchButton();
}

// Symbol: ?GetKeyTipRect@CMFCRibbonLaunchButton@@UEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" void* MS_ABI impl__GetKeyTipRect_CMFCRibbonLaunchButton__UEAA_AVCRect__PEAVCDC__H_Z(
    void* pThis, void* pResult, CDC* pDC, int bIsMenu) {
    if (!pResult) return nullptr;
    auto* button = static_cast<LaunchButton*>(pThis);
    CRect rect(0, 0, 0, 0);
    if (button && button->panel) {
        const auto bounds = rs::Rect(button);
        const auto size = rs::MeasureKeys(button, pDC, bIsMenu);
        rect = CRect(CPoint(bounds.right - size.cx, bounds.bottom), size);
    } else if (button) rect = rs::KeyTipRect(button, pDC, bIsMenu);
    *static_cast<CRect*>(pResult) = rect;
    return pResult;
}

// Symbol: ?GetRegularSize@CMFCRibbonLaunchButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" void* MS_ABI impl__GetRegularSize_CMFCRibbonLaunchButton__UEAA_AVCSize__PEAVCDC___Z(
    void* pThis, void* pResult, CDC* pDC) {
    if (!pResult) return nullptr;
    auto* button = static_cast<LaunchButton*>(pThis);
    *static_cast<CSize*>(pResult) = button && !button->panel ? rs::MeasureContent(button, pDC) : CSize(0, 0);
    return pResult;
}

// Symbol: ?OnClick@CMFCRibbonLaunchButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonLaunchButton__UEAAXVCPoint___Z(
    void* pThis, long long point) {
    if (!pThis) return;
    auto* button = static_cast<LaunchButton*>(pThis);
    if (auto* menu = rs::State(button).pParentMenu)
        openmfc::detail::Virtual<278>(impl__OnClickButton_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z)(menu, button, point);
    else {
        POINT pt;
        std::memcpy(&pt, &point, sizeof pt);
        impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(button, pt);
    }
}

// Symbol: ?OnDraw@CMFCRibbonLaunchButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLaunchButton__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    if (pThis) rs::DrawContent(static_cast<LaunchButton*>(pThis), pDC);
}

// Symbol: ?SetACCData@CMFCRibbonLaunchButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonLaunchButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pWnd, CAccessibilityData* pData) {
    if (!pThis || !pData) return FALSE;
    if (!impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            reinterpret_cast<CMFCRibbonButton*>(pThis), pWnd, *pData)) {
        return FALSE;
    }
    pData->m_bAccState |= 0x40000000L;
    return TRUE;
}

namespace {
BOOL LaunchButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCRibbonLaunchButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
}

CSize LaunchButton::GetRegularSize(CDC* dc) {
    CSize result;
    impl__GetRegularSize_CMFCRibbonLaunchButton__UEAA_AVCSize__PEAVCDC___Z(this, &result, dc);
    return result;
}

void LaunchButton::OnDraw(CDC* dc) {
    impl__OnDraw_CMFCRibbonLaunchButton__UEAAXPEAVCDC___Z(this, dc);
}

CRect LaunchButton::GetKeyTipRect(CDC* dc, BOOL menu) {
    CRect result;
    impl__GetKeyTipRect_CMFCRibbonLaunchButton__UEAA_AVCRect__PEAVCDC__H_Z(this, &result, dc, menu);
    return result;
}

void LaunchButton::OnClick(CPoint point) {
    impl__OnClick_CMFCRibbonLaunchButton__UEAAXVCPoint___Z(this, rs::PackPoint(point));
}
}
