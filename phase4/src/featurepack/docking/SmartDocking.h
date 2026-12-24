#pragma once
// The smart docking classes with the members of afxsmartdockingguide.h,
// afxsmartdockinghighlighterwnd.h and afxsmartdockingmanager.h. Their functions
// are exported; the constructors install the tables of ClassTableData.cpp.

#include "openmfc/afxmfc.h"
#include "detail/CSmartDockingInfoSupport.h"
#include "featurepack/docking/SmartDockingGroupSupport.h"

#include <cstring>

namespace openmfc::detail {

// CSmartDockingStandaloneGuide::SDMarkerPlace
enum GuidePlace {
    NoGuide = -1,
    LeftGuide, RightGuide, TopGuide, BottomGuide,
    CentralLeftGuide, CentralRightGuide, CentralTopGuide, CentralBottomGuide, CentralMiddleGuide,
    GuideCount
};

// The exported functions take a CPoint as one integer.
inline CPoint UnpackPoint(long long packed) {
    CPoint point;
    std::memcpy(&point, &packed, sizeof(point));
    return point;
}

struct SmartDockingGuideWindow : CWnd {   // CSmartDockingStandaloneGuideWnd
    HBITMAP m_hbmpFace;
    COLORREF m_clrFrame;
    BOOL m_bIsDefaultImage;
    BOOL m_bIsHighlighted;
    BOOL m_bIsVert;
};

struct SmartDockingHighlighter : CWnd {   // CSmartDockingHighlighterWnd
    CWnd* m_pWndOwner;
    CWnd* m_pDockingWnd;
    CRect m_rectLast;
    CRect m_rectTab;
    BOOL m_bTabbed;
    BOOL m_bShown;
    BOOL m_bUseThemeColorInShading;
};

class GuideImage : public CMFCToolBarImages {
public:
    GuideImage() { m_bMapTo3DColors = TRUE; }

    void SetLightPercentage(int percentage) { m_nLightPercentage = percentage; }
    void Prepare(COLORREF transparent, bool alwaysLight);
    // The whole bitmap is one image.
    void LoadSingle(UINT resource);
    void AddSingle(HBITMAP bitmap);
    bool IsEmpty() const { return m_hbmImageWell == nullptr; }
    CSize BitmapSize() const;
    void DrawAt(CDC& dc, CPoint position, BYTE alpha);
};

class SmartDockingGuide : public CObject {   // CSmartDockingStandaloneGuide
public:
    SmartDockingGuide();
    ~SmartDockingGuide() override;

    void Create(int place, CWnd* owner);
    void Destroy();
    void Show(BOOL show);
    void AdjustPos(const RECT& host);
    void Highlight(BOOL highlighted);
    BOOL IsPtIn(CPoint point) const;
    void InitImages(const S_Csmartdockinginfo& params);

    int m_nSideNo = NoGuide;
    // Its exported constructor and destructor build and destroy the window object.
    union { SmartDockingGuideWindow m_wndBmp; };
    GuideImage m_Image;
    GuideImage m_ImageHot;
    CRgn m_Rgn;
    int m_cx = -1;
    int m_cy = -1;
    BOOL m_bHiLited = FALSE;
    BOOL m_bLayered = FALSE;
    BOOL m_bIsDefaultImage = TRUE;

protected:
    void SetRegionFromImage();
};

struct SmartDockingCentralGroup;

class SmartDockingGroupGuide : public SmartDockingGuide {   // CSmartDockingGroupGuide
public:
    void Create(int place, SmartDockingCentralGroup* centralGroup);
    void DestroyImages();
    void Draw(CDC& dc, BOOL alpha);
    void Highlight(BOOL highlighted);
    BOOL IsPtIn(CPoint point) const;
    void SetVisible(BOOL visible, BOOL redraw);

    SmartDockingCentralGroup* m_pCentralGroup = nullptr;
    COLORREF m_clrFrame = CLR_INVALID;
    CPen m_penFrame;
    CPen m_penHighlight;
    int m_nOffsetX = 0;
    int m_nOffsetY = 0;
    BOOL m_bVisible = TRUE;

private:
    CWnd* GroupWindow() const;
    void DrawFrame(CDC& dc);
};

struct SmartDockingCentralGroup : CObject {   // CSmartDockingGroupGuidesManager
    SmartDockingGroupWindow m_Wnd;
    SmartDockingGroupGuide m_arMarkers[5];
    CMFCToolBarImages m_Image;
    CRgn m_rgnBase;
    BOOL m_bCreated;
    BOOL m_bMiddleIsOn;
    BOOL m_bLayered;
};

class SmartDockingManager : public CObject {   // CSmartDockingManager
public:
    SmartDockingManager();
    ~SmartDockingManager() override;

    void Create(CWnd* owner, CRuntimeClass* guideClass, CRuntimeClass* centralGroupClass);
    void Destroy();
    void Start(CWnd* dockingWindow);
    void Stop();
    void Show(BOOL show);
    void OnMouseMove(CPoint point);
    void OnPosChange();
    void SetOuterRect(CRect outer);
    void MoveCentralGroup(const RECT& bounds, int middle, DWORD enabledAlignment);
    void ShowCentralGroup(BOOL show, DWORD enabledAlignment);
    void ShowPlaceAt(const RECT& place);
    void ShowTabbedPlaceAt(const CRect& place, int tabOffset, int tabWidth, int tabHeight);
    void HidePlace();
    void CauseCancelMode();
    bool IsStarted() const { return m_bCreated && m_bStarted; }
    int HighlightedPlace() const { return m_nHiliteSideNo; }

private:
    bool IsUnder(int place, CPoint point) const;
    void EnableCentralGuides(DWORD enabledAlignment);

    BOOL m_bStarted = FALSE;
    BOOL m_bCreated = FALSE;
    BOOL m_bShown = FALSE;
    BOOL m_bCentralGroupShown = FALSE;
    CWnd* m_pwndOwner = nullptr;
    CWnd* m_pDockingWnd = nullptr;
    DWORD m_dwEnabledAlignment = 0;
    CRect m_rcOuter;
    union { SmartDockingHighlighter m_wndPlaceMarker; };
    CObject* m_arMarkers[GuideCount]{};   // the first four belong to the manager, the others to the central group
    SmartDockingCentralGroup* m_pCentralGroup = nullptr;
    int m_nHiliteSideNo = NoGuide;
};

} // namespace openmfc::detail
