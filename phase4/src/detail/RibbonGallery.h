#pragma once

#include "detail/RibbonPanelSupport.h"

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ();

class CMFCRibbonGalleryIcon final : public CMFCRibbonButton {
public:
    CMFCRibbonGallery* owner = nullptr;
    int index = 0;
    BOOL firstRow = FALSE, lastRow = FALSE, firstColumn = FALSE, lastColumn = FALSE;

    explicit CMFCRibbonGalleryIcon(CMFCRibbonGallery* gallery = nullptr, int item = 0);
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonGalleryIcon__SAPEAUCRuntimeClass__XZ();
    }
    void Draw(CDC* dc);
    void Click();
    CString Tooltip() const;

public:
    CWnd *GetParentWnd() const override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CString GetToolTipText() const override;
    CString GetDescription() const override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    BOOL CanBeAddedToQuickAccessToolBar() const override { return TRUE; }
    BOOL IsAutoRepeatMode(int &) const override;
    BOOL OnAutoRepeat() override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDraw(CDC *) override;
    BOOL OnAddToQAToolbar(CMFCRibbonQuickAccessToolBar &) override;
    UINT GetQuickAccessToolBarID() const override;
    BOOL IsGalleryIcon() const override;
    void OnLButtonDown(CPoint) override;
    void OnHighlight(BOOL) override;
    void OnClick(CPoint) override;
};

class CMFCRibbonColorButton final : public CMFCRibbonGallery {
public:
    COLORREF color = RGB(0, 0, 0);
    COLORREF highlighted = CLR_INVALID;
    COLORREF automatic = RGB(0, 0, 0);
    CArray<COLORREF, COLORREF> colors;
    CArray<COLORREF, COLORREF> document;
    CArray<LPARAM, LPARAM> ranges;
    BOOL hasAutomatic = FALSE;
    BOOL automaticOnTop = TRUE;
    BOOL automaticBorder = FALSE;
    BOOL hasOther = FALSE;
    BOOL grouped = FALSE;
    BOOL simple = FALSE;
    CString automaticLabel, automaticTip, otherLabel, otherTip, documentLabel;
    CMFCRibbonButton* otherButton = nullptr;
    CMFCRibbonButton* autoButton = nullptr;
    CSize box{0, 0};

    CMFCRibbonColorButton(UINT id = 0, const wchar_t* text = nullptr, BOOL simpleLook = FALSE,
                           int smallIndex = -1, int largeIndex = -1, COLORREF initial = RGB(0, 0, 0));
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonColorButton__SAPEAUCRuntimeClass__XZ();
    }
    void DrawImage(CDC* dc, RibbonImageType type, CRect rect) override;
    COLORREF Color(int index) const;
    CString ColorText(int index) const;
    void Choose(COLORREF value);
    void DrawCell(CDC* dc, CRect rect, int index, CMFCRibbonGalleryIcon* icon);

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsSimpleButtonLook() const;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    BOOL HasMenu() const override { return TRUE; }
    void OnShowPopupMenu() override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void NotifyHighlightListItem(int) override;
    void OnClickPaletteIcon(CMFCRibbonGalleryIcon *) override;
    CString GetIconToolTip(const CMFCRibbonGalleryIcon *) const override;
    BOOL OnClickPaletteSubItem(CMFCRibbonButton *, CMFCRibbonPanelMenuBar *) override;
    int GetGroupOffset() const override { return 2; }
    void OnDrawPaletteIcon(CDC *, CRect, int, CMFCRibbonGalleryIcon *, COLORREF) override;
};

static_assert(sizeof(CMFCRibbonGalleryIcon) == 0x290);
static_assert(offsetof(CMFCRibbonGalleryIcon, owner) == 0x270);
static_assert(offsetof(CMFCRibbonGalleryIcon, index) == 0x278);
static_assert(sizeof(CMFCRibbonColorButton) == 0x5d8);
static_assert(offsetof(CMFCRibbonColorButton, color) == 0x4f8);
static_assert(offsetof(CMFCRibbonColorButton, colors) == 0x508);
static_assert(offsetof(CMFCRibbonColorButton, box) == 0x5d0);

extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    CMFCRibbonGallery*, CMFCRibbonGalleryIcon*);
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonGallery__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    CMFCRibbonGallery*, CDC*, CRect, int, CMFCRibbonGalleryIcon*, COLORREF);
extern "C" void MS_ABI impl__GetMenuItems_CMFCRibbonGallery__IEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonGallery*, RibbonElementArray&);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonColorButton__MEAAXXZ(void*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonUndoButton__MEAAXXZ(void*);
extern "C" void MS_ABI impl__OnClickPaletteIcon_CMFCRibbonColorButton__MEAAXPEAVCMFCRibbonGalleryIcon___Z(
    CMFCRibbonColorButton*, CMFCRibbonGalleryIcon*);
extern "C" void MS_ABI impl__OnDrawPaletteIcon_CMFCRibbonUndoButton__MEAAXPEAVCDC__VCRect__HPEAVCMFCRibbonGalleryIcon__K_Z(
    void*, CDC*, RECT, int, void*, COLORREF);
void OpenMfcTrackButtonPopup(CMFCRibbonButton* button, CMFCPopupMenu* popup);
