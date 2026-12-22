#pragma once

#include "detail/RibbonBarElements.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ();

namespace openmfc::ribbon_bar {
struct MainPanel : CMFCRibbonMainPanel {
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonMainPanel__SAPEAUCRuntimeClass__XZ();
    }
    int MenuCount() const { return GetCount() - bottomCount - (right != nullptr); }
    void AddRight(CMFCRibbonBaseElement* element, int width);
    void Layout(CDC* dc, CRect rect);
};

struct MainPanelButton final : CMFCRibbonButton {
    using CMFCRibbonButton::CMFCRibbonButton;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonMainPanelButton__SAPEAUCRuntimeClass__XZ();
    }

    // The virtual functions that this class overrides.
    COLORREF OnFillBackground(CDC* dc) override;
    void OnDrawBorder(CDC* dc) override;
};

struct ApplicationButton final : CMFCRibbonButton {
    CMFCToolBarImages image, windows7Image;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonApplicationButton__SAPEAUCRuntimeClass__XZ();
    }
    void DrawImage(CDC* dc, RibbonImageType type, CRect bounds) override;
    bool ShowMenu();

    // The virtual functions that this class overrides.
    CSize GetImageSize(RibbonImageType) const override { return image.GetImageSize(); }
    BOOL CanBeAddedToQuickAccessToolBar() const override { return FALSE; }
    void OnAccDefaultAction() override { ShowMenu(); }
    int AddToListBox(CMFCRibbonCommandsListBox*, BOOL) override { return -1; }
    BOOL IsShowTooltipOnBottom() const override { return FALSE; }
    BOOL IsApplicationButton() const override { return TRUE; }
    BOOL IsDrawTooltipImage() const override { return FALSE; }
    HRESULT get_accParent(IDispatch** parent) override;
    HRESULT accNavigate(long direction, VARIANT start, VARIANT* end) override;
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
    BOOL OnKey(BOOL menu) override;
    void OnLButtonDown(CPoint point) override;
    void OnLButtonDblClk(CPoint point) override;
};

static_assert(sizeof(MainPanel) == 0x728);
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
