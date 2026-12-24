#pragma once
// Members of public classes that the library headers keep as raw storage.

#include "openmfc/afxmfc.h"

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);

namespace openmfc::detail::toolbar {

// AFX_GLOBAL_DATA in the order of afxglobals.h, up to the font of vertical toolbars.
struct GlobalData {
    BOOL initialized, useSystemFont, keepFontHeight, inSettingChange;
    HBRUSH hbrBtnHilite, hbrBtnShadow, hbrWindow;
    COLORREF clrBtnFace, clrBtnShadow, clrBtnHilite, clrBtnText, clrWindowFrame, clrBtnDkShadow, clrBtnLight;
    COLORREF clrGrayedText, clrHilite, clrTextHilite;
    COLORREF clrHotLinkNormalText, clrHotLinkHoveredText, clrHotLinkVisitedText;
    COLORREF clrBarWindow, clrBarFace, clrBarShadow, clrBarHilite, clrBarDkShadow, clrBarLight, clrBarText;
    COLORREF clrWindow, clrWindowText, clrCaptionText, clrMenuText;
    COLORREF clrActiveCaption, clrInactiveCaption, clrInactiveCaptionText;
    COLORREF clrActiveCaptionGradient, clrInactiveCaptionGradient, clrActiveBorder, clrInactiveBorder;
    CBrush brBtnFace, brHilite, brLight, brBlack, brActiveCaption, brInactiveCaption, brWindow, brBarFace;
    CPen penHilite, penBarFace, penBarShadow;
    HCURSOR hcurStretch, hcurStretchVert, hcurHand, hcurSizeAll, hcurMoveTab, hcurNoMoveTab;
    HICON hiconTool, hiconLink, hiconColors;
    CSize sizeSmallIcon;
    CFont fontRegular, fontTooltip, fontBold, fontDefaultGUIBold, fontUnderline, fontDefaultGUIUnderline;
    CFont fontVert;
};

inline GlobalData& Global() {
    auto& data = *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (!data.initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data);
        data.initialized = TRUE;
    }
    return data;
}

// The data members that CMFCToolBarComboBoxButton adds to CMFCToolBarButton.
struct ComboButtonMembers {
    int m_iWidth;
    int m_iSelIndex;
    int m_nDropDownHeight;
    BOOL m_bHorz;
    BOOL m_bIsHotEdit;
    BOOL m_bIsRibbon;
    UINT m_uiMenuResID;
    DWORD m_dwStyle;
    CRect m_rectCombo;
    CRect m_rectButton;
    CEdit* m_pWndEdit;
    CComboBox* m_pWndCombo;
    CString m_strEdit;
};
static_assert(sizeof(CMFCToolBarButton) + sizeof(ComboButtonMembers) <= sizeof(CMFCToolBarComboBoxButton));

inline ComboButtonMembers& Members(CMFCToolBarComboBoxButton& button) {
    return *reinterpret_cast<ComboButtonMembers*>(static_cast<CMFCToolBarButton*>(&button) + 1);
}

}  // namespace openmfc::detail::toolbar
