// CMFCRibbonCategoryScroll — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include "detail/RibbonElementSideState.h"

namespace rs = openmfc::ribbon_side;

static_assert(offsetof(CMFCRibbonCategoryScroll, rect) == 0xc8);
static_assert(offsetof(CMFCRibbonCategoryScroll, category) == 0xe0);
static_assert(offsetof(CMFCRibbonCategoryScroll, highlighted) == 0x13c);
static_assert(offsetof(CMFCRibbonCategoryScroll, left) == 0x270);
static_assert(sizeof(CMFCRibbonCategoryScroll) == 0x278);

CMFCRibbonCategoryScroll::CMFCRibbonCategoryScroll() = default;
CMFCRibbonCategoryScroll::~CMFCRibbonCategoryScroll() = default;

void CMFCRibbonCategoryScroll::SetParentCategory(CMFCRibbonCategory* owner) {
    CMFCRibbonButton::SetParentCategory(owner);
    category = owner;
}

void CMFCRibbonCategoryScroll::SetBounds(RECT bounds) {
    rs::State(this).rect = rect = bounds;
    if (::IsRectEmpty(&bounds)) SetHot(FALSE);
}

void CMFCRibbonCategoryScroll::SetHot(BOOL hot) {
    rs::State(this).bIsHighlighted = highlighted = hot;
}
