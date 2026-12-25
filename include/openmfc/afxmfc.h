// OpenMFC Feature Pack Classes
// ABI-compatible declarations for MFC Feature Pack exports
// (Visual Studio 2008+ MFC extensions: ribbon, docking, visual styles)
//
// These are minimal stub declarations for ABI compatibility.
// Full functionality requires the Feature Pack runtime.
#pragma once

#include "afxwin.h"
#include "afxole.h"
#include "afxframeimpl.h"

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
class CMFCToolBarsMenuPropertyPage;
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
    static void AFXAPI CalcBorders(RECT* rect, DWORD style = WS_THICKFRAME | WS_CAPTION, DWORD exStyle = 0);

    BOOL OnNcActivate(BOOL active);
    LRESULT OnNcHitTest(CPoint point);
    void OnSysCommand(UINT command, LPARAM lParam);
    void OnGetMinMaxInfo(MINMAXINFO* info);
    LRESULT OnFloatStatus(WPARAM flags, LPARAM lParam);
    LRESULT OnQueryCenterWnd(WPARAM wParam, LPARAM lParam);
    BOOL OnNcCreate(CREATESTRUCTW* create);

protected:
    BOOL PreCreateWindow(CREATESTRUCTW& create) override;
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL m_bSysTracking{};
    BOOL m_bInSys{};
    BOOL m_bActive;
    CString m_strCaption;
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
};

//=============================================================================
// CMFCVisualManager - Base visual manager
//=============================================================================
class CMFCBaseVisualManager : public CObject {
public:
    enum WinXpTheme { WinXpTheme_None = -1, WinXpTheme_NonStandard, WinXpTheme_Blue,
                      WinXpTheme_Olive, WinXpTheme_Silver };
    CMFCBaseVisualManager();
    ~CMFCBaseVisualManager() override;
    virtual BOOL DrawPushButton(CDC*, CRect, CMFCButton*, UINT);
    virtual BOOL DrawStatusBarProgress(CDC*, CMFCStatusBar*, CRect, int, int,
                                       COLORREF, COLORREF, COLORREF, BOOL);
    virtual BOOL DrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL);
    virtual BOOL DrawComboBorder(CDC*, CRect, BOOL, BOOL, BOOL);
    virtual void FillReBarPane(CDC*, CBasePane*, CRect);
    virtual BOOL DrawCheckBox(CDC*, CRect, BOOL, int, BOOL, BOOL);
    virtual BOOL DrawRadioButton(CDC*, CRect, BOOL, BOOL, BOOL, BOOL);
    virtual WinXpTheme GetStandardWindowsTheme();
    void UpdateSystemColors();
    void CleanUpThemes();

    enum ThemePart { Window, Toolbar, Rebar, Button, Status, Combo, Progress, Header,
        Scroll, Explorer, Tree, Start, TaskBand, Taskbar, Spin, Tab, Tooltip, Track, Menu, ThemeCount };
    HANDLE Theme(ThemePart part) const { return m_themes[part]; }
private:
    HANDLE m_themes[ThemeCount]{};
};

class CMFCVisualManager : public CMFCBaseVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManager)
public:
    // Order matches afxvisualmanager.h (Regular=0, Pressed=1, Highlighted=2); ABI-visible to callers.
    enum AFX_BUTTON_STATE { ButtonsIsRegular = 0, ButtonsIsPressed = 1, ButtonsIsHighlighted = 2, ButtonsIsDisabled = 3 };

    CMFCVisualManager();
    explicit CMFCVisualManager(int temporary);
    static CObject* AFXAPI CreateObject() { return new CMFCVisualManager; }
    virtual ~CMFCVisualManager();

    static CMFCVisualManager* GetInstance();
    static void SetDefaultManager(CRuntimeClass* pRTI);
    int GetMenuBorderSize() const { return m_nMenuBorderSize; }
    int GetMenuShadowDepth() const { return m_nMenuShadowDepth; }
    BOOL IsAutoDestroy() const { return m_bAutoDestroy; }
    void SetAutoDestroy(BOOL enabled) { m_bAutoDestroy = enabled; }
    BOOL IsToolbarButtonFillEnabled() const { return m_bEnableToolbarButtonFill; }
    static void AdjustFrames();
    static void AdjustToolbars();
    static CMFCVisualManager* CreateVisualManager(CRuntimeClass* pRTI);
    static void DestroyInstance(int bAutoDestroy = TRUE);

    void OnDrawMenuImage(CDC* pDC, const CRect& rect, const CRect& rectImage);
    void OnDrawCaptionButtonIcon(CDC* pDC, CMFCCaptionButton* pButton, CMenuImages::IMAGES_IDS id, BOOL bHorz, BOOL bMaximized);
    void OnDrawDockingBarScrollButton(CDC* pDC, CMFCToolBarButton* pButton, BOOL bUp, BOOL bHorz);
    void OnDrawRibbonDesign(CDC* pDC, CMFCRibbonBar* pBar, CRect rect);
    void OnDrawRibbonEdit(CDC* pDC, CMFCRibbonEdit* pEdit, CRect rect, BOOL bIsHighlighted, BOOL bIsPaneHighlighted, BOOL bIsDisabled);
    void OnDrawRibbonQATSeparator(CDC* pDC, CMFCRibbonSeparator* pSeparator, CRect rect);
    void OnDrawTabButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd, int nID, BOOL bIsHilited, BOOL bIsPressed);

    COLORREF GetHighlightedColor(UINT nColorIndex) const;
    static COLORREF GetThemeColor(COLORREF clrBase, int nIntensity);

protected:
    BOOL m_bMenuFlatLook = FALSE;
    BOOL m_bShadowHighlightedImage = FALSE;
    BOOL m_bEmbossDisabledImage = TRUE;
    BOOL m_bFadeInactiveImage = FALSE;
    BOOL m_bEnableToolbarButtonFill = TRUE;
    BOOL m_bFrameMenuCheckedItems = FALSE;
    BOOL m_bIsTemporary = FALSE;
    BOOL m_bActiveCaptions = TRUE;
    BOOL m_bOfficeXPStyleMenus = FALSE;
    BOOL m_bAlwaysFillTab = FALSE;
    BOOL m_b3DTabWideBorder = TRUE;
    int m_nMenuShadowDepth = 6;
    int m_nVertMargin = 12;
    int m_nHorzMargin = 12;
    int m_nGroupVertOffset = 15;
    int m_nGroupCaptionHeight = 25;
    int m_nGroupCaptionHorzOffset = 13;
    int m_nGroupCaptionVertOffset = 7;
    int m_nTasksHorzOffset = 12;
    int m_nTasksIconHorzOffset = 5;
    int m_nTasksIconVertOffset = 4;
    int m_nMenuBorderSize = 2;
    COLORREF m_clrMenuShadowBase = COLORREF(-1);
    CPoint m_ptRibbonMainImageOffset{};
    BOOL m_bAutoDestroy = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsWindowsThemingSupported() const { return FALSE; }
    virtual void OnUpdateSystemColors();
    virtual void OnFillBarBackground(CDC* pDC, CBasePane* pBar, CRect rectClient, CRect rectClip, BOOL bNCArea = FALSE);
    virtual void OnDrawPaneBorder(CDC* pDC, CBasePane* pBar, CRect& rect);
    virtual void OnDrawMenuBorder(CDC* pDC, CMFCPopupMenu* pMenu, CRect rect);
    virtual void OnDrawMenuShadow(CDC* pDC, const CRect& rectClient, const CRect& rectExclude, int nDepth, int iMinBrightness, int iMaxBrightness, CBitmap* pBmpSaveBottom, CBitmap* pBmpSaveRight, COLORREF color = RGB(0,0,0));
    virtual void OnDrawBarGripper(CDC* pDC, CRect rectGripper, BOOL bHorz, CBasePane* pBar);
    virtual void OnDrawSeparator(CDC* pDC, CBasePane* pBar, CRect rect, BOOL bHorz);
    virtual COLORREF OnDrawMenuLabel(CDC *, CRect);
    virtual unsigned long OnDrawPaneCaption(CDC* pDC, CDockablePane* pBar, BOOL active, CRect caption, CRect buttons);
    virtual void OnDrawCaptionButton(CDC *, CMFCCaptionButton *, BOOL, BOOL, BOOL, BOOL, int);
    virtual void OnDrawMenuSystemButton(CDC* pDC, CRect rect, UINT uiSystemCommand, UINT nStyle, BOOL bHighlight);
    virtual void OnDrawStatusBarPaneBorder(CDC* pDC, CMFCStatusBar* pBar, CRect rectPane, UINT uiID, UINT nStyle);
    virtual COLORREF GetStatusBarPaneTextColor(CMFCStatusBar *, CMFCStatusBarPaneInfo *);
    virtual void OnDrawStatusBarProgress(CDC* pDC, CMFCStatusBar* pBar, CRect rectProgress, int nProgressTotal, int nProgressCurr, COLORREF clrBar, COLORREF clrProgressBarDest, COLORREF clrProgressText, BOOL bProgressText);
    virtual void OnDrawStatusBarSizeBox(CDC* pDC, CMFCStatusBar* pBar, CRect rectSizeBox);
    virtual void OnDrawComboDropButton(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton* pButton);
    virtual void OnDrawComboBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsDropped, BOOL bIsHighlighted, CMFCToolBarComboBoxButton* pButton);
    virtual void OnDrawEditBorder(CDC* pDC, CRect rect, BOOL bDisabled, BOOL bIsHighlighted, CMFCToolBarEditBoxButton* pButton);
    virtual void OnDrawTearOffCaption(CDC* pDC, CRect rectCaption, BOOL bIsActive);
    virtual void OnDrawMenuResizeBar(CDC* pDC, CRect rect, int nResizeFlags);
    virtual void OnDrawMenuScrollButton(CDC* pDC, CRect rect, BOOL bIsScrollDown, BOOL bIsHighlited, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE);
    virtual void OnDrawButtonBorder(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state);
    virtual void OnDrawButtonSeparator(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE, BOOL);
    virtual void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &);
    virtual COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton *);
    virtual BOOL IsHighlightWholeMenuItem() { return FALSE; }
    virtual COLORREF GetMenuItemTextColor(CMFCToolBarMenuButton *, BOOL, BOOL);
    virtual void OnHighlightRarelyUsedMenuItems(CDC *, CRect);
    virtual void OnDrawMenuCheck(CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rect, BOOL bHighlight, BOOL bIsRadio);
    virtual void OnDrawMenuItemButton(CDC* pDC, CMFCToolBarMenuButton* pButton, CRect rectButton, BOOL bHighlight, BOOL bDisabled);
    virtual void OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE);
    virtual BOOL IsOwnerDrawMenuCheck() { return FALSE; }
    virtual COLORREF GetToolbarButtonTextColor(CMFCToolBarButton *, CMFCVisualManager::AFX_BUTTON_STATE);
    virtual COLORREF GetToolbarDisabledColor() const { return (COLORREF)-1; }
    virtual BOOL IsToolbarRoundShape(CMFCToolBar *) { return FALSE; }
    virtual COLORREF GetToolbarHighlightColor();
    virtual COLORREF GetToolbarDisabledTextColor();
    virtual int GetDockingPaneCaptionExtraHeight() const { return 0; }
    virtual COLORREF GetCaptionBarTextColor(CMFCCaptionBar *);
    virtual void OnDrawCaptionBarInfoArea(CDC *, CMFCCaptionBar *, CRect);
    virtual void OnDrawCaptionBarBorder(CDC *, CMFCCaptionBar *, CRect, COLORREF, BOOL);
    virtual COLORREF OnFillCaptionBarButton(CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL);
    virtual void OnDrawCaptionBarButtonBorder(CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL);
    virtual void OnFillOutlookPageButton(CDC *, const CRect &, BOOL, BOOL, COLORREF &);
    virtual void OnDrawOutlookPageButtonBorder(CDC* pDC, CRect& rect, BOOL bIsHighlighted, BOOL bIsPressed);
    virtual void OnDrawOutlookBarSplitter(CDC* pDC, CRect rectSplitter);
    virtual void OnFillOutlookBarCaption(CDC *, CRect, COLORREF &);
    virtual void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *);
    virtual void OnDrawTab(CDC* pDC, CRect rectTab, int iTab, BOOL bIsActive, const CMFCBaseTabCtrl* pTabWnd);
    virtual void OnFillTab(CDC *, CRect, CBrush *, int, BOOL, const CMFCBaseTabCtrl *);
    virtual void OnDrawTabContent(CDC* pDC, CRect rectTab, int iTab, BOOL bIsActive, const CMFCBaseTabCtrl* pTabWnd, COLORREF clrText);
    virtual void OnDrawTabCloseButton(CDC* pDC, CRect rect, const CMFCBaseTabCtrl* pTabWnd, BOOL bIsHilited, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *);
    virtual void OnDrawTabsButtonBorder(CDC* pDC, CRect& rect, CMFCButton* pButton, UINT uiState, CMFCBaseTabCtrl* pWndTab);
    virtual void GetTabFrameColors(const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&);
    virtual BOOL OnEraseTabsFrame(CDC *, CRect, const CMFCBaseTabCtrl *);
    virtual BOOL IsHighlightOneNoteTabs() const { return FALSE; }
    virtual BOOL AlwaysHighlight3DTabs() const { return FALSE; }
    virtual COLORREF GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL) { return (COLORREF)-1; }
    virtual int GetTabHorzMargin(const CMFCBaseTabCtrl *) { return 0; }
    virtual void OnDrawTabResizeBar(CDC *, CMFCBaseTabCtrl *, BOOL, CRect, CBrush *, CPen *);
    virtual void AdjustTabTextRect(CRect &) { }
    virtual int GetMDITabsBordersSize() { return -1; }
    virtual int GetDockingTabsBordersSize() { return -1; }
    virtual BOOL IsDockingTabHasBorder() { return TRUE; }
    virtual COLORREF OnFillCommandsListBackground(CDC *, CRect, BOOL);
    virtual void OnDrawMenuArrowOnCustomizeList(CDC* pDC, CRect rect, BOOL bSelected);
    virtual CSize GetButtonExtraBorder() const { return CSize(0, 0); }
    virtual CSize GetCaptionButtonExtraBorder() const { return CSize(0, 0); }
    virtual COLORREF OnFillMiniFrameCaption(CDC *, CRect, CPaneFrameWnd *, BOOL);
    virtual void OnDrawMiniFrameBorder(CDC* pDC, CPaneFrameWnd* pFrameWnd, CRect rectBorder, CRect rectBorderSize);
    virtual void OnDrawFloatingToolbarBorder(CDC* pDC, CMFCToolBar* pToolBar, CRect rectBorder, CRect rectBorderSize);
    virtual void OnFillHeaderCtrlBackground(CMFCHeaderCtrl *, CDC *, CRect);
    virtual void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsPressed, BOOL bIsHighlighted);
    virtual void OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl* pCtrl, CDC* pDC, CRect& rect, BOOL bIsAscending);
    virtual COLORREF OnDrawPropertySheetListItem(CDC *, CMFCPropertySheet *, CRect, BOOL, BOOL);
    virtual void OnFillTasksPaneBackground(CDC *, CRect);
    virtual void OnDrawTasksGroupCaption(CDC* pDC, CMFCTasksPaneTaskGroup* pGroup, BOOL bIsHighlighted, BOOL bIsSelected, BOOL bCanCollapse);
    virtual void OnDrawTasksGroupIcon(CDC *, CMFCTasksPaneTaskGroup *, int, BOOL, BOOL, BOOL);
    virtual void OnFillTasksGroupInterior(CDC *, CRect, BOOL);
    virtual void OnDrawTasksGroupAreaBorder(CDC* pDC, CRect rect, BOOL bSpecial, BOOL bNoTitle);
    virtual void OnDrawTask(CDC* pDC, CMFCTasksPaneTask* pTask, CImageList* pIcons, BOOL bIsHighlighted, BOOL bIsSelected);
    virtual void OnDrawScrollButtons(CDC* pDC, const CRect& rect, const int nBorderSize, int iImage, BOOL bHilited);
    virtual void OnDrawToolBoxFrame(CDC* pDC, const CRect& rect);
    virtual void OnDrawPaneDivider(CDC* pDC, CPaneDivider* pSlider, CRect rect, BOOL bAutoHideMode);
    virtual void OnDrawExpandingBox(CDC* pDC, CRect rect, BOOL bIsOpened, COLORREF colorBox);
    virtual COLORREF GetPropertyGridGroupColor(CMFCPropertyGridCtrl *);
    virtual COLORREF GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl *);
    virtual void OnDrawSplitterBorder(CDC *, CSplitterWndEx *, CRect);
    virtual void OnDrawSplitterBox(CDC *, CSplitterWndEx *, CRect &);
    virtual void OnFillSplitterBackground(CDC *, CSplitterWndEx *, CRect);
    virtual void OnDrawCheckBox(CDC *, CRect, BOOL, BOOL, BOOL);
    virtual void OnDrawCheckBoxEx(CDC* pDC, CRect rect, int nState, BOOL bHighlighted, BOOL bPressed, BOOL bEnabled);
    virtual void OnDrawControlBorder(CWnd* pWndCtrl);
    virtual BOOL HasOverlappedAutoHideButtons() const { return FALSE; }
    virtual void OnFillAutoHideButtonBackground(CDC *, CRect, CMFCAutoHideButton *);
    virtual void OnDrawAutoHideButtonBorder(CDC *, CRect, CRect, CMFCAutoHideButton *);
    virtual COLORREF GetAutoHideButtonTextColor(CMFCAutoHideButton *);
    virtual BOOL OnDrawBrowseButton(CDC *, CRect, CMFCEditBrowseCtrl *, CMFCVisualManager::AFX_BUTTON_STATE, COLORREF &);
    virtual void OnDrawSpinButtons(CDC* pDC, CRect bounds, int state, BOOL horizontal, CMFCSpinButtonCtrl* spin);
    virtual BOOL DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT) { return FALSE; }
    virtual BOOL DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL) { return FALSE; }
    virtual BOOL DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL) { return FALSE; }
    virtual void GetSmartDockingBaseGuideColors(COLORREF &, COLORREF &);
    virtual COLORREF GetSmartDockingHighlightToneColor();
    virtual AFX_SMARTDOCK_THEME GetSmartDockingTheme();
    virtual void OnFillPopupWindowBackground(CDC *, CRect);
    virtual void OnDrawPopupWindowBorder(CDC* pDC, CRect rect);
    virtual COLORREF OnDrawPopupWindowCaption(CDC* pDC, CRect rectCaption, CMFCDesktopAlertWnd* pPopupWnd);
    virtual void OnErasePopupWindowButton(CDC *, CRect, CMFCDesktopAlertWndButton *);
    virtual void OnDrawPopupWindowButtonBorder(CDC* pDC, CRect rectClient, CMFCDesktopAlertWndButton* pButton);
    virtual BOOL IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const { return FALSE; }
    virtual BOOL IsOwnerDrawCaption() { return FALSE; }
    virtual BOOL OnSetWindowRegion(CWnd *, CSize);
    virtual void OnActivateApp(CWnd *, BOOL);
    virtual BOOL OnNcPaint(CWnd *, const CObList &, CRect);
    virtual BOOL OnNcActivate(CWnd *, BOOL);
    virtual CSize GetNcBtnSize(BOOL) const;
    virtual COLORREF OnDrawRibbonTabsFrame(CDC* pDC, CMFCRibbonBar* pBar, CRect rectTab);
    virtual void OnDrawRibbonApplicationButton(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonCategory(CDC* pDC, CMFCRibbonCategory* pCategory, CRect rectCategory);
    virtual COLORREF OnDrawRibbonCategoryTab(CDC* pDC, CMFCRibbonTab* pTab, BOOL bIsActive);
    virtual void OnDrawRibbonCategoryScroll(CDC* pDC, CMFCRibbonCategoryScroll* pScroll);
    virtual COLORREF OnDrawRibbonPanel(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectPanel, CRect rectCaption);
    virtual void OnDrawRibbonPanelCaption(CDC* pDC, CMFCRibbonPanel* pPanel, CRect rectCaption);
    virtual void OnDrawRibbonLaunchButton(CDC *, CMFCRibbonLaunchButton *, CMFCRibbonPanel *);
    virtual void OnDrawRibbonDefaultPaneButton(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonDefaultPaneButtonContext(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonDefaultPaneButtonIndicator(CDC *, CMFCRibbonButton *, CRect, BOOL, BOOL);
    virtual COLORREF OnFillRibbonButton(CDC *, CMFCRibbonButton *);
    virtual void OnFillRibbonEdit(CDC *, CMFCRibbonRichEditCtrl *, CRect, BOOL, BOOL, BOOL, COLORREF &, COLORREF &, COLORREF &);
    virtual void OnDrawRibbonButtonBorder(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonMenuCheckFrame(CDC *, CMFCRibbonButton *, CRect);
    virtual COLORREF OnFillRibbonMainPanelButton(CDC *, CMFCRibbonButton *);
    virtual void OnDrawRibbonMainPanelButtonBorder(CDC* pDC, CMFCRibbonButton* pButton);
    virtual void OnDrawRibbonCaption(CDC* pDC, CMFCRibbonBar* pBar, CRect rectCaption, CRect rectText);
    virtual int GetRibbonQuickAccessToolBarChevronOffset() { return 0; }
    virtual int GetRibbonQuickAccessToolBarRightMargin() { return 0; }
    virtual COLORREF GetRibbonQuickAccessToolBarTextColor(BOOL);
    virtual void OnDrawRibbonCaptionButton(CDC* pDC, CMFCRibbonCaptionButton* pButton);
    virtual unsigned long OnDrawRibbonButtonsGroup(CDC* pDC, CMFCRibbonButtonsGroup* pGroup, CRect rectGroup);
    virtual void OnDrawDefaultRibbonImage(CDC *, CRect, BOOL, BOOL, BOOL);
    virtual void OnDrawRibbonMainPanelFrame(CDC* pDC, CMFCRibbonMainPanel* pPanel, CRect rect);
    virtual void OnFillRibbonMenuFrame(CDC *, CMFCRibbonMainPanel *, CRect);
    virtual void OnDrawRibbonRecentFilesFrame(CDC *, CMFCRibbonMainPanel *, CRect);
    virtual void OnDrawRibbonLabel(CDC* pDC, CMFCRibbonLabel* pLabel, CRect rect);
    virtual void OnDrawRibbonGalleryButton(CDC *, CMFCRibbonGalleryIcon *);
    virtual void OnDrawRibbonGalleryBorder(CDC* pDC, CMFCRibbonGallery* pGallery, CRect rect);
    virtual COLORREF RibbonCategoryColorToRGB(AFX_RibbonCategoryColor);
    virtual unsigned long OnDrawRibbonCategoryCaption(CDC* pDC, CMFCRibbonContextCaption* pCaption);
    virtual COLORREF OnDrawRibbonStatusBarPane(CDC* pDC, CMFCRibbonStatusBar* pBar, CMFCRibbonStatusBarPane* pPane);
    virtual void GetRibbonSliderColors(CMFCRibbonSlider *, BOOL, BOOL, BOOL, COLORREF &, COLORREF &);
    virtual void OnDrawRibbonSliderZoomButton(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsZoomOut, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnDrawRibbonSliderChannel(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect);
    virtual void OnDrawRibbonSliderThumb(CDC* pDC, CMFCRibbonSlider* pSlider, CRect rect, BOOL bIsHighlighted, BOOL bIsPressed, BOOL bIsDisabled);
    virtual void OnDrawRibbonProgressBar(CDC* pDC, CMFCRibbonProgressBar* pProgress, CRect rectProgress, CRect rectChunk, BOOL bInfiniteMode);
    virtual void OnFillRibbonQuickAccessToolBarPopup(CDC *, CMFCRibbonPanelMenuBar *, CRect);
    virtual int GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const;
    virtual void OnDrawRibbonQuickAccessToolBarSeparator(CDC* pDC, CMFCRibbonSeparator* pSeparator, CRect rect);
    virtual BOOL IsLayeredRibbonKeyTip() const { return FALSE; }
    virtual void OnDrawRibbonKeyTip(CDC *, CMFCRibbonBaseElement *, CRect, CString);
    virtual void OnDrawRibbonCheckBoxOnList(CDC* pDC, CMFCRibbonCheckBox* pCheckBox, CRect rect, BOOL bIsSelected, BOOL bHighlighted);
    virtual COLORREF GetRibbonHyperlinkTextColor(CMFCRibbonLinkCtrl *);
    virtual COLORREF GetRibbonStatusBarTextColor(CMFCRibbonStatusBar *);
    virtual COLORREF GetRibbonEditBackgroundColor(CMFCRibbonRichEditCtrl *, BOOL, BOOL, BOOL);
    virtual void OnDrawRibbonColorPaletteBox(CDC *, CMFCRibbonColorButton *, CMFCRibbonGalleryIcon *, COLORREF, CRect, BOOL, BOOL, BOOL, BOOL, BOOL);
    virtual BOOL DrawTextOnGlass(CDC *, CString, CRect, DWORD, int, COLORREF);
    virtual BOOL OnEraseMDIClientArea(CDC *, CRect);
    virtual BOOL GetToolTipInfo(CMFCToolTipInfo &, UINT);
    virtual void OnFillToolTip(CDC *, CMFCToolTipCtrl *, CRect, COLORREF &, COLORREF &);
    virtual int GetMenuImageMargin() const { return 2; }
    virtual int GetPopupMenuGap() const { return 1; }
    virtual CRect GetMenuImageFrameOffset() const;
    virtual int GetToolBarCustomizeButtonMargin() const { return 2; }
    virtual BOOL IsOffsetPressedButton() const { return TRUE; }
    virtual BOOL IsOfficeXPStyleMenus() const;
    virtual int GetPopupMenuBorderSize() const;
    virtual int GetShowAllMenuItemsHeight(CDC* pDC, const CSize& sizeDefault);
    virtual void OnDrawShowAllMenuItems(CDC* pDC, CRect rect, CMFCVisualManager::AFX_BUTTON_STATE state);
    void OnDrawButtonSeparator(CDC* pDC, CMFCToolBarButton* pButton, CRect rect, BOOL bHorz);
    void OnDrawCaptionButton(CDC* pDC, CMFCCaptionButton* pButton, BOOL bHorz, BOOL bMaximized, BOOL bDisabled);
};

class CMFCVisualManagerOfficeXP : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerOfficeXP)
public:
    explicit CMFCVisualManagerOfficeXP(int temporary = FALSE);
    ~CMFCVisualManagerOfficeXP() override;
    static CObject* AFXAPI CreateObject();
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
protected:
    COLORREF m_clrBarBkgnd{}, m_clrMenuRarelyUsed{}, m_clrMenuLight{}, m_clrInactiveTabText{};
    COLORREF m_clrHighlight{}, m_clrHighlightDn{}, m_clrHighlightChecked{}, m_clrPressedButtonBorder{};
    COLORREF m_clrGripper{}, m_clrSeparator{}, m_clrPaneBorder{}, m_clrMenuBorder{}, m_clrMenuItemBorder{};
    CBrush m_brGripperHorz, m_brGripperVert, m_brBarBkgnd, m_brMenuRarelyUsed, m_brMenuLight;
    CBrush m_brTabBack, m_brHighlight, m_brHighlightDn, m_brHighlightChecked, m_brFloatToolBarBorder;
    CPen m_penSeparator, m_penMenuItemBorder;
    BOOL m_bConnectMenuToParent = TRUE;
    BOOL m_bShadowDroppedDownMenuButton = TRUE;
    BOOL m_bDrawLastTabLine = TRUE;

public:
    // Virtual functions in the order of the public headers.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC *, CMFCToolBarMenuButton *, CRect);
    virtual void OnDrawCaptionButtonIcon(CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint);
    virtual void CreateGripperBrush();
    virtual void ExtendMenuButton(CMFCToolBarMenuButton *, CRect &);
    virtual COLORREF GetWindowColor() const;
    virtual void OnFillHighlightedArea(CDC *, CRect, CBrush *, CMFCToolBarButton *);
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    void OnDrawPaneBorder(CDC*, CBasePane*, CRect&) override;
    void OnDrawMenuBorder(CDC*, CMFCPopupMenu*, CRect) override;
    void OnDrawMenuShadow(CDC*, const CRect&, const CRect&, int, int, int, CBitmap*, CBitmap*, COLORREF) override;
    void OnDrawBarGripper(CDC*, CRect, BOOL, CBasePane*) override;
    void OnDrawSeparator(CDC*, CBasePane*, CRect, BOOL) override;
    COLORREF OnDrawMenuLabel(CDC *, CRect) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnDrawCaptionButton(CDC *, CMFCCaptionButton *, BOOL, BOOL, BOOL, BOOL, int) override;
    void OnDrawMenuSystemButton(CDC*, CRect, UINT, UINT, BOOL) override;
    void OnDrawStatusBarPaneBorder(CDC*, CMFCStatusBar*, CRect, UINT, UINT) override;
    void OnDrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawComboBorder(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawEditBorder(CDC*, CRect, BOOL, BOOL, CMFCToolBarEditBoxButton*) override;
    void OnDrawTearOffCaption(CDC*, CRect, BOOL) override;
    void OnDrawMenuResizeBar(CDC*, CRect, int) override;
    void OnDrawMenuScrollButton(CDC*, CRect, BOOL, BOOL, BOOL, BOOL) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonSeparator(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE, BOOL) override;
    void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &) override;
    COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton *) override;
    BOOL IsHighlightWholeMenuItem() override { return TRUE; }
    void OnHighlightRarelyUsedMenuItems(CDC *, CRect) override;
    COLORREF GetToolbarButtonTextColor(CMFCToolBarButton *, CMFCVisualManager::AFX_BUTTON_STATE) override;
    COLORREF GetToolbarHighlightColor() override;
    void OnDrawCaptionBarInfoArea(CDC *, CMFCCaptionBar *, CRect) override;
    COLORREF OnFillCaptionBarButton(CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    void OnDrawCaptionBarButtonBorder(CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void OnFillTab(CDC *, CRect, CBrush *, int, BOOL, const CMFCBaseTabCtrl *) override;
    void OnDrawTabCloseButton(CDC*, CRect, const CMFCBaseTabCtrl*, BOOL, BOOL, BOOL) override;
    void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *) override;
    void OnDrawTabsButtonBorder(CDC*, CRect&, CMFCButton*, UINT, CMFCBaseTabCtrl*) override;
    COLORREF OnFillCommandsListBackground(CDC *, CRect, BOOL) override;
    void OnDrawMenuArrowOnCustomizeList(CDC*, CRect, BOOL) override;
    COLORREF OnFillMiniFrameCaption(CDC *, CRect, CPaneFrameWnd *, BOOL) override;
    void OnDrawMiniFrameBorder(CDC*, CPaneFrameWnd*, CRect, CRect) override;
    void OnDrawFloatingToolbarBorder(CDC*, CMFCToolBar*, CRect, CRect) override;
    COLORREF OnDrawPropertySheetListItem(CDC *, CMFCPropertySheet *, CRect, BOOL, BOOL) override;
    void OnDrawTasksGroupCaption(CDC*, CMFCTasksPaneTaskGroup*, BOOL, BOOL, BOOL) override;
    void OnFillTasksGroupInterior(CDC *, CRect, BOOL) override;
    void OnDrawTasksGroupAreaBorder(CDC*, CRect, BOOL, BOOL) override;
    void OnDrawTask(CDC*, CMFCTasksPaneTask*, CImageList*, BOOL, BOOL) override;
    void OnDrawScrollButtons(CDC*, const CRect&, const int, int, BOOL) override;
    COLORREF GetPropertyGridGroupColor(CMFCPropertyGridCtrl *) override;
    COLORREF GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl *) override;
    void OnDrawSplitterBorder(CDC *, CSplitterWndEx *, CRect) override;
    void OnDrawSplitterBox(CDC *, CSplitterWndEx *, CRect &) override;
    COLORREF GetAutoHideButtonTextColor(CMFCAutoHideButton *) override;
    BOOL OnDrawBrowseButton(CDC *, CRect, CMFCEditBrowseCtrl *, CMFCVisualManager::AFX_BUTTON_STATE, COLORREF &) override;
    void OnDrawSpinButtons(CDC*, CRect, int, BOOL, CMFCSpinButtonCtrl*) override;
    void GetSmartDockingBaseGuideColors(COLORREF &, COLORREF &) override;
    void OnFillPopupWindowBackground(CDC *, CRect) override;
    void OnDrawPopupWindowBorder(CDC*, CRect) override;
    COLORREF OnDrawPopupWindowCaption(CDC*, CRect, CMFCDesktopAlertWnd*) override;
    void OnErasePopupWindowButton(CDC *, CRect, CMFCDesktopAlertWndButton *) override;
    void OnDrawPopupWindowButtonBorder(CDC*, CRect, CMFCDesktopAlertWndButton*) override;
    void OnDrawRibbonCategoryScroll(CDC*, CMFCRibbonCategoryScroll*) override;
    COLORREF OnFillRibbonButton(CDC *, CMFCRibbonButton *) override;
    void OnDrawRibbonButtonBorder(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonMenuCheckFrame(CDC *, CMFCRibbonButton *, CRect) override;
    void OnFillRibbonMenuFrame(CDC *, CMFCRibbonMainPanel *, CRect) override;
    void OnDrawRibbonRecentFilesFrame(CDC *, CMFCRibbonMainPanel *, CRect) override;
    COLORREF OnDrawRibbonStatusBarPane(CDC*, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane*) override;
    void GetRibbonSliderColors(CMFCRibbonSlider *, BOOL, BOOL, BOOL, COLORREF &, COLORREF &) override;
    void OnDrawRibbonQuickAccessToolBarSeparator(CDC*, CMFCRibbonSeparator*, CRect) override;
    void OnDrawRibbonColorPaletteBox(CDC *, CMFCRibbonColorButton *, CMFCRibbonGalleryIcon *, COLORREF, CRect, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    int GetMenuImageMargin() const override { return 3; }
    int GetPopupMenuGap() const override { return 0; }
};

class CMFCVisualManagerOffice2003 : public CMFCVisualManagerOfficeXP {
    DECLARE_DYNAMIC(CMFCVisualManagerOffice2003)
public:
    CMFCVisualManagerOffice2003();
    ~CMFCVisualManagerOffice2003() override;
    static CObject* AFXAPI CreateObject();
    COLORREF BarGradientDark() const { return m_clrBarGradientDark; }
    COLORREF BarGradientLight() const { return m_clrBarGradientLight; }
protected:
    WinXpTheme m_WinXPTheme = WinXpTheme_None;
    COLORREF m_clrBarGradientDark{}, m_clrBarGradientLight{};
    COLORREF m_gradients[31]{};
    CPen m_penBottomLine, m_penSeparatorLight, m_penTaskPaneGroupBorder;
    CBrush m_brTearOffCaption, m_brFace;
    BOOL m_bIsStandardWinXPTheme = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual COLORREF GetBaseThemeColor();
    virtual void DrawCustomizeButton(CDC *, CRect, BOOL, CMFCVisualManager::AFX_BUTTON_STATE, BOOL, BOOL);
    virtual COLORREF GetHighlightMenuItemColor() const;
    virtual void ModifyGlobalColors();
    BOOL IsWindowsThemingSupported() const override;
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    void OnDrawPaneBorder(CDC*, CBasePane*, CRect&) override;
    void OnDrawMenuBorder(CDC*, CMFCPopupMenu*, CRect) override;
    void OnDrawBarGripper(CDC*, CRect, BOOL, CBasePane*) override;
    void OnDrawSeparator(CDC*, CBasePane*, CRect, BOOL) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnDrawStatusBarPaneBorder(CDC*, CMFCStatusBar*, CRect, UINT, UINT) override;
    void OnDrawStatusBarProgress(CDC*, CMFCStatusBar*, CRect, int, int, COLORREF, COLORREF, COLORREF, BOOL) override;
    void OnDrawStatusBarSizeBox(CDC*, CMFCStatusBar*, CRect) override;
    void OnDrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawComboBorder(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawTearOffCaption(CDC*, CRect, BOOL) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnHighlightRarelyUsedMenuItems(CDC *, CRect) override;
    COLORREF GetToolbarDisabledColor() const override;
    BOOL IsToolbarRoundShape(CMFCToolBar *) override;
    void OnDrawCaptionBarBorder(CDC *, CMFCCaptionBar *, CRect, COLORREF, BOOL) override;
    void OnFillOutlookPageButton(CDC *, const CRect &, BOOL, BOOL, COLORREF &) override;
    void OnDrawOutlookPageButtonBorder(CDC*, CRect&, BOOL, BOOL) override;
    void OnDrawOutlookBarSplitter(CDC*, CRect) override;
    void OnFillOutlookBarCaption(CDC *, CRect, COLORREF &) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
    void OnFillTab(CDC *, CRect, CBrush *, int, BOOL, const CMFCBaseTabCtrl *) override;
    void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *) override;
    void OnDrawTabsButtonBorder(CDC*, CRect&, CMFCButton*, UINT, CMFCBaseTabCtrl*) override;
    void GetTabFrameColors(const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&) override;
    BOOL OnEraseTabsFrame(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    BOOL IsHighlightOneNoteTabs() const override { return TRUE; }
    BOOL IsDockingTabHasBorder() override { return FALSE; }
    COLORREF OnFillCommandsListBackground(CDC *, CRect, BOOL) override;
    void OnFillHeaderCtrlBackground(CMFCHeaderCtrl *, CDC *, CRect) override;
    void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl*, CDC*, CRect&, BOOL, BOOL) override;
    void OnFillTasksPaneBackground(CDC *, CRect) override;
    void OnDrawTasksGroupCaption(CDC*, CMFCTasksPaneTaskGroup*, BOOL, BOOL, BOOL) override;
    void OnFillTasksGroupInterior(CDC *, CRect, BOOL) override;
    void OnDrawTasksGroupAreaBorder(CDC*, CRect, BOOL, BOOL) override;
    void OnDrawTask(CDC*, CMFCTasksPaneTask*, CImageList*, BOOL, BOOL) override;
    void OnDrawScrollButtons(CDC*, const CRect&, const int, int, BOOL) override;
    void OnDrawExpandingBox(CDC*, CRect, BOOL, COLORREF) override;
    COLORREF GetPropertyGridGroupColor(CMFCPropertyGridCtrl *) override;
    COLORREF GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl *) override;
    void OnDrawCheckBoxEx(CDC*, CRect, int, BOOL, BOOL, BOOL) override;
    void OnDrawControlBorder(CWnd*) override;
    void OnFillAutoHideButtonBackground(CDC *, CRect, CMFCAutoHideButton *) override;
    void OnDrawAutoHideButtonBorder(CDC *, CRect, CRect, CMFCAutoHideButton *) override;
    BOOL OnDrawBrowseButton(CDC *, CRect, CMFCEditBrowseCtrl *, CMFCVisualManager::AFX_BUTTON_STATE, COLORREF &) override;
    BOOL DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT) override;
    BOOL DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL) override;
    BOOL DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL) override;
    void GetSmartDockingBaseGuideColors(COLORREF &, COLORREF &) override;
    COLORREF GetSmartDockingHighlightToneColor() override;
    void OnFillPopupWindowBackground(CDC *, CRect) override;
    void OnDrawPopupWindowBorder(CDC*, CRect) override;
    COLORREF OnDrawPopupWindowCaption(CDC*, CRect, CMFCDesktopAlertWnd*) override;
    void OnErasePopupWindowButton(CDC *, CRect, CMFCDesktopAlertWndButton *) override;
    void OnDrawPopupWindowButtonBorder(CDC*, CRect, CMFCDesktopAlertWndButton*) override;
    COLORREF OnDrawRibbonCategoryTab(CDC*, CMFCRibbonTab*, BOOL) override;
    unsigned long OnDrawRibbonButtonsGroup(CDC*, CMFCRibbonButtonsGroup*, CRect) override;
    unsigned long OnDrawRibbonCategoryCaption(CDC*, CMFCRibbonContextCaption*) override;
    COLORREF OnDrawRibbonStatusBarPane(CDC*, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane*) override;
    void OnDrawRibbonSliderZoomButton(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonSliderChannel(CDC*, CMFCRibbonSlider*, CRect) override;
    void OnDrawRibbonSliderThumb(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonProgressBar(CDC*, CMFCRibbonProgressBar*, CRect, CRect, BOOL) override;
    void OnDrawRibbonQuickAccessToolBarSeparator(CDC*, CMFCRibbonSeparator*, CRect) override;
    BOOL GetToolTipInfo(CMFCToolTipInfo &, UINT) override;
    int GetToolBarCustomizeButtonMargin() const override { return 1; }
    BOOL IsOffsetPressedButton() const override { return FALSE; }
    int GetShowAllMenuItemsHeight(CDC*, const CSize&) override;
    void OnDrawShowAllMenuItems(CDC*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnHighlightQuickCustomizeMenuButton(CDC *, CMFCToolBarMenuButton *, CRect) override;
    COLORREF GetWindowColor() const override;
    void OnFillHighlightedArea(CDC *, CRect, CBrush *, CMFCToolBarButton *) override;
};

class CMFCVisualManagerOffice2007 : public CMFCVisualManagerOffice2003 {
    DECLARE_DYNAMIC(CMFCVisualManagerOffice2007)
public:
    enum Style {
        Office2007_LunaBlue = 0, Office2007_ObsidianBlack = 1,
        Office2007_Silver = 2, Office2007_Aqua = 3
    };
    CMFCVisualManagerOffice2007();
    ~CMFCVisualManagerOffice2007() override;
    static CObject* AFXAPI CreateObject();
    static int SetStyle(Style style, const wchar_t* lpszPath = nullptr);
    static Style GetStyle();
    CSize CaptionButtonSize(BOOL useSmall) const;
    BOOL IsLoaded() const { return m_bLoaded; }
    CMapPtrToPtr& ActivationFlags() const;
protected:
    BOOL m_bLoaded = FALSE;
    BOOL m_bNcTextCenter = FALSE;
    BOOL m_bPlannerBlack = FALSE;
    BOOL m_bToolTipParams = FALSE;
    alignas(8) unsigned char _styleData[68264 - 768]{};

public:
    // Virtual functions in the order of the public headers.
    virtual void CleanUp();
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    void OnDrawMenuBorder(CDC*, CMFCPopupMenu*, CRect) override;
    void OnDrawBarGripper(CDC*, CRect, BOOL, CBasePane*) override;
    void OnDrawSeparator(CDC*, CBasePane*, CRect, BOOL) override;
    COLORREF OnDrawMenuLabel(CDC *, CRect) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnDrawMenuSystemButton(CDC*, CRect, UINT, UINT, BOOL) override;
    void OnDrawStatusBarPaneBorder(CDC*, CMFCStatusBar*, CRect, UINT, UINT) override;
    COLORREF GetStatusBarPaneTextColor(CMFCStatusBar *, CMFCStatusBarPaneInfo *) override;
    void OnDrawStatusBarSizeBox(CDC*, CMFCStatusBar*, CRect) override;
    void OnDrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawComboBorder(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawEditBorder(CDC*, CRect, BOOL, BOOL, CMFCToolBarEditBoxButton*) override;
    void OnDrawTearOffCaption(CDC*, CRect, BOOL) override;
    void OnDrawMenuResizeBar(CDC*, CRect, int) override;
    void OnDrawMenuScrollButton(CDC*, CRect, BOOL, BOOL, BOOL, BOOL) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonSeparator(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE, BOOL) override;
    void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &) override;
    COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton *) override;
    BOOL IsHighlightWholeMenuItem() override;
    COLORREF GetMenuItemTextColor(CMFCToolBarMenuButton *, BOOL, BOOL) override;
    void OnHighlightRarelyUsedMenuItems(CDC *, CRect) override;
    void OnDrawMenuCheck(CDC*, CMFCToolBarMenuButton*, CRect, BOOL, BOOL) override;
    void OnDrawMenuItemButton(CDC*, CMFCToolBarMenuButton*, CRect, BOOL, BOOL) override;
    BOOL IsOwnerDrawMenuCheck() override;
    COLORREF GetToolbarButtonTextColor(CMFCToolBarButton *, CMFCVisualManager::AFX_BUTTON_STATE) override;
    COLORREF GetToolbarDisabledTextColor() override;
    COLORREF GetCaptionBarTextColor(CMFCCaptionBar *) override;
    void OnDrawCaptionBarInfoArea(CDC *, CMFCCaptionBar *, CRect) override;
    COLORREF OnFillCaptionBarButton(CDC *, CMFCCaptionBar *, CRect, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    void OnFillOutlookPageButton(CDC *, const CRect &, BOOL, BOOL, COLORREF &) override;
    void OnDrawOutlookPageButtonBorder(CDC*, CRect&, BOOL, BOOL) override;
    void OnDrawOutlookBarSplitter(CDC*, CRect) override;
    void OnFillOutlookBarCaption(CDC *, CRect, COLORREF &) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
    void OnFillTab(CDC *, CRect, CBrush *, int, BOOL, const CMFCBaseTabCtrl *) override;
    void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *) override;
    void OnDrawTabsButtonBorder(CDC*, CRect&, CMFCButton*, UINT, CMFCBaseTabCtrl*) override;
    void GetTabFrameColors(const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&) override;
    BOOL OnEraseTabsFrame(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    BOOL AlwaysHighlight3DTabs() const override;
    COLORREF GetTabTextColor(const CMFCBaseTabCtrl *, int, BOOL) override;
    int GetTabHorzMargin(const CMFCBaseTabCtrl *) override;
    void AdjustTabTextRect(CRect &) override;
    COLORREF OnFillMiniFrameCaption(CDC *, CRect, CPaneFrameWnd *, BOOL) override;
    void OnDrawMiniFrameBorder(CDC*, CPaneFrameWnd*, CRect, CRect) override;
    void OnDrawFloatingToolbarBorder(CDC*, CMFCToolBar*, CRect, CRect) override;
    void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl*, CDC*, CRect&, BOOL, BOOL) override;
    COLORREF OnDrawPropertySheetListItem(CDC *, CMFCPropertySheet *, CRect, BOOL, BOOL) override;
    void OnDrawTasksGroupCaption(CDC*, CMFCTasksPaneTaskGroup*, BOOL, BOOL, BOOL) override;
    void OnDrawTask(CDC*, CMFCTasksPaneTask*, CImageList*, BOOL, BOOL) override;
    void OnDrawScrollButtons(CDC*, const CRect&, const int, int, BOOL) override;
    void OnDrawCheckBoxEx(CDC*, CRect, int, BOOL, BOOL, BOOL) override;
    AFX_SMARTDOCK_THEME GetSmartDockingTheme() override;
    void OnFillPopupWindowBackground(CDC *, CRect) override;
    COLORREF OnDrawPopupWindowCaption(CDC*, CRect, CMFCDesktopAlertWnd*) override;
    BOOL IsOwnerDrawCaption() override;
    BOOL OnSetWindowRegion(CWnd *, CSize) override;
    BOOL OnNcPaint(CWnd *, const CObList &, CRect) override;
    BOOL OnNcActivate(CWnd *, BOOL) override;
    CSize GetNcBtnSize(BOOL) const override;
    COLORREF OnDrawRibbonTabsFrame(CDC*, CMFCRibbonBar*, CRect) override;
    void OnDrawRibbonApplicationButton(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonCategory(CDC*, CMFCRibbonCategory*, CRect) override;
    COLORREF OnDrawRibbonCategoryTab(CDC*, CMFCRibbonTab*, BOOL) override;
    void OnDrawRibbonCategoryScroll(CDC*, CMFCRibbonCategoryScroll*) override;
    COLORREF OnDrawRibbonPanel(CDC*, CMFCRibbonPanel*, CRect, CRect) override;
    void OnDrawRibbonPanelCaption(CDC*, CMFCRibbonPanel*, CRect) override;
    void OnDrawRibbonLaunchButton(CDC *, CMFCRibbonLaunchButton *, CMFCRibbonPanel *) override;
    void OnDrawRibbonDefaultPaneButton(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonDefaultPaneButtonIndicator(CDC *, CMFCRibbonButton *, CRect, BOOL, BOOL) override;
    COLORREF OnFillRibbonButton(CDC *, CMFCRibbonButton *) override;
    void OnFillRibbonEdit(CDC *, CMFCRibbonRichEditCtrl *, CRect, BOOL, BOOL, BOOL, COLORREF &, COLORREF &, COLORREF &) override;
    void OnDrawRibbonButtonBorder(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonMenuCheckFrame(CDC *, CMFCRibbonButton *, CRect) override;
    COLORREF OnFillRibbonMainPanelButton(CDC *, CMFCRibbonButton *) override;
    void OnDrawRibbonMainPanelButtonBorder(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonCaption(CDC*, CMFCRibbonBar*, CRect, CRect) override;
    int GetRibbonQuickAccessToolBarChevronOffset() override;
    int GetRibbonQuickAccessToolBarRightMargin() override;
    COLORREF GetRibbonQuickAccessToolBarTextColor(BOOL) override;
    void OnDrawRibbonCaptionButton(CDC*, CMFCRibbonCaptionButton*) override;
    unsigned long OnDrawRibbonButtonsGroup(CDC*, CMFCRibbonButtonsGroup*, CRect) override;
    void OnDrawDefaultRibbonImage(CDC *, CRect, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonMainPanelFrame(CDC*, CMFCRibbonMainPanel*, CRect) override;
    void OnFillRibbonMenuFrame(CDC *, CMFCRibbonMainPanel *, CRect) override;
    void OnDrawRibbonRecentFilesFrame(CDC *, CMFCRibbonMainPanel *, CRect) override;
    void OnDrawRibbonGalleryButton(CDC *, CMFCRibbonGalleryIcon *) override;
    void OnDrawRibbonGalleryBorder(CDC*, CMFCRibbonGallery*, CRect) override;
    unsigned long OnDrawRibbonCategoryCaption(CDC*, CMFCRibbonContextCaption*) override;
    COLORREF OnDrawRibbonStatusBarPane(CDC*, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane*) override;
    void OnDrawRibbonSliderZoomButton(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonSliderChannel(CDC*, CMFCRibbonSlider*, CRect) override;
    void OnDrawRibbonSliderThumb(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonProgressBar(CDC*, CMFCRibbonProgressBar*, CRect, CRect, BOOL) override;
    void OnFillRibbonQuickAccessToolBarPopup(CDC *, CMFCRibbonPanelMenuBar *, CRect) override;
    int GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const override;
    BOOL IsLayeredRibbonKeyTip() const override;
    void OnDrawRibbonKeyTip(CDC *, CMFCRibbonBaseElement *, CRect, CString) override;
    void OnDrawRibbonCheckBoxOnList(CDC*, CMFCRibbonCheckBox*, CRect, BOOL, BOOL) override;
    COLORREF GetRibbonHyperlinkTextColor(CMFCRibbonLinkCtrl *) override;
    COLORREF GetRibbonStatusBarTextColor(CMFCRibbonStatusBar *) override;
    COLORREF GetRibbonEditBackgroundColor(CMFCRibbonRichEditCtrl *, BOOL, BOOL, BOOL) override;
    BOOL OnEraseMDIClientArea(CDC *, CRect) override;
    BOOL GetToolTipInfo(CMFCToolTipInfo &, UINT) override;
    int GetShowAllMenuItemsHeight(CDC*, const CSize&) override;
    void OnDrawShowAllMenuItems(CDC*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnFillHighlightedArea(CDC *, CRect, CBrush *, CMFCToolBarButton *) override;
};

class CMFCVisualManagerVS2005 : public CMFCVisualManagerOffice2003 {
    DECLARE_DYNAMIC(CMFCVisualManagerVS2005)
public:
    CMFCVisualManagerVS2005();
    ~CMFCVisualManagerVS2005() override;
    static CObject* AFXAPI CreateObject();
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
protected:
    COLORREF m_colorActiveTabBorder{};
    CPen m_penActiveTabBorder;
    CBrush m_brMenuButtonDroppedDown, m_brMenuItemCheckedHighlight;
    WinXpTheme m_CurrAppTheme = WinXpTheme_None;

public:
    void OnUpdateSystemColors() override;
    void OnDrawSeparator(CDC*, CBasePane*, CRect, BOOL) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnDrawCaptionButton(CDC *, CMFCCaptionButton *, BOOL, BOOL, BOOL, BOOL, int) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void GetTabFrameColors(const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&) override;
    int GetMDITabsBordersSize() override { return 1; }
    int GetDockingTabsBordersSize() override;
    COLORREF OnFillMiniFrameCaption(CDC *, CRect, CPaneFrameWnd *, BOOL) override;
    void OnDrawToolBoxFrame(CDC*, const CRect&) override;
    COLORREF GetPropertyGridGroupColor(CMFCPropertyGridCtrl *) override;
    BOOL HasOverlappedAutoHideButtons() const override;
    void OnFillAutoHideButtonBackground(CDC *, CRect, CMFCAutoHideButton *) override;
    void OnDrawAutoHideButtonBorder(CDC *, CRect, CRect, CMFCAutoHideButton *) override;
    void OnFillHighlightedArea(CDC *, CRect, CBrush *, CMFCToolBarButton *) override;
};

class CMFCVisualManagerVS2008 : public CMFCVisualManagerVS2005 {
    DECLARE_DYNCREATE(CMFCVisualManagerVS2008)
public:
    CMFCVisualManagerVS2008();
    ~CMFCVisualManagerVS2008() override = default;
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
protected:
    BOOL m_bOSColors = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsMDITabsTopEdge() { return FALSE; }
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &) override;
    void OnHighlightRarelyUsedMenuItems(CDC *, CRect) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *) override;
    void GetTabFrameColors(const CMFCBaseTabCtrl *, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, COLORREF &, CBrush *&, CBrush *&) override;
    BOOL OnEraseTabsFrame(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    BOOL AlwaysHighlight3DTabs() const override { return TRUE; }
    void OnDrawTabResizeBar(CDC *, CMFCBaseTabCtrl *, BOOL, CRect, CBrush *, CPen *) override;
    int GetMDITabsBordersSize() override { return 4; }
    COLORREF OnFillCommandsListBackground(CDC *, CRect, BOOL) override;
    void OnDrawAutoHideButtonBorder(CDC *, CRect, CRect, CMFCAutoHideButton *) override;
    AFX_SMARTDOCK_THEME GetSmartDockingTheme() override;
    CRect GetMenuImageFrameOffset() const override;
};

class CMFCVisualManagerWindows : public CMFCVisualManagerOfficeXP {
    DECLARE_DYNAMIC(CMFCVisualManagerWindows)
public:
    explicit CMFCVisualManagerWindows(int temporary = FALSE);
    ~CMFCVisualManagerWindows() override;
    CSize GetCaptionButtonExtraBorder() const override;
    static CObject* AFXAPI CreateObject();
    void SetOfficeStyleMenus(BOOL enable) { m_bOfficeStyleMenus = enable; }
    BOOL IsOfficeStyleMenus() const { return m_bOfficeStyleMenus; }
protected:
    BOOL m_bOfficeStyleMenus = FALSE;

public:
    BOOL IsWindowsThemingSupported() const override;
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    void OnDrawPaneBorder(CDC*, CBasePane*, CRect&) override;
    void OnDrawMenuBorder(CDC*, CMFCPopupMenu*, CRect) override;
    void OnDrawBarGripper(CDC*, CRect, BOOL, CBasePane*) override;
    void OnDrawSeparator(CDC*, CBasePane*, CRect, BOOL) override;
    unsigned long OnDrawPaneCaption(CDC*, CDockablePane*, BOOL, CRect, CRect) override;
    void OnDrawCaptionButton(CDC *, CMFCCaptionButton *, BOOL, BOOL, BOOL, BOOL, int) override;
    void OnDrawMenuSystemButton(CDC*, CRect, UINT, UINT, BOOL) override;
    void OnDrawStatusBarPaneBorder(CDC*, CMFCStatusBar*, CRect, UINT, UINT) override;
    void OnDrawStatusBarProgress(CDC*, CMFCStatusBar*, CRect, int, int, COLORREF, COLORREF, COLORREF, BOOL) override;
    void OnDrawStatusBarSizeBox(CDC*, CMFCStatusBar*, CRect) override;
    void OnDrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawComboBorder(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnDrawEditBorder(CDC*, CRect, BOOL, BOOL, CMFCToolBarEditBoxButton*) override;
    void OnDrawTearOffCaption(CDC*, CRect, BOOL) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonSeparator(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE, BOOL) override;
    void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &) override;
    COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton *) override;
    BOOL IsHighlightWholeMenuItem() override;
    void OnHighlightRarelyUsedMenuItems(CDC *, CRect) override;
    void OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    COLORREF GetToolbarButtonTextColor(CMFCToolBarButton *, CMFCVisualManager::AFX_BUTTON_STATE) override;
    int GetDockingPaneCaptionExtraHeight() const override { return 0; }
    void OnFillOutlookPageButton(CDC *, const CRect &, BOOL, BOOL, COLORREF &) override;
    void OnDrawOutlookPageButtonBorder(CDC*, CRect&, BOOL, BOOL) override;
    void OnEraseTabsArea(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    void OnDrawTab(CDC*, CRect, int, BOOL, const CMFCBaseTabCtrl*) override;
    void OnDrawTabCloseButton(CDC*, CRect, const CMFCBaseTabCtrl*, BOOL, BOOL, BOOL) override;
    void OnEraseTabsButton(CDC *, CRect, CMFCButton *, CMFCBaseTabCtrl *) override;
    void OnDrawTabsButtonBorder(CDC*, CRect&, CMFCButton*, UINT, CMFCBaseTabCtrl*) override;
    BOOL OnEraseTabsFrame(CDC *, CRect, const CMFCBaseTabCtrl *) override;
    BOOL AlwaysHighlight3DTabs() const override;
    COLORREF OnFillCommandsListBackground(CDC *, CRect, BOOL) override;
    CSize GetButtonExtraBorder() const override;
    COLORREF OnFillMiniFrameCaption(CDC *, CRect, CPaneFrameWnd *, BOOL) override;
    void OnDrawMiniFrameBorder(CDC*, CPaneFrameWnd*, CRect, CRect) override;
    void OnDrawFloatingToolbarBorder(CDC*, CMFCToolBar*, CRect, CRect) override;
    void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl*, CDC*, CRect&, BOOL, BOOL) override;
    void OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl*, CDC*, CRect&, BOOL) override;
    void OnFillTasksPaneBackground(CDC *, CRect) override;
    void OnDrawTasksGroupCaption(CDC*, CMFCTasksPaneTaskGroup*, BOOL, BOOL, BOOL) override;
    void OnFillTasksGroupInterior(CDC *, CRect, BOOL) override;
    void OnDrawTasksGroupAreaBorder(CDC*, CRect, BOOL, BOOL) override;
    void OnDrawTask(CDC*, CMFCTasksPaneTask*, CImageList*, BOOL, BOOL) override;
    void OnDrawScrollButtons(CDC*, const CRect&, const int, int, BOOL) override;
    void OnDrawExpandingBox(CDC*, CRect, BOOL, COLORREF) override;
    void OnDrawCheckBoxEx(CDC*, CRect, int, BOOL, BOOL, BOOL) override;
    void OnDrawControlBorder(CWnd*) override;
    BOOL OnDrawBrowseButton(CDC *, CRect, CMFCEditBrowseCtrl *, CMFCVisualManager::AFX_BUTTON_STATE, COLORREF &) override;
    void OnDrawSpinButtons(CDC*, CRect, int, BOOL, CMFCSpinButtonCtrl*) override;
    BOOL DrawPushButtonWinXP(CDC *, CRect, CMFCButton *, UINT) override;
    BOOL DrawComboDropButtonWinXP(CDC *, CRect, BOOL, BOOL, BOOL) override;
    BOOL DrawComboBorderWinXP(CDC *, CRect, BOOL, BOOL, BOOL) override;
    void OnErasePopupWindowButton(CDC *, CRect, CMFCDesktopAlertWndButton *) override;
    void OnDrawPopupWindowButtonBorder(CDC*, CRect, CMFCDesktopAlertWndButton*) override;
    BOOL IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton *) const override;
    int GetPopupMenuGap() const override;
    BOOL IsOfficeXPStyleMenus() const override;
    void OnDrawCaptionButtonIcon(CDC *, CMFCCaptionButton *, CMenuImages::IMAGES_IDS, BOOL, BOOL, CPoint) override;
};

class CMFCVisualManagerWindows7 : public CMFCVisualManagerWindows {
    DECLARE_DYNAMIC(CMFCVisualManagerWindows7)
public:
    CMFCVisualManagerWindows7();
    ~CMFCVisualManagerWindows7() override;
    static CObject* AFXAPI CreateObject();
    static int SetStyle(const wchar_t* lpszPath);
    BOOL IsLoaded() const { return m_bLoaded; }
    CMapPtrToPtr& ActivationFlags() const;
protected:
    CGdiObject m_AppCaptionFont;
    CPen m_penSeparatorDark, m_penSeparatorLight;
    BOOL m_bLoaded = FALSE;
    COLORREF m_clrRibbonBarBkgnd = CLR_INVALID;
    alignas(8) unsigned char _styleData[37520 - 592]{};

public:
    // Virtual functions in the order of the public headers.
    virtual void DrawSeparator(CDC *, const CRect &, CPen &, CPen &, BOOL);
    virtual void DrawNcBtn(CDC *, const CRect &, UINT, AFX_BUTTON_STATE, BOOL, BOOL, BOOL);
    virtual void DrawNcText(CDC *, CRect &, const CString &, BOOL, BOOL, BOOL, BOOL, int, COLORREF);
    virtual void CleanUp();
    virtual void OnDrawRadioButton(CDC *, CRect, BOOL, BOOL, BOOL, BOOL);
    void OnUpdateSystemColors() override;
    void OnFillBarBackground(CDC*, CBasePane*, CRect, CRect, BOOL) override;
    void OnDrawMenuBorder(CDC*, CMFCPopupMenu*, CRect) override;
    COLORREF OnDrawMenuLabel(CDC *, CRect) override;
    void OnDrawStatusBarSizeBox(CDC*, CMFCStatusBar*, CRect) override;
    void OnDrawComboDropButton(CDC*, CRect, BOOL, BOOL, BOOL, CMFCToolBarComboBoxButton*) override;
    void OnFillButtonInterior(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnDrawButtonBorder(CDC*, CMFCToolBarButton*, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    void OnHighlightMenuItem(CDC *, CMFCToolBarMenuButton *, CRect, COLORREF &) override;
    BOOL IsHighlightWholeMenuItem() override;
    void OnDrawMenuCheck(CDC*, CMFCToolBarMenuButton*, CRect, BOOL, BOOL) override;
    void OnFillMenuImageRect(CDC *, CMFCToolBarButton *, CRect, CMFCVisualManager::AFX_BUTTON_STATE) override;
    BOOL IsOwnerDrawMenuCheck() override;
    void OnDrawCheckBoxEx(CDC*, CRect, int, BOOL, BOOL, BOOL) override;
    BOOL OnNcPaint(CWnd *, const CObList &, CRect) override;
    BOOL OnNcActivate(CWnd *, BOOL) override;
    COLORREF OnDrawRibbonTabsFrame(CDC*, CMFCRibbonBar*, CRect) override;
    void OnDrawRibbonApplicationButton(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonCategory(CDC*, CMFCRibbonCategory*, CRect) override;
    COLORREF OnDrawRibbonCategoryTab(CDC*, CMFCRibbonTab*, BOOL) override;
    void OnDrawRibbonCategoryScroll(CDC*, CMFCRibbonCategoryScroll*) override;
    COLORREF OnDrawRibbonPanel(CDC*, CMFCRibbonPanel*, CRect, CRect) override;
    void OnDrawRibbonPanelCaption(CDC*, CMFCRibbonPanel*, CRect) override;
    void OnDrawRibbonLaunchButton(CDC *, CMFCRibbonLaunchButton *, CMFCRibbonPanel *) override;
    void OnDrawRibbonDefaultPaneButton(CDC*, CMFCRibbonButton*) override;
    COLORREF OnFillRibbonButton(CDC *, CMFCRibbonButton *) override;
    void OnDrawRibbonButtonBorder(CDC*, CMFCRibbonButton*) override;
    void OnDrawRibbonMenuCheckFrame(CDC *, CMFCRibbonButton *, CRect) override;
    void OnDrawRibbonCaption(CDC*, CMFCRibbonBar*, CRect, CRect) override;
    int GetRibbonQuickAccessToolBarChevronOffset() override { return 13; }
    int GetRibbonQuickAccessToolBarRightMargin() override { return 0; }
    void OnDrawRibbonCaptionButton(CDC*, CMFCRibbonCaptionButton*) override;
    void OnDrawDefaultRibbonImage(CDC *, CRect, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonRecentFilesFrame(CDC *, CMFCRibbonMainPanel *, CRect) override;
    void OnDrawRibbonGalleryButton(CDC *, CMFCRibbonGalleryIcon *) override;
    unsigned long OnDrawRibbonCategoryCaption(CDC*, CMFCRibbonContextCaption*) override;
    COLORREF OnDrawRibbonStatusBarPane(CDC*, CMFCRibbonStatusBar*, CMFCRibbonStatusBarPane*) override;
    void OnDrawRibbonSliderZoomButton(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonSliderChannel(CDC*, CMFCRibbonSlider*, CRect) override;
    void OnDrawRibbonSliderThumb(CDC*, CMFCRibbonSlider*, CRect, BOOL, BOOL, BOOL) override;
    void OnDrawRibbonProgressBar(CDC*, CMFCRibbonProgressBar*, CRect, CRect, BOOL) override;
    void OnFillRibbonQuickAccessToolBarPopup(CDC *, CMFCRibbonPanelMenuBar *, CRect) override;
    int GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu *) const override;
    COLORREF GetRibbonEditBackgroundColor(CMFCRibbonRichEditCtrl *, BOOL, BOOL, BOOL) override;
};

static_assert(sizeof(CMFCBaseVisualManager) == 160 && sizeof(CMFCVisualManager) == 264);
static_assert(sizeof(CMFCVisualManagerOfficeXP) == 528 && sizeof(CMFCVisualManagerOffice2003) == 752);
static_assert(sizeof(CMFCVisualManagerVS2005) == 816 && sizeof(CMFCVisualManagerVS2008) == 824);
static_assert(sizeof(CMFCVisualManagerWindows) == 536 && sizeof(CMFCVisualManagerWindows7) == 37520);
static_assert(sizeof(CMFCVisualManagerOffice2007) == 68264);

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

public:
    const AFX_MSGMAP *GetMessageMap() const override;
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

public:
    const AFX_MSGMAP *GetMessageMap() const override;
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

    BOOL CanBeFloating() const;
    BOOL DoesAllowSiblingBars() const;
    BOOL HasGripper() const;
    DWORD GetPaneAlignment() const;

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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsHorizontal() const;
    virtual BOOL IsDocked() const;
    virtual BOOL IsTabbed() const;
    virtual BOOL IsFloating() const;
    virtual BOOL IsMDITabbed() const;
    virtual BOOL IsResizable() const { return TRUE; }
    virtual BOOL IsVisible() const;
    virtual BOOL DoesAllowDynInsertBefore() const;
    virtual BOOL CanAcceptPane(const CBasePane* pBar) const;
    virtual BOOL CanBeDocked(CBasePane *) const { return FALSE; }
    virtual BOOL CanBeAttached() const;
    virtual BOOL CanBeTabbedDocument() const { return FALSE; }
    virtual DWORD GetCurrentAlignment() const;
    virtual DWORD GetEnabledAlignment() const;
    virtual CWnd *GetDockSiteFrameWnd() const;
    virtual CDockSite *GetParentDockSite() const;
    virtual int GetCaptionHeight() const { return 0; }
    virtual BOOL IsInFloatingMultiPaneFrameWnd() const { return FALSE; }
    virtual BOOL GetRecentVisibleState() const;
    virtual BOOL IsRestoredFromRegistry() const;
    virtual void SetRestoredFromRegistry(BOOL);
    virtual AFX_DOCK_TYPE GetDockingMode() const;
    virtual HICON GetPaneIcon(BOOL);
    virtual DWORD GetPaneStyle() const;
    virtual DWORD GetControlBarStyle() const;
    virtual BOOL CanBeClosed() const;
    virtual BOOL CanFloat() const;
    virtual BOOL CanBeResized() const;
    virtual BOOL CanAutoHide() const;
    virtual BOOL CanFocus() const { return TRUE; }
    virtual BOOL IsAutoHideMode() const { return FALSE; }
    virtual void SetPaneAlignment(DWORD dwAlignment);
    virtual void SetPaneStyle(DWORD);
    virtual void SetControlBarStyle(DWORD);
    virtual void EnableDocking(DWORD);
    virtual void EnableGripper(BOOL) { }
    virtual void OnDrawCaption() { }
    virtual BOOL DockPane(CBasePane *, LPCRECT, AFX_DOCK_METHOD) { return FALSE; }
    virtual BOOL FloatPane(CRect, AFX_DOCK_METHOD, bool) { return FALSE; }
    virtual BOOL DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL) { return FALSE; }
    virtual void OnMovePaneDivider(CPaneDivider *) { }
    virtual CSize StretchPane(int, BOOL) { return CSize(0, 0); }
    virtual void AdjustLayout() { }
    virtual void RecalcLayout();
    virtual CPaneFrameWnd *CreateDefaultMiniframe(CRect) { return nullptr; }
    virtual void OnRemoveFromMiniFrame(CPaneFrameWnd *) { }
    virtual void OnBeforeChangeParent(CWnd *, BOOL) { }
    virtual void OnAfterChangeParent(CWnd *) { }
    virtual void ShowPane(BOOL, BOOL, BOOL);
    virtual CPaneFrameWnd *GetParentMiniFrame(BOOL) const;
    virtual BOOL LoadState(LPCTSTR, int, UINT);
    virtual BOOL SaveState(LPCTSTR, int, UINT);
    virtual HDWP MoveWindow(const CRect &, BOOL, HDWP);
    virtual void* SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags, void* pExtra);
    virtual void CopyState(CBasePane *);
    virtual void UndockPane(BOOL) { }
    virtual void OnUpdateCmdUI(CFrameWnd *, BOOL) { }
    virtual void OnPaneContextMenu(CWnd *, CPoint);
    virtual BOOL HideInPrintPreviewMode() const { return TRUE; }
    virtual BOOL CreateEx(DWORD, LPCTSTR, LPCTSTR, DWORD, const RECT &, CWnd *, UINT, DWORD, CCreateContext *);
    virtual BOOL OnSetAccData(long);
    virtual BOOL IsAccessibilityCompatible();
    virtual void AccNotifyObjectFocusEvent(int) { }
    virtual CSize CalcFixedLayout(BOOL bStretch, BOOL bHorz);
    virtual void DoPaint(CDC *);
    virtual void AdjustDockingLayout(HDWP);
    void Serialize(CArchive&) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    HRESULT get_accParent(IDispatch**) override;
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT get_accName(VARIANT, BSTR*) override;
    HRESULT get_accValue(VARIANT, BSTR*) override;
    HRESULT get_accDescription(VARIANT, BSTR*) override;
    HRESULT get_accRole(VARIANT, VARIANT*) override;
    HRESULT get_accState(VARIANT, VARIANT*) override;
    HRESULT get_accHelp(VARIANT, BSTR*) override;
    HRESULT get_accHelpTopic(BSTR*, VARIANT, LONG*) override;
    HRESULT get_accKeyboardShortcut(VARIANT, BSTR*) override;
    HRESULT get_accFocus(VARIANT*) override;
    HRESULT get_accSelection(VARIANT*) override;
    HRESULT get_accDefaultAction(VARIANT, BSTR*) override;
    HRESULT accSelect(LONG, VARIANT) override;
    HRESULT accLocation(LONG*, LONG*, LONG*, LONG*, VARIANT) override;
    HRESULT accHitTest(LONG, LONG, VARIANT*) override;
    BOOL PreTranslateMessage(MSG*) override;
    LRESULT WindowProc(UINT, WPARAM, LPARAM) override;
    BOOL CanBeDocked() const;
};                                            // 0x1A8 424

//=============================================================================
// CPane - Standard docking pane
//=============================================================================
class CPane : public CBasePane {
    DECLARE_DYNAMIC(CPane)
public:
    CPane();
    virtual ~CPane();

    BOOL CanBeDocked() const;
    virtual BOOL CanFloat() const override;
    virtual void RecalcLayout() override;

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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsDragMode() const;
    virtual void GetMinSize(CSize& size) const { size = m_sizeMin; }
    virtual int GetResizeStep() const { return -1; }
    virtual int GetAvailableExpandSize() const;
    virtual int GetAvailableStretchSize() const;
    virtual BOOL DoesAllowSiblingBars() const;
    virtual void CopyState(CPane *);
    virtual BOOL AllowShowOnPaneMenu() const { return TRUE; }
    virtual void GetPaneName(CString &) const;
    virtual void SetActiveInGroup(BOOL);
    virtual void SetExclusiveRowMode(BOOL);
    virtual BOOL GetExclusiveRowMode() const;
    virtual void PrepareToDock(CDockSite *, AFX_DOCK_METHOD);
    virtual BOOL DockByMouse(CBasePane *);
    virtual CSize CalcSize(BOOL) { return CSize(0, 0); }
    virtual CSize MovePane(CRect, BOOL, HDWP &);
    virtual int StretchPaneDeferWndPos(int, HDWP &);
    virtual CPane *DockPaneStandard(BOOL &);
    virtual AFX_CS_STATUS IsChangeState(int, CBasePane **) const;
    virtual void SetDockState(CDockingManager *);
    virtual void OnProcessDblClk();
    virtual BOOL OnBeforeFloat(CRect &, AFX_DOCK_METHOD);
    virtual void OnAfterFloat();
    virtual BOOL Create(LPCTSTR, DWORD, const RECT &, CWnd *, UINT, DWORD, CCreateContext *);
    virtual BOOL CreateEx(DWORD, LPCTSTR, DWORD, const RECT &, CWnd *, UINT, DWORD, CCreateContext *);
    virtual CSize CalcAvailableSize(CRect);
    virtual void AdjustSizeImmediate(BOOL);
    virtual void ToggleAutoHide() { }
    virtual void OnPressCloseButton();
    virtual void ConvertToTabbedDocument(BOOL);
    virtual BOOL OnShowControlBarMenu(CPoint);
    virtual BOOL OnBeforeShowPaneMenu(CMenu &) { return TRUE; }
    virtual BOOL OnAfterShowPaneMenu(int) { return TRUE; }
    virtual void OnContinueMoving();
    virtual void OnDrawDragRect(LPCRECT, LPCRECT) { }
    virtual BOOL OnBeforeDock(CBasePane **, LPCRECT, AFX_DOCK_METHOD);
    virtual void OnAfterDock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) { }
    virtual void OnBeforeStretch(int &) { }
    virtual void OnAfterStretch(int) { }
    virtual void RemoveFromMiniframe(CWnd *, AFX_DOCK_METHOD);
    virtual void SetDragMode(BOOL);
    virtual BOOL Dock(CBasePane *, LPCRECT, AFX_DOCK_METHOD);
    virtual void EnterDragMode(BOOL);
    virtual void OnRTLChanged(BOOL);
    virtual void StoreRecentDockSiteInfo();
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL IsTabbed() const override;
    BOOL IsResizable() const override { return FALSE; }
    BOOL CanBeDocked(CBasePane *) const override;
    BOOL CanBeTabbedDocument() const override;
    BOOL IsInFloatingMultiPaneFrameWnd() const override { return FALSE; }
    BOOL DockPane(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    BOOL FloatPane(CRect, AFX_DOCK_METHOD, bool) override;
    BOOL DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL) override { return FALSE; }
    CPaneFrameWnd *CreateDefaultMiniframe(CRect) override;
    void OnBeforeChangeParent(CWnd *, BOOL) override;
    void OnAfterChangeParent(CWnd *) override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void UndockPane(BOOL) override;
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
    BOOL IsAutoHideMode() const;
    BOOL IsTabbed() const;
    CMFCAutoHideBar* BeginAutoHide(CDockingManager& manager, DWORD alignment, CMFCAutoHideBar* bar, BOOL useTimer);
    void EndAutoHide(BOOL restoreWindow);
    void OnTimer(UINT_PTR timer);
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void OnNcCalcSize(BOOL validRects, NCCALCSIZE_PARAMS* params);
    void OnNcPaint();
    LRESULT OnNcHitTest(CPoint point);
    void OnNcMouseMove(UINT hit, CPoint point);
    void OnNcLButtonDown(UINT hit, CPoint point);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    void OnCancelMode();
    LRESULT OnCaptureChanged(WPARAM, LPARAM);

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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL Create(LPCTSTR, CWnd *, const RECT &, BOOL, UINT, DWORD, DWORD, DWORD, CCreateContext *);
    virtual BOOL Create(LPCTSTR, CWnd *, CSize, BOOL, UINT, DWORD, DWORD, DWORD);
    virtual BOOL CreateEx(DWORD, LPCTSTR, CWnd *, const RECT &, BOOL, UINT, DWORD, DWORD, DWORD, CCreateContext *);
    virtual void GetTabArea(CRect &, CRect &) const;
    virtual BOOL IsTabLocationBottom() const { return TRUE; }
    virtual int HitTest(CPoint, BOOL);
    virtual BOOL CanAcceptMiniFrame(CPaneFrameWnd *) const;
    virtual BOOL HasAutoHideMode() const { return TRUE; }
    virtual BOOL IsAutohideAllEnabled() const;
    virtual void Slide(BOOL, BOOL);
    virtual AFX_CS_STATUS GetDockingStatus(CPoint, int);
    virtual CDockablePane *AttachToTabWnd(CDockablePane *, AFX_DOCK_METHOD, BOOL, CDockablePane **);
    virtual CTabbedPane *CreateTabbedPane();
    virtual BOOL DockToWindow(CDockablePane *, DWORD, LPCRECT);
    virtual BOOL DockPaneContainer(CPaneContainerManager &, DWORD, AFX_DOCK_METHOD);
    virtual void OnAfterDockFromMiniFrame();
    virtual void UnSetAutoHideMode(CDockablePane *);
    virtual BOOL DockToRecentPos();
    virtual CMFCAutoHideBar* SetAutoHideMode(BOOL mode, DWORD alignment, CMFCAutoHideBar* bar = nullptr,
    BOOL useTimer = TRUE);
    virtual BOOL IsHideInAutoHideMode() const;
    virtual UINT GetAHSlideMode() const;
    virtual void CopyState(CDockablePane *);
    virtual void StoreRecentTabRelatedInfo();
    virtual void OnPressButtons(UINT) { }
    virtual void DrawCaption(CDC *, CRect);
    virtual void AdjustPaneToPaneContainer(CPaneDivider *);
    virtual void OnTrackCaptionButtons(CPoint);
    virtual void StopCaptionButtonsTracking();
    virtual void SetCaptionButtons();
    virtual BOOL CheckAutoHideCondition();
    virtual BOOL CheckStopSlideCondition(BOOL);
    virtual void OnSlide(BOOL);
    BOOL PreTranslateMessage(MSG*) override;
    BOOL IsDocked() const override;
    BOOL IsResizable() const override { return TRUE; }
    BOOL IsVisible() const override;
    BOOL CanAcceptPane(const CBasePane*) const override;
    int GetCaptionHeight() const override;
    BOOL IsInFloatingMultiPaneFrameWnd() const override;
    void EnableGripper(BOOL) override;
    BOOL DockToFrameWindow(DWORD, LPCRECT, DWORD, CBasePane *, int, BOOL) override;
    void OnBeforeChangeParent(CWnd *, BOOL) override;
    void OnAfterChangeParent(CWnd *) override;
    void ShowPane(BOOL, BOOL, BOOL) override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void UndockPane(BOOL) override;
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    BOOL IsAccessibilityCompatible() override { return FALSE; }
    CPane *DockPaneStandard(BOOL &) override;
    AFX_CS_STATUS IsChangeState(int, CBasePane **) const override;
    BOOL OnBeforeFloat(CRect &, AFX_DOCK_METHOD) override;
    void ToggleAutoHide() override;
    void OnPressCloseButton() override;
    void ConvertToTabbedDocument(BOOL) override;
    void OnContinueMoving() override { }
    void OnDrawDragRect(LPCRECT, LPCRECT) override;
    void OnAfterDock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    BOOL Dock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    void EnterDragMode(BOOL) override;
    void StoreRecentDockSiteInfo() override;
};

//=============================================================================
// CMFCToolBarButton
//=============================================================================
class CToolTipCtrl;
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
    virtual BOOL OnToolHitTest(const CWnd* window, TOOLINFOW* info);
    virtual void SaveBarState() {}
    virtual void OnShow(BOOL) {}
    virtual const CRect GetInvalidateRect() const { return m_rect; }
    virtual void SetStyle(UINT style) { m_nStyle = style; }
    virtual void ResetImageToDefault();
    virtual BOOL CompareWith(const CMFCToolBarButton& other) const { return m_nID == other.m_nID; }
    virtual void EnableWindow(BOOL enable = TRUE) {
        if (HWND window = GetHwnd()) ::EnableWindow(window, enable);
    }
    virtual BOOL IsWindowVisible() {
        HWND window = GetHwnd();
        return window && (::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE);
    }
    virtual BOOL IsOwnerOf(HWND window) {
        HWND control = GetHwnd();
        return control && (control == window || ::IsChild(control, window));
    }
    virtual BOOL HasFocus() const {
        HWND control = const_cast<CMFCToolBarButton*>(this)->GetHwnd();
        HWND focus = ::GetFocus();
        return control && (control == focus || ::IsChild(control, focus));
    }
    virtual BOOL OnGetCustomToolTipText(CString&) { return FALSE; }
    virtual BOOL OnUpdateToolTip(CWnd*, int, CToolTipCtrl&, CString&) { return FALSE; }
    virtual BOOL IsFirstInGroup() const;
    virtual BOOL IsLastInGroup() const;
    virtual BOOL SetACCData(CWnd* parent, CAccessibilityData& data);
    virtual int GetAccCount();
    virtual void SetImage(int image);
    virtual void SetRadio() {}
    virtual BOOL IsExtraSize() const { return m_bExtraSize; }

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

namespace openmfc::detail {
// CMap<int,int,int,int> and its UINT-valued counterpart share the SDK x64
// layout. Each toolbar tab, list-box button or hidden accelerator maps
// a 32-bit key to one 32-bit value. Each entry begins with the public key/value pair.
class ButtonIndexMap final : public CObject {
public:
    ~ButtonIndexMap() override;
    void Serialize(CArchive& archive) override;
    template<class Callback> void ForEach(Callback callback) const {
        if (!buckets) return;
        for (UINT bucket = 0; bucket != capacity; ++bucket)
            for (auto* entry = buckets[bucket]; entry; entry = entry->next)
                callback(entry->button, entry->value);
    }
    void Clear();
    void Add(int button, int value);
    void Remove(int button);
    int Lookup(int button, int missing = -1) const;

private:
    struct Entry {
        int button;
        int value;
        Entry* next;
        UINT hash;
    };
    static_assert(sizeof(Entry) == 24);
    Entry** buckets = nullptr;
    UINT capacity = 17;
    INT_PTR count = 0;
    Entry* freeList = nullptr;
    CPlex* blocks = nullptr;
    INT_PTR blockSize = 10;
};
static_assert(sizeof(ButtonIndexMap) == 0x38);

} // namespace openmfc::detail

//=============================================================================
// CMFCToolBarImages - Feature Pack toolbar image collection
//=============================================================================
class CMFCToolBarImages {
public:
    CMFCToolBarImages();
    explicit CMFCToolBarImages(BOOL delayInit);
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
    void CommonInit(BOOL delayInit);

    int GetCount() const;
    BOOL IsValid() const;
    CSize GetImageSize(BOOL destination = FALSE) const { return destination ? m_sizeImageDest : m_sizeImage; }
    HBITMAP GetImageWell() const { return m_hbmImageWell; }
    void SetImageSize(SIZE size, BOOL updateCount = FALSE);
    COLORREF SetTransparentColor(COLORREF color);
    BOOL SmoothResize(double scale);
    BOOL ConvertTo32Bits(COLORREF transparent = CLR_INVALID);
    BOOL GrayImages(int luminance);
    void AdaptColors(COLORREF base, COLORREF tone);
    void OnSysColorChange();
    BOOL Mirror();
    BOOL MirrorVert();
    HBITMAP GetMask(int index);
    void CreateMask(int index, BOOL highlight, BOOL shadow);
    int GetResourceOffset(UINT resourceID) const;
    UINT SingleResourceID() const {
        return m_lstOrigResIds.GetCount() == 1 ? m_lstOrigResIds.GetHead() : 0;
    }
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
    friend class CMFCControlRenderer;
    friend class CMFCShadowRenderer;
    BOOL LoadRenderer(const wchar_t* name, CSize frame);
    void ReleaseImageWell();
    void ClearResources();
    int StoreImageStrip(HBITMAP bitmap, BOOL append, const CSize* cellSize = nullptr);

protected:
    void InitMembers(BOOL delayInit);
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
    CList<UINT, UINT> m_lstOrigResIds;                   // 0x0F0
    CList<HINSTANCE, HINSTANCE> m_lstOrigResInstances;  // 0x128
    openmfc::detail::ButtonIndexMap m_mapOrigResOffsets; // 0x160
};
// CMFCBaseToolBar - intermediate base between CPane and CMFCToolBar
//=============================================================================
// Retail declares CMFCToolBar : CMFCBaseToolBar : CPane. OpenMFC previously
// derived CMFCToolBar straight from CBasePane, skipping two levels. The
// harvested sizeof(CMFCBaseToolBar) is 1016 -- identical to CPane -- so it
// adds no data of its own, but it must exist for the RTTI base chain and for
// anything that up-casts through it.
class CMFCBaseToolBar : public CPane {
    DECLARE_DYNCREATE(CMFCBaseToolBar)
public:
    CMFCBaseToolBar();
    virtual ~CMFCBaseToolBar();

public:
    const AFX_MSGMAP *GetMessageMap() const override;
    AFX_DOCK_TYPE GetDockingMode() const override;
    void OnAfterChangeParent(CWnd *) override;
    void GetMinSize(CSize&) const override;
    BOOL OnShowControlBarMenu(CPoint) override { return FALSE; }
    void OnAfterStretch(int) override;
};  // sizeof 1016, same as CPane

class CMFCToolBar : public CMFCBaseToolBar {
    DECLARE_SERIAL(CMFCToolBar)
public:
    CMFCToolBar();
    virtual ~CMFCToolBar();
    void Serialize(CArchive& archive) override;


    void DoPaint(CDC* dc);
    int ReplaceButton(UINT nID, const CMFCToolBarButton& button, BOOL replaceAll = FALSE);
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
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    void OnToolbarCommand(UINT command);
    INT_PTR OnToolHitTest(CPoint point, TOOLINFOW* info) const override;
    BOOL OnNeedTipText(UINT id, NMHDR* header, LRESULT* result);
    LRESULT OnUpdateToolTips(WPARAM types, LPARAM);
    void UpdateTooltips();
    void OnContextMenu(CWnd* source, CPoint point);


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
    CToolTipCtrl*      m_pToolTip;         // 0x12E8 4840
    CMFCToolBarButton* m_pDragButton;      // 0x12F0 4848
    CMFCToolBar*       m_pBrotherToolBar;  // 0x12F8 4856
    CMFCToolBarButton* m_pCustomizeBtn;    // 0x1300 4864

    UINT m_uiOriginalResID;                // 0x1308 4872
    HWND m_hwndLastFocus;                  // 0x1310 4880

    // CMap<UINT, UINT&, CMFCToolBarButton*, CMFCToolBarButton*&>; internals not
    // modelled, harvested size 56 pins the end of the object at 4944.
    char m_AccelKeys[56];                  // 0x1318 4888

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_TOOLBAR);
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwCtrlStyle, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect rcBorders = CRect(0,0,0,0), UINT nID = AFX_IDW_TOOLBAR);
    virtual void ResetImages();
    virtual BOOL LoadBitmapW(UINT, UINT, UINT, BOOL, UINT, UINT);
    virtual BOOL LoadToolBar(UINT uiResID, UINT uiColdResID = 0, UINT uiMenuResID = 0, BOOL bLocked = FALSE, UINT uiDisabledResID = 0, UINT uiMenuDisabledResID = 0, UINT uiHotResID = 0);
    virtual BOOL LoadBitmapEx(CMFCToolBarInfo &, BOOL);
    virtual BOOL LoadToolBarEx(UINT, CMFCToolBarInfo &, BOOL);
    virtual BOOL SetButtons(const UINT* lpIDArray, int nIDCount, BOOL bImages = TRUE);
    virtual int InsertButton(const CMFCToolBarButton &, INT_PTR);
    virtual int InsertButton(CMFCToolBarButton *, int);
    virtual int InsertSeparator(INT_PTR);
    virtual BOOL RemoveButton(int);
    virtual void RemoveAllButtons();
    virtual int GetRowHeight() const;
    virtual int GetColumnWidth() const;
    virtual BOOL IsButtonExtraSizeAvailable() const { return TRUE; }
    virtual void Deactivate();
    virtual void RestoreFocus();
    virtual BOOL IsResourceChanged() const;
    virtual void GetItemRect(int, LPRECT) const;
    virtual void GetInvalidateItemRect(int, LPRECT) const;
    virtual void SetButtonStyle(int, UINT);
    virtual BOOL AllowChangeTextLabels() const { return TRUE; }
    virtual BOOL OnBeforeRemoveButton(CMFCToolBarButton *, DROPEFFECT) { return TRUE; }
    virtual BOOL RemoveStateFromRegistry(LPCTSTR, int, UINT);
    virtual BOOL CanBeRestored() const;
    virtual BOOL RestoreOriginalState();
    virtual void OnReset() { }
    virtual int HitTest(CPoint);
    virtual BOOL TranslateChar(UINT);
    virtual BOOL PrevMenu();
    virtual BOOL NextMenu();
    virtual BOOL OnSetDefaultButtonText(CMFCToolBarButton *);
    virtual void OnFillBackground(CDC *) { }
    virtual void OnGlobalFontsChanged();
    virtual BOOL OnUserToolTip(CMFCToolBarButton *, CString &) const;
    virtual void OnChangeHot(int);
    virtual void OnChangeVisualManager();
    virtual CSize CalcLayout(DWORD, int);
    virtual BOOL DrawButton(CDC *, CMFCToolBarButton *, CMFCToolBarImages *, BOOL, BOOL);
    virtual void DrawDragCursor(CDC *);
    virtual CWnd *GetCommandTarget() const;
    virtual int AccGetButtonsCount();
    virtual BOOL OnDrop(COleDataObject *, DROPEFFECT, CPoint);
    virtual DROPEFFECT OnDragEnter(COleDataObject *, DWORD, CPoint);
    virtual void OnDragLeave();
    virtual DROPEFFECT OnDragOver(COleDataObject *, DWORD, CPoint);
    virtual BOOL NotifyControlCommand(CMFCToolBarButton *, BOOL, int, WPARAM, LPARAM);
    virtual int FindDropIndex(const CPoint, CRect &) const;
    virtual void AdjustLocations();
    virtual BOOL OnSendCommand(const CMFCToolBarButton *) { return FALSE; }
    virtual BOOL AllowSelectDisabled() const { return FALSE; }
    virtual BOOL AllowShowOnList() const { return TRUE; }
    virtual BOOL AlwaysSaveSelection() const { return FALSE; }
    virtual void DrawSeparator(CDC *, const CRect &, BOOL);
    virtual CMFCToolBarButton *CreateDroppedButton(COleDataObject *);
    virtual BOOL OnKey(UINT) { return FALSE; }
    virtual void OnCustomizeMode(BOOL);
    virtual BOOL EnableContextMenuItems(CMFCToolBarButton *, CMenu *);
    virtual BOOL IsPureMenuButton(CMFCToolBarButton *) const;
    virtual void OnCalcSeparatorRect(CMFCToolBarButton *, CRect &, BOOL);
    virtual void AddRemoveSeparator(const CMFCToolBarButton *, const CPoint &, const CPoint &);
    virtual void ShowCommandMessageString(UINT);
    virtual int CalcMaxButtonHeight();
    virtual BOOL AllowAltCustomization() const { return TRUE; }
    virtual void OnAfterButtonDelete();
    virtual void SaveOriginalState(CSettingsStore &);
    virtual BOOL LoadLastOriginalState(CSettingsStore &);
    virtual BOOL SmartUpdate(const CObList &);
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT accNavigate(LONG, VARIANT, VARIANT*) override;
    HRESULT accHitTest(LONG, LONG, VARIANT*) override;
    HRESULT accDoDefaultAction(VARIANT) override;
    BOOL PreTranslateMessage(MSG*) override;
    BOOL IsFloating() const override;
    BOOL CanBeClosed() const override;
    BOOL CanFocus() const override { return FALSE; }
    CSize StretchPane(int, BOOL) override;
    void OnBeforeChangeParent(CWnd *, BOOL) override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    BOOL OnSetAccData(long) override;
    void AccNotifyObjectFocusEvent(int) override;
    CSize CalcSize(BOOL) override;
    void OnAfterFloat() override;
    void OnAfterDock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    BOOL LoadBitmap(UINT nIDResource);
};                                         // 0x1350 4944

//=============================================================================
// CMFCMenuBar - Feature Pack menu bar
//=============================================================================
class CMFCMenuBar : public CMFCToolBar {
    DECLARE_SERIAL(CMFCMenuBar)
public:
    CMFCMenuBar();
    virtual ~CMFCMenuBar();

    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_TOOLBAR) override;
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwCtrlStyle, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect rcBorders = CRect(0,0,0,0), UINT nID = AFX_IDW_TOOLBAR) override;
    CMFCToolBarButton* GetMenuItem(int nIndex) const;
    virtual CSize CalcLayout(DWORD dwMode, int nLength = -1);
    virtual void AdjustLocations();
    static CFont& GetMenuFont(BOOL bHorz = TRUE);

    BOOL m_bAutoDocMenus = TRUE;
    BOOL m_bClearHashOnClose = FALSE;
    CWnd* m_pParentWnd = nullptr;
    HMENU m_hMenu = nullptr;
    HMENU m_hDefaultMenu = nullptr;
    HMENU m_hSysMenu = nullptr;
    HICON m_hSysIcon = nullptr;
    UINT m_uiDefMenuResId = 0;
    UINT m_nHelpComboID = 0;
    int m_nSystemButtonsNum = 0;
    int m_nSystemButtonsNumSaved = 0;
    int m_nHelpComboWidth = 0;
    BOOL m_bMaximizeMode = FALSE;
    BOOL m_bHaveButtons = FALSE;
    BOOL m_bForceDownArrows = FALSE;
    CSize m_szSystemButton{};
    CString m_strHelpComboPrompt;
    CMFCToolBarsMenuPropertyPage* m_pMenuPage = nullptr;
    CRuntimeClass* m_pMenuButtonRTC = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual void CreateFromMenu(HMENU hMenu, BOOL bDefaultMenu = FALSE, BOOL bForceUpdate = FALSE);
    virtual BOOL BuildOrigItems(UINT);
    virtual void OnDefaultMenuLoaded(HMENU) { }
    const AFX_MSGMAP *GetMessageMap() const override;
    INT_PTR OnToolHitTest(CPoint, TOOLINFOW*) const override;
    BOOL PreTranslateMessage(MSG*) override;
    BOOL CanBeClosed() const override { return FALSE; }
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    CSize CalcFixedLayout(BOOL, BOOL) override;
    int GetAvailableExpandSize() const override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    void ResetImages() override;
    int GetRowHeight() const override;
    int GetColumnWidth() const override;
    BOOL IsButtonExtraSizeAvailable() const override { return FALSE; }
    BOOL AllowChangeTextLabels() const override { return FALSE; }
    BOOL CanBeRestored() const override { return TRUE; }
    BOOL RestoreOriginalState() override;
    BOOL OnSetDefaultButtonText(CMFCToolBarButton *) override;
    void OnChangeHot(int) override;
    int FindDropIndex(const CPoint, CRect &) const override;
    BOOL OnSendCommand(const CMFCToolBarButton *) override;
    BOOL IsPureMenuButton(CMFCToolBarButton *) const override;
    int CalcMaxButtonHeight() override;
};
static_assert(offsetof(CMFCMenuBar, m_hMenu) == 0x1360);
static_assert(offsetof(CMFCMenuBar, m_uiDefMenuResId) == 0x1380);
static_assert(offsetof(CMFCMenuBar, m_bMaximizeMode) == 0x1394);
static_assert(offsetof(CMFCMenuBar, m_bForceDownArrows) == 0x139c);
static_assert(offsetof(CMFCMenuBar, m_pMenuPage) == 0x13b0);
static_assert(sizeof(CMFCMenuBar) == 0x13c0);

//=============================================================================

class CMFCControlRendererInfo {
public:
    CMFCControlRendererInfo();
    CMFCControlRendererInfo(const CMFCControlRendererInfo& src);
    CMFCControlRendererInfo(UINT nID, const CRect& rectImage, const CRect& rectCorners,
                            const CRect& rectSides, const CRect& rectInter);
    CMFCControlRendererInfo(UINT nID, DWORD clrTransparent, const CRect& rectImage,
                            const CRect& rectCorners, const CRect& rectSides,
                            const CRect& rectInter, BOOL bPreMultiplyCheck = TRUE);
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

    UINT m_uiBmpResID;
    CString m_strBmpResID;
    CRect m_rectImage;
    CRect m_rectCorners;
    CRect m_rectSides;
    CRect m_rectInter;
    COLORREF m_clrTransparent;
    BOOL m_bPreMultiplyCheck;
};

class CMFCControlRenderer : public CObject {
    DECLARE_DYNCREATE(CMFCControlRenderer)
public:
    CMFCControlRenderer();
    virtual ~CMFCControlRenderer();
    virtual BOOL Create(const CMFCControlRendererInfo& info, BOOL bFlip = FALSE);
    virtual void Draw(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void DrawFrame(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void FillInterior(CDC* pDC, CRect rect, UINT index = 0, BYTE alphaSrc = 255);
    virtual void FillInterior(CDC* pDC, CRect rect, int alignHorz, int alignVert,
                              UINT index = 0, BYTE alphaSrc = 255);
    virtual void OnSysColorChange();
    virtual void Mirror();
    virtual void CleanUp();
    BOOL SmoothResize(double dblImageScale);
    const CMFCControlRendererInfo& GetParams() const { return m_Params; }
    int GetImageCount() const;
    BOOL IsMirror() const { return m_bMirror; }
    BOOL IsScaled() const { return m_bIsScaled; }
    BOOL IsValid() const { return m_Bitmap.IsValid(); }

protected:
    void DrawSlice(CDC* dc, CRect dest, CRect source, UINT index, BYTE alpha, int x = 3, int y = 3);
    void DrawFrameSlices(CDC* dc, CRect rect, UINT index, BYTE alpha, bool shadow);
    CMFCToolBarImages m_Bitmap;
    CMFCControlRendererInfo m_Params;
    BOOL m_bMirror;
    BOOL m_bIsScaled;
};

class CMFCShadowRenderer : public CMFCControlRenderer {
    DECLARE_DYNCREATE(CMFCShadowRenderer)
public:
    virtual BOOL Create(int depth, COLORREF base, int minBrightness = 0, int maxBrightness = 100);
    void Draw(CDC* dc, CRect rect, UINT index = 0, BYTE alpha = 255) override;
    void DrawFrame(CDC* dc, CRect rect, UINT index = 0, BYTE alpha = 255) override;
    void OnSysColorChange() override;

protected:
    BOOL Create(const CMFCControlRendererInfo&, BOOL) override;
};

//=============================================================================
// CMFCRibbonBaseElement - Ribbon element base
//=============================================================================
// Ribbon elements, panels and categories expose themselves to accessibility
// clients through this class.
class CMFCBaseAccessibleObject : public CCmdTarget {
public:
    CMFCBaseAccessibleObject();
    ~CMFCBaseAccessibleObject() override;
    CRuntimeClass* GetRuntimeClass() const override;

    CAccessibilityData m_AccData;
    void* m_xAccessible = nullptr;   // IAccessible interface part

public:
    // Virtual functions in the order of the public headers.
    virtual HRESULT get_accParent(IDispatch **);
    virtual HRESULT get_accChildCount(long *);
    virtual HRESULT get_accChild(VARIANT, IDispatch **);
    virtual HRESULT get_accName(VARIANT, BSTR *);
    virtual HRESULT get_accValue(VARIANT, BSTR *);
    virtual HRESULT get_accDescription(VARIANT, BSTR *);
    virtual HRESULT get_accRole(VARIANT, VARIANT *);
    virtual HRESULT get_accState(VARIANT, VARIANT *);
    virtual HRESULT get_accHelp(VARIANT, BSTR *);
    virtual HRESULT get_accHelpTopic(BSTR *, VARIANT, long *);
    virtual HRESULT get_accKeyboardShortcut(VARIANT, BSTR *);
    virtual HRESULT get_accFocus(VARIANT *);
    virtual HRESULT get_accSelection(VARIANT *);
    virtual HRESULT get_accDefaultAction(VARIANT, BSTR *);
    virtual HRESULT accSelect(long, VARIANT);
    virtual HRESULT accLocation(long *, long *, long *, long *, VARIANT);
    virtual HRESULT accNavigate(long, VARIANT, VARIANT *);
    virtual HRESULT accHitTest(long, long, VARIANT *);
    virtual HRESULT accDoDefaultAction(VARIANT);
    virtual HRESULT put_accName(VARIANT, BSTR);
    virtual HRESULT put_accValue(VARIANT, BSTR);
    virtual CWnd *GetParentWnd() const { return nullptr; }
    virtual BOOL OnSetAccData(long);
    virtual BOOL SetACCData(CWnd *, CAccessibilityData &);
    const AFX_INTERFACEMAP*GetInterfaceMap() const override;
};
static_assert(sizeof(CMFCBaseAccessibleObject) == 0xa0);

class CMFCRibbonPanelMenuBar;

// The members of CMFCRibbonBaseElement. They are two plain bases, so that code
// that handles only the state of an element can name its type.
struct CMFCRibbonElementTexts {
    CString m_strText;                              // 0x0a0
    CString m_strKeys;
    CString m_strMenuKeys;
    CString m_strToolTip;
    CString m_strDescription;
};
struct CMFCRibbonElementState {
    RECT rect{};                                    // 0x0c8 m_rect
    CMFCRibbonBar* pRibbonBar = nullptr;            // 0x0d8 m_pRibbonBar
    CMFCRibbonCategory* pParent = nullptr;          // 0x0e0 m_pParent
    CMFCRibbonBaseElement* pOriginal = nullptr;     // 0x0e8 m_pOriginal
    CMFCRibbonButtonsGroup* pParentGroup = nullptr; // 0x0f0 m_pParentGroup
    CMFCRibbonPanelMenuBar* pParentMenu = nullptr;  // 0x0f8 m_pParentMenu
    int location = 0;                               // 0x100 m_Location
    CMFCPopupMenu* pPopupMenu = nullptr;            // 0x108 m_pPopupMenu
    DWORD_PTR dwData = 0;                           // 0x110 m_dwData
    UINT m_nID = 0;                                 // 0x118
    int m_nRow = -1;                                // 0x11c
    int m_nImageOffset = 0;                         // 0x120
    BOOL bTextAlwaysOnRight = FALSE;                // 0x124 m_bTextAlwaysOnRight, and so on
    BOOL bDontNotify = FALSE;                       // 0x128
    BOOL bCompactMode = FALSE;                      // 0x12c
    BOOL bIntermediateMode = FALSE;                 // 0x130
    BOOL bFloatyMode = FALSE;                       // 0x134
    BOOL bQuickAccessMode = FALSE;                  // 0x138
    BOOL bIsHighlighted = FALSE;                    // 0x13c
    BOOL bIsFocused = FALSE;                        // 0x140
    BOOL bIsPressed = FALSE;                        // 0x144
    BOOL bIsDisabled = FALSE;                       // 0x148
    BOOL bIsChecked = FALSE;                        // 0x14c
    BOOL bIsRadio = FALSE;                          // 0x150
    BOOL bIsDroppedDown = FALSE;                    // 0x154
    BOOL bShowGroupBorder = FALSE;                  // 0x158
    BOOL bIsVisible = TRUE;                         // 0x15c
    BOOL bIsDefaultMenuLook = FALSE;                // 0x160
    BOOL bIsAlwaysLarge = FALSE;                    // 0x164
    BOOL bDrawDefaultIcon = TRUE;                   // 0x168
    BOOL bIsOnPaletteTop = FALSE;                   // 0x16c
    BOOL bOnBeforeShowItemMenuIsSent = FALSE;       // 0x170
    BOOL bEnableUpdateTooltipInfo = TRUE;           // 0x174
    BOOL bEnableTooltipInfoShortcut = TRUE;         // 0x178
    BOOL bIsTabElement = FALSE;                     // 0x17c
};
static_assert(sizeof(CMFCRibbonElementTexts) == 0x28 && sizeof(CMFCRibbonElementState) == 0xb8);

class CMFCRibbonBaseElement : public CMFCBaseAccessibleObject, public CMFCRibbonElementTexts,
                              public CMFCRibbonElementState {
    DECLARE_DYNAMIC(CMFCRibbonBaseElement)
public:
    enum RibbonImageType { RibbonImageLarge = 0, RibbonImageSmall = 1 };

    CMFCRibbonBaseElement();
    virtual ~CMFCRibbonBaseElement();

    CMFCRibbonCategory* GetParentCategory() const;
    CMFCRibbonBar* GetTopLevelRibbonBar() const;
    CMFCRibbonBaseElement* GetOriginal() const;

    UINT GetID() const;
    CString GetText() const;
    const CString& ToolTip() const { return m_strToolTip; }
    const CString& Description() const { return m_strDescription; }

public:
    // Virtual functions in the order of the public headers.
    virtual void SetID(UINT nID);
    virtual void SetText(const wchar_t* lpszText);
    virtual void SetKeys(LPCTSTR, LPCTSTR);
    virtual void SetTextAlwaysOnRight(BOOL);
    virtual CString GetToolTipText() const;
    virtual CString GetDescription() const;
    virtual void SetToolTipText(LPCWSTR text) { m_strToolTip = text ? text : L""; }
    virtual void SetDescription(LPCWSTR text) { m_strDescription = text ? text : L""; }
    virtual BOOL IsHighlighted() const;
    virtual BOOL IsFocused() const;
    virtual BOOL IsPressed() const;
    virtual BOOL IsDisabled() const;
    virtual BOOL IsChecked() const;
    virtual BOOL IsDroppedDown() const;
    virtual BOOL IsAlwaysLargeImage() const;
    virtual void SetCompactMode(BOOL);
    virtual BOOL CanBeCompacted() const;
    virtual CSize GetSize(CDC *);
    virtual CSize GetRegularSize(CDC *);
    virtual CSize GetCompactSize(CDC *);
    virtual CSize GetIntermediateSize(CDC *);
    virtual BOOL HasLargeMode() const { return FALSE; }
    virtual BOOL HasIntermediateMode() const { return TRUE; }
    virtual BOOL HasCompactMode() const { return FALSE; }
    virtual void SetInitialMode(BOOL);
    virtual CSize GetImageSize(RibbonImageType type) const;
    virtual BOOL IsSeparator() const { return FALSE; }
    virtual BOOL IsTabStop() const { return TRUE; }
    virtual void DrawImage(CDC* dc, RibbonImageType type, CRect bounds);
    virtual void OnAfterChangeRect(CDC *);
    virtual void OnShow(BOOL) { }
    virtual CMFCRibbonBaseElement *HitTest(CPoint);
    virtual CMFCRibbonPanel *GetParentPanel() const;
    virtual void SetParentRibbonBar(CMFCRibbonBar* bar);
    virtual BOOL HasMenu() const { return FALSE; }
    virtual void OnShowPopupMenu();
    virtual BOOL CanBeAddedToQuickAccessToolBar() const;
    virtual BOOL IsWholeRowHeight() const { return FALSE; }
    virtual UINT GetNotifyID();
    virtual BOOL IsAutoRepeatMode(int &) const { return FALSE; }
    virtual BOOL OnAutoRepeat() { return FALSE; }
    virtual BOOL StretchToWholeRow(CDC *, int);
    virtual BOOL OnDrawMenuImage(CDC *, CRect);
    virtual void OnAccDefaultAction();
    virtual BOOL HasFocus() const { return FALSE; }
    virtual void SetParentCategory(CMFCRibbonCategory* category);
    virtual void CopyFrom(const CMFCRibbonBaseElement &);
    virtual void SetParentMenu(CMFCRibbonPanelMenuBar *);
    virtual void SetOriginal(CMFCRibbonBaseElement* original);
    virtual int AddToListBox(CMFCRibbonCommandsListBox *, BOOL);
    virtual void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL);
    virtual void OnDraw(CDC *);
    virtual void OnCalcTextSize(CDC *) { }
    virtual void CleanUpSizes() { }
    virtual BOOL CanBeStretched() { return TRUE; }
    virtual BOOL CanBeStretchedHorizontally() { return FALSE; }
    virtual void StretchHorizontally() { }
    virtual BOOL IsAlignByColumn() const { return TRUE; }
    virtual void ClosePopupMenu();
    virtual CMFCRibbonBaseElement *Find(const CMFCRibbonBaseElement *);
    virtual CMFCRibbonBaseElement *FindByID(UINT);
    virtual CMFCRibbonBaseElement *FindByData(DWORD_PTR);
    virtual CMFCRibbonBaseElement *FindByOriginal(CMFCRibbonBaseElement *);
    virtual void UpdateTooltipInfo();
    virtual BOOL OnAddToQAToolbar(CMFCRibbonQuickAccessToolBar &);
    virtual UINT GetQuickAccessToolBarID() const;
    virtual void Redraw();
    virtual void DestroyCtrl() { }
    virtual CMFCRibbonBaseElement *GetPressed();
    virtual CMFCRibbonBaseElement *GetDroppedDown();
    virtual CMFCRibbonBaseElement *GetHighlighted();
    virtual CMFCRibbonBaseElement *GetFocused();
    virtual void OnDrawKeyTip(CDC *, const CRect &, BOOL);
    virtual CSize GetKeyTipSize(CDC *);
    virtual CRect GetKeyTipRect(CDC *, BOOL);
    virtual BOOL OnKey(BOOL);
    virtual void AddToKeyList(CArray<CMFCRibbonKeyTip *, CMFCRibbonKeyTip *> &);
    virtual BOOL OnMenuKey(UINT) { return FALSE; }
    virtual void GetElementsByID(UINT, CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &);
    virtual void GetElements(CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &);
    virtual void GetVisibleElements(CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &);
    virtual void OnRTLChanged(BOOL) { }
    virtual BOOL IsShowTooltipOnBottom() const;
    virtual void OnChangeMenuHighlight(CMFCRibbonPanelMenuBar *, CMFCRibbonBaseElement *) { }
    virtual void NotifyHighlightListItem(int);
    virtual BOOL IsGalleryIcon() const { return FALSE; }
    virtual CMFCRibbonBaseElement *GetFirstTabStop();
    virtual CMFCRibbonBaseElement *GetLastTabStop();
    virtual void OnLButtonDown(CPoint);
    virtual void OnLButtonUp(CPoint) { }
    virtual void OnMouseMove(CPoint) { }
    virtual void OnLButtonDblClk(CPoint) { }
    virtual void OnHighlight(BOOL) { }
    virtual void OnSetFocus(BOOL) { }
    virtual void OnUpdateCmdUI(CMFCRibbonCmdUI *, CFrameWnd *, BOOL);
    virtual BOOL NotifyControlCommand(BOOL, int, WPARAM, LPARAM);
    virtual BOOL ReplaceByID(UINT, CMFCRibbonBaseElement *);
    virtual void GetItemIDsList(CList<UINT, UINT> &) const;
    virtual void OnEnable(BOOL) { }
    virtual void OnCheck(BOOL) { }
    virtual int GetDropDownImageWidth() const;
    virtual BOOL OnProcessKey(UINT) { return FALSE; }
    virtual BOOL IsCaptionButton() const { return FALSE; }
    HRESULT get_accParent(IDispatch **) override;
    HRESULT accLocation(long *, long *, long *, long *, VARIANT) override;
    HRESULT accNavigate(long, VARIANT, VARIANT *) override;
    HRESULT accHitTest(long, long, VARIANT *) override;
    HRESULT accDoDefaultAction(VARIANT) override;
    CWnd *GetParentWnd() const override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
};
static_assert(sizeof(CMFCRibbonBaseElement) == 0x180);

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

    int GetImageIndex(BOOL large) const { return large ? m_nLargeImageIndex : m_nSmallImageIndex; }
    void SetImageIndex(int index, BOOL large);
    HICON GetIcon(BOOL large = TRUE) const { return large ? m_hIcon : m_hIconSmall; }
    BOOL IsLargeImage() const;
    void SetAlwaysLargeImage(BOOL large = TRUE) { bIsAlwaysLarge = large; }
    BOOL ShowsDescription() const { return m_bAlwaysShowDescription; }
    void SetAlwaysShowDescription(BOOL show) { m_bAlwaysShowDescription = show; CleanUpSizes(); }
    void CleanUpSizes() { m_sizeTextRight = m_sizeTextBottom = CSize(0, 0); }
    CSize MeasureButtonText(CDC* dc, bool bottom = false);
    CSize GetImageSize(RibbonImageType type) const override;
    void DrawImage(CDC* dc, RibbonImageType type, CRect bounds) override;

    CSize m_sizeTextRight{0, 0};                    // 0x180
    CSize m_sizeTextBottom{0, 0};
    CSize m_szMargin{3, 3};                         // 0x190
    CRect m_rectMenu{0, 0, 0, 0};
    CRect m_rectCommand{0, 0, 0, 0};
    int m_nSmallImageIndex = -1;                    // 0x1b8
    int m_nLargeImageIndex = -1;
    int m_nMenuArrowMargin = 2;
    int m_nWindowsMenuItems = 0;
    int m_nWrapIndex = -1;
    HMENU m_hMenu = nullptr;                        // 0x1d0
    HICON m_hIcon = nullptr;
    HICON m_hIconSmall = nullptr;
    BOOL m_bRightAlignMenu = FALSE;                 // 0x1e8
    BOOL m_bIsDefaultCommand = TRUE;
    BOOL m_bAutodestroyMenu = FALSE;
    BOOL m_bMenuOnBottom = FALSE;
    BOOL m_bIsMenuHighlighted = FALSE;
    BOOL m_bIsCommandHighlighted = FALSE;
    BOOL m_bAutoDestroyIcon = FALSE;                // 0x200
    BOOL m_bAlphaBlendIcon = FALSE;
    BOOL m_bForceDrawBorder = FALSE;
    BOOL m_bToBeClosed = FALSE;
    BOOL m_bAlwaysShowDescription = FALSE;          // 0x210
    BOOL m_bIsLargeImage = FALSE;
    BOOL m_bCreatedFromMenu = FALSE;
    BOOL m_bIsWindowsMenu = FALSE;
    CArray<int, int> m_arWordIndexes;               // 0x220
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arSubItems;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsDefaultPanelButton() const { return FALSE; }
    virtual BOOL IsApplicationButton() const { return FALSE; }
    virtual BOOL IsCommandAreaHighlighted() const;
    virtual BOOL IsMenuAreaHighlighted() const;
    virtual BOOL IsAlwaysDrawBorder() const;
    virtual int DrawRibbonText(CDC *, const CString &, CRect, UINT, COLORREF);
    virtual void OnClick(CPoint);
    virtual BOOL IsDrawTooltipImage() const { return TRUE; }
    virtual BOOL IsPopupDefaultMenuLook() const { return TRUE; }
    virtual COLORREF OnFillBackground(CDC *);
    virtual void OnDrawBorder(CDC *);
    virtual int GetTextOffset() const;
    virtual void SetMargin(const CSize &);
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    void SetText(const wchar_t*) override;
    CString GetToolTipText() const override;
    void SetDescription(LPCWSTR) override;
    BOOL IsAlwaysLargeImage() const override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    CSize GetIntermediateSize(CDC *) override;
    BOOL HasLargeMode() const override;
    BOOL HasIntermediateMode() const override;
    BOOL HasCompactMode() const override;
    void OnAfterChangeRect(CDC *) override;
    void SetParentRibbonBar(CMFCRibbonBar*) override;
    BOOL HasMenu() const override;
    void OnShowPopupMenu() override;
    void OnAccDefaultAction() override;
    void SetParentCategory(CMFCRibbonCategory*) override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void SetOriginal(CMFCRibbonBaseElement*) override;
    int AddToListBox(CMFCRibbonCommandsListBox *, BOOL) override;
    void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL) override;
    void OnDraw(CDC *) override;
    void OnCalcTextSize(CDC *) override;
    BOOL CanBeStretched() override;
    void ClosePopupMenu() override;
    CMFCRibbonBaseElement *FindByID(UINT) override;
    CMFCRibbonBaseElement *FindByData(DWORD_PTR) override;
    CRect GetKeyTipRect(CDC *, BOOL) override;
    BOOL OnKey(BOOL) override;
    void GetElementsByID(UINT, CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &) override;
    void GetElements(CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &) override;
    void OnLButtonDown(CPoint) override;
    void OnLButtonUp(CPoint) override;
    void OnMouseMove(CPoint) override;
};
static_assert(sizeof(CMFCRibbonButton) == 0x270);
static_assert(offsetof(CMFCRibbonButton, m_nSmallImageIndex) == 0x1b8);
static_assert(offsetof(CMFCRibbonButton, m_arSubItems) == 0x248);

//=============================================================================
// CMFCRibbonPanel - Ribbon panel
//=============================================================================
class CMFCRibbonPanel : public CMFCBaseAccessibleObject {
    DECLARE_DYNAMIC(CMFCRibbonPanel)
public:
    CMFCRibbonPanel(const wchar_t* lpszName = nullptr, HICON hIcon = nullptr);
    virtual ~CMFCRibbonPanel();

    int GetCount() const;
    CMFCRibbonBaseElement* GetElement(int nIndex) const;
    CString GetName() const;

protected:
    BYTE m_beforePanelName[0x140 - sizeof(CMFCBaseAccessibleObject)]{};
    CString m_strName;
    BYTE m_beforeDefaultButtonIcon[0x660 - 0x148]{};
    HICON m_hIcon;
    BYTE m_beforePanelElements[0x6d0 - 0x668]{};
public:
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arElements;

public:
    // Virtual functions in the order of the public headers.
    virtual void CopyFrom(CMFCRibbonPanel &);
    virtual BOOL IsMainPanel() const { return FALSE; }
    virtual CMFCRibbonBaseElement *HitTest(CPoint, BOOL);
    virtual int HitTestEx(CPoint) const;
    virtual int GetIndex(CMFCRibbonBaseElement *) const;
    virtual BOOL GetPreferedMenuLocation(CRect &) { return FALSE; }
    virtual void RecalcWidths(CDC *, int);
    virtual void Add(CMFCRibbonBaseElement* pElem);
    virtual void AddSeparator();
    virtual BOOL Insert(CMFCRibbonBaseElement *, int);
    virtual BOOL InsertSeparator(int);
    virtual BOOL OnKey(UINT);
    virtual int GetHeight(CDC *) const;
    virtual BOOL IsFixedSize() const { return FALSE; }
    virtual void DoPaint(CDC *);
    virtual void Reposition(CDC *, const CRect &);
    virtual void RepositionMenu(CDC *, const CRect &);
    virtual void ReposPalette(CDC *, const CRect &);
    virtual void OnUpdateCmdUI(CMFCRibbonCmdUI *, CFrameWnd *, BOOL);
    virtual BOOL NotifyControlCommand(BOOL, int, WPARAM, LPARAM);
    virtual void OnAfterChangeRect(CDC *);
    virtual void OnShow(BOOL);
    virtual void RedrawElement(CMFCRibbonBaseElement *);
    virtual void OnDrawMenuBorder(CDC *, CMFCRibbonPanelMenuBar *) { }
    virtual void OnRTLChanged(BOOL);
    virtual void Highlight(BOOL, CPoint);
    virtual CMFCRibbonBaseElement *MouseButtonDown(CPoint);
    virtual void MouseButtonUp(CPoint);
    HRESULT get_accParent(IDispatch **) override;
    HRESULT get_accChildCount(long *) override;
    HRESULT accLocation(long *, long *, long *, long *, VARIANT) override;
    HRESULT accNavigate(long, VARIANT, VARIANT *) override;
    HRESULT accHitTest(long, long, VARIANT *) override;
    HRESULT accDoDefaultAction(VARIANT) override;
    CWnd *GetParentWnd() const override;
    BOOL OnSetAccData(long) override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
};
static_assert(sizeof(CMFCRibbonPanel) == 0x6f8);
static_assert(offsetof(CMFCRibbonPanel, m_arElements) == 0x6d0);

//=============================================================================
// CMFCRibbonCategory - Ribbon category (tab)
//=============================================================================
// Read by the inline IsVisible, GetContextID and GetData of the public header.
struct RibbonCategoryContext {
    BOOL visible = TRUE;                            // 0x0a8 m_bIsVisible
    UINT id = 0;                                    // 0x0ac m_uiContextID
    int color = 0;
    BOOL qatOnly = FALSE;
    DWORD_PTR data = 0;                             // 0x0b8 m_dwData
};
class CMFCRibbonCategory : public CMFCBaseAccessibleObject {
    DECLARE_DYNAMIC(CMFCRibbonCategory)
public:
    CMFCRibbonCategory(const wchar_t* lpszName = nullptr, UINT uiSmallImageResID = 0, UINT uiLargeImageResID = 0);
    virtual ~CMFCRibbonCategory();

    void CommonInit(CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large, CSize smallSize, CSize largeSize);
    void SetImageResources(UINT smallResource, UINT large, CSize smallSize, CSize largeSize);
    CSize GetImageSize(BOOL large) const;
    int GetImageCount(BOOL large) const;
    void SetParentRibbonBar(CMFCRibbonBar* bar) { m_parentRibbonBar = bar; }
    CMFCRibbonBar* GetParentRibbonBar() const;

    CMFCRibbonPanel* AddPanel(const wchar_t* lpszLabel, HICON hIcon, CRuntimeClass* pRTI = nullptr);
    void AddPanel(CMFCRibbonPanel* pPanel);
    int GetPanelCount() const;
    CMFCRibbonPanel* GetPanel(int nIndex) const;
    CString GetName() const;

public:
    BOOL m_bMouseIsPressed = FALSE;
    BOOL m_bIsActive = FALSE;
    RibbonCategoryContext m_context;                // 0x0a8
    CRect m_rect{0, 0, 0, 0};                       // 0x0c0
    CString m_strName;                              // 0x0d0
    BYTE m_beforeParent[0x760 - 0xd8]{};
    CMFCRibbonBar* m_parentRibbonBar = nullptr;     // 0x760 m_pParentRibbonBar
    BYTE m_beforePanels[0x7a0 - 0x768]{};
    CArray<CMFCRibbonPanel*, CMFCRibbonPanel*> m_arPanels;
    BYTE m_beforeImages[0x7d0 - 0x7c8]{};
    // The image lists take the place of m_SmallImages and m_LargeImages.
    HIMAGELIST m_smallRibbonImages = nullptr;
    HIMAGELIST m_largeRibbonImages = nullptr;
    CSize m_smallRibbonImageSize{16, 16};
    CSize m_largeRibbonImageSize{32, 32};
    BYTE m_afterImages[0xb30 - 0x7f0]{};

public:
    // Virtual functions in the order of the public headers.
    virtual void RecalcLayout(CDC *);
    virtual void OnDraw(CDC *);
    virtual void OnCancelMode();
    virtual CMFCRibbonBaseElement *OnLButtonDown(CPoint);
    virtual void OnLButtonUp(CPoint);
    virtual void OnMouseMove(CPoint);
    virtual void OnUpdateCmdUI(CMFCRibbonCmdUI *, CFrameWnd *, BOOL);
    virtual BOOL NotifyControlCommand(BOOL, int, WPARAM, LPARAM);
    virtual BOOL OnDrawImage(CDC* dc, CRect rect, CMFCRibbonBaseElement* element, BOOL large, int index, BOOL center);
    virtual void CopyFrom(CMFCRibbonCategory &);
    virtual void OnDrawMenuBorder(CDC *, CMFCRibbonPanelMenuBar *) { }
    virtual void OnRTLChanged(BOOL);
    virtual BOOL OnScrollHorz(BOOL, int);
    virtual void ReposPanels(CDC *);
    virtual BOOL OnKey(UINT);
    HRESULT get_accParent(IDispatch **) override;
    HRESULT get_accChildCount(long *) override;
    HRESULT get_accChild(VARIANT, IDispatch **) override;
    HRESULT accLocation(long *, long *, long *, long *, VARIANT) override;
    HRESULT accNavigate(long, VARIANT, VARIANT *) override;
    HRESULT accHitTest(long, long, VARIANT *) override;
    CWnd *GetParentWnd() const override;
    BOOL OnSetAccData(long) override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
};
static_assert(sizeof(CMFCRibbonCategory) == 0xb30);
static_assert(offsetof(CMFCRibbonCategory, m_strName) == 0xd0);
static_assert(offsetof(CMFCRibbonCategory, m_arPanels) == 0x7a0);

//=============================================================================
// CMFCRibbonBar - Ribbon bar control
//=============================================================================
class CMFCRibbonBar : public CPane {
    DECLARE_DYNAMIC(CMFCRibbonBar)
public:
    CMFCRibbonBar(BOOL bReplaceFrameCaption = TRUE);
    virtual ~CMFCRibbonBar();

    BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP, UINT nID = AFX_IDW_RIBBON_BAR);
    CMFCRibbonCategory* AddCategory(const wchar_t* lpszName, unsigned int uiSmallImage, unsigned int uiLargeImage, CSize sizeSmall, CSize sizeLarge, int nInsertAt = -1, CRuntimeClass* pRTI = nullptr);
    BOOL AddCategory(CMFCRibbonCategory* pCategory);
    int GetCategoryCount() const;
    CMFCRibbonCategory* GetCategory(int nIndex) const;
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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL LoadFromResource(UINT, LPCTSTR, HINSTANCE);
    virtual BOOL LoadFromResource(LPCTSTR, LPCTSTR, HINSTANCE);
    virtual BOOL LoadFromBuffer(LPCTSTR);
    virtual BOOL SetActiveCategory(CMFCRibbonCategory* pCategory, BOOL bForceRestore = FALSE);
    virtual CMFCRibbonBaseElement *HitTest(CPoint, BOOL, BOOL);
    virtual CMFCRibbonBaseElement *GetDroppedDown();
    virtual CMFCRibbonBaseElement *GetFocused();
    virtual void OnClickButton(CMFCRibbonButton *, CPoint);
    virtual BOOL IsMainRibbonBar() const { return TRUE; }
    virtual BOOL IsShowGroupBorder(CMFCRibbonButtonsGroup *) const { return FALSE; }
    virtual void OnEditContextMenu(CMFCRibbonRichEditCtrl *, CPoint);
    virtual void DWMCompositionChanged();
    virtual BOOL OnShowRibbonQATMenu(CWnd *, int, int, CMFCRibbonBaseElement *);
    virtual BOOL TranslateChar(UINT);
    virtual void OnFillBackground(CDC *, CRect);
    virtual void OnSetPrintPreviewKeys(CMFCRibbonPanel *, CMFCRibbonPanel *, CMFCRibbonPanel *);
    virtual void OnBeforeProcessKey(int &);
    virtual BOOL OnShowRibbonContextMenu(CWnd *, int, int, CMFCRibbonBaseElement *);
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT accLocation(LONG*, LONG*, LONG*, LONG*, VARIANT) override;
    HRESULT accNavigate(LONG, VARIANT, VARIANT*) override;
    HRESULT accHitTest(LONG, LONG, VARIANT*) override;
    HRESULT accDoDefaultAction(VARIANT) override;
    BOOL OnCommand(WPARAM, LPARAM) override;
    BOOL PreTranslateMessage(MSG*) override;
    LRESULT WindowProc(UINT, WPARAM, LPARAM) override;
    int GetCaptionHeight() const override;
    void RecalcLayout() override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    void OnPaneContextMenu(CWnd *, CPoint) override;
    BOOL HideInPrintPreviewMode() const override { return FALSE; }
    BOOL OnSetAccData(long) override;
    CSize CalcFixedLayout(BOOL, BOOL) override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    void OnRTLChanged(BOOL) override;
};                                          // 8400

//=============================================================================
// CMFCButton - Feature Pack button (CMiniFrameWnd defined above)
//=============================================================================
class CMFCButton : public CButton {
    DECLARE_DYNAMIC(CMFCButton)
public:
    CMFCButton();
    virtual ~CMFCButton();

    // CButton::Create and DrawItem occupy slots 91 and 92.
    virtual BOOL Create(const wchar_t* caption, DWORD style, const RECT& rect, CWnd* parent, UINT id);
    virtual void DrawItem(DRAWITEMSTRUCT* item);
    BOOL PreTranslateMessage(MSG* message) override;
    HRESULT get_accState(VARIANT child, VARIANT* state) override;
    BOOL PreCreateWindow(CREATESTRUCTW& create) override;
    void PreSubclassWindow() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    LRESULT OnSetImage(WPARAM type, LPARAM image);
    LRESULT OnGetImage(WPARAM type, LPARAM);
    LRESULT OnSetCheck(WPARAM checked, LPARAM);
    LRESULT OnGetCheck(WPARAM, LPARAM);
    LRESULT OnSetFont(WPARAM font, LPARAM redraw);
    LRESULT OnGetFont(WPARAM, LPARAM);
    LRESULT OnInitControl(WPARAM size, LPARAM data);
    LRESULT OnCancelMode(WPARAM, LPARAM);
    void OnDestroy();
    void OnEnable(BOOL enable);
    void OnKillFocus(CWnd* next);
    void OnTimer(UINT_PTR id);
    void OnSize(UINT type, int cx, int cy);
    BOOL OnSetCursor(CWnd* wnd, UINT hit, UINT message);
    BOOL OnEraseBkgnd(CDC*) { return TRUE; }
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    void InitStyle(DWORD style);
    void UncheckRadioButtonsInGroup();
    BOOL CheckNextPrevRadioButton(BOOL next);
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override;
    virtual void CleanUp();
    virtual CSize SizeToContent(BOOL calcOnly = FALSE);
    virtual void OnDrawParentBackground(CDC* dc, CRect rect);
    virtual void OnFillBackground(CDC* dc, const CRect& rect);
    virtual void OnDrawBorder(CDC* dc, CRect& rect, UINT state);
    virtual void OnDrawFocusRect(CDC* dc, const CRect& rect);
    virtual void OnDraw(CDC* dc, const CRect& rect, UINT state);
    virtual void OnDrawText(CDC* dc, const CRect& rect, const CString& text, UINT flags, UINT state);
    virtual CFont* SelectFont(CDC* dc);
    virtual int GetImageHorzMargin() const { return 10; }
    virtual int GetVertMargin() const { return 5; }

    void ClearImages(BOOL checked);
    void SetImage(HICON hIcon, BOOL bAutoDestroy = TRUE, HICON hIconHot = nullptr, BOOL bAlphaBlend = FALSE);
    void SetFaceColor(COLORREF crFace, BOOL bRedraw = TRUE);
    void SetTextColor(COLORREF crText);
    void SetTextHotColor(COLORREF crTextHot);
    BOOL IsOwnerDraw() const;
    void EnableFullTextTooltip(BOOL bEnable = TRUE);
    void SetTooltip(const wchar_t* lpszToolTipText);

    int m_nFlatStyle = 0;
    int m_nAlignStyle = 2;
    BOOL m_bRightImage = FALSE;
    BOOL m_bTopImage = FALSE;
    BOOL m_bTransparent = FALSE;
    BOOL m_bDrawFocus = TRUE;
    BOOL m_bHighlightChecked = TRUE;
    BOOL m_bGrayDisabled = TRUE;
    BOOL m_bResponseOnButtonDown = FALSE;
    BOOL m_bDontUseWinXPTheme = FALSE;
    BOOL m_bWasDblClk = FALSE;
    BOOL m_bPushed = FALSE;
    BOOL m_bClickedInside = FALSE;
    BOOL m_bHighlighted = FALSE;
    BOOL m_bCaptured = FALSE;
    BOOL m_bHover = FALSE;
    BOOL m_bChecked = FALSE;
    BOOL m_bCheckButton = FALSE;
    BOOL m_bRadioButton = FALSE;
    BOOL m_bAutoCheck = FALSE;
    BOOL m_bAutoDestroyImage = FALSE;
    BOOL m_bFullTextTooltip = FALSE;
    BOOL m_bDelayFullTextTooltipSet = FALSE;
    int m_nAutoRepeatTimeDelay = 0;
    CSize m_sizeImage{};
    CSize m_sizePushOffset{2, 2};
    CMFCToolBarImages m_images[6];
    int m_nStdImageId = -1;
    int m_nStdImageDisabledId = -1;
    int m_stdImageState = 0;
    CToolTipCtrl* m_pToolTip = nullptr;
    HFONT m_hFont = nullptr;
    HCURSOR m_hCursor = nullptr;
    COLORREF m_clrRegular = CLR_INVALID;
    COLORREF m_clrHover = CLR_INVALID;
    COLORREF m_clrFace = CLR_INVALID;
};
static_assert(sizeof(CMFCButton) == 0xb20);
static_assert(offsetof(CMFCButton, m_images) == 0x158);

class CMFCMenuButton : public CMFCButton {
public:
    CMFCMenuButton() = default;
    ~CMFCMenuButton() override = default;
    CRuntimeClass* GetRuntimeClass() const override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL PreTranslateMessage(MSG* message) override;
    CSize SizeToContent(BOOL calcOnly = FALSE) override;
    void OnDraw(CDC* dc, const CRect& rect, UINT state) override;
    virtual void OnShowMenu();
    void OnKeyDown(UINT key, UINT repeat, UINT flags);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnKillFocus(CWnd* wnd);
    UINT OnGetDlgCode() { return DLGC_WANTARROWS; }
    LRESULT OnInitControl(WPARAM size, LPARAM data);

    BOOL m_bRightArrow = FALSE;
    HMENU m_hMenu = nullptr;
    int m_nMenuResult = 0;
    BOOL m_bStayPressed = FALSE;
    BOOL m_bOSMenu = TRUE;
    BOOL m_bDefaultClick = FALSE;
    BOOL m_bMenuIsActive = FALSE;
    BOOL m_bClickOnMenu = FALSE;
private:
    void ReleaseButtonCapture();
};
static_assert(sizeof(CMFCMenuButton) == 0xb48);

namespace openmfc::detail {
UINT MapIndexHash(int index);

// SDK CMap specializations used by the context menu manager and menu hash.
// The first two members of each association form the public CPair.
template<class Key, class Value>
class MenuMap final : public CObject {
public:
    ~MenuMap() override;
    Value Lookup(const Key& key) const;
    void SetAt(const Key& key, Value value);
    Value Remove(const Key& key);
    void Clear();

    template<class Callback> void ForEach(Callback callback) const {
        if (!buckets) return;
        for (UINT bucket = 0; bucket != capacity; ++bucket)
            for (auto* entry = buckets[bucket]; entry; entry = entry->next)
                callback(entry->key, entry->value);
    }

private:
    struct Entry {
        union { Key key; }; // Only active associations own a key.
        Value value;
        Entry* next;
        UINT hash;
        Entry() {}
        ~Entry() {}
    };
    static_assert(sizeof(Entry) == 0x20);

    Entry** buckets = nullptr;
    UINT capacity = 17;
    INT_PTR count = 0;
    Entry* freeList = nullptr;
    CPlex* blocks = nullptr;
    INT_PTR blockSize = 10;
};

extern template class MenuMap<UINT, HMENU>;
extern template class MenuMap<CString, HMENU>;
extern template class MenuMap<UINT, CObList*>;
extern template class MenuMap<HMENU, HANDLE>;

} // namespace openmfc::detail

//=============================================================================
// CMFCPopupMenuBar - Toolbar hosted inside popup menus
//=============================================================================
class CMFCPopupMenuBar : public CMFCToolBar {
    DECLARE_SERIAL(CMFCPopupMenuBar)
public:
    CMFCPopupMenuBar();
    virtual ~CMFCPopupMenuBar();
    INT_PTR OnToolHitTest(CPoint point, TOOLINFOW* info) const override;

    BOOL BuildOrigItems(UINT uiMenuResID);
    CMFCToolBarMenuButton* GetMenuItem(int nIndex) const;
    int GetGutterWidth() const;
    virtual CSize CalcSize(BOOL bVertDock);
    virtual void AdjustLayout();
    virtual void AdjustLocations();

    BOOL m_bDisableSideBarInXPMode = FALSE;
    CMFCToolBar* m_pRelatedToolbar = nullptr;
    UINT m_uiDefaultMenuCmdId = 0;
    int m_iOffset = 0;
    int m_xSeparatorOffsetLeft = 0;
    int m_xSeparatorOffsetRight = 0;
    int m_iMaxWidth = -1;
    int m_iMinWidth = -1;
    BOOL m_bFirstClick = TRUE;
    BOOL m_bFirstMove = TRUE;
    BOOL m_bAreAllCommandsShown = TRUE;
    BOOL m_bInCommand = FALSE;
    BOOL m_bTrackMode = FALSE;
    BOOL m_bIsClickOutsideItem = TRUE;
    BOOL m_bPaletteMode = FALSE;
    BOOL m_bPaletteRows = TRUE;
    BOOL m_bDropDownListMode = FALSE;
    BOOL m_nDropDownPageSize = 0;
    BOOL m_bInScrollMode = FALSE;
    BOOL m_bResizeTracking = FALSE;
    CPoint m_ptCursor{-1, -1};
    CUIntArray m_arColumns;
    CMFCToolBarMenuButton* m_pDelayedPopupMenuButton = nullptr;
    CMFCToolBarMenuButton* m_pDelayedClosePopupMenuButton = nullptr;
    openmfc::detail::ButtonIndexMap m_HiddenItemsAccel;

public:
    // Virtual functions in the order of the public headers.
    virtual CSize GetCurrentMenuImageSize() const;
    virtual BOOL ImportFromMenu(HMENU hMenu, BOOL bShowAllCommands = FALSE);
    virtual HMENU ExportToMenu() const;
    virtual void CloseDelayedSubMenu();
    virtual void RestoreDelayedSubMenu();
    virtual BOOL IsRibbonPanel() const { return FALSE; }
    virtual BOOL IsRibbonPanelInRegularMode() const { return FALSE; }
    const AFX_MSGMAP *GetMessageMap() const override;
    HRESULT get_accRole(VARIANT, VARIANT*) override;
    HRESULT get_accState(VARIANT, VARIANT*) override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    void AdjustSizeImmediate(BOOL) override { }
    BOOL IsButtonExtraSizeAvailable() const override { return FALSE; }
    void SetButtonStyle(int, UINT) override;
    BOOL TranslateChar(UINT) override { return FALSE; }
    BOOL OnSetDefaultButtonText(CMFCToolBarButton *) override;
    void OnFillBackground(CDC *) override;
    BOOL OnUserToolTip(CMFCToolBarButton *, CString &) const override { return FALSE; }
    void OnChangeHot(int) override;
    void DrawDragCursor(CDC *) override;
    CWnd *GetCommandTarget() const override;
    DROPEFFECT OnDragOver(COleDataObject *, DWORD, CPoint) override;
    int FindDropIndex(const CPoint, CRect &) const override;
    BOOL OnSendCommand(const CMFCToolBarButton *) override;
    BOOL AllowSelectDisabled() const override;
    BOOL AllowShowOnList() const override { return FALSE; }
    BOOL AlwaysSaveSelection() const override { return FALSE; }
    void DrawSeparator(CDC *, const CRect &, BOOL) override;
    CMFCToolBarButton *CreateDroppedButton(COleDataObject *) override;
    BOOL OnKey(UINT) override;
    BOOL EnableContextMenuItems(CMFCToolBarButton *, CMenu *) override;
    void OnCalcSeparatorRect(CMFCToolBarButton *, CRect &, BOOL) override;
    void ShowCommandMessageString(UINT) override;
    BOOL AllowAltCustomization() const override { return FALSE; }
    void OnAfterButtonDelete() override;
};
static_assert(offsetof(CMFCPopupMenuBar, m_arColumns) == 0x13b0);
static_assert(offsetof(CMFCPopupMenuBar, m_HiddenItemsAccel) == 0x13e8);
static_assert(sizeof(CMFCPopupMenuBar) == 0x1420);

//=============================================================================
// CMFCPopupMenu - Feature Pack popup menu
//=============================================================================
class CMFCShadowWnd;
class CMFCPopupMenu : public CMiniFrameWnd {
    DECLARE_SERIAL(CMFCPopupMenu)
public:
    CMFCPopupMenu();
    CMFCPopupMenu(CMFCToolBarsMenuPropertyPage* page, const wchar_t* name);
    virtual ~CMFCPopupMenu();

    static CMFCPopupMenu* GetActiveMenu();
    static CMFCPopupMenu* GetSafeActivePopupMenu();
    static void SetForceMenuFocus(BOOL bForceFocus = TRUE);
    static BOOL ActivatePopupMenu(CFrameWnd* pTopFrame, CMFCPopupMenu* pPopupMenu);
    BOOL CreateForButton(CWnd* parent, const CRect& anchor, HMENU menu, CMFCToolBarMenuButton* button, BOOL horizontal);
    void CloseMenu(BOOL bSetFocusToBar = FALSE);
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

    BOOL m_bAutoDestroyParent = TRUE;
    CWnd* m_pMessageWnd = nullptr;
    CPoint m_ptLocation{}, m_ptLocationInitial{};
    CSize m_FinalSize{};
    CString m_strCaption;
    CMFCToolBarsMenuPropertyPage* const m_pMenuCustomizationPage;
    CMFCToolBarMenuButton* m_pParentBtn = nullptr;
    CMFCPopupMenuBar m_wndMenuBar;
    int m_DropDirection = 0;
    HMENU m_hMenu = nullptr;
    BOOL m_bAutoDestroy = TRUE;
    BOOL m_bTrackMode = FALSE;
    BOOL m_bHasBeenResized = FALSE;
    BOOL m_bRightAlign = FALSE;
    BOOL m_bShown = FALSE;
    BOOL m_bTobeDstroyed = FALSE;
    int m_nMenuBarHeight = 0, m_iMaxWidth = -1, m_iLogoWidth = 0, m_nLastCommandID = 0, m_nLogoLocation = 0;
    CSize m_AnimSize{};
    BOOL m_bIsAnimRight = TRUE, m_bIsAnimDown = TRUE, m_bAnimationIsDone = TRUE, m_bDisableAnimation = FALSE;
    BOOL m_bScrollable = FALSE, m_bShowScrollBar = FALSE;
    CRect m_rectScrollUp{}, m_rectScrollDn{};
    int m_iScrollMode = 0, m_iScrollBtnHeight = 0, m_nMaxHeight = -1, m_iFadePercent = 0;
    CScrollBar m_wndScrollBarVert;
    CBitmap m_bmpScreenSrc, m_bmpScreenDst, m_bmpScreenTmp;
    COLORREF* m_cFadeSrcBits = nullptr;
    COLORREF* m_cFadeDstBits = nullptr;
    COLORREF* m_cFadeTmpBits = nullptr;
    int m_iShadowSize = 0;
    CBitmap m_bmpShadowRight, m_bmpShadowBottom;
    CMFCShadowWnd* m_pWndShadow = nullptr;
    BOOL m_bTearOffTracking = FALSE, m_bIsTearOffCaptionActive = FALSE;
    CRect m_rectTearOffCaption{};
    CToolTipCtrl m_wndToolTip;
    BOOL m_bResizeTracking = FALSE, m_bWasResized = FALSE, m_bIsResizeBarOnTop = FALSE, m_bIsResizable = FALSE;
    CSize m_sizeMinResize{}, m_sizeCurrent{};
    CRect m_rectResize{};
    BOOL m_bQuickCusomize = FALSE, m_bEscClose = FALSE;
    int m_QuickType = 2;
    CMFCRibbonBaseElement* m_pParentRibbonElement = nullptr;
    HWND m_hwndConnectedFloaty = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual CMFCPopupMenuBar *GetMenuBar();
    virtual BOOL InCommand();
    virtual BOOL IsIdle() const;
    virtual CWnd *GetParentArea(CRect &);
    virtual BOOL IsAlwaysClose() const { return FALSE; }
    virtual BOOL DefaultMouseClickOnClose() const { return TRUE; }
    virtual void SaveState();
    virtual BOOL IsScrollUpAvailable();
    virtual BOOL IsScrollDnAvailable();
    virtual void DoPaint(CDC *);
    virtual void DrawFade(CDC *);
    virtual BOOL InitMenuBar();
    virtual BOOL TearOff(CPoint);
    virtual CPane *CreateTearOffBar(CFrameWnd *, UINT, LPCTSTR);
    virtual void OnChooseItem(UINT) { }
    virtual void OnChangeHot(int) { }
    virtual BOOL IsRibbonMiniToolBar() const { return FALSE; }
    virtual int GetBorderSize() const;
    virtual BOOL Create(CWnd* pParentWnd, int x, int y, HMENU hMenu, BOOL bLocked = FALSE, BOOL bIsMainMenu = FALSE);
    int OnCmdMsg(unsigned int, int, void*, AFX_CMDHANDLERINFO*) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    HRESULT get_accParent(IDispatch**) override;
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT get_accName(VARIANT, BSTR*) override;
    HRESULT get_accRole(VARIANT, VARIANT*) override;
    HRESULT get_accState(VARIANT, VARIANT*) override;
    BOOL OnNotify(WPARAM, LPARAM, LRESULT*) override;
    BOOL PreTranslateMessage(MSG*) override;
    void PostNcDestroy() override;
    void RecalcLayout(BOOL) override;
};
static_assert(offsetof(CMFCPopupMenu, m_wndMenuBar) == 0x230);
static_assert(offsetof(CMFCPopupMenu, m_hMenu) == 0x1658);
static_assert(offsetof(CMFCPopupMenu, m_wndScrollBarVert) == 0x16e0);
static_assert(offsetof(CMFCPopupMenu, m_wndToolTip) == 0x1858);
static_assert(offsetof(CMFCPopupMenu, m_pParentRibbonElement) == 0x19b8);
static_assert(sizeof(CMFCPopupMenu) == 0x19c8);

//=============================================================================
// CMFCBaseTabCtrl - Base tab control
//=============================================================================
namespace openmfc { namespace detail { class TabLabelEditor; } }

struct CMFCTabToolTipInfo {
    CString m_strText;
    CMFCBaseTabCtrl* m_pTabWnd;
    int m_nTabIndex;
};

class CMFCTabInfo : public CObject {
public:
    explicit CMFCTabInfo(int id) : m_iTabID(id) {}
    CString m_strText;
    UINT m_uiIcon = UINT(-1);
    HICON m_hIcon = nullptr; // The tab entry owns the icon.
    CRect m_rect{};
    CWnd* m_pWnd = nullptr;
    int m_nFullWidth = 0;
    const int m_iTabID;
    COLORREF m_clrText = COLORREF(-1);
    COLORREF m_clrBack = COLORREF(-1);
    BOOL m_bVisible = TRUE;
    BOOL m_bIsListView = FALSE;
    BOOL m_bIconOnly = FALSE;
    BOOL m_bAlwaysShowToolTip = FALSE;
    BOOL m_bIsDetachable = TRUE;
};

class CMFCTabDropTarget : public COleDropTarget {
public:
    BOOL Register(CMFCBaseTabCtrl* tabs);
    DROPEFFECT OnDragEnter(CWnd*, COleDataObject*, DWORD, CPoint) override;
    DROPEFFECT OnDragOver(CWnd*, COleDataObject*, DWORD, CPoint) override;
    DROPEFFECT OnDropEx(CWnd*, COleDataObject*, DROPEFFECT, DROPEFFECT, CPoint) override;
    void OnDragLeave(CWnd*) override;
private:
    CMFCBaseTabCtrl* m_pOwner = nullptr;
};

class CMFCBaseTabCtrl : public CWnd {
    DECLARE_DYNAMIC(CMFCBaseTabCtrl)
public:
    enum Location { LOCATION_BOTTOM, LOCATION_TOP };
    CMFCBaseTabCtrl();
    virtual ~CMFCBaseTabCtrl();

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    int GetTabsCount() const;
    void AutoDestroyWindow(BOOL destroy = TRUE) { m_bAutoDestroyWindow = destroy; }
    void SyncTabInfo();
    CMFCTabInfo* GetTabInfo(int index) const;
    const CAccessibilityData& GetTabAccData() const { return m_AccData; }
    void EnterDragMode();
    void HandleTabMouse(UINT message, UINT flags, CPoint point);
    void DestroyTabRecords(BOOL refresh);
    void InitializeTabWindow();
    // The base tab control declines OLE transfers. Derived tab controls can
    // support a data format by overriding these callbacks.
    void DestroyTabWindow();
    BOOL LabelNoPrefix() const { return m_bLabelNoPrefix; }
    void SetDrawNoPrefix(BOOL enabled) { m_bLabelNoPrefix = enabled; }
    void MarkTabPositionChanged() { m_bWindowPosChanged = TRUE; }
    int GetLocation() const { return m_location; }
    BOOL SetTabsOrder(const CArray<int, int>& order);
    void SetMDITab(BOOL mdi);
    BOOL IsMDITab() const { return m_bIsMDITab; }
    void ReorderTabRecords(int from, int to);
    void RefreshTabs();
    BOOL EnableCustomToolTips(BOOL enable = TRUE);
    BOOL UsesCustomToolTips() const { return m_customToolTips; }
    BOOL OnNeedTipText(UINT id, NMHDR* header, LRESULT* result);
    BOOL IsTabCloseButtonHighlighted() const { return m_closeButtonHighlighted; }
    BOOL IsTabCloseButtonPressed() const { return m_closeButtonPressed; }
    CRect GetTabCloseButton() const { return m_closeButtonRect; }
    void ResetImageList();
    HIMAGELIST GetImageListHandle() const;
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
    BOOL m_bEnableWrapping = FALSE;
    BOOL m_bActivateLastVisibleTab = FALSE;
    BOOL m_bHighLightTabs = FALSE;
    BOOL m_bActivateTabOnRightClick = FALSE;
    int m_location = 0;
    CPtrArray m_arTabs;
    CArray<int, int> m_arTabIndices;
    int m_iTabsNum = 0;
    int m_iActiveTab = -1;
    int m_iTabBeforeDrag = -1;
    CImageList m_Images;
    HIMAGELIST m_hImageList = nullptr;
    CSize m_sizeImage{0, 0};
    char _baseTabCtrlOptions[0x38]{};
    CToolTipCtrl* m_labelTooltip = nullptr;
    CToolTipCtrl* m_closeTooltip = nullptr;
    BOOL m_customToolTips = FALSE;
    int m_iCurTab = -1;
    int m_nNextTabID = 1;
    int m_nTabBorderSize = 0;
    int m_nTabsHeight = 0;
    int m_iHighlighted = -1;
    int m_iPressed = -1;
    BOOL m_bAutoDestroyWindow = TRUE;
    BOOL m_bHideInactiveWnd = TRUE;
    BOOL m_bActivateOnBtnUp = FALSE;
    BOOL m_bEnableTabSwap = TRUE;
    BOOL m_bHideSingleTab = FALSE;
    BOOL m_bLabelNoPrefix = FALSE;
    BOOL m_bIsDlgControl = FALSE;
    BOOL m_bIsMDITab = FALSE;
    COLORREF m_activeTabColor = COLORREF(-1);
    COLORREF m_activeTabTextColor = COLORREF(-1);
    char _baseTabCtrlEditPrefix[0x14]{};
    int m_iEditedTab = -1;
    CEdit* m_pInPlaceEdit = nullptr;
    BOOL m_bIsInPlaceEdit = FALSE;
    BOOL m_bReadyToDetach = FALSE;
    CPoint m_ptHot{};
    int m_nOffsetFromTabLeft = 0;
    char _baseTabCtrlRestored[0x40]{};
    CRuntimeClass* m_pDockingBarWrapperRTC = nullptr;
    CMFCTabDropTarget m_DropTarget;
    CArray<COLORREF, COLORREF> m_arAutoColors;
    BOOL m_bIsAutoColor = FALSE;
    BOOL m_bIsDefaultAutoColor = TRUE;
    int m_iLastActiveTab = -1;
    BOOL m_bActivateLastActiveTab = FALSE;
    BOOL m_bSetActiveTabFired = FALSE;
    BOOL m_bSetActiveTabByMouseClick = FALSE;
    BOOL m_bWindowPosChanged = FALSE;
    BOOL m_closeButtonHighlighted = FALSE;
    BOOL m_closeButtonPressed = FALSE;
    CRect m_closeButtonRect{};
    CAccessibilityData m_AccData;
    BOOL m_bUserSelectedTab = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsPtInTabArea(CPoint) const;
    virtual void GetTabArea(CRect &, CRect &) const;
    virtual BOOL SetImageList(UINT resource, int width = 15, COLORREF transparent = RGB(255, 0, 255));
    virtual BOOL SetImageList(HIMAGELIST images);
    virtual void ClearImageList();
    virtual void SetTabsHeight();
    virtual int GetTabsHeight() const;
    virtual void GetTabsRect(CRect &) const;
    virtual void RecalcLayout();
    virtual void AddTab(CWnd* pWnd, const wchar_t* lpszLabel, UINT uiId = (UINT)-1, BOOL bDetachable = TRUE);
    virtual void AddTab(CWnd *, UINT, UINT, BOOL);
    virtual BOOL InsertTab(CWnd* window, const wchar_t* label, int index, UINT image, BOOL detachable);
    virtual void InsertTab(CWnd *, UINT, int, UINT, BOOL);
    virtual int RemoveTab(int nIndex, int bRecalcLayout = TRUE);
    virtual void RemoveAllTabs();
    virtual BOOL DetachTab(int method, int index, BOOL hide);
    virtual int GetVisibleTabsNum() const;
    virtual BOOL ShowTab(int index, BOOL show, BOOL keepActive, BOOL activate);
    virtual int GetTabsNum() const;
    virtual CWnd* GetTabWnd(int nIndex) const;
    virtual CWnd *GetTabWndNoWrapper(int) const;
    virtual BOOL GetTabRect(int, CRect &) const;
    virtual BOOL GetTabLabel(int, CString &) const;
    virtual BOOL SetTabLabel(int index, const CString& label);
    virtual UINT GetTabIcon(int) const;
    virtual BOOL SetTabIcon(int index, UINT image);
    virtual BOOL IsTabIconOnly(int index) const;
    virtual BOOL SetTabIconOnly(int index, BOOL iconOnly = TRUE, BOOL tooltipAlways = FALSE);
    virtual BOOL SetTabHicon(int index, HICON icon);
    virtual HICON GetTabHicon(int index) const;
    virtual COLORREF GetTabBkColor(int) const;
    virtual BOOL SetTabBkColor(int, COLORREF);
    virtual COLORREF GetTabTextColor(int) const;
    virtual BOOL SetTabTextColor(int, COLORREF);
    virtual int GetTabFullWidth(int) const;
    virtual BOOL IsTabDetachable(int nIndex) const;
    virtual BOOL EnableTabDetach(int, BOOL);
    virtual BOOL StartRenameTab(int index);
    virtual BOOL RenameTab();
    virtual BOOL OnRenameTab(int index, CString& name);
    virtual void EnableInPlaceEdit(BOOL enable);
    virtual void CalcRectEdit(CRect &);
    virtual int GetActiveTab() const;
    virtual CWnd *GetActiveWnd() const;
    virtual BOOL SetActiveTab(int nIndex);
    virtual int GetTabFromPoint(CPoint &) const;
    virtual int GetTabFromHwnd(HWND) const;
    virtual int GetTabByID(int) const;
    virtual BOOL EnsureVisible(int) { return FALSE; }
    virtual void SetActiveTabColor(COLORREF color);
    virtual void SetActiveTabTextColor(COLORREF color);
    virtual COLORREF GetActiveTabColor() const;
    virtual COLORREF GetActiveTabTextColor() const;
    virtual CSize GetImageSize() const { return m_sizeImage; }
    virtual const CImageList* GetImageList() const;
    virtual BOOL HasImage(int index) const;
    virtual void SetTabBorderSize(int, BOOL);
    virtual int GetTabBorderSize() const;
    virtual CWnd *FindTargetWnd(const CPoint &);
    virtual void ApplyRestoredTabInfo(BOOL);
    virtual CWnd *GetFirstVisibleTab(int &);
    virtual CWnd *GetFirstVisibleTab(int, int &);
    virtual CWnd *GetLastVisibleTab(int &);
    virtual void SwapTabs(int first, int second);
    virtual void MoveTab(int from, int to);
    virtual CSize GetMaxWindowSize() const;
    virtual void OnChangeTabs() { }
    virtual void FireChangeActiveTab(int index);
    virtual BOOL FireChangingActiveTab(int index);
    virtual void SetLocation(int location);
    virtual BOOL IsTabVisible(int) const;
    virtual BOOL IsFlatTab() const { return FALSE; }
    virtual BOOL IsActiveTabCloseButton() const { return FALSE; }
    virtual BOOL IsOneNoteStyle() const { return FALSE; }
    virtual BOOL IsVS2005Style() const { return FALSE; }
    virtual BOOL IsLeftRightRounded() const { return FALSE; }
    virtual BOOL IsFlatFrame() const { return FALSE; }
    virtual BOOL IsInPlaceEdit() const;
    virtual int GetFirstVisibleTabNum() const { return -1; }
    virtual BOOL IsHideSingleTab() const;
    virtual void HideSingleTab(BOOL hide);
    virtual BOOL IsColored() const;
    virtual BOOL OnDrop(COleDataObject*, DROPEFFECT, CPoint) { return FALSE; }
    virtual DROPEFFECT OnDragEnter(COleDataObject*, DWORD, CPoint) { return DROPEFFECT_NONE; }
    virtual void OnDragLeave() {}
    virtual DROPEFFECT OnDragOver(COleDataObject*, DWORD, CPoint) { return DROPEFFECT_NONE; }
    virtual void CleanUp();
    virtual int GetTabNumberToDetach(int) const;
    virtual CWnd* CreateWrapper(CWnd* window, const wchar_t* text, BOOL detachable);
    virtual void InitAutoColors();
    virtual BOOL ActivateOnBtnUp() const;
    virtual BOOL OnSetAccData(long child);
    virtual BOOL SetACCData(CMFCTabInfo *, CAccessibilityData &, BOOL);
    void Serialize(CArchive&) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT get_accName(VARIANT, BSTR*) override;
    HRESULT get_accValue(VARIANT, BSTR*) override;
    HRESULT get_accRole(VARIANT, VARIANT*) override;
    HRESULT get_accState(VARIANT, VARIANT*) override;
    HRESULT get_accDefaultAction(VARIANT, BSTR*) override;
    HRESULT accLocation(LONG*, LONG*, LONG*, LONG*, VARIANT) override;
    HRESULT accNavigate(LONG, VARIANT, VARIANT*) override;
    HRESULT accHitTest(LONG, LONG, VARIANT*) override;
    HRESULT accDoDefaultAction(VARIANT) override;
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
    BOOL InsertTab(CWnd* window, int index, BOOL visible, BOOL activate, BOOL detachable);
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

public:
    // Virtual functions in the order of the public headers.
    virtual CMFCBaseTabCtrl *GetUnderlyingWindow();
    virtual int GetTabsNum() const;
    virtual int GetVisibleTabsNum() const;
    virtual BOOL IsHideSingleTab() const;
    virtual BOOL AllowDestroyEmptyTabbedPane() const { return TRUE; }
    virtual BOOL AddTab(CWnd* window, BOOL visible, BOOL activate, BOOL detachable);
    virtual BOOL FloatTab(CWnd *, int, AFX_DOCK_METHOD, BOOL);
    virtual BOOL DetachPane(CWnd *, BOOL);
    virtual BOOL RemovePane(CWnd* window);
    virtual BOOL ShowTab(CWnd *, BOOL, BOOL, BOOL);
    virtual CWnd *FindPaneByID(UINT);
    virtual CWnd *FindBarByTabNumber(int, BOOL);
    virtual CWnd *GetFirstVisibleTab(int &);
    virtual void ApplyRestoredTabInfo(BOOL);
    virtual void SerializeTabWindow(CArchive &);
    virtual void SaveSiblingBarIDs(CArchive &);
    virtual void EnableSetCaptionTextToTabName(BOOL);
    virtual BOOL CanSetCaptionTextToTabName() const;
    virtual void GetPaneList(CObList &, CRuntimeClass *);
    virtual void OnActivateTab(int) { }
    HICON GetPaneIcon(BOOL) override;
    BOOL CanFloat() const override;
    BOOL FloatPane(CRect, AFX_DOCK_METHOD, bool) override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void GetMinSize(CSize&) const override;
    void ConvertToTabbedDocument(BOOL) override;
    BOOL Dock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    void StoreRecentDockSiteInfo() override;
    void GetTabArea(CRect &, CRect &) const override;
    BOOL HasAutoHideMode() const override { return FALSE; }
    CMFCAutoHideBar*SetAutoHideMode(BOOL, DWORD, CMFCAutoHideBar*, BOOL) override;
    BOOL ShowTab(CWnd* window, BOOL show, BOOL activate);
};

class CTabbedPane : public CBaseTabbedPane {
    OPENMFC_DECLARE_MFC_SERIAL(CTabbedPane)
public:
    CTabbedPane(int iStyle = 0);
    ~CTabbedPane() override;
    int OnCreate(CREATESTRUCTW* create);

protected:
    DECLARE_MESSAGE_MAP()

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL CheckTabbedBarAlignment();
    void OnPressCloseButton() override;
    void GetTabArea(CRect &, CRect &) const override;
    BOOL IsTabLocationBottom() const override;
    BOOL HasAutoHideMode() const override { return TRUE; }
    BOOL FloatTab(CWnd *, int, AFX_DOCK_METHOD, BOOL) override;
    BOOL DetachPane(CWnd *, BOOL) override;
};

class CUserTool : public CObject {
    OPENMFC_DECLARE_MFC_SERIAL(CUserTool)
public:
    CUserTool();
    virtual ~CUserTool();

    void Serialize(CArchive& ar) override;
    virtual BOOL Invoke();
    virtual HICON SetToolIcon();
    virtual HICON LoadDefaultIcon();
    virtual void DeleteIcon();
    void SetCommand(const wchar_t* command);
    void DrawToolIcon(CDC* pDC, const CRect& rectImage);
    BOOL CopyIconToClipboard();

    friend class CUserToolsManager;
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
    CUserToolsManager(UINT entry, UINT first, UINT last, CRuntimeClass* type,
                      UINT argumentsMenu, UINT directoryMenu);
    ~CUserToolsManager() override;
    CUserTool* CreateNewTool();
    CUserTool* FindTool(UINT id) const;
    BOOL InvokeTool(UINT id);
    BOOL MoveToolUp(CUserTool* tool);
    BOOL MoveToolDown(CUserTool* tool);
    BOOL RemoveTool(CUserTool* tool);
    BOOL LoadState(const wchar_t* profile);
    BOOL SaveState(const wchar_t* profile);
    BOOL IsUserToolCmd(UINT id) const { return id >= m_uiCmdFirst && id <= m_uiCmdLast; }
    UINT GetToolsEntryCmd() const { return m_uiCmdToolsDummy; }
    const CObList& GetUserTools() const { return m_lstUserTools; }

    CObList m_lstUserTools;
    const UINT m_uiCmdToolsDummy = 0;
    const UINT m_uiCmdFirst = 0;
    const UINT m_uiCmdLast = 0;
    CRuntimeClass* m_pToolRTC = nullptr;
    CString m_strFilter;
    CString m_strDefExt;
    UINT m_uiArgumentsMenuID = 0;
    UINT m_uiInitialDirMenuID = 0;
private:
    void ClearTools();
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

    BOOL IsFlatTab() const { return m_bFlat; }
    BOOL IsOneNoteStyle() const { return m_bIsOneNoteStyle; }
    BOOL IsVS2005Style() const { return m_bIsVS2005Style; }
    BOOL IsLeftRightRounded() const { return m_bLeftRightRounded; }
    BOOL IsTransparent() const { return m_bTransparent; }
    BOOL InitializeTabControls();
    DROPEFFECT OnDragEnter(COleDataObject* data, DWORD keys, CPoint point) override {
        return OnDragOver(data, keys, point);
    }
    void DestroyTabControls();
    BOOL HandleTabCommand(HWND source);
    BOOL PreTranslateMessage(MSG* message) override;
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
    void SetResizeMode(ResizeMode mode);
    ResizeMode GetResizeMode() const { return m_resizeMode; }
    void StopResize(BOOL cancel);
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
    BOOL m_bFlat = FALSE;
    BOOL m_bIsOneNoteStyle = FALSE;
    BOOL m_bIsVS2005Style = FALSE;
    BOOL m_bLeftRightRounded = FALSE;
    BOOL m_bSharedScroll = FALSE;
    BOOL m_bScroll = FALSE;
    BOOL m_tabCloseButton = FALSE;
    char _mfctabctrl_splitter_prefix[4]{};
    BOOL m_flatFrame = TRUE;
    BOOL m_bAutoSizeWindow = TRUE;
    BOOL m_bTransparent = FALSE;
    BOOL m_bTopEdge = FALSE;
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
    struct TabButton : CMFCButton {} m_buttons[5];
    static_assert(sizeof(TabButton) == 0xb20);
    ResizeMode m_resizeMode = RESIZE_NO;
    CList<HWND, HWND> m_lstButtons;

private:
    bool StartResize(CPoint point);
    bool PressTabCloseButton(CPoint point);
    void TrackTabCloseButton(CPoint point);
    void CancelTabCloseButton();

protected:
    DECLARE_MESSAGE_MAP()

public:
    // Virtual functions in the order of the public headers.
    virtual void OnDraw(CDC *);
    virtual void AdjustTabs();
    virtual void AdjustTabsScroll();
    virtual void AdjustWndScroll();
    virtual BOOL AllowDestroyEmptyTabbedPane() const { return TRUE; }
    virtual void OnShowTabDocumentsMenu(CPoint point);
    virtual BOOL IsMDITabGroup() const;
    virtual void Draw3DTab(CDC *, CMFCTabInfo *, BOOL);
    virtual void DrawFlatTab(CDC *, CMFCTabInfo *, BOOL);
    virtual void DrawResizeDragRect(const CRect& next, const CRect& previous);
    BOOL OnCommand(WPARAM, LPARAM) override;
    BOOL IsPtInTabArea(CPoint) const override;
    void GetTabArea(CRect &, CRect &) const override;
    BOOL SetImageList(HIMAGELIST) override;
    BOOL SetImageList(UINT, int, COLORREF) override;
    void SetTabsHeight() override;
    int GetTabsHeight() const override;
    void GetTabsRect(CRect &) const override;
    void CalcRectEdit(CRect &) override;
    BOOL SetActiveTab(int) override;
    int GetTabFromPoint(CPoint &) const override;
    CWnd *FindTargetWnd(const CPoint &) override;
    int GetFirstVisibleTabNum() const override;
    void HideSingleTab(BOOL) override;
    DROPEFFECT OnDragOver(COleDataObject*, DWORD, CPoint) override;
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
    void SetName(const wchar_t* lpszName, BOOL bRedraw = TRUE);
    void Redraw();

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
    void SetOwnerList(CMFCPropertyGridCtrl* pWndList);
    void SetModifiedFlag();

    CString m_strName;
    COleVariant m_varValue;
    CString m_strDescr;
    DWORD_PTR m_dwData;
    BOOL m_bModified;
    BOOL m_bEnabled;
    BOOL m_bVisible;
    BOOL m_bExpanded;
    char _propgridproperty_padding[64];

public:
    // Virtual functions in the order of the public headers.
    virtual void ResetOriginalValue();
    virtual void OnDrawName(CDC *, CRect);
    virtual void OnDrawValue(CDC *, CRect);
    virtual void OnDrawExpandBox(CDC *, CRect);
    virtual void OnDrawButton(CDC *, CRect);
    virtual void OnDrawDescription(CDC *, CRect);
    virtual CString FormatProperty();
    virtual BOOL OnUpdateValue();
    virtual BOOL OnEdit(LPPOINT);
    virtual CWnd *CreateInPlaceEdit(CRect, BOOL &);
    virtual CSpinButtonCtrl *CreateSpinControl(CRect);
    virtual BOOL OnEndEdit();
    virtual void OnClickButton(CPoint);
    virtual BOOL OnClickValue(UINT, CPoint);
    virtual BOOL OnDblClk(CPoint);
    virtual void OnSelectCombo();
    virtual void OnCloseCombo();
    virtual BOOL OnSetCursor() const;
    virtual BOOL PushChar(UINT);
    virtual CString GetNameTooltip();
    virtual CString GetValueTooltip();
    virtual void OnClickName(CPoint) { }
    virtual void OnRClickName(CPoint) { }
    virtual void OnRClickValue(CPoint, BOOL) { }
    virtual void OnPosSizeChanged(CRect) { }
    virtual void OnSetSelection(CMFCPropertyGridProperty *) { }
    virtual void OnKillSelection(CMFCPropertyGridProperty *) { }
    virtual void AdjustButtonRect();
    virtual void AdjustInPlaceEditRect(CRect &, CRect &);
    virtual HBRUSH OnCtlColor(CDC *, UINT);
    virtual CComboBox *CreateCombo(CWnd *, CRect);
    virtual void OnDestroyWindow();
    virtual BOOL OnKillFocus(CWnd *) { return TRUE; }
    virtual BOOL OnEditKillFocus() { return TRUE; }
    virtual BOOL HasButton() const;
    virtual BOOL IsProcessFirstClick() const { return TRUE; }
    virtual BOOL HasValueField() const { return TRUE; }
    virtual BOOL TextToVar(const CString &);
    virtual BOOL IsValueChanged() const;
    virtual BOOL OnActivateByTab();
    virtual BOOL OnRotateListValue(BOOL bForward = TRUE);
    virtual const COleVariant& GetValue() const;
    virtual void SetValue(const COleVariant& varValue);
    virtual void SetOriginalValue(const COleVariant& varValue);
    virtual BOOL IsSelected() const;
};

//=============================================================================
// CMFCPropertyGridCtrl - Property grid control
//=============================================================================
class CMFCPropertyGridCtrl : public CWnd {
    DECLARE_DYNAMIC(CMFCPropertyGridCtrl)
public:
    CMFCPropertyGridCtrl();
    virtual ~CMFCPropertyGridCtrl();

    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;
    BOOL PreTranslateMessage(MSG* message) override;
    int AddProperty(CMFCPropertyGridProperty* pProp, int nPos = -1, int bRedraw = TRUE);
    int GetPropertyCount() const;
    CMFCPropertyGridProperty* GetProperty(int nIndex) const;
    BOOL DeleteProperty(CMFCPropertyGridProperty*& pProp, BOOL bRedraw = TRUE, BOOL bAdjustLayout = TRUE);
    BOOL DeleteProperty(void*& pProp, BOOL bRedraw = TRUE, BOOL bAdjustLayout = TRUE);
    CMFCPropertyGridProperty* FindItemByData(DWORD_PTR dwData, BOOL bSearchSubItems = TRUE) const;
    void RemoveAll();
    void ExpandAll(BOOL bExpand = TRUE);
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

    char _propgridctrl_padding[128];

public:
    // Virtual functions in the order of the public headers.
    virtual CMFCHeaderCtrl &GetHeaderCtrl();
    virtual void CloseColorPopup();
    virtual void UpdateColor(COLORREF);
    virtual void AdjustLayout();
    virtual void OnPropertyChanged(CMFCPropertyGridProperty *) const;
    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    virtual void OnChangeSelection(CMFCPropertyGridProperty *, CMFCPropertyGridProperty *) { }
    virtual BOOL EditItem(CMFCPropertyGridProperty *, LPPOINT);
    virtual void OnClickButton(CPoint);
    virtual BOOL EndEditItem(BOOL);
    virtual BOOL ValidateItemData(CMFCPropertyGridProperty *) { return TRUE; }
    virtual int OnDrawProperty(CDC *, CMFCPropertyGridProperty *) const;
    virtual void InitHeader();
    virtual void Init();
    virtual void OnFillBackground(CDC *, CRect);
    virtual void OnDraw(CDC *);
    virtual void OnDrawBorder(CDC *);
    virtual void OnDrawList(CDC *);
    virtual void OnDrawDescription(CDC *, CRect);
    virtual BOOL ProcessClipboardAccelerators(UINT);
    virtual int CompareProps(const CMFCPropertyGridProperty* pProp1, const CMFCPropertyGridProperty* pProp2) const;
    virtual void NotifyAccessibility(CMFCPropertyGridProperty *);
    const AFX_MSGMAP *GetMessageMap() const override;
    void PreSubclassWindow() override;
    CScrollBar*GetScrollBarCtrl(int) const override;
    HRESULT get_accChildCount(LONG*) override;
    HRESULT get_accChild(VARIANT, IDispatch**) override;
    HRESULT get_accName(VARIANT, BSTR*) override;
    HRESULT get_accValue(VARIANT, BSTR*) override;
    HRESULT get_accDescription(VARIANT, BSTR*) override;
    HRESULT get_accRole(VARIANT, VARIANT*) override;
    HRESULT get_accState(VARIANT, VARIANT*) override;
    HRESULT get_accHelp(VARIANT, BSTR*) override;
    HRESULT get_accHelpTopic(BSTR*, VARIANT, LONG*) override;
    HRESULT get_accKeyboardShortcut(VARIANT, BSTR*) override;
    HRESULT get_accFocus(VARIANT*) override;
    HRESULT get_accSelection(VARIANT*) override;
    HRESULT get_accDefaultAction(VARIANT, BSTR*) override;
    HRESULT accSelect(LONG, VARIANT) override;
    HRESULT accLocation(LONG*, LONG*, LONG*, LONG*, VARIANT) override;
    HRESULT accHitTest(LONG, LONG, VARIANT*) override;
    BOOL OnNotify(WPARAM, LPARAM, LRESULT*) override;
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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL SetACCData(CWnd *, CAccessibilityData &);
};

//=============================================================================
// CMFCTasksPane - Tasks pane control
//=============================================================================
class CMFCTasksPane : public CDockablePane {
    DECLARE_DYNAMIC(CMFCTasksPane)
public:
    CMFCTasksPane();
    virtual ~CMFCTasksPane();

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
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
    // The exported task, page, scroll and navigation handlers share the
    // in-place x64 members described by CMFCTasksPaneSupport.h.
    alignas(8) char _taskspane_padding[0x1b18 - sizeof(CDockablePane)];

public:
    // Virtual functions in the order of the public headers.
    virtual void OnPressBackButton();
    virtual void OnPressForwardButton();
    virtual void OnPressHomeButton();
    virtual void OnPressOtherButton(CMFCCaptionMenuButton *, CWnd *);
    virtual void OnClickTask(int, int, UINT, DWORD_PTR);
    virtual void OnOK();
    virtual void OnCancel();
    virtual void ShowCommandMessageString(UINT);
    virtual void Update();
    virtual BOOL IsToolBox() const { return FALSE; }
    virtual void OnFillBackground(CDC *, CRect);
    virtual void OnDrawTasks(CDC *, CRect);
    virtual void OnActivateTasksPanePage() { }
    virtual BOOL GetMRUFileName(CRecentFileList *, int, CString &);
    virtual CSize GetTasksGroupBorders() const;
    virtual void ScrollChild(HWND, int) { }
    virtual int ReposTasks(BOOL);
    virtual CMFCTasksPaneTaskGroup *GroupCaptionHitTest(CPoint) const;
    void Serialize(CArchive&) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    CScrollBar*GetScrollBarCtrl(int) const override;
    BOOL PreTranslateMessage(MSG*) override;
    CPaneFrameWnd *CreateDefaultMiniframe(CRect) override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    BOOL OnSetAccData(long) override;
    BOOL IsAccessibilityCompatible() override { return TRUE; }
    void DoPaint(CDC *) override;
    void OnPressButtons(UINT) override;
    void DrawCaption(CDC *, CRect) override;
    void OnTrackCaptionButtons(CPoint) override;
    void StopCaptionButtonsTracking() override;
    void SetCaptionButtons() override;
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

    void UpdateToolbarOptionsButton();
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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL CanBeDockedToPane(const CDockablePane *) const;
    virtual BOOL IsRollDown() const;
    virtual BOOL IsRollUp() const;
    virtual int GetCaptionHeight() const { return m_nCaptionHeight; }
    virtual BOOL CanBeAttached() const;
    virtual void AddPane(CBasePane* pBar);
    virtual void RemovePane(CBasePane *, BOOL, BOOL);
    virtual void ReplacePane(CBasePane *, CBasePane *);
    virtual CDockablePane *DockPane(BOOL &);
    virtual void CheckGripperVisibility() { }
    virtual void SetCaptionButtons(DWORD);
    virtual BOOL SetPreDockState(AFX_PREDOCK_STATE, CBasePane *, AFX_DOCK_METHOD);
    virtual void OnMovePane(CPane *, CPoint);
    virtual void OnDockToRecentPos();
    virtual BOOL OnBeforeDock();
    virtual int GetPaneCount() const;
    virtual int GetVisiblePaneCount() const;
    virtual CWnd* GetPane() const;
    virtual CWnd* GetFirstVisiblePane() const;
    virtual AFX_DOCK_TYPE GetDockingMode() const;
    virtual void SizeToContent();
    virtual CString GetCaptionText();
    virtual void CalcBorderSize(CRect& rect) const;
    virtual void CalcExpectedDockedRect(CWnd *, CPoint, CRect &, BOOL &, CDockablePane **);
    virtual CBasePane *PaneFromPoint(CPoint, int, BOOL);
    virtual void GetCaptionRect(CRect& rect) const;
    virtual void OnPaneRecalcLayout();
    virtual void AdjustLayout();
    virtual BOOL SaveState(LPCTSTR, UINT);
    virtual BOOL LoadState(LPCTSTR, UINT);
    virtual void SetDockState(CDockingManager *);
    virtual void StoreRecentDockSiteInfo(CPane *);
    virtual void StoreRecentTabRelatedInfo(CDockablePane *, CDockablePane *);
    virtual void OnShowPane(CDockablePane *, BOOL) { }
    virtual LRESULT HitTest(CPoint, BOOL);
    virtual void RemoveNonValidPanes();
    virtual void OnSetRollUpTimer();
    virtual void OnKillRollUpTimer();
    virtual void AdjustPaneFrames() { }
    virtual void ConvertToTabbedDocument();
    virtual BOOL Create(const wchar_t* lpszClassName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, CCreateContext* pContext = nullptr);
    virtual BOOL CreateEx(DWORD, LPCTSTR, DWORD, const RECT &, CWnd *, CCreateContext *);
    virtual void OnCapture(BOOL);
    virtual void EnterDragMode(HWND);
    virtual void OnDrawBorder(CDC *);
    virtual void OnDrawCaptionButtons(CDC *);
    virtual void SaveRecentFloatingState();
    virtual BOOL OnCloseMiniFrame();
    virtual void CloseMiniFrame();
    virtual void OnPressButtons(UINT hit);
    virtual CDockablePane *DockPaneStandard(BOOL &);
    virtual void AddButton(UINT);
    virtual void OnTrackCaptionButtons(CPoint);
    virtual void StopCaptionButtonsTracking();
    virtual void CalcMinSize(CSize& size, MINMAXINFO* pMMI);
    virtual void OnCheckRollState();
    virtual void RecalcCaptionHeight();
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);
    void RemovePane(CBasePane* pBar, BOOL bDestroy = FALSE);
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

protected:
    // OpenMFC's compact field remains at +0x08 for existing users. Retail
    // m_pParentWnd is +0x1b0; manager lists/preview state beyond this allocation
    // are kept in the pThis-keyed DockingManagerState side table.
    CFrameWnd* m_pParentWnd;
    char _dockingmanager_padding[128];

public:
    // Virtual functions in the order of the public headers.
    virtual CBasePane *PaneFromPoint(CPoint, int, bool, CRuntimeClass *, BOOL, const CBasePane *) const;
    virtual CBasePane *PaneFromPoint(CPoint, int, DWORD &, CRuntimeClass *, const CBasePane *) const;
    virtual CPaneFrameWnd *FrameFromPoint(CPoint, CPaneFrameWnd *, BOOL) const;
    virtual AFX_CS_STATUS DeterminePaneAndStatus(CPoint, int, DWORD, CBasePane **, const CBasePane *, const CBasePane *);
    virtual BOOL AddMiniFrame(CPaneFrameWnd *);
    virtual BOOL RemoveMiniFrame(CPaneFrameWnd *);
    virtual CBasePane *FindPaneByID(UINT, BOOL);
    virtual CDockSite *FindDockSite(DWORD, BOOL);
    virtual CDockSite *FindDockSiteByPane(CPane *);
    virtual void FixupVirtualRects();
    virtual void RecalcLayout(BOOL);
    virtual void AdjustDockingLayout(HDWP);
    virtual BOOL OnMoveMiniFrame(CWnd *);
    virtual void AdjustPaneFrames();
    virtual BOOL SaveState(LPCTSTR, UINT);
    virtual BOOL LoadState(LPCTSTR, UINT);
    virtual void SetDockState();
    virtual BOOL ShowPanes(BOOL);
    virtual void ShowDelayShowMiniFrames(BOOL);
    virtual void OnActivateFrame(BOOL);
    virtual BOOL AdjustRectToClientArea(CRect &, DWORD);
    void RecalcLayout();
};

// The manager inside a frame window has the size of the public class. While its
// frame exists, CDockingManager.cpp keeps the public members up to date there.
class CFrameDockingManager : public CDockingManager {
public:
    explicit CFrameDockingManager(CFrameWnd* frame);

private:
    BYTE m_publicMembers[872 - sizeof(CDockingManager)]{};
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
    void OnUpdateFrameMenu(HMENU hMenuAlt) override;
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    CMFCVisualManager* GetVisualManager() const;
    CDockingManager* GetDockingManager();
    BOOL EnableDocking(DWORD dwDockStyle);

    // Command UI update handlers
    void OnUpdatePaneMenu(CCmdUI* pCmdUI);

    BOOL m_bIsTlbCustMode = FALSE;
    BOOL m_bContextHelp = FALSE;
    BOOL m_bWasMaximized = FALSE;
    BOOL m_bIsMinimized = FALSE;
    HMENU m_hmenuWindow = nullptr;
    CFrameImpl m_Impl;
    CFrameDockingManager m_dockManager;
    CFrameWnd* m_pPrintPreviewFrame = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual void AdjustDockingLayout(HDWP);
    virtual BOOL OnMoveMiniFrame(CWnd *);
    virtual void AdjustClientArea();
    virtual COleClientItem *GetInPlaceActiveItem();
    virtual BOOL OnShowPopupMenu(CMFCPopupMenu *);
    virtual BOOL OnShowCustomizePane(CMFCPopupMenu *, UINT);
    virtual void OnClosePopupMenu(CMFCPopupMenu *);
    virtual BOOL OnDrawMenuImage(CDC *, const CMFCToolBarMenuButton *, const CRect &);
    virtual BOOL OnMenuButtonToolHitTest(CMFCToolBarButton *, TTTOOLINFOW *) { return FALSE; }
    virtual BOOL GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &) { return FALSE; }
    virtual void OnDrawMenuLogo(CDC *, CMFCPopupMenu *, const CRect &) { }
    virtual BOOL OnTearOffMenu(CMFCPopupMenu *, CPane *) { return TRUE; }
    virtual BOOL OnShowPanes(BOOL);
    virtual BOOL OnCloseMiniFrame(CPaneFrameWnd *) { return TRUE; }
    virtual BOOL OnCloseDockingPane(CDockablePane *) { return TRUE; }
    int OnCmdMsg(unsigned int, int, void*, AFX_CMDHANDLERINFO*) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    void WinHelpW(ULONG_PTR, UINT) override;
    void HtmlHelpW(ULONG_PTR, UINT) override;
    BOOL OnCommand(WPARAM, LPARAM) override;
    BOOL PreTranslateMessage(MSG*) override;
    void RecalcLayout(BOOL) override;
    BOOL NegotiateBorderSpace(UINT, RECT*) override;
    void OnUpdateFrameTitle(BOOL) override;
    void DelayUpdateFrameMenu(HMENU) override;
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
    void OnUpdateFrameMenu(HMENU hMenuAlt) override;
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    CMFCVisualManager* GetVisualManager() const;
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

    // Command UI update handlers
    void OnUpdatePaneMenu(CCmdUI* pCmdUI);

    // The members of the public class. Its inline functions read them, and so
    // do classes of a program that derive from it.
    CString m_strWindowsDlgMenuText;
    HMENU m_hmenuWindow = nullptr;
    UINT m_uiWindowsDlgMenuId = 0;
    BOOL m_bIsTlbCustMode = FALSE;
    BOOL m_bContextHelp = FALSE;
    BOOL m_bDoSubclass = TRUE;
    BOOL m_bShowWindowsDlgAlways = FALSE;
    BOOL m_bShowWindowsDlgHelpButton = FALSE;
    BOOL m_bCanConvertControlBarToMDIChild = FALSE;
    BOOL m_bWasMaximized = FALSE;
    BOOL m_bIsMinimized = FALSE;
    BOOL m_bClosing = FALSE;
    int m_nFrameID = 0;
    CFrameWnd* m_pPrintPreviewFrame = nullptr;
    CDockingManager m_dockManager;
    BYTE m_managerPadding[0x368 - sizeof(CDockingManager)]{};
    alignas(8) BYTE m_frameImpl[0x190]{};       // CFrameImpl m_Impl
    alignas(8) BYTE m_wndClientArea[0x3ff0]{};  // CMDIClientAreaWnd

public:
    // Virtual functions in the order of the public headers.
    virtual void AdjustDockingLayout(HDWP);
    virtual BOOL OnMoveMiniFrame(CWnd *);
    virtual BOOL OnShowMDITabContextMenu(CPoint, DWORD, BOOL);
    virtual CMDIChildWndEx* ControlBarToTabbedDocument(CDockablePane* pane);
    virtual BOOL TabbedDocumentToControlBar(CMDIChildWndEx* document);
    virtual BOOL CanConvertControlBarToMDIChild();
    virtual BOOL OnSetMenu(HMENU);
    virtual BOOL OnShowPopupMenu(CMFCPopupMenu *);
    virtual BOOL OnShowCustomizePane(CMFCPopupMenu *, UINT);
    virtual void OnClosePopupMenu(CMFCPopupMenu *);
    virtual BOOL OnDrawMenuImage(CDC *, const CMFCToolBarMenuButton *, const CRect &);
    virtual BOOL OnMenuButtonToolHitTest(CMFCToolBarButton *, TTTOOLINFOW *) { return FALSE; }
    virtual BOOL GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &) { return FALSE; }
    virtual BOOL OnEraseMDIClientBackground(CDC *) { return FALSE; }
    virtual void OnSizeMDIClient(const CRect &, const CRect &) { }
    virtual void OnDrawMenuLogo(CDC *, CMFCPopupMenu *, const CRect &) { }
    virtual BOOL OnTearOffMenu(CMFCPopupMenu *, CPane *) { return TRUE; }
    virtual BOOL OnShowPanes(BOOL);
    virtual void AdjustClientArea();
    virtual BOOL OnCloseMiniFrame(CPaneFrameWnd *) { return TRUE; }
    virtual BOOL OnCloseDockingPane(CDockablePane *) { return TRUE; }
    virtual BOOL LoadMDIState(const wchar_t* profile);
    virtual BOOL SaveMDIState(const wchar_t* profile);
    virtual CMDIChildWndEx* CreateDocumentWindow(const wchar_t* name, CObject* state);
    virtual CMDIChildWndEx* CreateNewWindow(const wchar_t* name, CObject* state);
    virtual COleClientItem *GetInPlaceActiveItem();
    int OnCmdMsg(unsigned int, int, void*, AFX_CMDHANDLERINFO*) override;
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    void WinHelpW(ULONG_PTR, UINT) override;
    void HtmlHelpW(ULONG_PTR, UINT) override;
    BOOL OnCommand(WPARAM, LPARAM) override;
    BOOL PreTranslateMessage(MSG*) override;
    BOOL LoadFrame(UINT, DWORD, CWnd*, CCreateContext*) override;
    void RecalcLayout(BOOL) override;
    BOOL NegotiateBorderSpace(UINT, RECT*) override;
    HWND GetWindowMenuPopup(HMENU) override;
};

// The window that stands for a document on the taskbar.
class CMDITabProxyWnd : public CWnd {
public:
    CMDITabProxyWnd();
    ~CMDITabProxyWnd() override;
    static CRuntimeClass* AFXAPI GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override;

    void SetRelatedMDIChildFrame(CMDIChildWndEx* document);
    HBITMAP GetClientBitmap(int width, int height, BOOL thumbnail);
    BOOL IsMDIChildActive() const;

    BOOL OnSendIconicThumbnail(int width, int height);
    BOOL OnSendIconicLivePreviewBitmap();
    void OnActivate(UINT state, CWnd* other, BOOL minimized);
    int OnMouseActivate(CWnd* desktop, UINT hitTest, UINT message);
    void OnSysCommand(UINT command, LPARAM lParam);
    void OnClose();

    CMDIChildWndEx* m_pRelatedMDIChildFrame = nullptr;
};

class CMDIChildWndEx : public CMDIChildWnd {
    DECLARE_DYNAMIC(CMDIChildWndEx)
public:
    CMDIChildWndEx();
    virtual ~CMDIChildWndEx();
    void OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState) override;

    void AddTabbedPane(CDockablePane* pane);
    CDockablePane* GetTabbedPane() const;
    BOOL AttachTabbedPane(CDockablePane& pane);
    BOOL RestoreTabbedPane(BOOL restoreDocking);
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void OnSize(UINT type, int width, int height);

    CMFCTabCtrl* m_pRelatedTabGroup = nullptr;
    BOOL m_bToBeDestroyed = FALSE;
    BOOL m_bWasMaximized = FALSE;
    BOOL m_bIsMinimized = FALSE;
    CRect m_rectOriginal{0, 0, 0, 0};    // the placement before the document covered the client area
    BOOL m_bActivating = FALSE;
    BOOL m_bInOnCreate = FALSE;
    CFrameImpl m_Impl;
    CFrameDockingManager m_dockManager;
    CDockablePane* m_pTabbedControlBar = nullptr;
    CMDIFrameWndEx* m_pMDIFrame = nullptr;
    CMDITabProxyWnd m_tabProxyWnd;
    BOOL m_bTabRegistered = FALSE;
    BOOL m_bEnableTaskbarThumbnailClip = TRUE;

protected:
    DECLARE_MESSAGE_MAP()

public:
    // Virtual functions in the order of the public headers.
    virtual void AdjustDockingLayout(HDWP);
    virtual BOOL OnMoveMiniFrame(CWnd *);
    virtual BOOL GetToolbarButtonToolTipText(CMFCToolBarButton *, CString &) { return FALSE; }
    virtual void RegisterTaskbarTab(CMDIChildWndEx *);
    virtual CString GetFrameText() const;
    virtual HICON GetFrameIcon() const;
    virtual BOOL CanShowOnMDITabs();
    virtual BOOL CanShowOnWindowsList() { return TRUE; }
    virtual BOOL IsReadOnly() { return FALSE; }
    virtual void UpdateTaskbarTabIcon(HICON);
    virtual BOOL CanShowOnTaskBarTabs() { return TRUE; }
    virtual HBITMAP OnGetIconicThumbnail(int, int) { return nullptr; }
    virtual HBITMAP OnGetIconicLivePreviewBitmap(BOOL, CPoint &) { return nullptr; }
    virtual BOOL OnTaskbarTabThumbnailStretch(HBITMAP, const CRect &, HBITMAP, const CRect &);
    virtual CWnd *GetTaskbarPreviewWnd();
    virtual void OnPressTaskbarThmbnailCloseButton();
    virtual void OnTaskbarTabThumbnailActivate(UINT, CWnd *, BOOL);
    virtual int OnTaskbarTabThumbnailMouseActivate(CWnd *, UINT, UINT);
    virtual CRect GetTaskbarThumbnailClipRect() const;
    virtual const wchar_t* GetDocumentName(CObject** state);
    virtual BOOL SetTaskbarThumbnailClipRect(CRect);
    virtual void ActivateTopLevelFrame();
    virtual void SetTaskbarTabText(LPCTSTR);
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    BOOL PreTranslateMessage(MSG*) override;
    void RecalcLayout(BOOL) override;
    void ActivateFrame(int) override;
    void OnUpdateFrameTitle(BOOL) override;
    BOOL IsTabbedMDIChild() override;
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

public:
    // Virtual functions in the order of the public headers.
    virtual INT_PTR AddItem(const wchar_t* lpszItem, DWORD_PTR dwData = 0);
    virtual INT_PTR AddSortedItem(const wchar_t* lpszItem, DWORD_PTR dwData = 0);
    virtual CComboBox *CreateCombo(CWnd *, const CRect &);
    virtual CMFCToolBarComboBoxEdit *CreateEdit(CWnd *, const CRect &, DWORD);
    virtual CEdit *GetEditCtrl();
    virtual void DuplicateData() { }
    virtual void ClearData() { }
    virtual int Compare(const wchar_t* lpszItem1, const wchar_t* lpszItem2);
    virtual CString GetPrompt() const;
    void CopyFrom(const CMFCToolBarButton&) override;
    void OnDraw(CDC*, const CRect&, CMFCToolBarImages*, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    SIZE OnCalculateSize(CDC*, const CSize&, BOOL) override;
    BOOL OnClick(CWnd*, BOOL) override;
    void OnChangeParentWnd(CWnd*) override;
    BOOL ExportToMenuButton(CMFCToolBarMenuButton&) const override;
    BOOL NotifyCommand(int) override;
    void OnAddToCustomizePage() override;
    HBRUSH OnCtlColor(CDC*, UINT) override;
    void OnGlobalFontsChanged() override;
    int OnDrawOnCustomizeList(CDC*, const CRect&, BOOL) override;
    void OnShow(BOOL) override;
    void SetStyle(UINT) override;
    void EnableWindow(BOOL) override;
    BOOL IsWindowVisible() override;
    BOOL IsOwnerOf(HWND) override;
    BOOL HasFocus() const override;
    BOOL OnUpdateToolTip(CWnd*, int, CToolTipCtrl&, CString&) override;
    BOOL SetACCData(CWnd*, CAccessibilityData&) override;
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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL AddFont(ENUMLOGFONT *, int, LPCTSTR);
    void CopyFrom(const CMFCToolBarButton&) override;
    CComboBox *CreateCombo(CWnd *, const CRect &) override;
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

public:
    CComboBox *CreateCombo(CWnd *, const CRect &) override;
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


    static CMFCToolBarEditBoxButton* GetByCmd(UINT uiCmd);
    static CString GetContentsAll(UINT uiCmd);
    static BOOL SetContentsAll(UINT uiCmd, const CString& sContents);

    BOOL m_bFlat;

    char _pad[36];  // CMFCToolBarEditBoxButton real sizeof 176 (base 136 + 4 + 36)

public:
    // Virtual functions in the order of the public headers.
    virtual CEdit *CreateEdit(CWnd *, const CRect &);
    virtual void SetContents(const CString& sContents);
    virtual void GetEditBorder(CRect &);
    virtual void OnShowEditbox(BOOL) { }
    void CopyFrom(const CMFCToolBarButton&) override;
    void OnDraw(CDC*, const CRect&, CMFCToolBarImages*, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    SIZE OnCalculateSize(CDC*, const CSize&, BOOL) override;
    BOOL OnClick(CWnd*, BOOL) override;
    void OnChangeParentWnd(CWnd*) override;
    BOOL NotifyCommand(int) override;
    void OnAddToCustomizePage() override;
    HBRUSH OnCtlColor(CDC*, UINT) override;
    BOOL HaveHotBorder() const override;
    void OnGlobalFontsChanged() override;
    int OnDrawOnCustomizeList(CDC*, const CRect&, BOOL) override;
    void OnShow(BOOL) override;
    const CRect GetInvalidateRect() const override;
    void SetStyle(UINT) override;
    BOOL OnUpdateToolTip(CWnd*, int, CToolTipCtrl&, CString&) override;
    BOOL SetACCData(CWnd*, CAccessibilityData&) override;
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

public:
    // Virtual functions in the order of the public headers.
    virtual void DuplicateData() { }
    virtual CMFCToolBarDateTimeCtrlImpl *CreateDateTimeCtrl(CWnd *, const CRect &);
    void CopyFrom(const CMFCToolBarButton&) override;
    void OnDraw(CDC*, const CRect&, CMFCToolBarImages*, BOOL, BOOL, BOOL, BOOL, BOOL) override;
    SIZE OnCalculateSize(CDC*, const CSize&, BOOL) override;
    BOOL OnClick(CWnd*, BOOL) override;
    void OnChangeParentWnd(CWnd*) override;
    BOOL ExportToMenuButton(CMFCToolBarMenuButton&) const override;
    BOOL NotifyCommand(int) override;
    void OnAddToCustomizePage() override;
    HBRUSH OnCtlColor(CDC*, UINT) override;
    BOOL HaveHotBorder() const override;
    void OnGlobalFontsChanged() override;
    int OnDrawOnCustomizeList(CDC*, const CRect&, BOOL) override;
    void OnShow(BOOL) override;
    void SetStyle(UINT) override;
    BOOL OnUpdateToolTip(CWnd*, int, CToolTipCtrl&, CString&) override;
};

class CMFCToolBarMenuButton : public CMFCToolBarButton {
    DECLARE_SERIAL(CMFCToolBarMenuButton)
public:
    CMFCToolBarMenuButton();
    CMFCToolBarMenuButton(UINT uiID, HMENU hMenu, int image, const wchar_t* lpszText = nullptr, BOOL bUserButton = FALSE);
    CMFCToolBarMenuButton(const CMFCToolBarMenuButton& src);
    virtual ~CMFCToolBarMenuButton();
    void Serialize(CArchive& archive) override;

    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal);
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled);
    void DrawMenuItem(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL customize,
                      BOOL hot, BOOL grayDisabled, BOOL contentOnly);
    BOOL ClickMenu(CWnd* parent, const POINT* clientPoint);
    virtual BOOL OpenPopupMenu(CWnd* parent);
    CMFCPopupMenu* GetOpenPopup() const;
    UINT GetTearOff() const;
    bool IsMenuPaletteMode() const;
    void OnPopupClosed(const CMFCPopupMenu* popup, HWND parent);
    void Initialize(UINT uiID, HMENU hMenu, int image, const wchar_t* lpszText, BOOL bUserButton);
    virtual void CreateFromMenu(HMENU hMenu);
    virtual HMENU CreateMenu() const;
    void CopyFrom(const CMFCToolBarButton& src) override;
    BOOL OnClick(CWnd* parent, BOOL delay = TRUE) override;
    void OnChangeParentWnd(CWnd* parent) override;
    BOOL HaveHotBorder() const override { return FALSE; }
    void OnCancelMode() override;
    BOOL OnContextHelp(CWnd* parent) override { return OnClick(parent, FALSE); }
    int OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) override;
    BOOL IsDroppedDown() const override { return GetOpenPopup() != nullptr; }
    virtual CMFCPopupMenu* CreatePopupMenu();
    virtual void OnAfterCreatePopupMenu() {}
    virtual BOOL IsEmptyMenuAllowed() const { return FALSE; }
    BOOL OnBeforeDrag() const override;
    void SaveBarState() override;
    void ResetImageToDefault() override;
    void SetRadio() override;
    BOOL CompareWith(const CMFCToolBarButton& other) const override;
    virtual BOOL IsBorder() const { return TRUE; }
    virtual BOOL OnClickMenuItem() { return FALSE; }
    virtual BOOL IsExclusive() const { return FALSE; }
    virtual BOOL HasButton() const { return FALSE; }
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
    virtual BOOL IsTearOffMenu() const { return GetTearOff() != 0; }
    virtual void SetTearOff(UINT id);

    bool HasMenu() const { return !m_listCommands.IsEmpty() || m_nID == UINT(-1) || m_bMenuOnly; }
    HMENU RefreshMenuHandle();
    const CObList& GetCommands() const { return m_listCommands; }
    CMFCPopupMenu* GetPopupMenu() const { return m_pPopupMenu; }
    void SetMenuOnly(BOOL enable) { m_bMenuOnly = enable; }
    void SetMessageWnd(CWnd* wnd) { m_pWndMessage = wnd; }
    int GetPaletteRows() const { return m_nPaletteRows; }
    void EnableQuickCustomize() { m_bQuickCustomMode = TRUE; }
    BOOL IsQuickMode() { return m_bQuickCustomMode; }
    BOOL IsClickedOnMenu() const { return m_bClickedOnMenu; }
    void Initialize();

    CObList m_listCommands;
    CMFCPopupMenu* m_pPopupMenu;
    BOOL m_bDrawDownArrow, m_bMenuMode, m_bDefault, m_bClickedOnMenu, m_bHorz;
    BOOL m_bToBeClosed, m_bMenuOnly, m_bIsRadio, m_bMenuPaletteMode;
    BOOL m_bQuickCustomMode, m_bShowAtRightSide;
    UINT m_uiTearOffBarID;
    int m_nPaletteRows;
    CWnd* m_pWndMessage;
    CRect m_rectArrow, m_rectButton;
};
static_assert(sizeof(CMFCToolBarMenuButton) == 0x128);
static_assert(offsetof(CMFCToolBarMenuButton, m_listCommands) == 0x88);
static_assert(offsetof(CMFCToolBarMenuButton, m_pPopupMenu) == 0xc0);
static_assert(offsetof(CMFCToolBarMenuButton, m_rectButton) == 0x118);

class CMFCToolBarMenuButtonsButton : public CMFCToolBarButton {
    DECLARE_DYNCREATE(CMFCToolBarMenuButtonsButton)
public:
    CMFCToolBarMenuButtonsButton();
    explicit CMFCToolBarMenuButtonsButton(UINT uiSystemCommand);
    ~CMFCToolBarMenuButtonsButton() override;
    void CopyFrom(const CMFCToolBarButton& src) override;
    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) override;
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) override;
    BOOL CanBeStored() const override { return FALSE; }
    BOOL HaveHotBorder() const override { return FALSE; }
    void Serialize(CArchive&) override {} // Caption buttons are recreated by the MDI menu bar.

    UINT m_uiSystemCommand;
};
static_assert(sizeof(CMFCToolBarMenuButtonsButton) == 0x90);
static_assert(offsetof(CMFCToolBarMenuButtonsButton, m_uiSystemCommand) == 0x88);

class CMFCToolBarSystemMenuButton : public CMFCToolBarMenuButton {
    DECLARE_SERIAL(CMFCToolBarSystemMenuButton)
public:
    CMFCToolBarSystemMenuButton();
    CMFCToolBarSystemMenuButton(HMENU menu, HICON icon);
    ~CMFCToolBarSystemMenuButton() override;
    void CopyFrom(const CMFCToolBarButton& src) override;
    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) override;
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) override;
    void OnDblClk(CWnd* wnd) override;
    BOOL CanBeStored() const override { return FALSE; }
    BOOL HaveHotBorder() const override { return FALSE; }
    void Serialize(CArchive&) override {} // The icon and HMENU belong to the active MDI child.
    void OnCancelMode() override;
    void CreateFromMenu(HMENU menu) override;
    HMENU CreateMenu() const override;
    BOOL IsBorder() const override { return FALSE; }
    void OnAfterCreatePopupMenu() override;

    HICON GetSysMenuIcon() const { return m_hSysMenuIcon; }
    HMENU GetSysMenu() const { return m_hSystemMenu; }

    HICON m_hSysMenuIcon = nullptr;
    HMENU m_hSystemMenu = nullptr;
};
static_assert(sizeof(CMFCToolBarSystemMenuButton) == 0x138);
static_assert(offsetof(CMFCToolBarSystemMenuButton, m_hSystemMenu) == 0x130);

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

    void CopyOriginalMenuItemsFromMenu(UINT resource, CMFCPopupMenuBar& menuBar);
    void CopyOriginalMenuItemsToMenu(UINT resource, CMFCPopupMenuBar& menuBar);
    void SetDontCloseActiveMenu(BOOL keep = TRUE) { m_bDontCloseActiveMenu = keep; }

protected:
    openmfc::detail::MenuMap<UINT, HMENU> m_Menus;
    openmfc::detail::MenuMap<CString, HMENU> m_MenuNames;
    openmfc::detail::MenuMap<UINT, CObList*> m_MenuOriginalItems;
    UINT m_nLastCommandID = 0;
    BOOL m_bTrackMode = FALSE;
    BOOL m_bDontCloseActiveMenu = FALSE;
};
static_assert(sizeof(CContextMenuManager) == 0xc0);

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

public:
    const AFX_MSGMAP *GetMessageMap() const override;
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

class CMenuHash {
public:
    CMenuHash();
    virtual ~CMenuHash();

    BOOL LoadMenuBar(HMENU hMenu, CMFCToolBar* pBar);
    BOOL SaveMenuBar(HMENU hMenu, CMFCToolBar* pBar);
    BOOL RemoveMenu(HMENU hMenu);
    void CleanUp();

    BOOL IsActive() const { return m_bIsActive; }

protected:
    openmfc::detail::MenuMap<HMENU, HANDLE> m_StoredMenues;
    BOOL m_bIsActive = FALSE;
};
static_assert(sizeof(CMenuHash) == 0x48);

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

    BOOL m_bDialogApp = FALSE;
    BOOL m_bIsDragging = FALSE;
};
static_assert(sizeof(CGlobalUtils) == 16);

class CShellManager : public CObject {
public:
    CShellManager();
    ~CShellManager() override;

    static int CALLBACK BrowseCallbackProc(HWND hwnd, UINT uMsg, LPARAM lParam, LPARAM lpData);
    BOOL BrowseForFolder(CString& strOutFolder, CWnd* pWndParent, const wchar_t* lpszInitialFolder,
                         const wchar_t* lpszTitle, UINT ulFlags, int* piFolderImage);
    LPITEMIDLIST ConcatenateItem(LPCITEMIDLIST pidl1, LPCITEMIDLIST pidl2);
    LPITEMIDLIST CopyItem(LPCITEMIDLIST pidl);
    LPITEMIDLIST CreateItem(UINT cbSize);
    void FreeItem(LPITEMIDLIST pidl);
    UINT GetItemCount(LPCITEMIDLIST pidl);
    UINT GetItemSize(LPCITEMIDLIST pidl);
    LPITEMIDLIST GetNextItem(LPCITEMIDLIST pidl);
    int GetParentItem(LPCITEMIDLIST pidl, LPITEMIDLIST& pidlParent);
    HRESULT ItemFromPath(const wchar_t* lpszPath, LPITEMIDLIST& pidl);

protected:
    IMalloc* m_pMalloc = nullptr;
    const wchar_t* m_lpszInitialPath = nullptr;
};

class CWinAppEx : public CWinApp {
    DECLARE_DYNAMIC(CWinAppEx)
public:
    explicit CWinAppEx(BOOL bResourceSmartUpdate = TRUE);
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
    BOOL IsResourceSmartUpdate() const { return m_bResourceSmartUpdate; }
    int GetDataVersionMajor() const { return m_iSavedVersionMajor; }
    int GetDataVersionMinor() const { return m_iSavedVersionMinor; }
    int GetDataVersion() const;
    const wchar_t* GetRegistryBase() const { return m_strRegSection; }
    const wchar_t* SetRegistryBase(const wchar_t* lpszSectionName);
    CString GetRegSectionPath(const wchar_t* lpszSectionAdd = nullptr);
    int GetInt(const wchar_t* lpszEntry, int nDefault = 0);
    BOOL WriteInt(const wchar_t* lpszEntry, int nValue);
    CString GetString(const wchar_t* lpszEntry, const wchar_t* lpszDefault = L"");
    BOOL WriteString(const wchar_t* lpszEntry, const wchar_t* lpszValue);
    BOOL IsStateExists(const wchar_t* lpszSectionName);
    virtual int ExitInstance() override;

    BOOL m_bLoadUserToolbars = TRUE;
    BOOL m_bExitingFullScreenMode = FALSE;
    CString m_strRegSection;
    BOOL m_bKeyboardManagerAutocreated = FALSE;
    BOOL m_bContextMenuManagerAutocreated = FALSE;
    BOOL m_bMouseManagerAutocreated = FALSE;
    BOOL m_bUserToolsManagerAutoCreated = FALSE;
    BOOL m_bTearOffManagerAutoCreated = FALSE;
    BOOL m_bShellManagerAutocreated = FALSE;
    BOOL m_bTooltipManagerAutocreated = FALSE;
    BOOL m_bForceDockStateLoad = FALSE;
    BOOL m_bLoadSaveFrameBarsOnly = FALSE;
    BOOL m_bSaveState = TRUE;
    BOOL m_bForceImageReset = FALSE;
    BOOL m_bLoadWindowPlacement = TRUE;
    BOOL m_bDeferShowOnFirstWindowPlacementLoad = FALSE;
    const BOOL m_bResourceSmartUpdate;
    int m_iSavedVersionMajor = -1;
    int m_iSavedVersionMinor = -1;

    // Managers are process-wide. Only ownership flags belong to the SDK object.
    static CContextMenuManager* m_pContextMenuManager;
private:
    static CTooltipManager* m_pTooltipManager;
    void ReleaseManagers();

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL LoadState(const wchar_t* lpszSectionName = nullptr, void* pFrameImpl = nullptr);
    virtual BOOL CleanState(const wchar_t* lpszSectionName = nullptr);
    virtual BOOL SaveState(const wchar_t* lpszSectionName = nullptr, void* pFrameImpl = nullptr);
    virtual BOOL OnViewDoubleClick(CWnd *, int);
    virtual BOOL ShowPopupMenu(UINT, const CPoint &, CWnd *);
    virtual void OnAppContextHelp(CWnd *, const DWORD *);
    virtual BOOL OnWorkspaceIdle(CWnd *) { return FALSE; }
    virtual void OnClosingMainFrame(void*);
    virtual void PreLoadState() { }
    virtual void LoadCustomState() { }
    virtual void PreSaveState() { }
    virtual void SaveCustomState() { }
    virtual BOOL LoadWindowPlacement(CRect &, int &, int &);
    virtual BOOL StoreWindowPlacement(const CRect &, int, int);
    virtual BOOL ReloadWindowPlacement(CFrameWnd *);
};

class CMFCDesktopAlertDialog;
class CMFCDesktopAlertWndInfo;
class CMFCDesktopAlertWndButton : public CMFCButton {
public:
    void OnFillBackground(CDC* dc, const CRect& rect) override;
    void OnDrawBorder(CDC* dc, CRect& rect, UINT state) override;
    void OnDraw(CDC* dc, const CRect& rect, UINT state) override;
    BOOL m_bIsCaptionButton = FALSE;
    BOOL m_bIsCloseButton = FALSE;
};
static_assert(sizeof(CMFCDesktopAlertWndButton) == 0xb28);

class CMFCDesktopAlertWnd : public CWnd {
public:
    CMFCDesktopAlertWnd() = default;
    ~CMFCDesktopAlertWnd() override;
    CRuntimeClass* GetRuntimeClass() const override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    virtual BOOL Create(CWnd* owner, UINT id, HMENU menu, CPoint point, CRuntimeClass* runtime);
    virtual BOOL Create(CWnd* owner, CMFCDesktopAlertWndInfo& params, HMENU menu, CPoint point);
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    virtual CSize GetDialogSize();
    virtual BOOL OnBeforeShow(CPoint&) { return TRUE; }
    virtual void OnDraw(CDC* dc);
    virtual int GetCaptionHeight();
    virtual BOOL OnClickLinkButton(UINT) { return FALSE; }
    BOOL ProcessCommand(HWND control);
    CRect GetCaptionRect();
    void StartAnimation(BOOL show);
    void DrawAnimation(CDC* dc);
    BOOL CommonCreate(CPoint point, CMFCDesktopAlertWndInfo* params);
    void StartWindowMove();
    void OnTimer(UINT_PTR id);
    void OnNcDestroy();
    BOOL OnEraseBkgnd(CDC*);
    void OnPaint();
    void OnDestroy();
    void OnClose();
    void OnWindowPosChanged(WINDOWPOS* pos);
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnCancelMode();
    void OnLButtonDown(UINT flags, CPoint point);
    LRESULT OnPrintClient(CDC* dc, UINT flags);
    LRESULT Print(WPARAM wp, LPARAM lp);
    void SetAnimationSpeed(UINT speed);

    CWnd* m_pWndOwner = nullptr;
    CPoint m_ptLastPos{-1, -1};
    CPoint m_ptStartMove{-1, -1};
    BOOL m_bMoving = FALSE;
    BOOL m_bIsActive = FALSE;
    BOOL m_bHasCloseButton = TRUE;
    BOOL m_bSmallCaption = TRUE;
    UINT m_uiDlgResID = 0;
    int m_nAutoCloseTime = 3000;
    int m_nBtnMarginVert = 2;
    int m_nBtnMarginHorz = 2;
    BYTE m_nTransparency = 255;
    HMENU m_hMenu = nullptr;
    CMFCDesktopAlertDialog* m_pWndDlg = nullptr;
    CMFCDesktopAlertWndButton m_btnClose;
    CMFCDesktopAlertWndButton m_btnMenu;
    int m_AnimationType = 0;
    UINT m_AnimationSpeed = 30;
    UINT m_nAnimationAlpha = 0;
    BOOL m_bAnimationIsDone = FALSE;
    BOOL m_bIsAnimRight = FALSE;
    BOOL m_bIsAnimDown = FALSE;
    BOOL m_bFadeOutAnimation = FALSE;
    int m_iFadePercent = 0;
    int m_iFadeStep = 0;
    int m_nAnimStepX = 0;
    int m_nAnimStepY = 0;
    CSize m_AnimSize{};
    CSize m_FinalSize{};
    CBitmap m_bmpScreenSrc;
    CBitmap m_bmpScreenDst;
    CBitmap m_bmpScreenTmp;
    COLORREF* m_cFadeSrcBits = nullptr;
    COLORREF* m_cFadeDstBits = nullptr;
    COLORREF* m_cFadeTmpBits = nullptr;
};
static_assert(sizeof(CMFCDesktopAlertWnd) == 0x1810);
class CMFCStatusBar : public CPane {
    DECLARE_DYNAMIC(CMFCStatusBar)
public:
    CMFCStatusBar();
    ~CMFCStatusBar() override;
    void EnablePaneProgressBar(int nIndex, long nTotal, int nMax, unsigned long clrBar,
                               unsigned long clrProgressBarDest, unsigned long clrProgressText);
    long GetPaneProgress(int nIndex) const;
    void SetPaneProgress(int nIndex, long nProgress, int bRedraw);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL DoesAllowDynInsertBefore() const override { return FALSE; }
    virtual BOOL SetPaneText(int, LPCTSTR, BOOL = TRUE);
    virtual BOOL GetExtendedArea(CRect&) const;
    CSize CalcFixedLayout(BOOL, BOOL) override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    virtual void OnDrawPane(CDC*, CMFCStatusBarPaneInfo*);
    void RecalcLayout() override;
    void DoPaint(CDC*) override;
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override;
    INT_PTR OnToolHitTest(CPoint, TOOLINFOW*) const override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    BOOL HideInPrintPreviewMode() const override { return FALSE; }

    HFONT m_hFont;                 // 0x3F8
    int m_cxSizeBox;               // 0x400
    CRect m_rectSizeBox;           // 0x404
    BOOL m_bPaneDoubleClick;       // 0x414
    BOOL m_bDrawExtendedArea;      // 0x418
};
static_assert(sizeof(CMFCStatusBar) == 0x420, "status bar of the public header");
class CPaneDivider : public CBasePane {
    DECLARE_DYNCREATE(CPaneDivider)
public:
    CPaneDivider();
    CPaneDivider(BOOL defaultDivider, CWnd* parent);
    ~CPaneDivider() override;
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

public:
    // Virtual functions in the order of the public headers.
    virtual void Move(CPoint &, BOOL);
    virtual void AddPane(CDockablePane* pPane);
    virtual CDockablePane *AddRecentPane(CDockablePane *);
    virtual BOOL InsertPane(CDockablePane *, CDockablePane *, DWORD, LPCRECT);
    virtual BOOL ReplacePane(CDockablePane *, CDockablePane *);
    virtual void RemovePane(CDockablePane* pPane);
    virtual void RepositionPanes(CRect &, HDWP &);
    virtual BOOL AddPaneContainer(CPaneContainerManager &, BOOL);
    virtual BOOL AddPaneContainer(CDockablePane *, CPaneContainerManager &, DWORD);
    virtual BOOL CheckVisibility();
    virtual void OnShowPane(CDockablePane *, BOOL);
    virtual BOOL DoesContainFloatingPane();
    virtual void CalcExpectedDockedRect(CWnd *, CPoint, CRect &, BOOL &, CDockablePane **);
    virtual void NotifyAboutRelease();
    virtual BOOL Create(DWORD, const RECT &, CWnd *, UINT, CCreateContext *);
    virtual BOOL CreateEx(DWORD, DWORD, const RECT &, CWnd *, UINT, CCreateContext *);
    virtual void StopTracking(BOOL);
    void Serialize(CArchive&) override;
    BOOL IsHorizontal() const override;
    BOOL DoesAllowDynInsertBefore() const override;
    BOOL IsAutoHideMode() const override;
};

class CMFCRibbonButtonsGroup : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonButtonsGroup)
public:
    CMFCRibbonButtonsGroup();
    ~CMFCRibbonButtonsGroup() override;

    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arButtons;   // 0x180
    CMFCToolBarImages m_Images;
    CMFCToolBarImages m_HotImages;
    CMFCToolBarImages m_DisabledImages;

public:
    // Virtual functions in the order of the public headers.
    virtual void OnDrawImage(CDC *, CRect, CMFCRibbonBaseElement *, int);
    virtual BOOL IsQuickAccessToolBar() const { return FALSE; }
    CSize GetRegularSize(CDC *) override;
    void OnAfterChangeRect(CDC *) override;
    void OnShow(BOOL) override;
    CMFCRibbonBaseElement *HitTest(CPoint) override;
    void SetParentRibbonBar(CMFCRibbonBar*) override;
    void SetParentCategory(CMFCRibbonCategory*) override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void SetParentMenu(CMFCRibbonPanelMenuBar *) override;
    void SetOriginal(CMFCRibbonBaseElement*) override;
    int AddToListBox(CMFCRibbonCommandsListBox *, BOOL) override;
    void OnDraw(CDC *) override;
    void CleanUpSizes() override;
    BOOL CanBeStretched() override { return FALSE; }
    BOOL IsAlignByColumn() const override { return FALSE; }
    CMFCRibbonBaseElement *Find(const CMFCRibbonBaseElement *) override;
    CMFCRibbonBaseElement *FindByID(UINT) override;
    CMFCRibbonBaseElement *FindByData(DWORD_PTR) override;
    CMFCRibbonBaseElement *FindByOriginal(CMFCRibbonBaseElement *) override;
    CMFCRibbonBaseElement *GetPressed() override;
    CMFCRibbonBaseElement *GetDroppedDown() override;
    CMFCRibbonBaseElement *GetHighlighted() override;
    CMFCRibbonBaseElement *GetFocused() override;
    void AddToKeyList(CArray<CMFCRibbonKeyTip *, CMFCRibbonKeyTip *> &) override;
    void GetElementsByID(UINT, CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &) override;
    void GetVisibleElements(CArray<CMFCRibbonBaseElement *, CMFCRibbonBaseElement *> &) override;
    void OnRTLChanged(BOOL) override;
    CMFCRibbonBaseElement *GetFirstTabStop() override;
    CMFCRibbonBaseElement *GetLastTabStop() override;
    void OnUpdateCmdUI(CMFCRibbonCmdUI *, CFrameWnd *, BOOL) override;
    BOOL ReplaceByID(UINT, CMFCRibbonBaseElement *) override;
    void GetItemIDsList(CList<UINT, UINT> &) const override;
};
static_assert(sizeof(CMFCRibbonButtonsGroup) == 0x670);
class CMFCRibbonCaptionButton : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonCaptionButton)
public:
    CMFCRibbonCaptionButton();
    ~CMFCRibbonCaptionButton() override;

    HWND target = nullptr;                          // 0x270 m_hwndMDIChild

public:
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    int AddToListBox(CMFCRibbonCommandsListBox *, BOOL) override { return -1; }
    void OnDraw(CDC *) override;
    BOOL IsShowTooltipOnBottom() const override { return FALSE; }
    void OnLButtonUp(CPoint) override;
    BOOL IsCaptionButton() const override { return TRUE; }
};
class CMFCRibbonCategoryScroll : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonCategoryScroll)
public:
    CMFCRibbonCategoryScroll();
    ~CMFCRibbonCategoryScroll() override;
    void SetParentCategory(CMFCRibbonCategory* category) override;
    void SetBounds(RECT bounds);
    void SetHot(BOOL hot);
    BOOL IsAutoRepeatMode(int& delay) const override;
    BOOL OnAutoRepeat() override;
    void CopyFrom(const CMFCRibbonBaseElement& source) override;
    void OnDraw(CDC* dc) override;
    void OnMouseMove(CPoint point) override;
    void OnClick(CPoint point) override;

    BOOL left = FALSE;
};
class CMFCRibbonTab : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonTab)
public:
    CMFCRibbonTab();
    ~CMFCRibbonTab() override;

    int m_Color = 0;                                // 0x180
    BOOL m_bIsTruncated = FALSE;
    int m_nFullWidth = 0;

public:
    HRESULT get_accParent(IDispatch **) override;
    HRESULT get_accDefaultAction(VARIANT, BSTR *) override;
    HRESULT accLocation(long *, long *, long *, long *, VARIANT) override;
    HRESULT accNavigate(long, VARIANT, VARIANT *) override;
    HRESULT accHitTest(long, long, VARIANT *) override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CString GetToolTipText() const override;
    CSize GetRegularSize(CDC *) override;
    void OnAccDefaultAction() override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDraw(CDC *) override;
    void Redraw() override;
    CRect GetKeyTipRect(CDC *, BOOL) override;
    BOOL OnKey(BOOL) override;
    BOOL IsShowTooltipOnBottom() const override { return FALSE; }
    void OnLButtonDown(CPoint) override;
    void OnLButtonDblClk(CPoint) override;
};
static_assert(sizeof(CMFCRibbonTab) == 0x190);
class CMFCRibbonContextCaption : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonContextCaption)
public:
    CMFCRibbonContextCaption();
    ~CMFCRibbonContextCaption() override;

    int color = 0;                                  // 0x270 m_Color
    UINT id = 0;                                    // m_uiID
    int rightEdge = -1;                             // m_nRightTabX

public:
    HRESULT get_accParent(IDispatch **) override;
    HRESULT get_accChildCount(long *) override;
    HRESULT accNavigate(long, VARIANT, VARIANT *) override;
    HRESULT accDoDefaultAction(VARIANT) override;
    BOOL OnSetAccData(long) override;
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    void OnDraw(CDC *) override;
    void OnLButtonUp(CPoint) override;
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

public:
    CSize StretchPane(int, BOOL) override;
    CSize CalcFixedLayout(BOOL, BOOL) override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    BOOL Create(LPCTSTR, DWORD, const RECT &, CWnd *, UINT, DWORD, CCreateContext *) override;
    BOOL OnShowControlBarMenu(CPoint) override { return FALSE; }
};
class CMFCRibbonCheckBox : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonCheckBox)
public:
    CMFCRibbonCheckBox();
    CMFCRibbonCheckBox(UINT id, const wchar_t* text) : CMFCRibbonButton(id, text) {}
    ~CMFCRibbonCheckBox() override;

public:
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    CSize GetIntermediateSize(CDC *) override;
    BOOL OnDrawMenuImage(CDC *, CRect) override { return FALSE; }
    void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL) override;
    void OnDraw(CDC *) override;
    BOOL IsDrawTooltipImage() const override { return FALSE; }
};
class CMFCRibbonEdit : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonEdit)
public:
    CMFCRibbonEdit();
    CMFCRibbonEdit(UINT id, int width, const wchar_t* text, int image);
    ~CMFCRibbonEdit() override;

    int m_editWidth = 0;                            // 0x270 m_nWidth
    int m_nWidthFloaty = 0;
    int m_nMin = INT_MAX;
    int m_nMax = INT_MAX;
    int m_nAlign = 0;
    int m_nLabelImageWidth = 0;
    BOOL m_bHasDropDownList = FALSE;
    BOOL m_bHasSpinButtons = FALSE;
    BOOL m_bIsEditFocused = FALSE;
    BOOL m_bNotifyCommand = TRUE;
    CString m_editText;                             // 0x298 m_strEdit
    CWnd* m_editWindow = nullptr;                   // m_pWndEdit
    CWnd* m_spinWindow = nullptr;                   // m_pWndSpin

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL PreLMouseDown(CPoint);
    virtual BOOL HasSpinButtons() const;
    virtual int GetRangeMin() const;
    virtual int GetRangeMax() const;
    virtual void OnDrawLabelAndImage(CDC *);
    virtual CMFCRibbonRichEditCtrl *CreateEdit(CWnd *, DWORD);
    virtual void DropDownList() { }
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    BOOL IsHighlighted() const override;
    CSize GetCompactSize(CDC *) override;
    CSize GetIntermediateSize(CDC *) override;
    BOOL HasLargeMode() const override { return FALSE; }
    BOOL HasCompactMode() const override { return TRUE; }
    void OnAfterChangeRect(CDC *) override;
    void OnShow(BOOL) override;
    BOOL HasFocus() const override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL) override;
    void OnDraw(CDC *) override;
    BOOL CanBeStretched() override { return FALSE; }
    void Redraw() override;
    void DestroyCtrl() override;
    BOOL OnKey(BOOL) override;
    void OnRTLChanged(BOOL) override;
    void OnLButtonDown(CPoint) override;
    void OnLButtonUp(CPoint) override;
    void OnHighlight(BOOL) override;
    void OnSetFocus(BOOL) override;
    void OnEnable(BOOL) override;
};
class CMFCRibbonComboBox : public CMFCRibbonEdit {
public:
    CMFCRibbonComboBox(UINT id = 0, BOOL hasEditBox = TRUE, int width = -1,
                       const wchar_t* label = nullptr, int image = -1);
    ~CMFCRibbonComboBox() override;
    static CRuntimeClass* PASCAL GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;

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
    void SetID(UINT id) override;
    void SetDropDownHeight(int height) { m_dropDownHeight = height; }

    void SetRect(CRect rect);
    CRect GetRect() const { return rect; }
    CSize GetIntermediateSize(CDC* dc) override;
    void OnDraw(CDC* dc) override;
    void OnLButtonDown(CPoint point) override;
    virtual void DropDownList();
    void CloseDropDown();
    void OnListClosed(const CMFCPopupMenu* popup);
    void OnListHighlight(int index);
    void CopyFrom(const CMFCRibbonBaseElement& source) override;

    CStringList m_itemStrings;
    alignas(8) unsigned char m_itemData[0x38]{};
    int m_selectedIndex = -1;
    int m_dropDownHeight = 150;
    BOOL m_hasEditBox = TRUE;
    BOOL m_resizeDropDownList = TRUE;

protected:
    // CMFCRibbonFontComboBox owns the font descriptions that its items refer to.
    void ReleaseItemValue(DWORD_PTR value);
    DWORD_PTR CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const;
    void ClearItemValues();

private:
    BOOL ApplySelection(int index);
    void UpdateEditWindow();
    void DestroyEditWindow();
    HWND CommandWindow() const;

public:
    // Virtual functions in the order of the public headers.
    virtual INT_PTR AddItem(const wchar_t* text, DWORD_PTR data = 0);
    virtual void OnSelectItem(int index);
    virtual void ClearData();
    virtual BOOL OnDrawDropListItem(CDC* dc, int index, CMFCToolBarMenuButton* item, BOOL hot);
    virtual CSize OnGetDropListItemSize(CDC* dc, int index, CMFCToolBarMenuButton* item, CSize sizeDefault);
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    void OnAfterChangeRect(CDC *) override;
    BOOL HasMenu() const override { return TRUE; }
    BOOL CanBeStretched() override { return FALSE; }
    void OnLButtonUp(CPoint) override;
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
    void CopyFrom(const CMFCRibbonBaseElement& source) override;
    void DropDownList() override;
    BOOL OnDrawDropListItem(CDC* dc, int index, CMFCToolBarMenuButton* item, BOOL hot) override;
    CSize OnGetDropListItemSize(CDC* dc, int index, CMFCToolBarMenuButton* item, CSize sizeDefault) override;

    static BOOL& m_bDrawUsingFont;
    int m_fontTypes = DEVICE_FONTTYPE | RASTER_FONTTYPE | TRUETYPE_FONTTYPE;
    BYTE m_charSet = DEFAULT_CHARSET;
    BYTE m_pitchAndFamily = DEFAULT_PITCH;
    CImageList m_fontImages;

protected:
    friend class CMFCRibbonComboBox;
    void ReleaseItemValue(DWORD_PTR value);
    DWORD_PTR CopyItemValue(const CMFCRibbonComboBox& source, DWORD_PTR value) const;

public:
    void ClearData() override;
};

class CMFCRibbonGallery : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonGallery)
public:
    CMFCRibbonGallery();
    CMFCRibbonGallery(UINT id, const wchar_t* text, int smallIndex, int largeIndex, UINT palette, int width);
    ~CMFCRibbonGallery() override;

    // MSVC x64 layout. SDK inline accessors address the gallery directly,
    // including the palette ID, selected item and number of columns.
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> entries;
    CArray<CString> groupNames;
    CArray<int, int> groupStarts;
    CMFCToolBarImages paletteImages;
    CArray<CString> tooltips;
    UINT paletteID = 0;
    int imagesInRow = 0;
    int panelColumns = 6;
    int imagesInColumn = 0;
    int scrollOffset = 0;
    int scrollTotal = 0;
    int selected = 0;
    int iconsPerRow = -1;
    int icons = 0;
    BOOL buttonMode = FALSE;
    BOOL notifyPaletteID = FALSE;
    BOOL smallIcons = FALSE;
    BOOL enableMenuResize = FALSE;
    BOOL menuResizeVertical = FALSE;
    BOOL ownerDraw = FALSE;
    BOOL defaultButtonStyle = TRUE;
    BOOL menuSideBar = FALSE;
    BOOL collapsed = FALSE;
    BOOL resetColumns = FALSE;

    void RemoveIcons();
    void BuildIcons();
    void PositionIcons(CDC* dc);
    void Select(int index);
    void CopyGallery(const CMFCRibbonGallery& source);
    void ShowPalette();
    void DrawPalette(CDC* dc);
    bool IsButtonLook() const;
    CSize IconSize() const;
    CSize Measure(CDC* dc, bool compact) const;

public:
    // Virtual functions in the order of the public headers.
    virtual void Clear();
    virtual BOOL PreClickPaletteIcon(CMFCRibbonGalleryIcon *, const CPoint &) { return TRUE; }
    virtual void OnClickPaletteIcon(CMFCRibbonGalleryIcon *);
    virtual CSize GetIconSize() const;
    virtual CString GetIconToolTip(const CMFCRibbonGalleryIcon *) const;
    virtual CString GetIconDescription(const CMFCRibbonGalleryIcon *) const;
    virtual BOOL OnClickPaletteSubItem(CMFCRibbonButton *, CMFCRibbonPanelMenuBar *) { return FALSE; }
    virtual BOOL IsItemMenuLook() const { return FALSE; }
    virtual int GetGroupOffset() const { return 0; }
    virtual void OnDrawPaletteIcon(CDC *, CRect, int, CMFCRibbonGalleryIcon *, COLORREF);
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    BOOL HasLargeMode() const override;
    void SetInitialMode(BOOL) override;
    void OnAfterChangeRect(CDC *) override;
    CMFCRibbonBaseElement *HitTest(CPoint) override;
    BOOL HasMenu() const override;
    void OnShowPopupMenu() override;
    UINT GetNotifyID() override;
    void SetParentCategory(CMFCRibbonCategory*) override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDraw(CDC *) override;
    BOOL CanBeStretchedHorizontally() override;
    void StretchHorizontally() override;
    CMFCRibbonBaseElement *GetPressed() override;
    CMFCRibbonBaseElement *GetDroppedDown() override;
    CMFCRibbonBaseElement *GetHighlighted() override;
    CRect GetKeyTipRect(CDC *, BOOL) override;
    BOOL OnKey(BOOL) override;
    void OnRTLChanged(BOOL) override;
    void OnSetFocus(BOOL) override;
    void OnEnable(BOOL) override;
};
static_assert(sizeof(CMFCRibbonGallery) == 0x4f8);
static_assert(offsetof(CMFCRibbonGallery, paletteImages) == 0x2e8);
static_assert(offsetof(CMFCRibbonGallery, tooltips) == 0x480);
static_assert(offsetof(CMFCRibbonGallery, selected) == 0x4c0);
static_assert(offsetof(CMFCRibbonGallery, ownerDraw) == 0x4e0);
class CMFCRibbonLabel : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonLabel)
public:
    CMFCRibbonLabel();
    CMFCRibbonLabel(const wchar_t* text, BOOL multiline);
    ~CMFCRibbonLabel() override;

public:
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CSize GetRegularSize(CDC *) override;
    CSize GetCompactSize(CDC *) override;
    CSize GetIntermediateSize(CDC *) override;
    BOOL IsTabStop() const override { return FALSE; }
    void OnAfterChangeRect(CDC *) override;
    BOOL CanBeAddedToQuickAccessToolBar() const override { return FALSE; }
    int AddToListBox(CMFCRibbonCommandsListBox *, BOOL) override { return -1; }
    void OnDraw(CDC *) override;
    void OnCalcTextSize(CDC *) override;
    void OnLButtonUp(CPoint) override { }
};
class CMFCRibbonMainPanel : public CMFCRibbonPanel {
    DECLARE_DYNAMIC(CMFCRibbonMainPanel)
public:
    CMFCRibbonMainPanel();
    ~CMFCRibbonMainPanel() override;

    int bottomCount = 0;                            // 0x6f8 m_nBottomElementsNum
    int topMargin = 0;
    int rightWidth = 0;
    CRect commands{0, 0, 0, 0};
    CMFCRibbonButton* application = nullptr;        // 0x718 m_pMainButton
    CMFCRibbonBaseElement* right = nullptr;         // m_pElemOnRight

public:
    void CopyFrom(CMFCRibbonPanel &) override;
    BOOL IsMainPanel() const override { return TRUE; }
    BOOL GetPreferedMenuLocation(CRect &) override;
    void RecalcWidths(CDC *, int) override;
    void Add(CMFCRibbonBaseElement*) override;
    BOOL IsFixedSize() const override { return TRUE; }
    void DoPaint(CDC *) override;
    void Reposition(CDC *, const CRect &) override;
    void OnDrawMenuBorder(CDC *, CMFCRibbonPanelMenuBar *) override;
    CMFCRibbonBaseElement *MouseButtonDown(CPoint) override;
};
class CMFCRibbonProgressBar : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonProgressBar)
public:
    CMFCRibbonProgressBar();
    CMFCRibbonProgressBar(UINT id, int width, int height);
    ~CMFCRibbonProgressBar() override;
    void SetRange(int nMin, int nMax);
    void SetPos(int nPos, int bRedraw);
    void SetInfiniteMode(int bSet);
    void OnDraw(CDC* pDC) override;
    CSize GetRegularSize(CDC* pDC) override;
    void CopyFrom(const CMFCRibbonBaseElement& src) override;
    void OnDrawOnList(CDC* pDC, CString strText, int nTextOffset, CRect rect,
                      BOOL bIsHighlighted, BOOL bIsDisabled) override;
    BOOL SetACCData(CWnd* pParentWnd, CAccessibilityData& data) override;
    void CommonInit();

    int m_nMin = 0;
    int m_nMax = 100;
    int m_nPos = 0;
    int m_nWidth = 100;
    int m_nHeight = 22;
    BOOL m_bInfiniteMode = FALSE;

public:
    BOOL CanBeStretched() override { return FALSE; }
};
static_assert(sizeof(CMFCRibbonProgressBar) == 0x198);
class CMFCRibbonSeparator : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonSeparator)
public:
    explicit CMFCRibbonSeparator(BOOL horizontal = FALSE);
    ~CMFCRibbonSeparator() override;
    BOOL m_bIsHoriz;

public:
    CSize GetRegularSize(CDC *) override;
    BOOL IsSeparator() const override { return TRUE; }
    BOOL IsTabStop() const override { return FALSE; }
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    int AddToListBox(CMFCRibbonCommandsListBox *, BOOL) override;
    void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL) override;
    void OnDraw(CDC *) override;
};
static_assert(sizeof(CMFCRibbonSeparator) == 0x188);
class CMFCRibbonSlider : public CMFCRibbonBaseElement {
    DECLARE_DYNAMIC(CMFCRibbonSlider)
public:
    CMFCRibbonSlider();
    CMFCRibbonSlider(UINT id, int width);
    ~CMFCRibbonSlider() override;

    struct Members {
        int m_nMin = 0;
        int m_nMax = 100;
        int m_nPos = 0;
        int m_nZoomIncrement = 10;
        int m_nWidth = 100;
        int m_nHighlighted = -1;
        int m_nPressed = -1;
        BOOL m_bZoomButtons = FALSE;
        RECT m_rectZoomOut{};
        RECT m_rectZoomIn{};
        RECT m_rectSlider{};
        RECT m_rectThumb{};
    } slider;

public:
    BOOL SetACCData(CWnd *, CAccessibilityData &) override;
    CSize GetRegularSize(CDC *) override;
    void OnAfterChangeRect(CDC *) override;
    BOOL IsAutoRepeatMode(int &) const override;
    BOOL OnAutoRepeat() override;
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDrawOnList(CDC *, CString, int, CRect, BOOL, BOOL) override;
    void OnDraw(CDC *) override;
    void OnLButtonDown(CPoint) override;
    void OnLButtonUp(CPoint) override;
    void OnMouseMove(CPoint) override;
};
static_assert(sizeof(CMFCRibbonSlider) == 0x1e0);
class CMFCRibbonStatusBar : public CMFCRibbonBar {
    DECLARE_DYNAMIC(CMFCRibbonStatusBar)
public:
    CMFCRibbonStatusBar();
    ~CMFCRibbonStatusBar() override;

    int m_cxSizeBox = 0;
    int m_cxFree = -1;
    RECT m_rectSizeBox{};
    RECT m_rectResizeBottom{};
    RECT m_rectInfo{};
    BOOL m_bBottomFrame = FALSE;
    CString m_strInfo;
    CArray<CString, const CString&> m_arElementLabels;
    CArray<CString, const CString&> m_arExElementLabels;
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arElements;
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arExElements;
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_arCustomizeItems;
    CList<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> m_lstDynElements;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL GetExtendedArea(CRect &) const;
    virtual void OnDrawInformation(CDC *, CString &, CRect);
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
    HRESULT get_accChildCount(LONG*) override;
    void RecalcLayout() override;
    BOOL LoadState(LPCTSTR, int, UINT) override;
    BOOL SaveState(LPCTSTR, int, UINT) override;
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    void OnPaneContextMenu(CWnd *, CPoint) override;
    CSize CalcFixedLayout(BOOL, BOOL) override;
    void OnRTLChanged(BOOL) override;
    CMFCRibbonBaseElement *HitTest(CPoint, BOOL, BOOL) override;
    CMFCRibbonBaseElement *GetDroppedDown() override;
    BOOL IsMainRibbonBar() const override { return FALSE; }
    BOOL IsShowGroupBorder(CMFCRibbonButtonsGroup *) const override { return TRUE; }
};

class CMFCRibbonStatusBarPane : public CMFCRibbonButton {
    DECLARE_DYNAMIC(CMFCRibbonStatusBarPane)
public:
    CMFCRibbonStatusBarPane();
    ~CMFCRibbonStatusBarPane() override;
    void SetParentRibbonBar(CMFCRibbonBar* bar) override;
    BOOL IsDrawTooltipImage() const override { return m_AnimImages.GetCount() <= 0; }

    BOOL m_bIsStatic = TRUE;
    BOOL m_bIsExtended = FALSE;
    BOOL m_bIsTextTruncated = FALSE;
    int m_nTextAlign = TA_LEFT;
    int m_nAnimationIndex = -1;
    UINT m_nAnimTimerID = 0;
    UINT m_nAnimationDuration = 0;
    DWORD m_dwAnimationStartTime = 0;
    CString m_strAlmostLargeText;
    CMFCToolBarImages m_AnimImages;

public:
    // Virtual functions in the order of the public headers.
    virtual void OnFinishAnimation() { }
    CString GetToolTipText() const override;
    CSize GetIntermediateSize(CDC *) override;
    BOOL HasLargeMode() const override { return FALSE; }
    BOOL HasIntermediateMode() const override { return TRUE; }
    BOOL HasCompactMode() const override { return FALSE; }
    void CopyFrom(const CMFCRibbonBaseElement &) override;
    void OnDraw(CDC *) override;
    void OnCalcTextSize(CDC *) override;
    BOOL CanBeStretched() override { return TRUE; }
    void OnRTLChanged(BOOL) override;
    int DrawRibbonText(CDC *, const CString &, CRect, UINT, COLORREF) override;
    COLORREF OnFillBackground(CDC *) override;
    void OnDrawBorder(CDC *) override { }
    int GetTextOffset() const override;
    void SetMargin(const CSize &) override;
};
class CMFCTasksPaneTaskGroup : public CObject { DECLARE_DYNAMIC(CMFCTasksPaneTaskGroup) public: CMFCTasksPaneTaskGroup(); virtual ~CMFCTasksPaneTaskGroup(); char _pad[32];

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL SetACCData(CWnd *, CAccessibilityData &);
};

//=============================================================================
// Visual Studio list box wrappers
//=============================================================================
class CVSListBoxBase : public CStatic {
    DECLARE_DYNAMIC(CVSListBoxBase)
public:
    CVSListBoxBase() = default;
    ~CVSListBoxBase() override;

    // CStatic's two SDK virtuals precede CVSListBoxBase::AddItem at slot 93.
    virtual BOOL Create(const wchar_t* text, DWORD style, const RECT& rect, CWnd* parent, UINT id = 0xffff);
    virtual void DrawItem(DRAWITEMSTRUCT* item);

    // In the SDK the data accessors are pure virtual in CVSListBoxBase. The
    // implementation here shares the control messages through GetListHwnd().
    virtual int AddItem(const CString& text, DWORD_PTR data = 0, int index = -1);
    virtual BOOL RemoveItem(int index);
    virtual int GetCount() const;
    virtual int GetSelItem() const;
    virtual BOOL SelectItem(int index);
    virtual CString GetItemText(int index) const;
    virtual void SetItemText(int index, const CString& text);
    virtual DWORD_PTR GetItemData(int index) const;
    virtual void SetItemData(int index, DWORD_PTR data);
    virtual BOOL EditItem(int index);
    virtual void OnClickButton(int index);
    virtual void OnKey(WORD key, BYTE flags);
    virtual void OnEndEditLabel(const wchar_t* label);
    // SDK extension hooks, invoked for the corresponding list notifications.
    virtual int OnGetImage(LVITEMW*) { return -1; }
    virtual void OnSelectionChanged() {}
    virtual BOOL OnBeforeRemoveItem(int) { return TRUE; }
    virtual void OnAfterAddItem(int) {}
    virtual void OnAfterRenameItem(int) {}
    virtual void OnAfterMoveItemUp(int) {}
    virtual void OnAfterMoveItemDown(int) {}
    virtual void OnBrowse() {}
    virtual void CreateNewItem();
    virtual HWND GetListHwnd() const;
    virtual CWnd* OnCreateList();
    virtual void OnSizeList();
    void PreSubclassWindow() override;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL AddButton(UINT image, const wchar_t* tip, WORD key, BYTE flags, UINT id);
    BOOL EnableButton(int index, BOOL enable);
    UINT GetButtonID(int index) const;
    int GetButtonNum(UINT id) const;
    int GetStdButtonNum(UINT flag) const;
    BOOL SetStandardButtons(UINT mask);
    void EnableBrowseButton(BOOL enable) { m_bBrowseButton = enable; }
    BOOL IsBrowseButton() const { return m_bBrowseButton; }
    BOOL IsCreatingNewItem() const { return m_bNewItem; }
    void SetGrayDisabledButtons(BOOL enable);
    void Init();
    void AdjustLayout();
    int OnCreate(CREATESTRUCTW* cs);
    void OnPaint();
    void OnSize(UINT type, int cx, int cy);
    BOOL OnEraseBkgnd(CDC* dc);
    void OnSetFocus(CWnd* old);
    void OnEnable(BOOL enable);
    UINT OnGetDlgCode();
    LRESULT SetCaption(WPARAM wp, LPARAM lp);
    LRESULT SetFontMessage(WPARAM wp, LPARAM lp);
    LRESULT GetFontMessage(WPARAM wp, LPARAM lp);
    void OnSetFont(HFONT font, BOOL redraw);
    HFONT OnGetFont() const { return static_cast<HFONT>(m_font.GetSafeHandle()); }

protected:
    CList<CMFCButton*, CMFCButton*> m_lstButtons;
    CList<DWORD, DWORD> m_lstKeyAccell;
    openmfc::detail::ButtonIndexMap m_mapButtonIDs;
    UINT m_uiStandardBtns = 0;
    BOOL m_bNewItem = FALSE;
    BOOL m_bIsActualDelete = TRUE;
    BOOL m_bBrowseButton = FALSE;
    BOOL m_bGrayDisabledButtons = FALSE;
    BOOL m_bDefaultCaption = TRUE;
    CSize m_sizeButton{};
    CRect m_rectCaption{};
    CGdiObject m_font;
    CString m_strCaption;
};

class CVSListBoxEditCtrl : public CEdit {
    DECLARE_DYNAMIC(CVSListBoxEditCtrl)
public:
    CVSListBoxEditCtrl() = default;
    ~CVSListBoxEditCtrl() override = default;
    void LockSize(CVSListBoxBase* parent, BOOL lock);
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;
    void OnKeyDown(UINT key, UINT repeat, UINT flags);
    void OnNcCalcSize(BOOL valid, NCCALCSIZE_PARAMS* params);
    void OnWindowPosChanging(WINDOWPOS* pos);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

private:
    int m_nBrowseButtonWidth = 20;
    BOOL m_bIsButtonPressed = FALSE, m_bIsButtonHighlighted = FALSE, m_bIsButtonCaptured = FALSE;
    BOOL m_bDefaultImage = TRUE;
    CRect m_rectBtn{};
    CSize m_sizeImage{};
    CString m_strDefFileExt, m_strFileFilter;
    DWORD m_dwFileDialogFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
    CString m_strBrowseFolderTitle;
    UINT m_ulBrowseFolderFlags = 0;
    int m_mode = 0;
    CImageList m_imageBrowse;
    BOOL m_bLocked = FALSE;
    CVSListBoxBase* m_pParentList = nullptr;
};

class CVSListBox : public CVSListBoxBase {
    DECLARE_DYNAMIC(CVSListBox)
public:
    CVSListBox() = default;
    ~CVSListBox() override;
    HWND GetListHwnd() const override { return m_pWndList ? m_pWndList->GetSafeHwnd() : nullptr; }
    CWnd* OnCreateList() override;
    BOOL EditItem(int index) override;
    BOOL PreTranslateMessage(MSG* message) override;
    void OnKeyDown(NMHDR* header, LRESULT* result);
    void OnDblclkList(NMHDR* header, LRESULT* result);
    void OnEndLabelEdit(NMHDR* header, LRESULT* result);
    void OnGetdispinfo(NMHDR* header, LRESULT* result);
    void OnItemChanged(NMHDR* header, LRESULT* result);
    LRESULT OnInitControl(WPARAM size, LPARAM data);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    CListCtrl* m_pWndList = nullptr;
protected:
    CPoint m_ptClick{-1, -1};
    CVSListBoxEditCtrl m_wndEdit;

public:
    int AddItem(const CString& text, DWORD_PTR data = 0, int index = -1) override;
    BOOL RemoveItem(int) override;
    int GetCount() const override;
    int GetSelItem() const override;
    BOOL SelectItem(int) override;
    CString GetItemText(int) const override;
    void SetItemText(int, const CString&) override;
    DWORD_PTR GetItemData(int) const override;
    void SetItemData(int, DWORD_PTR) override;
    void OnSizeList() override;
};

static_assert(sizeof(CVSListBoxBase) == 0x1d8);
static_assert(sizeof(CVSListBoxEditCtrl) == 0x160);
static_assert(sizeof(CVSListBox) == 0x348);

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

class CAnimationBaseObject;
class CAnimationController;
class CBaseTransition;
struct IUIAnimationManager;
struct IUIAnimationStoryboard;
struct IUIAnimationTransitionLibrary;
struct IUIAnimationTransitionFactory;
struct IUIAnimationVariable;

class CAnimationVariable {
    friend class CAnimationBaseObject;
public:
    explicit CAnimationVariable(double value = 0);
    virtual ~CAnimationVariable();
    CAnimationVariable(const CAnimationVariable&) = delete;
    CAnimationVariable& operator=(const CAnimationVariable&) = delete;

    virtual BOOL Create(IUIAnimationManager* manager);
    BOOL CreateTransitions(IUIAnimationTransitionLibrary* library, IUIAnimationTransitionFactory* factory);
    void AddTransition(CBaseTransition* transition);
    void ClearTransitions(BOOL destroy = TRUE);
    void ApplyTransitions(CAnimationController* controller, IUIAnimationStoryboard* storyboard, BOOL keyed);
    void EnableValueChangedEvent(CAnimationController* controller, BOOL enable);
    void EnableIntegerValueChangedEvent(CAnimationController* controller, BOOL enable);
    void SetDefaultValue(double value);
    HRESULT GetValue(double& value);
    HRESULT GetValue(int& value);
    double GetDefaultValue() const { return m_dblDefaultValue; }
    IUIAnimationVariable* GetVariable() const { return m_variable; }
    CAnimationBaseObject* GetParentAnimationObject() const { return m_pParentObject; }

protected:
    IUIAnimationVariable* m_variable = nullptr;
    double m_dblDefaultValue;
    CObList m_lstTransitions;
    CAnimationBaseObject* m_pParentObject = nullptr;
public:
    BOOL m_bAutodestroyTransitions = FALSE;
};
static_assert(sizeof(CAnimationVariable) == 96);
