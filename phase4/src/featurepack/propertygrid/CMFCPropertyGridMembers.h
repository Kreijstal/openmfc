#pragma once
// Members of the property grid classes as the public headers (afxpropertygridctrl.h,
// afxpropertygridtooltipctrl.h, afxglobals.h) declare them. Programs read and write them
// directly and through inline functions, so they are the only state of these classes.
// The class definitions in include/openmfc do not have these members yet.

#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"

#include <cstddef>

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);

namespace openmfc::detail::propertygrid {

using PropertyList = CList<CMFCPropertyGridProperty*, CMFCPropertyGridProperty*>;

// Values of m_dwFlags.
enum : DWORD { HasList = 1, HasButton = 2, HasSpin = 4 };

struct PropertyMembers {
    void* table;
    COleVariant m_varValue;
    COleVariant m_varValueOrig;
    DWORD_PTR m_dwData;
    DWORD m_dwFlags;
    CRect m_Rect;
    CRect m_rectButton;
    BOOL m_bButtonIsDown;
    BOOL m_bButtonIsFocused;
    BOOL m_bInPlaceEdit;
    BOOL m_bGroup;
    BOOL m_bExpanded;
    BOOL m_bEnabled;
    BOOL m_bAllowEdit;
    BOOL m_bIsValueList;
    BOOL m_bNameIsTruncated;
    BOOL m_bValueIsTruncated;
    BOOL m_bIsModified;
    BOOL m_bIsVisible;
    int m_nMinValue;
    int m_nMaxValue;
    CString m_strName;
    CString m_strDescr;
    CString m_strEditMask;
    CString m_strEditTempl;
    CString m_strValidChars;
    CStringList m_lstOptions;
    CWnd* m_pWndInPlace;
    CComboBox* m_pWndCombo;
    CSpinButtonCtrl* m_pWndSpin;
    CMFCPropertyGridCtrl* m_pWndList;
    CMFCPropertyGridProperty* m_pParent;
    PropertyList m_lstSubItems;

    // A group in the narrower sense: a title without a value of its own.
    bool IsTitle() const { return m_bGroup && !m_bIsValueList; }
};
static_assert(offsetof(PropertyMembers, m_varValue) == 8 && offsetof(PropertyMembers, m_Rect) == 68);
static_assert(offsetof(PropertyMembers, m_strName) == 160 && offsetof(PropertyMembers, m_lstOptions) == 200);
static_assert(offsetof(PropertyMembers, m_lstSubItems) == 296 && sizeof(PropertyMembers) == 352);
static_assert(sizeof(CMFCPropertyGridProperty) <= sizeof(PropertyMembers));

struct ToolTipMembers {
    alignas(8) unsigned char window[sizeof(CWnd)];
    CString m_strText;
    CRect m_rectLast;
    int m_nTextMargin;
    HFONT m_hFont;
    CWnd* m_pWndParent;
};
static_assert(offsetof(ToolTipMembers, m_strText) == 232 && sizeof(ToolTipMembers) == 280);

struct GridMembers {
    alignas(8) unsigned char window[sizeof(CWnd)];
    alignas(8) unsigned char m_ToolTip[288];
    alignas(8) unsigned char m_wndHeader[320];
    ToolTipMembers m_IPToolTip;
    alignas(8) unsigned char m_wndScrollVert[232];
    BOOL m_bHeaderCtrl;
    BOOL m_bDescriptionArea;
    BOOL m_bAlwaysShowUserTT;
    BOOL m_bAlphabeticMode;
    BOOL m_bVSDotNetLook;
    BOOL m_bMarkModifiedProperties;
    CString m_strTrue;
    CString m_strFalse;
    wchar_t m_cListDelimeter;
    HFONT m_hFont;
    CFont m_fontBold;
    CRect m_rectList;
    int m_nDescrHeight;
    int m_nDescrRows;
    int m_nTooltipsCount;
    int m_nEditLeftMargin;
    int m_nBoldEditLeftMargin;
    int m_nBorderSize;
    int m_nHeaderHeight;
    int m_nRowHeight;
    int m_nLeftColumnWidth;
    int m_nVertScrollOffset;
    int m_nVertScrollTotal;
    int m_nVertScrollPage;
    CRect m_rectTrackHeader;
    CRect m_rectTrackDescr;
    BOOL m_bTracking;
    BOOL m_bTrackingDescr;
    BOOL m_bFocused;
    BOOL m_bControlBarColors;
    BOOL m_bGroupNameFullWidth;
    BOOL m_bShowDragContext;
    PropertyList m_lstProps;
    PropertyList m_lstTerminalProps;
    CMFCPropertyGridProperty* m_pSel;
    COLORREF m_clrGray;
    COLORREF m_clrBackground;
    COLORREF m_clrText;
    COLORREF m_clrGroupBackground;
    COLORREF m_clrGroupText;
    COLORREF m_clrDescriptionBackground;
    COLORREF m_clrDescriptionText;
    COLORREF m_clrLine;
    CBrush m_brBackground;
    CMFCPropertyGridProperty* m_pAccProp;

    CToolTipCtrl& ToolTip() { return *reinterpret_cast<CToolTipCtrl*>(m_ToolTip); }
    CMFCHeaderCtrl& Header() { return *reinterpret_cast<CMFCHeaderCtrl*>(m_wndHeader); }
    CScrollBar& ScrollBar() { return *reinterpret_cast<CScrollBar*>(m_wndScrollVert); }
    // The line between the names and the values.
    int Split() const { return m_rectList.left + m_nLeftColumnWidth; }
};
static_assert(offsetof(GridMembers, m_wndHeader) == 520 && offsetof(GridMembers, m_IPToolTip) == 840);
static_assert(offsetof(GridMembers, m_wndScrollVert) == 1120 && offsetof(GridMembers, m_bHeaderCtrl) == 1352);
static_assert(offsetof(GridMembers, m_hFont) == 1400 && offsetof(GridMembers, m_rectList) == 1424);
static_assert(offsetof(GridMembers, m_bControlBarColors) == 1532 && offsetof(GridMembers, m_lstProps) == 1544);
static_assert(offsetof(GridMembers, m_pSel) == 1656 && offsetof(GridMembers, m_brBackground) == 1696);
static_assert(offsetof(GridMembers, m_pAccProp) == 1712 && sizeof(GridMembers) == 1720);
static_assert(sizeof(CMFCPropertyGridCtrl) <= sizeof(GridMembers) && sizeof(CScrollBar) == 232);
static_assert(sizeof(CToolTipCtrl) <= 288 && sizeof(CMFCHeaderCtrl) <= 320);

inline PropertyMembers& Of(const CMFCPropertyGridProperty* property) {
    return *reinterpret_cast<PropertyMembers*>(const_cast<CMFCPropertyGridProperty*>(property));
}
inline GridMembers& Of(const CMFCPropertyGridCtrl* grid) {
    return *reinterpret_cast<GridMembers*>(const_cast<CMFCPropertyGridCtrl*>(grid));
}

// Calls action for each property of the list. The action may remove its property.
template<class Action> void ForEach(const PropertyList& list, Action action) {
    for (auto position = list.GetHeadPosition(); position != nullptr;) action(list.GetNext(position));
}

// The first members of AFX_GLOBAL_DATA.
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
    HCURSOR hcurStretch, hcurStretchVert;
};
static_assert(offsetof(GlobalData, clrBtnFace) == 0x28 && offsetof(GlobalData, clrWindow) == 0x78);

inline GlobalData& Global() {
    auto& data = *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (!data.initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data);
        data.initialized = TRUE;
    }
    return data;
}

// A grid on a control bar uses the colors of the bar.
struct FaceColors {
    COLORREF shadow, text;
    HBRUSH brush;
    explicit FaceColors(const GridMembers& grid) {
        const auto& global = Global();
        const bool bar = grid.m_bControlBarColors != FALSE;
        shadow = bar ? global.clrBarShadow : global.clrBtnShadow;
        text = bar ? global.clrBarText : global.clrBtnText;
        brush = static_cast<HBRUSH>((bar ? global.brBarFace : global.brBtnFace).m_hObject);
    }
};

} // namespace openmfc::detail::propertygrid
