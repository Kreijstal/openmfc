#pragma once
// Members of the tab controls and of the global data that the internal class
// declarations keep as reserved space. The order is the one of the public
// headers afxbasetabctrl.h, afxtabctrl.h and afxglobals.h.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[];
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ();
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);

namespace openmfc::detail::tabs {

inline void RepaintNow(HWND control) {
    ::RedrawWindow(control, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

// Whether the map of a class, or of a base class below CWnd, has an entry for a message.
inline bool MapHandles(const AFX_MSGMAP* map, UINT message) {
    const AFX_MSGMAP* const last = impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ();
    for (; map && map != last; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr)
        for (const auto* entry = map->lpEntries; entry && entry->nSig != AfxSig_end; ++entry)
            if (entry->nMessage == message) return true;
    return false;
}

// AFX_GLOBAL_DATA up to the fonts.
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
    CFont fontRegular, fontTooltip, fontBold;
};

inline GlobalData& Global() {
    auto& data = *reinterpret_cast<GlobalData*>(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
    if (!data.initialized) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(&data);
        data.initialized = TRUE;
    }
    return data;
}

struct FrameFlags {
    BOOL hideNoTabs;
    BOOL activeTabBold;
};

struct DocumentFlags {
    BOOL menu;
    BOOL hidden;
    BOOL activeInGroup;
};

struct StripMembers {
    int scrollBarRight;
    int offset;          // how far the tabs are scrolled to the left
    int offsetMax;
    int totalWidth;
    int firstVisible;    // first tab shown when whole tabs are scrolled
    int scrollBarWidth;
    int tabMaxWidth;
    CRect splitter;
    CRect clip;
    CRect tabs;
    CRect page;
};

template<class Members, class Reserved>
Members& MembersAt(Reserved& reserved) {
    static_assert(sizeof(Members) == sizeof(Reserved));
    return reinterpret_cast<Members&>(reserved);
}

// Grants the code of this folder access to the protected members.
struct BaseTabAccess : CMFCBaseTabCtrl {
    static BaseTabAccess& Of(CMFCBaseTabCtrl& tabs) { return static_cast<BaseTabAccess&>(tabs); }
    using CMFCBaseTabCtrl::m_nTabBorderSize;
    void FitHeight();
};

struct TabAccess : CMFCTabCtrl {
    static TabAccess& Of(CMFCTabCtrl& tabs) { return static_cast<TabAccess&>(tabs); }
    static const TabAccess& Of(const CMFCTabCtrl& tabs) { return static_cast<const TabAccess&>(tabs); }

    using CMFCTabCtrl::m_bFlat;
    using CMFCTabCtrl::m_bIsOneNoteStyle;
    using CMFCTabCtrl::m_bIsVS2005Style;
    using CMFCTabCtrl::m_bLeftRightRounded;
    using CMFCTabCtrl::m_bSharedScroll;
    using CMFCTabCtrl::m_bScroll;
    using CMFCTabCtrl::m_tabCloseButton;
    using CMFCTabCtrl::m_activeTabCloseButton;
    using CMFCTabCtrl::m_bHighLightTabs;
    using CMFCTabCtrl::m_iCurTab;
    using CMFCTabCtrl::m_lstButtons;
    using CMFCTabCtrl::m_buttons;
    using CMFCTabCtrl::m_drawFrame;
    using CMFCTabCtrl::m_flatFrame;
    using CMFCTabCtrl::m_iTabsNum;
    using CMFCTabCtrl::m_iActiveTab;
    using CMFCTabCtrl::m_bHideSingleTab;
    using CMFCTabCtrl::m_bTransparent;
    using CMFCTabCtrl::m_bReadyToDetach;
    using CMFCTabCtrl::m_bIsMDITab;
    using CMFCTabCtrl::m_ptHot;

    StripMembers& Strip() const {
        return MembersAt<StripMembers>(const_cast<TabAccess*>(this)->_mfctabctrl_resize_prefix);
    }
    FrameFlags& Frame() const { return MembersAt<FrameFlags>(const_cast<TabAccess*>(this)->_mfctabctrl_close_prefix); }
    DocumentFlags& Documents() const {
        return MembersAt<DocumentFlags>(const_cast<TabAccess*>(this)->_mfctabctrl_resize_flags);
    }

    // Tabs of these styles overlap and scroll by whole tabs.
    bool Overlapping() const { return m_bIsOneNoteStyle || m_bIsVS2005Style || m_bLeftRightRounded; }
    bool Slanted() const { return m_bIsOneNoteStyle || m_bIsVS2005Style; }

    void SelectActive(int index);
    void LayOut();
    void SizeScrollBar();
    void PlaceTabs();
    void PlaceTabsInFullWidth(CDC& dc);
    void PlaceTabsInAvailableWidth();
    void MeasureTabs(CDC& dc);
    void PlaceCloseButton();
    void ScrollTabs();
    void ShowScrollRange();
    void Paint(CDC* dc);
    void PaintFrame(CDC* dc, const struct FrameColors& colors);
    void PaintTabs(CDC* dc, const struct FrameColors& colors);
    int Overlap() const;
    int ImageWidth(int index) const;
    BOOL Reveal(int index);
    BOOL Command(HWND source);
    void ShowPage(int index, bool show) const;
    void ActivateDocument();
    bool DraggingInGroups() const;
    bool DragOutside(UINT flags, CPoint point);
    void DropOutside(CPoint point);
};

}
