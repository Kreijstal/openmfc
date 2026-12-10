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
class CMFCRibbonSeparator;
class CMFCRibbonCaptionButton;
class CMFCRibbonButtonsGroup;
class CMFCRibbonLabel;
class CMFCRibbonGallery;
class CMFCRibbonEdit;
class CMFCRibbonCheckBox;
class CMFCRibbonProgressBar;
class CMFCRibbonSlider;
class CMFCRibbonStatusBarPane;
class CMFCRibbonTab;
class CMFCRibbonContextCaption;
class CMFCRibbonComboBox;
class CMFCRibbonFontComboBox;
class CMFCRibbonColorButton;
class CMFCRibbonGalleryIcon;
class CMFCRibbonUndoButton;
class CMFCRibbonLinkCtrl;
class CMFCRibbonApplicationButton;
class CMFCRibbonQuickAccessToolBar;
class CMFCRibbonPanelMenuBar;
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
    virtual unsigned long OnDrawPaneCaption(CDC* pDC, CDockablePane* pBar, int n1, CRect rectCaption, int n2);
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

    // The retail prefix through m_ahSlideMode fits in the existing 0x80-byte
    // tail. The explicit alignment keeps this storage on the native eight-byte
    // boundary at +0x3f8. The byte array is retained
    // only as a source-compatibility view for the old constructor's memset; the
    // primary model is the named POD field struct. Later retail members live
    // in the pThis-keyed docking_state::PaneCoreState, not in a grown object.
    union alignas(8) {
        struct {
            RECT m_rectCloseButton;             // +0x3f8, ctor entry 0x3fe60 (mfc140u)
            bool m_bPrepareToFloat;             // +0x408, ctor entry 0x3fe60 (mfc140u)
            bool m_bReadyToFloat;               // +0x409, ctor entry 0x3fe60 (mfc140u)
            BYTE _dockablepane_pad40a[2];        // +0x40a
            int m_cyGripper;                     // +0x40c, ctor entry 0x3fe60 (mfc140u)
            int m_nLastPercent;                  // +0x410, ctor entry 0x3fe60 (mfc140u)
            int m_nBorderSize;                   // +0x414, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bHasGripper;                  // +0x418, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bActive;                     // +0x41c, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bEnableAutoHideAll;           // +0x420, ctor entry 0x3fe60 (mfc140u)
            DWORD m_dwSCBStyle;                  // +0x424, ctor entry 0x3fe60 (mfc140u)
            RECT m_rectRedraw;                   // +0x428, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bPinState;                   // +0x438, ctor entry 0x3fe60 (mfc140u)
            BYTE _dockablepane_pad43c[4];        // +0x43c
            UINT_PTR m_nAutoHideConditionTimerID;// +0x440, ctor entry 0x3fe60 (mfc140u)
            UINT_PTR m_nSlideTimer;              // +0x448, ctor entry 0x3fe60 (mfc140u)
            int m_nSlideStep;                    // +0x450, ctor entry 0x3fe60 (mfc140u)
            int m_nSlideDelta;                   // +0x454, ctor entry 0x3fe60 (mfc140u)
            RECT m_rectRestored;                 // +0x458, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bIsSliding;                  // +0x468, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bIsResizing;                 // +0x46c, ctor entry 0x3fe60 (mfc140u)
            BOOL m_bIsHiding;                   // +0x470, ctor entry 0x3fe60 (mfc140u)
            UINT m_ahSlideMode;                  // +0x474, ctor entry 0x3fe60 (mfc140u)
        };
        char _dockablepane_padding[0x80];
    };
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

protected:
    char _mfcmenubar_padding[96];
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
class CMFCBaseAccessibleObject : public CObject {
public:
    CMFCBaseAccessibleObject();
    ~CMFCBaseAccessibleObject() override;
    long m_dwRef;
    IUnknown* m_pOuterUnknown;
    DWORD_PTR m_xInnerUnknown;
    DWORD_PTR m_xDispatch;
    BOOL m_bResultExpected;
    DWORD_PTR m_xConnPtContainer;
    void* m_pModuleState;
    CAccessibilityData m_AccData;
    void* m_xAccessible;
};
static_assert(sizeof(CMFCBaseAccessibleObject) == 0xa0, "retail accessible base");
static_assert(offsetof(CMFCBaseAccessibleObject, m_AccData) == 0x40, "retail accessibility data");
static_assert(offsetof(CMFCBaseAccessibleObject, m_xAccessible) == 0x98, "retail IAccessible part");

class CMFCRibbonBaseElement : public CMFCBaseAccessibleObject {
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

public:
    CString m_strText{}; // 0xa0
    CString m_strKeys{}; // 0xa8
    CString m_strMenuKeys{}; // 0xb0
    CString m_strToolTip{}; // 0xb8
    CString m_strDescription{}; // 0xc0
    CRect m_rect{}; // 0xc8
    CMFCRibbonBar * m_pRibbonBar{}; // 0xd8
    CMFCRibbonCategory * m_pParent{}; // 0xe0
    CMFCRibbonBaseElement * m_pOriginal{}; // 0xe8
    CMFCRibbonButtonsGroup * m_pParentGroup{}; // 0xf0
    CMFCRibbonPanelMenuBar * m_pParentMenu{}; // 0xf8
    int m_Location{}; // 0x100
    CMFCPopupMenu * m_pPopupMenu{}; // 0x108
    DWORD_PTR m_dwData{}; // 0x110
    UINT m_nID{}; // 0x118
    int m_nRow{}; // 0x11c
    int m_nImageOffset{}; // 0x120
    BOOL m_bTextAlwaysOnRight{}; // 0x124
    BOOL m_bDontNotify{}; // 0x128
    BOOL m_bCompactMode{}; // 0x12c
    BOOL m_bIntermediateMode{}; // 0x130
    BOOL m_bFloatyMode{}; // 0x134
    BOOL m_bQuickAccessMode{}; // 0x138
    BOOL m_bIsHighlighted{}; // 0x13c
    BOOL m_bIsFocused{}; // 0x140
    BOOL m_bIsPressed{}; // 0x144
    BOOL m_bIsDisabled{}; // 0x148
    BOOL m_bIsChecked{}; // 0x14c
    BOOL m_bIsRadio{}; // 0x150
    BOOL m_bIsDroppedDown{}; // 0x154
    BOOL m_bShowGroupBorder{}; // 0x158
    BOOL m_bIsVisible{}; // 0x15c
    BOOL m_bIsDefaultMenuLook{}; // 0x160
    BOOL m_bIsAlwaysLarge{}; // 0x164
    BOOL m_bDrawDefaultIcon{}; // 0x168
    BOOL m_bIsOnPaletteTop{}; // 0x16c
    BOOL m_bOnBeforeShowItemMenuIsSent{}; // 0x170
    BOOL m_bEnableUpdateTooltipInfo{}; // 0x174
    BOOL m_bEnableTooltipInfoShortcut{}; // 0x178
    BOOL m_bIsTabElement{}; // 0x17c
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

    void SetText(const wchar_t* text);
    int GetImageIndex(BOOL large) const { return large ? m_nLargeImageIndex : m_nSmallImageIndex; }
    void SetImageIndex(int index, BOOL large);
    HICON GetIcon(BOOL large = TRUE) const { return large ? m_hIcon : m_hIconSmall; }
    BOOL IsLargeImage() const;
    void SetAlwaysLargeImage(BOOL large = TRUE) { m_bIsAlwaysLarge = large; }
    virtual BOOL IsDrawTooltipImage() const { return TRUE; }
    CSize GetImageSize(RibbonImageType type) const override;
    void DrawImage(CDC* dc, RibbonImageType type, CRect bounds) override;

public:
    CSize m_sizeTextRight{}; // 0x180
    CSize m_sizeTextBottom{}; // 0x188
    CSize m_szMargin{}; // 0x190
    CRect m_rectMenu{}; // 0x198
    CRect m_rectCommand{}; // 0x1a8
    int m_nSmallImageIndex{}; // 0x1b8
    int m_nLargeImageIndex{}; // 0x1bc
    int m_nMenuArrowMargin{}; // 0x1c0
    int m_nWindowsMenuItems{}; // 0x1c4
    int m_nWrapIndex{}; // 0x1c8
    HMENU m_hMenu{}; // 0x1d0
    HICON m_hIcon{}; // 0x1d8
    HICON m_hIconSmall{}; // 0x1e0
    BOOL m_bRightAlignMenu{}; // 0x1e8
    BOOL m_bIsDefaultCommand{}; // 0x1ec
    BOOL m_bAutodestroyMenu{}; // 0x1f0
    BOOL m_bMenuOnBottom{}; // 0x1f4
    BOOL m_bIsMenuHighlighted{}; // 0x1f8
    BOOL m_bIsCommandHighlighted{}; // 0x1fc
    BOOL m_bAutoDestroyIcon{}; // 0x200
    BOOL m_bAlphaBlendIcon{}; // 0x204
    BOOL m_bForceDrawBorder{}; // 0x208
    BOOL m_bToBeClosed{}; // 0x20c
    BOOL m_bAlwaysShowDescription{}; // 0x210
    BOOL m_bIsLargeImage{}; // 0x214
    BOOL m_bCreatedFromMenu{}; // 0x218
    BOOL m_bIsWindowsMenu{}; // 0x21c
    CArray<int, int> m_arWordIndexes{}; // 0x220
    CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> m_arSubItems{}; // 0x248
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
    unsigned char m_unmodelledCategoryToKeys[0x150]{}; // keys at retail +0x180
    CString m_strKeys;
    unsigned char m_unmodelledCategoryToRibbonBar[0x5d8]{};
    CMFCRibbonBar* m_parentRibbonBar = nullptr; // retail +0x760
    char _ribboncategory_padding[24]{};
};

struct OpenMfcCategoryParentLayout : CMFCRibbonCategory {
    using CMFCRibbonCategory::m_strKeys;
    using CMFCRibbonCategory::m_parentRibbonBar;
};
static_assert(offsetof(OpenMfcCategoryParentLayout,m_strKeys)==0x180,"retail category keys");
static_assert(offsetof(OpenMfcCategoryParentLayout,m_parentRibbonBar)==0x760,"retail category parent ribbon bar");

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
class CMFCPopupMenu : public CMiniFrameWnd {
    DECLARE_DYNAMIC(CMFCPopupMenu)
public:
    CMFCPopupMenu();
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

protected:
    char _mfcpopupmenu_padding[64];
};

//=============================================================================
// CMFCPopupMenuBar - Toolbar hosted inside popup menus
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

protected:
    char _mfcpopupmenubar_padding[96];
};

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
    char _tabbedPaneBaseTail[0x68]{};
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

protected:
    char _usertoolsmanager_padding[32];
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

protected:
    // OpenMFC's compact field remains at +0x08 for existing users. Retail
    // m_pParentWnd is +0x1b0; manager lists/preview state beyond this allocation
    // are kept in the pThis-keyed DockingManagerState side table.
    CFrameWnd* m_pParentWnd;
    char _dockingmanager_padding[128];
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

protected:
    CMFCVisualManager* m_pVisualManager;
    CDockingManager* m_pDockingManager;
    char _framewndex_padding[128];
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

protected:
    CMFCVisualManager* m_pVisualManager;
    char _mdiframewndex_padding[128];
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
    char _mdichildwndex_padding[64];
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

class CMFCToolBarMenuButtonsButton : public CMFCToolBarMenuButton {
    DECLARE_DYNAMIC(CMFCToolBarMenuButtonsButton)
public:
    CMFCToolBarMenuButtonsButton();
    explicit CMFCToolBarMenuButtonsButton(UINT uiSystemCommand);
    virtual ~CMFCToolBarMenuButtonsButton();
    BOOL CanBeStored() const override { return FALSE; }

    UINT m_uiSystemCommand;
    char _padButtons[32];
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

protected:
    char _contextmenumanager_padding[64];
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

protected:
    char _keyboardmanager_padding[64];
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

protected:
    char _globalutils_padding[32];
};

class CShellManager {
public:
    CShellManager() = default;
    virtual ~CShellManager() = default;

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

protected:
    CContextMenuManager* m_pContextMenuManager;
    CKeyboardManager* m_pKeyboardManager;
    CTooltipManager* m_pTooltipManager;
    CString m_strRegSection;
    int m_nDataVersion;
    char _winappex_padding[96];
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

class CMFCRibbonButtonsGroup : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonButtonsGroup) public: CMFCRibbonButtonsGroup(); virtual ~CMFCRibbonButtonsGroup();
    CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> m_arButtons{}; // 0x180
    CMFCToolBarImages m_Images{}; // 0x1a8
    CMFCToolBarImages m_HotImages{}; // 0x340
    CMFCToolBarImages m_DisabledImages{}; // 0x4d8
 };
class CMFCRibbonCaptionButton : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonCaptionButton) public: CMFCRibbonCaptionButton(); virtual ~CMFCRibbonCaptionButton();
    HWND m_hwndMDIChild{}; // 0x270
 };
class CMFCRibbonCategoryScroll : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonCategoryScroll) public: CMFCRibbonCategoryScroll(); virtual ~CMFCRibbonCategoryScroll(); char _pad[32]; };
class CMFCRibbonTab : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonTab) public: CMFCRibbonTab(); virtual ~CMFCRibbonTab();
    int m_Color{}; // 0x180
    BOOL m_bIsTruncated{}; // 0x184
    int m_nFullWidth{}; // 0x188
 };
class CMFCRibbonContextCaption : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonContextCaption) public: CMFCRibbonContextCaption(); virtual ~CMFCRibbonContextCaption();
    int m_Color{}; // 0x270
    UINT m_uiID{}; // 0x274
    int m_nRightTabX{}; // 0x278
 };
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
class CMFCRibbonCheckBox : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonCheckBox) public: CMFCRibbonCheckBox(); CMFCRibbonCheckBox(UINT id, const wchar_t* text); virtual ~CMFCRibbonCheckBox();

 };
class CMFCRibbonEdit : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonEdit) public: CMFCRibbonEdit(); CMFCRibbonEdit(UINT nID, int width, const wchar_t* text, int image); virtual ~CMFCRibbonEdit();
    int m_nWidth{}; // 0x270
    int m_nWidthFloaty{}; // 0x274
    int m_nMin{}; // 0x278
    int m_nMax{}; // 0x27c
    int m_nAlign{}; // 0x280
    int m_nLabelImageWidth{}; // 0x284
    BOOL m_bHasDropDownList{}; // 0x288
    BOOL m_bHasSpinButtons{}; // 0x28c
    BOOL m_bIsEditFocused{}; // 0x290
    BOOL m_bNotifyCommand{}; // 0x294
    CString m_strEdit{}; // 0x298
    CWnd* m_pWndEdit{}; // 0x2a0
    CWnd* m_pWndSpin{}; // 0x2a8
 };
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
    int GetCurSel() const { return m_iSelIndex; }
    int FindItem(const wchar_t* text) const;
    BOOL SelectItem(int index);
    BOOL SelectItem(DWORD_PTR data);
    BOOL SelectItem(const wchar_t* text);
    BOOL DeleteItem(int index);
    void RemoveAllItems();
    CString GetEditText() const { return m_strEdit; }
    void SetEditText(const wchar_t* text);
    void SyncEditText();
    void SetID(UINT id);
    void SetDropDownHeight(int height) { m_nDropDownHeight = height; }

    void SetRect(CRect rect);
    CRect GetRect() const { return m_rect; }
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

    CStringList m_lstItems; // 0x2b0
    CList<unsigned long long, unsigned long long> m_lstItemData{}; // 0x2e8
    int m_iSelIndex{}; // 0x320
    int m_nDropDownHeight{}; // 0x324
    BOOL m_bHasEditBox{}; // 0x328
    BOOL m_bResizeDropDownList{}; // 0x32c

protected:
    void ReleaseItemValue(DWORD_PTR value);
    DWORD_PTR CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const;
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
    int m_nFontType{}; // 0x330
    BYTE m_nCharSet{}; // 0x334
    BYTE m_nPitchAndFamily{}; // 0x335
    CImageList m_Images{}; // 0x338

public:
    void ReleaseFontItem(DWORD_PTR value);
    DWORD_PTR CopyFontItem(const CMFCRibbonComboBox& source, DWORD_PTR value) const;
};

class CMFCRibbonGallery : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonGallery) public: CMFCRibbonGallery(); CMFCRibbonGallery(UINT id, const wchar_t* text, int smallImage, int largeImage, UINT palette, int width); CMFCRibbonGallery(UINT id,const wchar_t* text,int smallImage,int largeImage,CSize iconSize,int count,BOOL defaultStyle); virtual ~CMFCRibbonGallery();
    CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> m_arIcons{}; // 0x270
    CStringArray m_arGroupNames{}; // 0x298
    CArray<int, int> m_arGroupLen{}; // 0x2c0
    CMFCToolBarImages m_imagesPalette{}; // 0x2e8
    CStringArray m_arToolTips{}; // 0x480
    UINT m_nPaletteID{}; // 0x4a8
    int m_nImagesInRow{}; // 0x4ac
    int m_nPanelColumns{}; // 0x4b0
    int m_nImagesInColumn{}; // 0x4b4
    int m_nScrollOffset{}; // 0x4b8
    int m_nScrollTotal{}; // 0x4bc
    int m_nSelected{}; // 0x4c0
    int m_nIconsInRow{}; // 0x4c4
    int m_nIcons{}; // 0x4c8
    BOOL m_bIsButtonMode{}; // 0x4cc
    BOOL m_bNotifyPaletteID{}; // 0x4d0
    BOOL m_bSmallIcons{}; // 0x4d4
    BOOL m_bEnableMenuResize{}; // 0x4d8
    BOOL m_bMenuResizeVertical{}; // 0x4dc
    BOOL m_bIsOwnerDraw{}; // 0x4e0
    BOOL m_bDefaultButtonStyle{}; // 0x4e4
    BOOL m_bMenuSideBar{}; // 0x4e8
    BOOL m_bIsCollapsed{}; // 0x4ec
    BOOL m_bResetColumns{}; // 0x4f0
 };
class CMFCRibbonLabel : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonLabel) public: CMFCRibbonLabel(); CMFCRibbonLabel(const wchar_t* text, int multiline); virtual ~CMFCRibbonLabel();

 };
class CMFCRibbonMainPanel : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonMainPanel) public: CMFCRibbonMainPanel(); virtual ~CMFCRibbonMainPanel(); char _pad[32]; };
class CMFCRibbonProgressBar : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonProgressBar) public: CMFCRibbonProgressBar(); CMFCRibbonProgressBar(UINT id, int width, int height); virtual ~CMFCRibbonProgressBar(); void SetRange(int nMin, int nMax); void SetPos(int nPos, int bRedraw); void SetInfiniteMode(int bSet); virtual void OnDraw(CDC* pDC); virtual CSize GetRegularSize(CDC* pDC) const; virtual void CopyFrom(const CMFCRibbonBaseElement& src); virtual void OnDrawOnList(CDC* pDC, const CString& strText, int nTextOffset, CRect rect, int bIsHighlighted, int bIsDisabled); virtual int SetACCData(CWnd* pParentWnd, CAccessibilityData& data); public: void CommonInit();
    int m_nMin{}; // 0x180
    int m_nMax{}; // 0x184
    int m_nPos{}; // 0x188
    int m_nWidth{}; // 0x18c
    int m_nHeight{}; // 0x190
    BOOL m_bInfiniteMode{}; // 0x194
 };
class CMFCRibbonSeparator : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonSeparator) public: CMFCRibbonSeparator(); CMFCRibbonSeparator(int horiz); virtual ~CMFCRibbonSeparator();
    BOOL m_bIsHoriz{}; // 0x180
 };
class CMFCRibbonSlider : public CMFCRibbonBaseElement { DECLARE_DYNAMIC(CMFCRibbonSlider) public: CMFCRibbonSlider(); CMFCRibbonSlider(UINT id, int width); virtual ~CMFCRibbonSlider();
    int m_nMin{}; // 0x180
    int m_nMax{}; // 0x184
    int m_nPos{}; // 0x188
    int m_nZoomIncrement{}; // 0x18c
    int m_nWidth{}; // 0x190
    int m_nHighlighted{}; // 0x194
    int m_nPressed{}; // 0x198
    BOOL m_bZoomButtons{}; // 0x19c
    CRect m_rectZoomOut{}; // 0x1a0
    CRect m_rectZoomIn{}; // 0x1b0
    CRect m_rectSlider{}; // 0x1c0
    CRect m_rectThumb{}; // 0x1d0
 };
class CMFCRibbonStatusBar : public CBasePane { DECLARE_DYNAMIC(CMFCRibbonStatusBar) public: CMFCRibbonStatusBar(); virtual ~CMFCRibbonStatusBar(); char _pad[64]; };
class CMFCRibbonStatusBarPane : public CMFCRibbonButton { DECLARE_DYNAMIC(CMFCRibbonStatusBarPane) public: CMFCRibbonStatusBarPane(); virtual ~CMFCRibbonStatusBarPane();
    BOOL m_bIsStatic{}; // 0x270
    BOOL m_bIsExtended{}; // 0x274
    BOOL m_bIsTextTruncated{}; // 0x278
    int m_nTextAlign{}; // 0x27c
    int m_nAnimationIndex{}; // 0x280
    UINT m_nAnimTimerID{}; // 0x284
    UINT m_nAnimationDuration{}; // 0x288
    DWORD m_dwAnimationStartTime{}; // 0x28c
    CString m_strAlmostLargeText{}; // 0x290
    CMFCToolBarImages m_AnimImages{}; // 0x298
 };
class CMFCRibbonColorButton : public CMFCRibbonGallery {
public:
    CMFCRibbonColorButton();
    ~CMFCRibbonColorButton() override;
    COLORREF m_Color{}; // 0x4f8
    COLORREF m_ColorHighlighted{}; // 0x4fc
    COLORREF m_ColorAutomatic{}; // 0x500
    CArray<unsigned long, unsigned long> m_Colors{}; // 0x508
    CArray<unsigned long, unsigned long> m_DocumentColors{}; // 0x530
    CArray<long long, long long> m_arContColumnsRanges{}; // 0x558
    BOOL m_bIsAutomaticButton{}; // 0x580
    BOOL m_bIsAutomaticButtonOnTop{}; // 0x584
    BOOL m_bIsAutomaticButtonBorder{}; // 0x588
    BOOL m_bIsOtherButton{}; // 0x58c
    BOOL m_bHasGroups{}; // 0x590
    BOOL m_bSimpleButtonLook{}; // 0x594
    CString m_strAutomaticButtonLabel{}; // 0x598
    CString m_strAutomaticButtonToolTip{}; // 0x5a0
    CString m_strOtherButtonLabel{}; // 0x5a8
    CString m_strOtherButtonToolTip{}; // 0x5b0
    CString m_strDocumentColorsLabel{}; // 0x5b8
    CMFCRibbonButton * m_pOtherButton{}; // 0x5c0
    CMFCRibbonButton * m_pAutoButton{}; // 0x5c8
    CSize m_sizeBox{}; // 0x5d0
};

class CMFCRibbonGalleryIcon : public CMFCRibbonButton {
public:
    CMFCRibbonGalleryIcon();
    ~CMFCRibbonGalleryIcon() override;
    CMFCRibbonGallery * m_pOwner{}; // 0x270
    int m_nIndex{}; // 0x278
    BOOL m_bIsFirstInRow{}; // 0x27c
    BOOL m_bIsLastInRow{}; // 0x280
    BOOL m_bIsFirstInColumn{}; // 0x284
    BOOL m_bIsLastInColumn{}; // 0x288
};

class CMFCRibbonUndoButton : public CMFCRibbonGallery {
public:
    CMFCRibbonUndoButton();
    CMFCRibbonUndoButton(UINT id,const wchar_t* text,int smallImage,int largeImage);
    CMFCRibbonUndoButton(UINT id,const wchar_t* text,HICON icon);
    ~CMFCRibbonUndoButton() override;
    int m_nActionNumber{}; // 0x4f8
    CSize m_sizeMaxText{}; // 0x4fc
    CString m_strCancel{}; // 0x508
    CString m_strUndoOne{}; // 0x510
    CString m_strUndoFmt{}; // 0x518
    CStringArray m_arLabels{}; // 0x520
};

class CMFCRibbonLinkCtrl : public CMFCRibbonButton {
public:
    CMFCRibbonLinkCtrl();
    ~CMFCRibbonLinkCtrl() override;
    CString m_strLink{}; // 0x270
};

class CMFCRibbonApplicationButton : public CMFCRibbonButton {
public:
    CMFCRibbonApplicationButton();
    ~CMFCRibbonApplicationButton() override;
    CMFCToolBarImages m_Image{}; // 0x270
    CMFCToolBarImages m_ImageWindows7{}; // 0x408
};

class CMFCRibbonQuickAccessToolBar : public CMFCRibbonButtonsGroup {
public:
    CMFCRibbonQuickAccessToolBar();
    ~CMFCRibbonQuickAccessToolBar() override;
    struct { CArray<UINT, UINT> m_arCommands; CArray<BOOL, BOOL> m_arVisible; } m_DefaultState;
    CRect m_rectCommands{}; // 0x6c0
};

static_assert(offsetof(CMFCRibbonBaseElement, m_strText) == 0xa0, "CMFCRibbonBaseElement::m_strText");
static_assert(offsetof(CMFCRibbonBaseElement, m_strKeys) == 0xa8, "CMFCRibbonBaseElement::m_strKeys");
static_assert(offsetof(CMFCRibbonBaseElement, m_strMenuKeys) == 0xb0, "CMFCRibbonBaseElement::m_strMenuKeys");
static_assert(offsetof(CMFCRibbonBaseElement, m_strToolTip) == 0xb8, "CMFCRibbonBaseElement::m_strToolTip");
static_assert(offsetof(CMFCRibbonBaseElement, m_strDescription) == 0xc0, "CMFCRibbonBaseElement::m_strDescription");
static_assert(offsetof(CMFCRibbonBaseElement, m_rect) == 0xc8, "CMFCRibbonBaseElement::m_rect");
static_assert(offsetof(CMFCRibbonBaseElement, m_pRibbonBar) == 0xd8, "CMFCRibbonBaseElement::m_pRibbonBar");
static_assert(offsetof(CMFCRibbonBaseElement, m_pParent) == 0xe0, "CMFCRibbonBaseElement::m_pParent");
static_assert(offsetof(CMFCRibbonBaseElement, m_pOriginal) == 0xe8, "CMFCRibbonBaseElement::m_pOriginal");
static_assert(offsetof(CMFCRibbonBaseElement, m_pParentGroup) == 0xf0, "CMFCRibbonBaseElement::m_pParentGroup");
static_assert(offsetof(CMFCRibbonBaseElement, m_pParentMenu) == 0xf8, "CMFCRibbonBaseElement::m_pParentMenu");
static_assert(offsetof(CMFCRibbonBaseElement, m_Location) == 0x100, "CMFCRibbonBaseElement::m_Location");
static_assert(offsetof(CMFCRibbonBaseElement, m_pPopupMenu) == 0x108, "CMFCRibbonBaseElement::m_pPopupMenu");
static_assert(offsetof(CMFCRibbonBaseElement, m_dwData) == 0x110, "CMFCRibbonBaseElement::m_dwData");
static_assert(offsetof(CMFCRibbonBaseElement, m_nID) == 0x118, "CMFCRibbonBaseElement::m_nID");
static_assert(offsetof(CMFCRibbonBaseElement, m_nRow) == 0x11c, "CMFCRibbonBaseElement::m_nRow");
static_assert(offsetof(CMFCRibbonBaseElement, m_nImageOffset) == 0x120, "CMFCRibbonBaseElement::m_nImageOffset");
static_assert(offsetof(CMFCRibbonBaseElement, m_bTextAlwaysOnRight) == 0x124, "CMFCRibbonBaseElement::m_bTextAlwaysOnRight");
static_assert(offsetof(CMFCRibbonBaseElement, m_bDontNotify) == 0x128, "CMFCRibbonBaseElement::m_bDontNotify");
static_assert(offsetof(CMFCRibbonBaseElement, m_bCompactMode) == 0x12c, "CMFCRibbonBaseElement::m_bCompactMode");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIntermediateMode) == 0x130, "CMFCRibbonBaseElement::m_bIntermediateMode");
static_assert(offsetof(CMFCRibbonBaseElement, m_bFloatyMode) == 0x134, "CMFCRibbonBaseElement::m_bFloatyMode");
static_assert(offsetof(CMFCRibbonBaseElement, m_bQuickAccessMode) == 0x138, "CMFCRibbonBaseElement::m_bQuickAccessMode");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsHighlighted) == 0x13c, "CMFCRibbonBaseElement::m_bIsHighlighted");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsFocused) == 0x140, "CMFCRibbonBaseElement::m_bIsFocused");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsPressed) == 0x144, "CMFCRibbonBaseElement::m_bIsPressed");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsDisabled) == 0x148, "CMFCRibbonBaseElement::m_bIsDisabled");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsChecked) == 0x14c, "CMFCRibbonBaseElement::m_bIsChecked");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsRadio) == 0x150, "CMFCRibbonBaseElement::m_bIsRadio");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsDroppedDown) == 0x154, "CMFCRibbonBaseElement::m_bIsDroppedDown");
static_assert(offsetof(CMFCRibbonBaseElement, m_bShowGroupBorder) == 0x158, "CMFCRibbonBaseElement::m_bShowGroupBorder");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsVisible) == 0x15c, "CMFCRibbonBaseElement::m_bIsVisible");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsDefaultMenuLook) == 0x160, "CMFCRibbonBaseElement::m_bIsDefaultMenuLook");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsAlwaysLarge) == 0x164, "CMFCRibbonBaseElement::m_bIsAlwaysLarge");
static_assert(offsetof(CMFCRibbonBaseElement, m_bDrawDefaultIcon) == 0x168, "CMFCRibbonBaseElement::m_bDrawDefaultIcon");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsOnPaletteTop) == 0x16c, "CMFCRibbonBaseElement::m_bIsOnPaletteTop");
static_assert(offsetof(CMFCRibbonBaseElement, m_bOnBeforeShowItemMenuIsSent) == 0x170, "CMFCRibbonBaseElement::m_bOnBeforeShowItemMenuIsSent");
static_assert(offsetof(CMFCRibbonBaseElement, m_bEnableUpdateTooltipInfo) == 0x174, "CMFCRibbonBaseElement::m_bEnableUpdateTooltipInfo");
static_assert(offsetof(CMFCRibbonBaseElement, m_bEnableTooltipInfoShortcut) == 0x178, "CMFCRibbonBaseElement::m_bEnableTooltipInfoShortcut");
static_assert(offsetof(CMFCRibbonBaseElement, m_bIsTabElement) == 0x17c, "CMFCRibbonBaseElement::m_bIsTabElement");
static_assert(offsetof(CMFCRibbonButton, m_sizeTextRight) == 0x180, "CMFCRibbonButton::m_sizeTextRight");
static_assert(offsetof(CMFCRibbonButton, m_sizeTextBottom) == 0x188, "CMFCRibbonButton::m_sizeTextBottom");
static_assert(offsetof(CMFCRibbonButton, m_szMargin) == 0x190, "CMFCRibbonButton::m_szMargin");
static_assert(offsetof(CMFCRibbonButton, m_rectMenu) == 0x198, "CMFCRibbonButton::m_rectMenu");
static_assert(offsetof(CMFCRibbonButton, m_rectCommand) == 0x1a8, "CMFCRibbonButton::m_rectCommand");
static_assert(offsetof(CMFCRibbonButton, m_nSmallImageIndex) == 0x1b8, "CMFCRibbonButton::m_nSmallImageIndex");
static_assert(offsetof(CMFCRibbonButton, m_nLargeImageIndex) == 0x1bc, "CMFCRibbonButton::m_nLargeImageIndex");
static_assert(offsetof(CMFCRibbonButton, m_nMenuArrowMargin) == 0x1c0, "CMFCRibbonButton::m_nMenuArrowMargin");
static_assert(offsetof(CMFCRibbonButton, m_nWindowsMenuItems) == 0x1c4, "CMFCRibbonButton::m_nWindowsMenuItems");
static_assert(offsetof(CMFCRibbonButton, m_nWrapIndex) == 0x1c8, "CMFCRibbonButton::m_nWrapIndex");
static_assert(offsetof(CMFCRibbonButton, m_hMenu) == 0x1d0, "CMFCRibbonButton::m_hMenu");
static_assert(offsetof(CMFCRibbonButton, m_hIcon) == 0x1d8, "CMFCRibbonButton::m_hIcon");
static_assert(offsetof(CMFCRibbonButton, m_hIconSmall) == 0x1e0, "CMFCRibbonButton::m_hIconSmall");
static_assert(offsetof(CMFCRibbonButton, m_bRightAlignMenu) == 0x1e8, "CMFCRibbonButton::m_bRightAlignMenu");
static_assert(offsetof(CMFCRibbonButton, m_bIsDefaultCommand) == 0x1ec, "CMFCRibbonButton::m_bIsDefaultCommand");
static_assert(offsetof(CMFCRibbonButton, m_bAutodestroyMenu) == 0x1f0, "CMFCRibbonButton::m_bAutodestroyMenu");
static_assert(offsetof(CMFCRibbonButton, m_bMenuOnBottom) == 0x1f4, "CMFCRibbonButton::m_bMenuOnBottom");
static_assert(offsetof(CMFCRibbonButton, m_bIsMenuHighlighted) == 0x1f8, "CMFCRibbonButton::m_bIsMenuHighlighted");
static_assert(offsetof(CMFCRibbonButton, m_bIsCommandHighlighted) == 0x1fc, "CMFCRibbonButton::m_bIsCommandHighlighted");
static_assert(offsetof(CMFCRibbonButton, m_bAutoDestroyIcon) == 0x200, "CMFCRibbonButton::m_bAutoDestroyIcon");
static_assert(offsetof(CMFCRibbonButton, m_bAlphaBlendIcon) == 0x204, "CMFCRibbonButton::m_bAlphaBlendIcon");
static_assert(offsetof(CMFCRibbonButton, m_bForceDrawBorder) == 0x208, "CMFCRibbonButton::m_bForceDrawBorder");
static_assert(offsetof(CMFCRibbonButton, m_bToBeClosed) == 0x20c, "CMFCRibbonButton::m_bToBeClosed");
static_assert(offsetof(CMFCRibbonButton, m_bAlwaysShowDescription) == 0x210, "CMFCRibbonButton::m_bAlwaysShowDescription");
static_assert(offsetof(CMFCRibbonButton, m_bIsLargeImage) == 0x214, "CMFCRibbonButton::m_bIsLargeImage");
static_assert(offsetof(CMFCRibbonButton, m_bCreatedFromMenu) == 0x218, "CMFCRibbonButton::m_bCreatedFromMenu");
static_assert(offsetof(CMFCRibbonButton, m_bIsWindowsMenu) == 0x21c, "CMFCRibbonButton::m_bIsWindowsMenu");
static_assert(offsetof(CMFCRibbonButton, m_arWordIndexes) == 0x220, "CMFCRibbonButton::m_arWordIndexes");
static_assert(offsetof(CMFCRibbonButton, m_arSubItems) == 0x248, "CMFCRibbonButton::m_arSubItems");
static_assert(offsetof(CMFCRibbonSeparator, m_bIsHoriz) == 0x180, "CMFCRibbonSeparator::m_bIsHoriz");
static_assert(offsetof(CMFCRibbonCaptionButton, m_hwndMDIChild) == 0x270, "CMFCRibbonCaptionButton::m_hwndMDIChild");
static_assert(offsetof(CMFCRibbonButtonsGroup, m_arButtons) == 0x180, "CMFCRibbonButtonsGroup::m_arButtons");
static_assert(offsetof(CMFCRibbonButtonsGroup, m_Images) == 0x1a8, "CMFCRibbonButtonsGroup::m_Images");
static_assert(offsetof(CMFCRibbonButtonsGroup, m_HotImages) == 0x340, "CMFCRibbonButtonsGroup::m_HotImages");
static_assert(offsetof(CMFCRibbonButtonsGroup, m_DisabledImages) == 0x4d8, "CMFCRibbonButtonsGroup::m_DisabledImages");
static_assert(offsetof(CMFCRibbonGallery, m_arIcons) == 0x270, "CMFCRibbonGallery::m_arIcons");
static_assert(offsetof(CMFCRibbonGallery, m_arGroupNames) == 0x298, "CMFCRibbonGallery::m_arGroupNames");
static_assert(offsetof(CMFCRibbonGallery, m_arGroupLen) == 0x2c0, "CMFCRibbonGallery::m_arGroupLen");
static_assert(offsetof(CMFCRibbonGallery, m_imagesPalette) == 0x2e8, "CMFCRibbonGallery::m_imagesPalette");
static_assert(offsetof(CMFCRibbonGallery, m_arToolTips) == 0x480, "CMFCRibbonGallery::m_arToolTips");
static_assert(offsetof(CMFCRibbonGallery, m_nPaletteID) == 0x4a8, "CMFCRibbonGallery::m_nPaletteID");
static_assert(offsetof(CMFCRibbonGallery, m_nImagesInRow) == 0x4ac, "CMFCRibbonGallery::m_nImagesInRow");
static_assert(offsetof(CMFCRibbonGallery, m_nPanelColumns) == 0x4b0, "CMFCRibbonGallery::m_nPanelColumns");
static_assert(offsetof(CMFCRibbonGallery, m_nImagesInColumn) == 0x4b4, "CMFCRibbonGallery::m_nImagesInColumn");
static_assert(offsetof(CMFCRibbonGallery, m_nScrollOffset) == 0x4b8, "CMFCRibbonGallery::m_nScrollOffset");
static_assert(offsetof(CMFCRibbonGallery, m_nScrollTotal) == 0x4bc, "CMFCRibbonGallery::m_nScrollTotal");
static_assert(offsetof(CMFCRibbonGallery, m_nSelected) == 0x4c0, "CMFCRibbonGallery::m_nSelected");
static_assert(offsetof(CMFCRibbonGallery, m_nIconsInRow) == 0x4c4, "CMFCRibbonGallery::m_nIconsInRow");
static_assert(offsetof(CMFCRibbonGallery, m_nIcons) == 0x4c8, "CMFCRibbonGallery::m_nIcons");
static_assert(offsetof(CMFCRibbonGallery, m_bIsButtonMode) == 0x4cc, "CMFCRibbonGallery::m_bIsButtonMode");
static_assert(offsetof(CMFCRibbonGallery, m_bNotifyPaletteID) == 0x4d0, "CMFCRibbonGallery::m_bNotifyPaletteID");
static_assert(offsetof(CMFCRibbonGallery, m_bSmallIcons) == 0x4d4, "CMFCRibbonGallery::m_bSmallIcons");
static_assert(offsetof(CMFCRibbonGallery, m_bEnableMenuResize) == 0x4d8, "CMFCRibbonGallery::m_bEnableMenuResize");
static_assert(offsetof(CMFCRibbonGallery, m_bMenuResizeVertical) == 0x4dc, "CMFCRibbonGallery::m_bMenuResizeVertical");
static_assert(offsetof(CMFCRibbonGallery, m_bIsOwnerDraw) == 0x4e0, "CMFCRibbonGallery::m_bIsOwnerDraw");
static_assert(offsetof(CMFCRibbonGallery, m_bDefaultButtonStyle) == 0x4e4, "CMFCRibbonGallery::m_bDefaultButtonStyle");
static_assert(offsetof(CMFCRibbonGallery, m_bMenuSideBar) == 0x4e8, "CMFCRibbonGallery::m_bMenuSideBar");
static_assert(offsetof(CMFCRibbonGallery, m_bIsCollapsed) == 0x4ec, "CMFCRibbonGallery::m_bIsCollapsed");
static_assert(offsetof(CMFCRibbonGallery, m_bResetColumns) == 0x4f0, "CMFCRibbonGallery::m_bResetColumns");
static_assert(offsetof(CMFCRibbonEdit, m_nWidth) == 0x270, "CMFCRibbonEdit::m_nWidth");
static_assert(offsetof(CMFCRibbonEdit, m_nWidthFloaty) == 0x274, "CMFCRibbonEdit::m_nWidthFloaty");
static_assert(offsetof(CMFCRibbonEdit, m_nMin) == 0x278, "CMFCRibbonEdit::m_nMin");
static_assert(offsetof(CMFCRibbonEdit, m_nMax) == 0x27c, "CMFCRibbonEdit::m_nMax");
static_assert(offsetof(CMFCRibbonEdit, m_nAlign) == 0x280, "CMFCRibbonEdit::m_nAlign");
static_assert(offsetof(CMFCRibbonEdit, m_nLabelImageWidth) == 0x284, "CMFCRibbonEdit::m_nLabelImageWidth");
static_assert(offsetof(CMFCRibbonEdit, m_bHasDropDownList) == 0x288, "CMFCRibbonEdit::m_bHasDropDownList");
static_assert(offsetof(CMFCRibbonEdit, m_bHasSpinButtons) == 0x28c, "CMFCRibbonEdit::m_bHasSpinButtons");
static_assert(offsetof(CMFCRibbonEdit, m_bIsEditFocused) == 0x290, "CMFCRibbonEdit::m_bIsEditFocused");
static_assert(offsetof(CMFCRibbonEdit, m_bNotifyCommand) == 0x294, "CMFCRibbonEdit::m_bNotifyCommand");
static_assert(offsetof(CMFCRibbonEdit, m_strEdit) == 0x298, "CMFCRibbonEdit::m_strEdit");
static_assert(offsetof(CMFCRibbonEdit, m_pWndEdit) == 0x2a0, "CMFCRibbonEdit::m_pWndEdit");
static_assert(offsetof(CMFCRibbonEdit, m_pWndSpin) == 0x2a8, "CMFCRibbonEdit::m_pWndSpin");
static_assert(offsetof(CMFCRibbonProgressBar, m_nMin) == 0x180, "CMFCRibbonProgressBar::m_nMin");
static_assert(offsetof(CMFCRibbonProgressBar, m_nMax) == 0x184, "CMFCRibbonProgressBar::m_nMax");
static_assert(offsetof(CMFCRibbonProgressBar, m_nPos) == 0x188, "CMFCRibbonProgressBar::m_nPos");
static_assert(offsetof(CMFCRibbonProgressBar, m_nWidth) == 0x18c, "CMFCRibbonProgressBar::m_nWidth");
static_assert(offsetof(CMFCRibbonProgressBar, m_nHeight) == 0x190, "CMFCRibbonProgressBar::m_nHeight");
static_assert(offsetof(CMFCRibbonProgressBar, m_bInfiniteMode) == 0x194, "CMFCRibbonProgressBar::m_bInfiniteMode");
static_assert(offsetof(CMFCRibbonSlider, m_nMin) == 0x180, "CMFCRibbonSlider::m_nMin");
static_assert(offsetof(CMFCRibbonSlider, m_nMax) == 0x184, "CMFCRibbonSlider::m_nMax");
static_assert(offsetof(CMFCRibbonSlider, m_nPos) == 0x188, "CMFCRibbonSlider::m_nPos");
static_assert(offsetof(CMFCRibbonSlider, m_nZoomIncrement) == 0x18c, "CMFCRibbonSlider::m_nZoomIncrement");
static_assert(offsetof(CMFCRibbonSlider, m_nWidth) == 0x190, "CMFCRibbonSlider::m_nWidth");
static_assert(offsetof(CMFCRibbonSlider, m_nHighlighted) == 0x194, "CMFCRibbonSlider::m_nHighlighted");
static_assert(offsetof(CMFCRibbonSlider, m_nPressed) == 0x198, "CMFCRibbonSlider::m_nPressed");
static_assert(offsetof(CMFCRibbonSlider, m_bZoomButtons) == 0x19c, "CMFCRibbonSlider::m_bZoomButtons");
static_assert(offsetof(CMFCRibbonSlider, m_rectZoomOut) == 0x1a0, "CMFCRibbonSlider::m_rectZoomOut");
static_assert(offsetof(CMFCRibbonSlider, m_rectZoomIn) == 0x1b0, "CMFCRibbonSlider::m_rectZoomIn");
static_assert(offsetof(CMFCRibbonSlider, m_rectSlider) == 0x1c0, "CMFCRibbonSlider::m_rectSlider");
static_assert(offsetof(CMFCRibbonSlider, m_rectThumb) == 0x1d0, "CMFCRibbonSlider::m_rectThumb");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_bIsStatic) == 0x270, "CMFCRibbonStatusBarPane::m_bIsStatic");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_bIsExtended) == 0x274, "CMFCRibbonStatusBarPane::m_bIsExtended");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_bIsTextTruncated) == 0x278, "CMFCRibbonStatusBarPane::m_bIsTextTruncated");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_nTextAlign) == 0x27c, "CMFCRibbonStatusBarPane::m_nTextAlign");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_nAnimationIndex) == 0x280, "CMFCRibbonStatusBarPane::m_nAnimationIndex");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_nAnimTimerID) == 0x284, "CMFCRibbonStatusBarPane::m_nAnimTimerID");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_nAnimationDuration) == 0x288, "CMFCRibbonStatusBarPane::m_nAnimationDuration");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_dwAnimationStartTime) == 0x28c, "CMFCRibbonStatusBarPane::m_dwAnimationStartTime");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_strAlmostLargeText) == 0x290, "CMFCRibbonStatusBarPane::m_strAlmostLargeText");
static_assert(offsetof(CMFCRibbonStatusBarPane, m_AnimImages) == 0x298, "CMFCRibbonStatusBarPane::m_AnimImages");
static_assert(offsetof(CMFCRibbonTab, m_Color) == 0x180, "CMFCRibbonTab::m_Color");
static_assert(offsetof(CMFCRibbonTab, m_bIsTruncated) == 0x184, "CMFCRibbonTab::m_bIsTruncated");
static_assert(offsetof(CMFCRibbonTab, m_nFullWidth) == 0x188, "CMFCRibbonTab::m_nFullWidth");
static_assert(offsetof(CMFCRibbonContextCaption, m_Color) == 0x270, "CMFCRibbonContextCaption::m_Color");
static_assert(offsetof(CMFCRibbonContextCaption, m_uiID) == 0x274, "CMFCRibbonContextCaption::m_uiID");
static_assert(offsetof(CMFCRibbonContextCaption, m_nRightTabX) == 0x278, "CMFCRibbonContextCaption::m_nRightTabX");
static_assert(offsetof(CMFCRibbonComboBox, m_lstItems) == 0x2b0, "CMFCRibbonComboBox::m_lstItems");
static_assert(offsetof(CMFCRibbonComboBox, m_lstItemData) == 0x2e8, "CMFCRibbonComboBox::m_lstItemData");
static_assert(offsetof(CMFCRibbonComboBox, m_iSelIndex) == 0x320, "CMFCRibbonComboBox::m_iSelIndex");
static_assert(offsetof(CMFCRibbonComboBox, m_nDropDownHeight) == 0x324, "CMFCRibbonComboBox::m_nDropDownHeight");
static_assert(offsetof(CMFCRibbonComboBox, m_bHasEditBox) == 0x328, "CMFCRibbonComboBox::m_bHasEditBox");
static_assert(offsetof(CMFCRibbonComboBox, m_bResizeDropDownList) == 0x32c, "CMFCRibbonComboBox::m_bResizeDropDownList");
static_assert(offsetof(CMFCRibbonFontComboBox, m_nFontType) == 0x330, "CMFCRibbonFontComboBox::m_nFontType");
static_assert(offsetof(CMFCRibbonFontComboBox, m_nCharSet) == 0x334, "CMFCRibbonFontComboBox::m_nCharSet");
static_assert(offsetof(CMFCRibbonFontComboBox, m_nPitchAndFamily) == 0x335, "CMFCRibbonFontComboBox::m_nPitchAndFamily");
static_assert(offsetof(CMFCRibbonFontComboBox, m_Images) == 0x338, "CMFCRibbonFontComboBox::m_Images");
static_assert(offsetof(CMFCRibbonColorButton, m_Color) == 0x4f8, "CMFCRibbonColorButton::m_Color");
static_assert(offsetof(CMFCRibbonColorButton, m_ColorHighlighted) == 0x4fc, "CMFCRibbonColorButton::m_ColorHighlighted");
static_assert(offsetof(CMFCRibbonColorButton, m_ColorAutomatic) == 0x500, "CMFCRibbonColorButton::m_ColorAutomatic");
static_assert(offsetof(CMFCRibbonColorButton, m_Colors) == 0x508, "CMFCRibbonColorButton::m_Colors");
static_assert(offsetof(CMFCRibbonColorButton, m_DocumentColors) == 0x530, "CMFCRibbonColorButton::m_DocumentColors");
static_assert(offsetof(CMFCRibbonColorButton, m_arContColumnsRanges) == 0x558, "CMFCRibbonColorButton::m_arContColumnsRanges");
static_assert(offsetof(CMFCRibbonColorButton, m_bIsAutomaticButton) == 0x580, "CMFCRibbonColorButton::m_bIsAutomaticButton");
static_assert(offsetof(CMFCRibbonColorButton, m_bIsAutomaticButtonOnTop) == 0x584, "CMFCRibbonColorButton::m_bIsAutomaticButtonOnTop");
static_assert(offsetof(CMFCRibbonColorButton, m_bIsAutomaticButtonBorder) == 0x588, "CMFCRibbonColorButton::m_bIsAutomaticButtonBorder");
static_assert(offsetof(CMFCRibbonColorButton, m_bIsOtherButton) == 0x58c, "CMFCRibbonColorButton::m_bIsOtherButton");
static_assert(offsetof(CMFCRibbonColorButton, m_bHasGroups) == 0x590, "CMFCRibbonColorButton::m_bHasGroups");
static_assert(offsetof(CMFCRibbonColorButton, m_bSimpleButtonLook) == 0x594, "CMFCRibbonColorButton::m_bSimpleButtonLook");
static_assert(offsetof(CMFCRibbonColorButton, m_strAutomaticButtonLabel) == 0x598, "CMFCRibbonColorButton::m_strAutomaticButtonLabel");
static_assert(offsetof(CMFCRibbonColorButton, m_strAutomaticButtonToolTip) == 0x5a0, "CMFCRibbonColorButton::m_strAutomaticButtonToolTip");
static_assert(offsetof(CMFCRibbonColorButton, m_strOtherButtonLabel) == 0x5a8, "CMFCRibbonColorButton::m_strOtherButtonLabel");
static_assert(offsetof(CMFCRibbonColorButton, m_strOtherButtonToolTip) == 0x5b0, "CMFCRibbonColorButton::m_strOtherButtonToolTip");
static_assert(offsetof(CMFCRibbonColorButton, m_strDocumentColorsLabel) == 0x5b8, "CMFCRibbonColorButton::m_strDocumentColorsLabel");
static_assert(offsetof(CMFCRibbonColorButton, m_pOtherButton) == 0x5c0, "CMFCRibbonColorButton::m_pOtherButton");
static_assert(offsetof(CMFCRibbonColorButton, m_pAutoButton) == 0x5c8, "CMFCRibbonColorButton::m_pAutoButton");
static_assert(offsetof(CMFCRibbonColorButton, m_sizeBox) == 0x5d0, "CMFCRibbonColorButton::m_sizeBox");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_pOwner) == 0x270, "CMFCRibbonGalleryIcon::m_pOwner");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_nIndex) == 0x278, "CMFCRibbonGalleryIcon::m_nIndex");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_bIsFirstInRow) == 0x27c, "CMFCRibbonGalleryIcon::m_bIsFirstInRow");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_bIsLastInRow) == 0x280, "CMFCRibbonGalleryIcon::m_bIsLastInRow");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_bIsFirstInColumn) == 0x284, "CMFCRibbonGalleryIcon::m_bIsFirstInColumn");
static_assert(offsetof(CMFCRibbonGalleryIcon, m_bIsLastInColumn) == 0x288, "CMFCRibbonGalleryIcon::m_bIsLastInColumn");
static_assert(offsetof(CMFCRibbonUndoButton, m_nActionNumber) == 0x4f8, "CMFCRibbonUndoButton::m_nActionNumber");
static_assert(offsetof(CMFCRibbonUndoButton, m_sizeMaxText) == 0x4fc, "CMFCRibbonUndoButton::m_sizeMaxText");
static_assert(offsetof(CMFCRibbonUndoButton, m_strCancel) == 0x508, "CMFCRibbonUndoButton::m_strCancel");
static_assert(offsetof(CMFCRibbonUndoButton, m_strUndoOne) == 0x510, "CMFCRibbonUndoButton::m_strUndoOne");
static_assert(offsetof(CMFCRibbonUndoButton, m_strUndoFmt) == 0x518, "CMFCRibbonUndoButton::m_strUndoFmt");
static_assert(offsetof(CMFCRibbonUndoButton, m_arLabels) == 0x520, "CMFCRibbonUndoButton::m_arLabels");
static_assert(offsetof(CMFCRibbonLinkCtrl, m_strLink) == 0x270, "CMFCRibbonLinkCtrl::m_strLink");
static_assert(offsetof(CMFCRibbonApplicationButton, m_Image) == 0x270, "CMFCRibbonApplicationButton::m_Image");
static_assert(offsetof(CMFCRibbonApplicationButton, m_ImageWindows7) == 0x408, "CMFCRibbonApplicationButton::m_ImageWindows7");
static_assert(offsetof(CMFCRibbonQuickAccessToolBar, m_DefaultState) == 0x670, "CMFCRibbonQuickAccessToolBar::m_DefaultState");
static_assert(offsetof(CMFCRibbonQuickAccessToolBar, m_rectCommands) == 0x6c0, "CMFCRibbonQuickAccessToolBar::m_rectCommands");
static_assert(sizeof(CMFCRibbonBaseElement) == 0x180, "retail CMFCRibbonBaseElement size");
static_assert(sizeof(CMFCRibbonSeparator) == 0x188, "retail CMFCRibbonSeparator size");
static_assert(sizeof(CMFCRibbonButton) == 0x270, "retail CMFCRibbonButton size");
static_assert(sizeof(CMFCRibbonCaptionButton) == 0x278, "retail CMFCRibbonCaptionButton size");
static_assert(sizeof(CMFCRibbonButtonsGroup) == 0x670, "retail CMFCRibbonButtonsGroup size");
static_assert(sizeof(CMFCRibbonLabel) == 0x270, "retail CMFCRibbonLabel size");
static_assert(sizeof(CMFCRibbonGallery) == 0x4f8, "retail CMFCRibbonGallery size");
static_assert(sizeof(CMFCRibbonEdit) == 0x2b0, "retail CMFCRibbonEdit size");
static_assert(sizeof(CMFCRibbonCheckBox) == 0x270, "retail CMFCRibbonCheckBox size");
static_assert(sizeof(CMFCRibbonProgressBar) == 0x198, "retail CMFCRibbonProgressBar size");
static_assert(sizeof(CMFCRibbonSlider) == 0x1e0, "retail CMFCRibbonSlider size");
static_assert(sizeof(CMFCRibbonStatusBarPane) == 0x430, "retail CMFCRibbonStatusBarPane size");
static_assert(sizeof(CMFCRibbonTab) == 0x190, "retail CMFCRibbonTab size");
static_assert(sizeof(CMFCRibbonContextCaption) == 0x280, "retail CMFCRibbonContextCaption size");
static_assert(sizeof(CMFCRibbonComboBox) == 0x330, "retail CMFCRibbonComboBox size");
static_assert(sizeof(CMFCRibbonFontComboBox) == 0x348, "retail CMFCRibbonFontComboBox size");
static_assert(sizeof(CMFCRibbonColorButton) == 0x5d8, "retail CMFCRibbonColorButton size");
static_assert(sizeof(CMFCRibbonGalleryIcon) == 0x290, "retail CMFCRibbonGalleryIcon size");
static_assert(sizeof(CMFCRibbonUndoButton) == 0x548, "retail CMFCRibbonUndoButton size");
static_assert(sizeof(CMFCRibbonLinkCtrl) == 0x278, "retail CMFCRibbonLinkCtrl size");
static_assert(sizeof(CMFCRibbonApplicationButton) == 0x5a0, "retail CMFCRibbonApplicationButton size");
static_assert(sizeof(CMFCRibbonQuickAccessToolBar) == 0x6d0, "retail CMFCRibbonQuickAccessToolBar size");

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
