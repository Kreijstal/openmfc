// OpenMFC Feature Pack Classes
// ABI-compatible declarations for MFC Feature Pack exports
// (Visual Studio 2008+ MFC extensions: ribbon, docking, visual styles)
//
// These are minimal stub declarations for ABI compatibility.
// Full functionality requires the Feature Pack runtime.
#pragma once

#include "afxwin.h"
#include "afxole.h"

#include <cstddef>

//=============================================================================
// Forward declarations — ALL types used anywhere in this header
//=============================================================================
class CMFCToolBar;
class CMFCToolBarButton;
class CMFCToolBarImages;
struct tagAFXDrawState;
class CMFCVisualManager;
class CMFCMenuBar;
class CMFCRibbonBar;
class CMFCRibbonPanel;
class CMFCRibbonCategory;
class CMFCRibbonBaseElement;
class CMFCRibbonButton;
class CMFCBaseTabCtrl;
class CMFCTabCtrl;
class CMFCButton;
class CMFCSpinButtonCtrl;
class CMFCPopupMenu;
class CMFCPropertyGridCtrl;
class CMFCPropertyGridProperty;
class CMFCCaptionBar;
class CMFCTasksPane;
class CMFCAutoHideBar;
class CMFCAutoHideButton;
class CPane;
class CDockablePane;
class CBasePane;
class CDockSite;
class CDockBar;
class CDockBarRow;
class CDockingPanesRow;
class CPaneFrameWnd;
class CDockingManager;
class CPaneContainer;
class CFrameWndEx;
class CMDIFrameWndEx;
class CMDIChildWndEx;
class CBaseTabbedPane;
class CTabbedPane;
class CUserTool;

#ifdef OPENMFC_APPCORE_IMPL
#if defined(__GNUC__)
#define OPENMFC_MS_ABI __attribute__((ms_abi))
#else
#define OPENMFC_MS_ABI
#endif

extern "C" int OPENMFC_MS_ABI impl__CompareProps_CMFCPropertyGridCtrl__MEBAHPEBVCMFCPropertyGridProperty__0_Z(const CMFCPropertyGridCtrl*, const CMFCPropertyGridProperty*, const CMFCPropertyGridProperty*);
extern "C" void OPENMFC_MS_ABI impl__ExpandDeep_CMFCPropertyGridProperty__IEAAXH_Z(CMFCPropertyGridProperty*, int);
extern "C" void* OPENMFC_MS_ABI impl__FindSubItemByData_CMFCPropertyGridProperty__IEBAPEAV1__K_Z(const CMFCPropertyGridProperty*, unsigned __int64);
extern "C" int OPENMFC_MS_ABI impl__GetTotalItems_CMFCPropertyGridCtrl__IEBAHH_Z(const CMFCPropertyGridCtrl*, int);
extern "C" int OPENMFC_MS_ABI impl__IsSubItem_CMFCPropertyGridProperty__IEBAHPEAV1__Z(const CMFCPropertyGridProperty*, void*);
extern "C" int OPENMFC_MS_ABI impl__IsValueChanged_CMFCPropertyGridProperty__MEBAHXZ(const CMFCPropertyGridProperty*);
extern "C" int OPENMFC_MS_ABI impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(CMFCPropertyGridProperty*, int);
extern "C" void OPENMFC_MS_ABI impl__SetModifiedFlag_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty*);
extern "C" void OPENMFC_MS_ABI impl__SetOwnerList_CMFCPropertyGridProperty__IEAAXPEAVCMFCPropertyGridCtrl___Z(CMFCPropertyGridProperty*, CMFCPropertyGridCtrl*);
#endif

// Types referenced by CMFCVisualManager method signatures
class CMFCCaptionButton;
class CMFCHeaderCtrl;
class CMFCToolBarMenuButton;
class CMFCToolBarMenuButtonsButton;
class CMFCToolBarComboBoxButton;
class CMFCToolBarEditBoxButton;
class CMFCPopupMenuBar;
class CContextMenuManager;
class CKeyboardManager;
class CTooltipManager;
class CMenuHash;
class CGlobalUtils;
class CWinAppEx;
class CMFCToolTipInfo;
class CMouseManager;
class CUserToolsManager;
class CSmartDockingManager;
class CMFCShadowWnd;
class CMultiPaneFrameWnd;
class CMFCRibbonStatusBar;
class CMFCToolBarsMenuPropertyPage;
class CMFCDesktopAlertWnd;
class CMFCDesktopAlertWndButton;
class CMFCStatusBar;
class CPaneDivider;
class CMenuImages;
class CMFCRibbonButtonsGroup;
class CMFCRibbonCaptionButton;
class CMFCRibbonCategoryScroll;
class CMFCRibbonContextCaption;
class CMFCRibbonTab;
class CMFCRibbonCheckBox;
class CMFCRibbonEdit;
class CMFCRibbonGallery;
class CMFCRibbonLabel;
class CMFCRibbonMainPanel;
class CMFCRibbonProgressBar;
class CMFCRibbonSeparator;
class CMFCRibbonSlider;
class CMFCRibbonStatusBar;
class CMFCRibbonStatusBarPane;
class CMFCTasksPaneTask;
class CMFCTasksPaneTaskGroup;
class CImageList;

// CMiniFrameWnd — needed by CMFCPopupMenu, CPaneFrameWnd (must be defined before use)
class CMiniFrameWnd : public CFrameWnd {
    DECLARE_DYNAMIC(CMiniFrameWnd)
public:
    CMiniFrameWnd();
    ~CMiniFrameWnd() override;
    virtual BOOL Create(const wchar_t* className, const wchar_t* title, DWORD style,
                        const RECT& rect, CWnd* parent = nullptr, UINT id = 0);
    virtual BOOL CreateEx(DWORD exStyle, const wchar_t* className, const wchar_t* title,
                          DWORD style, const RECT& rect, CWnd* parent = nullptr, UINT id = 0);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
protected:
    BOOL PreCreateWindow(CREATESTRUCTW& create) override;
    const AFX_MSGMAP* GetMessageMap() const override;
    char _pad[24];
private:
    LRESULT OnNcCreateMessage(WPARAM, LPARAM);
    LRESULT OnNcActivateMessage(WPARAM, LPARAM);
    LRESULT OnSysCommandMessage(WPARAM, LPARAM);
    LRESULT OnFloatStatus(WPARAM, LPARAM);
    LRESULT OnQueryCenterWnd(WPARAM, LPARAM);
    LRESULT OnNcHitTest(CPoint point);
    void OnGetMinMaxInfo(MINMAXINFO* info);
};

// AFX_IDW_RIBBON_BAR — needed before CMFCRibbonBar::Create default arg
#ifndef AFX_IDW_RIBBON_BAR
#define AFX_IDW_RIBBON_BAR 0xE804
#endif

// CMenuImages — needed by CMFCVisualManager method signatures (uses IMAGES_IDS)
class CMenuImages {
public:
    enum IMAGES_IDS { IdInvalid = -1, IdMin = 0, IdMax = 30 };
    CMenuImages() {}
    char _pad[16];
};

//=============================================================================
// CMFCVisualManager - Base visual manager
//=============================================================================
class CMFCVisualManager : public CObject {
    DECLARE_DYNAMIC(CMFCVisualManager)
public:
    // Order matches afxvisualmanager.h (Regular=0, Pressed=1, Highlighted=2); ABI-visible to callers.
    enum AFX_BUTTON_STATE { ButtonsIsRegular = 0, ButtonsIsPressed = 1, ButtonsIsHighlighted = 2, ButtonsIsDisabled = 3 };

    CMFCVisualManager();
    CMFCVisualManager(int) : CMFCVisualManager() {}
    virtual ~CMFCVisualManager();

    static CMFCVisualManager* GetInstance();
    static void SetDefaultManager(CRuntimeClass* pRTI);
    static void AdjustFrames();
    static void AdjustToolbars();
    static CMFCVisualManager* CreateVisualManager(CRuntimeClass* pRTI);
    static void DestroyInstance(int bAutoDestroy = TRUE);

    virtual void OnDrawMenuBorder(CDC* pDC, CMFCPopupMenu* pMenu, CRect rect);
    virtual void OnDrawMenuImage(CDC* pDC, const CRect& rect, const CRect& rectImage);
    virtual void OnFillBarBackground(CDC* pDC, CBasePane* pBar, CRect rectClient, CRect rectClip, BOOL bNCArea = FALSE);
    virtual void OnDrawBarGripper(CDC* pDC, CRect rectGripper, BOOL bHorz, CBasePane* pBar);
    virtual void OnDrawButtonBorder(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state);
    virtual void OnDrawButtonSeparator(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, BOOL bHorz);
    virtual void OnDrawCaptionButton(CDC* pDC, CMFCCaptionButton* pButton, BOOL bHorz, BOOL bMaximized, BOOL bDisabled);
    virtual void OnDrawCaptionButtonIcon(CDC* pDC, CMFCCaptionButton* pButton, CMenuImages::IMAGES_IDS id, BOOL bHorz, BOOL bMaximized);
    virtual void OnDrawCheckBoxEx(CDC* pDC, CRect rect, int nState, BOOL bHighlighted, BOOL bPressed, BOOL bEnabled);
    virtual void OnDrawComboBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton* pButton);
    virtual void OnDrawComboDropButton(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton* pButton);
    virtual void OnDrawControlBorder(CWnd* pWndCtrl);
    virtual void OnDrawDockingBarScrollButton(CDC* pDC, CMFCToolBarButton* pButton, BOOL bUp, BOOL bHorz);
    virtual void OnDrawEditBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsHighlighted, CMFCToolBarEditBoxButton* pButton);
    virtual void OnDrawExpandingBox(CDC* pDC, CRect rect, BOOL bIsOpened, COLORREF colorBox);
    virtual void OnDrawFloatingToolbarBorder(CDC* pDC, CMFCToolBar* pToolBar, CRect rectBorder, CRect rectBorderSize);
    virtual void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsPressed, BOOL bIsHighlighted);
    virtual void OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsAscending);
    virtual void OnDrawMenuArrowOnCustomizeList(CDC* pDC, CRect rect, BOOL bSelected);
    virtual void OnDrawMenuCheck(CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rect, BOOL bHighlight, BOOL bIsRadio);
    virtual void OnDrawMenuItemButton(CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rectButton, BOOL bHighlight, BOOL bDisabled);
    virtual void OnDrawMenuResizeBar(CDC* pDC, CRect rect, int nResizeFlags);
    virtual void OnDrawMenuScrollButton(CDC* pDC, CRect rect, BOOL bIsScrollDown, BOOL bIsHighlited, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnDrawMenuShadow(CDC* pDC, const CRect& rectClient, const CRect& rectExclude, int nDepth, int iMinBrightness, int iMaxBrightness, CBitmap* pBmpSaveBottom, CBitmap* pBmpSaveRight, COLORREF color = RGB(0,0,0));
    virtual void OnDrawMenuSystemButton(CDC* pDC, CRect rect, UINT uiSystemCommand, UINT nStyle, BOOL bHighlight);
    virtual void OnDrawMiniFrameBorder(CDC* pDC, CPaneFrameWnd* pFrameWnd, CRect rectBorder, CRect rectBorderSize);
    virtual void OnDrawOutlookBarSplitter(CDC* pDC, CRect rectSplitter);
    virtual void OnDrawOutlookPageButtonBorder(CDC* pDC, CRect& rect, BOOL bIsHighlighted, BOOL bIsPressed);
    virtual void OnDrawPaneBorder(CDC* pDC, CBasePane* pBar, CRect& rect);
    virtual unsigned long OnDrawPaneCaption(CDC* pDC, CDockablePane* pBar, int n1, CRect rectCaption, CRect rectButtons);
    virtual void OnDrawPaneDivider(CDC* pDC, CPaneDivider* pSlider, CRect rect, BOOL bAutoHideMode);
    virtual void OnDrawPopupWindowBorder(CDC* pDC, CRect rect);
    virtual void OnDrawPopupWindowButtonBorder(CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton* pButton);
    virtual COLORREF OnDrawPopupWindowCaption(CDC* pDC, CRect rectCaption, CMFCDesktopAlertWnd* pPopupWnd);
    virtual void OnDrawRibbonApplicationButton(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonButtonBorder(CDC* pDC, CMFCRibbonButton* pButton);
    virtual unsigned long OnDrawRibbonButtonsGroup(CDC* pDC, CMFCRibbonButtonsGroup* pGroup, CRect rectGroup);
    virtual void OnDrawRibbonCaption(CDC* pDC, CMFCRibbonBar* pBar, CRect rectCaption, CRect rectText);
    virtual void OnDrawRibbonCaptionButton(CDC* pDC, CMFCRibbonCaptionButton* pButton);
    virtual void OnDrawRibbonCategory(CDC* pDC, CMFCRibbonCategory* pCategory, CRect rectCategory);
    virtual unsigned long OnDrawRibbonCategoryCaption(CDC* pDC, CMFCRibbonContextCaption* pCaption);
    virtual void OnDrawRibbonCategoryScroll(CDC* pDC, CMFCRibbonCategoryScroll* pScroll);
    virtual COLORREF OnDrawRibbonCategoryTab(CDC* pDC, CMFCRibbonTab* pTab, BOOL bIsActive);
    virtual void OnDrawRibbonCheckBoxOnList(CDC* pDC, CMFCRibbonCheckBox* pCheckBox, CRect rect, BOOL bIsSelected, BOOL bHighlighted);
    virtual void OnDrawRibbonDefaultPaneButton(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonDefaultPaneButtonContext(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonDesign(CDC* pDC, CMFCRibbonBar* pBar, CRect rect);
    virtual void OnDrawRibbonEdit(CDC* pDC, CMFCRibbonEdit* pEdit, CRect rect, BOOL bIsHighlighted, BOOL bIsPaneHighlighted, BOOL bIsDisabled);
    virtual void OnDrawRibbonGalleryBorder(CDC* pDC, CMFCRibbonGallery* pGallery, CRect rect);
    virtual void OnDrawRibbonLabel(CDC* pDC, CMFCRibbonLabel* pLabel, CRect rect);
    virtual void OnDrawRibbonMainPanelButtonBorder(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonMainPanelFrame(CDC* pDC, CMFCRibbonMainPanel* pPanel, CRect rect);
    virtual COLORREF OnDrawRibbonPanel(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectPanel, CRect rectCaption);
    virtual void OnDrawRibbonPanelCaption(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectCaption);
    virtual void OnDrawRibbonProgressBar(CDC* pDC, CMFCRibbonProgressBar* pProgress, CRect rectProgress, CRect rectChunk, BOOL bInfiniteMode);
    virtual void OnDrawRibbonQATSeparator(CDC* pDC, CMFCRibbonSeparator* pSeparator, CRect rect);
    virtual void OnDrawRibbonQuickAccessToolBarSeparator(CDC* pDC, CMFCRibbonSeparator* pSeparator, CRect rect);
    virtual void OnDrawRibbonSliderChannel(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect);
    virtual void OnDrawRibbonSliderThumb(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnDrawRibbonSliderZoomButton(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsZoomOut, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled);
    virtual COLORREF OnDrawRibbonStatusBarPane(CDC* pDC, CMFCRibbonStatusBar* pBar, CMFCRibbonStatusBarPane* pPane);
    virtual COLORREF OnDrawRibbonTabsFrame(CDC* pDC, CMFCRibbonBar* pBar, CRect rectTab);
    virtual void OnDrawScrollButtons(CDC* pDC, const CRect& rect, const int nBorderSize, int iImage, BOOL bHilited);
    virtual void OnDrawSeparator(CDC* pDC, CBasePane* pBar, CRect rect, BOOL bHorz);
    virtual void OnDrawShowAllMenuItems(CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state);
    virtual void OnDrawSpinButtons(CDC* pDC, CRect rectSpin, int nState, BOOL bOrientation, BOOL bIsHovered);
    virtual void OnDrawStatusBarPaneBorder(CDC* pDC, CMFCStatusBar* pBar, CRect rectPane, UINT uiID, UINT nStyle);
    virtual void OnDrawStatusBarProgress(CDC* pDC, CMFCStatusBar* pBar, CRect rectProgress, int nProgressTotal, int nProgressCurr, COLORREF clrBar, COLORREF clrProgressBarDest, COLORREF clrProgressText, BOOL bProgressText);
    virtual void OnDrawStatusBarSizeBox(CDC* pDC, CMFCStatusBar* pBar, CRect rectSizeBox);
    virtual void OnDrawTab(CDC* pDC, CRect rectTab, int iTab, BOOL bIsActive, const CMFCBaseTabCtrl* pTabWnd);
    virtual void OnDrawTabButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd, int nID, BOOL bIsHilited, BOOL bIsPressed);
    virtual void OnDrawTabCloseButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd, BOOL bIsHilited, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnDrawTabContent(CDC* pDC, CRect rectTab, int iTab, BOOL bIsActive, const CMFCBaseTabCtrl* pTabWnd, COLORREF clrText);
    virtual void OnDrawTabsButtonBorder(CDC* pDC, CRect& rect, CMFCButton* pButton, UINT uiState, CMFCBaseTabCtrl* pWndTab);
    virtual void OnDrawTask(CDC* pDC, CMFCTasksPaneTask* pTask, CImageList* pIcons, BOOL bIsHighlighted, BOOL bIsSelected);
    virtual void OnDrawTasksGroupCaption(CDC* pDC, CMFCTasksPaneTaskGroup* pGroup, BOOL bIsHighlighted, BOOL bIsSelected, BOOL bCanCollapse);
    virtual void OnDrawTasksGroupAreaBorder(CDC* pDC, CRect rect, BOOL bSpecial, BOOL bNoTitle);
    virtual void OnDrawTearOffCaption(CDC* pDC, CRect rectCaption, BOOL bIsActive);
    virtual void OnDrawToolBoxFrame(CDC* pDC, const CRect& rect);
    virtual COLORREF GetToolbarDisabledTextColor();
    virtual COLORREF GetToolbarHighlightColor();
    virtual int GetShowAllMenuItemsHeight(CDC* pDC, const CSize& sizeDefault);
    virtual CSize GetCaptionButtonExtraBorder() const { return CSize(0, 0); }

    virtual CSize GetButtonExtraBorder() const { return CSize(0, 0); }
    virtual BOOL IsOwnerDrawCaption() { return FALSE; }
    virtual BOOL OnSetWindowRegion(CWnd*, CSize);
    virtual int GetPopupMenuBorderSize() const {
        return *reinterpret_cast<const int*>(reinterpret_cast<const unsigned char*>(this) + 0xf4);
    }

    COLORREF GetHighlightedColor(UINT nColorIndex) const;
    static COLORREF GetThemeColor(COLORREF clrBase, int nIntensity);

protected:
    char _visualmanager_padding[256];
};

// Office variant visual managers (minimal stubs)
class CMFCVisualManagerOffice2003 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerOffice2003)
public:
    CMFCVisualManagerOffice2003();
    virtual ~CMFCVisualManagerOffice2003();
    static CObject* AFXAPI CreateObject();
protected:
    char _pad[64];
};

class CMFCVisualManagerOffice2007 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerOffice2007)
public:
    enum Style {
        Office2007_LunaBlue = 0,
        Office2007_ObsidianBlack = 1,
        Office2007_Silver = 2,
        Office2007_Aqua = 3
    };
    CMFCVisualManagerOffice2007();
    virtual ~CMFCVisualManagerOffice2007();
    static CObject* AFXAPI CreateObject();
    static int SetStyle(Style style, const wchar_t* lpszPath = nullptr);
    static Style GetStyle();
protected:
    char _pad[64];
};

class CMFCVisualManagerOfficeXP : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerOfficeXP)
public:
    CMFCVisualManagerOfficeXP();
    CMFCVisualManagerOfficeXP(int) : CMFCVisualManagerOfficeXP() {}
    virtual ~CMFCVisualManagerOfficeXP();
    static CObject* AFXAPI CreateObject();
protected:
    char _pad[64];
};

class CMFCVisualManagerVS2005 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerVS2005)
public:
    CMFCVisualManagerVS2005();
    virtual ~CMFCVisualManagerVS2005();
    static CObject* AFXAPI CreateObject();
protected:
    char _pad[64];
};

class CMFCVisualManagerWindows : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerWindows)
public:
    CMFCVisualManagerWindows();
    CMFCVisualManagerWindows(int) : CMFCVisualManagerWindows() {}
    virtual ~CMFCVisualManagerWindows();
    CSize GetCaptionButtonExtraBorder() const override;
    static CObject* AFXAPI CreateObject();
protected:
    char _pad[64];
};

class CMFCVisualManagerWindows7 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerWindows7)
public:
    CMFCVisualManagerWindows7();
    virtual ~CMFCVisualManagerWindows7();
    static CObject* AFXAPI CreateObject();
    static int SetStyle(const wchar_t* lpszPath);
protected:
    char _pad[64];
};
class CMFCVisualManagerAero : public CMFCVisualManager { DECLARE_DYNAMIC(CMFCVisualManagerAero) public: CMFCVisualManagerAero(); virtual ~CMFCVisualManagerAero(); protected: char _pad[64]; };

//=============================================================================
// Aggregates embedded by value in CPane / CMFCToolBar
//=============================================================================
// POD mirror of the embedded retail member; no constructor or virtual is
// added. Offsets are established by the constructor and Init function entries
// (RVA 0x553c0 and 0x55500, mfc140u). The vfptr word is explicit storage, not
// an OpenMFC C++ vptr.
struct CMFCDragFrameImplLayout {   // retail sizeof 0x80
    void* vfptr;                    // +0x00, constructor entry 0x553c0 (mfc140u)
    POINT m_ptHot;                  // +0x08, constructor entry 0x553c0 (mfc140u)
    RECT m_rectDrag;                // +0x10, constructor entry 0x553c0 (mfc140u)
    RECT m_rectExpectedDocked;      // +0x20, constructor entry 0x553c0 (mfc140u)
    BOOL m_bDockToTab;              // +0x30, constructor entry 0x553c0 (mfc140u)
    BOOL m_bDragStarted;             // +0x34, constructor entry 0x553c0 (mfc140u)
    int m_nInsertedTabID;            // +0x38, constructor entry 0x553c0 (mfc140u)
    void* m_pFinalTargetBar;          // +0x40, constructor entry 0x553c0 (mfc140u)
    void* m_pOldTargetBar;            // +0x48, constructor entry 0x553c0 (mfc140u)
    int m_nOldThickness;              // +0x50, constructor entry 0x553c0 (mfc140u)
    CWnd* m_pDraggedWnd;              // +0x58, Init entry 0x55500 (mfc140u)
    CDockingManager* m_pDockManager;  // +0x60, Init entry 0x55500 (mfc140u)
    void* m_pTargetBar;               // +0x68, retail constructor entry 0x553c0 (mfc140u)
    CWnd* m_pWndDummy;                // +0x70, retail constructor entry 0x553c0 (mfc140u)
    BOOL m_bFrameTabDrawn;            // +0x78, retail constructor entry 0x553c0 (mfc140u)
};
struct CMFCDragFrameImpl {
    CMFCDragFrameImplLayout m_layout;
};
static_assert(offsetof(CMFCDragFrameImplLayout, vfptr) == 0x00, "CMFCDragFrameImpl vfptr");
static_assert(offsetof(CMFCDragFrameImplLayout, m_ptHot) == 0x08, "CMFCDragFrameImpl::m_ptHot");
static_assert(offsetof(CMFCDragFrameImplLayout, m_rectDrag) == 0x10, "CMFCDragFrameImpl::m_rectDrag");
static_assert(offsetof(CMFCDragFrameImplLayout, m_rectExpectedDocked) == 0x20, "CMFCDragFrameImpl::m_rectExpectedDocked");
static_assert(offsetof(CMFCDragFrameImplLayout, m_bDockToTab) == 0x30, "CMFCDragFrameImpl::m_bDockToTab");
static_assert(offsetof(CMFCDragFrameImplLayout, m_bDragStarted) == 0x34, "CMFCDragFrameImpl::m_bDragStarted");
static_assert(offsetof(CMFCDragFrameImplLayout, m_nInsertedTabID) == 0x38, "CMFCDragFrameImpl::m_nInsertedTabID");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pFinalTargetBar) == 0x40, "CMFCDragFrameImpl::m_pFinalTargetBar");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pOldTargetBar) == 0x48, "CMFCDragFrameImpl::m_pOldTargetBar");
static_assert(offsetof(CMFCDragFrameImplLayout, m_nOldThickness) == 0x50, "CMFCDragFrameImpl::m_nOldThickness");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pDraggedWnd) == 0x58, "CMFCDragFrameImpl::m_pDraggedWnd");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pDockManager) == 0x60, "CMFCDragFrameImpl::m_pDockManager");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pTargetBar) == 0x68, "CMFCDragFrameImpl::m_pTargetBar");
static_assert(offsetof(CMFCDragFrameImplLayout, m_pWndDummy) == 0x70, "CMFCDragFrameImpl::m_pWndDummy");
static_assert(offsetof(CMFCDragFrameImplLayout, m_bFrameTabDrawn) == 0x78, "CMFCDragFrameImpl::m_bFrameTabDrawn");
static_assert(sizeof(CMFCDragFrameImplLayout) == 0x80, "CMFCDragFrameImpl retail layout size");
static_assert(offsetof(CMFCDragFrameImpl, m_layout) == 0x00, "CMFCDragFrameImpl layout view");
static_assert(sizeof(CMFCDragFrameImpl) == 0x80, "CMFCDragFrameImpl retail size");

// CRecentPaneContainerInfo's retail 0x68-byte member, expressed only as POD
// storage so CPane's raw-zeroing constructor keeps its existing semantics.
// Member order/offsets are corroborated by constructor entry RVA 0xd17b0
// (mfc140u); CRecentDockSiteInfo constructs the two subobjects at +0x48/+0xb0
// in constructor entry RVA 0xd1a80 (mfc140u).
struct CRecentPaneContainerInfoStorage {
    void* vfptr;                       // +0x00
    RECT m_rectDockedRect;             // +0x08
    int m_nRecentPercent;              // +0x18
    BOOL m_bIsRecentLeftBar;           // +0x1c
    struct ListStorage {
        void* vfptr;                   // +0x00
        void* m_pNodeHead;             // +0x08
        void* m_pNodeTail;             // +0x10
        INT_PTR m_nCount;              // +0x18
        void* m_pNodeFree;             // +0x20
        void* m_pBlocks;               // +0x28
        INT_PTR m_nBlockSize;           // +0x30
    } m_lstRecentListOfBars;            // +0x20; retail CList<HWND, HWND>
    void* m_pRecentBarContainer;        // +0x58
    void* m_pRecentContainerOfTabWnd;   // +0x60
};
static_assert(offsetof(CRecentPaneContainerInfoStorage, vfptr) == 0x00, "recent pane info vfptr");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_rectDockedRect) == 0x08, "recent pane rect");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_nRecentPercent) == 0x18, "recent pane percent");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_bIsRecentLeftBar) == 0x1c, "recent pane side");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_lstRecentListOfBars) == 0x20, "recent pane list");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_pRecentBarContainer) == 0x58, "recent pane container");
static_assert(offsetof(CRecentPaneContainerInfoStorage, m_pRecentContainerOfTabWnd) == 0x60, "recent tab container");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, vfptr) == 0x00, "recent pane list vfptr");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_pNodeHead) == 0x08, "recent pane list head");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_pNodeTail) == 0x10, "recent pane list tail");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_nCount) == 0x18, "recent pane list count");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_pNodeFree) == 0x20, "recent pane list free node");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_pBlocks) == 0x28, "recent pane list blocks");
static_assert(offsetof(CRecentPaneContainerInfoStorage::ListStorage, m_nBlockSize) == 0x30, "recent pane list block size");
static_assert(sizeof(CRecentPaneContainerInfoStorage::ListStorage) == 0x38, "recent pane CList size");
static_assert(sizeof(CRecentPaneContainerInfoStorage) == 0x68, "recent pane info size");

struct CRecentDockSiteInfoLayout { // retail sizeof 0x120
    void* vfptr;                                  // +0x00; ctor entry 0xd1a80 (mfc140u)
    RECT m_rectRecentFloatingRect;                // +0x08; Init entry 0xd1b90 (mfc140u)
    DWORD m_dwRecentAlignmentToFrame;             // +0x18; Init entry 0xd1b90 (mfc140u)
    int m_nRecentTabNumber;                       // +0x1c; Init entry 0xd1b90 (mfc140u)
    int m_nRecentRowIndex;                        // +0x20; Init entry 0xd1b90 (mfc140u)
    CDockSite* m_pRecentDockBar;                  // +0x28; Init entry 0xd1b90 (mfc140u)
    CDockingPanesRow* m_pRecentDockBarRow;        // +0x30; Init entry 0xd1b90 (mfc140u)
    HWND m_hRecentDefaultSlider;                  // +0x38; Init entry 0xd1b90 (mfc140u)
    HWND m_hRecentMiniFrame;                      // +0x40; Init entry 0xd1b90 (mfc140u)
    CRecentPaneContainerInfoStorage m_recentSliderInfo;    // +0x48; ctor entry 0xd1a80 (mfc140u)
    CRecentPaneContainerInfoStorage m_recentMiniFrameInfo; // +0xb0; ctor entry 0xd1a80 (mfc140u)
    CPane* m_pBar;                                // +0x118; ctor entry 0xd1a80 (mfc140u)
};
struct CRecentDockSiteInfo {
    union {
        CRecentDockSiteInfoLayout m_layout;
        // Legacy byte view retained for untouched source revisions; the named
        // POD layout above is the primary model and has the same 0x120 bytes.
        char _storage[0x120];
    };
};
static_assert(offsetof(CRecentDockSiteInfoLayout, vfptr) == 0x00, "recent info vfptr");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_rectRecentFloatingRect) == 0x08, "recent floating rect");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_dwRecentAlignmentToFrame) == 0x18, "recent alignment");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_nRecentTabNumber) == 0x1c, "recent tab number");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_nRecentRowIndex) == 0x20, "recent row index");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_pRecentDockBar) == 0x28, "recent dock site");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_pRecentDockBarRow) == 0x30, "recent row");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_hRecentDefaultSlider) == 0x38, "recent default slider");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_hRecentMiniFrame) == 0x40, "recent mini-frame");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_recentSliderInfo) == 0x48, "recent slider info");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_recentMiniFrameInfo) == 0xb0, "recent mini-frame info");
static_assert(offsetof(CRecentDockSiteInfoLayout, m_pBar) == 0x118, "recent pane pointer");
static_assert(sizeof(CRecentDockSiteInfoLayout) == 0x120, "CRecentDockSiteInfo layout size");
static_assert(offsetof(CRecentDockSiteInfo, m_layout) == 0x00, "CRecentDockSiteInfo layout view");
static_assert(offsetof(CRecentDockSiteInfo, _storage) == 0x00, "CRecentDockSiteInfo legacy byte view");
static_assert(sizeof(CRecentDockSiteInfo) == 0x120, "CRecentDockSiteInfo retail size");
struct CMFCControlBarImpl {  // retail sizeof 16
    char _storage[16];
};
class CMFCToolBarDropSource : public COleDropSource {
public:
    CMFCToolBarDropSource();
    ~CMFCToolBarDropSource() override;
    SCODE QueryContinueDrag(BOOL escape, DWORD keys) override;
    SCODE GiveFeedback(DROPEFFECT effect) override;
    BOOL OnBeginDrag(CWnd* window) override;
    bool DragReachedDrop() const { return m_bReleased != FALSE; }

    BOOL m_bDeleteOnDrop;
    BOOL m_bEscapePressed;
    BOOL m_bDragStarted;
    BOOL m_bReleased;  // Fits in the native alignment padding before the handles.
    HCURSOR m_hcurDelete;
    HCURSOR m_hcurMove;
    HCURSOR m_hcurCopy;
};
static_assert(sizeof(CMFCToolBarDropSource) == 0x90 &&
              offsetof(CMFCToolBarDropSource, m_bDeleteOnDrop) == 0x68 &&
              offsetof(CMFCToolBarDropSource, m_hcurCopy) == 0x88, "native toolbar drop source");

class CMFCToolBarDropTarget : public COleDropTarget {
public:
    CMFCToolBarDropTarget();
    ~CMFCToolBarDropTarget() override;
    BOOL Register(CMFCToolBar* owner);

    DROPEFFECT OnDragEnter(CWnd*, COleDataObject*, DWORD, CPoint) override;
    void OnDragLeave(CWnd*) override;
    DROPEFFECT OnDragOver(CWnd*, COleDataObject*, DWORD, CPoint) override;
    DROPEFFECT OnDropEx(CWnd*, COleDataObject*, DROPEFFECT, DROPEFFECT, CPoint) override;

    CMFCToolBar* m_pOwner;

private:
    bool Accepts(COleDataObject* data) const;
};
static_assert(sizeof(CMFCToolBarDropTarget) == 0x70 &&
              offsetof(CMFCToolBarDropTarget, m_pOwner) == 0x68, "native toolbar drop target");
class CMFCToolTipCtrl;

//=============================================================================
// CAccessibilityData - accessibility block embedded by value in CBasePane
//=============================================================================
// Layout harvested with /d1reportSingleClassLayoutCAccessibilityData:
// six CStrings, then the role/state/hit fields, then the rect and point.
// No vtable in retail, so this must not gain virtual functions.
class CAccessibilityData {
public:
    CAccessibilityData()
        : m_nAccRole(0), m_bAccState(0), m_nAccHit(0),
          m_rectAccLocation(0, 0, 0, 0), m_ptAccHit(0, 0) {}

    CString m_strAccName;        // 0x00
    CString m_strAccValue;       // 0x08
    CString m_strDescription;    // 0x10
    CString m_strAccKeys;        // 0x18
    CString m_strAccHelp;        // 0x20
    CString m_strAccDefAction;   // 0x28
    DWORD   m_nAccRole;          // 0x30
    long    m_bAccState;         // 0x34
    long    m_nAccHit;           // 0x38 (+4 pad)
    CRect   m_rectAccLocation;   // 0x3C
    CPoint  m_ptAccHit;          // 0x4C (+4 tail pad)
};                               // sizeof 88

//=============================================================================
// CBasePane - Base pane class
//=============================================================================
class CBasePane : public CWnd {
    DECLARE_DYNAMIC(CBasePane)
public:
    CBasePane();
    virtual ~CBasePane();

    virtual BOOL CanAcceptPane(const CBasePane* pBar) const;
    virtual BOOL CanAutoHide() const;
    virtual BOOL CanBeAttached() const;
    virtual BOOL CanBeClosed() const;
    virtual BOOL CanBeDocked() const;
    virtual BOOL CanBeFloating() const;
    virtual BOOL CanBeResized() const;
    virtual BOOL CanFloat() const;
    virtual BOOL DoesAllowSiblingBars() const;
    virtual BOOL HasGripper() const;
    virtual BOOL IsAccessibilityCompatible();
    void SetPaneAlignment(DWORD dwAlignment);
    DWORD GetPaneAlignment() const;
    virtual void* SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra);
    virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);
    virtual void RecalcLayout();

public:
    // Retail member layout, harvested with
    //   cl.exe /d1reportSingleClassLayoutCBasePane
    // against the shipping MFC headers. Absolute offsets in comments; the base
    // CWnd subobject occupies 0..231. Replaces a 128-byte padding blob that
    // made the class 360 bytes instead of the retail 424, so every derived
    // pane (CPane, CDockablePane, CMFCToolBar, ...) started at a wrong offset.
    BOOL           m_bVisible;                // 0x0E8 232
    BOOL           m_bRecentVisibleState;     // 0x0EC 236
    BOOL           m_bIsRestoredFromRegistry; // 0x0F0 240
    BOOL           m_bIsDlgControl;           // 0x0F4 244
    BOOL           m_bIsMDITabbed;            // 0x0F8 248
    BOOL           m_bEnableIDChecking;       // 0x0FC 252
    DWORD          m_dwEnabledAlignment;      // 0x100 256
    DWORD          m_dwStyle;                 // 0x104 260
    DWORD          m_dwControlBarStyle;       // 0x108 264 (+4 tail pad)
    CDockSite*     m_pDockSite;               // 0x110 272
    CRect          m_rectBar;                 // 0x118 280
    CDockBar*      m_pParentDockBar;          // 0x128 296
    CDockBarRow*   m_pDockBarRow;             // 0x130 304
    int            m_dockMode;                // 0x138 312 AFX_DOCK_TYPE (+4 pad)
    const wchar_t* m_lpszBarTemplateName;     // 0x140 320
    CSize          m_sizeDialog;              // 0x148 328
    CAccessibilityData m_AccData;             // 0x150 336 (88 bytes)
};                                            // 0x1A8 424

//=============================================================================
// CPane - Standard docking pane
//=============================================================================
class CPane : public CBasePane {
    DECLARE_DYNAMIC(CPane)
public:
    CPane();
    virtual ~CPane();

    virtual BOOL CanBeDocked() const override;
    virtual BOOL CanFloat() const override;
    virtual void RecalcLayout() override;
    virtual void GetMinSize(CSize& size) const { size = m_sizeMin; }

    BOOL FloatPaneWindow(const RECT& bounds, int dockMethod, bool show, CDockingManager* manager = nullptr);
    BOOL DockToRecentPosition();
    void ReleaseFloatingFrame();

protected:
    void PostNcDestroy() override;

public:
    void OnDragMouseMove(UINT flags, CPoint point);
    void OnDragButtonUp(UINT flags, CPoint point);
    void OnCancelDrag();
    LRESULT OnDragCaptureChanged(WPARAM, LPARAM);

    // Retail member layout, harvested with /d1reportSingleClassLayoutCPane.
    // The CBasePane subobject occupies 0..423; own members start at 424.
    // Replaces a 64-byte padding blob that made CPane 424 bytes instead of the
    // retail 1016 — a 592-byte shortfall that displaced every derived pane.
    BOOL    m_bDisableMove;              // 0x1A8 424 (BOOL, +3 pad in retail)
    BOOL    m_bFirstInGroup;             // 0x1AC 428
    BOOL    m_bLastInGroup;              // 0x1B0 432
    BOOL    m_bActiveInGroup;            // 0x1B4 436
    int     m_nCount;                    // 0x1B8 440 (+4 tail pad)
    void*   m_pData;                     // 0x1C0 448
    int     m_cxLeftBorder;              // 0x1C8 456
    int     m_cxRightBorder;             // 0x1CC 460
    int     m_cyTopBorder;               // 0x1D0 464
    int     m_cyBottomBorder;            // 0x1D4 468
    int     m_cxDefaultGap;              // 0x1D8 472
    int     m_nMRUWidth;                 // 0x1DC 476
    CRect   m_rectVirtual;               // 0x1E0 480
    CRect   m_rectDragImmediate;         // 0x1F0 496
    CSize   m_sizeMin;                   // 0x200 512
    CPoint  m_ptClientHotSpot;           // 0x208 520
    BYTE    m_bCaptured;                 // 0x210 528  (single bytes in retail,
    BYTE    m_bDisableChangeHot;         // 0x211 529   not BOOLs)
    BYTE    m_bDblClick;                 // 0x212 530  (+1 pad)
    BOOL    m_bDragMode;                 // 0x214 532
    BOOL    m_bExclusiveRow;             // 0x218 536
    BOOL    m_bPinState;                 // 0x21C 540
    UINT    m_nID;                       // 0x220 544 (+4 tail pad)
    HWND    m_hwndMiniFrameToBeClosed;   // 0x228 552
    CRuntimeClass* m_pMiniFrameRTC;      // 0x230 560
    CMFCDragFrameImpl   m_dragFrameImpl; // 0x238 568 (128 bytes)
    CRecentDockSiteInfo m_recentDockInfo;// 0x2B8 696 (288 bytes)
    CRect   m_rectSavedDockedRect;       // 0x3D8 984
    BOOL    m_bRecentFloatingState;      // 0x3E8 1000
    BOOL    m_bWasFloatingBeforeMove;    // 0x3EC 1004
    BOOL    m_bWasFloatingBeforeTabbed;  // 0x3F0 1008 (+4 tail pad)
};                                       // 0x3F8 1016

//=============================================================================
// CDockablePane - Dockable pane with caption
//=============================================================================
class CDockablePane : public CPane {
    OPENMFC_DECLARE_MFC_SERIAL(CDockablePane)
public:
    void Serialize(CArchive& archive) override;
    CDockablePane();
    virtual ~CDockablePane();

    virtual BOOL CanBeAttached() const override;
    virtual BOOL CanAutoHide() const override;
    CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz) override;
    void EnableAutohideAll();
    virtual CMFCAutoHideBar* SetAutoHideMode(BOOL mode, DWORD alignment, CMFCAutoHideBar* bar = nullptr,
                                            BOOL useTimer = TRUE);
    BOOL IsAutoHideMode() const;
    BOOL IsTabbed() const;
    CMFCAutoHideBar* BeginAutoHide(CDockingManager& manager, DWORD alignment, CMFCAutoHideBar* bar, BOOL useTimer);
    void EndAutoHide(BOOL restoreWindow);
    void OnTimer(UINT_PTR timer);

protected:
    void PostNcDestroy() override;
    DECLARE_MESSAGE_MAP()

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    CRect m_rectCloseButton; // +0x3f8
    bool m_bPrepareToFloat; // +0x408
    bool m_bReadyToFloat; // +0x409
    int m_cyGripper; // +0x40c
    int m_nLastPercent; // +0x410
    int m_nBorderSize; // +0x414
    BOOL m_bHasGripper; // +0x418
    BOOL m_bActive; // +0x41c
    BOOL m_bEnableAutoHideAll; // +0x420
    DWORD m_dwSCBStyle; // +0x424
    CRect m_rectRedraw; // +0x428
    BOOL m_bPinState; // +0x438
    UINT_PTR m_nAutoHideConditionTimerID; // +0x440
    UINT_PTR m_nSlideTimer; // +0x448
    int m_nSlideStep; // +0x450
    int m_nSlideDelta; // +0x454
    CRect m_rectRestored; // +0x458
    BOOL m_bIsSliding; // +0x468
    BOOL m_bIsResizing; // +0x46c
    BOOL m_bIsHiding; // +0x470
    UINT m_ahSlideMode; // +0x474
    CMFCAutoHideButton * m_pAutoHideButton; // +0x478
    CMFCAutoHideBar * m_pAutoHideBar; // +0x480
    CObArray m_arrButtons; // +0x488
    CRuntimeClass * m_pTabbedControlBarRTC; // +0x4b0
    CToolTipCtrl * m_pToolTip; // +0x4b8
    HWND m_hDefaultSlider; // +0x4c0
    HWND m_hRestoredDefaultSlider; // +0x4c8
    UINT m_nHot; // +0x4d0
    UINT m_nHit; // +0x4d4
    BOOL m_bCaptionButtonsCaptured; // +0x4d8
};

//=============================================================================
// CMFCToolBarButton
//=============================================================================
class CMFCToolBarButton : public CObject {
    DECLARE_SERIAL(CMFCToolBarButton)
public:
    CMFCToolBarButton();
    CMFCToolBarButton(UINT uiCmdID, int iImage, const wchar_t* lpszText = nullptr, BOOL bUserButton = FALSE, BOOL bLocked = FALSE);
    virtual ~CMFCToolBarButton();
    void Serialize(CArchive& archive) override;

    static CLIPFORMAT GetClipboardFormat();
    static CMFCToolBarButton* CreateFromOleData(COleDataObject* dataObject);
    static void SetClipboardFormatName(const wchar_t* lpszClipboardFormatName);

    // Keep the leading toolbar-button virtuals in retail MFC order.
    virtual BOOL PrepareDrag(COleDataSource& source);
    virtual BOOL CanBeDropped(CMFCToolBar*) { return TRUE; }
    virtual void CopyFrom(const CMFCToolBarButton& source);
    virtual void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                        BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled);
    virtual SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal);
    virtual BOOL OnClick(CWnd*, BOOL = TRUE) { return FALSE; }
    virtual BOOL OnClickUp() { return FALSE; }
    virtual void OnChangeParentWnd(CWnd* parent);
    virtual BOOL ExportToMenuButton(CMFCToolBarMenuButton& menuButton) const;
    virtual void OnMove() {}
    virtual void OnSize(int) {}
    virtual HWND GetHwnd() { return nullptr; }
    virtual BOOL CanBeStretched() const { return FALSE; }
    virtual BOOL NotifyCommand(int) { return FALSE; }
    virtual void OnAddToCustomizePage() {}
    virtual HBRUSH OnCtlColor(CDC*, UINT) { return nullptr; }
    virtual void OnDblClk(CWnd*) {}
    virtual BOOL CanBeStored() const { return TRUE; }

    virtual BOOL HaveHotBorder() const { return TRUE; }
    virtual void OnCancelMode() {}
    virtual void OnGlobalFontsChanged() {}
    virtual BOOL IsEditable() const;
    virtual BOOL OnContextHelp(CWnd*) { return FALSE; }
    virtual BOOL OnCustomizeMenu(CMenu*) { return FALSE; }
    virtual int OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected);
    virtual BOOL IsDroppedDown() const { return FALSE; }
    virtual BOOL OnBeforeDrag() const { return TRUE; }
    virtual BOOL OnBeforeDrop(CMFCToolBar*) { return TRUE; }

    int GetImage() const { return m_bUserButton ? m_iUserImage : m_iImage; }
    BOOL IsLocked() const { return m_bLocked; }
    BOOL IsHidden() const { return m_bIsHidden; }
    BOOL IsVisible() const { return m_bVisible; }
    BOOL IsHorizontal() const { return m_bHorz; }

    // Exact MSVC instance layout (sizeof 136), harvested byte-for-byte from real
    // mfc140u via tools/harvest/family. Member offsets MUST match so a real MSVC
    // client (compiled vs the real MFC headers) reads our fields where it expects
    // them. (Was a wrong 64-byte stub with members in the wrong order.)
    BOOL      m_bUserButton;          // @8
    BOOL      m_bText;                // @12
    BOOL      m_bImage;               // @16
    BOOL      m_bWrap;                // @20
    BOOL      m_bWholeText;           // @24
    BOOL      m_bTextBelow;           // @28
    BOOL      m_bDragFromCollection;  // @32
    UINT      m_nID;                  // @36
    UINT      m_nStyle;               // @40
    DWORD_PTR m_dwdItemData;          // @48
    CString   m_strText;              // @56
    CString   m_strTextCustom;        // @64

    static CString m_strClipboardFormatName;
    static BOOL    m_bWrapText;
    static BOOL    m_bUpdateImages;

    // Real MFC declares these protected; kept public here (protection is compile-time
    // only and has no ABI/offset impact) so existing derived-class code compiles.
    int   m_iImage;          // @72
    int   m_iUserImage;      // @76
    BOOL  m_bLocked;         // @80
    BOOL  m_bIsHidden;       // @84
    BOOL  m_bDisableFill;    // @88
    BOOL  m_bExtraSize;      // @92
    BOOL  m_bHorz;           // @96
    BOOL  m_bVisible;        // @100
    CRect m_rect;            // @104
    CSize m_sizeText;        // @120
    CWnd* m_pWndParent;      // @128
};

//=============================================================================
// CMFCToolBar - Feature Pack toolbar
//=============================================================================
//=============================================================================
// CMFCToolBarImages - Feature Pack toolbar image collection
//=============================================================================
class CMFCToolBarImages {
public:
    CMFCToolBarImages();
    explicit CMFCToolBarImages(BOOL bReadOnly);
    virtual ~CMFCToolBarImages();

    BOOL Load(UINT nIDResource, HINSTANCE hInstRes = nullptr, BOOL bAdd = FALSE);
    BOOL Load(const wchar_t* lpszBitmapFileName, DWORD dwMaxFileSize = 0);
    BOOL LoadStr(const wchar_t* lpszResourceName, HINSTANCE hInstRes, BOOL bAdd = FALSE);
    BOOL Save(const wchar_t* lpszBitmapFileName = nullptr);

    int AddImage(HBITMAP hbmp, BOOL bSetBitmapSize = FALSE);
    int AddImage(const CMFCToolBarImages& images, int sourceIndex);
    int AddIcon(HICON hIcon, BOOL alphaBlend = FALSE);

    void Clear();
    void Initialize();
    void CommonInit(BOOL bFreeImageList = TRUE);

    int GetCount() const;
    BOOL IsValid() const;
    CSize GetImageSize(BOOL destination = FALSE) const { return destination ? m_sizeImageDest : m_sizeImage; }
    int GetResourceOffset(UINT resourceID) const;
    BOOL CopyTo(CMFCToolBarImages& destination) const;
    BOOL DeleteImage(int index);
    HICON ExtractIcon(int index) const;
    BOOL CopyImageToClipboard(int index);
    BOOL PrepareDrawImage(tagAFXDrawState& state, CSize size = CSize(0, 0), BOOL fadeInactive = FALSE);
    void EndDrawImage(tagAFXDrawState& state);
    BOOL Draw(CDC* dc, int x, int y, int index, BOOL highlighted = FALSE, BOOL disabled = FALSE,
              BOOL indeterminate = FALSE, BOOL shadow = FALSE, BOOL inactive = FALSE, BYTE alpha = 255);
    BOOL DrawEx(CDC* dc, CRect bounds, int index, int horizontal = 0, int vertical = 0,
                CRect source = CRect(0, 0, 0, 0), BYTE alpha = 255);

private:
    void ReleaseImageWell();
    int StoreImageStrip(HBITMAP bitmap, BOOL append, const CSize* cellSize = nullptr);

protected:
    // Zeroes the retail member block and applies retail's non-zero defaults;
    // shared by both constructors.
    void InitMembers();
public:

    // These three are STATIC in retail MFC (afxtoolbarimages.h declares them
    // AFX_IMPORT_DATA static, and IsRTL()/GetDisabledImageAlpha()/
    // GetFadedImageAlpha() are static accessors). Declaring them as instance
    // members added 8 bytes to every CMFCToolBarImages — and CMFCToolBar
    // embeds eight of them.
    static BOOL m_bIsRTL;
    static BYTE m_nDisabledImageAlpha;
    static BYTE m_nFadedImageAlpha;

    static BOOL m_bDisableTrueColorAlpha;
    static BOOL m_bIsDrawOnGlass;
    static BOOL m_bMultiThreaded;

protected:
    // Retail member layout, harvested with
    //   cl.exe /d1reportSingleClassLayoutCMFCToolBarImages
    // Replaces a 64-byte padding blob (sizeof 80) with the real 408-byte
    // shape. CMFCToolBar embeds EIGHT of these by value, so a 328-byte
    // shortfall here displaced ~2.6KB of that class on its own.
    int     m_iCount;                        // 0x008   8
    int     m_nBitsPerPixel;                 // 0x00C  12
    int     m_nGrayImageLuminancePercentage; // 0x010  16
    int     m_nLightPercentage;              // 0x014  20
    BOOL    m_bInitialized;                  // 0x018  24
    BOOL    m_bUserImagesList;               // 0x01C  28
    BOOL    m_bModified;                     // 0x020  32
    BOOL    m_bStretch;                      // 0x024  36
    BOOL    m_bReadOnly;                     // 0x028  40
    BOOL    m_bIsTemporary;                  // 0x02C  44
    BOOL    m_bFadeInactive;                 // 0x030  48
    BOOL    m_bIsGray;                       // 0x034  52
    BOOL    m_bMapTo3DColors;                // 0x038  56
    BOOL    m_bAlwaysLight;                  // 0x03C  60
    BOOL    m_bAutoCheckPremlt;              // 0x040  64
    BOOL    m_bCreateMonoDC;                 // 0x044  68
    CDC     m_dcMem;                         // 0x048  72 (32 bytes)
    CSize   m_sizeImage;                     // 0x068 104
    CSize   m_sizeImageOriginal;             // 0x070 112
    CSize   m_sizeImageDest;                 // 0x078 120
    CRect   m_rectLastDraw;                  // 0x080 128
    CRect   m_rectSubImage;                  // 0x090 144
    HBITMAP m_hbmImageWell;                  // 0x0A0 160
    HBITMAP m_hbmImageLight;                 // 0x0A8 168
    HBITMAP m_hbmImageShadow;                // 0x0B0 176
    CString m_strUDLPath;                    // 0x0B8 184
    CBitmap m_bmpMem;                        // 0x0C0 192 (16 bytes)
    void*   m_pBmpOriginal;                  // 0x0D0 208
    COLORREF m_clrTransparent;               // 0x0D8 216
    COLORREF m_clrTransparentOriginal;       // 0x0DC 220
    COLORREF m_clrImageShadow;               // 0x0E0 224 (+4 pad)
    double  m_dblScale;                      // 0x0E8 232
    // Three collections held by value. Their internals are not modelled; the
    // sizes are the harvested retail ones (CList 56, CList 56, CMap 56) and
    // pin the end of the object at 408.
    char    m_lstOrigResIds[56];             // 0x0F0 240
    char    m_lstOrigResInstances[56];       // 0x128 296
    char    m_mapOrigResOffsets[56];         // 0x160 352
                                             // 0x198 408
};
// CMFCBaseToolBar - intermediate base between CPane and CMFCToolBar
//=============================================================================
// Retail declares CMFCToolBar : CMFCBaseToolBar : CPane. OpenMFC previously
// derived CMFCToolBar straight from CBasePane, skipping two levels. The
// harvested sizeof(CMFCBaseToolBar) is 1016 -- identical to CPane -- so it
// adds no data of its own, but it must exist for the RTTI base chain and for
// anything that up-casts through it.
class CMFCBaseToolBar : public CPane {
    DECLARE_DYNAMIC(CMFCBaseToolBar)
public:
    CMFCBaseToolBar();
    virtual ~CMFCBaseToolBar();
};  // sizeof 1016, same as CPane

class CMFCToolBar : public CMFCBaseToolBar {
    DECLARE_DYNAMIC(CMFCToolBar)
public:
    CMFCToolBar();
    virtual ~CMFCToolBar();
    void Serialize(CArchive& archive) override;

    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_TOOLBAR);
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwCtrlStyle, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect rcBorders = CRect(0,0,0,0), UINT nID = AFX_IDW_TOOLBAR);

    virtual BOOL LoadToolBar(UINT uiResID, UINT uiColdResID = 0, UINT uiMenuResID = 0, BOOL bLocked = FALSE, UINT uiDisabledResID = 0, UINT uiMenuDisabledResID = 0, UINT uiHotResID = 0);
    BOOL LoadBitmap(UINT nIDResource);
    void DoPaint(CDC* dc);
    virtual BOOL SetButtons(const UINT* lpIDArray, int nIDCount, BOOL bImages = TRUE);
    BOOL ReplaceButton(UINT nID, const CMFCToolBarButton& button, BOOL bNotify = FALSE);
    int GetCount() const;
    CMFCToolBarButton* GetButton(int nIndex) const;
    static void SetSizes(SIZE sizeButton, SIZE sizeImage);
    CSize GetButtonSize() const;
    virtual void EnableDocking(DWORD dwDockStyle);
    virtual void AdjustLayout();
    CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz) override;
    void EnableCustomizeButton(BOOL enable, int command, const CString& text, BOOL quickCustomize = TRUE);
    void EnableCustomizeButton(BOOL enable, int command, UINT textResource, BOOL quickCustomize = TRUE);
    void AdjustSize();
    CString GetButtonText(int nIndex) const;
    void GetButtonText(int nIndex, CString& rString) const;

public:
    // Retail member layout, harvested with
    //   cl.exe /d1reportSingleClassLayoutCMFCToolBar
    // The CMFCBaseToolBar subobject occupies 0..1015; own members start at
    // 1016 and run to 4944. Replaces a 128-byte padding blob that left the
    // class at 488 bytes -- a 4456-byte shortfall.
    CMFCToolBarImages m_ImagesLocked;              // 0x03F8 1016
    CMFCToolBarImages m_ColdImagesLocked;          // 0x0590 1424
    CMFCToolBarImages m_DisabledImagesLocked;      // 0x0728 1832
    CMFCToolBarImages m_LargeImagesLocked;         // 0x08C0 2240
    CMFCToolBarImages m_LargeColdImagesLocked;     // 0x0A58 2648
    CMFCToolBarImages m_LargeDisabledImagesLocked; // 0x0BF0 3056
    CMFCToolBarImages m_MenuImagesLocked;          // 0x0D88 3464
    CMFCToolBarImages m_DisabledMenuImagesLocked;  // 0x0F20 3872

    BOOL m_bLocked;                        // 0x10B8 4280
    BOOL m_bLargeIconsAreEnbaled;          // 0x10BC 4284 (retail's spelling)
    BOOL m_bMasked;                        // 0x10C0 4288
    BOOL m_bPermament;                     // 0x10C4 4292 (retail's spelling)
    BOOL m_bTextLabels;                    // 0x10C8 4296
    BOOL m_bDrawTextLabels;                // 0x10CC 4300
    BOOL m_bResourceWasChanged;            // 0x10D0 4304
    BOOL m_bLeaveFocus;                    // 0x10D4 4308
    BOOL m_bFloating;                      // 0x10D8 4312
    BOOL m_bNoDropTarget;                  // 0x10DC 4316
    BOOL m_bIsDragCopy;                    // 0x10E0 4320
    BOOL m_bStretchButton;                 // 0x10E4 4324
    BOOL m_bTracked;                       // 0x10E8 4328
    BOOL m_bMenuMode;                      // 0x10EC 4332
    BOOL m_bDisableControlsIfNoHandler;    // 0x10F0 4336
    BOOL m_bRouteCommandsViaFrame;         // 0x10F4 4340
    BOOL m_bDisableCustomize;              // 0x10F8 4344
    BOOL m_bShowHotBorder;                 // 0x10FC 4348
    BOOL m_bGrayDisabledButtons;           // 0x1100 4352
    BOOL m_bIgnoreSetText;                 // 0x1104 4356
    BOOL m_bQuickCustomize;                // 0x1108 4360
    BOOL m_bHasBrother;                    // 0x110C 4364
    BOOL m_bElderBrother;                  // 0x1110 4368
    BOOL m_bAllowReflections;              // 0x1114 4372
    BOOL m_bRoundShape;                    // 0x1118 4376
    BOOL m_bInUpdateShadow;                // 0x111C 4380

    CMFCControlBarImpl m_Impl;             // 0x1120 4384 (16 bytes)

    int  m_nMaxBtnHeight;                  // 0x1130 4400
    int  m_iButtonCapture;                 // 0x1134 4404
    int  m_iHighlighted;                   // 0x1138 4408
    int  m_iSelected;                      // 0x113C 4412
    int  m_iHot;                           // 0x1140 4416
    int  m_nTooltipsCount;                 // 0x1144 4420
    int  m_iDragIndex;                     // 0x1148 4424
    int  m_iImagesOffset;                  // 0x114C 4428
    int  m_nMaxLen;                        // 0x1150 4432
    int  m_iAccHotItem;                    // 0x1154 4436

    CSize m_sizeButtonLocked;              // 0x1158 4440
    CSize m_sizeImageLocked;               // 0x1160 4448
    CSize m_sizeCurButtonLocked;           // 0x1168 4456
    CSize m_sizeCurImageLocked;            // 0x1170 4464
    BOOL  m_bDontScaleLocked;              // 0x1178 4472
    CSize m_sizeLast;                      // 0x117C 4476 (+4 pad)

    CObList m_Buttons;                     // 0x1188 4488
    CObList m_OrigButtons;                 // 0x11C0 4544
    CObList m_OrigResetButtons;            // 0x11F8 4600

    CMFCToolBarDropTarget m_DropTarget;    // 0x1230 4656 (112 bytes)

    CRect  m_rectDrag;                     // 0x12A0 4768
    CRect  m_rectTrack;                    // 0x12B0 4784
    CPen   m_penDrag;                      // 0x12C0 4800
    CPoint m_ptStartDrag;                  // 0x12D0 4816
    CPoint m_ptLastMouse;                  // 0x12D8 4824

    CWnd*              m_pWndLastCapture;  // 0x12E0 4832
    CMFCToolTipCtrl*   m_pToolTip;         // 0x12E8 4840
    CMFCToolBarButton* m_pDragButton;      // 0x12F0 4848
    CMFCToolBar*       m_pBrotherToolBar;  // 0x12F8 4856
    CMFCToolBarButton* m_pCustomizeBtn;    // 0x1300 4864

    UINT m_uiOriginalResID;                // 0x1308 4872
    HWND m_hwndLastFocus;                  // 0x1310 4880

    // CMap<UINT, UINT&, CMFCToolBarButton*, CMFCToolBarButton*&>; internals not
    // modelled, harvested size 56 pins the end of the object at 4944.
    char m_AccelKeys[56];                  // 0x1318 4888
};                                         // 0x1350 4944

//=============================================================================
// CMFCMenuBar - Feature Pack menu bar
//=============================================================================
class CMFCMenuBar : public CMFCToolBar {
    DECLARE_DYNAMIC(CMFCMenuBar)
public:
    CMFCMenuBar();
    virtual ~CMFCMenuBar();

    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_TOOLBAR) override;
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwCtrlStyle, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect rcBorders = CRect(0,0,0,0), UINT nID = AFX_IDW_TOOLBAR) override;
    virtual void CreateFromMenu(HMENU hMenu, BOOL bDefaultMenu = FALSE, BOOL bForceUpdate = FALSE);
    CMFCToolBarButton* GetMenuItem(int nIndex) const;
    virtual CSize CalcLayout(DWORD dwMode, int nLength = -1);
    virtual void AdjustLocations();
    static CFont& GetMenuFont(BOOL bHorz = TRUE);

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bAutoDocMenus; // +0x1350
    BOOL m_bClearHashOnClose; // +0x1354
    CWnd * m_pParentWnd; // +0x1358
    HMENU m_hMenu; // +0x1360
    HMENU m_hDefaultMenu; // +0x1368
    HMENU m_hSysMenu; // +0x1370
    HICON m_hSysIcon; // +0x1378
    UINT m_uiDefMenuResId; // +0x1380
    UINT m_nHelpComboID; // +0x1384
    int m_nSystemButtonsNum; // +0x1388
    int m_nSystemButtonsNumSaved; // +0x138c
    int m_nHelpComboWidth; // +0x1390
    BOOL m_bMaximizeMode; // +0x1394
    BOOL m_bHaveButtons; // +0x1398
    BOOL m_bForceDownArrows; // +0x139c
    CSize m_szSystemButton; // +0x13a0
    CString m_strHelpComboPrompt; // +0x13a8
    CMFCToolBarsMenuPropertyPage * m_pMenuPage; // +0x13b0
    CRuntimeClass * m_pMenuButtonRTC; // +0x13b8
};

//=============================================================================

class CMFCControlRendererInfo {
public:
    CMFCControlRendererInfo();
    CMFCControlRendererInfo(const CMFCControlRendererInfo& src);
    CMFCControlRendererInfo(UINT nID, const CRect& rectImage, const CRect& rectCorners,
                            const CRect& rectSides, const CRect& rectInter);
    CMFCControlRendererInfo(UINT nID, DWORD clrTransparent, const CRect& rectImage,
                            const CRect& rectCorners, const CRect& rectSides,
                            const CRect& rectInter, BOOL bPreMultiplyCheck = FALSE);
    CMFCControlRendererInfo(const wchar_t* lpszID, const CRect& rectImage,
                            const CRect& rectCorners, const CRect& rectSides,
                            const CRect& rectInter);
    CMFCControlRendererInfo(const wchar_t* lpszID, DWORD clrTransparent,
                            const CRect& rectImage, const CRect& rectCorners,
                            const CRect& rectSides, const CRect& rectInter,
                            BOOL bPreMultiplyCheck = FALSE);
    ~CMFCControlRendererInfo();
    CMFCControlRendererInfo& operator=(const CMFCControlRendererInfo& src);
    void CommonInit();
    const wchar_t* GetResourceID() const;
    void SetResourceID(const wchar_t* lpszID);

protected:
    char _controlrendererinfo_padding[96];
};

class CMFCControlRenderer : public CObject {
    DECLARE_DYNAMIC(CMFCControlRenderer)
public:
    CMFCControlRenderer();
    virtual ~CMFCControlRenderer();
    virtual BOOL Create(const CMFCControlRendererInfo& info, BOOL bFlip = FALSE);
    virtual void CleanUp();
    virtual void Draw(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void DrawFrame(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void FillInterior(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void FillInterior(CDC* pDC, CRect rect, int alignHorz, int alignVert,
                              UINT index = 0, BYTE alphaSrc = 255);
    virtual void Mirror();
    virtual void OnSysColorChange();
    BOOL SmoothResize(double dblImageScale);

protected:
    char _controlrenderer_padding[96];
};

//=============================================================================
// CMFCRibbonBaseElement - Ribbon element base
//=============================================================================
class CMFCRibbonBaseElement : public CObject {
    DECLARE_DYNAMIC(CMFCRibbonBaseElement)
public:
    enum RibbonImageType { RibbonImageLarge = 0, RibbonImageSmall = 1 };

    CMFCRibbonBaseElement();
    virtual ~CMFCRibbonBaseElement();

    virtual void SetParentCategory(CMFCRibbonCategory* category);
    virtual void SetParentRibbonBar(CMFCRibbonBar* bar);
    virtual void SetOriginal(CMFCRibbonBaseElement* original);
    virtual CSize GetImageSize(RibbonImageType type) const;
    virtual void DrawImage(CDC* dc, RibbonImageType type, CRect bounds);
    CMFCRibbonCategory* GetParentCategory() const;
    CMFCRibbonBar* GetTopLevelRibbonBar() const;
    CMFCRibbonBaseElement* GetOriginal() const;

    UINT GetID() const;
    void SetID(UINT nID);
    CString GetText() const;
    void SetText(const wchar_t* lpszText);

protected:
    UINT m_nID;
    CString m_strText;
    CMFCRibbonCategory* m_ribbonCategory = nullptr;
    CMFCRibbonBar* m_ribbonBar = nullptr;
    char _ribbonbaseelement_padding[16]{};
};

//=============================================================================
// CMFCRibbonButton - Ribbon button
//=============================================================================
class CMFCRibbonButton : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonButton)
public:
    CMFCRibbonButton();
    CMFCRibbonButton(UINT nID, const wchar_t* lpszText, int nSmallImageIndex = -1, int nLargeImageIndex = -1, BOOL bAlwaysShowDescription = FALSE);
    CMFCRibbonButton(UINT nID, const wchar_t* lpszText, HICON hIcon, BOOL bAlwaysShowDescription = FALSE, HICON hIconSmall = nullptr, BOOL bAutoDestroyIcon = FALSE, BOOL bAlphaBlendIcon = FALSE);
    virtual ~CMFCRibbonButton();

    int GetImageIndex(BOOL large) const { return large ? m_largeImageIndex : m_smallImageIndex; }
    void SetImageIndex(int index, BOOL large);
    HICON GetIcon(BOOL large = TRUE) const { return large ? m_largeIcon : m_smallIcon; }
    BOOL IsLargeImage() const;
    void SetAlwaysLargeImage(BOOL large = TRUE) { m_alwaysLargeImage = large; }
    virtual BOOL IsDrawTooltipImage() const { return TRUE; }
    CSize GetImageSize(RibbonImageType type) const override;
    void DrawImage(CDC* dc, RibbonImageType type, CRect bounds) override;

protected:
    int m_smallImageIndex = -1;
    int m_largeImageIndex = -1;
    HICON m_largeIcon = nullptr;
    HICON m_smallIcon = nullptr;
    BOOL m_ownsRibbonIcons = FALSE;
    BOOL m_alwaysLargeImage = FALSE;
    char _ribbonbutton_padding[32]{};
};

//=============================================================================
// CMFCRibbonPanel - Ribbon panel
//=============================================================================
class CMFCRibbonPanel : public CObject {
    DECLARE_DYNAMIC(CMFCRibbonPanel)
public:
    CMFCRibbonPanel(const wchar_t* lpszName = nullptr, HICON hIcon = nullptr);
    virtual ~CMFCRibbonPanel();

    void Add(CMFCRibbonBaseElement* pElem);
    void AddSeparator();
    int GetCount() const;
    CMFCRibbonBaseElement* GetElement(int nIndex) const;
    CString GetName() const;

protected:
    CString m_strName;
    HICON m_hIcon;
    char _ribbonpanel_padding[64];
};

//=============================================================================
// CMFCRibbonCategory - Ribbon category (tab)
//=============================================================================
class CMFCRibbonCategory : public CObject {
    DECLARE_DYNAMIC(CMFCRibbonCategory)
public:
    CMFCRibbonCategory(const wchar_t* lpszName = nullptr, UINT uiSmallImageResID = 0, UINT uiLargeImageResID = 0);
    virtual ~CMFCRibbonCategory();

    void CommonInit(CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large, CSize smallSize, CSize largeSize);
    void SetImageResources(UINT smallResource, UINT large, CSize smallSize, CSize largeSize);
    CSize GetImageSize(BOOL large) const;
    int GetImageCount(BOOL large) const;
    virtual BOOL OnDrawImage(CDC* dc, CRect rect, CMFCRibbonBaseElement* element, BOOL large, int index, BOOL center);
    void SetParentRibbonBar(CMFCRibbonBar* bar) { m_parentRibbonBar = bar; }
    CMFCRibbonBar* GetParentRibbonBar() const;

    CMFCRibbonPanel* AddPanel(const wchar_t* lpszLabel, HICON hIcon, CRuntimeClass* pRTI = nullptr);
    void AddPanel(CMFCRibbonPanel* pPanel);
    int GetPanelCount() const;
    CMFCRibbonPanel* GetPanel(int nIndex) const;
    CString GetName() const;

protected:
    CString m_strName;
    HIMAGELIST m_smallRibbonImages = nullptr;
    HIMAGELIST m_largeRibbonImages = nullptr;
    CSize m_smallRibbonImageSize{16, 16};
    CSize m_largeRibbonImageSize{32, 32};
    CMFCRibbonBar* m_parentRibbonBar = nullptr;
    char _ribboncategory_padding[24]{};
};

//=============================================================================
// CMFCRibbonBar - Ribbon bar control
//=============================================================================
class CMFCRibbonBar : public CPane {
    DECLARE_DYNAMIC(CMFCRibbonBar)
public:
    CMFCRibbonBar(BOOL bReplaceFrameCaption = TRUE);
    virtual ~CMFCRibbonBar();

    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_RIBBON_BAR);
    CMFCRibbonCategory* AddCategory(const wchar_t* lpszName, unsigned int uiSmallImage, unsigned int uiLargeImage, CSize sizeSmall, CSize sizeLarge, int nInsertAt = -1, CRuntimeClass* pRTI = nullptr);
    BOOL AddCategory(CMFCRibbonCategory* pCategory);
    int GetCategoryCount() const;
    CMFCRibbonCategory* GetCategory(int nIndex) const;
    BOOL SetActiveCategory(CMFCRibbonCategory* pCategory, BOOL bForceRestore = FALSE);
    void AddToTabs(CMFCRibbonBaseElement* pElement);
    void SetQuickAccessToolbar(CMFCRibbonButtonsGroup* pQAT);
    void SetQuickAccessToolbarOnTop(BOOL bOnTop = TRUE);
    void ToggleMimimizeState();
    BOOL IsMinimized() const;

    // Retail member block, transcribed from cl.exe /d1reportSingleClassLayout
    // (sizeof 8400, base CPane ends at 1016). Offsets are pinned by
    // static_asserts in phase4/src/mfccore.cpp.
    //
    // The four large embedded ribbon objects below are represented as opaque,
    // exactly-sized blocks rather than as their real classes. OpenMFC does not
    // model CMFCRibbonButtonsGroup / CMFCRibbonCaptionButtonsGroup /
    // CMFCRibbonQuickAccessToolBar / CMFCRibbonTabsGroup at their true sizes
    // (the declarations further down this header are placeholders), so naming
    // them here would claim a layout this library does not actually provide.
    // Sizing and reserving them keeps every following offset exact, which is
    // what the implemented methods depend on; nothing constructs into them and
    // no method here reads through them.
    //
    // Public like the other pane/toolbar member blocks in this header, so the
    // offset static_asserts and the differential tests can reach them.
public:
    // alignas(8) is load-bearing, not cosmetic. MSVC ends CPane at 1016, but
    // the Itanium ABI mingw/clang use folds derived members into the base's
    // tail padding, which would start this block at 1012 and shift every
    // offset below by 4. Forcing 8-byte alignment on the first member puts it
    // back at 1016 so the DLL this toolchain builds matches the MSVC layout
    // clients expect. Do not remove without re-checking every offset here.
    alignas(8) int m_nTabsHeight;           // 1016
    int    m_nCategoryHeight;               // 1020
    int    m_nCategoryMinWidth;             // 1024
    int    m_nHighlightedTab;               // 1028
    int    m_nCaptionHeight;                // 1032
    int    m_nTabTruncateRatio;             // 1036
    int    m_nSystemButtonsNum;             // 1040
    int    m_nKeyboardNavLevel;             // 1044
    int    m_nCurrKeyChar;                  // 1048
    int    m_nTooltipWidthRegular;          // 1052
    int    m_nTooltipWidthLargeImage;       // 1056

    BOOL   m_bRecalcCategoryHeight;         // 1060
    BOOL   m_bRecalcCategoryWidth;          // 1064
    BOOL   m_bTracked;                      // 1068
    BOOL   m_bIsPrintPreview;               // 1072
    BOOL   m_bQuickAccessToolbarOnTop;      // 1076
    BOOL   m_bForceRedraw;                  // 1080
    BOOL   m_bMaximizeMode;                 // 1084
    BOOL   m_bAutoCommandTimer;             // 1088
    BOOL   m_bPrintPreviewMode;             // 1092
    BOOL   m_bIsTransparentCaption;         // 1096
    BOOL   m_bIsMaximized;                  // 1100
    BOOL   m_bToolTip;                      // 1104
    BOOL   m_bToolTipDescr;                 // 1108
    BOOL   m_bKeyTips;                      // 1112
    BOOL   m_bIsCustomizeMenu;              // 1116
    BOOL   m_bDontSetKeyTips;               // 1120
    BOOL   m_bAutoDestroyMainButton;        // 1124
    BOOL   m_bReplaceFrameCaption;          // 1128 (+4 tail pad)

    HFONT  m_hFont;                         // 1136
    DWORD  m_dwHideFlags;                   // 1144 (+4 pad)

    CMFCRibbonButton*      m_pMainButton;   // 1152
    CMFCRibbonBaseElement* m_pHighlighted;  // 1160
    CMFCRibbonBaseElement* m_pPressed;      // 1168

    alignas(8) char m_TabElements[1648];    // 1176  CMFCRibbonButtonsGroup

    CMFCRibbonCategory* m_pActiveCategory;      // 2824
    CMFCRibbonCategory* m_pActiveCategorySaved; // 2832
    CMFCRibbonCategory* m_pMainCategory;        // 2840
    CMFCRibbonCategory* m_pPrintPreviewCategory;// 2848

    alignas(8) char m_arContextCaptions[40];       // 2856  CArray<CMFCRibbonContextCaption*>
    alignas(8) char m_arCategories[40];            // 2896  CArray<CMFCRibbonCategory*>
    alignas(8) char m_arKeyElements[40];           // 2936  CArray<CMFCRibbonKeyTip*>
    alignas(8) char m_arVisibleCategoriesSaved[40];// 2976  CArray<int,int>

    CRect  m_rectCaption;                   // 3016
    CRect  m_rectCaptionText;               // 3032
    CRect  m_rectSysButtons;                // 3048
    CSize  m_sizeMainButton;                // 3064

    void*  m_pToolTip;                      // 3072
    void*  m_pKeyboardNavLevelParent;       // 3080
    void*  m_pKeyboardNavLevelCurrent;      // 3088

    alignas(8) char m_CaptionButtons[1896]; // 3096  CMFCRibbonCaptionButtonsGroup
    alignas(8) char m_QAToolbar[1744];      // 4992  CMFCRibbonQuickAccessToolBar

    BOOL   m_bSingleLevelAccessibilityMode; // 6736 (+4 pad)

    alignas(8) char m_Tabs[1648];           // 6744  CMFCRibbonTabsGroup

    BOOL   m_bWindows7Look;                 // 8392 (+4 tail pad)
};                                          // 8400

//=============================================================================
// CMFCButton - Feature Pack button (CMiniFrameWnd defined above)
//=============================================================================
class CMFCButton : public CButton {
    DECLARE_DYNAMIC(CMFCButton)
public:
    CMFCButton();
    virtual ~CMFCButton();

    void SetImage(HICON hIcon, BOOL bAutoDestroy = TRUE, HICON hIconHot = nullptr, BOOL bAlphaBlend = FALSE);
    void SetFaceColor(COLORREF crFace, BOOL bRedraw = TRUE);
    void SetTextColor(COLORREF crText);
    void SetTextHotColor(COLORREF crTextHot);
    BOOL IsOwnerDraw() const;
    void EnableFullTextTooltip(BOOL bEnable = TRUE);
    void SetTooltip(const wchar_t* lpszToolTipText);

protected:
    char _mfcbutton_padding[64];
};

//=============================================================================
// CMFCPopupMenu - Feature Pack popup menu
//=============================================================================
class CMFCPopupMenuBar : public CMFCToolBar {
    DECLARE_DYNAMIC(CMFCPopupMenuBar)
public:
    CMFCPopupMenuBar();
    virtual ~CMFCPopupMenuBar();

    virtual BOOL ImportFromMenu(HMENU hMenu, BOOL bShowAllCommands = FALSE);
    virtual HMENU ExportToMenu() const;
    BOOL BuildOrigItems(UINT uiMenuResID);
    CMFCToolBarMenuButton* GetMenuItem(int nIndex) const;
    int GetGutterWidth() const;
    virtual CSize CalcSize(BOOL bVertDock);
    virtual void AdjustLayout();
    virtual void AdjustLocations();
    virtual void CloseDelayedSubMenu();

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bDisableSideBarInXPMode; // +0x1350
    CMFCToolBar * m_pRelatedToolbar; // +0x1358
    UINT m_uiDefaultMenuCmdId; // +0x1360
    int m_iOffset; // +0x1364
    int m_xSeparatorOffsetLeft; // +0x1368
    int m_xSeparatorOffsetRight; // +0x136c
    int m_iMaxWidth; // +0x1370
    int m_iMinWidth; // +0x1374
    BOOL m_bFirstClick; // +0x1378
    BOOL m_bFirstMove; // +0x137c
    BOOL m_bAreAllCommandsShown; // +0x1380
    BOOL m_bInCommand; // +0x1384
    BOOL m_bTrackMode; // +0x1388
    BOOL m_bIsClickOutsideItem; // +0x138c
    BOOL m_bPaletteMode; // +0x1390
    BOOL m_bPaletteRows; // +0x1394
    BOOL m_bDropDownListMode; // +0x1398
    BOOL m_nDropDownPageSize; // +0x139c
    BOOL m_bInScrollMode; // +0x13a0
    BOOL m_bResizeTracking; // +0x13a4
    CPoint m_ptCursor; // +0x13a8
    CUIntArray m_arColumns; // +0x13b0
    CMFCToolBarMenuButton * m_pDelayedPopupMenuButton; // +0x13d8
    CMFCToolBarMenuButton * m_pDelayedClosePopupMenuButton; // +0x13e0
    alignas(8) unsigned char m_HiddenItemsAccel[0x38]; // +0x13e8: class CMap<unsigned int, unsigned int, unsigned int, unsigned int>
};

class CMFCPopupMenu : public CMiniFrameWnd {
    DECLARE_DYNAMIC(CMFCPopupMenu)
public:
    CMFCPopupMenu();
    CMFCPopupMenu(CMFCToolBarsMenuPropertyPage* page, const wchar_t* name);
    virtual ~CMFCPopupMenu();

    static CMFCPopupMenu* GetActiveMenu();
    static CMFCPopupMenu* GetSafeActivePopupMenu();
    static void SetForceMenuFocus(BOOL bForceFocus = TRUE);
    static BOOL ActivatePopupMenu(CFrameWnd* pTopFrame, CMFCPopupMenu* pPopupMenu);
    BOOL Create(CWnd* pParentWnd, int x, int y, HMENU hMenu, BOOL bLocked = FALSE, BOOL bIsMainMenu = FALSE);
    BOOL CreateForButton(CWnd* parent, const CRect& anchor, HMENU menu, CMFCToolBarMenuButton* button, BOOL horizontal);
    void CloseMenu(BOOL bSetFocusToBar = FALSE);
    void SaveState();
    int GetMenuItemCount() const;
    CMFCToolBarMenuButton* GetMenuItem(int nIndex) const;
    CMFCToolBarMenuButton* GetSelItem();
    CMFCToolBarMenuButton* FindSubItemByCommand(UINT uiCmd) const;
    BOOL InsertItem(const CMFCToolBarMenuButton& button, int iInsertAt = -1);
    BOOL InsertSeparator(int iInsertAt = -1);
    void EnableResize(CSize sizeMinResize);
    void EnableVertResize(int nMinResize = 1);
    void SetMaxWidth(int iMaxWidth);
    BOOL HideRarelyUsedCommands() const;

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bAutoDestroyParent; // +0x1f0
    CWnd * m_pMessageWnd; // +0x1f8
    CPoint m_ptLocation; // +0x200
    CPoint m_ptLocationInitial; // +0x208
    CSize m_FinalSize; // +0x210
    CString m_strCaption; // +0x218
    CMFCToolBarsMenuPropertyPage *const m_pMenuCustomizationPage; // +0x220
    CMFCToolBarMenuButton * m_pParentBtn; // +0x228
    CMFCPopupMenuBar m_wndMenuBar; // +0x230
    int m_DropDirection; // +0x1650
    HMENU m_hMenu; // +0x1658
    BOOL m_bAutoDestroy; // +0x1660
    BOOL m_bTrackMode; // +0x1664
    BOOL m_bHasBeenResized; // +0x1668
    BOOL m_bRightAlign; // +0x166c
    BOOL m_bShown; // +0x1670
    BOOL m_bTobeDstroyed; // +0x1674
    int m_nMenuBarHeight; // +0x1678
    int m_iMaxWidth; // +0x167c
    int m_iLogoWidth; // +0x1680
    int m_nLastCommandID; // +0x1684
    int m_nLogoLocation; // +0x1688
    CSize m_AnimSize; // +0x168c
    BOOL m_bIsAnimRight; // +0x1694
    BOOL m_bIsAnimDown; // +0x1698
    BOOL m_bAnimationIsDone; // +0x169c
    BOOL m_bDisableAnimation; // +0x16a0
    BOOL m_bScrollable; // +0x16a4
    BOOL m_bShowScrollBar; // +0x16a8
    CRect m_rectScrollUp; // +0x16ac
    CRect m_rectScrollDn; // +0x16bc
    int m_iScrollMode; // +0x16cc
    int m_iScrollBtnHeight; // +0x16d0
    int m_nMaxHeight; // +0x16d4
    int m_iFadePercent; // +0x16d8
    alignas(8) unsigned char m_wndScrollBarVert[0xe8]; // +0x16e0: class CScrollBar
    CBitmap m_bmpScreenSrc; // +0x17c8
    CBitmap m_bmpScreenDst; // +0x17d8
    CBitmap m_bmpScreenTmp; // +0x17e8
    COLORREF * m_cFadeSrcBits; // +0x17f8
    COLORREF * m_cFadeDstBits; // +0x1800
    COLORREF * m_cFadeTmpBits; // +0x1808
    int m_iShadowSize; // +0x1810
    CBitmap m_bmpShadowRight; // +0x1818
    CBitmap m_bmpShadowBottom; // +0x1828
    CMFCShadowWnd * m_pWndShadow; // +0x1838
    BOOL m_bTearOffTracking; // +0x1840
    BOOL m_bIsTearOffCaptionActive; // +0x1844
    CRect m_rectTearOffCaption; // +0x1848
    alignas(8) unsigned char m_wndToolTip[0x120]; // +0x1858: class CToolTipCtrl
    BOOL m_bResizeTracking; // +0x1978
    BOOL m_bWasResized; // +0x197c
    BOOL m_bIsResizeBarOnTop; // +0x1980
    BOOL m_bIsResizable; // +0x1984
    CSize m_sizeMinResize; // +0x1988
    CSize m_sizeCurrent; // +0x1990
    CRect m_rectResize; // +0x1998
    BOOL m_bQuickCusomize; // +0x19a8
    BOOL m_bEscClose; // +0x19ac
    int m_QuickType; // +0x19b0
    CMFCRibbonBaseElement * m_pParentRibbonElement; // +0x19b8
    HWND m_hwndConnectedFloaty; // +0x19c0
};

//=============================================================================
// CMFCPopupMenuBar - Toolbar hosted inside popup menus
//=============================================================================


//=============================================================================
// CMFCBaseTabCtrl - Base tab control
//=============================================================================
namespace openmfc { namespace detail { class TabLabelEditor; } }

struct CMFCTabToolTipInfo {
    CString m_strText;
    CMFCBaseTabCtrl* m_pTabWnd;
    int m_nTabIndex;
};

class CMFCBaseTabCtrl : public CWnd {
    DECLARE_DYNAMIC(CMFCBaseTabCtrl)
public:
    enum Location { LOCATION_BOTTOM, LOCATION_TOP };
    CMFCBaseTabCtrl();
    virtual ~CMFCBaseTabCtrl();

    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    int GetTabsCount() const;
    void AddTab(CWnd* pWnd, const wchar_t* lpszLabel, UINT uiId = (UINT)-1, BOOL bDetachable = TRUE);
    BOOL InsertTab(CWnd* window, const wchar_t* label, int index, UINT image, BOOL detachable);
    int RemoveTab(int nIndex, int nOption = 0);
    void SetActiveTab(int nIndex);
    BOOL ShowTab(int index, BOOL show, BOOL keepActive, BOOL activate);
    int GetActiveTab() const;
    CWnd* GetTabWnd(int nIndex) const;
    BOOL IsTabDetachable(int nIndex) const;
    void MoveTab(int from, int to);
    void SwapTabs(int first, int second);
    BOOL SetTabsOrder(const CArray<int, int>& order);
    void SetMDITab(BOOL mdi);
    BOOL IsMDITab() const { return m_bIsMDITab; }
    void ReorderTabRecords(int from, int to);
    void SetLocation(int location);
    void HideSingleTab(BOOL hide);
    void RefreshTabs();
    BOOL EnableCustomToolTips(BOOL enable = TRUE);
    BOOL UsesCustomToolTips() const { return m_customToolTips; }
    BOOL OnNeedTipText(UINT id, NMHDR* header, LRESULT* result);
    BOOL IsTabCloseButtonHighlighted() const { return m_closeButtonHighlighted; }
    BOOL IsTabCloseButtonPressed() const { return m_closeButtonPressed; }
    CRect GetTabCloseButton() const { return m_closeButtonRect; }
    BOOL SetImageList(UINT resource, int width = 15, COLORREF transparent = RGB(255, 0, 255));
    BOOL SetImageList(HIMAGELIST images);
    void ClearImageList();
    void ResetImageList();
    const CImageList* GetImageList() const;
    HIMAGELIST GetImageListHandle() const;
    CSize GetImageSize() const { return m_sizeImage; }
    BOOL SetTabIcon(int index, UINT image);
    BOOL SetTabHicon(int index, HICON icon);
    HICON GetTabHicon(int index) const;
    BOOL HasImage(int index) const;
    BOOL SetTabIconOnly(int index, BOOL iconOnly = TRUE, BOOL tooltipAlways = FALSE);
    BOOL IsTabIconOnly(int index) const;
    void SetActiveTabColor(COLORREF color);
    void SetActiveTabTextColor(COLORREF color);
    COLORREF GetActiveTabColor() const;
    COLORREF GetActiveTabTextColor() const;
    virtual BOOL SetTabLabel(int index, const CString& label);
    virtual BOOL StartRenameTab(int index);
    virtual BOOL RenameTab();
    virtual BOOL OnRenameTab(int index, CString& name);
    virtual void EnableInPlaceEdit(BOOL enable);
    BOOL PreTranslateMessage(MSG* message) override;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;
    void OnCancelMode();
    void OnLButtonDblClk(UINT flags, CPoint point);

protected:
    void PositionTabEditor();
    void DestroyTabTooltips();

private:
    friend class openmfc::detail::TabLabelEditor;
    int FindEditedTab() const;
    void CloseTabEditor(bool restoreFocus);
    bool HandleTabEditKey(UINT message, WPARAM key);

protected:
    char _baseTabCtrlPrefix[0x10]{};
    int m_location = 0;
    char _baseTabCtrlArrays[0x54]{};
    int m_iTabsNum = 0;
    int m_iActiveTab = -1;
    char _baseTabCtrlImagePrefix[8]{};
    CImageList m_Images;
    HIMAGELIST m_hImageList = nullptr;
    CSize m_sizeImage{0, 0};
    char _baseTabCtrlOptions[0x38]{};
    CToolTipCtrl* m_labelTooltip = nullptr;
    CToolTipCtrl* m_closeTooltip = nullptr;
    BOOL m_customToolTips = FALSE;
    char _baseTabCtrlOptionsTail[0x28]{};
    BOOL m_bHideSingleTab = FALSE;
    char _baseTabCtrlFlags[8]{};
    BOOL m_bIsMDITab = FALSE;
    COLORREF m_activeTabColor = COLORREF(-1);
    COLORREF m_activeTabTextColor = COLORREF(-1);
    char _baseTabCtrlEditPrefix[0x14]{};
    int m_iEditedTab = -1;
    CEdit* m_pInPlaceEdit = nullptr;
    BOOL m_bIsInPlaceEdit = FALSE;
    char _baseTabCtrlTail[0x110]{};
    BOOL m_closeButtonHighlighted = FALSE;
    BOOL m_closeButtonPressed = FALSE;
    CRect m_closeButtonRect{};
    char _baseTabCtrlCloseTail[0x64]{};
};

//=============================================================================
// Tabbed pane classes
//=============================================================================
class CBaseTabbedPane : public CDockablePane {
    DECLARE_DYNAMIC(CBaseTabbedPane)
public:
    CBaseTabbedPane(int iStyle = 0);
    ~CBaseTabbedPane() override;
    CMFCTabCtrl* GetTabs() const { return m_pTabWnd; }
    BOOL AddTab(CWnd* window, BOOL visible, BOOL activate, BOOL detachable);
    BOOL InsertTab(CWnd* window, int index, BOOL visible, BOOL activate, BOOL detachable);
    BOOL RemovePane(CWnd* window);
    BOOL ShowTab(CWnd* window, BOOL show, BOOL activate);
    void Serialize(CArchive& archive) override;
    void AutoDestroyWithWindow() { m_bAutoDestroy = TRUE; }
    void RecalcLayout() override;
    void OnSize(UINT type, int width, int height);

protected:
    BOOL m_bAutoDestroy = FALSE;
    BOOL m_bSetCaptionTextToTabName = FALSE;
    CMFCTabCtrl* m_pTabWnd = nullptr;
    char _defaultTabOrderStorage[0x28]{};

    void PostNcDestroy() override;
    DECLARE_MESSAGE_MAP()
};

class CTabbedPane : public CBaseTabbedPane {
    OPENMFC_DECLARE_MFC_SERIAL(CTabbedPane)
public:
    CTabbedPane(int iStyle = 0);
    ~CTabbedPane() override;
    int OnCreate(CREATESTRUCTW* create);

protected:
    DECLARE_MESSAGE_MAP()
};

class CUserTool : public CObject {
    OPENMFC_DECLARE_MFC_SERIAL(CUserTool)
public:
    CUserTool();
    virtual ~CUserTool();

    virtual int Invoke();
    virtual void Serialize(CArchive& ar);

    void DrawToolIcon(CDC* pDC, const CRect& rectImage);

    UINT GetCommandId() const { return m_uiCmdId; }
    const CString& GetCommand() const { return m_strCommand; }

    // Layout mirrors retail mfc140u (sizeof 56, matching the harvested
    // descriptor in global_oleresidual_rtti.cpp). Confirmed against
    // ?DrawToolIcon@CUserTool@@, which loads m_hIcon from this+0x30.
    CString m_strLabel;             // 0x08
    CString m_strArguments;         // 0x10
    CString m_strInitialDirectory;  // 0x18

protected:
    UINT    m_uiCmdId;              // 0x20 (+4 tail pad)
    CString m_strCommand;           // 0x28
    HICON   m_hIcon;                // 0x30
};

class CUserToolsManager : public CObject {
    DECLARE_DYNAMIC(CUserToolsManager)
public:
    CUserToolsManager();
    CUserToolsManager(int, int, int, CRuntimeClass*, int, int);
    virtual ~CUserToolsManager();

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    CObList m_lstUserTools; // +0x008
    const UINT m_uiCmdToolsDummy; // +0x040
    const UINT m_uiCmdFirst; // +0x044
    const UINT m_uiCmdLast; // +0x048
    CRuntimeClass * m_pToolRTC; // +0x050
    CString m_strFilter; // +0x058
    CString m_strDefExt; // +0x060
    const UINT m_uiArgumentsMenuID; // +0x068
    const UINT m_uiInitialDirMenuID; // +0x06c
};

//=============================================================================
// CMFCTabCtrl - Feature Pack tab control
//=============================================================================
class CMFCTabCtrl : public CMFCBaseTabCtrl {
    DECLARE_DYNCREATE(CMFCTabCtrl)
public:
    enum Style {
        STYLE_3D = 0, STYLE_FLAT = 1, STYLE_FLAT_SHARED_HORZ_SCROLL = 2,
        STYLE_3D_SCROLLED = 3, STYLE_3D_ONENOTE = 4, STYLE_3D_VS2005 = 5,
        STYLE_3D_ROUNDED = 6, STYLE_3D_ROUNDED_SCROLL = 7
    };
    enum ResizeMode : int { RESIZE_NO = 0, RESIZE_VERT = 1, RESIZE_HORIZ = 2 };
    CMFCTabCtrl();
    virtual ~CMFCTabCtrl();

    void SetTabMaxWidth(int width);
    void SetActiveTabBoldFont(BOOL bold);
    void SetCloseButton(BOOL enable);
    void EnableActiveTabCloseButton(BOOL enable = TRUE);
    BOOL IsActiveTabCloseButton() const { return m_activeTabCloseButton; }
    void SetDrawFrame(BOOL draw = TRUE) { m_drawFrame = draw; }
    BOOL IsDrawFrame() const { return m_drawFrame; }
    void SetFlatFrame(BOOL flat = TRUE, BOOL repaint = TRUE);
    BOOL IsFlatFrame() const { return m_flatFrame; }
    CScrollBar* GetScrollBar();
    BOOL SynchronizeScrollBar(SCROLLINFO* info = nullptr);
    void HideActiveWindowHorzScrollBar();
    void AdjustWndScroll();
    void SetResizeMode(ResizeMode mode);
    ResizeMode GetResizeMode() const { return m_resizeMode; }
    void StopResize(BOOL cancel);
    void DrawResizeDragRect(const CRect& next, const CRect& previous);
    BOOL SetResizeCursor();
    void OnMouseMove(UINT flags, CPoint point);
    void OnCancelMode();
    void OnLButtonUp(UINT flags, CPoint point);
    void OnHScroll(UINT code, UINT position, CScrollBar* source);
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;
    BOOL OnNotify(WPARAM id, LPARAM notification, LRESULT* result) override;
    LRESULT OnUpdateToolTips(WPARAM types, LPARAM);
    void EnableInPlaceEdit(BOOL enable) override;
    void EnableTabDocumentsMenu(BOOL enable = TRUE);
    static HICON GetDocumentIcon(UINT command);
    virtual void OnShowTabDocumentsMenu(CPoint point);
    void EnableTabSwap(BOOL bEnable = TRUE);
    void SetTabBorderSize(int nTabBorderSize);
    void SetTabsHeight(int nTabHeight);
    BOOL CreateTabs(int style, const RECT& rect, CWnd* parent, UINT id, int location, BOOL closeButton);
    void RecalcLayout();
    BOOL ActivateTab(int index);
    void ActivateMDITab(int index = -1);
    BOOL EnsureVisible(int index);
    void MoveTab(int from, int to);
    void SwapTabs(int first, int second);
    void DrawTabs(CDC* dc);
    void OnPaint();
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnSize(UINT type, int width, int height);

protected:
    char _mfctabctrl_scroll_prefix[0x18]{};
    BOOL m_tabCloseButton = FALSE;
    char _mfctabctrl_splitter_prefix[4]{};
    BOOL m_flatFrame = TRUE;
    char _mfctabctrl_frame_prefix[0xc]{};
    BOOL m_drawFrame = TRUE;
    char _mfctabctrl_close_prefix[8]{};
    BOOL m_activeTabCloseButton = FALSE;
    char _mfctabctrl_resize_flags[0xc]{};
    BOOL m_resizing = FALSE;
    char _mfctabctrl_resize_prefix[0x5c]{};
    CRect m_resizeGrip{};
    CRect m_resizeDrag{};
    CRect m_resizeBounds{};
    CScrollBar m_wndScrollWnd;
    char _mfctabctrl_padding[0x37a0]{};
    ResizeMode m_resizeMode = RESIZE_NO;
    char _mfctabctrl_tail[0x3c]{};

private:
    bool StartResize(CPoint point);
    bool PressTabCloseButton(CPoint point);
    void TrackTabCloseButton(CPoint point);
    void CancelTabCloseButton();

protected:
    DECLARE_MESSAGE_MAP()
};

//=============================================================================
// CMFCPropertyGridProperty - Property grid property
//=============================================================================
class CMFCPropertyGridProperty : public CObject {
    DECLARE_DYNAMIC(CMFCPropertyGridProperty)
public:
    CMFCPropertyGridProperty(const CString& strName, const COleVariant& varValue,
                              const wchar_t* lpszDescr = nullptr, DWORD_PTR dwData = 0,
                              const wchar_t* lpszEditMask = nullptr,
                              const wchar_t* lpszEditTemplate = nullptr,
                              const wchar_t* lpszValidChars = nullptr);
    CMFCPropertyGridProperty(const CString& strName, DWORD_PTR dwData, int nRowHeight);
    virtual ~CMFCPropertyGridProperty();

    const CString& GetName() const;
    const COleVariant& GetValue() const;
    void SetValue(const COleVariant& varValue);
    BOOL IsModified() const;
    void SetModified(BOOL bModified = TRUE);
    BOOL IsEnabled() const;
    void SetEnabled(BOOL bEnable = TRUE);
    BOOL IsVisible() const;
    void Show(BOOL bShow = TRUE);
    void Show(BOOL bShow, BOOL bAdjustLayout);
    int AddSubItem(CMFCPropertyGridProperty* pProp);
    BOOL RemoveSubItem(CMFCPropertyGridProperty*& pProp, BOOL bDelete = FALSE);
    BOOL RemoveSubItem(void*& pProp, BOOL bDelete = FALSE);
    int GetSubItemsCount() const;
    CMFCPropertyGridProperty* GetSubItem(int nIndex) const;
    void RemoveAllSubItems();
    void Expand(BOOL bExpand = TRUE);
    BOOL IsExpanded() const;
    void SetData(DWORD_PTR dwData);
    DWORD_PTR GetData() const;
    BOOL AddOption(const wchar_t* lpszOption, BOOL bInsertUnique = TRUE);
    const wchar_t* GetOption(int nIndex) const;
    int GetOptionCount() const;
    void RemoveAllOptions();
    void Enable(BOOL bEnable = TRUE);
    int GetExpandedSubItems(BOOL bIncludeHidden = TRUE) const;
    int GetHierarchyLevel() const;
    BOOL IsParentExpanded() const;
    virtual CString FormatProperty();
    virtual CString GetNameTooltip();
    virtual CString GetValueTooltip();
    virtual void ResetOriginalValue();
    virtual void SetOriginalValue(const COleVariant& varValue);
    void SetName(const wchar_t* lpszName, BOOL bRedraw = TRUE);
    void Redraw();
    virtual BOOL OnUpdateValue();
    virtual BOOL OnEndEdit();
    virtual void OnSelectCombo();
    virtual void OnCloseCombo();

protected:
    friend class CMFCPropertyGridCtrl;
#ifdef OPENMFC_APPCORE_IMPL
    friend void OPENMFC_MS_ABI impl__ExpandDeep_CMFCPropertyGridProperty__IEAAXH_Z(CMFCPropertyGridProperty*, int);
    friend void* OPENMFC_MS_ABI impl__FindSubItemByData_CMFCPropertyGridProperty__IEBAPEAV1__K_Z(const CMFCPropertyGridProperty*, unsigned __int64);
    friend int OPENMFC_MS_ABI impl__IsSubItem_CMFCPropertyGridProperty__IEBAHPEAV1__Z(const CMFCPropertyGridProperty*, void*);
    friend int OPENMFC_MS_ABI impl__IsValueChanged_CMFCPropertyGridProperty__MEBAHXZ(const CMFCPropertyGridProperty*);
    friend int OPENMFC_MS_ABI impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(CMFCPropertyGridProperty*, int);
    friend void OPENMFC_MS_ABI impl__SetModifiedFlag_CMFCPropertyGridProperty__IEAAXXZ(CMFCPropertyGridProperty*);
    friend void OPENMFC_MS_ABI impl__SetOwnerList_CMFCPropertyGridProperty__IEAAXPEAVCMFCPropertyGridCtrl___Z(CMFCPropertyGridProperty*, CMFCPropertyGridCtrl*);
#endif

    void ExpandDeep(BOOL bExpand = TRUE);
    BOOL IsSubItem(CMFCPropertyGridProperty* pProp) const;
    BOOL IsSubItem(void* pProp) const;
    CMFCPropertyGridProperty* FindSubItemByData(DWORD_PTR dwData) const;
    virtual BOOL IsValueChanged() const;
    void SetOwnerList(CMFCPropertyGridCtrl* pWndList);
    void SetModifiedFlag();
    virtual BOOL OnRotateListValue(BOOL bForward = TRUE);

    CString m_strName;
    COleVariant m_varValue;
    CString m_strDescr;
    DWORD_PTR m_dwData;
    BOOL m_bModified;
    BOOL m_bEnabled;
    BOOL m_bVisible;
    BOOL m_bExpanded;
    char _propgridproperty_padding[64];
};

//=============================================================================
// CMFCPropertyGridCtrl - Property grid control
//=============================================================================
class CMFCPropertyGridCtrl : public CWnd {
    DECLARE_DYNAMIC(CMFCPropertyGridCtrl)
public:
    CMFCPropertyGridCtrl();
    virtual ~CMFCPropertyGridCtrl();

    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    int AddProperty(CMFCPropertyGridProperty* pProp, int nPos = -1, int bRedraw = TRUE);
    int GetPropertyCount() const;
    CMFCPropertyGridProperty* GetProperty(int nIndex) const;
    BOOL DeleteProperty(CMFCPropertyGridProperty*& pProp, BOOL bRedraw = TRUE, BOOL bAdjustLayout = TRUE);
    BOOL DeleteProperty(void*& pProp, BOOL bRedraw = TRUE, BOOL bAdjustLayout = TRUE);
    CMFCPropertyGridProperty* FindItemByData(DWORD_PTR dwData, BOOL bSearchSubItems = TRUE) const;
    void RemoveAll();
    void ExpandAll(BOOL bExpand = TRUE);
    void AdjustLayout();
    void SetDescriptionRows(int nRows);
    void SetCurSel(CMFCPropertyGridProperty* pProp, BOOL bRedraw = TRUE);
    void ResetOriginalValues(BOOL bRedraw = TRUE);
    void MarkModifiedProperties(BOOL bModified = TRUE, BOOL bRedraw = TRUE);
    void SetBoolLabels(const wchar_t* lpszTrue, const wchar_t* lpszFalse);
    void SetListDelimiter(wchar_t c);
    void SetAlphabeticMode(BOOL bSet = TRUE);
    void SetGroupNameFullWidth(BOOL bSet = TRUE, BOOL bRedraw = TRUE);

protected:
#ifdef OPENMFC_APPCORE_IMPL
    friend int OPENMFC_MS_ABI impl__CompareProps_CMFCPropertyGridCtrl__MEBAHPEBVCMFCPropertyGridProperty__0_Z(const CMFCPropertyGridCtrl*, const CMFCPropertyGridProperty*, const CMFCPropertyGridProperty*);
    friend int OPENMFC_MS_ABI impl__GetTotalItems_CMFCPropertyGridCtrl__IEBAHH_Z(const CMFCPropertyGridCtrl*, int);
#endif

    int GetTotalItems(BOOL bIncludeHidden = TRUE) const;
    virtual int CompareProps(const CMFCPropertyGridProperty* pProp1, const CMFCPropertyGridProperty* pProp2) const;

    char _propgridctrl_padding[128];
};

//=============================================================================
// CMFCTasksPaneTask - Tasks pane task item
//=============================================================================
class CMFCTasksPaneTask : public CObject {
    DECLARE_DYNAMIC(CMFCTasksPaneTask)
public:
    CMFCTasksPaneTask(UINT nID, const wchar_t* lpszLabel, int nIcon = -1, BOOL bIsSeparator = FALSE);
    virtual ~CMFCTasksPaneTask();

protected:
    char _taskspanetask_padding[32];
};

//=============================================================================
// CMFCTasksPane - Tasks pane control
//=============================================================================
class CMFCTasksPane : public CBasePane {
    DECLARE_DYNAMIC(CMFCTasksPane)
public:
    CMFCTasksPane();
    virtual ~CMFCTasksPane();

    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    int AddTask(int nGroup, const wchar_t* lpszName, int nIcon = -1, unsigned int uiCmdID = 0, unsigned __int64 dwUserData = 0);
    void AddTask(int nGroup, CMFCTasksPaneTask* pTask);
    void RemoveAllTasks();
    void RemoveAllTasks(int nGroup);
    void SetCaption(int nGroup, const wchar_t* lpszCaption);
    void SetCaption(const wchar_t* lpszCaption);
    BOOL SetGroupName(int nGroup, const wchar_t* lpszName);
    int AddGroup(const wchar_t* lpszName, BOOL bBottomHasGripper = FALSE, BOOL bSpecial = FALSE, int nIcon = -1);
    int AddGroup(int nGroup, const wchar_t* lpszName, BOOL bBottomHasGripper = FALSE, BOOL bSpecial = FALSE, HICON hIcon = nullptr);

    // Command UI update handlers
    void OnUpdateBack(CCmdUI* pCmdUI);
    void OnUpdateClose(CCmdUI* pCmdUI);
    void OnUpdateForward(CCmdUI* pCmdUI);

protected:
    char _taskspane_padding[128];
};

//=============================================================================
// CPaneFrameWnd - Floating pane frame window
//=============================================================================
class CPaneFrameWnd : public CWnd {
    OPENMFC_DECLARE_MFC_SERIAL(CPaneFrameWnd)
public:
    CPaneFrameWnd();
    virtual ~CPaneFrameWnd();
    void Serialize(CArchive& archive) override;

    virtual BOOL Create(const wchar_t* lpszClassName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, CCreateContext* pContext = nullptr);
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);
    virtual void AddPane(CBasePane* pBar);
    virtual void RemovePane(CBasePane* pBar, BOOL bDestroy = FALSE);
    virtual void AdjustLayout();
    virtual void CalcBorderSize(CRect& rect) const;
    virtual void CalcMinSize(CSize& size, MINMAXINFO* pMMI);
    virtual void GetCaptionRect(CRect& rect) const;
    virtual CString GetCaptionText();
    virtual CWnd* GetFirstVisiblePane() const;
    virtual CWnd* GetPane() const;
    virtual BOOL IsRollDown() const;
    virtual BOOL IsRollUp() const;
    virtual int GetCaptionHeight() const { return m_nCaptionHeight; }
    virtual void RecalcCaptionHeight();
    virtual void SizeToContent();
    void UpdateToolbarOptionsButton();
    virtual void OnPressButtons(UINT hit);
    BOOL PreTranslateMessage(MSG* message) override;

    BOOL CreatePopup(DWORD extendedStyle, const wchar_t* title, DWORD style, const RECT& rect,
                     CWnd* owner, CCreateContext* context);
    void SetDockingManager(CDockingManager* manager);
    void AutoDestroyWithWindow();
    void BeginPaneDrag();
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnMoving(UINT side, RECT* proposed);
    LRESULT OnEnterSizeMove(WPARAM, LPARAM);
    LRESULT OnExitSizeMove(WPARAM, LPARAM);
    LRESULT OnCaptionButtonDown(WPARAM hit, LPARAM);
    LRESULT OnCaptionHitTest(WPARAM, LPARAM position);
    LRESULT OnCaptionMouseMove(WPARAM hit, LPARAM position);
    LRESULT OnCaptionMouseLeave(WPARAM, LPARAM);
    LRESULT OnCaptionPaint(WPARAM, LPARAM);
    LRESULT OnPaneDragKey(WPARAM key, LPARAM);
    LRESULT OnCaptureChanged(WPARAM, LPARAM);
    LRESULT OnCancelPaneDrag(WPARAM, LPARAM);
    void OnClose();
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    LRESULT OnCaptionNcCalcSize(WPARAM calcValidRects, LPARAM params);
    void OnGetMinMaxInfo(MINMAXINFO* limits);
    void OnSettingChange(UINT flags, const wchar_t* section);
    void OnSize(UINT type, int width, int height);
    void OnTimer(UINT_PTR timer);
    LRESULT OnCheckEmptyState(WPARAM, LPARAM);
    LRESULT OnUpdateToolTips(WPARAM types, LPARAM);
    LRESULT OnCaptionDoubleClick(WPARAM hit, LPARAM);

protected:
    char _paneFrameBeforeCaptionHeight[0x2c]{};
    UINT m_nCaptionHeight = 0;               // 0x114
    char _paneFrameBeforeMinSize[0x48]{};
    CSize m_sizeMinSize;                     // 0x160
    char _paneFrameAfterMinSize[0xf0]{};

    void DestroyPaneFrameWindow();
    BOOL OnNotify(WPARAM id, LPARAM notification, LRESULT* result) override;
    void PostNcDestroy() override;
    DECLARE_MESSAGE_MAP()

};

//=============================================================================
// CDockingManager - Docking layout manager
//=============================================================================
class CFrameImpl {
public:
    explicit CFrameImpl(CFrameWnd* frame = nullptr);
    ~CFrameImpl();
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    void** m_vftable; // +0x000
    UINT m_uiUserToolbarFirst; // +0x008
    UINT m_uiUserToolbarLast; // +0x00c
    UINT m_nIDDefaultResource; // +0x010
    UINT m_nHotSysButton; // +0x014
    UINT m_nHitSysButton; // +0x018
    UINT m_uiControlbarsMenuEntryID; // +0x01c
    BOOL m_bCaptured; // +0x020
    BOOL m_bIsWindowRgn; // +0x024
    BOOL m_bHasBorder; // +0x028
    BOOL m_bIsMDIChildFrame; // +0x02c
    BOOL m_bIsOleInPlaceActive; // +0x030
    BOOL m_bHadCaption; // +0x034
    BOOL m_bLoadDockState; // +0x038
    BOOL m_bViewMenuShowsToolbarsOnly; // +0x03c
    BOOL m_bWindowPosChanging; // +0x040
    HMENU m_hDefaultMenu; // +0x048
    CRect m_rectRedraw; // +0x050
    CObList m_listUserDefinedToolbars; // +0x060
    CObList m_listTearOffToolbars; // +0x098
    CObList m_lstCaptionSysButtons; // +0x0d0
    CString m_strControlBarRegEntry; // +0x108
    CMFCMenuBar * m_pMenuBar; // +0x110
    CFrameWnd * m_pFrame; // +0x118
    CDockingManager * m_pDockManager; // +0x120
    alignas(8) unsigned char m_FullScreenMgr[0x50]; // +0x128: class CFullScreenImpl
    CRuntimeClass * m_pCustomUserToolBarRTC; // +0x178
    CMFCRibbonBar * m_pRibbonBar; // +0x180
    CMFCRibbonStatusBar * m_pRibbonStatusBar; // +0x188
};

class CDockingManager : public CObject {
    DECLARE_DYNAMIC(CDockingManager)
public:
    CDockingManager();
    CDockingManager(CFrameWnd* pParentFrameWnd);
    virtual ~CDockingManager();
    void Serialize(CArchive& archive) override;

    void DockPane(CBasePane* pBar, UINT nDockBarID = 0, LPCRECT lpRect = nullptr);
    BOOL DockPaneLeftOf(CBasePane* pBarToDock, CBasePane* pBar);
    BOOL EnableDocking(DWORD dwDockStyle);
    void FloatPane(CBasePane* pBar, CPoint ptOffset, DWORD dwAlignment);
    void HidePane(CBasePane* pBar);
    void ShowPane(CBasePane* pBar, BOOL bDelay = FALSE);
    void RecalcLayout();
    void SetDockState();

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bEnableAdjustLayout; // +0x008
    BOOL m_bLockUpdate; // +0x00c
    BOOL m_bSizeFrame; // +0x010
    CRect m_rectInPlace; // +0x014
    CObList m_lstControlBars; // +0x028
    CObList m_lstAutoHideBars; // +0x060
    CObList m_lstLoadedBars; // +0x098
    CObList m_lstNonFloatingBars; // +0x0d0
    CObList m_lstLoadedMiniFrames; // +0x108
    alignas(8) unsigned char m_lstLoadedAutoHideBarIDs[0x38]; // +0x140: class CList<struct AFX_AUTOHIDE_DOCKSITE_SAVE_INFO, struct AFX_AUTOHIDE_DOCKSITE_SAVE_INFO &>
    CObList m_lstMiniFrames; // +0x178
    CFrameWnd * m_pParentWnd; // +0x1b0
    CRect m_rectDockBarBounds; // +0x1b8
    CRect m_rectClientAreaBounds; // +0x1c8
    CRect m_rectOuterEdgeBounds; // +0x1d8
    DWORD m_dwEnabledDockBars; // +0x1e8
    DWORD m_dwEnabledSlideBars; // +0x1ec
    CBasePane * m_pLastTargetBar; // +0x1f0
    CMultiPaneFrameWnd * m_pLastMultiMiniFrame; // +0x1f8
    int m_clkLastTime; // +0x200
    int m_statusLast; // +0x204
    BOOL m_bIsPrintPreviewMode; // +0x208
    CObList m_lstBarsHiddenInPreview; // +0x210
    CPaneFrameWnd * m_pActiveSlidingWnd; // +0x248
    BOOL m_bAdjustingBarLayout; // +0x250
    BOOL m_bRecalcLayout; // +0x254
    BOOL m_bDisableSetDockState; // +0x258
    BOOL m_bDisableRestoreDockState; // +0x25c
    CList<HWND, HWND&> m_lstBarsHiddenOnDeactivate; // +0x260: class CList<struct HWND__ *, struct HWND__ *&>
    CList<HWND, HWND&> m_lstBarsHiddenForOLE; // +0x298: class CList<struct HWND__ *, struct HWND__ *&>
    CList<HWND, HWND&> m_lstHiddenMDITabbedBars; // +0x2d0: class CList<struct HWND__ *, struct HWND__ *&>
    CSmartDockingManager * m_pSDManager; // +0x308
    alignas(8) unsigned char m_mapControlBarsInMenu[0x38]; // +0x310: class CMap<unsigned int, unsigned int, class CPane *, class CPane *>
    BOOL m_bControlBarsMenuIsShown; // +0x348
    BOOL m_bControlBarsContextMenu; // +0x34c
    BOOL m_bControlBarsContextMenuToolbarsOnly; // +0x350
    BOOL m_bHiddenForOLE; // +0x354
    UINT m_uiCustomizeCmd; // +0x358
    CString m_strCustomizeText; // +0x360
};

//=============================================================================
// Frame Window Extensions
//=============================================================================
class CFrameWndEx : public CFrameWnd {
    DECLARE_DYNAMIC(CFrameWndEx)
public:
    CFrameWndEx();
    virtual ~CFrameWndEx();

    virtual BOOL Create(const wchar_t* lpszClassName, const wchar_t* lpszWindowName, DWORD dwStyle,
                        const RECT& rect, CWnd* pParentWnd, const wchar_t* lpszMenuName,
                        DWORD dwExStyle, CCreateContext* pContext) override;
    BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) override;
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    CMFCVisualManager* GetVisualManager() const;
    CDockingManager* GetDockingManager();
    BOOL EnableDocking(DWORD dwDockStyle);

    // Command UI update handlers
    void OnUpdatePaneMenu(CCmdUI* pCmdUI);

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bIsTlbCustMode; // +0x1d8
    BOOL m_bContextHelp; // +0x1dc
    BOOL m_bWasMaximized; // +0x1e0
    BOOL m_bIsMinimized; // +0x1e4
    HMENU m_hmenuWindow; // +0x1e8
    CFrameImpl m_Impl; // +0x1f0
    CDockingManager m_dockManager; // +0x380
    CFrameWnd * m_pPrintPreviewFrame; // +0x6e8
};

class CMDITabInfo {
public:
    void Serialize(CArchive& archive);

    CMFCBaseTabCtrl::Location m_tabLocation = CMFCBaseTabCtrl::LOCATION_TOP;
    CMFCTabCtrl::Style m_style = CMFCTabCtrl::STYLE_3D_SCROLLED;
    BOOL m_bTabIcons = FALSE;
    BOOL m_bTabCloseButton = TRUE;
    BOOL m_bTabCustomTooltips = FALSE;
    BOOL m_bAutoColor = FALSE;
    BOOL m_bDocumentMenu = FALSE;
    BOOL m_bEnableTabSwap = TRUE;
    BOOL m_bFlatFrame = TRUE;
    BOOL m_bActiveTabCloseButton = FALSE;
    int m_nTabBorderSize = -1;
    BOOL m_bReuseRemovedTabGroups = FALSE;
};

class CMDIFrameWndEx : public CMDIFrameWnd {
    DECLARE_DYNAMIC(CMDIFrameWndEx)
public:
    CMDIFrameWndEx();
    virtual ~CMDIFrameWndEx();
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    CMFCVisualManager* GetVisualManager() const;
    int CreateClient(void* create, CMenu* windowMenu) override;
    BOOL OnCreateClient(CREATESTRUCTW* create, CCreateContext* context) override;
    void EnableMDITabs(BOOL enable = TRUE, BOOL icons = TRUE,
        CMFCBaseTabCtrl::Location location = CMFCBaseTabCtrl::LOCATION_BOTTOM, BOOL closeButton = FALSE,
        CMFCTabCtrl::Style style = CMFCTabCtrl::STYLE_3D_SCROLLED, BOOL customTooltips = FALSE,
        BOOL activeCloseButton = FALSE);
    void EnableMDITabbedGroups(BOOL enable, const CMDITabInfo& params);
    void MDITabNewGroup(BOOL vertical = TRUE);
    void MDITabMoveToNextGroup(BOOL next = TRUE);
    BOOL IsMDITabbedGroup() const;
    const CObList& GetMDITabGroups() const;
    BOOL AreMDITabs(int* type = nullptr) const;
    CMFCTabCtrl& GetMDITabs();
    virtual CMDIChildWndEx* ControlBarToTabbedDocument(CDockablePane* pane);
    virtual BOOL TabbedDocumentToControlBar(CMDIChildWndEx* document);
    virtual BOOL LoadMDIState(const wchar_t* profile);
    virtual BOOL SaveMDIState(const wchar_t* profile);
    virtual CMDIChildWndEx* CreateDocumentWindow(const wchar_t* name, CObject* state);
    virtual CMDIChildWndEx* CreateNewWindow(const wchar_t* name, CObject* state);

    // Command UI update handlers
    void OnUpdatePaneMenu(CCmdUI* pCmdUI);

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    CString m_strWindowsDlgMenuText; // +0x1e0
    HMENU m_hmenuWindow; // +0x1e8
    UINT m_uiWindowsDlgMenuId; // +0x1f0
    BOOL m_bIsTlbCustMode; // +0x1f4
    BOOL m_bContextHelp; // +0x1f8
    BOOL m_bDoSubclass; // +0x1fc
    BOOL m_bShowWindowsDlgAlways; // +0x200
    BOOL m_bShowWindowsDlgHelpButton; // +0x204
    BOOL m_bCanConvertControlBarToMDIChild; // +0x208
    BOOL m_bWasMaximized; // +0x20c
    BOOL m_bIsMinimized; // +0x210
    BOOL m_bClosing; // +0x214
    int m_nFrameID; // +0x218
    CFrameWnd * m_pPrintPreviewFrame; // +0x220
    CDockingManager m_dockManager; // +0x228
    CFrameImpl m_Impl; // +0x590
    alignas(8) unsigned char m_wndClientArea[0x3ff0]; // +0x720: class CMDIClientAreaWnd
};

class CMDIChildWndEx : public CMDIChildWnd {
    DECLARE_DYNAMIC(CMDIChildWndEx)
public:
    CMDIChildWndEx();
    virtual ~CMDIChildWndEx();
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    void AddTabbedPane(CDockablePane* pane);
    CDockablePane* GetTabbedPane() const;
    virtual const wchar_t* GetDocumentName(CObject** state);
    BOOL AttachTabbedPane(CDockablePane& pane);
    BOOL RestoreTabbedPane(BOOL restoreDocking);
    void AutoDestroyWithWindow();
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void OnSize(UINT type, int width, int height);

protected:
    void PostNcDestroy() override;
    DECLARE_MESSAGE_MAP()

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    CMFCTabCtrl * m_pRelatedTabGroup; // +0x1e8
    BOOL m_bToBeDestroyed; // +0x1f0
    BOOL m_bWasMaximized; // +0x1f4
    BOOL m_bIsMinimized; // +0x1f8
    CRect m_rectOriginal; // +0x1fc
    BOOL m_bActivating; // +0x20c
    BOOL m_bInOnCreate; // +0x210
    CFrameImpl m_Impl; // +0x218
    CDockingManager m_dockManager; // +0x3a8
    CDockablePane * m_pTabbedControlBar; // +0x710
    CMDIFrameWndEx * m_pMDIFrame; // +0x718
    alignas(8) unsigned char m_tabProxyWnd[0xf0]; // +0x720: class CMDITabProxyWnd
    BOOL m_bTabRegistered; // +0x810
    BOOL m_bEnableTaskbarThumbnailClip; // +0x814
};

//=============================================================================
// Forward type stubs — classes referenced by CMFCVisualManager methods
//=============================================================================
class CMFCCaptionButton : public CObject {
public:
    CMFCCaptionButton() = default;
    CMFCCaptionButton(UINT hit, BOOL leftAlign = FALSE) : m_bLeftAlign(leftAlign), m_nHit(hit) {}

    void Move(const CPoint& origin, BOOL hidden = FALSE) { m_ptOrg = origin; m_bHidden = hidden; }
    virtual CRect GetRect() const;
    static CSize GetSize();
    virtual void OnDraw(CDC* dc, BOOL active, BOOL horizontal, BOOL maximized, BOOL disabled);
    virtual CMenuImages::IMAGES_IDS GetIconID(BOOL horizontal, BOOL maximized) const;
    void SetMiniFrameButton(BOOL miniFrame = TRUE) { m_bIsMiniFrameButton = miniFrame; }

    BOOL m_bPushed = FALSE;
    BOOL m_bFocused = FALSE;
    BOOL m_bHidden = FALSE;
    BOOL m_bEnabled = TRUE;
    BOOL m_bDroppedDown = FALSE;
    BOOL m_bLeftAlign = FALSE;
    UINT m_nHit = 0;
    COLORREF m_clrForeground = CLR_INVALID;

protected:
    CPoint m_ptOrg{0, 0};
    BOOL m_bIsMiniFrameButton = FALSE;
};
static_assert(sizeof(CMFCCaptionButton) == 0x38);
static_assert(offsetof(CMFCCaptionButton, m_nHit) == 0x20);

class CMFCHeaderCtrl : public CWnd {
public:
    CMFCHeaderCtrl() {}
    char _pad[16];
};

class CMFCToolBarComboBoxButton : public CMFCToolBarButton {
    DECLARE_SERIAL(CMFCToolBarComboBoxButton)
public:
    CMFCToolBarComboBoxButton();
    CMFCToolBarComboBoxButton(UINT uiID, int iImage, ULONG dwStyle = CBS_DROPDOWNLIST, int iWidth = 0);
    virtual ~CMFCToolBarComboBoxButton();
    void Serialize(CArchive& archive) override;
    void OnMove() override;
    void OnSize(int width) override;
    HWND GetHwnd() override;
    BOOL CanBeStretched() const override { return TRUE; }

    virtual INT_PTR AddItem(const wchar_t* lpszItem, DWORD_PTR dwData = 0);
    virtual INT_PTR AddSortedItem(const wchar_t* lpszItem, DWORD_PTR dwData = 0);
    virtual int Compare(const wchar_t* lpszItem1, const wchar_t* lpszItem2);
    BOOL DeleteItem(int nIndex);
    BOOL DeleteItem(DWORD_PTR dwData);
    BOOL DeleteItem(const wchar_t* lpszText);
    int FindItem(const wchar_t* lpszText) const;
    const wchar_t* GetItem(int nIndex = -1) const;
    INT_PTR GetCount() const;
    DWORD_PTR GetItemData(int nIndex = -1) const;
    BOOL SelectItem(const wchar_t* lpszItem);
    BOOL SelectItem(int nIndex, BOOL bNotify = TRUE);
    BOOL SelectItem(DWORD_PTR dwData);
    void SetText(const wchar_t* lpszText);

    static CMFCToolBarComboBoxButton* GetByCmd(UINT uiCmd, BOOL bIsFocus = FALSE);
    static int GetCountAll(UINT uiCmd);
    static int GetCurSelAll(UINT uiCmd);
    static const wchar_t* GetItemAll(UINT uiCmd, int iIndex);
    static DWORD_PTR GetItemDataAll(UINT uiCmd, int iIndex);
    static const wchar_t* GetTextAll(UINT uiCmd);
    static BOOL SelectItemAll(UINT uiCmd, const wchar_t* lpszText);
    static BOOL SelectItemAll(UINT uiCmd, int nIndex);
    static BOOL SelectItemAll(UINT uiCmd, DWORD_PTR dwData);

    BOOL m_bFlat;
    BOOL m_bCenterVert;

    char _pad[192];  // CMFCToolBarComboBoxButton real sizeof 336 (base 136 + 8 + 192)
};

class CMFCFontInfo;

class CMFCToolBarFontComboBox : public CMFCToolBarComboBoxButton {
    DECLARE_SERIAL(CMFCToolBarFontComboBox)
public:
    CMFCToolBarFontComboBox();
    CMFCToolBarFontComboBox(CObList* fonts, int types, BYTE charSet, BYTE pitch);
    CMFCToolBarFontComboBox(UINT id, int image,
        int types = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE,
        BYTE charSet = DEFAULT_CHARSET, DWORD style = CBS_DROPDOWN, int width = 0,
        BYTE pitch = DEFAULT_PITCH);
    ~CMFCToolBarFontComboBox() override;
    void Serialize(CArchive& archive) override;
    BOOL SetFont(const wchar_t* name, BYTE charSet = DEFAULT_CHARSET, BOOL exact = FALSE);
    const CMFCFontInfo* GetFontDesc(int index = -1) const;

    struct {
        int m_nFontType;
        BYTE m_nCharSet;
        BYTE m_nPitchAndFamily;
        CObList* m_pLstFontsExternal;
    } m_fontSettings;
};

class CMFCToolBarFontSizeComboBox : public CMFCToolBarComboBoxButton {
    DECLARE_SERIAL(CMFCToolBarFontSizeComboBox)
public:
    CMFCToolBarFontSizeComboBox();
    CMFCToolBarFontSizeComboBox(UINT id, int image, DWORD style = CBS_DROPDOWN, int width = 0);
    ~CMFCToolBarFontSizeComboBox() override;
    int GetTwipSize() const;
    void SetTwipSize(int size);
    void RebuildFontSizes(const CString& face);

    int m_nLogVert = 0;
};

class CMFCToolBarEditBoxButton : public CMFCToolBarButton {
    DECLARE_SERIAL(CMFCToolBarEditBoxButton)
public:
    CMFCToolBarEditBoxButton();
    CMFCToolBarEditBoxButton(UINT uiID, int iImage, ULONG dwStyle = ES_AUTOHSCROLL, int iWidth = 0);
    virtual ~CMFCToolBarEditBoxButton();
    void Serialize(CArchive& archive) override;
    void OnMove() override;
    void OnSize(int width) override;
    HWND GetHwnd() override;
    BOOL CanBeStretched() const override { return TRUE; }

    virtual void SetContents(const CString& sContents);

    static CMFCToolBarEditBoxButton* GetByCmd(UINT uiCmd);
    static CString GetContentsAll(UINT uiCmd);
    static BOOL SetContentsAll(UINT uiCmd, const CString& sContents);

    BOOL m_bFlat;

    char _pad[36];  // CMFCToolBarEditBoxButton real sizeof 176 (base 136 + 4 + 36)
};

class CMFCToolBarDateTimeCtrl : public CMFCToolBarButton {
    DECLARE_SERIAL(CMFCToolBarDateTimeCtrl)
public:
    CMFCToolBarDateTimeCtrl();
    CMFCToolBarDateTimeCtrl(UINT id, int image, DWORD style = 0, int width = 0);
    ~CMFCToolBarDateTimeCtrl() override;
    void Serialize(CArchive& archive) override;
    void OnMove() override;
    void OnSize(int width) override;
    HWND GetHwnd() override;
    BOOL CanBeStretched() const override { return TRUE; }

    CWnd* GetDateTimeCtrl() const { return m_pWndDateTime; }
    BOOL SetTime(SYSTEMTIME* time = nullptr);
    DWORD GetTime(SYSTEMTIME* time) const;

    CWnd* m_pWndDateTime;
    DWORD m_dwStyle;
    DWORD m_dwTimeStatus;
    int m_iWidth;
    BOOL m_bHorz;
    LONGLONG m_time;
};

class CMFCToolBarMenuButton : public CMFCToolBarButton {
    DECLARE_SERIAL(CMFCToolBarMenuButton)
public:
    CMFCToolBarMenuButton();
    CMFCToolBarMenuButton(UINT uiID, HMENU hMenu, BOOL bHasDropDownArrow, const wchar_t* lpszText = nullptr, BOOL bUserButton = FALSE);
    CMFCToolBarMenuButton(const CMFCToolBarMenuButton& src);
    virtual ~CMFCToolBarMenuButton();
    void Serialize(CArchive& archive) override;

    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal);
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled);
    void DrawMenuItem(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL customize,
                      BOOL hot, BOOL grayDisabled, BOOL contentOnly);
    BOOL ClickMenu(CWnd* parent, const POINT* clientPoint);
    BOOL OpenPopupMenu(CWnd* parent);
    CMFCPopupMenu* GetOpenPopup() const;
    UINT GetTearOff() const;
    bool IsMenuPaletteMode() const;
    void SetTearOff(UINT id);
    void OnPopupClosed(const CMFCPopupMenu* popup, HWND parent);
    void Initialize(UINT uiID, HMENU hMenu, BOOL bHasDropDownArrow, const wchar_t* lpszText, BOOL bUserButton);
    virtual void CreateFromMenu(HMENU hMenu);
    virtual HMENU CreateMenu() const;
    virtual void CopyFrom(const CMFCToolBarButton& src);
    virtual int CompareWith(const CMFCToolBarButton& other) const;

    HMENU m_hMenu;
    char _pad[152];  // CMFCToolBarMenuButton real sizeof 296 (base 136 + 8 + 152)
};

class CMFCToolBarMenuButtonsButton : public CMFCToolBarButton {
    DECLARE_DYNAMIC(CMFCToolBarMenuButtonsButton)
public:
    CMFCToolBarMenuButtonsButton();
    explicit CMFCToolBarMenuButtonsButton(UINT uiSystemCommand);
    virtual ~CMFCToolBarMenuButtonsButton();
    BOOL CanBeStored() const override { return FALSE; }

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    UINT m_uiSystemCommand; // +0x088
};

//=============================================================================
// Feature Pack managers and app settings helpers
//=============================================================================
class CContextMenuManager : public CObject {
    DECLARE_DYNAMIC(CContextMenuManager)
public:
    CContextMenuManager();
    virtual ~CContextMenuManager();

    BOOL AddMenu(UINT uiMenuNameResId, UINT uiMenuResId);
    BOOL AddMenu(const wchar_t* lpszName, UINT uiMenuResId);
    HMENU GetMenuById(UINT uiMenuResId) const;
    HMENU GetMenuByName(const wchar_t* lpszName, UINT* puiMenuResId = nullptr) const;
    void GetMenuNames(CStringList& listOfNames) const;
    virtual BOOL ShowPopupMenu(UINT uiMenuResId, int x, int y, CWnd* pWndOwner, BOOL bOwnMessage = FALSE, BOOL bRightAlign = FALSE);
    virtual CMFCPopupMenu* ShowPopupMenu(HMENU hmenuPopup, int x, int y, CWnd* pWndOwner, BOOL bOwnMessage = FALSE, BOOL bAutoDestroy = TRUE, BOOL bRightAlign = FALSE);
    virtual UINT TrackPopupMenu(HMENU hmenuPopup, int x, int y, CWnd* pWndOwner, BOOL bRightAlign = FALSE);
    virtual BOOL LoadState(const wchar_t* lpszProfileName = nullptr);
    virtual BOOL SaveState(const wchar_t* lpszProfileName = nullptr);
    virtual BOOL ResetState();

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    alignas(8) unsigned char m_Menus[0x38]; // +0x008: class CMap<unsigned int, unsigned int, struct HMENU__ *, struct HMENU__ *>
    alignas(8) unsigned char m_MenuNames[0x38]; // +0x040: class CMap<class ATL::CStringT<wchar_t, StrTraitMFC_DLL<wchar_t> >, const wchar_t *, struct HMENU__ *, struct HMENU__ *>
    alignas(8) unsigned char m_MenuOriginalItems[0x38]; // +0x078: class CMap<unsigned int, unsigned int, class CObList *, class CObList *>
    UINT m_nLastCommandID; // +0x0b0
    BOOL m_bTrackMode; // +0x0b4
    BOOL m_bDontCloseActiveMenu; // +0x0b8
};

class CKeyboardManager : public CObject {
    DECLARE_DYNAMIC(CKeyboardManager)
public:
    CKeyboardManager();
    virtual ~CKeyboardManager();

    static BOOL IsKeyPrintable(UINT nChar);
    static UINT TranslateCharToUpper(UINT nChar);
    static void ShowAllAccelerators(BOOL bShowAll = TRUE);
    static void CleanUp();
    void ResetAll();
    BOOL LoadState(const wchar_t* lpszProfileName = nullptr, CFrameWnd* pDefaultFrame = nullptr);
    BOOL SaveState(const wchar_t* lpszProfileName = nullptr, CFrameWnd* pDefaultFrame = nullptr);

};

class CMFCToolTipInfo {
public:
    BOOL m_bBalloonTooltip = FALSE;
    BOOL m_bDrawIcon = TRUE;
    BOOL m_bDrawDescription = TRUE;
    BOOL m_bRoundedCorners = FALSE;
    BOOL m_bBoldLabel = TRUE;
    BOOL m_bDrawSeparator = TRUE;
    BOOL m_bVislManagerTheme = FALSE;
    int m_nMaxDescrWidth = 200;
    int m_nGradientAngle = -1;
    COLORREF m_clrFill = COLORREF(-1);
    COLORREF m_clrFillGradient = COLORREF(-1);
    COLORREF m_clrText = COLORREF(-1);
    COLORREF m_clrBorder = COLORREF(-1);
};

class CMFCToolTipCtrl : public CToolTipCtrl {
    DECLARE_DYNCREATE(CMFCToolTipCtrl)
public:
    explicit CMFCToolTipCtrl(CMFCToolTipInfo* params = nullptr);
    ~CMFCToolTipCtrl() override;
    BOOL Create(CWnd* parent, DWORD style = 0) override;
    void SetParams(CMFCToolTipInfo* params);
    const CMFCToolTipInfo& GetParams() const { return m_Params; }
    void SetLocation(CPoint location) { m_ptLocation = location; }
    void SetHotRibbonButton(CMFCRibbonButton* button) { m_pRibbonButton = button; }
    void SetFixedWidth(int regular, int largeImage) {
        m_nFixedWidthRegular = regular;
        m_nFixedWidthWithImage = largeImage;
    }

    virtual void SetDescription(const CString description);
    virtual CSize GetIconSize();
    virtual void OnFillBackground(CDC* dc, CRect rect, COLORREF& text, COLORREF& line);
    virtual void OnDrawBorder(CDC* dc, CRect rect, COLORREF line);
    virtual BOOL OnDrawIcon(CDC* dc, CRect rect);
    virtual CSize OnDrawLabel(CDC* dc, CRect rect, BOOL calculateOnly);
    virtual CSize OnDrawDescription(CDC* dc, CRect rect, BOOL calculateOnly);
    virtual void OnDrawSeparator(CDC* dc, int x1, int x2, int y);

    int OnCreate(CREATESTRUCTW* create);
    void OnPaint();
    int GetFixedWidth();
    void GetHotButton();
    BOOL OnEraseBkgnd(CDC* dc);
    void OnShow(NMHDR* notification, LRESULT* result);
    void OnPop(NMHDR* notification, LRESULT* result);

protected:
    CMFCToolBar* m_pToolBar = nullptr;
    CMFCToolBarImages* m_pToolBarImages = nullptr;
    CMFCToolBarButton* m_pHotButton = nullptr;
    CMFCRibbonButton* m_pRibbonButton = nullptr;
    CMFCToolTipInfo m_Params;
    int m_nRibbonImageType = 0;
    CString m_strDescription;
    CSize m_sizeImage{0, 0};
    CSize m_sizeCornerRadius{0, 0};
    CPoint m_ptMargin;
    CPoint m_ptLocation{-1, -1};
    int m_nFixedWidthRegular = 0;
    int m_nFixedWidthWithImage = 0;

private:
    void DrawTooltip(CDC& dc);
    void SetOwner(CWnd* owner);
    static LRESULT CALLBACK TooltipWindowSubclass(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
    static LRESULT CALLBACK TooltipOwnerSubclass(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
};

class CTagManager : public CObject {
    DECLARE_DYNAMIC(CTagManager)
public:
    explicit CTagManager(const wchar_t* lpszBuffer = nullptr);
    virtual ~CTagManager();

    void SetBuffer(const wchar_t* lpszBuffer);
    BOOL LoadFromFile(const wchar_t* lpszFileName);
    BOOL LoadFromResource(UINT uiResId, const wchar_t* lpszResType);
    BOOL LoadFromResource(const wchar_t* lpszResName, const wchar_t* lpszResType);
    BOOL ExcludeTag(const wchar_t* lpszTag, CString& strValue, BOOL bTrim = TRUE);

    BOOL ReadBool(const CString& strTag, int& value);
    BOOL ReadColor(const CString& strTag, COLORREF& value);
    BOOL ReadFont(const CString& strTag, LOGFONTW& value);
    BOOL ReadInt(const CString& strTag, int& value);
    BOOL ReadPoint(const CString& strTag, CPoint& value);
    BOOL ReadRect(const CString& strTag, CRect& value);
    BOOL ReadSize(const CString& strTag, CSize& value);

    static BOOL ParseColor(const CString& strValue, COLORREF& value);
    static BOOL ParseColorHEX(const CString& strValue, COLORREF& value);
    static BOOL ParseFont(const CString& strValue, LOGFONTW& value);
    static BOOL ParsePoint(const CString& strValue, CPoint& value);
    static BOOL ParseRect(const CString& strValue, CRect& value);
    static BOOL ParseSize(const CString& strValue, CSize& value);
    static BOOL ParseString(const CString& strValue, const CString& strSeparators, CStringArray& values, BOOL bTrim = TRUE, BOOL bRemoveEmpty = TRUE);

protected:
    char _tagmanager_padding[32];
};

class CTooltipManager : public CObject {
    DECLARE_DYNAMIC(CTooltipManager)
public:
    CTooltipManager();
    virtual ~CTooltipManager();

    static BOOL CreateToolTip(CToolTipCtrl*& pToolTip, CWnd* pWndParent, UINT nType = 0);
    static void DeleteToolTip(CToolTipCtrl*& pToolTip);
    void SetTooltipParams(UINT nTypes, CRuntimeClass* pRTC = RUNTIME_CLASS(CMFCToolTipCtrl),
                          CMFCToolTipInfo* pParams = nullptr);
    static void SetTooltipText(TOOLINFOW* info, CToolTipCtrl* tooltip, UINT type,
                               const CString& text, const wchar_t* description = nullptr);
    void UpdateTooltips();
    BOOL CreateToolTipObject(CToolTipCtrl*& tooltip, UINT index);

protected:
    CMFCToolTipInfo m_tooltipParams[11];
    CRuntimeClass* m_tooltipClasses[11]{};
    char _tooltipOwnerList[0x38]{};
};

class CMenuHash : public CObject {
    DECLARE_DYNAMIC(CMenuHash)
public:
    CMenuHash();
    virtual ~CMenuHash();

    BOOL LoadMenuBar(HMENU hMenu, CMFCToolBar* pBar);
    BOOL SaveMenuBar(HMENU hMenu, CMFCToolBar* pBar);
    BOOL RemoveMenu(HMENU hMenu);
    void CleanUp();

protected:
    char _menuhash_padding[64];
};

class CGlobalUtils {
public:
    CGlobalUtils();
    virtual ~CGlobalUtils();

    void AdjustRectToWorkArea(CRect& rect, CRect* pRectDelta = nullptr);
    void FlipRect(CRect& rect, BOOL bHorz);
    DWORD GetOppositeAlignment(DWORD dwAlign);
    CSize GetSystemBorders(DWORD dwStyle);
    CSize GetSystemBorders(CWnd* pWnd);
    HICON GetWndIcon(CWnd* pWnd);
    BOOL CanBeAttached(CWnd* pWnd) const;
    BOOL CanPaneBeInFloatingMultiPaneFrameWnd(CWnd* pWnd) const;
    CDockingManager* GetDockingManager(CWnd* pWnd);

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bDialogApp; // +0x008
    BOOL m_bIsDragging; // +0x00c
};

class CShellManager : public CObject {
public:
    CShellManager();
    ~CShellManager() override;

    static int CALLBACK BrowseCallbackProc(HWND hwnd, UINT uMsg, LPARAM lParam, LPARAM lpData);
    BOOL BrowseForFolder(CString& strOutFolder, CWnd* pWndParent, const wchar_t* lpszTitle,
                         const wchar_t* lpszInitialFolder, UINT ulFlags, int* piFolderImage);
    LPITEMIDLIST ConcatenateItem(LPCITEMIDLIST pidl1, LPCITEMIDLIST pidl2);
    LPITEMIDLIST CopyItem(LPCITEMIDLIST pidl);
    LPITEMIDLIST CreateItem(UINT cbSize);
    void FreeItem(LPITEMIDLIST pidl);
    UINT GetItemCount(LPCITEMIDLIST pidl);
    UINT GetItemSize(LPCITEMIDLIST pidl);
    LPITEMIDLIST GetNextItem(LPCITEMIDLIST pidl);
    BOOL GetParentItem(LPCITEMIDLIST pidl, LPITEMIDLIST& pidlParent);
    HRESULT ItemFromPath(const wchar_t* lpszPath, LPITEMIDLIST& pidl);
    IMalloc* m_pMalloc;
    const wchar_t* m_lpszInitialPath;
};

class CWinAppEx : public CWinApp {
    DECLARE_DYNAMIC(CWinAppEx)
public:
    explicit CWinAppEx(BOOL bResourceSmartUpdate = FALSE);
    virtual ~CWinAppEx();

    BOOL InitContextMenuManager();
    BOOL InitKeyboardManager();
    BOOL InitShellManager();
    BOOL InitTooltipManager();
    CContextMenuManager* GetContextMenuManager();
    CKeyboardManager* GetKeyboardManager();
    CShellManager* GetShellManager();
    CTooltipManager* GetTooltipManager();
    CUserToolsManager* GetUserToolsManager();
    int GetDataVersion() const;
    const wchar_t* SetRegistryBase(const wchar_t* lpszSectionName);
    CString GetRegSectionPath(const wchar_t* lpszSectionAdd = nullptr);
    int GetInt(const wchar_t* lpszEntry, int nDefault = 0);
    BOOL WriteInt(const wchar_t* lpszEntry, int nValue);
    CString GetString(const wchar_t* lpszEntry, const wchar_t* lpszDefault = nullptr);
    BOOL WriteString(const wchar_t* lpszEntry, const wchar_t* lpszValue);
    virtual BOOL LoadState(const wchar_t* lpszSectionName = nullptr, void* pFrameImpl = nullptr);
    virtual BOOL SaveState(const wchar_t* lpszSectionName = nullptr, void* pFrameImpl = nullptr);
    virtual BOOL CleanState(const wchar_t* lpszSectionName = nullptr);
    BOOL IsStateExists(const wchar_t* lpszSectionName);
    virtual int ExitInstance() override;

public:
    // Retail x64 member order and offsets (layout.py, MSVC 14.51 headers).
    BOOL m_bLoadUserToolbars; // +0x178
    BOOL m_bExitingFullScreenMode; // +0x17c
    CString m_strRegSection; // +0x180
    BOOL m_bKeyboardManagerAutocreated; // +0x188
    BOOL m_bContextMenuManagerAutocreated; // +0x18c
    BOOL m_bMouseManagerAutocreated; // +0x190
    BOOL m_bUserToolsManagerAutoCreated; // +0x194
    BOOL m_bTearOffManagerAutoCreated; // +0x198
    BOOL m_bShellManagerAutocreated; // +0x19c
    BOOL m_bTooltipManagerAutocreated; // +0x1a0
    BOOL m_bForceDockStateLoad; // +0x1a4
    BOOL m_bLoadSaveFrameBarsOnly; // +0x1a8
    BOOL m_bSaveState; // +0x1ac
    BOOL m_bForceImageReset; // +0x1b0
    BOOL m_bLoadWindowPlacement; // +0x1b4
    BOOL m_bDeferShowOnFirstWindowPlacementLoad; // +0x1b8
    const BOOL m_bResourceSmartUpdate; // +0x1bc
    int m_iSavedVersionMajor; // +0x1c0
    int m_iSavedVersionMinor; // +0x1c4
};

class CMFCDesktopAlertWnd : public CWnd {
public: CMFCDesktopAlertWnd() {} char _pad[16]; };
class CMFCDesktopAlertWndButton : public CObject {
public: CMFCDesktopAlertWndButton() {} char _pad[16]; };
class CMFCStatusBar : public CStatusBar {
    DECLARE_DYNAMIC(CMFCStatusBar)
public: CMFCStatusBar(); virtual ~CMFCStatusBar(); void EnablePaneProgressBar(int nIndex, long nTotal, int nMax, unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText); long GetPaneProgress(int nIndex) const; void SetPaneProgress(int nIndex, long nProgress, int bRedraw); char _pad[64]; };
class CPaneDivider : public CBasePane {
    DECLARE_DYNCREATE(CPaneDivider)
public:
    CPaneDivider();
    CPaneDivider(BOOL defaultDivider, CWnd* parent);
    ~CPaneDivider() override;
    virtual void AddPane(CDockablePane* pPane);
    virtual void RemovePane(CDockablePane* pPane);
    virtual BOOL CheckVisibility();
    CPaneContainer* FindPaneContainer(CDockablePane* pBar, int& nIndex);
    const CBasePane* GetFirstPane() const;
    void GetPaneDividers(CObList& lst);
    void GetPanes(CObList& lst);
    CRect GetRootContainerRect();
    CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz) override;

    LRESULT OnCaptureChanged(WPARAM, LPARAM);
    void OnCancelMode();
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    BOOL OnEraseBkgnd(CDC* dc);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    void OnPaint();
    BOOL OnSetCursor(CWnd* window, UINT hitTest, UINT message);

    struct DividerData {
        UINT nID = static_cast<UINT>(-1);
        DWORD dwDividerStyle = 0;
        int nWidth = 0;
        int nMinOffset = 0;
        int nMaxOffset = 0;
        int nStep = -1;
        bool bCaptured = false;
        bool destroyWithWindow = false;
        bool customContainerManager = false;
        BOOL bDefaultDivider = FALSE;
        BOOL bAutoHideMode = FALSE;
        RECT rectLastDragRect{};
        RECT rectDragBounds{};
        POINT ptHotTotal{};
        POINT ptHotDrag{};
        CWnd* pParentWndForSerialize = nullptr;
        void* pContainerManager = nullptr;
        CWnd* pWndTrack = nullptr;
    } m_dividerData;

protected:
    void PostNcDestroy() override;
    DECLARE_MESSAGE_MAP()
};

class CMFCRibbonButtonsGroup : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonButtonsGroup) public: CMFCRibbonButtonsGroup(); virtual ~CMFCRibbonButtonsGroup(); char _pad[32]; };
class CMFCRibbonCaptionButton : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonCaptionButton) public: CMFCRibbonCaptionButton(); virtual ~CMFCRibbonCaptionButton(); char _pad[32]; };
class CMFCRibbonCategoryScroll : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonCategoryScroll) public: CMFCRibbonCategoryScroll(); virtual ~CMFCRibbonCategoryScroll(); char _pad[32]; };
class CMFCRibbonTab : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonTab) public: CMFCRibbonTab(); virtual ~CMFCRibbonTab(); char _pad[32]; };
class CMFCRibbonContextCaption : public CObject { DECLARE_DYNAMIC(CMFCRibbonContextCaption) public: CMFCRibbonContextCaption(); virtual ~CMFCRibbonContextCaption(); char _pad[32]; };
class CMFCAutoHideBar : public CPane {
    DECLARE_DYNCREATE(CMFCAutoHideBar)
public:
    CMFCAutoHideBar() = default;
    ~CMFCAutoHideBar() override;

    CMFCAutoHideButton* AddAutoHideWindow(CDockablePane* pane, DWORD alignment);
    BOOL RemoveAutoHideWindow(CDockablePane* pane);
    BOOL ShowAutoHideWindow(CDockablePane* pane, BOOL show, BOOL delay);
    int GetVisibleCount() const;
    CDockablePane* GetFirstAHWindow() const;
    void UpdateVisibleState();
    void UnSetAutoHideMode(CDockablePane* firstInGroup);
    void SetActiveInGroup(BOOL active);
    CSize LayoutButtons();

    void OnPaint();
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void DoPaint(CDC* dc);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    void OnMouseLeave();
    void OnTimer(UINT_PTR timer);
    void CleanUpAutoHideButtons();
    CMFCAutoHideButton* ButtonFromPoint(CPoint point) const;
    CMFCAutoHideButton* ButtonFromAutoHideWindow(CDockablePane* pane) const;

    CObList m_lstAutoHideButtons;
    CMFCAutoHideButton* m_pLastActiveButton = nullptr;
    CMFCAutoHideButton* m_pHighlightedButton = nullptr;
    BOOL m_bReadyToDisplayAHWnd = FALSE;
    UINT_PTR m_nDisplayAHWndTimerID = 0;
    BOOL m_bTracked = FALSE;
    bool m_bManagerOwned = false;
    bool m_bDestroying = false;

    DECLARE_MESSAGE_MAP()
};
class CMFCRibbonCheckBox : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonCheckBox) public: CMFCRibbonCheckBox(); CMFCRibbonCheckBox(UINT, const wchar_t*) : CMFCRibbonCheckBox() {} virtual ~CMFCRibbonCheckBox(); char _pad[32]; };
class CMFCRibbonEdit : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonEdit) public: CMFCRibbonEdit(); CMFCRibbonEdit(UINT nID, int, const wchar_t* lpszText, int) : CMFCRibbonEdit() { SetID(nID); SetText(lpszText); } virtual ~CMFCRibbonEdit(); char _pad[32]; };
class CMFCRibbonComboBox : public CMFCRibbonEdit {
public:
    CMFCRibbonComboBox(UINT id = 0, BOOL hasEditBox = TRUE, int width = -1,
                       const wchar_t* label = nullptr, int image = -1);
    ~CMFCRibbonComboBox() override;
    static CRuntimeClass* PASCAL GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;

    INT_PTR AddItem(const wchar_t* text, DWORD_PTR data = 0);
    INT_PTR GetCount() const;
    const wchar_t* GetItem(int index = -1) const;
    DWORD_PTR GetItemData(int index = -1) const;
    int GetCurSel() const { return m_selectedIndex; }
    int FindItem(const wchar_t* text) const;
    BOOL SelectItem(int index);
    BOOL SelectItem(DWORD_PTR data);
    BOOL SelectItem(const wchar_t* text);
    BOOL DeleteItem(int index);
    void RemoveAllItems();
    CString GetEditText() const { return m_editText; }
    void SetEditText(const wchar_t* text);
    void SyncEditText();
    void SetID(UINT id);
    void SetDropDownHeight(int height) { m_dropDownHeight = height; }

    void SetRect(CRect rect);
    CRect GetRect() const { return m_comboRect; }
    CSize GetIntermediateSize(CDC* dc) const;
    void OnDraw(CDC* dc) const;
    void OnLButtonDown(CPoint point);
    virtual void DropDownList();
    void CloseDropDown();
    void OnListClosed(const CMFCPopupMenu* popup);
    void OnSelectItem(int index);
    void OnListHighlight(int index);
    virtual void CopyFrom(const CMFCRibbonComboBox& source);
    virtual BOOL OnDrawDropListItem(CDC* dc, int index, CMFCToolBarMenuButton* item, BOOL hot);
    virtual CSize OnGetDropListItemSize(CDC* dc, int index, CMFCToolBarMenuButton* item, CSize sizeDefault);

    // Keep the slots used by SDK inline accessors in the ribbon combo layout.
    unsigned char m_beforeRect[0xc8 - sizeof(CMFCRibbonEdit)]{};
    CRect m_comboRect{0, 0, 0, 0};
    unsigned char m_beforePopup[0x108 - 0xd8]{};
    CMFCPopupMenu* m_openList = nullptr;
    unsigned char m_beforeCommandId[0x118 - 0x110]{};
    UINT m_sdkCommandId = 0;
    unsigned char m_beforeDropDownFlag[0x154 - 0x11c]{};
    BOOL m_droppedDown = FALSE;
    unsigned char m_beforeArrow[0x198 - 0x158]{};
    CRect m_comboArrow{0, 0, 0, 0};
    unsigned char m_beforeWidth[0x270 - 0x1a8]{};
    int m_editWidth = 108;
    unsigned char m_beforeEditText[0x298 - 0x274]{};
    CString m_editText;
    CWnd* m_editWindow = nullptr;
    unsigned char m_spinSlot[8]{};
    CStringList m_itemStrings;
    alignas(8) unsigned char m_itemData[0x38]{};
    int m_selectedIndex = -1;
    int m_dropDownHeight = 150;
    BOOL m_hasEditBox = TRUE;
    BOOL m_resizeDropDownList = TRUE;

protected:
    virtual void ReleaseItemValue(DWORD_PTR value);
    virtual DWORD_PTR CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const;
    void ClearItemValues();

private:
    BOOL ApplySelection(int index);
    void UpdateEditWindow();
    void DestroyEditWindow();
    HWND CommandWindow() const;
};

class CMFCFontInfo;

class CMFCRibbonFontComboBox : public CMFCRibbonComboBox {
public:
    CMFCRibbonFontComboBox();
    CMFCRibbonFontComboBox(UINT id, int types = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE,
                          BYTE charSet = DEFAULT_CHARSET, BYTE pitch = DEFAULT_PITCH, int width = -1);
    ~CMFCRibbonFontComboBox() override;
    static CRuntimeClass* PASCAL GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;

    void BuildFonts(int types = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE,
                    BYTE charSet = DEFAULT_CHARSET, BYTE pitch = DEFAULT_PITCH);
    void RebuildFonts();
    BOOL SetFont(const wchar_t* name, BYTE charSet = DEFAULT_CHARSET, BOOL exact = FALSE);
    CMFCFontInfo* GetFontDesc(int index = -1) const;
    void ClearFontData();
    void CopyFrom(const CMFCRibbonComboBox& source) override;
    void DropDownList() override;
    BOOL OnDrawDropListItem(CDC* dc, int index, CMFCToolBarMenuButton* item, BOOL hot) override;
    CSize OnGetDropListItemSize(CDC* dc, int index, CMFCToolBarMenuButton* item, CSize sizeDefault) override;

    static BOOL& m_bDrawUsingFont;
    int m_fontTypes = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE;
    BYTE m_charSet = DEFAULT_CHARSET;
    BYTE m_pitchAndFamily = DEFAULT_PITCH;
    CImageList m_fontImages;

protected:
    void ReleaseItemValue(DWORD_PTR value) override;
    DWORD_PTR CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const override;
};

class CMFCRibbonGallery : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonGallery) public: CMFCRibbonGallery(); CMFCRibbonGallery(UINT nID, const wchar_t* lpszText, int, int, UINT, int) : CMFCRibbonGallery() { SetID(nID); SetText(lpszText); } virtual ~CMFCRibbonGallery(); char _pad[32]; };
class CMFCRibbonLabel : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonLabel) public: CMFCRibbonLabel(); CMFCRibbonLabel(const wchar_t*, int) : CMFCRibbonLabel() {} virtual ~CMFCRibbonLabel(); char _pad[32]; };
class CMFCRibbonMainPanel : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonMainPanel) public: CMFCRibbonMainPanel(); virtual ~CMFCRibbonMainPanel(); char _pad[32]; };
class CMFCRibbonProgressBar : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonProgressBar) public: CMFCRibbonProgressBar(); CMFCRibbonProgressBar(UINT nID, int, int) : CMFCRibbonProgressBar() { SetID(nID); } virtual ~CMFCRibbonProgressBar(); void SetRange(int nMin, int nMax); void SetPos(int nPos, int bRedraw); void SetInfiniteMode(int bSet); virtual void OnDraw(CDC* pDC); virtual CSize GetRegularSize(CDC* pDC) const; virtual void CopyFrom(const CMFCRibbonBaseElement& src); virtual void OnDrawOnList(CDC* pDC, const CString& strText, int nTextOffset, CRect rect, int bIsHighlighted, int bIsDisabled); virtual int SetACCData(CWnd* pParentWnd, CAccessibilityData& data); protected: void CommonInit(); char _pad[32]; };
class CMFCRibbonSeparator : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonSeparator) public: CMFCRibbonSeparator(); CMFCRibbonSeparator(int) : CMFCRibbonSeparator() {} virtual ~CMFCRibbonSeparator(); char _pad[32]; };
class CMFCRibbonSlider : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonSlider) public: CMFCRibbonSlider(); CMFCRibbonSlider(UINT nID, int) : CMFCRibbonSlider() { SetID(nID); } virtual ~CMFCRibbonSlider(); char _pad[32]; };
class CMFCRibbonStatusBar : public CBasePane { DECLARE_DYNAMIC(CMFCRibbonStatusBar) public: CMFCRibbonStatusBar(); virtual ~CMFCRibbonStatusBar(); char _pad[64]; };
class CMFCRibbonStatusBarPane : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonStatusBarPane) public: CMFCRibbonStatusBarPane(); virtual ~CMFCRibbonStatusBarPane(); char _pad[32]; };
class CMFCTasksPaneTaskGroup : public CObject { DECLARE_DYNAMIC(CMFCTasksPaneTaskGroup) public: CMFCTasksPaneTaskGroup(); virtual ~CMFCTasksPaneTaskGroup(); char _pad[32]; };

//=============================================================================
// Visual Studio list box wrappers
//=============================================================================
class CVSListBoxBase : public CStatic {
    DECLARE_DYNAMIC(CVSListBoxBase)
public:
    CVSListBoxBase() = default;
    virtual ~CVSListBoxBase() = default;
};

class CVSListBoxEditCtrl : public CEdit {
    DECLARE_DYNAMIC(CVSListBoxEditCtrl)
public:
    CVSListBoxEditCtrl() = default;
    virtual ~CVSListBoxEditCtrl() = default;
};

class CVSListBox : public CListBox {
    DECLARE_DYNAMIC(CVSListBox)
public:
    CVSListBox() = default;
    virtual ~CVSListBox() = default;

    virtual int AddItem(const CString& strText, uintptr_t dwData = 0, int bSelect = 1);
    virtual int RemoveItem(int nIndex);
    virtual int GetCount() const;
    virtual int GetSelItem() const;
    virtual int SelectItem(int nIndex);
    virtual int EditItem(int nIndex);
    virtual uintptr_t GetItemData(int nIndex) const;
    virtual void SetItemData(int nIndex, uintptr_t dwData);
    virtual CString GetItemText(int nIndex) const;
    virtual void SetItemText(int nIndex, const CString& strText);
};

//=============================================================================
// Wave 2 D2D/Animation minimal declarations
//=============================================================================
struct CD2DColorF {
    float r;
    float g;
    float b;
    float a;
};
struct D2D_POINT_2F;
struct D2D_SIZE_F;
struct D2D_SIZE_U;
struct D2D_RECT_F;
struct D2D1_ELLIPSE;
struct D2D1_ROUNDED_RECT;

class CD2DPointF {
public:
    CD2DPointF();
    CD2DPointF(float x, float y);
    CD2DPointF(const CPoint& point);
    CD2DPointF(const D2D_POINT_2F& point);
    CD2DPointF(const D2D_POINT_2F* point);

    float x;
    float y;
};

class CD2DSizeF {
public:
    CD2DSizeF();
    CD2DSizeF(float width, float height);
    CD2DSizeF(const CSize& size);
    CD2DSizeF(const D2D_SIZE_F& size);
    CD2DSizeF(const D2D_SIZE_F* size);

    float width;
    float height;
};

class CD2DRectF {
public:
    CD2DRectF();
    CD2DRectF(float left, float top, float right, float bottom);
    CD2DRectF(const CRect& rect);
    CD2DRectF(const D2D_RECT_F& rect);
    CD2DRectF(const D2D_RECT_F* rect);

    float left;
    float top;
    float right;
    float bottom;
};

class CD2DEllipse {
public:
    CD2DEllipse();
    CD2DEllipse(const CD2DPointF& point, const CD2DSizeF& radius);
    CD2DEllipse(const CD2DRectF& rect);
    CD2DEllipse(const D2D1_ELLIPSE& ellipse);
    CD2DEllipse(const D2D1_ELLIPSE* ellipse);

    CD2DPointF point;
    CD2DSizeF radius;
};

class CD2DRoundedRect {
public:
    CD2DRoundedRect();
    CD2DRoundedRect(const CD2DRectF& rect, const CD2DSizeF& radius);
    CD2DRoundedRect(const D2D1_ROUNDED_RECT& roundedRect);
    CD2DRoundedRect(const D2D1_ROUNDED_RECT* roundedRect);

    CD2DRectF rect;
    CD2DSizeF radius;
};

struct ID2D1RenderTarget;
struct ID2D1DCRenderTarget;
struct ID2D1HwndRenderTarget;
struct ID2D1BitmapRenderTarget;
class CD2DTextFormat;
class CD2DBitmap;

class CRenderTarget : public CObject {
    DECLARE_DYNAMIC(CRenderTarget)
public:
    CRenderTarget();
    virtual ~CRenderTarget();

    void Attach(void* pRenderTarget);
    void* Detach();
    void BeginDraw();
    long EndDraw();
    int Destroy(int deleteResources = TRUE);
    void Clear(CD2DColorF color);

    void DrawLine(const CD2DPointF& p0, const CD2DPointF& p1);
    void DrawRectangle(const CD2DRectF& rect);
    void DrawEllipse(const CD2DEllipse& ellipse);
    void DrawRoundedRectangle(const CD2DRoundedRect& rect);
    void FillRectangle(const CD2DRectF& rect);
    void FillEllipse(const CD2DEllipse& ellipse);
    void FillRoundedRectangle(const CD2DRoundedRect& rect);

    static CD2DColorF COLORREF_TO_D2DCOLOR(COLORREF color, int alpha = 255);
    CD2DSizeF GetDpi() const;
    void SetDpi(const CD2DSizeF& dpi);
    CD2DSizeF GetSize() const;
    void GetTags(unsigned __int64* pTag1, unsigned __int64* pTag2) const;
    void SetTags(unsigned __int64 tag1, unsigned __int64 tag2);
    void ReCreateResources();

    BOOL IsValid() const { return m_pRenderTarget != nullptr; }
    ID2D1RenderTarget* GetRenderTarget() { return m_pRenderTarget; }
    operator ID2D1RenderTarget*() { return m_pRenderTarget; }

    // Retail x64 storage, read directly by client-inline accessors.
    ID2D1RenderTarget* m_pRenderTarget;
    CObList m_lstResources;
    CD2DTextFormat* m_pTextFormatDefault;
};
static_assert(sizeof(CRenderTarget) == 80, "retail CRenderTarget layout");
static_assert(offsetof(CRenderTarget, m_pRenderTarget) == 8, "render interface offset");
static_assert(offsetof(CRenderTarget, m_lstResources) == 16, "resource list offset");
static_assert(offsetof(CRenderTarget, m_pTextFormatDefault) == 72, "default format offset");

class CDCRenderTarget : public CRenderTarget {
    DECLARE_DYNAMIC(CDCRenderTarget)
public:
    CDCRenderTarget();

    void Attach(void* pRenderTarget);
    void* Detach();
    int Create(const void* pRenderTargetProperties);
    int BindDC(const CDC& dc, const CRect& rect);
    ID2D1DCRenderTarget* GetDCRenderTarget() { return m_pDCRenderTarget; }
    operator ID2D1DCRenderTarget*() { return m_pDCRenderTarget; }
    ID2D1DCRenderTarget* m_pDCRenderTarget = nullptr;
};
static_assert(sizeof(CDCRenderTarget) == 88, "retail CDCRenderTarget layout");

class CHwndRenderTarget : public CRenderTarget {
public:
    explicit CHwndRenderTarget(HWND hwnd = nullptr);
    CRuntimeClass* GetRuntimeClass() const override;
    void Attach(ID2D1HwndRenderTarget*);
    ID2D1HwndRenderTarget* Detach();
    int Create(HWND);
    int ReCreate(HWND);
    int Resize(const D2D_SIZE_U&);
    ID2D1HwndRenderTarget* GetHwndRenderTarget() { return m_pHwndRenderTarget; }
    operator ID2D1HwndRenderTarget*() { return m_pHwndRenderTarget; }
    HWND GetHwnd() const;
    ID2D1HwndRenderTarget* m_pHwndRenderTarget = nullptr;
};
static_assert(sizeof(CHwndRenderTarget) == 88, "retail CHwndRenderTarget layout");

class CBitmapRenderTarget : public CRenderTarget {
public:
    CBitmapRenderTarget() = default;
    CRuntimeClass* GetRuntimeClass() const override;
    void Attach(ID2D1BitmapRenderTarget*);
    ID2D1BitmapRenderTarget* Detach();
    int GetBitmap(CD2DBitmap&);
    ID2D1BitmapRenderTarget* GetBitmapRenderTarget() { return m_pBitmapRenderTarget; }
    operator ID2D1BitmapRenderTarget*() { return m_pBitmapRenderTarget; }
    ID2D1BitmapRenderTarget* m_pBitmapRenderTarget = nullptr;
};
static_assert(sizeof(CBitmapRenderTarget) == 88, "retail CBitmapRenderTarget layout");

class CAnimationVariable : public CObject {
    DECLARE_DYNAMIC(CAnimationVariable)
public:
    explicit CAnimationVariable(double defaultValue = 0.0);
    virtual ~CAnimationVariable();

    int Create(void* pAnimationManager);
    void AddTransition(void* pTransition);
    void ClearTransitions(int bAutodestroy = TRUE);
    void EnableValueChangedEvent(void* pController, int bEnable);
    void EnableIntegerValueChangedEvent(void* pController, int bEnable);
    void SetDefaultValue(double value);
    long GetValue(double& value);
    long GetValue(int& value);
    int CreateTransitions(void* pTransitionLibrary, void* pTransitionFactory);
    void ApplyTransitions(void* pController, void* pStoryboard, int bAutodestroy = TRUE);

protected:
    char _animationvariable_padding[32];
};

// Retail ABI checks for the frame, docking, menu and application family.
static_assert(sizeof(CFrameWndEx) == 0x6f0, "CFrameWndEx retail sizeof");
static_assert(offsetof(CFrameWndEx, m_bIsTlbCustMode) == 0x1d8, "CFrameWndEx::m_bIsTlbCustMode");
static_assert(offsetof(CFrameWndEx, m_bContextHelp) == 0x1dc, "CFrameWndEx::m_bContextHelp");
static_assert(offsetof(CFrameWndEx, m_bWasMaximized) == 0x1e0, "CFrameWndEx::m_bWasMaximized");
static_assert(offsetof(CFrameWndEx, m_bIsMinimized) == 0x1e4, "CFrameWndEx::m_bIsMinimized");
static_assert(offsetof(CFrameWndEx, m_hmenuWindow) == 0x1e8, "CFrameWndEx::m_hmenuWindow");
static_assert(offsetof(CFrameWndEx, m_Impl) == 0x1f0, "CFrameWndEx::m_Impl");
static_assert(offsetof(CFrameWndEx, m_dockManager) == 0x380, "CFrameWndEx::m_dockManager");
static_assert(offsetof(CFrameWndEx, m_pPrintPreviewFrame) == 0x6e8, "CFrameWndEx::m_pPrintPreviewFrame");
static_assert(sizeof(CMDIFrameWndEx) == 0x4710, "CMDIFrameWndEx retail sizeof");
static_assert(offsetof(CMDIFrameWndEx, m_strWindowsDlgMenuText) == 0x1e0, "CMDIFrameWndEx::m_strWindowsDlgMenuText");
static_assert(offsetof(CMDIFrameWndEx, m_hmenuWindow) == 0x1e8, "CMDIFrameWndEx::m_hmenuWindow");
static_assert(offsetof(CMDIFrameWndEx, m_uiWindowsDlgMenuId) == 0x1f0, "CMDIFrameWndEx::m_uiWindowsDlgMenuId");
static_assert(offsetof(CMDIFrameWndEx, m_bIsTlbCustMode) == 0x1f4, "CMDIFrameWndEx::m_bIsTlbCustMode");
static_assert(offsetof(CMDIFrameWndEx, m_bContextHelp) == 0x1f8, "CMDIFrameWndEx::m_bContextHelp");
static_assert(offsetof(CMDIFrameWndEx, m_bDoSubclass) == 0x1fc, "CMDIFrameWndEx::m_bDoSubclass");
static_assert(offsetof(CMDIFrameWndEx, m_bShowWindowsDlgAlways) == 0x200, "CMDIFrameWndEx::m_bShowWindowsDlgAlways");
static_assert(offsetof(CMDIFrameWndEx, m_bShowWindowsDlgHelpButton) == 0x204, "CMDIFrameWndEx::m_bShowWindowsDlgHelpButton");
static_assert(offsetof(CMDIFrameWndEx, m_bCanConvertControlBarToMDIChild) == 0x208, "CMDIFrameWndEx::m_bCanConvertControlBarToMDIChild");
static_assert(offsetof(CMDIFrameWndEx, m_bWasMaximized) == 0x20c, "CMDIFrameWndEx::m_bWasMaximized");
static_assert(offsetof(CMDIFrameWndEx, m_bIsMinimized) == 0x210, "CMDIFrameWndEx::m_bIsMinimized");
static_assert(offsetof(CMDIFrameWndEx, m_bClosing) == 0x214, "CMDIFrameWndEx::m_bClosing");
static_assert(offsetof(CMDIFrameWndEx, m_nFrameID) == 0x218, "CMDIFrameWndEx::m_nFrameID");
static_assert(offsetof(CMDIFrameWndEx, m_pPrintPreviewFrame) == 0x220, "CMDIFrameWndEx::m_pPrintPreviewFrame");
static_assert(offsetof(CMDIFrameWndEx, m_dockManager) == 0x228, "CMDIFrameWndEx::m_dockManager");
static_assert(offsetof(CMDIFrameWndEx, m_Impl) == 0x590, "CMDIFrameWndEx::m_Impl");
static_assert(offsetof(CMDIFrameWndEx, m_wndClientArea) == 0x720, "CMDIFrameWndEx::m_wndClientArea");
static_assert(sizeof(CMDIChildWndEx) == 0x818, "CMDIChildWndEx retail sizeof");
static_assert(offsetof(CMDIChildWndEx, m_pRelatedTabGroup) == 0x1e8, "CMDIChildWndEx::m_pRelatedTabGroup");
static_assert(offsetof(CMDIChildWndEx, m_bToBeDestroyed) == 0x1f0, "CMDIChildWndEx::m_bToBeDestroyed");
static_assert(offsetof(CMDIChildWndEx, m_bWasMaximized) == 0x1f4, "CMDIChildWndEx::m_bWasMaximized");
static_assert(offsetof(CMDIChildWndEx, m_bIsMinimized) == 0x1f8, "CMDIChildWndEx::m_bIsMinimized");
static_assert(offsetof(CMDIChildWndEx, m_rectOriginal) == 0x1fc, "CMDIChildWndEx::m_rectOriginal");
static_assert(offsetof(CMDIChildWndEx, m_bActivating) == 0x20c, "CMDIChildWndEx::m_bActivating");
static_assert(offsetof(CMDIChildWndEx, m_bInOnCreate) == 0x210, "CMDIChildWndEx::m_bInOnCreate");
static_assert(offsetof(CMDIChildWndEx, m_Impl) == 0x218, "CMDIChildWndEx::m_Impl");
static_assert(offsetof(CMDIChildWndEx, m_dockManager) == 0x3a8, "CMDIChildWndEx::m_dockManager");
static_assert(offsetof(CMDIChildWndEx, m_pTabbedControlBar) == 0x710, "CMDIChildWndEx::m_pTabbedControlBar");
static_assert(offsetof(CMDIChildWndEx, m_pMDIFrame) == 0x718, "CMDIChildWndEx::m_pMDIFrame");
static_assert(offsetof(CMDIChildWndEx, m_tabProxyWnd) == 0x720, "CMDIChildWndEx::m_tabProxyWnd");
static_assert(offsetof(CMDIChildWndEx, m_bTabRegistered) == 0x810, "CMDIChildWndEx::m_bTabRegistered");
static_assert(offsetof(CMDIChildWndEx, m_bEnableTaskbarThumbnailClip) == 0x814, "CMDIChildWndEx::m_bEnableTaskbarThumbnailClip");
static_assert(sizeof(CDockingManager) == 0x368, "CDockingManager retail sizeof");
static_assert(offsetof(CDockingManager, m_bEnableAdjustLayout) == 0x8, "CDockingManager::m_bEnableAdjustLayout");
static_assert(offsetof(CDockingManager, m_bLockUpdate) == 0xc, "CDockingManager::m_bLockUpdate");
static_assert(offsetof(CDockingManager, m_bSizeFrame) == 0x10, "CDockingManager::m_bSizeFrame");
static_assert(offsetof(CDockingManager, m_rectInPlace) == 0x14, "CDockingManager::m_rectInPlace");
static_assert(offsetof(CDockingManager, m_lstControlBars) == 0x28, "CDockingManager::m_lstControlBars");
static_assert(offsetof(CDockingManager, m_lstAutoHideBars) == 0x60, "CDockingManager::m_lstAutoHideBars");
static_assert(offsetof(CDockingManager, m_lstLoadedBars) == 0x98, "CDockingManager::m_lstLoadedBars");
static_assert(offsetof(CDockingManager, m_lstNonFloatingBars) == 0xd0, "CDockingManager::m_lstNonFloatingBars");
static_assert(offsetof(CDockingManager, m_lstLoadedMiniFrames) == 0x108, "CDockingManager::m_lstLoadedMiniFrames");
static_assert(offsetof(CDockingManager, m_lstLoadedAutoHideBarIDs) == 0x140, "CDockingManager::m_lstLoadedAutoHideBarIDs");
static_assert(offsetof(CDockingManager, m_lstMiniFrames) == 0x178, "CDockingManager::m_lstMiniFrames");
static_assert(offsetof(CDockingManager, m_pParentWnd) == 0x1b0, "CDockingManager::m_pParentWnd");
static_assert(offsetof(CDockingManager, m_rectDockBarBounds) == 0x1b8, "CDockingManager::m_rectDockBarBounds");
static_assert(offsetof(CDockingManager, m_rectClientAreaBounds) == 0x1c8, "CDockingManager::m_rectClientAreaBounds");
static_assert(offsetof(CDockingManager, m_rectOuterEdgeBounds) == 0x1d8, "CDockingManager::m_rectOuterEdgeBounds");
static_assert(offsetof(CDockingManager, m_dwEnabledDockBars) == 0x1e8, "CDockingManager::m_dwEnabledDockBars");
static_assert(offsetof(CDockingManager, m_dwEnabledSlideBars) == 0x1ec, "CDockingManager::m_dwEnabledSlideBars");
static_assert(offsetof(CDockingManager, m_pLastTargetBar) == 0x1f0, "CDockingManager::m_pLastTargetBar");
static_assert(offsetof(CDockingManager, m_pLastMultiMiniFrame) == 0x1f8, "CDockingManager::m_pLastMultiMiniFrame");
static_assert(offsetof(CDockingManager, m_clkLastTime) == 0x200, "CDockingManager::m_clkLastTime");
static_assert(offsetof(CDockingManager, m_statusLast) == 0x204, "CDockingManager::m_statusLast");
static_assert(offsetof(CDockingManager, m_bIsPrintPreviewMode) == 0x208, "CDockingManager::m_bIsPrintPreviewMode");
static_assert(offsetof(CDockingManager, m_lstBarsHiddenInPreview) == 0x210, "CDockingManager::m_lstBarsHiddenInPreview");
static_assert(offsetof(CDockingManager, m_pActiveSlidingWnd) == 0x248, "CDockingManager::m_pActiveSlidingWnd");
static_assert(offsetof(CDockingManager, m_bAdjustingBarLayout) == 0x250, "CDockingManager::m_bAdjustingBarLayout");
static_assert(offsetof(CDockingManager, m_bRecalcLayout) == 0x254, "CDockingManager::m_bRecalcLayout");
static_assert(offsetof(CDockingManager, m_bDisableSetDockState) == 0x258, "CDockingManager::m_bDisableSetDockState");
static_assert(offsetof(CDockingManager, m_bDisableRestoreDockState) == 0x25c, "CDockingManager::m_bDisableRestoreDockState");
static_assert(offsetof(CDockingManager, m_lstBarsHiddenOnDeactivate) == 0x260, "CDockingManager::m_lstBarsHiddenOnDeactivate");
static_assert(offsetof(CDockingManager, m_lstBarsHiddenForOLE) == 0x298, "CDockingManager::m_lstBarsHiddenForOLE");
static_assert(offsetof(CDockingManager, m_lstHiddenMDITabbedBars) == 0x2d0, "CDockingManager::m_lstHiddenMDITabbedBars");
static_assert(offsetof(CDockingManager, m_pSDManager) == 0x308, "CDockingManager::m_pSDManager");
static_assert(offsetof(CDockingManager, m_mapControlBarsInMenu) == 0x310, "CDockingManager::m_mapControlBarsInMenu");
static_assert(offsetof(CDockingManager, m_bControlBarsMenuIsShown) == 0x348, "CDockingManager::m_bControlBarsMenuIsShown");
static_assert(offsetof(CDockingManager, m_bControlBarsContextMenu) == 0x34c, "CDockingManager::m_bControlBarsContextMenu");
static_assert(offsetof(CDockingManager, m_bControlBarsContextMenuToolbarsOnly) == 0x350, "CDockingManager::m_bControlBarsContextMenuToolbarsOnly");
static_assert(offsetof(CDockingManager, m_bHiddenForOLE) == 0x354, "CDockingManager::m_bHiddenForOLE");
static_assert(offsetof(CDockingManager, m_uiCustomizeCmd) == 0x358, "CDockingManager::m_uiCustomizeCmd");
static_assert(offsetof(CDockingManager, m_strCustomizeText) == 0x360, "CDockingManager::m_strCustomizeText");
static_assert(sizeof(CDockablePane) == 0x4e0, "CDockablePane retail sizeof");
static_assert(offsetof(CDockablePane, m_rectCloseButton) == 0x3f8, "CDockablePane::m_rectCloseButton");
static_assert(offsetof(CDockablePane, m_bPrepareToFloat) == 0x408, "CDockablePane::m_bPrepareToFloat");
static_assert(offsetof(CDockablePane, m_bReadyToFloat) == 0x409, "CDockablePane::m_bReadyToFloat");
static_assert(offsetof(CDockablePane, m_cyGripper) == 0x40c, "CDockablePane::m_cyGripper");
static_assert(offsetof(CDockablePane, m_nLastPercent) == 0x410, "CDockablePane::m_nLastPercent");
static_assert(offsetof(CDockablePane, m_nBorderSize) == 0x414, "CDockablePane::m_nBorderSize");
static_assert(offsetof(CDockablePane, m_bHasGripper) == 0x418, "CDockablePane::m_bHasGripper");
static_assert(offsetof(CDockablePane, m_bActive) == 0x41c, "CDockablePane::m_bActive");
static_assert(offsetof(CDockablePane, m_bEnableAutoHideAll) == 0x420, "CDockablePane::m_bEnableAutoHideAll");
static_assert(offsetof(CDockablePane, m_dwSCBStyle) == 0x424, "CDockablePane::m_dwSCBStyle");
static_assert(offsetof(CDockablePane, m_rectRedraw) == 0x428, "CDockablePane::m_rectRedraw");
static_assert(offsetof(CDockablePane, m_bPinState) == 0x438, "CDockablePane::m_bPinState");
static_assert(offsetof(CDockablePane, m_nAutoHideConditionTimerID) == 0x440, "CDockablePane::m_nAutoHideConditionTimerID");
static_assert(offsetof(CDockablePane, m_nSlideTimer) == 0x448, "CDockablePane::m_nSlideTimer");
static_assert(offsetof(CDockablePane, m_nSlideStep) == 0x450, "CDockablePane::m_nSlideStep");
static_assert(offsetof(CDockablePane, m_nSlideDelta) == 0x454, "CDockablePane::m_nSlideDelta");
static_assert(offsetof(CDockablePane, m_rectRestored) == 0x458, "CDockablePane::m_rectRestored");
static_assert(offsetof(CDockablePane, m_bIsSliding) == 0x468, "CDockablePane::m_bIsSliding");
static_assert(offsetof(CDockablePane, m_bIsResizing) == 0x46c, "CDockablePane::m_bIsResizing");
static_assert(offsetof(CDockablePane, m_bIsHiding) == 0x470, "CDockablePane::m_bIsHiding");
static_assert(offsetof(CDockablePane, m_ahSlideMode) == 0x474, "CDockablePane::m_ahSlideMode");
static_assert(offsetof(CDockablePane, m_pAutoHideButton) == 0x478, "CDockablePane::m_pAutoHideButton");
static_assert(offsetof(CDockablePane, m_pAutoHideBar) == 0x480, "CDockablePane::m_pAutoHideBar");
static_assert(offsetof(CDockablePane, m_arrButtons) == 0x488, "CDockablePane::m_arrButtons");
static_assert(offsetof(CDockablePane, m_pTabbedControlBarRTC) == 0x4b0, "CDockablePane::m_pTabbedControlBarRTC");
static_assert(offsetof(CDockablePane, m_pToolTip) == 0x4b8, "CDockablePane::m_pToolTip");
static_assert(offsetof(CDockablePane, m_hDefaultSlider) == 0x4c0, "CDockablePane::m_hDefaultSlider");
static_assert(offsetof(CDockablePane, m_hRestoredDefaultSlider) == 0x4c8, "CDockablePane::m_hRestoredDefaultSlider");
static_assert(offsetof(CDockablePane, m_nHot) == 0x4d0, "CDockablePane::m_nHot");
static_assert(offsetof(CDockablePane, m_nHit) == 0x4d4, "CDockablePane::m_nHit");
static_assert(offsetof(CDockablePane, m_bCaptionButtonsCaptured) == 0x4d8, "CDockablePane::m_bCaptionButtonsCaptured");
static_assert(sizeof(CWinAppEx) == 0x1c8, "CWinAppEx retail sizeof");
static_assert(offsetof(CWinAppEx, m_bLoadUserToolbars) == 0x178, "CWinAppEx::m_bLoadUserToolbars");
static_assert(offsetof(CWinAppEx, m_bExitingFullScreenMode) == 0x17c, "CWinAppEx::m_bExitingFullScreenMode");
static_assert(offsetof(CWinAppEx, m_strRegSection) == 0x180, "CWinAppEx::m_strRegSection");
static_assert(offsetof(CWinAppEx, m_bKeyboardManagerAutocreated) == 0x188, "CWinAppEx::m_bKeyboardManagerAutocreated");
static_assert(offsetof(CWinAppEx, m_bContextMenuManagerAutocreated) == 0x18c, "CWinAppEx::m_bContextMenuManagerAutocreated");
static_assert(offsetof(CWinAppEx, m_bMouseManagerAutocreated) == 0x190, "CWinAppEx::m_bMouseManagerAutocreated");
static_assert(offsetof(CWinAppEx, m_bUserToolsManagerAutoCreated) == 0x194, "CWinAppEx::m_bUserToolsManagerAutoCreated");
static_assert(offsetof(CWinAppEx, m_bTearOffManagerAutoCreated) == 0x198, "CWinAppEx::m_bTearOffManagerAutoCreated");
static_assert(offsetof(CWinAppEx, m_bShellManagerAutocreated) == 0x19c, "CWinAppEx::m_bShellManagerAutocreated");
static_assert(offsetof(CWinAppEx, m_bTooltipManagerAutocreated) == 0x1a0, "CWinAppEx::m_bTooltipManagerAutocreated");
static_assert(offsetof(CWinAppEx, m_bForceDockStateLoad) == 0x1a4, "CWinAppEx::m_bForceDockStateLoad");
static_assert(offsetof(CWinAppEx, m_bLoadSaveFrameBarsOnly) == 0x1a8, "CWinAppEx::m_bLoadSaveFrameBarsOnly");
static_assert(offsetof(CWinAppEx, m_bSaveState) == 0x1ac, "CWinAppEx::m_bSaveState");
static_assert(offsetof(CWinAppEx, m_bForceImageReset) == 0x1b0, "CWinAppEx::m_bForceImageReset");
static_assert(offsetof(CWinAppEx, m_bLoadWindowPlacement) == 0x1b4, "CWinAppEx::m_bLoadWindowPlacement");
static_assert(offsetof(CWinAppEx, m_bDeferShowOnFirstWindowPlacementLoad) == 0x1b8, "CWinAppEx::m_bDeferShowOnFirstWindowPlacementLoad");
static_assert(offsetof(CWinAppEx, m_bResourceSmartUpdate) == 0x1bc, "CWinAppEx::m_bResourceSmartUpdate");
static_assert(offsetof(CWinAppEx, m_iSavedVersionMajor) == 0x1c0, "CWinAppEx::m_iSavedVersionMajor");
static_assert(offsetof(CWinAppEx, m_iSavedVersionMinor) == 0x1c4, "CWinAppEx::m_iSavedVersionMinor");
static_assert(sizeof(CContextMenuManager) == 0xc0, "CContextMenuManager retail sizeof");
static_assert(offsetof(CContextMenuManager, m_Menus) == 0x8, "CContextMenuManager::m_Menus");
static_assert(offsetof(CContextMenuManager, m_MenuNames) == 0x40, "CContextMenuManager::m_MenuNames");
static_assert(offsetof(CContextMenuManager, m_MenuOriginalItems) == 0x78, "CContextMenuManager::m_MenuOriginalItems");
static_assert(offsetof(CContextMenuManager, m_nLastCommandID) == 0xb0, "CContextMenuManager::m_nLastCommandID");
static_assert(offsetof(CContextMenuManager, m_bTrackMode) == 0xb4, "CContextMenuManager::m_bTrackMode");
static_assert(offsetof(CContextMenuManager, m_bDontCloseActiveMenu) == 0xb8, "CContextMenuManager::m_bDontCloseActiveMenu");
static_assert(sizeof(CKeyboardManager) == 0x8, "CKeyboardManager retail sizeof");
static_assert(sizeof(CUserToolsManager) == 0x70, "CUserToolsManager retail sizeof");
static_assert(offsetof(CUserToolsManager, m_lstUserTools) == 0x8, "CUserToolsManager::m_lstUserTools");
static_assert(offsetof(CUserToolsManager, m_uiCmdToolsDummy) == 0x40, "CUserToolsManager::m_uiCmdToolsDummy");
static_assert(offsetof(CUserToolsManager, m_uiCmdFirst) == 0x44, "CUserToolsManager::m_uiCmdFirst");
static_assert(offsetof(CUserToolsManager, m_uiCmdLast) == 0x48, "CUserToolsManager::m_uiCmdLast");
static_assert(offsetof(CUserToolsManager, m_pToolRTC) == 0x50, "CUserToolsManager::m_pToolRTC");
static_assert(offsetof(CUserToolsManager, m_strFilter) == 0x58, "CUserToolsManager::m_strFilter");
static_assert(offsetof(CUserToolsManager, m_strDefExt) == 0x60, "CUserToolsManager::m_strDefExt");
static_assert(offsetof(CUserToolsManager, m_uiArgumentsMenuID) == 0x68, "CUserToolsManager::m_uiArgumentsMenuID");
static_assert(offsetof(CUserToolsManager, m_uiInitialDirMenuID) == 0x6c, "CUserToolsManager::m_uiInitialDirMenuID");
static_assert(sizeof(CFrameImpl) == 0x190, "CFrameImpl retail sizeof");
static_assert(offsetof(CFrameImpl, m_uiUserToolbarFirst) == 0x8, "CFrameImpl::m_uiUserToolbarFirst");
static_assert(offsetof(CFrameImpl, m_uiUserToolbarLast) == 0xc, "CFrameImpl::m_uiUserToolbarLast");
static_assert(offsetof(CFrameImpl, m_nIDDefaultResource) == 0x10, "CFrameImpl::m_nIDDefaultResource");
static_assert(offsetof(CFrameImpl, m_nHotSysButton) == 0x14, "CFrameImpl::m_nHotSysButton");
static_assert(offsetof(CFrameImpl, m_nHitSysButton) == 0x18, "CFrameImpl::m_nHitSysButton");
static_assert(offsetof(CFrameImpl, m_uiControlbarsMenuEntryID) == 0x1c, "CFrameImpl::m_uiControlbarsMenuEntryID");
static_assert(offsetof(CFrameImpl, m_bCaptured) == 0x20, "CFrameImpl::m_bCaptured");
static_assert(offsetof(CFrameImpl, m_bIsWindowRgn) == 0x24, "CFrameImpl::m_bIsWindowRgn");
static_assert(offsetof(CFrameImpl, m_bHasBorder) == 0x28, "CFrameImpl::m_bHasBorder");
static_assert(offsetof(CFrameImpl, m_bIsMDIChildFrame) == 0x2c, "CFrameImpl::m_bIsMDIChildFrame");
static_assert(offsetof(CFrameImpl, m_bIsOleInPlaceActive) == 0x30, "CFrameImpl::m_bIsOleInPlaceActive");
static_assert(offsetof(CFrameImpl, m_bHadCaption) == 0x34, "CFrameImpl::m_bHadCaption");
static_assert(offsetof(CFrameImpl, m_bLoadDockState) == 0x38, "CFrameImpl::m_bLoadDockState");
static_assert(offsetof(CFrameImpl, m_bViewMenuShowsToolbarsOnly) == 0x3c, "CFrameImpl::m_bViewMenuShowsToolbarsOnly");
static_assert(offsetof(CFrameImpl, m_bWindowPosChanging) == 0x40, "CFrameImpl::m_bWindowPosChanging");
static_assert(offsetof(CFrameImpl, m_hDefaultMenu) == 0x48, "CFrameImpl::m_hDefaultMenu");
static_assert(offsetof(CFrameImpl, m_rectRedraw) == 0x50, "CFrameImpl::m_rectRedraw");
static_assert(offsetof(CFrameImpl, m_listUserDefinedToolbars) == 0x60, "CFrameImpl::m_listUserDefinedToolbars");
static_assert(offsetof(CFrameImpl, m_listTearOffToolbars) == 0x98, "CFrameImpl::m_listTearOffToolbars");
static_assert(offsetof(CFrameImpl, m_lstCaptionSysButtons) == 0xd0, "CFrameImpl::m_lstCaptionSysButtons");
static_assert(offsetof(CFrameImpl, m_strControlBarRegEntry) == 0x108, "CFrameImpl::m_strControlBarRegEntry");
static_assert(offsetof(CFrameImpl, m_pMenuBar) == 0x110, "CFrameImpl::m_pMenuBar");
static_assert(offsetof(CFrameImpl, m_pFrame) == 0x118, "CFrameImpl::m_pFrame");
static_assert(offsetof(CFrameImpl, m_pDockManager) == 0x120, "CFrameImpl::m_pDockManager");
static_assert(offsetof(CFrameImpl, m_FullScreenMgr) == 0x128, "CFrameImpl::m_FullScreenMgr");
static_assert(offsetof(CFrameImpl, m_pCustomUserToolBarRTC) == 0x178, "CFrameImpl::m_pCustomUserToolBarRTC");
static_assert(offsetof(CFrameImpl, m_pRibbonBar) == 0x180, "CFrameImpl::m_pRibbonBar");
static_assert(offsetof(CFrameImpl, m_pRibbonStatusBar) == 0x188, "CFrameImpl::m_pRibbonStatusBar");
static_assert(sizeof(CMFCMenuBar) == 0x13c0, "CMFCMenuBar retail sizeof");
static_assert(offsetof(CMFCMenuBar, m_bAutoDocMenus) == 0x1350, "CMFCMenuBar::m_bAutoDocMenus");
static_assert(offsetof(CMFCMenuBar, m_bClearHashOnClose) == 0x1354, "CMFCMenuBar::m_bClearHashOnClose");
static_assert(offsetof(CMFCMenuBar, m_pParentWnd) == 0x1358, "CMFCMenuBar::m_pParentWnd");
static_assert(offsetof(CMFCMenuBar, m_hMenu) == 0x1360, "CMFCMenuBar::m_hMenu");
static_assert(offsetof(CMFCMenuBar, m_hDefaultMenu) == 0x1368, "CMFCMenuBar::m_hDefaultMenu");
static_assert(offsetof(CMFCMenuBar, m_hSysMenu) == 0x1370, "CMFCMenuBar::m_hSysMenu");
static_assert(offsetof(CMFCMenuBar, m_hSysIcon) == 0x1378, "CMFCMenuBar::m_hSysIcon");
static_assert(offsetof(CMFCMenuBar, m_uiDefMenuResId) == 0x1380, "CMFCMenuBar::m_uiDefMenuResId");
static_assert(offsetof(CMFCMenuBar, m_nHelpComboID) == 0x1384, "CMFCMenuBar::m_nHelpComboID");
static_assert(offsetof(CMFCMenuBar, m_nSystemButtonsNum) == 0x1388, "CMFCMenuBar::m_nSystemButtonsNum");
static_assert(offsetof(CMFCMenuBar, m_nSystemButtonsNumSaved) == 0x138c, "CMFCMenuBar::m_nSystemButtonsNumSaved");
static_assert(offsetof(CMFCMenuBar, m_nHelpComboWidth) == 0x1390, "CMFCMenuBar::m_nHelpComboWidth");
static_assert(offsetof(CMFCMenuBar, m_bMaximizeMode) == 0x1394, "CMFCMenuBar::m_bMaximizeMode");
static_assert(offsetof(CMFCMenuBar, m_bHaveButtons) == 0x1398, "CMFCMenuBar::m_bHaveButtons");
static_assert(offsetof(CMFCMenuBar, m_bForceDownArrows) == 0x139c, "CMFCMenuBar::m_bForceDownArrows");
static_assert(offsetof(CMFCMenuBar, m_szSystemButton) == 0x13a0, "CMFCMenuBar::m_szSystemButton");
static_assert(offsetof(CMFCMenuBar, m_strHelpComboPrompt) == 0x13a8, "CMFCMenuBar::m_strHelpComboPrompt");
static_assert(offsetof(CMFCMenuBar, m_pMenuPage) == 0x13b0, "CMFCMenuBar::m_pMenuPage");
static_assert(offsetof(CMFCMenuBar, m_pMenuButtonRTC) == 0x13b8, "CMFCMenuBar::m_pMenuButtonRTC");
static_assert(sizeof(CMFCPopupMenuBar) == 0x1420, "CMFCPopupMenuBar retail sizeof");
static_assert(offsetof(CMFCPopupMenuBar, m_bDisableSideBarInXPMode) == 0x1350, "CMFCPopupMenuBar::m_bDisableSideBarInXPMode");
static_assert(offsetof(CMFCPopupMenuBar, m_pRelatedToolbar) == 0x1358, "CMFCPopupMenuBar::m_pRelatedToolbar");
static_assert(offsetof(CMFCPopupMenuBar, m_uiDefaultMenuCmdId) == 0x1360, "CMFCPopupMenuBar::m_uiDefaultMenuCmdId");
static_assert(offsetof(CMFCPopupMenuBar, m_iOffset) == 0x1364, "CMFCPopupMenuBar::m_iOffset");
static_assert(offsetof(CMFCPopupMenuBar, m_xSeparatorOffsetLeft) == 0x1368, "CMFCPopupMenuBar::m_xSeparatorOffsetLeft");
static_assert(offsetof(CMFCPopupMenuBar, m_xSeparatorOffsetRight) == 0x136c, "CMFCPopupMenuBar::m_xSeparatorOffsetRight");
static_assert(offsetof(CMFCPopupMenuBar, m_iMaxWidth) == 0x1370, "CMFCPopupMenuBar::m_iMaxWidth");
static_assert(offsetof(CMFCPopupMenuBar, m_iMinWidth) == 0x1374, "CMFCPopupMenuBar::m_iMinWidth");
static_assert(offsetof(CMFCPopupMenuBar, m_bFirstClick) == 0x1378, "CMFCPopupMenuBar::m_bFirstClick");
static_assert(offsetof(CMFCPopupMenuBar, m_bFirstMove) == 0x137c, "CMFCPopupMenuBar::m_bFirstMove");
static_assert(offsetof(CMFCPopupMenuBar, m_bAreAllCommandsShown) == 0x1380, "CMFCPopupMenuBar::m_bAreAllCommandsShown");
static_assert(offsetof(CMFCPopupMenuBar, m_bInCommand) == 0x1384, "CMFCPopupMenuBar::m_bInCommand");
static_assert(offsetof(CMFCPopupMenuBar, m_bTrackMode) == 0x1388, "CMFCPopupMenuBar::m_bTrackMode");
static_assert(offsetof(CMFCPopupMenuBar, m_bIsClickOutsideItem) == 0x138c, "CMFCPopupMenuBar::m_bIsClickOutsideItem");
static_assert(offsetof(CMFCPopupMenuBar, m_bPaletteMode) == 0x1390, "CMFCPopupMenuBar::m_bPaletteMode");
static_assert(offsetof(CMFCPopupMenuBar, m_bPaletteRows) == 0x1394, "CMFCPopupMenuBar::m_bPaletteRows");
static_assert(offsetof(CMFCPopupMenuBar, m_bDropDownListMode) == 0x1398, "CMFCPopupMenuBar::m_bDropDownListMode");
static_assert(offsetof(CMFCPopupMenuBar, m_nDropDownPageSize) == 0x139c, "CMFCPopupMenuBar::m_nDropDownPageSize");
static_assert(offsetof(CMFCPopupMenuBar, m_bInScrollMode) == 0x13a0, "CMFCPopupMenuBar::m_bInScrollMode");
static_assert(offsetof(CMFCPopupMenuBar, m_bResizeTracking) == 0x13a4, "CMFCPopupMenuBar::m_bResizeTracking");
static_assert(offsetof(CMFCPopupMenuBar, m_ptCursor) == 0x13a8, "CMFCPopupMenuBar::m_ptCursor");
static_assert(offsetof(CMFCPopupMenuBar, m_arColumns) == 0x13b0, "CMFCPopupMenuBar::m_arColumns");
static_assert(offsetof(CMFCPopupMenuBar, m_pDelayedPopupMenuButton) == 0x13d8, "CMFCPopupMenuBar::m_pDelayedPopupMenuButton");
static_assert(offsetof(CMFCPopupMenuBar, m_pDelayedClosePopupMenuButton) == 0x13e0, "CMFCPopupMenuBar::m_pDelayedClosePopupMenuButton");
static_assert(offsetof(CMFCPopupMenuBar, m_HiddenItemsAccel) == 0x13e8, "CMFCPopupMenuBar::m_HiddenItemsAccel");
static_assert(sizeof(CMFCPopupMenu) == 0x19c8, "CMFCPopupMenu retail sizeof");
static_assert(offsetof(CMFCPopupMenu, m_bAutoDestroyParent) == 0x1f0, "CMFCPopupMenu::m_bAutoDestroyParent");
static_assert(offsetof(CMFCPopupMenu, m_pMessageWnd) == 0x1f8, "CMFCPopupMenu::m_pMessageWnd");
static_assert(offsetof(CMFCPopupMenu, m_ptLocation) == 0x200, "CMFCPopupMenu::m_ptLocation");
static_assert(offsetof(CMFCPopupMenu, m_ptLocationInitial) == 0x208, "CMFCPopupMenu::m_ptLocationInitial");
static_assert(offsetof(CMFCPopupMenu, m_FinalSize) == 0x210, "CMFCPopupMenu::m_FinalSize");
static_assert(offsetof(CMFCPopupMenu, m_strCaption) == 0x218, "CMFCPopupMenu::m_strCaption");
static_assert(offsetof(CMFCPopupMenu, m_pMenuCustomizationPage) == 0x220, "CMFCPopupMenu::m_pMenuCustomizationPage");
static_assert(offsetof(CMFCPopupMenu, m_pParentBtn) == 0x228, "CMFCPopupMenu::m_pParentBtn");
static_assert(offsetof(CMFCPopupMenu, m_wndMenuBar) == 0x230, "CMFCPopupMenu::m_wndMenuBar");
static_assert(offsetof(CMFCPopupMenu, m_DropDirection) == 0x1650, "CMFCPopupMenu::m_DropDirection");
static_assert(offsetof(CMFCPopupMenu, m_hMenu) == 0x1658, "CMFCPopupMenu::m_hMenu");
static_assert(offsetof(CMFCPopupMenu, m_bAutoDestroy) == 0x1660, "CMFCPopupMenu::m_bAutoDestroy");
static_assert(offsetof(CMFCPopupMenu, m_bTrackMode) == 0x1664, "CMFCPopupMenu::m_bTrackMode");
static_assert(offsetof(CMFCPopupMenu, m_bHasBeenResized) == 0x1668, "CMFCPopupMenu::m_bHasBeenResized");
static_assert(offsetof(CMFCPopupMenu, m_bRightAlign) == 0x166c, "CMFCPopupMenu::m_bRightAlign");
static_assert(offsetof(CMFCPopupMenu, m_bShown) == 0x1670, "CMFCPopupMenu::m_bShown");
static_assert(offsetof(CMFCPopupMenu, m_bTobeDstroyed) == 0x1674, "CMFCPopupMenu::m_bTobeDstroyed");
static_assert(offsetof(CMFCPopupMenu, m_nMenuBarHeight) == 0x1678, "CMFCPopupMenu::m_nMenuBarHeight");
static_assert(offsetof(CMFCPopupMenu, m_iMaxWidth) == 0x167c, "CMFCPopupMenu::m_iMaxWidth");
static_assert(offsetof(CMFCPopupMenu, m_iLogoWidth) == 0x1680, "CMFCPopupMenu::m_iLogoWidth");
static_assert(offsetof(CMFCPopupMenu, m_nLastCommandID) == 0x1684, "CMFCPopupMenu::m_nLastCommandID");
static_assert(offsetof(CMFCPopupMenu, m_nLogoLocation) == 0x1688, "CMFCPopupMenu::m_nLogoLocation");
static_assert(offsetof(CMFCPopupMenu, m_AnimSize) == 0x168c, "CMFCPopupMenu::m_AnimSize");
static_assert(offsetof(CMFCPopupMenu, m_bIsAnimRight) == 0x1694, "CMFCPopupMenu::m_bIsAnimRight");
static_assert(offsetof(CMFCPopupMenu, m_bIsAnimDown) == 0x1698, "CMFCPopupMenu::m_bIsAnimDown");
static_assert(offsetof(CMFCPopupMenu, m_bAnimationIsDone) == 0x169c, "CMFCPopupMenu::m_bAnimationIsDone");
static_assert(offsetof(CMFCPopupMenu, m_bDisableAnimation) == 0x16a0, "CMFCPopupMenu::m_bDisableAnimation");
static_assert(offsetof(CMFCPopupMenu, m_bScrollable) == 0x16a4, "CMFCPopupMenu::m_bScrollable");
static_assert(offsetof(CMFCPopupMenu, m_bShowScrollBar) == 0x16a8, "CMFCPopupMenu::m_bShowScrollBar");
static_assert(offsetof(CMFCPopupMenu, m_rectScrollUp) == 0x16ac, "CMFCPopupMenu::m_rectScrollUp");
static_assert(offsetof(CMFCPopupMenu, m_rectScrollDn) == 0x16bc, "CMFCPopupMenu::m_rectScrollDn");
static_assert(offsetof(CMFCPopupMenu, m_iScrollMode) == 0x16cc, "CMFCPopupMenu::m_iScrollMode");
static_assert(offsetof(CMFCPopupMenu, m_iScrollBtnHeight) == 0x16d0, "CMFCPopupMenu::m_iScrollBtnHeight");
static_assert(offsetof(CMFCPopupMenu, m_nMaxHeight) == 0x16d4, "CMFCPopupMenu::m_nMaxHeight");
static_assert(offsetof(CMFCPopupMenu, m_iFadePercent) == 0x16d8, "CMFCPopupMenu::m_iFadePercent");
static_assert(offsetof(CMFCPopupMenu, m_wndScrollBarVert) == 0x16e0, "CMFCPopupMenu::m_wndScrollBarVert");
static_assert(offsetof(CMFCPopupMenu, m_bmpScreenSrc) == 0x17c8, "CMFCPopupMenu::m_bmpScreenSrc");
static_assert(offsetof(CMFCPopupMenu, m_bmpScreenDst) == 0x17d8, "CMFCPopupMenu::m_bmpScreenDst");
static_assert(offsetof(CMFCPopupMenu, m_bmpScreenTmp) == 0x17e8, "CMFCPopupMenu::m_bmpScreenTmp");
static_assert(offsetof(CMFCPopupMenu, m_cFadeSrcBits) == 0x17f8, "CMFCPopupMenu::m_cFadeSrcBits");
static_assert(offsetof(CMFCPopupMenu, m_cFadeDstBits) == 0x1800, "CMFCPopupMenu::m_cFadeDstBits");
static_assert(offsetof(CMFCPopupMenu, m_cFadeTmpBits) == 0x1808, "CMFCPopupMenu::m_cFadeTmpBits");
static_assert(offsetof(CMFCPopupMenu, m_iShadowSize) == 0x1810, "CMFCPopupMenu::m_iShadowSize");
static_assert(offsetof(CMFCPopupMenu, m_bmpShadowRight) == 0x1818, "CMFCPopupMenu::m_bmpShadowRight");
static_assert(offsetof(CMFCPopupMenu, m_bmpShadowBottom) == 0x1828, "CMFCPopupMenu::m_bmpShadowBottom");
static_assert(offsetof(CMFCPopupMenu, m_pWndShadow) == 0x1838, "CMFCPopupMenu::m_pWndShadow");
static_assert(offsetof(CMFCPopupMenu, m_bTearOffTracking) == 0x1840, "CMFCPopupMenu::m_bTearOffTracking");
static_assert(offsetof(CMFCPopupMenu, m_bIsTearOffCaptionActive) == 0x1844, "CMFCPopupMenu::m_bIsTearOffCaptionActive");
static_assert(offsetof(CMFCPopupMenu, m_rectTearOffCaption) == 0x1848, "CMFCPopupMenu::m_rectTearOffCaption");
static_assert(offsetof(CMFCPopupMenu, m_wndToolTip) == 0x1858, "CMFCPopupMenu::m_wndToolTip");
static_assert(offsetof(CMFCPopupMenu, m_bResizeTracking) == 0x1978, "CMFCPopupMenu::m_bResizeTracking");
static_assert(offsetof(CMFCPopupMenu, m_bWasResized) == 0x197c, "CMFCPopupMenu::m_bWasResized");
static_assert(offsetof(CMFCPopupMenu, m_bIsResizeBarOnTop) == 0x1980, "CMFCPopupMenu::m_bIsResizeBarOnTop");
static_assert(offsetof(CMFCPopupMenu, m_bIsResizable) == 0x1984, "CMFCPopupMenu::m_bIsResizable");
static_assert(offsetof(CMFCPopupMenu, m_sizeMinResize) == 0x1988, "CMFCPopupMenu::m_sizeMinResize");
static_assert(offsetof(CMFCPopupMenu, m_sizeCurrent) == 0x1990, "CMFCPopupMenu::m_sizeCurrent");
static_assert(offsetof(CMFCPopupMenu, m_rectResize) == 0x1998, "CMFCPopupMenu::m_rectResize");
static_assert(offsetof(CMFCPopupMenu, m_bQuickCusomize) == 0x19a8, "CMFCPopupMenu::m_bQuickCusomize");
static_assert(offsetof(CMFCPopupMenu, m_bEscClose) == 0x19ac, "CMFCPopupMenu::m_bEscClose");
static_assert(offsetof(CMFCPopupMenu, m_QuickType) == 0x19b0, "CMFCPopupMenu::m_QuickType");
static_assert(offsetof(CMFCPopupMenu, m_pParentRibbonElement) == 0x19b8, "CMFCPopupMenu::m_pParentRibbonElement");
static_assert(offsetof(CMFCPopupMenu, m_hwndConnectedFloaty) == 0x19c0, "CMFCPopupMenu::m_hwndConnectedFloaty");
static_assert(sizeof(CMFCToolBarMenuButtonsButton) == 0x90, "CMFCToolBarMenuButtonsButton retail sizeof");
static_assert(offsetof(CMFCToolBarMenuButtonsButton, m_uiSystemCommand) == 0x88, "CMFCToolBarMenuButtonsButton::m_uiSystemCommand");
static_assert(sizeof(CGlobalUtils) == 0x10, "CGlobalUtils retail sizeof");
static_assert(offsetof(CGlobalUtils, m_bDialogApp) == 0x8, "CGlobalUtils::m_bDialogApp");
static_assert(offsetof(CGlobalUtils, m_bIsDragging) == 0xc, "CGlobalUtils::m_bIsDragging");

namespace openmfc::detail {
extern CContextMenuManager* g_pContextMenuManager;
extern CTooltipManager* g_pTooltipManager;
}

static_assert(sizeof(CShellManager) == 0x18 && offsetof(CShellManager, m_pMalloc) == 8 && offsetof(CShellManager, m_lpszInitialPath) == 0x10, "CShellManager retail ABI");
