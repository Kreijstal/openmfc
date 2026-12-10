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
class CMFCBaseToolBar;
class CMFCEditBrowseCtrl;
class CMFCToolTipCtrl;
class CMFCBaseVisualManager;
class CMFCPropertySheet;
class CMFCRibbonColorButton;
class CMFCRibbonGalleryIcon;
class CMFCRibbonLaunchButton;
class CMFCRibbonLinkCtrl;
class CMFCRibbonPanelMenu;
class CMFCRibbonPanelMenuBar;
class CMFCRibbonRichEditCtrl;
class CMFCStatusBarPaneInfo;
class CRibbonCategoryScroll;
class CSplitterWndEx;
enum AFX_SMARTDOCK_THEME : int;
enum AFX_RibbonCategoryColor : int;
class CMFCMenuBar;
class CMFCRibbonBar;
class CMFCRibbonPanel;
class CMFCRibbonCategory;
class CMFCRibbonBaseElement;
class CMFCRibbonButton;
class CMFCBaseTabCtrl;
class CMFCTabCtrl;
class CMFCDesktopAlertDialog;
class CMFCTasksPanePropertyPage;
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

    // Complete retail primary interface, including CMFCBaseVisualManager slots 5..12.
    enum WinXpTheme { WinXpTheme_None = -1 };
    virtual BOOL DrawPushButton(CDC * p0, CRect p1, CMFCButton * p2, UINT p3); // retail slot 5
    virtual BOOL DrawStatusBarProgress(CDC * p0, CMFCStatusBar * p1, CRect p2, int p3, int p4, COLORREF p5, COLORREF p6, COLORREF p7, BOOL p8); // retail slot 6
    virtual BOOL DrawComboDropButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 7
    virtual BOOL DrawComboBorder(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 8
    virtual void FillReBarPane(CDC * p0, CBasePane * p1, CRect p2); // retail slot 9
    virtual BOOL DrawCheckBox(CDC * p0, CRect p1, BOOL p2, int p3, BOOL p4, BOOL p5); // retail slot 10
    virtual BOOL DrawRadioButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 11
    virtual WinXpTheme GetStandardWindowsTheme(); // retail slot 12
    virtual BOOL IsWindowsThemingSupported() const; // retail slot 13
    virtual void OnUpdateSystemColors(); // retail slot 14
    virtual void OnFillBarBackground(CDC * p0, CBasePane * p1, CRect p2, CRect p3, BOOL p4 = FALSE); // retail slot 15
    virtual void OnDrawPaneBorder(CDC * p0, CBasePane * p1, CRect & p2); // retail slot 16
    virtual void OnDrawMenuBorder(CDC * p0, CMFCPopupMenu * p1, CRect p2); // retail slot 17
    virtual void OnDrawMenuShadow(CDC * p0, const CRect & p1, const CRect & p2, int p3, int p4, int p5, CBitmap * p6, CBitmap * p7, BOOL p8); // retail slot 18
    virtual void OnDrawBarGripper(CDC * p0, CRect p1, BOOL p2, CBasePane * p3); // retail slot 19
    virtual void OnDrawSeparator(CDC * p0, CBasePane * p1, CRect p2, BOOL p3); // retail slot 20
    virtual COLORREF OnDrawMenuLabel(CDC * p0, CRect p1); // retail slot 21
    virtual COLORREF OnDrawPaneCaption(CDC * p0, CDockablePane * p1, BOOL p2, CRect p3, CRect p4); // retail slot 22
    virtual void OnDrawCaptionButton(CDC * p0, CMFCCaptionButton * p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5 = FALSE, int p6 = -1); // retail slot 23
    virtual void OnDrawMenuSystemButton(CDC * p0, CRect p1, UINT p2, UINT p3, BOOL p4); // retail slot 24
    virtual void OnDrawStatusBarPaneBorder(CDC * p0, CMFCStatusBar * p1, CRect p2, UINT p3, UINT p4); // retail slot 25
    virtual COLORREF GetStatusBarPaneTextColor(CMFCStatusBar * p0, CMFCStatusBarPaneInfo * p1); // retail slot 26
    virtual void OnDrawStatusBarProgress(CDC * p0, CMFCStatusBar * p1, CRect p2, int p3, int p4, COLORREF p5, COLORREF p6, COLORREF p7, BOOL p8); // retail slot 27
    virtual void OnDrawStatusBarSizeBox(CDC * p0, CMFCStatusBar * p1, CRect p2); // retail slot 28
    virtual void OnDrawComboDropButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, CMFCToolBarComboBoxButton * p5); // retail slot 29
    virtual void OnDrawComboBorder(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, CMFCToolBarComboBoxButton * p5); // retail slot 30
    virtual void OnDrawEditBorder(CDC * p0, CRect p1, BOOL p2, BOOL p3, CMFCToolBarEditBoxButton * p4); // retail slot 31
    virtual void OnDrawTearOffCaption(CDC * p0, CRect p1, BOOL p2); // retail slot 32
    virtual void OnDrawMenuResizeBar(CDC * p0, CRect p1, int p2); // retail slot 33
    virtual void OnDrawMenuScrollButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 34
    virtual void OnFillButtonInterior(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3); // retail slot 35
    virtual void OnDrawButtonBorder(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3); // retail slot 36
    virtual void OnDrawButtonSeparator(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4); // retail slot 37
    virtual void OnHighlightMenuItem(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2, COLORREF & p3); // retail slot 38
    virtual COLORREF GetHighlightedMenuItemTextColor(CMFCToolBarMenuButton * p0); // retail slot 39
    virtual BOOL IsHighlightWholeMenuItem(); // retail slot 40
    virtual COLORREF GetMenuItemTextColor(CMFCToolBarMenuButton * p0, BOOL p1, BOOL p2); // retail slot 41
    virtual void OnHighlightRarelyUsedMenuItems(CDC * p0, CRect p1); // retail slot 42
    virtual void OnDrawMenuCheck(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2, BOOL p3, BOOL p4); // retail slot 43
    virtual void OnDrawMenuItemButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2, BOOL p3, BOOL p4); // retail slot 44
    virtual void OnFillMenuImageRect(CDC * p0, CMFCToolBarButton * p1, CRect p2, CMFCVisualManager::AFX_BUTTON_STATE p3); // retail slot 45
    virtual BOOL IsOwnerDrawMenuCheck(); // retail slot 46
    virtual COLORREF GetToolbarButtonTextColor(CMFCToolBarButton * p0, CMFCVisualManager::AFX_BUTTON_STATE p1); // retail slot 47
    virtual COLORREF GetToolbarDisabledColor() const; // retail slot 48
    virtual BOOL IsToolbarRoundShape(CMFCToolBar * p0); // retail slot 49
    virtual COLORREF GetToolbarHighlightColor(); // retail slot 50
    virtual COLORREF GetToolbarDisabledTextColor(); // retail slot 51
    virtual int GetDockingPaneCaptionExtraHeight() const; // retail slot 52
    virtual COLORREF GetCaptionBarTextColor(CMFCCaptionBar * p0); // retail slot 53
    virtual void OnDrawCaptionBarInfoArea(CDC * p0, CMFCCaptionBar * p1, CRect p2); // retail slot 54
    virtual void OnDrawCaptionBarBorder(CDC * p0, CMFCCaptionBar * p1, CRect p2, COLORREF p3, BOOL p4); // retail slot 55
    virtual COLORREF OnFillCaptionBarButton(CDC * p0, CMFCCaptionBar * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, BOOL p7); // retail slot 56
    virtual void OnDrawCaptionBarButtonBorder(CDC * p0, CMFCCaptionBar * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, BOOL p7); // retail slot 57
    virtual void OnFillOutlookPageButton(CDC * p0, const CRect & p1, BOOL p2, BOOL p3, COLORREF & p4); // retail slot 58
    virtual void OnDrawOutlookPageButtonBorder(CDC * p0, CRect & p1, BOOL p2, BOOL p3); // retail slot 59
    virtual void OnDrawOutlookBarSplitter(CDC * p0, CRect p1); // retail slot 60
    virtual void OnFillOutlookBarCaption(CDC * p0, CRect p1, COLORREF & p2); // retail slot 61
    virtual void OnEraseTabsArea(CDC * p0, CRect p1, const CMFCBaseTabCtrl * p2); // retail slot 62
    virtual void OnDrawTab(CDC * p0, CRect p1, int p2, BOOL p3, const CMFCBaseTabCtrl * p4); // retail slot 63
    virtual void OnFillTab(CDC * p0, CRect p1, CBrush * p2, int p3, BOOL p4, const CMFCBaseTabCtrl * p5); // retail slot 64
    virtual void OnDrawTabContent(CDC * p0, CRect p1, int p2, BOOL p3, const CMFCBaseTabCtrl * p4, COLORREF p5); // retail slot 65
    virtual void OnDrawTabCloseButton(CDC * p0, CRect p1, const CMFCBaseTabCtrl * p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 66
    virtual void OnEraseTabsButton(CDC * p0, CRect p1, CMFCButton * p2, CMFCBaseTabCtrl * p3); // retail slot 67
    virtual void OnDrawTabsButtonBorder(CDC * p0, CRect & p1, CMFCButton * p2, UINT p3, CMFCBaseTabCtrl * p4); // retail slot 68
    virtual void GetTabFrameColors(const CMFCBaseTabCtrl * p0, COLORREF & p1, COLORREF & p2, COLORREF & p3, COLORREF & p4, COLORREF & p5, COLORREF & p6, CBrush *& p7, CBrush *& p8); // retail slot 69
    virtual BOOL OnEraseTabsFrame(CDC * p0, CRect p1, const CMFCBaseTabCtrl * p2); // retail slot 70
    virtual BOOL IsHighlightOneNoteTabs() const; // retail slot 71
    virtual BOOL AlwaysHighlight3DTabs() const; // retail slot 72
    virtual COLORREF GetTabTextColor(const CMFCBaseTabCtrl * p0, int p1, BOOL p2); // retail slot 73
    virtual int GetTabHorzMargin(const CMFCBaseTabCtrl * p0); // retail slot 74
    virtual void OnDrawTabResizeBar(CDC * p0, CMFCBaseTabCtrl * p1, BOOL p2, CRect p3, CBrush * p4, CPen * p5); // retail slot 75
    virtual void AdjustTabTextRect(CRect & p0); // retail slot 76
    virtual int GetMDITabsBordersSize(); // retail slot 77
    virtual int GetDockingTabsBordersSize(); // retail slot 78
    virtual BOOL IsDockingTabHasBorder(); // retail slot 79
    virtual COLORREF OnFillCommandsListBackground(CDC * p0, CRect p1, BOOL p2); // retail slot 80
    virtual void OnDrawMenuArrowOnCustomizeList(CDC * p0, CRect p1, BOOL p2); // retail slot 81
    virtual CSize GetButtonExtraBorder() const; // retail slot 82
    virtual CSize GetCaptionButtonExtraBorder() const { return CSize(0, 0); } // retail slot 83
    virtual COLORREF OnFillMiniFrameCaption(CDC * p0, CRect p1, CPaneFrameWnd * p2, BOOL p3); // retail slot 84
    virtual void OnDrawMiniFrameBorder(CDC * p0, CPaneFrameWnd * p1, CRect p2, CRect p3); // retail slot 85
    virtual void OnDrawFloatingToolbarBorder(CDC * p0, CMFCBaseToolBar * p1, CRect p2, CRect p3); // retail slot 86
    virtual void OnFillHeaderCtrlBackground(CMFCHeaderCtrl * p0, CDC * p1, CRect p2); // retail slot 87
    virtual void OnDrawHeaderCtrlBorder(CMFCHeaderCtrl * p0, CDC * p1, CRect & p2, BOOL p3, BOOL p4); // retail slot 88
    virtual void OnDrawHeaderCtrlSortArrow(CMFCHeaderCtrl * p0, CDC * p1, CRect & p2, BOOL p3); // retail slot 89
    virtual COLORREF OnDrawPropertySheetListItem(CDC * p0, CMFCPropertySheet * p1, CRect p2, BOOL p3, BOOL p4); // retail slot 90
    virtual void OnFillTasksPaneBackground(CDC * p0, CRect p1); // retail slot 91
    virtual void OnDrawTasksGroupCaption(CDC * p0, CMFCTasksPaneTaskGroup * p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 92
    virtual void OnDrawTasksGroupIcon(CDC * p0, CMFCTasksPaneTaskGroup * p1, int p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 93
    virtual void OnFillTasksGroupInterior(CDC * p0, CRect p1, BOOL p2); // retail slot 94
    virtual void OnDrawTasksGroupAreaBorder(CDC * p0, CRect p1, BOOL p2, BOOL p3); // retail slot 95
    virtual void OnDrawTask(CDC * p0, CMFCTasksPaneTask * p1, CImageList * p2, BOOL p3, BOOL p4); // retail slot 96
    virtual void OnDrawScrollButtons(CDC * p0, const CRect & p1, const int p2, int p3, BOOL p4); // retail slot 97
    virtual void OnDrawToolBoxFrame(CDC * p0, const CRect & p1); // retail slot 98
    virtual void OnDrawPaneDivider(CDC * p0, CPaneDivider * p1, CRect p2, BOOL p3); // retail slot 99
    virtual void OnDrawExpandingBox(CDC * p0, CRect p1, BOOL p2, COLORREF p3); // retail slot 100
    virtual COLORREF GetPropertyGridGroupColor(CMFCPropertyGridCtrl * p0); // retail slot 101
    virtual COLORREF GetPropertyGridGroupTextColor(CMFCPropertyGridCtrl * p0); // retail slot 102
    virtual void OnDrawSplitterBorder(CDC * p0, CSplitterWndEx * p1, CRect p2); // retail slot 103
    virtual void OnDrawSplitterBox(CDC * p0, CSplitterWndEx * p1, CRect & p2); // retail slot 104
    virtual void OnFillSplitterBackground(CDC * p0, CSplitterWndEx * p1, CRect p2); // retail slot 105
    virtual void OnDrawCheckBox(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 106
    virtual void OnDrawCheckBoxEx(CDC * p0, CRect p1, int p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 107
    virtual void OnDrawControlBorder(CWnd * p0); // retail slot 108
    virtual BOOL HasOverlappedAutoHideButtons() const; // retail slot 109
    virtual void OnFillAutoHideButtonBackground(CDC * p0, CRect p1, CMFCAutoHideButton * p2); // retail slot 110
    virtual void OnDrawAutoHideButtonBorder(CDC * p0, CRect p1, CRect p2, CMFCAutoHideButton * p3); // retail slot 111
    virtual COLORREF GetAutoHideButtonTextColor(CMFCAutoHideButton * p0); // retail slot 112
    virtual BOOL OnDrawBrowseButton(CDC * p0, CRect p1, CMFCEditBrowseCtrl * p2, CMFCVisualManager::AFX_BUTTON_STATE p3, COLORREF & p4); // retail slot 113
    virtual void OnDrawSpinButtons(CDC * p0, CRect p1, int p2, BOOL p3, CMFCSpinButtonCtrl * p4); // retail slot 114
    virtual BOOL DrawPushButtonWinXP(CDC * p0, CRect p1, CMFCButton * p2, UINT p3); // retail slot 115
    virtual BOOL DrawComboDropButtonWinXP(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 116
    virtual BOOL DrawComboBorderWinXP(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 117
    virtual void GetSmartDockingBaseGuideColors(COLORREF & p0, COLORREF & p1); // retail slot 118
    virtual COLORREF GetSmartDockingHighlightToneColor(); // retail slot 119
    virtual AFX_SMARTDOCK_THEME GetSmartDockingTheme(); // retail slot 120
    virtual void OnFillPopupWindowBackground(CDC * p0, CRect p1); // retail slot 121
    virtual void OnDrawPopupWindowBorder(CDC * p0, CRect p1); // retail slot 122
    virtual COLORREF OnDrawPopupWindowCaption(CDC * p0, CRect p1, CMFCDesktopAlertWnd * p2); // retail slot 123
    virtual void OnErasePopupWindowButton(CDC * p0, CRect p1, CMFCDesktopAlertWndButton * p2); // retail slot 124
    virtual void OnDrawPopupWindowButtonBorder(CDC * p0, CRect p1, CMFCDesktopAlertWndButton * p2); // retail slot 125
    virtual BOOL IsDefaultWinXPPopupButton(CMFCDesktopAlertWndButton * p0) const; // retail slot 126
    virtual BOOL IsOwnerDrawCaption(); // retail slot 127
    virtual BOOL OnSetWindowRegion(CWnd * p0, CSize p1); // retail slot 128
    virtual void OnActivateApp(CWnd * p0, BOOL p1); // retail slot 129
    virtual BOOL OnNcPaint(CWnd * p0, const CObList & p1, CRect p2); // retail slot 130
    virtual BOOL OnNcActivate(CWnd * p0, BOOL p1); // retail slot 131
    virtual CSize GetNcBtnSize(BOOL p0) const; // retail slot 132
    virtual COLORREF OnDrawRibbonTabsFrame(CDC * p0, CMFCRibbonBar * p1, CRect p2); // retail slot 133
    virtual void OnDrawRibbonApplicationButton(CDC * p0, CMFCRibbonButton * p1); // retail slot 134
    virtual void OnDrawRibbonCategory(CDC * p0, CMFCRibbonCategory * p1, CRect p2); // retail slot 135
    virtual COLORREF OnDrawRibbonCategoryTab(CDC * p0, CMFCRibbonTab * p1, BOOL p2); // retail slot 136
    virtual void OnDrawRibbonCategoryScroll(CDC * p0, CRibbonCategoryScroll * p1); // retail slot 137
    virtual COLORREF OnDrawRibbonPanel(CDC * p0, CMFCRibbonPanel * p1, CRect p2, CRect p3); // retail slot 138
    virtual void OnDrawRibbonPanelCaption(CDC * p0, CMFCRibbonPanel * p1, CRect p2); // retail slot 139
    virtual void OnDrawRibbonLaunchButton(CDC * p0, CMFCRibbonLaunchButton * p1, CMFCRibbonPanel * p2); // retail slot 140
    virtual void OnDrawRibbonDefaultPaneButton(CDC * p0, CMFCRibbonButton * p1); // retail slot 141
    virtual void OnDrawRibbonDefaultPaneButtonContext(CDC * p0, CMFCRibbonButton * p1); // retail slot 142
    virtual void OnDrawRibbonDefaultPaneButtonIndicator(CDC * p0, CMFCRibbonButton * p1, CRect p2, BOOL p3, BOOL p4); // retail slot 143
    virtual COLORREF OnFillRibbonButton(CDC * p0, CMFCRibbonButton * p1); // retail slot 144
    virtual void OnFillRibbonEdit(CDC * p0, CMFCRibbonRichEditCtrl * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, COLORREF & p6, COLORREF & p7, COLORREF & p8); // retail slot 145
    virtual void OnDrawRibbonButtonBorder(CDC * p0, CMFCRibbonButton * p1); // retail slot 146
    virtual void OnDrawRibbonMenuCheckFrame(CDC * p0, CMFCRibbonButton * p1, CRect p2); // retail slot 147
    virtual COLORREF OnFillRibbonMainPanelButton(CDC * p0, CMFCRibbonButton * p1); // retail slot 148
    virtual void OnDrawRibbonMainPanelButtonBorder(CDC * p0, CMFCRibbonButton * p1); // retail slot 149
    virtual void OnDrawRibbonCaption(CDC * p0, CMFCRibbonBar * p1, CRect p2, CRect p3); // retail slot 150
    virtual int GetRibbonQuickAccessToolBarChevronOffset(); // retail slot 151
    virtual int GetRibbonQuickAccessToolBarRightMargin(); // retail slot 152
    virtual COLORREF GetRibbonQuickAccessToolBarTextColor(BOOL p0); // retail slot 153
    virtual void OnDrawRibbonCaptionButton(CDC * p0, CMFCRibbonCaptionButton * p1); // retail slot 154
    virtual COLORREF OnDrawRibbonButtonsGroup(CDC * p0, CMFCRibbonButtonsGroup * p1, CRect p2); // retail slot 155
    virtual void OnDrawDefaultRibbonImage(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4); // retail slot 156
    virtual void OnDrawRibbonMainPanelFrame(CDC * p0, CMFCRibbonMainPanel * p1, CRect p2); // retail slot 157
    virtual void OnFillRibbonMenuFrame(CDC * p0, CMFCRibbonMainPanel * p1, CRect p2); // retail slot 158
    virtual void OnDrawRibbonRecentFilesFrame(CDC * p0, CMFCRibbonMainPanel * p1, CRect p2); // retail slot 159
    virtual void OnDrawRibbonLabel(CDC * p0, CMFCRibbonLabel * p1, CRect p2); // retail slot 160
    virtual void OnDrawRibbonGalleryButton(CDC * p0, CMFCRibbonGalleryIcon * p1); // retail slot 161
    virtual void OnDrawRibbonGalleryBorder(CDC * p0, CMFCRibbonGallery * p1, CRect p2); // retail slot 162
    virtual COLORREF RibbonCategoryColorToRGB(AFX_RibbonCategoryColor p0); // retail slot 163
    virtual COLORREF OnDrawRibbonCategoryCaption(CDC * p0, CMFCRibbonContextCaption * p1); // retail slot 164
    virtual COLORREF OnDrawRibbonStatusBarPane(CDC * p0, CMFCRibbonStatusBar * p1, CMFCRibbonStatusBarPane * p2); // retail slot 165
    virtual void GetRibbonSliderColors(CMFCRibbonSlider * p0, BOOL p1, BOOL p2, BOOL p3, COLORREF & p4, COLORREF & p5); // retail slot 166
    virtual void OnDrawRibbonSliderZoomButton(CDC * p0, CMFCRibbonSlider * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6); // retail slot 167
    virtual void OnDrawRibbonSliderChannel(CDC * p0, CMFCRibbonSlider * p1, CRect p2); // retail slot 168
    virtual void OnDrawRibbonSliderThumb(CDC * p0, CMFCRibbonSlider * p1, CRect p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 169
    virtual void OnDrawRibbonProgressBar(CDC * p0, CMFCRibbonProgressBar * p1, CRect p2, CRect p3, BOOL p4); // retail slot 170
    virtual void OnFillRibbonQuickAccessToolBarPopup(CDC * p0, CMFCRibbonPanelMenuBar * p1, CRect p2); // retail slot 171
    virtual int GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu * p0) const; // retail slot 172
    virtual void OnDrawRibbonQuickAccessToolBarSeparator(CDC * p0, CMFCRibbonSeparator * p1, CRect p2); // retail slot 173
    virtual BOOL IsLayeredRibbonKeyTip() const; // retail slot 174
    virtual void OnDrawRibbonKeyTip(CDC * p0, CMFCRibbonBaseElement * p1, CRect p2, CString p3); // retail slot 175
    virtual void OnDrawRibbonCheckBoxOnList(CDC * p0, CMFCRibbonCheckBox * p1, CRect p2, BOOL p3, BOOL p4); // retail slot 176
    virtual COLORREF GetRibbonHyperlinkTextColor(CMFCRibbonLinkCtrl * p0); // retail slot 177
    virtual COLORREF GetRibbonStatusBarTextColor(CMFCRibbonStatusBar * p0); // retail slot 178
    virtual COLORREF GetRibbonEditBackgroundColor(CMFCRibbonRichEditCtrl * p0, BOOL p1, BOOL p2, BOOL p3); // retail slot 179
    virtual void OnDrawRibbonColorPaletteBox(CDC * p0, CMFCRibbonColorButton * p1, CMFCRibbonGalleryIcon * p2, COLORREF p3, CRect p4, BOOL p5, BOOL p6, BOOL p7, BOOL p8, BOOL p9); // retail slot 180
    virtual BOOL DrawTextOnGlass(CDC * p0, CString p1, CRect p2, DWORD p3, int p4, COLORREF p5); // retail slot 181
    virtual BOOL OnEraseMDIClientArea(CDC * p0, CRect p1); // retail slot 182
    virtual BOOL GetToolTipInfo(CMFCToolTipInfo & p0, UINT p1); // retail slot 183
    virtual void OnFillToolTip(CDC * p0, CMFCToolTipCtrl * p1, CRect p2, COLORREF & p3, COLORREF & p4); // retail slot 184
    virtual int GetMenuImageMargin() const; // retail slot 185
    virtual int GetPopupMenuGap() const; // retail slot 186
    virtual CRect GetMenuImageFrameOffset() const; // retail slot 187
    virtual int GetToolBarCustomizeButtonMargin() const; // retail slot 188
    virtual BOOL IsOffsetPressedButton() const; // retail slot 189
    virtual BOOL IsOfficeXPStyleMenus() const; // retail slot 190
    virtual int GetPopupMenuBorderSize() const; // retail slot 191
    virtual int GetShowAllMenuItemsHeight(CDC * p0, const CSize & p1); // retail slot 192
    virtual void OnDrawShowAllMenuItems(CDC * p0, CRect p1, CMFCVisualManager::AFX_BUTTON_STATE p2); // retail slot 193

    // Existing convenience methods have no slot in the retail interface.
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
    char _visualmanager_padding[256];
};

// Office variant visual managers (minimal stubs)
class CMFCVisualManagerOffice2003 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerOffice2003)
public:
    CMFCVisualManagerOffice2003();
    virtual ~CMFCVisualManagerOffice2003();
    static CObject* AFXAPI CreateObject();
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
    virtual COLORREF GetBaseThemeColor(); // retail slot 200
    virtual void DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5); // retail slot 201
    virtual COLORREF GetHighlightMenuItemColor() const; // retail slot 202
    virtual void ModifyGlobalColors(); // retail slot 203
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
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
    virtual COLORREF GetBaseThemeColor(); // retail slot 200
    virtual void DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5); // retail slot 201
    virtual COLORREF GetHighlightMenuItemColor() const; // retail slot 202
    virtual void ModifyGlobalColors(); // retail slot 203
    virtual void CleanUp(); // retail slot 204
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
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
protected:
    char _pad[64];
};

class CMFCVisualManagerVS2005 : public CMFCVisualManager {
    DECLARE_DYNAMIC(CMFCVisualManagerVS2005)
public:
    CMFCVisualManagerVS2005();
    virtual ~CMFCVisualManagerVS2005();
    static CObject* AFXAPI CreateObject();
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
    virtual COLORREF GetBaseThemeColor(); // retail slot 200
    virtual void DrawCustomizeButton(CDC * p0, CRect p1, BOOL p2, CMFCVisualManager::AFX_BUTTON_STATE p3, BOOL p4, BOOL p5); // retail slot 201
    virtual COLORREF GetHighlightMenuItemColor() const; // retail slot 202
    virtual void ModifyGlobalColors(); // retail slot 203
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
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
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
    // Derived extension of the shared retail visual-manager interface.
    virtual void OnHighlightQuickCustomizeMenuButton(CDC * p0, CMFCToolBarMenuButton * p1, CRect p2); // retail slot 194
    virtual void OnDrawCaptionButtonIcon(CDC * p0, CMFCCaptionButton * p1, CMenuImages::IMAGES_IDS p2, BOOL p3, BOOL p4, CPoint p5); // retail slot 195
    virtual void CreateGripperBrush(); // retail slot 196
    virtual void ExtendMenuButton(CMFCToolBarMenuButton * p0, CRect & p1); // retail slot 197
    virtual COLORREF GetWindowColor() const; // retail slot 198
    virtual void OnFillHighlightedArea(CDC * p0, CRect p1, CBrush * p2, CMFCToolBarButton * p3); // retail slot 199
    virtual void DrawSeparator(CDC * p0, const CRect & p1, CPen & p2, CPen & p3, BOOL p4); // retail slot 200
    virtual void DrawNcBtn(CDC * p0, const CRect & p1, UINT p2, AFX_BUTTON_STATE p3, BOOL p4, BOOL p5, BOOL p6); // retail slot 201
    virtual void DrawNcText(CDC * p0, CRect & p1, const CString & p2, BOOL p3, BOOL p4, BOOL p5, BOOL p6, int p7, COLORREF p8); // retail slot 202
    virtual void CleanUp(); // retail slot 203
    virtual void OnDrawRadioButton(CDC * p0, CRect p1, BOOL p2, BOOL p3, BOOL p4, BOOL p5); // retail slot 204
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

public: // Retail CDockablePane storage, constructor RVA 0x3fe60.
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
    CMFCAutoHideButton* m_pAutoHideButton; // 0x478
    CMFCAutoHideBar* m_pAutoHideBar; // 0x480
    CTypedPtrArray<CObArray, CMFCCaptionButton*> m_arrButtons; // 0x488
    CRuntimeClass* m_pTabbedControlBarRTC; // 0x4b0
    CToolTipCtrl* m_pToolTip; // 0x4b8
    HWND m_hDefaultSlider; // 0x4c0
    HWND m_hRestoredDefaultSlider; // 0x4c8
    UINT m_nHot; // 0x4d0
    UINT m_nHit; // 0x4d4
    BOOL m_bCaptionButtonsCaptured; // 0x4d8
};
static_assert(sizeof(CDockablePane) == 0x4e0);
static_assert(offsetof(CDockablePane, m_pAutoHideButton) == 0x478);
static_assert(offsetof(CDockablePane, m_arrButtons) == 0x488);
static_assert(offsetof(CDockablePane, m_pTabbedControlBarRTC) == 0x4b0);
static_assert(offsetof(CDockablePane, m_hDefaultSlider) == 0x4c0);
static_assert(offsetof(CDockablePane, m_nHot) == 0x4d0);
static_assert(offsetof(CDockablePane, m_bCaptionButtonsCaptured) == 0x4d8);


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
class CMFCToolBarImages : public CObject {
    friend class CMFCButton;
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

    void SetImage(HICON hIcon, BOOL bAutoDestroy = TRUE, HICON hIconHot = nullptr, HICON hIconDisabled = nullptr, BOOL bAlphaBlend = FALSE);
    void SetIconImages(HICON icon, BOOL destroy, HICON hot, BOOL checked, HICON disabled, BOOL alpha);
    void SetBitmapImages(HBITMAP bitmap, BOOL destroy, HBITMAP hot, BOOL mapColors, BOOL checked, HBITMAP disabled);
    void SetFaceColor(COLORREF crFace, BOOL bRedraw = TRUE);
    void SetTextColor(COLORREF crText);
    void SetTextHotColor(COLORREF crTextHot);
    BOOL IsOwnerDraw() const;
    void EnableFullTextTooltip(BOOL bEnable = TRUE);
    void SetTooltip(const wchar_t* lpszToolTipText);
public: // Retail data layout (layout.py, MSVC x64).
    int m_nFlatStyle; // 0xe8
    int m_nAlignStyle; // 0xec
    BOOL m_bRightImage; // 0xf0
    BOOL m_bTopImage; // 0xf4
    BOOL m_bTransparent; // 0xf8
    BOOL m_bDrawFocus; // 0xfc
    BOOL m_bHighlightChecked; // 0x100
    BOOL m_bGrayDisabled; // 0x104
    BOOL m_bResponseOnButtonDown; // 0x108
    BOOL m_bDontUseWinXPTheme; // 0x10c
    BOOL m_bWasDblClk; // 0x110
    BOOL m_bPushed; // 0x114
    BOOL m_bClickiedInside; // 0x118
    BOOL m_bHighlighted; // 0x11c
    BOOL m_bCaptured; // 0x120
    BOOL m_bHover; // 0x124
    BOOL m_bChecked; // 0x128
    BOOL m_bCheckButton; // 0x12c
    BOOL m_bRadioButton; // 0x130
    BOOL m_bAutoCheck; // 0x134
    BOOL m_bAutoDestroyImage; // 0x138
    BOOL m_bFullTextTooltip; // 0x13c
    BOOL m_bDelayFullTextTooltipSet; // 0x140
    int m_nAutoRepeatTimeDelay; // 0x144
    CSize m_sizeImage; // 0x148
    CSize m_sizePushOffset; // 0x150
    CMFCToolBarImages m_Image; // 0x158
    CMFCToolBarImages m_ImageHot; // 0x2f0
    CMFCToolBarImages m_ImageDisabled; // 0x488
    CMFCToolBarImages m_ImageChecked; // 0x620
    CMFCToolBarImages m_ImageCheckedHot; // 0x7b8
    CMFCToolBarImages m_ImageCheckedDisabled; // 0x950
    int m_nStdImageId; // 0xae8
    int m_nStdImageDisabledId; // 0xaec
    int m_StdImageState; // 0xaf0
    CToolTipCtrl * m_pToolTip; // 0xaf8
    HFONT m_hFont; // 0xb00
    HCURSOR m_hCursor; // 0xb08
    COLORREF m_clrRegular; // 0xb10
    COLORREF m_clrHover; // 0xb14
    COLORREF m_clrFace; // 0xb18
};
static_assert(sizeof(CMFCButton) == 0xb20);
static_assert(offsetof(CMFCButton, m_nFlatStyle) == 0xe8);
static_assert(offsetof(CMFCButton, m_nAlignStyle) == 0xec);
static_assert(offsetof(CMFCButton, m_bRightImage) == 0xf0);
static_assert(offsetof(CMFCButton, m_bTopImage) == 0xf4);
static_assert(offsetof(CMFCButton, m_bTransparent) == 0xf8);
static_assert(offsetof(CMFCButton, m_bDrawFocus) == 0xfc);
static_assert(offsetof(CMFCButton, m_bHighlightChecked) == 0x100);
static_assert(offsetof(CMFCButton, m_bGrayDisabled) == 0x104);
static_assert(offsetof(CMFCButton, m_bResponseOnButtonDown) == 0x108);
static_assert(offsetof(CMFCButton, m_bDontUseWinXPTheme) == 0x10c);
static_assert(offsetof(CMFCButton, m_bWasDblClk) == 0x110);
static_assert(offsetof(CMFCButton, m_bPushed) == 0x114);
static_assert(offsetof(CMFCButton, m_bClickiedInside) == 0x118);
static_assert(offsetof(CMFCButton, m_bHighlighted) == 0x11c);
static_assert(offsetof(CMFCButton, m_bCaptured) == 0x120);
static_assert(offsetof(CMFCButton, m_bHover) == 0x124);
static_assert(offsetof(CMFCButton, m_bChecked) == 0x128);
static_assert(offsetof(CMFCButton, m_bCheckButton) == 0x12c);
static_assert(offsetof(CMFCButton, m_bRadioButton) == 0x130);
static_assert(offsetof(CMFCButton, m_bAutoCheck) == 0x134);
static_assert(offsetof(CMFCButton, m_bAutoDestroyImage) == 0x138);
static_assert(offsetof(CMFCButton, m_bFullTextTooltip) == 0x13c);
static_assert(offsetof(CMFCButton, m_bDelayFullTextTooltipSet) == 0x140);
static_assert(offsetof(CMFCButton, m_nAutoRepeatTimeDelay) == 0x144);
static_assert(offsetof(CMFCButton, m_sizeImage) == 0x148);
static_assert(offsetof(CMFCButton, m_sizePushOffset) == 0x150);
static_assert(offsetof(CMFCButton, m_Image) == 0x158);
static_assert(offsetof(CMFCButton, m_ImageHot) == 0x2f0);
static_assert(offsetof(CMFCButton, m_ImageDisabled) == 0x488);
static_assert(offsetof(CMFCButton, m_ImageChecked) == 0x620);
static_assert(offsetof(CMFCButton, m_ImageCheckedHot) == 0x7b8);
static_assert(offsetof(CMFCButton, m_ImageCheckedDisabled) == 0x950);
static_assert(offsetof(CMFCButton, m_nStdImageId) == 0xae8);
static_assert(offsetof(CMFCButton, m_nStdImageDisabledId) == 0xaec);
static_assert(offsetof(CMFCButton, m_StdImageState) == 0xaf0);
static_assert(offsetof(CMFCButton, m_pToolTip) == 0xaf8);
static_assert(offsetof(CMFCButton, m_hFont) == 0xb00);
static_assert(offsetof(CMFCButton, m_hCursor) == 0xb08);
static_assert(offsetof(CMFCButton, m_clrRegular) == 0xb10);
static_assert(offsetof(CMFCButton, m_clrHover) == 0xb14);
static_assert(offsetof(CMFCButton, m_clrFace) == 0xb18);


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
#include "control_list.h"
class CHeaderCtrl : public CWnd {};
class CMFCHeaderCtrl : public CHeaderCtrl {
public:
    CMFCHeaderCtrl();
    virtual ~CMFCHeaderCtrl();
public: // Retail data layout (layout.py, MSVC x64).
    alignas(8) unsigned char m_mapColumnsStatus[0x38]; // class CMap<int, int, int, int>, unmodelled storage // 0xe8
    BOOL m_bIsMousePressed; // 0x120
    BOOL m_bMultipleSort; // 0x124
    BOOL m_bAscending; // 0x128
    BOOL m_bTracked; // 0x12c
    BOOL m_bIsDlgControl; // 0x130
    int m_nHighlightedItem; // 0x134
    HFONT m_hFont; // 0x138
};
static_assert(sizeof(CMFCHeaderCtrl) == 0x140);
static_assert(offsetof(CMFCHeaderCtrl, m_mapColumnsStatus) == 0xe8);
static_assert(offsetof(CMFCHeaderCtrl, m_bIsMousePressed) == 0x120);
static_assert(offsetof(CMFCHeaderCtrl, m_bMultipleSort) == 0x124);
static_assert(offsetof(CMFCHeaderCtrl, m_bAscending) == 0x128);
static_assert(offsetof(CMFCHeaderCtrl, m_bTracked) == 0x12c);
static_assert(offsetof(CMFCHeaderCtrl, m_bIsDlgControl) == 0x130);
static_assert(offsetof(CMFCHeaderCtrl, m_nHighlightedItem) == 0x134);
static_assert(offsetof(CMFCHeaderCtrl, m_hFont) == 0x138);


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

public: // Retail data layout (layout.py, MSVC x64).
    COleVariant m_varValue; // 0x8
    COleVariant m_varValueOrig; // 0x20
    DWORD_PTR m_dwData; // 0x38
    DWORD m_dwFlags; // 0x40
    CRect m_Rect; // 0x44
    CRect m_rectButton; // 0x54
    BOOL m_bButtonIsDown; // 0x64
    BOOL m_bButtonIsFocused; // 0x68
    BOOL m_bInPlaceEdit; // 0x6c
    BOOL m_bGroup; // 0x70
    BOOL m_bExpanded; // 0x74
    BOOL m_bEnabled; // 0x78
    BOOL m_bAllowEdit; // 0x7c
    BOOL m_bIsValueList; // 0x80
    BOOL m_bNameIsTruncated; // 0x84
    BOOL m_bValueIsTruncated; // 0x88
    union { BOOL m_bIsModified; BOOL m_bModified; }; // 0x8c
    union { BOOL m_bIsVisible; BOOL m_bVisible; }; // 0x90
    int m_nMinValue; // 0x94
    int m_nMaxValue; // 0x98
    CString m_strName; // 0xa0
    CString m_strDescr; // 0xa8
    CString m_strEditMask; // 0xb0
    CString m_strEditTempl; // 0xb8
    CString m_strValidChars; // 0xc0
    OpenMFCControlList<CString> m_lstOptions; // 0xc8
    CWnd * m_pWndInPlace; // 0x100
    CComboBox * m_pWndCombo; // 0x108
    CSpinButtonCtrl * m_pWndSpin; // 0x110
    CMFCPropertyGridCtrl * m_pWndList; // 0x118
    CMFCPropertyGridProperty * m_pParent; // 0x120
    OpenMFCControlList<CMFCPropertyGridProperty*> m_lstSubItems; // 0x128
};
static_assert(sizeof(CMFCPropertyGridProperty) == 0x160);
static_assert(offsetof(CMFCPropertyGridProperty, m_varValue) == 0x8);
static_assert(offsetof(CMFCPropertyGridProperty, m_varValueOrig) == 0x20);
static_assert(offsetof(CMFCPropertyGridProperty, m_dwData) == 0x38);
static_assert(offsetof(CMFCPropertyGridProperty, m_dwFlags) == 0x40);
static_assert(offsetof(CMFCPropertyGridProperty, m_Rect) == 0x44);
static_assert(offsetof(CMFCPropertyGridProperty, m_rectButton) == 0x54);
static_assert(offsetof(CMFCPropertyGridProperty, m_bButtonIsDown) == 0x64);
static_assert(offsetof(CMFCPropertyGridProperty, m_bButtonIsFocused) == 0x68);
static_assert(offsetof(CMFCPropertyGridProperty, m_bInPlaceEdit) == 0x6c);
static_assert(offsetof(CMFCPropertyGridProperty, m_bGroup) == 0x70);
static_assert(offsetof(CMFCPropertyGridProperty, m_bExpanded) == 0x74);
static_assert(offsetof(CMFCPropertyGridProperty, m_bEnabled) == 0x78);
static_assert(offsetof(CMFCPropertyGridProperty, m_bAllowEdit) == 0x7c);
static_assert(offsetof(CMFCPropertyGridProperty, m_bIsValueList) == 0x80);
static_assert(offsetof(CMFCPropertyGridProperty, m_bNameIsTruncated) == 0x84);
static_assert(offsetof(CMFCPropertyGridProperty, m_bValueIsTruncated) == 0x88);
static_assert(offsetof(CMFCPropertyGridProperty, m_bIsModified) == 0x8c);
static_assert(offsetof(CMFCPropertyGridProperty, m_bIsVisible) == 0x90);
static_assert(offsetof(CMFCPropertyGridProperty, m_nMinValue) == 0x94);
static_assert(offsetof(CMFCPropertyGridProperty, m_nMaxValue) == 0x98);
static_assert(offsetof(CMFCPropertyGridProperty, m_strName) == 0xa0);
static_assert(offsetof(CMFCPropertyGridProperty, m_strDescr) == 0xa8);
static_assert(offsetof(CMFCPropertyGridProperty, m_strEditMask) == 0xb0);
static_assert(offsetof(CMFCPropertyGridProperty, m_strEditTempl) == 0xb8);
static_assert(offsetof(CMFCPropertyGridProperty, m_strValidChars) == 0xc0);
static_assert(offsetof(CMFCPropertyGridProperty, m_lstOptions) == 0xc8);
static_assert(offsetof(CMFCPropertyGridProperty, m_pWndInPlace) == 0x100);
static_assert(offsetof(CMFCPropertyGridProperty, m_pWndCombo) == 0x108);
static_assert(offsetof(CMFCPropertyGridProperty, m_pWndSpin) == 0x110);
static_assert(offsetof(CMFCPropertyGridProperty, m_pWndList) == 0x118);
static_assert(offsetof(CMFCPropertyGridProperty, m_pParent) == 0x120);
static_assert(offsetof(CMFCPropertyGridProperty, m_lstSubItems) == 0x128);


//=============================================================================
// CMFCPropertyGridCtrl - Property grid control
//=============================================================================
class CMFCPropertyGridToolTipCtrl : public CWnd {
public:
    CMFCPropertyGridToolTipCtrl();
    ~CMFCPropertyGridToolTipCtrl() override;
    CString m_strText; // 0xe8
    CRect m_rectLast; // 0xf0
    int m_nTextMargin; // 0x100
    HFONT m_hFont; // 0x108
    CWnd * m_pWndParent; // 0x110
};
static_assert(sizeof(CMFCPropertyGridToolTipCtrl) == 0x118);
static_assert(offsetof(CMFCPropertyGridToolTipCtrl, m_strText) == 0xe8);
static_assert(offsetof(CMFCPropertyGridToolTipCtrl, m_rectLast) == 0xf0);
static_assert(offsetof(CMFCPropertyGridToolTipCtrl, m_nTextMargin) == 0x100);
static_assert(offsetof(CMFCPropertyGridToolTipCtrl, m_hFont) == 0x108);
static_assert(offsetof(CMFCPropertyGridToolTipCtrl, m_pWndParent) == 0x110);

class CMFCPropertyGridCtrl : public CWnd {
    DECLARE_DYNAMIC(CMFCPropertyGridCtrl)
public:
    CMFCPropertyGridCtrl();
    virtual ~CMFCPropertyGridCtrl();

    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
    int AddProperty(CMFCPropertyGridProperty* pProp, BOOL bRedraw = TRUE, BOOL bAdjustLayout = TRUE);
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
public: // Retail data layout (layout.py, MSVC x64).
    CToolTipCtrl m_ToolTip; // 0xe8
    CMFCHeaderCtrl m_wndHeader; // 0x208
    CMFCPropertyGridToolTipCtrl m_IPToolTip; // 0x348
    CScrollBar m_wndScrollVert; // 0x460
    BOOL m_bHeaderCtrl; // 0x548
    BOOL m_bDescriptionArea; // 0x54c
    BOOL m_bAlwaysShowUserTT; // 0x550
    BOOL m_bAlphabeticMode; // 0x554
    BOOL m_bVSDotNetLook; // 0x558
    BOOL m_bMarkModifiedProperties; // 0x55c
    CString m_strTrue; // 0x560
    CString m_strFalse; // 0x568
    TCHAR m_cListDelimeter; // 0x570
    HFONT m_hFont; // 0x578
    CFont m_fontBold; // 0x580
    CRect m_rectList; // 0x590
    int m_nDescrHeight; // 0x5a0
    int m_nDescrRows; // 0x5a4
    int m_nTooltipsCount; // 0x5a8
    int m_nEditLeftMargin; // 0x5ac
    int m_nBoldEditLeftMargin; // 0x5b0
    int m_nBorderSize; // 0x5b4
    int m_nHeaderHeight; // 0x5b8
    int m_nRowHeight; // 0x5bc
    int m_nLeftColumnWidth; // 0x5c0
    int m_nVertScrollOffset; // 0x5c4
    int m_nVertScrollTotal; // 0x5c8
    int m_nVertScrollPage; // 0x5cc
    CRect m_rectTrackHeader; // 0x5d0
    CRect m_rectTrackDescr; // 0x5e0
    BOOL m_bTracking; // 0x5f0
    BOOL m_bTrackingDescr; // 0x5f4
    BOOL m_bFocused; // 0x5f8
    BOOL m_bControlBarColors; // 0x5fc
    BOOL m_bGroupNameFullWidth; // 0x600
    BOOL m_bShowDragContext; // 0x604
    OpenMFCControlList<CMFCPropertyGridProperty*> m_lstProps; // 0x608
    OpenMFCControlList<CMFCPropertyGridProperty*> m_lstTerminalProps; // 0x640
    CMFCPropertyGridProperty * m_pSel; // 0x678
    COLORREF m_clrGray; // 0x680
    COLORREF m_clrBackground; // 0x684
    COLORREF m_clrText; // 0x688
    COLORREF m_clrGroupBackground; // 0x68c
    COLORREF m_clrGroupText; // 0x690
    COLORREF m_clrDescriptionBackground; // 0x694
    COLORREF m_clrDescriptionText; // 0x698
    COLORREF m_clrLine; // 0x69c
    CBrush m_brBackground; // 0x6a0
    CMFCPropertyGridProperty * m_pAccProp; // 0x6b0
};
static_assert(sizeof(CMFCPropertyGridCtrl) == 0x6b8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_ToolTip) == 0xe8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_wndHeader) == 0x208);
static_assert(offsetof(CMFCPropertyGridCtrl, m_IPToolTip) == 0x348);
static_assert(offsetof(CMFCPropertyGridCtrl, m_wndScrollVert) == 0x460);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bHeaderCtrl) == 0x548);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bDescriptionArea) == 0x54c);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bAlwaysShowUserTT) == 0x550);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bAlphabeticMode) == 0x554);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bVSDotNetLook) == 0x558);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bMarkModifiedProperties) == 0x55c);
static_assert(offsetof(CMFCPropertyGridCtrl, m_strTrue) == 0x560);
static_assert(offsetof(CMFCPropertyGridCtrl, m_strFalse) == 0x568);
static_assert(offsetof(CMFCPropertyGridCtrl, m_cListDelimeter) == 0x570);
static_assert(offsetof(CMFCPropertyGridCtrl, m_hFont) == 0x578);
static_assert(offsetof(CMFCPropertyGridCtrl, m_fontBold) == 0x580);
static_assert(offsetof(CMFCPropertyGridCtrl, m_rectList) == 0x590);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nDescrHeight) == 0x5a0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nDescrRows) == 0x5a4);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nTooltipsCount) == 0x5a8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nEditLeftMargin) == 0x5ac);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nBoldEditLeftMargin) == 0x5b0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nBorderSize) == 0x5b4);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nHeaderHeight) == 0x5b8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nRowHeight) == 0x5bc);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nLeftColumnWidth) == 0x5c0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nVertScrollOffset) == 0x5c4);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nVertScrollTotal) == 0x5c8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_nVertScrollPage) == 0x5cc);
static_assert(offsetof(CMFCPropertyGridCtrl, m_rectTrackHeader) == 0x5d0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_rectTrackDescr) == 0x5e0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bTracking) == 0x5f0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bTrackingDescr) == 0x5f4);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bFocused) == 0x5f8);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bControlBarColors) == 0x5fc);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bGroupNameFullWidth) == 0x600);
static_assert(offsetof(CMFCPropertyGridCtrl, m_bShowDragContext) == 0x604);
static_assert(offsetof(CMFCPropertyGridCtrl, m_lstProps) == 0x608);
static_assert(offsetof(CMFCPropertyGridCtrl, m_lstTerminalProps) == 0x640);
static_assert(offsetof(CMFCPropertyGridCtrl, m_pSel) == 0x678);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrGray) == 0x680);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrBackground) == 0x684);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrText) == 0x688);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrGroupBackground) == 0x68c);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrGroupText) == 0x690);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrDescriptionBackground) == 0x694);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrDescriptionText) == 0x698);
static_assert(offsetof(CMFCPropertyGridCtrl, m_clrLine) == 0x69c);
static_assert(offsetof(CMFCPropertyGridCtrl, m_brBackground) == 0x6a0);
static_assert(offsetof(CMFCPropertyGridCtrl, m_pAccProp) == 0x6b0);


//=============================================================================
// CMFCTasksPaneTask - Tasks pane task item
//=============================================================================
class CMFCTasksPanePropertyPage : public CObject {
public:
    CMFCTasksPanePropertyPage(const wchar_t* name, CMFCTasksPane* pane);
    ~CMFCTasksPanePropertyPage() override;
    virtual BOOL SetACCData(CWnd* parent, CAccessibilityData& data);
    CString m_strName;
    CMFCTasksPane* m_pTaskPane;
};
static_assert(sizeof(CMFCTasksPanePropertyPage) == 0x18);
static_assert(offsetof(CMFCTasksPanePropertyPage, m_strName) == 8);
static_assert(offsetof(CMFCTasksPanePropertyPage, m_pTaskPane) == 0x10);

class CMFCTasksPaneTask : public CObject {
    DECLARE_DYNAMIC(CMFCTasksPaneTask)
public:
    CMFCTasksPaneTask(UINT nID, const wchar_t* lpszLabel, int nIcon = -1, BOOL bIsSeparator = FALSE);
    virtual ~CMFCTasksPaneTask();
public: // Retail data layout (layout.py, MSVC x64).
    CMFCTasksPaneTaskGroup * m_pGroup; // 0x8
    CString m_strName; // 0x10
    CRect m_rect; // 0x18
    int m_nIcon; // 0x28
    int m_nWindowHeight; // 0x2c
    UINT m_uiCommandID; // 0x30
    DWORD_PTR m_dwUserData; // 0x38
    HWND m_hwndTask; // 0x40
    BOOL m_bAutoDestroyWindow; // 0x48
    BOOL m_bVisible; // 0x4c
    BOOL m_bEnabled; // 0x50
    BOOL m_bIsSeparator; // 0x54
    BOOL m_bIsBold; // 0x58
    COLORREF m_clrText; // 0x5c
    COLORREF m_clrTextHot; // 0x60
};
static_assert(sizeof(CMFCTasksPaneTask) == 0x68);
static_assert(offsetof(CMFCTasksPaneTask, m_pGroup) == 0x8);
static_assert(offsetof(CMFCTasksPaneTask, m_strName) == 0x10);
static_assert(offsetof(CMFCTasksPaneTask, m_rect) == 0x18);
static_assert(offsetof(CMFCTasksPaneTask, m_nIcon) == 0x28);
static_assert(offsetof(CMFCTasksPaneTask, m_nWindowHeight) == 0x2c);
static_assert(offsetof(CMFCTasksPaneTask, m_uiCommandID) == 0x30);
static_assert(offsetof(CMFCTasksPaneTask, m_dwUserData) == 0x38);
static_assert(offsetof(CMFCTasksPaneTask, m_hwndTask) == 0x40);
static_assert(offsetof(CMFCTasksPaneTask, m_bAutoDestroyWindow) == 0x48);
static_assert(offsetof(CMFCTasksPaneTask, m_bVisible) == 0x4c);
static_assert(offsetof(CMFCTasksPaneTask, m_bEnabled) == 0x50);
static_assert(offsetof(CMFCTasksPaneTask, m_bIsSeparator) == 0x54);
static_assert(offsetof(CMFCTasksPaneTask, m_bIsBold) == 0x58);
static_assert(offsetof(CMFCTasksPaneTask, m_clrText) == 0x5c);
static_assert(offsetof(CMFCTasksPaneTask, m_clrTextHot) == 0x60);


//=============================================================================
// CMFCTasksPane - Tasks pane control
//=============================================================================
class CMFCTasksPaneToolBar : public CMFCToolBar {
public:
    CMFCTasksPaneToolBar();
    ~CMFCTasksPaneToolBar() override;
    CMFCToolBarMenuButton * m_pBtnBack; // 0x1350
    CMFCToolBarMenuButton * m_pBtnForward; // 0x1358
};
static_assert(sizeof(CMFCTasksPaneToolBar) == 0x1360);
static_assert(offsetof(CMFCTasksPaneToolBar, m_pBtnBack) == 0x1350);
static_assert(offsetof(CMFCTasksPaneToolBar, m_pBtnForward) == 0x1358);

class CMFCTasksPane : public CDockablePane {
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
public: // Retail data layout (layout.py, MSVC x64).
    BOOL m_bCanCollapse; // 0x4e0
    BOOL m_bUseNavigationToolbar; // 0x4e4
    BOOL m_bHistoryMenuButtons; // 0x4e8
    BOOL m_bUseScrollButtons; // 0x4ec
    BOOL m_bAnimationEnabled; // 0x4f0
    BOOL m_bOffsetCustomControls; // 0x4f4
    BOOL m_bMenuBtnPressed; // 0x4f8
    BOOL m_bWrapTasks; // 0x4fc
    BOOL m_bWrapLabels; // 0x500
    int m_iActivePage; // 0x504
    int m_iScrollMode; // 0x508
    int m_iScrollBtnHeight; // 0x50c
    int m_nVertScrollOffset; // 0x510
    int m_nVertScrollTotal; // 0x514
    int m_nVertScrollPage; // 0x518
    int m_nRowHeight; // 0x51c
    int m_nAnimGroupExtraHeight; // 0x520
    int m_nVertMargin; // 0x524
    int m_nHorzMargin; // 0x528
    int m_nGroupVertOffset; // 0x52c
    int m_nGroupCaptionHeight; // 0x530
    int m_nGroupCaptionHorzOffset; // 0x534
    int m_nGroupCaptionVertOffset; // 0x538
    int m_nTasksHorzOffset; // 0x53c
    int m_nTasksIconHorzOffset; // 0x540
    int m_nTasksIconVertOffset; // 0x544
    int m_nMaxHistory; // 0x548
    UINT m_uiToolbarBmpRes; // 0x54c
    HFONT m_hFont; // 0x550
    CFont m_fontBold; // 0x558
    CFont m_fontBoldUnderline; // 0x568
    CFont m_fontUnderline; // 0x578
    CSize m_sizeIcon; // 0x588
    CSize m_sizeToolbarImage; // 0x590
    CSize m_sizeToolbarButton; // 0x598
    CSize m_sizeAnim; // 0x5a0
    CRect m_rectToolbar; // 0x5a8
    CRect m_rectScrollUp; // 0x5b8
    CRect m_rectScrollDn; // 0x5c8
    CRect m_rectTasks; // 0x5d8
    CMenu m_menuOther; // 0x5e8
    CMFCTasksPaneTask * m_pHotTask; // 0x5f8
    CMFCTasksPaneTask * m_pClickedTask; // 0x600
    CObList m_lstTasksPanes; // 0x608
    CObList m_lstTaskGroups; // 0x640
    CString m_strCaption; // 0x678
    CScrollBar m_wndScrollVert; // 0x680
    CImageList m_lstIcons; // 0x768
    CArray<int, int> m_arrHistoryStack; // 0x778
    CMFCTasksPaneTaskGroup * m_pHotGroupCaption; // 0x7a0
    CMFCTasksPaneTaskGroup * m_pClickedGroupCaption; // 0x7a8
    CMFCTasksPaneTaskGroup * m_pAnimatedGroup; // 0x7b0
    CMFCTasksPaneToolBar m_wndToolBar; // 0x7b8
};
static_assert(sizeof(CMFCTasksPane) == 0x1b18);
static_assert(offsetof(CMFCTasksPane, m_bCanCollapse) == 0x4e0);
static_assert(offsetof(CMFCTasksPane, m_bUseNavigationToolbar) == 0x4e4);
static_assert(offsetof(CMFCTasksPane, m_bHistoryMenuButtons) == 0x4e8);
static_assert(offsetof(CMFCTasksPane, m_bUseScrollButtons) == 0x4ec);
static_assert(offsetof(CMFCTasksPane, m_bAnimationEnabled) == 0x4f0);
static_assert(offsetof(CMFCTasksPane, m_bOffsetCustomControls) == 0x4f4);
static_assert(offsetof(CMFCTasksPane, m_bMenuBtnPressed) == 0x4f8);
static_assert(offsetof(CMFCTasksPane, m_bWrapTasks) == 0x4fc);
static_assert(offsetof(CMFCTasksPane, m_bWrapLabels) == 0x500);
static_assert(offsetof(CMFCTasksPane, m_iActivePage) == 0x504);
static_assert(offsetof(CMFCTasksPane, m_iScrollMode) == 0x508);
static_assert(offsetof(CMFCTasksPane, m_iScrollBtnHeight) == 0x50c);
static_assert(offsetof(CMFCTasksPane, m_nVertScrollOffset) == 0x510);
static_assert(offsetof(CMFCTasksPane, m_nVertScrollTotal) == 0x514);
static_assert(offsetof(CMFCTasksPane, m_nVertScrollPage) == 0x518);
static_assert(offsetof(CMFCTasksPane, m_nRowHeight) == 0x51c);
static_assert(offsetof(CMFCTasksPane, m_nAnimGroupExtraHeight) == 0x520);
static_assert(offsetof(CMFCTasksPane, m_nVertMargin) == 0x524);
static_assert(offsetof(CMFCTasksPane, m_nHorzMargin) == 0x528);
static_assert(offsetof(CMFCTasksPane, m_nGroupVertOffset) == 0x52c);
static_assert(offsetof(CMFCTasksPane, m_nGroupCaptionHeight) == 0x530);
static_assert(offsetof(CMFCTasksPane, m_nGroupCaptionHorzOffset) == 0x534);
static_assert(offsetof(CMFCTasksPane, m_nGroupCaptionVertOffset) == 0x538);
static_assert(offsetof(CMFCTasksPane, m_nTasksHorzOffset) == 0x53c);
static_assert(offsetof(CMFCTasksPane, m_nTasksIconHorzOffset) == 0x540);
static_assert(offsetof(CMFCTasksPane, m_nTasksIconVertOffset) == 0x544);
static_assert(offsetof(CMFCTasksPane, m_nMaxHistory) == 0x548);
static_assert(offsetof(CMFCTasksPane, m_uiToolbarBmpRes) == 0x54c);
static_assert(offsetof(CMFCTasksPane, m_hFont) == 0x550);
static_assert(offsetof(CMFCTasksPane, m_fontBold) == 0x558);
static_assert(offsetof(CMFCTasksPane, m_fontBoldUnderline) == 0x568);
static_assert(offsetof(CMFCTasksPane, m_fontUnderline) == 0x578);
static_assert(offsetof(CMFCTasksPane, m_sizeIcon) == 0x588);
static_assert(offsetof(CMFCTasksPane, m_sizeToolbarImage) == 0x590);
static_assert(offsetof(CMFCTasksPane, m_sizeToolbarButton) == 0x598);
static_assert(offsetof(CMFCTasksPane, m_sizeAnim) == 0x5a0);
static_assert(offsetof(CMFCTasksPane, m_rectToolbar) == 0x5a8);
static_assert(offsetof(CMFCTasksPane, m_rectScrollUp) == 0x5b8);
static_assert(offsetof(CMFCTasksPane, m_rectScrollDn) == 0x5c8);
static_assert(offsetof(CMFCTasksPane, m_rectTasks) == 0x5d8);
static_assert(offsetof(CMFCTasksPane, m_menuOther) == 0x5e8);
static_assert(offsetof(CMFCTasksPane, m_pHotTask) == 0x5f8);
static_assert(offsetof(CMFCTasksPane, m_pClickedTask) == 0x600);
static_assert(offsetof(CMFCTasksPane, m_lstTasksPanes) == 0x608);
static_assert(offsetof(CMFCTasksPane, m_lstTaskGroups) == 0x640);
static_assert(offsetof(CMFCTasksPane, m_strCaption) == 0x678);
static_assert(offsetof(CMFCTasksPane, m_wndScrollVert) == 0x680);
static_assert(offsetof(CMFCTasksPane, m_lstIcons) == 0x768);
static_assert(offsetof(CMFCTasksPane, m_arrHistoryStack) == 0x778);
static_assert(offsetof(CMFCTasksPane, m_pHotGroupCaption) == 0x7a0);
static_assert(offsetof(CMFCTasksPane, m_pClickedGroupCaption) == 0x7a8);
static_assert(offsetof(CMFCTasksPane, m_pAnimatedGroup) == 0x7b0);
static_assert(offsetof(CMFCTasksPane, m_wndToolBar) == 0x7b8);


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

public:
    explicit CTagManager(const wchar_t* lpszBuffer = nullptr);
    virtual ~CTagManager();

    void SetBuffer(const wchar_t* lpszBuffer);
    BOOL LoadFromFile(const wchar_t* lpszFileName);
    BOOL LoadFromResource(UINT uiResId, const wchar_t* lpszResType);
    BOOL LoadFromResource(const wchar_t* lpszResName, const wchar_t* lpszResType);
    BOOL ExcludeTag(const wchar_t* lpszTag, CString& strValue, BOOL bIsCharsList = FALSE);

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
public: // Retail data layout (layout.py, MSVC x64).
    CString m_strBuffer; // 0x8
};
static_assert(sizeof(CTagManager) == 0x10);
static_assert(offsetof(CTagManager, m_strBuffer) == 0x8);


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

class CShellManager : public CObject {
public:
    CShellManager();
    virtual ~CShellManager();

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
public: // Retail data layout (layout.py, MSVC x64).
    LPMALLOC m_pMalloc; // 0x8
    LPCTSTR m_lpszInitialPath; // 0x10
};
static_assert(sizeof(CShellManager) == 0x18);
static_assert(offsetof(CShellManager, m_pMalloc) == 0x8);
static_assert(offsetof(CShellManager, m_lpszInitialPath) == 0x10);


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

class CMFCDesktopAlertWndButton : public CMFCButton {
public: CMFCDesktopAlertWndButton();
    virtual ~CMFCDesktopAlertWndButton();
public: // Retail data layout (layout.py, MSVC x64).
    BOOL m_bIsCaptionButton; // 0xb20
    BOOL m_bIsCloseButton; // 0xb24
};
static_assert(sizeof(CMFCDesktopAlertWndButton) == 0xb28);
static_assert(offsetof(CMFCDesktopAlertWndButton, m_bIsCaptionButton) == 0xb20);
static_assert(offsetof(CMFCDesktopAlertWndButton, m_bIsCloseButton) == 0xb24);

class CMFCDesktopAlertWnd : public CWnd {
public: CMFCDesktopAlertWnd();
    virtual ~CMFCDesktopAlertWnd();
public: // Retail data layout (layout.py, MSVC x64).
    CWnd * m_pWndOwner; // 0xe8
    CPoint m_ptLastPos; // 0xf0
    CPoint m_ptStartMove; // 0xf8
    BOOL m_bMoving; // 0x100
    BOOL m_bIsActive; // 0x104
    BOOL m_bHasCloseButton; // 0x108
    BOOL m_bSmallCaption; // 0x10c
    UINT m_uiDlgResID; // 0x110
    int m_nAutoCloseTime; // 0x114
    int m_nBtnMarginVert; // 0x118
    int m_nBtnMarginHorz; // 0x11c
    BYTE m_nTransparency; // 0x120
    HMENU m_hMenu; // 0x128
    CMFCDesktopAlertDialog * m_pWndDlg; // 0x130
    CMFCDesktopAlertWndButton m_btnClose; // 0x138
    CMFCDesktopAlertWndButton m_btnMenu; // 0xc60
    int m_AnimationType; // 0x1788
    UINT m_AnimationSpeed; // 0x178c
    UINT m_nAnimationAlpha; // 0x1790
    BOOL m_bAnimationIsDone; // 0x1794
    BOOL m_bIsAnimRight; // 0x1798
    BOOL m_bIsAnimDown; // 0x179c
    BOOL m_bFadeOutAnimation; // 0x17a0
    int m_iFadePercent; // 0x17a4
    int m_iFadeStep; // 0x17a8
    int m_nAnimStepX; // 0x17ac
    int m_nAnimStepY; // 0x17b0
    CSize m_AnimSize; // 0x17b4
    CSize m_FinalSize; // 0x17bc
    CBitmap m_bmpScreenSrc; // 0x17c8
    CBitmap m_bmpScreenDst; // 0x17d8
    CBitmap m_bmpScreenTmp; // 0x17e8
    COLORREF * m_cFadeSrcBits; // 0x17f8
    COLORREF * m_cFadeDstBits; // 0x1800
    COLORREF * m_cFadeTmpBits; // 0x1808
};
static_assert(sizeof(CMFCDesktopAlertWnd) == 0x1810);
static_assert(offsetof(CMFCDesktopAlertWnd, m_pWndOwner) == 0xe8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_ptLastPos) == 0xf0);
static_assert(offsetof(CMFCDesktopAlertWnd, m_ptStartMove) == 0xf8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bMoving) == 0x100);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bIsActive) == 0x104);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bHasCloseButton) == 0x108);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bSmallCaption) == 0x10c);
static_assert(offsetof(CMFCDesktopAlertWnd, m_uiDlgResID) == 0x110);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nAutoCloseTime) == 0x114);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nBtnMarginVert) == 0x118);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nBtnMarginHorz) == 0x11c);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nTransparency) == 0x120);
static_assert(offsetof(CMFCDesktopAlertWnd, m_hMenu) == 0x128);
static_assert(offsetof(CMFCDesktopAlertWnd, m_pWndDlg) == 0x130);
static_assert(offsetof(CMFCDesktopAlertWnd, m_btnClose) == 0x138);
static_assert(offsetof(CMFCDesktopAlertWnd, m_btnMenu) == 0xc60);
static_assert(offsetof(CMFCDesktopAlertWnd, m_AnimationType) == 0x1788);
static_assert(offsetof(CMFCDesktopAlertWnd, m_AnimationSpeed) == 0x178c);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nAnimationAlpha) == 0x1790);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bAnimationIsDone) == 0x1794);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bIsAnimRight) == 0x1798);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bIsAnimDown) == 0x179c);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bFadeOutAnimation) == 0x17a0);
static_assert(offsetof(CMFCDesktopAlertWnd, m_iFadePercent) == 0x17a4);
static_assert(offsetof(CMFCDesktopAlertWnd, m_iFadeStep) == 0x17a8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nAnimStepX) == 0x17ac);
static_assert(offsetof(CMFCDesktopAlertWnd, m_nAnimStepY) == 0x17b0);
static_assert(offsetof(CMFCDesktopAlertWnd, m_AnimSize) == 0x17b4);
static_assert(offsetof(CMFCDesktopAlertWnd, m_FinalSize) == 0x17bc);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bmpScreenSrc) == 0x17c8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bmpScreenDst) == 0x17d8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bmpScreenTmp) == 0x17e8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_cFadeSrcBits) == 0x17f8);
static_assert(offsetof(CMFCDesktopAlertWnd, m_cFadeDstBits) == 0x1800);
static_assert(offsetof(CMFCDesktopAlertWnd, m_cFadeTmpBits) == 0x1808);

class CMFCStatusBar : public CPane {
    DECLARE_DYNAMIC(CMFCStatusBar)
public: CMFCStatusBar(); virtual ~CMFCStatusBar(); void EnablePaneProgressBar(int nIndex, long nTotal, int nMax, unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText); long GetPaneProgress(int nIndex) const; void SetPaneProgress(int nIndex, long nProgress, int bRedraw);
public: // Retail data layout (layout.py, MSVC x64).
    HFONT m_hFont; // 0x3f8
    int m_cxSizeBox; // 0x400
    CRect m_rectSizeBox; // 0x404
    BOOL m_bPaneDoubleClick; // 0x414
    BOOL m_bDrawExtendedArea; // 0x418
};
static_assert(sizeof(CMFCStatusBar) == 0x420);
static_assert(offsetof(CMFCStatusBar, m_hFont) == 0x3f8);
static_assert(offsetof(CMFCStatusBar, m_cxSizeBox) == 0x400);
static_assert(offsetof(CMFCStatusBar, m_rectSizeBox) == 0x404);
static_assert(offsetof(CMFCStatusBar, m_bPaneDoubleClick) == 0x414);
static_assert(offsetof(CMFCStatusBar, m_bDrawExtendedArea) == 0x418);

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
    unsigned char m_beforeStringCount[0x18 - sizeof(CStringList)]{};
    INT_PTR m_nativeStringCount = 0;
    unsigned char m_afterStringCount[0x18]{};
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
class CMFCTasksPaneTaskGroup : public CObject { DECLARE_DYNAMIC(CMFCTasksPaneTaskGroup) public: CMFCTasksPaneTaskGroup(); virtual ~CMFCTasksPaneTaskGroup();
public: // Retail data layout (layout.py, MSVC x64).
    CMFCTasksPanePropertyPage * m_pPage; // 0x8
    CString m_strName; // 0x10
    CObList m_lstTasks; // 0x18
    BOOL m_bIsBottom; // 0x50
    BOOL m_bIsSpecial; // 0x54
    BOOL m_bIsCollapsed; // 0x58
    CRect m_rect; // 0x5c
    CRect m_rectGroup; // 0x6c
    CSize m_sizeIcon; // 0x7c
    HICON m_hIcon; // 0x88
    COLORREF m_clrText; // 0x90
    COLORREF m_clrTextHot; // 0x94
};
static_assert(sizeof(CMFCTasksPaneTaskGroup) == 0x98);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_pPage) == 0x8);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_strName) == 0x10);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_lstTasks) == 0x18);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_bIsBottom) == 0x50);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_bIsSpecial) == 0x54);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_bIsCollapsed) == 0x58);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_rect) == 0x5c);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_rectGroup) == 0x6c);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_sizeIcon) == 0x7c);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_hIcon) == 0x88);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_clrText) == 0x90);
static_assert(offsetof(CMFCTasksPaneTaskGroup, m_clrTextHot) == 0x94);


//=============================================================================
// Visual Studio list box wrappers
//=============================================================================
class CVSListBoxBase : public CStatic {
    DECLARE_DYNAMIC(CVSListBoxBase)
public:
    CVSListBoxBase();
    virtual ~CVSListBoxBase();
public: // Retail data layout (layout.py, MSVC x64).
    CList<class CMFCButton *, class CMFCButton *> m_lstButtons; // 0xe8
    CList<unsigned long, unsigned long> m_lstKeyAccell; // 0x120
    alignas(8) unsigned char m_mapButtonIDs[0x38]; // class CMap<int, int, unsigned int, unsigned int>, unmodelled storage // 0x158
    UINT m_uiStandardBtns; // 0x190
    BOOL m_bNewItem; // 0x194
    BOOL m_bIsActualDelete; // 0x198
    BOOL m_bBrowseButton; // 0x19c
    BOOL m_bGrayDisabledButtons; // 0x1a0
    BOOL m_bDefaultCaption; // 0x1a4
    CSize m_sizeButton; // 0x1a8
    CRect m_rectCaption; // 0x1b0
    CFont m_font; // 0x1c0
    CString m_strCaption; // 0x1d0
};
static_assert(sizeof(CVSListBoxBase) == 0x1d8);
static_assert(offsetof(CVSListBoxBase, m_lstButtons) == 0xe8);
static_assert(offsetof(CVSListBoxBase, m_lstKeyAccell) == 0x120);
static_assert(offsetof(CVSListBoxBase, m_mapButtonIDs) == 0x158);
static_assert(offsetof(CVSListBoxBase, m_uiStandardBtns) == 0x190);
static_assert(offsetof(CVSListBoxBase, m_bNewItem) == 0x194);
static_assert(offsetof(CVSListBoxBase, m_bIsActualDelete) == 0x198);
static_assert(offsetof(CVSListBoxBase, m_bBrowseButton) == 0x19c);
static_assert(offsetof(CVSListBoxBase, m_bGrayDisabledButtons) == 0x1a0);
static_assert(offsetof(CVSListBoxBase, m_bDefaultCaption) == 0x1a4);
static_assert(offsetof(CVSListBoxBase, m_sizeButton) == 0x1a8);
static_assert(offsetof(CVSListBoxBase, m_rectCaption) == 0x1b0);
static_assert(offsetof(CVSListBoxBase, m_font) == 0x1c0);
static_assert(offsetof(CVSListBoxBase, m_strCaption) == 0x1d0);


class CMFCEditBrowseCtrl : public CEdit {
    DECLARE_DYNAMIC(CMFCEditBrowseCtrl)
public:
    CMFCEditBrowseCtrl();
    ~CMFCEditBrowseCtrl() override;
    int m_nBrowseButtonWidth; // 0xe8
    BOOL m_bIsButtonPressed; // 0xec
    BOOL m_bIsButtonHighlighted; // 0xf0
    BOOL m_bIsButtonCaptured; // 0xf4
    BOOL m_bDefaultImage; // 0xf8
    CRect m_rectBtn; // 0xfc
    CSize m_sizeImage; // 0x10c
    CString m_strDefFileExt; // 0x118
    CString m_strFileFilter; // 0x120
    DWORD m_dwFileDialogFlags; // 0x128
    CString m_strBrowseFolderTitle; // 0x130
    UINT m_ulBrowseFolderFlags; // 0x138
    int m_Mode; // 0x13c
    CImageList m_ImageBrowse; // 0x140
};
static_assert(sizeof(CMFCEditBrowseCtrl) == 0x150);
static_assert(offsetof(CMFCEditBrowseCtrl, m_nBrowseButtonWidth) == 0xe8);
static_assert(offsetof(CMFCEditBrowseCtrl, m_bIsButtonPressed) == 0xec);
static_assert(offsetof(CMFCEditBrowseCtrl, m_bIsButtonHighlighted) == 0xf0);
static_assert(offsetof(CMFCEditBrowseCtrl, m_bIsButtonCaptured) == 0xf4);
static_assert(offsetof(CMFCEditBrowseCtrl, m_bDefaultImage) == 0xf8);
static_assert(offsetof(CMFCEditBrowseCtrl, m_rectBtn) == 0xfc);
static_assert(offsetof(CMFCEditBrowseCtrl, m_sizeImage) == 0x10c);
static_assert(offsetof(CMFCEditBrowseCtrl, m_strDefFileExt) == 0x118);
static_assert(offsetof(CMFCEditBrowseCtrl, m_strFileFilter) == 0x120);
static_assert(offsetof(CMFCEditBrowseCtrl, m_dwFileDialogFlags) == 0x128);
static_assert(offsetof(CMFCEditBrowseCtrl, m_strBrowseFolderTitle) == 0x130);
static_assert(offsetof(CMFCEditBrowseCtrl, m_ulBrowseFolderFlags) == 0x138);
static_assert(offsetof(CMFCEditBrowseCtrl, m_Mode) == 0x13c);
static_assert(offsetof(CMFCEditBrowseCtrl, m_ImageBrowse) == 0x140);

class CVSListBoxEditCtrl : public CMFCEditBrowseCtrl {
    DECLARE_DYNAMIC(CVSListBoxEditCtrl)
public:
    CVSListBoxEditCtrl();
    virtual ~CVSListBoxEditCtrl();
public: // Retail data layout (layout.py, MSVC x64).
    BOOL m_bLocked; // 0x150
    CVSListBoxBase * m_pParentList; // 0x158
};
static_assert(sizeof(CVSListBoxEditCtrl) == 0x160);
static_assert(offsetof(CVSListBoxEditCtrl, m_bLocked) == 0x150);
static_assert(offsetof(CVSListBoxEditCtrl, m_pParentList) == 0x158);


class CVSListBox : public CVSListBoxBase {
    DECLARE_DYNAMIC(CVSListBox)
public:
    CVSListBox();
    virtual ~CVSListBox();

    virtual int AddItem(const CString& strText, uintptr_t dwData = 0, int nIndex = -1);
    virtual int RemoveItem(int nIndex);
    virtual int GetCount() const;
    virtual int GetSelItem() const;
    virtual int SelectItem(int nIndex);
    virtual int EditItem(int nIndex);
    virtual uintptr_t GetItemData(int nIndex) const;
    virtual void SetItemData(int nIndex, uintptr_t dwData);
    virtual CString GetItemText(int nIndex) const;
    virtual void SetItemText(int nIndex, const CString& strText);
public: // Retail data layout (layout.py, MSVC x64).
    CListCtrl * m_pWndList; // 0x1d8
    CPoint m_ptClick; // 0x1e0
    CVSListBoxEditCtrl m_wndEdit; // 0x1e8
};
static_assert(sizeof(CVSListBox) == 0x348);
static_assert(offsetof(CVSListBox, m_pWndList) == 0x1d8);
static_assert(offsetof(CVSListBox, m_ptClick) == 0x1e0);
static_assert(offsetof(CVSListBox, m_wndEdit) == 0x1e8);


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
