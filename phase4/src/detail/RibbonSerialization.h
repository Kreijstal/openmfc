#pragma once

#include "detail/RibbonInfo.h"

// The bar stores this pair of arrays in its embedded quick access toolbar.
struct CMFCRibbonQuickAccessToolBarDefaultState {
    CArray<UINT, UINT> commands;
    CArray<BOOL, BOOL> visible;
};
static_assert(sizeof(CMFCRibbonQuickAccessToolBarDefaultState) == 0x50);
static_assert(offsetof(CMFCRibbonQuickAccessToolBarDefaultState, visible) == 0x28);

namespace openmfc::ribbon_info {

inline CMFCToolBarImages& Images(RI_XImage& image) {
    return *reinterpret_cast<CMFCToolBarImages*>(image.m_Image);
}

inline const CMFCToolBarImages& Images(const RI_XImage& image) {
    return *reinterpret_cast<const CMFCToolBarImages*>(image.m_Image);
}

void Construct(CMFCRibbonBar& bar, const RI_CMFCRibbonInfo& info);
void Collect(const CMFCRibbonBar& bar, RI_CMFCRibbonInfo& info, DWORD flags);
CMFCRibbonGallery* CreateUndo(const RI_XElementButton& info);
void SetButtonFlags(CMFCRibbonButton& button, const RI_XElementButton& info);
void GetButtonFlags(const CMFCRibbonButton& button, RI_XElementButton& info);
void SetEdit(CMFCRibbonEdit& edit, const RI_XElementEdit& info);
void GetEdit(const CMFCRibbonEdit& edit, RI_XElementEdit& info);
void SetPanel(CMFCRibbonPanel& panel, const RI_XPanel& info);
void GetPanel(const CMFCRibbonPanel& panel, RI_XPanel& info);
void OwnPanelIcon(CMFCRibbonPanel& panel, HICON icon);
HICON PanelIcon(const CMFCRibbonPanel& panel);
void GetHidden(const CMFCRibbonCategory& category, std::vector<CMFCRibbonBaseElement*>& items);
void SetCategoryImages(CMFCRibbonCategory& category, const RI_XImage& smallImages, const RI_XImage& largeImages);
HIMAGELIST ImageList(const CMFCRibbonCategory& category, BOOL large);
UINT ImageResource(const CMFCRibbonCategory& category, BOOL large);
void AddGalleryGroup(RI_XElementButtonGallery& gallery, const CString& name, int count);

} // namespace openmfc::ribbon_info
