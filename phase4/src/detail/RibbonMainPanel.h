#pragma once

#include "detail/RibbonBarElements.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ();

namespace openmfc::ribbon_bar {
struct MainPanel : CMFCRibbonPanel {
    BYTE padding[0x6d0 - sizeof(CMFCRibbonPanel)]{};
    RibbonElementArray elements;
    int bottomCount = 0;
    int topMargin = 0;
    int rightWidth = 0;
    CRect commands{0, 0, 0, 0};
    CMFCRibbonButton* application = nullptr;
    CMFCRibbonBaseElement* right = nullptr;

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
    }
    int MenuCount() const { return GetCount() - bottomCount - (right != nullptr); }
    void Sync() {
        elements.SetSize(GetCount());
        for (int i = 0; i < GetCount(); ++i) elements[i] = GetElement(i);
    }
    void AddRight(CMFCRibbonBaseElement* element, int width);
    void Layout(CDC* dc, CRect rect);
};

struct MainPanelButton final : CMFCRibbonButton {
    using CMFCRibbonButton::CMFCRibbonButton;
    BYTE padding[0x270 - sizeof(CMFCRibbonButton)]{};
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ();
    }
};

struct ApplicationButton final : CMFCRibbonButton {
    BYTE padding[0x270 - sizeof(CMFCRibbonButton)]{};
    CMFCToolBarImages image, windows7Image;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ();
    }
    void DrawImage(CDC* dc, RibbonImageType type, CRect bounds) override;
    bool ShowMenu();
};

static_assert(sizeof(MainPanel) == 0x728);
static_assert(offsetof(MainPanel, elements) == 0x6d0);
static_assert(offsetof(MainPanel, bottomCount) == 0x6f8);
static_assert(offsetof(MainPanel, right) == 0x720);
static_assert(sizeof(MainPanelButton) == 0x270);
static_assert(sizeof(ApplicationButton) == 0x5a0);
static_assert(offsetof(ApplicationButton, image) == 0x270);
static_assert(offsetof(ApplicationButton, windows7Image) == 0x408);
} // namespace openmfc::ribbon_bar

void OpenMfcSetPanelLayout(CMFCRibbonPanel* panel, CRect bounds, int preferredWidth);
void OpenMfcTrackButtonPopup(CMFCRibbonButton* button, CMFCPopupMenu* popup);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(void*, long long);
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonApplicationButton__MEAAXVCPoint___Z(void*, long long);
