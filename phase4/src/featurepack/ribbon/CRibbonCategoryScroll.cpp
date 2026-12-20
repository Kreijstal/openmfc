// The SDK calls these private CMFCRibbonButton derivatives CRibbonCategoryScroll.
#include "detail/CRibbonCategoryScrollSupport.h"

extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton*, const CMFCRibbonBaseElement&);

// Symbol: ??0CRibbonCategoryScroll@@AEAA@XZ
extern "C" void* MS_ABI impl___0CRibbonCategoryScroll__AEAA_XZ(void* storage) {
    return new (storage) CMFCRibbonCategoryScroll;
}

// Symbol: ?CopyFrom@CRibbonCategoryScroll@@EEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CRibbonCategoryScroll__EEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategoryScroll* button, const CMFCRibbonBaseElement& source) {
    if (&source == button) return;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(button, source);
    if (openmfc::ribbon_side::IsKindOf(&source, "CMFCRibbonCategoryScroll"))
        button->left = static_cast<const CMFCRibbonCategoryScroll&>(source).left;
}

// Symbol: ?OnAutoRepeat@CRibbonCategoryScroll@@EEAAHXZ
extern "C" int MS_ABI impl__OnAutoRepeat_CRibbonCategoryScroll__EEAAHXZ(
    CMFCRibbonCategoryScroll* button) {
    if (::IsRectEmpty(&button->rect)) return FALSE;
    return OpenMfcScrollRibbonCategory(button->category, button->left);
}

// Symbol: ?OnDraw@CRibbonCategoryScroll@@EEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CRibbonCategoryScroll__EEAAXPEAVCDC___Z(
    CMFCRibbonCategoryScroll* button, CDC* dc) {
    if (::IsRectEmpty(&button->rect)) return;
    if (auto* manager = CMFCVisualManager::GetInstance())
        manager->OnDrawRibbonCategoryScroll(dc, button);
}

// Symbol: ?OnMouseMove@CRibbonCategoryScroll@@EEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CRibbonCategoryScroll__EEAAXVCPoint___Z(
    CMFCRibbonCategoryScroll* button, CPoint point) {
    if (::IsRectEmpty(&button->rect)) {
        button->SetHot(FALSE);
        return;
    }
    const BOOL hot = ::PtInRect(&button->rect, {point.x, point.y});
    if (button->highlighted == hot) return;
    button->SetHot(hot);
    OpenMfcRibbonScrollChanged(button->category, button->rect);
}
