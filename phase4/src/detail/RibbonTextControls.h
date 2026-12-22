#pragma once

#include "detail/RibbonElementSideState.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonLinkCtrl__SAPEAUCRuntimeClass__XZ();

// Hyperlink targets are exposed via an inline SDK getter.
struct CMFCRibbonLinkCtrl final : CMFCRibbonButton {
    CString link;

    CMFCRibbonLinkCtrl() = default;
    CMFCRibbonLinkCtrl(UINT id, LPCWSTR caption, LPCWSTR target)
        : CMFCRibbonButton(id, caption), link(target ? target : L"") {}
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonLinkCtrl__SAPEAUCRuntimeClass__XZ();
    }
    void LoadLinkIcon();

public:
    // Virtual functions in the order of the public headers.
    virtual void OnSetIcon();
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CString GetToolTipText() const override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    BOOL OnDrawMenuImage(CDC *, CRect) override { return FALSE; }
    void OnAccDefaultAction() override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDraw(CDC *) override;
    void OnMouseMove(CPoint) override;
    BOOL IsDrawTooltipImage() const override { return FALSE; }
};
static_assert(offsetof(CMFCRibbonLinkCtrl, link) == 0x270);
static_assert(sizeof(CMFCRibbonLinkCtrl) == 0x278);

namespace openmfc::ribbon_side {
inline CSize ControlTextSize(const CMFCRibbonBaseElement* element, CDC* dc) {
    auto text = element->GetText();
    if (text.IsEmpty()) return CSize(0, 0);
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    SIZE measured{};
    if (hdc && ::GetTextExtentPoint32W(hdc, text.GetString(), text.GetLength(), &measured))
        return CSize(measured.cx, measured.cy);
    return CSize(7 * text.GetLength(), 16);
}
} // namespace openmfc::ribbon_side

extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonLabel__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLabel*, CSize*, CDC*);
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonCheckBox__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonCheckBox*, CSize*, CDC*);
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonLinkCtrl__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonLinkCtrl*, CSize*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLabel__MEAAXPEAVCDC___Z(CMFCRibbonLabel*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCheckBox__UEAAXPEAVCDC___Z(CMFCRibbonCheckBox*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonLinkCtrl__UEAAXPEAVCDC___Z(CMFCRibbonLinkCtrl*, CDC*);
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonLabel__MEAAXPEAVCDC___Z(CMFCRibbonLabel*, CDC*);
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonLinkCtrl__UEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonLinkCtrl*, const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonLinkCtrl__UEAAXVCPoint___Z(CMFCRibbonLinkCtrl*, long long);
extern "C" int MS_ABI impl__OpenLink_CMFCRibbonLinkCtrl__QEAAHXZ(CMFCRibbonLinkCtrl*);
