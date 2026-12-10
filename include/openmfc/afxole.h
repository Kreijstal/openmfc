// OpenMFC OLE/COM Classes
// ABI-compatible declarations for mfc140u.dll OLE exports
#pragma once

#ifndef OPENMFC_AFXOLE_H
#define OPENMFC_AFXOLE_H

#include "afxwin.h"
#include "afxdisp.h"
#include <objbase.h>
#include <oleauto.h>
#include <oleidl.h>
#include <ocidl.h>
#include <docobj.h>
#include <urlmon.h>
#include <oledlg.h>
#include <cstring>

// MinGW compat: DROPEFFECT is used in OLE but sometimes missing from headers
#ifndef DROPEFFECT
typedef DWORD DROPEFFECT;
#endif

// MFC-specific OLE types
typedef DWORD OLE_STATUS;
typedef DWORD OLE_CLOSE;
typedef DWORD OLE_NOTIFICATION;

// OLE item state constants
#ifndef OLE_EMPTY
#define OLE_EMPTY 0
#define OLE_LOADED 1
#define OLE_RUNNING 2
#define OLE_ACTIVE 3
#define OLE_OPEN 4
#define OLE_CHANGED 5
#endif

// AFX_IDW_RESIZE_BAR constant
#ifndef AFX_IDW_RESIZE_BAR
#define AFX_IDW_RESIZE_BAR 0xE803
#endif

//=============================================================================
// Forward declarations and base classes
//=============================================================================
class CPropExchange;
class CArchive;
class CView;

// POSITION typedef (used by MFC collection iteration)
typedef void* POSITION;

// OLE application type constants
#ifndef OLE_APPTYPE
typedef DWORD OLE_APPTYPE;
#endif
#ifndef OAT_INPLACE_SERVER
#define OAT_INPLACE_SERVER 0
#define OAT_SERVER 1
#define OAT_CONTAINER 2
#define OAT_DISPATCH_OBJECT 3
#define OAT_DOC_OBJECT_SERVER 4
#endif

struct AFX_SIZEPARENTPARAMS;

class CControlBar : public CWnd {
    DECLARE_DYNAMIC(CControlBar)
public:
    CControlBar();
    virtual ~CControlBar();
    BOOL DestroyWindow() override;
    void PostNcDestroy() override;
    BOOL PreCreateWindow(CREATESTRUCTW& create) override;
    BOOL PreTranslateMessage(MSG* message) override;
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);
    DWORD GetBarStyle() const { return m_dwStyle; }
    void SetBarStyle(DWORD style);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();

    // Release x64 slots 91–107. The two status-text overloads have distinct slots.
    virtual CSize CalcFixedLayout(BOOL stretch, BOOL horizontal);
    virtual CSize CalcDynamicLayout(int length, DWORD mode);
    virtual void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler);
    virtual void CalcInsideRect(CRect& rect, BOOL horizontal) const;
    virtual void DoPaint(CDC* dc);
    virtual void DrawBorders(CDC* dc, CRect& rect);
    virtual void DrawGripper(CDC* dc, const CRect& rect);
    virtual void DrawNCGripper(CDC* dc, const CRect& rect);
    virtual BOOL DrawThemedGripper(CDC* dc, const CRect& rect, BOOL nonClient);
    virtual BOOL DrawNonThemedGripper(CDC* dc, const CRect& rect);
    virtual void DelayShow(BOOL show);
    virtual BOOL IsVisible() const;
    virtual DWORD RecalcDelayShow(AFX_SIZEPARENTPARAMS* layout);
    virtual BOOL IsDockBar() const;
    virtual void OnBarStyleChange(DWORD oldStyle, DWORD newStyle);
    virtual BOOL SetStatusText(INT_PTR hit);
    virtual BOOL SetStatusText(int hit);

protected:
    const AFX_MSGMAP* GetMessageMap() const override;
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    LRESULT OnSizeParent(WPARAM, LPARAM);
    LRESULT OnIdleUpdateCmdUI(WPARAM, LPARAM);

public:
    // Faithful MSVC mfc140u CControlBar layout (size 328; members begin where
    // CWnd ends @232). Real MFC keeps these here, so the bar subclasses inherit
    // them instead of re-declaring (which is what made CToolBar/CStatusBar
    // oversized). m_pData is void* in retail; declared UINT* here (same 8-byte
    // pointer at the same offset) so CStatusBar's pane code indexes it directly.
    void* m_pInPlaceOwner;     // 232
    BOOL  m_bAutoDelete;       // 240
    int   m_cxLeftBorder;      // 244
    int   m_cxRightBorder;     // 248
    int   m_cyTopBorder;       // 252
    int   m_cyBottomBorder;    // 256
    int   m_cxDefaultGap;      // 260
    int   m_nMRUWidth;         // 264
    int   m_nCount;            // 268
    UINT* m_pData;             // 272
    HANDLE m_hReBarTheme;      // 280
    int   m_nStateFlags;       // 288
    DWORD m_dwStyle;           // 292
    DWORD m_dwDockStyle;       // 296
    CWnd* m_pDockSite;         // 304
    void* m_pDockBar;          // 312
    void* m_pDockContext;      // 320
};

// AFX_IDW_* and CBRS_* constants (must be before CToolBar/CStatusBar usage)
#ifndef AFX_IDW_TOOLBAR
#define AFX_IDW_TOOLBAR 0xE800
#endif
#ifndef AFX_IDW_STATUS_BAR
#define AFX_IDW_STATUS_BAR 0xE801
#endif
#ifndef AFX_IDW_DIALOGBAR
#define AFX_IDW_DIALOGBAR 0xE802
#endif
#ifndef CBRS_TOP
#define CBRS_ALIGN_LEFT 0x1000L
#define CBRS_ALIGN_TOP 0x2000L
#define CBRS_ALIGN_RIGHT 0x4000L
#define CBRS_ALIGN_BOTTOM 0x8000L
#define CBRS_ALIGN_ANY 0xf000L
#define CBRS_BORDER_LEFT 0x0100L
#define CBRS_BORDER_TOP 0x0200L
#define CBRS_BORDER_RIGHT 0x0400L
#define CBRS_BORDER_BOTTOM 0x0800L
#define CBRS_BORDER_ANY 0x0f00L
#define CBRS_FLOATING 0x0001L
#define CBRS_SIZE_FIXED 0x0002L
#define CBRS_SIZE_DYNAMIC 0x0004L
#define CBRS_HIDE_INPLACE 0x0008L
#define CBRS_TOOLTIPS 0x0010L
#define CBRS_FLYBY 0x0020L
#define CBRS_FLOAT_MULTI 0x0040L
#define CBRS_BORDER_3D 0x0080L
#define CBRS_GRIPPER 0x00400000L
#define CBRS_ALL 0x0040ffffL
#define CBRS_ORIENT_HORZ (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM)
#define CBRS_ORIENT_VERT (CBRS_ALIGN_LEFT | CBRS_ALIGN_RIGHT)
#define CBRS_ORIENT_ANY (CBRS_ORIENT_HORZ | CBRS_ORIENT_VERT)
#define CBRS_NOALIGN 0L
#define CBRS_TOP (CBRS_ALIGN_TOP | CBRS_BORDER_BOTTOM)
#define CBRS_BOTTOM (CBRS_ALIGN_BOTTOM | CBRS_BORDER_TOP)
#define CBRS_LEFT (CBRS_ALIGN_LEFT | CBRS_BORDER_RIGHT)
#define CBRS_RIGHT (CBRS_ALIGN_RIGHT | CBRS_BORDER_LEFT)
#endif

//=============================================================================
// CToolTipCtrl - Tooltip control (must be before CToolBar)
//=============================================================================
class CToolTipCtrl : public CWnd {
public:
    CToolTipCtrl() {}
    virtual ~CToolTipCtrl() {}
    static CRuntimeClass* GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override { return GetThisClass(); }
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = 0);
    BOOL AddTool(CWnd* pWnd, const wchar_t* pszText, LPCRECT lpRectTool = nullptr, UINT_PTR nIDTool = 0);
    void UpdateTipText(const wchar_t* pszText, CWnd* pWnd, UINT_PTR nIDTool = 0);
    void Activate(BOOL bActivate = TRUE);
    void SetMaxTipWidth(int iWidth);
    int GetText(CWnd* pWnd, UINT_PTR nIDTool, wchar_t* pszText, int cchMax) const;
    char _tooltip_padding[56];
};

//=============================================================================
// CToolBar - Toolbar Control Bar
//=============================================================================
class CToolBar : public CControlBar {
    DECLARE_DYNAMIC(CToolBar)
public:
    CToolBar();
    virtual ~CToolBar();

    // Creation
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP,
                        UINT nID = AFX_IDW_TOOLBAR);
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwCtrlStyle = TBSTYLE_FLAT,
                          DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP,
                          CRect rcBorders = CRect(0, 0, 0, 0),
                          UINT nID = AFX_IDW_TOOLBAR);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();

    // Loading
    BOOL LoadToolBar(UINT nIDResource);
    BOOL LoadToolBar(const wchar_t* lpszResourceName);
    BOOL LoadBitmap(UINT nIDResource);
    BOOL LoadBitmap(const wchar_t* lpszResourceName);

    // Button management
    BOOL SetButtons(const UINT* lpIDArray, int nIDCount);
    BOOL SetButtonInfo(int nIndex, UINT nID, UINT nStyle, int iImage);
    void GetButtonInfo(int nIndex, UINT& nID, UINT& nStyle, int& iImage) const;
    int CommandToIndex(UINT nIDFind) const;
    UINT GetItemID(int nIndex) const;
    INT_PTR OnToolHitTest(CPoint point, TOOLINFOW* info) const override;
    virtual void GetItemRect(int nIndex, LPRECT lpRect) const;
    int GetButtonCount() const { return m_nCount; }

    // Sizing
    void SetSizes(SIZE sizeButton, SIZE sizeImage);
    CSize GetButtonSize() const;
    SIZE GetToolBarCtrlSize() const;
    void SetHeight(int cyHeight);
    int GetHeight() const;

    // Appearance
    void SetButtonStyle(int nIndex, UINT nStyle);
    UINT GetButtonStyle(int nIndex) const;
    BOOL SetButtonText(int nIndex, const wchar_t* lpszText);
    CString GetButtonText(int nIndex) const;
    void GetButtonText(int nIndex, CString& rString) const;
    BOOL SetBitmap(HBITMAP hbmImageWell);

    // Tooltip support
    void SetToolTips(CToolTipCtrl* pToolTip);
    CToolTipCtrl* GetToolTips() const;

    // Docking support
    void EnableDocking(DWORD dwDockStyle);
    void DockControlBar(UINT nBarID, DWORD dwFlags = 0);

    // State
    BOOL IsFloating() const;
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    CSize CalcDynamicLayout(int length, DWORD mode) override;
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) override;
    void OnBarStyleChange(DWORD oldStyle, DWORD newStyle) override;

    // Internal access
    HWND GetToolBarCtrl() const { return m_hWnd; }

    // Toolbar buttons structure
    struct TBBUTTON {
        int iBitmap;
        int idCommand;
        BYTE fsState;
        BYTE fsStyle;
        DWORD_PTR dwData;
        INT_PTR iString;
    };

protected:
    const AFX_MSGMAP* GetMessageMap() const override;
    LRESULT OnNcCreateMessage(WPARAM, LPARAM);
    LRESULT OnSetBitmapSize(WPARAM, LPARAM);
    LRESULT OnSetButtonSize(WPARAM, LPARAM);
    void OnPaint();
    void OnNcPaint();
    void OnSysColorChange();

public:
    // CToolBar-specific members (size 384; begin where CControlBar ends @328).
    // m_nCount and the docking members are inherited from CControlBar now.
    HANDLE  m_hRsrcImageWell;        // 328
    HANDLE  m_hInstImageWell;        // 336
    HBITMAP m_hbmImageWell;          // 344
    BOOL    m_bDelayedButtonLayout;  // 352
    SIZE    m_sizeImage;             // 356
    SIZE    m_sizeButton;            // 364
    void*   m_pStringMap;            // 376
};

//=============================================================================
// CStatusBar - Status Bar Control Bar
//=============================================================================
class CStatusBar : public CControlBar {
    DECLARE_DYNAMIC(CStatusBar)
public:
    CStatusBar();
    virtual ~CStatusBar();

    // Creation
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_BOTTOM,
                        UINT nID = AFX_IDW_STATUS_BAR);
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD controlStyle = 0,
                          DWORD style = WS_CHILD | WS_VISIBLE | CBRS_BOTTOM,
                          UINT id = AFX_IDW_STATUS_BAR);
    virtual void DrawItem(DRAWITEMSTRUCT* item);

    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    void CalcInsideRect(CRect& rect, BOOL horizontal) const override;
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) override;
    void OnBarStyleChange(DWORD oldStyle, DWORD newStyle) override;

    // Pane management
    BOOL SetIndicators(const UINT* lpIDArray, int nIDCount);
    BOOL SetPaneInfo(int nIndex, UINT nID, UINT nStyle, int cxWidth);
    void GetPaneInfo(int nIndex, UINT& nID, UINT& nStyle, int& cxWidth) const;
    int CommandToIndex(UINT nIDFind) const;
    UINT GetItemID(int nIndex) const;
    void GetItemRect(int nIndex, LPRECT lpRect) const;
    int GetCount() const { return m_nCount; }

    // Text and appearance
    BOOL SetPaneText(int nIndex, const wchar_t* lpszNewText, BOOL bUpdate = TRUE);
    CString GetPaneText(int nIndex) const;
    void GetPaneText(int nIndex, CString& rString) const;
    void SetPaneStyle(int nIndex, UINT nStyle);
    UINT GetPaneStyle(int nIndex) const;

    // Sizing
    CSize GetPaneSize(int nIndex) const;
    CSize GetBorders() const;

    // Tooltip
    void SetToolTips(CToolTipCtrl* pToolTip);
    CToolTipCtrl* GetToolTips() const;

    // Docking
    void EnableDocking(DWORD dwDockStyle);
    BOOL IsSimple() const;

protected:
    BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* result) override;

public:
    // CStatusBar adds only m_nMinHeight (size 336; begins where CControlBar
    // ends @328). m_nCount/m_pData/m_cxLeftBorder/m_cxRightBorder are inherited
    // from CControlBar now.
    int m_nMinHeight;            // 328
};

//=============================================================================
// CDialogBar - Dialog-based Control Bar
//=============================================================================
class CDialogBar : public CControlBar {
    DECLARE_DYNAMIC(CDialogBar)
public:
    CDialogBar();
    virtual ~CDialogBar();

    // Creation
    virtual BOOL Create(CWnd* pParentWnd, const wchar_t* lpszTemplateName,
                        UINT nStyle, UINT nID = AFX_IDW_DIALOGBAR);
    virtual BOOL Create(CWnd* pParentWnd, UINT nIDTemplate, UINT nStyle,
                        UINT nID = AFX_IDW_DIALOGBAR);

    // Dialog data
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) override;
    BOOL SetOccDialogInfo(_AFX_OCC_DIALOG_INFO* dialogInfo) override;
    CSize m_sizeDefault;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    LRESULT HandleInitDialog(WPARAM wParam, LPARAM lParam);

protected:
    const AFX_MSGMAP* GetMessageMap() const override;
    _AFX_OCC_DIALOG_INFO* m_pOccDialogInfo;
    const wchar_t* m_lpszTemplateName;
};

//=============================================================================
// CSplitterWnd - Splitter Window
//=============================================================================
#ifndef AFX_IDW_PANE_FIRST
#define AFX_IDW_PANE_FIRST 0xE900
#endif

class CSplitterWnd : public CWnd {
    DECLARE_DYNAMIC(CSplitterWnd)
public:
    CSplitterWnd();
    virtual ~CSplitterWnd();
    const AFX_MSGMAP* GetMessageMap() const override;
    static const AFX_MSGMAP* GetThisMessageMap();
    enum ESplitType {splitBox,splitBar,splitIntersection,splitBorder};
    struct CRowColInfo {int nMinSize,nIdealSize,nCurSize;};
    // Native release-x64 virtual slots 91..119.
    virtual BOOL Create(CWnd*,int,int,SIZE,CCreateContext* = nullptr,DWORD = WS_CHILD|WS_VISIBLE,UINT = AFX_IDW_PANE_FIRST);
    virtual BOOL CreateStatic(CWnd*,int,int,DWORD = WS_CHILD|WS_VISIBLE,UINT = AFX_IDW_PANE_FIRST);
    virtual BOOL CreateView(int,int,CRuntimeClass*,SIZE,CCreateContext* = nullptr);
    virtual void RecalcLayout();
    virtual void OnDrawSplitter(CDC*,ESplitType,const CRect&);
    virtual void OnInvertTracker(const CRect&);
    virtual void OnDraw(CDC*);
    virtual BOOL CreateScrollBarCtrl(DWORD,UINT);
    virtual void DeleteView(int,int);
    virtual BOOL SplitRow(int);
    virtual BOOL SplitColumn(int);
    virtual void DeleteRow(int);
    virtual void DeleteColumn(int);
    virtual CWnd* GetActivePane(int* = nullptr,int* = nullptr);
    virtual void SetActivePane(int,int,CWnd* = nullptr);
    virtual BOOL CanActivateNext(BOOL = FALSE);
    virtual void ActivateNext(BOOL = FALSE);
    virtual BOOL DoKeyboardSplit();
    BOOL IsChildPane(CWnd*,int* = nullptr,int* = nullptr);
    int IdFromRowCol(int,int) const;
    virtual BOOL DoScroll(CView*,UINT,BOOL = TRUE);
    virtual BOOL DoScrollBy(CView*,CSize,BOOL = TRUE);
    virtual int HitTest(CPoint) const;
    virtual void GetInsideRect(CRect&) const;
    virtual void GetHitRect(int,CRect&);
    virtual void TrackRowSize(int,int);
    virtual void TrackColumnSize(int,int);
    virtual void DrawAllSplitBars(CDC*,int,int);
    virtual void SetSplitCursor(int);
    virtual void StartTracking(int);
    virtual void StopTracking(BOOL);
    BOOL OnCommand(WPARAM,LPARAM) override;
    BOOL OnNotify(WPARAM,LPARAM,LRESULT*) override;
    CWnd* GetPane(int,int) const;
    int GetRowCount() const {return m_nRows;}
    int GetColumnCount() const {return m_nCols;}
    void GetRowInfo(int,int&,int&) const;
    void SetRowInfo(int,int,int);
    void GetColumnInfo(int,int&,int&) const;
    void SetColumnInfo(int,int,int);

    CRuntimeClass* m_pDynamicViewClass;
    int m_nMaxRows,m_nMaxCols;
    int m_cxSplitter,m_cySplitter,m_cxBorderShare,m_cyBorderShare;
    int m_cxSplitterGap,m_cySplitterGap,m_cxBorder,m_cyBorder;
    int m_nRows,m_nCols;
    BOOL m_bHasHScroll,m_bHasVScroll;
    CRowColInfo* m_pColInfo;
    CRowColInfo* m_pRowInfo;
    BOOL m_bTracking,m_bTracking2;
    CPoint m_ptTrackOffset;
    CRect m_rectLimit,m_rectTracker,m_rectTracker2;
    int m_htTrack;
};
static_assert(sizeof(CSplitterWnd)==0x180,"native splitter size");
static_assert(offsetof(CSplitterWnd,m_pDynamicViewClass)==0xe8,"native dynamic view class");
static_assert(offsetof(CSplitterWnd,m_nRows)==0x118,"native splitter row count");
static_assert(offsetof(CSplitterWnd,m_pColInfo)==0x128,"native splitter column data");
static_assert(offsetof(CSplitterWnd,m_pRowInfo)==0x130,"native splitter row data");
static_assert(offsetof(CSplitterWnd,m_bTracking)==0x138,"native splitter tracking state");
static_assert(offsetof(CSplitterWnd,m_htTrack)==0x178,"native splitter tracking hit");

//=============================================================================
// CTaskDialog - Vista+ Task Dialog
//=============================================================================
class CTaskDialog : public CObject {
public:
    DECLARE_DYNAMIC(CTaskDialog)
    // Button IDs
    enum {
        TDCBF_OK_BUTTON = 0x0001,
        TDCBF_YES_BUTTON = 0x0002,
        TDCBF_NO_BUTTON = 0x0004,
        TDCBF_CANCEL_BUTTON = 0x0008,
        TDCBF_RETRY_BUTTON = 0x0010,
        TDCBF_CLOSE_BUTTON = 0x0020
    };

    CTaskDialog(const wchar_t* pszContent, const wchar_t* pszMainInstruction,
                const wchar_t* pszWindowTitle, int nCommonButtons = TDCBF_OK_BUTTON,
                int nTaskDialogOptions = 0);
    CTaskDialog(const CString& strContent, const CString& strMainInstruction,
                const CString& strWindowTitle, int nCommonButtons = TDCBF_OK_BUTTON,
                int nTaskDialogOptions = 0, const CString& strFooter = CString());
    CTaskDialog(const CString& strContent, const CString& strMainInstruction,
                const CString& strWindowTitle, int nCommonButtons, int nTaskDialogOptions,
                int, int, const CString& strFooter);
    virtual ~CTaskDialog();

    // Configuration
    void SetDialogWidth(int nWidth = 0);
    void SetMainIcon(HICON hMainIcon);
    void SetMainIcon(const wchar_t* pszMainIcon);
    void SetMainIcon(UINT nMainIconID);
    void SetFooterIcon(HICON hFooterIcon);
    void SetFooterIcon(const wchar_t* pszFooterIcon);
    void SetFooterText(const wchar_t* pszFooterText);
    void SetFooterText(const CString& strFooterText);
    void SetVerificationCheckboxText(const wchar_t* pszText);
    void SetVerificationCheckboxText(const CString& strText);
    void SetExpandedInformation(const wchar_t* pszText);
    void SetExpandedControlText(const wchar_t* pszText);
    void SetCollapsedControlText(const wchar_t* pszText);
    void SetProgressBarRange(int nMin, int nMax);
    void SetProgressBarPosition(int nPos);
    void SetProgressBarMarquee(BOOL bMarquee = TRUE, int nSpeed = 0);

    // Adding controls
    HRESULT AddCommandControl(int nCommandID, const wchar_t* pszLabel);
    void AddCommandControl(int nCommandID, const CString& strLabel, int nReserved0 = 1, int nReserved1 = 0);
    HRESULT AddRadioButton(int nRadioButtonID, const wchar_t* pszLabel);
    void AddRadioButton(int nRadioButtonID, const CString& strLabel, int nReserved = 1);
    HRESULT AddPushButton(int nButtonID, const wchar_t* pszLabel);

    // Display
    int DoModal(HWND hWndParent = nullptr);
    BOOL GetVerificationCheckboxState() const { return m_bVerified; }
    int GetSelectedCommandControlID() const { return m_nButtonId; }
    int GetSelectedRadioButtonID() const { return m_nRadioId; }
    BOOL IsExpanded() const { return (m_nFlags & TDF_EXPANDED_BY_DEFAULT) != 0; }
    void SetOptions(int nTaskDialogOptions);
    int GetOptions() const;
    static BOOL IsSupported();

public:
    HWND m_hWnd;
    int m_nCommonButton;
    int m_nButtonDisabled;
    int m_nButtonElevation;
    int m_nFlags;
    int m_nWidth;
    int m_nDefaultCommandControl;
    int m_nDefaultRadioButton;
    union CTaskDialogIcon { HICON hIcon; PCWSTR pszIcon; };
    CTaskDialogIcon m_mainIcon;
    CTaskDialogIcon m_footerIcon;
    struct _CTaskDialogButton {
        int nId;
        CString strCaption;
        BYTE cState;
        _CTaskDialogButton(int id=0, const CString& caption=CString(), BYTE state=0)
            : nId(id), strCaption(caption), cState(state) {}
    };
    using CTaskDialogButtonArray = CArray<_CTaskDialogButton>;
    CTaskDialogButtonArray m_aButtons;
    CTaskDialogButtonArray m_aRadioButtons;
    CString m_strContent;
    CString m_strMainInstruction;
    CString m_strTitle;
    CString m_strFooter;
    CString m_strVerification;
    CString m_strInformation;
    CString m_strExpand;
    CString m_strCollapse;
    int m_nProgressRangeMin;
    int m_nProgressRangeMax;
    int m_nProgressState;
    int m_nProgressPos;
    BOOL m_bVerified;
    int m_nRadioId;
    int m_nButtonId;
};
static_assert(sizeof(CTaskDialog)==0xf0 && sizeof(CTaskDialog::_CTaskDialogButton)==0x18, "retail task dialog size");
static_assert(offsetof(CTaskDialog,m_hWnd)==8 && offsetof(CTaskDialog,m_mainIcon)==0x30 &&
              offsetof(CTaskDialog,m_aButtons)==0x40 && offsetof(CTaskDialog,m_aRadioButtons)==0x68 &&
              offsetof(CTaskDialog,m_strContent)==0x90 && offsetof(CTaskDialog,m_nProgressRangeMin)==0xd0 &&
              offsetof(CTaskDialog,m_bVerified)==0xe0, "retail task dialog members");


// CDocItem - base for OLE client/server items
class CDocItem : public CCmdTarget {
    DECLARE_DYNAMIC(CDocItem)
public:
    CDocItem();
    virtual ~CDocItem();
    CDocument* m_pDocument;
};

// COleDocument forward (needed by CDocItem subclasses)
class COleDocument;
class COleLinkingDoc;
class COleServerDoc;
class CDocObjectServer;
class COleServerItem;
class COleClientItem;
class CRichEditCntrItem;
class COleDataSource;
class COleDropTarget;
class COleDropSource;
class COleDataObject;
class COleMessageFilter;
class COleObjectFactory;
class COleTemplateServer;
class COleControlSite;
class COleControlContainer;
class COleIPFrameWnd;
class COleFrameHook;
class COleCmdUI;
class COleResizeBar;
class COleStreamFile;
class COlePropertyPage;
class COleControl;
class COleControlModule : public CWinApp {
public:
    virtual BOOL InitInstance() override;
    virtual int ExitInstance() override;
};
class COleSafeArray;
class COleConnPtContainer;
class COleDialog;
class COleBusyDialog;
class COleChangeIconDialog;
class COleChangeSourceDialog;
class COleConvertDialog;
class COleInsertDialog;
class COleLinksDialog;
class COlePasteSpecialDialog;
class COlePropertiesDialog;
class COleUpdateDialog;
class COleUILinkInfo;
class COleDocIPFrameWnd;
class COleCntrFrameWnd;
class COleControlSiteOrWnd;
class CEnumOleVerb;
class COleDocObjectItem;

//=============================================================================
// COleCurrency - OLE Automation Currency type
//=============================================================================
class COleCurrency {
public:
    COleCurrency() { m_cur.int64 = 0; m_status = CY_VALID; }
    COleCurrency(long nUnits, long nFractionalUnits);
    COleCurrency(const CY& cySrc);
    COleCurrency(const COleCurrency& curSrc);
    ~COleCurrency() {}

    // Attributes
    CURRENCY m_cur;
    enum CurrencyStatus { CY_VALID = 0, CY_INVALID = 1, CY_NULL = 2 };
    CurrencyStatus m_status;

    void SetStatus(CurrencyStatus status) { m_status = status; }
    CurrencyStatus GetStatus() const { return m_status; }
    void SetCurrency(long nUnits, long nFractionalUnits);
    operator CURRENCY() const { return m_cur; }
    BOOL GetAsDBLCY(double* pdbl) const { if (pdbl) *pdbl = (double)m_cur.int64 / 10000.0; return TRUE; }

    COleCurrency& operator=(const CY& cySrc) { m_cur = cySrc; m_status = CY_VALID; return *this; }
    COleCurrency& operator=(const COleCurrency& curSrc);


};
static_assert(sizeof(COleCurrency) == 0x10, "retail COleCurrency size");
static_assert(offsetof(COleCurrency,m_cur) == 0x0, "retail COleCurrency::m_cur");
static_assert(offsetof(COleCurrency,m_status) == 0x8, "retail COleCurrency::m_status");


//=============================================================================
// COleDateTime - OLE Automation Date/Time type
//=============================================================================
class COleDateTime {
public:
    COleDateTime() { m_dt = 0; m_status = DT_VALID; }
    COleDateTime(const DATE& dtSrc) : m_dt(dtSrc), m_status(DT_VALID) {}
    COleDateTime(const COleDateTime& dtSrc) : m_dt(dtSrc.m_dt), m_status(dtSrc.m_status) {}
    ~COleDateTime() {}

    DATE m_dt;
    enum DateTimeStatus { DT_VALID = 0, DT_INVALID = 1, DT_NULL = 2 };
    DateTimeStatus m_status;

    void SetStatus(DateTimeStatus status) { m_status = status; }
    DateTimeStatus GetStatus() const { return m_status; }
    operator DATE() const { return m_dt; }
    BOOL GetAsDBLTIME(double* pdbl) const { if (pdbl) *pdbl = m_dt; return TRUE; }

    static COleDateTime GetCurrentTime();

    COleDateTime& operator=(const DATE& dtSrc) { m_dt = dtSrc; m_status = DT_VALID; return *this; }
    COleDateTime& operator=(const COleDateTime& dtSrc);

    char _oledatetime_padding[4];
};

//=============================================================================
// COleSafeArray - Safe Array wrapper
//=============================================================================
// Byte-faithful MSVC mfc140u layout: COleSafeArray : public tagVARIANT (24) plus
// two cached DWORDs (size 32). The SAFEARRAY lives in the variant's `parray`
// field with vt = VT_ARRAY | <element type>; m_dwElementSize / m_dwDims cache
// the element size and dimension count. The impl (ole_csafearray_ext.cpp,
// olecore.cpp) drives the real oleaut32 SafeArray* APIs through parray.
class COleSafeArray : public tagVARIANT {
public:
    DWORD m_dwElementSize;   // @24
    DWORD m_dwDims;          // @28

    COleSafeArray() { vt = VT_EMPTY; parray = nullptr; m_dwElementSize = 0; m_dwDims = 0; }
    ~COleSafeArray() { Destroy(); }

    void Destroy();
    void Clear();
    void Create(VARTYPE vt, DWORD cDims, SAFEARRAYBOUND* rgsabound);
    void AccessData(void** ppvData);
    void UnaccessData();
    void Attach(const SAFEARRAY& saSrc);
    SAFEARRAY* Detach();
    void Copy(const COleSafeArray* psaSrc);
};

//=============================================================================
// COleDataObject - OLE Data Object wrapper
//=============================================================================
namespace openmfc { namespace detail { struct OleDataObjectAccess; } }
class COleDataObject {
    friend struct openmfc::detail::OleDataObjectAccess;
public:
    COleDataObject();
    ~COleDataObject();

    void Attach(LPDATAOBJECT lpDataObject, BOOL bAutoRelease = TRUE);
    LPDATAOBJECT Detach();
    void Release();

    // Format enumeration
    void BeginEnumFormats();
    BOOL GetNextFormat(FORMATETC* lpFormatEtc);
    BOOL IsDataAvailable(CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc = nullptr);

    // Data retrieval
    HGLOBAL GetGlobalData(CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc = nullptr);
    BOOL GetData(CLIPFORMAT cfFormat, STGMEDIUM* lpStorageMedium, FORMATETC* lpFormatEtc = nullptr);
    BOOL AttachClipboard();
    void EnsureClipboardObject();
    CFile* GetFileData(CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc = nullptr);

    // IDataObject access
    LPDATAOBJECT GetIDataObject(BOOL bAddRef = FALSE);

public:
    LPDATAOBJECT m_lpDataObject;
    union {IEnumFORMATETC* m_lpEnumerator;IEnumFORMATETC* m_lpEnumFmtEtc;};
    BOOL m_bClipboard;
protected:
    BOOL m_bAutoRelease;
private:
    COleDataObject(const COleDataObject&)=delete;
    COleDataObject& operator=(const COleDataObject&)=delete;
};
static_assert(sizeof(COleDataObject)==24 && offsetof(COleDataObject,m_lpEnumerator)==8 &&
              offsetof(COleDataObject,m_bClipboard)==16,"native data wrapper layout");

//=============================================================================
// COleDataSource - OLE Data Source
//=============================================================================
struct AFX_DATACACHE_ENTRY;
namespace openmfc { namespace detail { struct OleDataSourceAccess; } }
class COleDataSource : public CCmdTarget {
    friend struct openmfc::detail::OleDataSourceAccess;
public:
    COleDataSource();
    ~COleDataSource() override;
    void Empty();
    void CacheGlobalData(CLIPFORMAT,HGLOBAL,FORMATETC* = nullptr);
    void CacheData(CLIPFORMAT,STGMEDIUM*,FORMATETC* = nullptr);
    void DelayRenderData(CLIPFORMAT,FORMATETC* = nullptr);
    void DelayRenderFileData(CLIPFORMAT,FORMATETC* = nullptr);
    void DelaySetData(CLIPFORMAT,FORMATETC* = nullptr);
    void SetClipboard();
    static void PASCAL FlushClipboard();
    static COleDataSource* PASCAL GetClipboardOwner();
    DROPEFFECT DoDragDrop(DWORD = DROPEFFECT_COPY|DROPEFFECT_MOVE|DROPEFFECT_LINK,
                          LPCRECT = nullptr,COleDropSource* = nullptr);
    virtual BOOL OnRenderGlobalData(FORMATETC*,HGLOBAL*);
    virtual BOOL OnRenderFileData(FORMATETC*,CFile*);
    virtual BOOL OnRenderData(FORMATETC*,STGMEDIUM*);
    virtual BOOL OnSetData(FORMATETC*,STGMEDIUM*,BOOL);
    // Source convenience overload, forwarding to the embedded framework interface.
    IDataObject* GetInterface(BOOL addRef = FALSE);
    using CCmdTarget::GetInterface;
protected:
    AFX_DATACACHE_ENTRY* m_pDataCache;
    UINT m_nMaxSize;
    UINT m_nSize;
    UINT m_nGrowBy;
    AFX_DATACACHE_ENTRY* Lookup(FORMATETC*,DATADIR) const;
    AFX_DATACACHE_ENTRY* GetCacheEntry(FORMATETC*,DATADIR);
public:
    class XDataObject : public IDataObject {
    public:
        STDMETHOD(QueryInterface)(REFIID,void**);
        STDMETHOD_(ULONG,AddRef)();
        STDMETHOD_(ULONG,Release)();
        STDMETHOD(GetData)(FORMATETC*,STGMEDIUM*);
        STDMETHOD(GetDataHere)(FORMATETC*,STGMEDIUM*);
        STDMETHOD(QueryGetData)(FORMATETC*);
        STDMETHOD(GetCanonicalFormatEtc)(FORMATETC*,FORMATETC*);
        STDMETHOD(SetData)(FORMATETC*,STGMEDIUM*,BOOL);
        STDMETHOD(EnumFormatEtc)(DWORD,IEnumFORMATETC**);
        STDMETHOD(DAdvise)(FORMATETC*,DWORD,IAdviseSink*,DWORD*);
        STDMETHOD(DUnadvise)(DWORD);
        STDMETHOD(EnumDAdvise)(IEnumSTATDATA**);
    } m_xDataObject;
protected:
    static const AFX_INTERFACEMAP* AFXAPI GetThisInterfaceMap();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
};
static_assert(sizeof(COleDataSource)==96 && sizeof(COleDataSource::XDataObject)==8 &&
              offsetof(COleDataSource,m_xDataObject)==88,"native data-source and COM-part layout");

//=============================================================================
// COleDropTarget - OLE Drag and Drop Target
//=============================================================================
namespace openmfc { namespace detail { struct OleDropTargetAccess; } }
class COleDropTarget : public CCmdTarget {
    friend struct openmfc::detail::OleDropTargetAccess;
public:
    COleDropTarget();
    ~COleDropTarget() override;
    BOOL Register(CWnd*);
    virtual void Revoke();
    virtual DROPEFFECT OnDragEnter(CWnd*,COleDataObject*,DWORD,CPoint);
    virtual DROPEFFECT OnDragOver(CWnd*,COleDataObject*,DWORD,CPoint);
    virtual BOOL OnDrop(CWnd*,COleDataObject*,DROPEFFECT,CPoint);
    virtual DROPEFFECT OnDropEx(CWnd*,COleDataObject*,DROPEFFECT,DROPEFFECT,CPoint);
    virtual void OnDragLeave(CWnd*);
    virtual DROPEFFECT OnDragScroll(CWnd*,DWORD,CPoint);
protected:
    HWND m_hWnd;
    IDataObject* m_lpDataObject;
    UINT m_nTimerID;
    DWORD m_dwLastTick;
    UINT m_nScrollDelay;
    static AFX_DATA UINT nScrollDelay;
    static AFX_DATA int nScrollInset;
    static AFX_DATA UINT nScrollInterval;
public:
    class XDropTarget : public IDropTarget {
    public:
        STDMETHOD(QueryInterface)(REFIID,void**);
        STDMETHOD_(ULONG,AddRef)();
        STDMETHOD_(ULONG,Release)();
        STDMETHOD(DragEnter)(IDataObject*,DWORD,POINTL,DWORD*);
        STDMETHOD(DragOver)(DWORD,POINTL,DWORD*);
        STDMETHOD(DragLeave)();
        STDMETHOD(Drop)(IDataObject*,DWORD,POINTL,DWORD*);
    } m_xDropTarget;
protected:
    static const AFX_INTERFACEMAP* AFXAPI GetThisInterfaceMap();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
};
static_assert(sizeof(COleDropTarget)==0x68 && sizeof(COleDropTarget::XDropTarget)==8 &&
              offsetof(COleDropTarget,m_xDropTarget)==0x60,"native drop target and interface layout");

//=============================================================================
// COleDropSource - OLE Drag and Drop Source
//=============================================================================
namespace openmfc { namespace detail { struct OleDropSourceAccess; } }
class COleDropSource : public CCmdTarget {
    friend struct openmfc::detail::OleDropSourceAccess;
    friend class COleDataSource;
public:
    COleDropSource();

    virtual SCODE QueryContinueDrag(BOOL bEscapePressed, DWORD dwKeyState);
    virtual SCODE GiveFeedback(DROPEFFECT dropEffect);
    virtual BOOL OnBeginDrag(CWnd* pWnd);

    // The interface is a single vptr; ownership comes from its enclosing target.
    class XDropSource : public IDropSource {
    public:
        // IUnknown
        STDMETHOD(QueryInterface)(REFIID riid, void** ppv);
        STDMETHOD_(ULONG, AddRef)();
        STDMETHOD_(ULONG, Release)();
        // IDropSource
        STDMETHOD(QueryContinueDrag)(BOOL fEscapePressed, DWORD grfKeyState);
        STDMETHOD(GiveFeedback)(DWORD dwEffect);
    };
    friend class XDropSource;
    XDropSource m_xDropSource;
protected:
    CRect m_rectStartDrag;
    BOOL m_bDragStarted;
    DWORD m_dwButtonCancel;
    DWORD m_dwButtonDrop;
    static AFX_DATA UINT nDragDelay;
    static AFX_DATA UINT nDragMinDist;
    static const AFX_INTERFACEMAP* AFXAPI GetThisInterfaceMap();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
};
static_assert(sizeof(COleDropSource)==0x68 && sizeof(COleDropSource::XDropSource)==8,"native drag source and interface sizes");
static_assert(offsetof(COleDropSource,m_xDropSource)==0x40,"native drag source interface offset");

//=============================================================================
// COleMessageFilter - OLE Message Filter
//=============================================================================
class COleMessageFilter : public CCmdTarget {
    DECLARE_DYNAMIC(COleMessageFilter)
public:
    COleMessageFilter();
    virtual ~COleMessageFilter();

    // Registration
    int Register();
    void Revoke();

    // Busy dialog
    BOOL EnableBusyDialog(BOOL bEnableBusy = TRUE);
    BOOL EnableNotRespondingDialog(BOOL bEnableNotResponding = TRUE);
    void SetBusyReply(SERVERCALL nBusyReply);
    void SetRetryReply(DWORD nRetryReply);
    void SetMessagePendingDelay(DWORD nTimeout = 5000);
    void BeginBusyState();
    void EndBusyState();
    BOOL IsBusy() const;

    // Filter overrides
    virtual BOOL OnMessagePending(const MSG* pMsg);
    virtual BOOL IsSignificantMessage(MSG* pMsg);
    virtual int OnBusyDialog(HTASK hTaskBusy);
    virtual int OnNotRespondingDialog(HTASK hTaskBusy);

public:
    BOOL m_bRegistered;
    LONG m_nBusyCount;
    BOOL m_bEnableBusy;
    BOOL m_bEnableNotResponding;
    BOOL m_bUnblocking;
    DWORD m_nRetryReply;
    DWORD m_nBusyReply;
    DWORD m_nTimeout;

public:
    // Nested COM message filter (implements IMessageFilter)
    class XMessageFilter : public IMessageFilter {
    public:
        XMessageFilter() = default;
        // IUnknown
        STDMETHOD(QueryInterface)(REFIID riid, void** ppv);
        STDMETHOD_(ULONG, AddRef)();
        STDMETHOD_(ULONG, Release)();
        // IMessageFilter
        STDMETHOD_(ULONG, HandleInComingCall)(DWORD dwCallType, HTASK htaskCaller,
                                              DWORD dwTickCount, LPINTERFACEINFO lpInterfaceInfo);
        STDMETHOD_(ULONG, RetryRejectedCall)(HTASK htaskCallee,
                                             DWORD dwTickCount, DWORD dwRejectType);
        STDMETHOD_(ULONG, MessagePending)(HTASK htaskCallee,
                                          DWORD dwTickCount, DWORD dwType);
        COleMessageFilter* Outer() { return reinterpret_cast<COleMessageFilter*>(reinterpret_cast<BYTE*>(this)-0x60); }
    };
    friend class XMessageFilter;
    XMessageFilter m_xMessageFilter;

};
static_assert(sizeof(COleMessageFilter) == 0x68, "retail COleMessageFilter size");
static_assert(offsetof(COleMessageFilter,m_bRegistered) == 0x40, "retail COleMessageFilter::m_bRegistered");
static_assert(offsetof(COleMessageFilter,m_nRetryReply) == 0x54, "retail COleMessageFilter::m_nRetryReply");
static_assert(offsetof(COleMessageFilter,m_xMessageFilter) == 0x60, "retail COleMessageFilter::m_xMessageFilter");


//=============================================================================
// COleCmdUI - OLE Command UI
//=============================================================================
class COleCmdUI : public CCmdUI {
public:
    COleCmdUI(OLECMD* rgCmds, ULONG cCmds, const GUID* pGuid);
    virtual ~COleCmdUI();

    virtual void Enable(BOOL bOn = TRUE) override;
    virtual void SetCheck(int nCheck = 1) override;
    virtual void SetText(const wchar_t* lpszText) override;
    virtual int DoUpdate(CCmdTarget* pTarget, BOOL bDisableIfNoHandler);

public:
    DWORD m_nCmdTextFlag;
    DWORD _oleCmdAlignment;
    OLECMD* m_rgCmds;
    const GUID* m_pguidCmdGroup;
    CString m_strText;
};

//=============================================================================
// COleFrameHook - OLE In-place Frame Hook
//=============================================================================
class COleFrameHook : public CCmdTarget {
    DECLARE_DYNAMIC(COleFrameHook)
public:
    COleFrameHook(CFrameWnd* pFrameWnd, COleClientItem* pItem);
    virtual ~COleFrameHook();

    // Release x64 frame notification slots 22 through 33.
    virtual void OnRecalcLayout();
    virtual BOOL OnPreTranslateMessage(MSG* message);
    virtual void OnActivate(BOOL active);
    virtual BOOL OnDocActivate(BOOL bActivate);
    virtual BOOL OnContextHelp(BOOL entering);
    virtual void OnEnableModeless(BOOL enable);
    virtual BOOL OnUpdateFrameTitle();
    virtual void OnPaletteChanged(CWnd* focus);
    virtual BOOL OnQueryNewPalette();
    virtual BOOL OnInitMenuPopup(CMenu* menu, int index, BOOL systemMenu);
    virtual void OnInitMenu(CMenu* menu);
    virtual BOOL OnMenuSelect(UINT item, UINT flags, HMENU menu);

    BOOL OnContextHelp();
    virtual BOOL OnResizeBorder(LPCRECT lpRect, LPOLEINPLACEUIWINDOW lpUIWindow, BOOL bMainWindow);
    virtual BOOL OnGetClipboardData(COleDataSource* pDataSource);
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

    CFrameWnd* GetFrameWnd() const { return m_pFrameWnd; }

    struct XOleInPlaceFrame : IOleInPlaceFrame {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetWindow(HWND*) override;
        HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override;
        HRESULT STDMETHODCALLTYPE GetBorder(LPRECT) override;
        HRESULT STDMETHODCALLTYPE RequestBorderSpace(LPCBORDERWIDTHS) override;
        HRESULT STDMETHODCALLTYPE SetBorderSpace(LPCBORDERWIDTHS) override;
        HRESULT STDMETHODCALLTYPE SetActiveObject(IOleInPlaceActiveObject*, LPCOLESTR) override;
        HRESULT STDMETHODCALLTYPE InsertMenus(HMENU, LPOLEMENUGROUPWIDTHS) override;
        HRESULT STDMETHODCALLTYPE SetMenu(HMENU, HOLEMENU, HWND) override;
        HRESULT STDMETHODCALLTYPE RemoveMenus(HMENU) override;
        HRESULT STDMETHODCALLTYPE SetStatusText(LPCOLESTR) override;
        HRESULT STDMETHODCALLTYPE EnableModeless(BOOL) override;
        HRESULT STDMETHODCALLTYPE TranslateAccelerator(LPMSG, WORD) override;
    };
    struct XOleCommandTarget : IOleCommandTarget {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE QueryStatus(const GUID*, ULONG, OLECMD*, OLECMDTEXT*) override;
        HRESULT STDMETHODCALLTYPE Exec(const GUID*, DWORD, DWORD, VARIANT*, VARIANT*) override;
    };

public:
    CFrameWnd* m_pFrameWnd;
    IOleInPlaceActiveObject* m_lpActiveObject;
    COleClientItem* m_pActiveItem;

    struct RetailTailStorage {
        HWND m_hWndFrame = nullptr;                // +0x58
        HMENU m_hOriginalMenu = nullptr;           // +0x60
        HACCEL m_hAccelTable = nullptr;            // +0x68
        UINT m_nModelessCount = 0;                 // +0x70
        BOOL m_bSharedMenuInstalled = FALSE;      // +0x74
        CString m_strObjName;                      // +0x78
        XOleInPlaceFrame m_xOleInPlaceFrame;       // +0x80
        XOleCommandTarget m_xOleCommandTarget;     // +0x88
    };
    RetailTailStorage m_retailTail;
};

//=============================================================================
// COleResizeBar - OLE Resize Bar
//=============================================================================
class COleResizeBar : public CControlBar {
    DECLARE_DYNAMIC(COleResizeBar)
public:
    COleResizeBar();
    virtual ~COleResizeBar();

    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE, UINT nID = AFX_IDW_RESIZE_BAR);
    void OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) override;

public:
    COleClientItem* m_pClientItem;
    int m_nHandleSize;

protected:
    char _oleresizebar_padding[64];
};

//=============================================================================
// COleStreamFile - OLE Stream File
//=============================================================================
class COleStreamFile : public CFile {
public:
    explicit COleStreamFile(LPSTREAM stream = nullptr);
    ~COleStreamFile() override;
    static AFX_DATA CRuntimeClass classCOleStreamFile;
    static CRuntimeClass* GetThisClass() { return &classCOleStreamFile; }
    CRuntimeClass* GetRuntimeClass() const override { return GetThisClass(); }
    BOOL OpenStream(LPSTORAGE, const wchar_t*, DWORD = modeReadWrite|shareExclusive, CFileException* = nullptr);
    BOOL CreateStream(LPSTORAGE, const wchar_t*, DWORD = modeReadWrite|shareExclusive|modeCreate, CFileException* = nullptr);
    BOOL CreateMemoryStream(CFileException* = nullptr);
    void Attach(LPSTREAM);
    LPSTREAM Detach();
    LPSTREAM GetStream() const;
    int GetStatus(CFileStatus&) const;
    ULONGLONG GetPosition() const override;
    virtual const CString GetStorageName() const;
    CFile* Duplicate() const override;
    ULONGLONG Seek(LONGLONG, UINT) override;
    void SetLength(ULONGLONG) override;
    ULONGLONG GetLength() const override;
    UINT Read(void*, UINT) override;
    void Write(const void*, UINT) override;
    void LockRange(ULONGLONG, ULONGLONG) override;
    void UnlockRange(ULONGLONG, ULONGLONG) override;
    void Abort() override;
    void Flush() override;
    void Close() override;
    LPSTREAM m_lpStream;
protected:
    CString m_strStorageName;
};
static_assert(sizeof(COleStreamFile)==56 && offsetof(COleStreamFile,m_lpStream)==40, "native stream file model");

//=============================================================================
// COlePropertyPage - OLE Property Page
//=============================================================================
class COlePropertyPage : public CDialog {
    DECLARE_DYNAMIC(COlePropertyPage)
public:
    COlePropertyPage();
    COlePropertyPage(UINT nIDTemplate, UINT nIDCaption = 0);
    virtual ~COlePropertyPage();

    void SetPageName(const wchar_t* pszName);
    void SetHelpInfo(const wchar_t* lpszDocString, const wchar_t* lpszHelpFile = nullptr, DWORD dwHelpContext = 0);

    // IPropertyPage helpers
    virtual BOOL OnSetPageSite();
    virtual void OnObjectsChanged();
    virtual BOOL OnApply();
    virtual BOOL OnEditProperty(DISPID dispid);

    BOOL IsModified() const { return m_bModified; }
    void SetModified(BOOL bModified = TRUE) { m_bModified = bModified; }
    void SetModifiedFlag(BOOL bModified = TRUE);

    IPropertyPageSite* GetPageSite() const { return m_pPageSite; }

public:
    IPropertyPageSite* m_pPageSite;
    BOOL m_bModified;
    wchar_t* m_pszPageName;
    wchar_t* m_pszHelpFile;
    DWORD m_dwHelpContext;
    wchar_t* m_pszDocString;

protected:
    char _olepropertypage_padding[160];
};

//=============================================================================
// COleDocument - OLE Container Document
//=============================================================================
class COleDocument : public CDocument {
    DECLARE_DYNAMIC(COleDocument)
public:
    COleDocument();
    virtual ~COleDocument();

    // Item management
    void AddItem(COleClientItem* pItem);
    void RemoveItem(COleClientItem* pItem);
    COleClientItem* GetStartPosition() const;
    COleClientItem* GetNextClientItem(POSITION& pos) const;
    COleClientItem* GetPrimarySelectedItem(CView* pView = nullptr) const;
    int GetItemCount() const;

    // In-place activation
    void EnableCompoundFile(BOOL bEnable = TRUE);
    BOOL HasBlankItems() const;
    BOOL IsInPlaceActive() const;
    void OnShowViews(BOOL bVisible);
    virtual COleClientItem* OnGetLinkedItem(const wchar_t* lpszItemName);
    virtual COleClientItem* OnGetEmbeddedItem();

    // Notifications
    virtual void OnEditChangeIcon(COleClientItem* pItem);
    virtual void OnEditConvert(COleClientItem* pItem);
    virtual void OnEditLinks();

    // OLE support
    LPOLEITEMCONTAINER GetItemContainer();
    virtual LPMONIKER GetMoniker(OLEGETMONIKER assign);
    virtual LPOLEITEMCONTAINER GetContainer();
    void DeleteContents() override;

    // Command UI update handlers
    void OnUpdateEditChangeIcon(CCmdUI* pCmdUI);
    void OnUpdateEditLinksMenu(CCmdUI* pCmdUI);
    void OnUpdateObjectVerbMenu(CCmdUI* pCmdUI);
    void OnUpdateObjectVerbPopup(CCmdUI* pCmdUI);
    void OnUpdatePasteLinkMenu(CCmdUI* pCmdUI);
    void OnUpdatePasteMenu(CCmdUI* pCmdUI);

public:
    CObList m_docItemList;
    UINT m_dwNextItemNumber;
    BOOL m_bLastVisible;
    BOOL m_bCompoundFile;
    IStorage* m_lpRootStg;
    BOOL m_bSameAsLoad;
    BOOL m_bRemember;
    CString m_strStorageName;
    DVTARGETDEVICE* m_ptd;
};
static_assert(sizeof(COleDocument)==0x1e8 && offsetof(COleDocument,m_docItemList)==0x180 &&
              offsetof(COleDocument,m_dwNextItemNumber)==0x1b8 && offsetof(COleDocument,m_bCompoundFile)==0x1c0 &&
              offsetof(COleDocument,m_lpRootStg)==0x1c8 && offsetof(COleDocument,m_strStorageName)==0x1d8,
              "retail OLE document members");


//=============================================================================
// COleLinkingDoc - OLE Linking Document
//=============================================================================
class COleLinkingDoc : public COleDocument {
    DECLARE_DYNAMIC(COleLinkingDoc)
public:
    COleLinkingDoc();
    virtual ~COleLinkingDoc();

    // Moniker support
    LPMONIKER GetMoniker(OLEGETMONIKER nAssign) override;
    virtual LPMONIKER GetFileMoniker();
    virtual BOOL RegisterIfServerAttached(const wchar_t* lpszFileName, BOOL bSetModified);
    void Revoke();
    BOOL IsRegistered() const;

    // Overrides
    virtual void OnShowDocument(BOOL bShow);
    LPOLEITEMCONTAINER GetContainer() override;

protected:
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

public:
    struct XPersistFile : IPersistFile {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetClassID(CLSID*) override;
        HRESULT STDMETHODCALLTYPE IsDirty() override;
        HRESULT STDMETHODCALLTYPE Load(LPCOLESTR, DWORD) override;
        HRESULT STDMETHODCALLTYPE Save(LPCOLESTR, BOOL) override;
        HRESULT STDMETHODCALLTYPE SaveCompleted(LPCOLESTR) override;
        HRESULT STDMETHODCALLTYPE GetCurFile(LPOLESTR*) override;
    };
    struct XOleItemContainer : IOleItemContainer {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE ParseDisplayName(IBindCtx*, LPOLESTR, ULONG*, IMoniker**) override;
        HRESULT STDMETHODCALLTYPE EnumObjects(DWORD, IEnumUnknown**) override;
        HRESULT STDMETHODCALLTYPE LockContainer(BOOL) override;
        HRESULT STDMETHODCALLTYPE GetObjectW(  // oleidl.h declares GetObjectW under UNICODE; spelled out so TUs that #undef GetObject still match
        LPOLESTR, DWORD, IBindCtx*, REFIID, void**) override;
        HRESULT STDMETHODCALLTYPE GetObjectStorage(LPOLESTR, IBindCtx*, REFIID, void**) override;
        HRESULT STDMETHODCALLTYPE IsRunning(LPOLESTR) override;
    };

    COleObjectFactory* m_pFactory;
    BOOL m_bDeferErrors;
    CException* m_pLastException;
    DWORD m_dwRegister;
    union { LPMONIKER m_lpMonikerROT; LPMONIKER m_lpMoniker; };
    CString m_strMoniker;
    BOOL m_bVisibleLock;

    XPersistFile m_xPersistFile;
    XOleItemContainer m_xOleItemContainer;
};
static_assert(sizeof(COleLinkingDoc)==0x230 && offsetof(COleLinkingDoc,m_pFactory)==0x1e8 &&
              offsetof(COleLinkingDoc,m_pLastException)==0x1f8 && offsetof(COleLinkingDoc,m_dwRegister)==0x200 &&
              offsetof(COleLinkingDoc,m_lpMonikerROT)==0x208 && offsetof(COleLinkingDoc,m_strMoniker)==0x210 &&
              offsetof(COleLinkingDoc,m_bVisibleLock)==0x218,"retail linking-document members");


//=============================================================================
// COleServerDoc - OLE Server Document
//=============================================================================
namespace openmfc::detail::olecore { struct ServerInPlaceState; struct ServerDocAccess; }
class COleServerDoc : public COleLinkingDoc {
    DECLARE_DYNAMIC(COleServerDoc)
public:
    COleServerDoc();
    virtual ~COleServerDoc();

    // Server activation
    BOOL ActivateInPlace();
    void NotifyChanged();
    void NotifyClosed();
    void NotifyRename(const wchar_t* lpszNewName);
    void NotifySaved();
    void SaveEmbedding();
    void OnCloseDocument() override;

    // Client tracking
    COleServerItem* GetEmbeddedItem();
    COleServerItem* GetEmbeddedServerItem();  // Returns COleServerItem instead
    COleServerItem* GetLinkedServerItem(const wchar_t* lpszItemName);
    virtual BOOL OnSetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj);

    // Server state
    BOOL IsEmbedded() const { return m_bEmbedded; }

    // Command UI update handlers
    void OnUpdateFileExit(CCmdUI* pCmdUI);
    void OnUpdateFileUpdate(CCmdUI* pCmdUI);
    void UpdateUsingHostObj(unsigned int nID, CCmdUI* pCmdUI);

protected:
    virtual void OnClose(OLECLOSE closeOption);
    // The returned server takes ownership of the supplied site reference.
    virtual CDocObjectServer* GetDocObjectServer(IOleDocumentSite* site);
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
    IUnknown* GetInterfaceHook(const void* iid) override;
public:
    virtual void OnDeactivate();
    virtual void OnDeactivateUI(BOOL undoable);
protected:
    virtual void OnSetItemRects(LPCRECT position, LPCRECT clip);
    virtual COleIPFrameWnd* CreateInPlaceFrame(CWnd* parent);
    virtual void DestroyInPlaceFrame(COleIPFrameWnd* frame);
    virtual void OnDocWindowActivate(BOOL active);
    virtual void OnResizeBorder(LPCRECT border, IOleInPlaceUIWindow* window, BOOL frame);
    virtual void OnShowControlBars(CFrameWnd* frame, BOOL show);

private:
    friend class CDocObjectServer;
    friend class COleIPFrameWnd;
    friend struct openmfc::detail::olecore::ServerDocAccess;
    HRESULT ActivateInPlace(IOleInPlaceSite* site, bool docObject);
    void DeactivateInPlace();
    void DeactivateInPlaceUI(BOOL undoable);
    void RecalcContainerControlBars(CFrameWnd* frame);
    void ReleaseInPlaceBorders();

public:
    struct XOleObject : IOleObject {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE SetClientSite(IOleClientSite*) override;
        HRESULT STDMETHODCALLTYPE GetClientSite(IOleClientSite**) override;
        HRESULT STDMETHODCALLTYPE SetHostNames(LPCOLESTR, LPCOLESTR) override;
        HRESULT STDMETHODCALLTYPE Close(DWORD) override;
        HRESULT STDMETHODCALLTYPE SetMoniker(DWORD, IMoniker*) override;
        HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override;
        HRESULT STDMETHODCALLTYPE InitFromData(IDataObject*, BOOL, DWORD) override;
        HRESULT STDMETHODCALLTYPE GetClipboardData(DWORD, IDataObject**) override;
        HRESULT STDMETHODCALLTYPE DoVerb(LONG, MSG*, IOleClientSite*, LONG, HWND, LPCRECT) override;
        HRESULT STDMETHODCALLTYPE EnumVerbs(IEnumOLEVERB**) override;
        HRESULT STDMETHODCALLTYPE Update() override;
        HRESULT STDMETHODCALLTYPE IsUpToDate() override;
        HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID*) override;
        HRESULT STDMETHODCALLTYPE GetUserType(DWORD, LPOLESTR*) override;
        HRESULT STDMETHODCALLTYPE SetExtent(DWORD, SIZEL*) override;
        HRESULT STDMETHODCALLTYPE GetExtent(DWORD, SIZEL*) override;
        HRESULT STDMETHODCALLTYPE Advise(IAdviseSink*, DWORD*) override;
        HRESULT STDMETHODCALLTYPE Unadvise(DWORD) override;
        HRESULT STDMETHODCALLTYPE EnumAdvise(IEnumSTATDATA**) override;
        HRESULT STDMETHODCALLTYPE GetMiscStatus(DWORD, DWORD*) override;
        HRESULT STDMETHODCALLTYPE SetColorScheme(LOGPALETTE*) override;
    };

    struct XOleInPlaceObject : IOleInPlaceObject {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetWindow(HWND*) override;
        HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override;
        HRESULT STDMETHODCALLTYPE InPlaceDeactivate() override;
        HRESULT STDMETHODCALLTYPE UIDeactivate() override;
        HRESULT STDMETHODCALLTYPE SetObjectRects(LPCRECT, LPCRECT) override;
        HRESULT STDMETHODCALLTYPE ReactivateAndUndo() override;
    };

    struct XOleInPlaceActiveObject : IOleInPlaceActiveObject {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetWindow(HWND*) override;
        HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override;
        HRESULT STDMETHODCALLTYPE TranslateAccelerator(LPMSG) override;
        HRESULT STDMETHODCALLTYPE OnFrameWindowActivate(BOOL) override;
        HRESULT STDMETHODCALLTYPE OnDocWindowActivate(BOOL) override;
        HRESULT STDMETHODCALLTYPE ResizeBorder(LPCRECT, IOleInPlaceUIWindow*, BOOL) override;
        HRESULT STDMETHODCALLTYPE EnableModeless(BOOL) override;
    };

    struct RetailTailStorage {
        IOleClientSite* m_clientSite = nullptr; // +0x230
        CString m_strHostObj;                  // +0x238
        BOOL m_bCntrVisible = FALSE;           // +0x240
        BOOL m_bClosing = FALSE;               // +0x244
        COleServerItem* m_pEmbeddedItem = nullptr; // +0x248
        COleIPFrameWnd* m_pInPlaceFrame = nullptr; // +0x250
        CWnd* m_pOrigParent = nullptr;          // +0x258
        DWORD m_dwOrigStyle = 0;               // +0x260
        DWORD m_dwOrigStyleEx = 0;             // +0x264
        CDocObjectServer* m_pDocObjectServer = nullptr; // +0x268
        BOOL& m_inPlaceTransition();
        CDocObjectServer*& m_ownedDocObjectServer();
        openmfc::detail::olecore::ServerInPlaceState*& m_inPlaceState();
        void* m_xPersistStorageVftable;          // interface part +0x270; ctor RVA 0x2657b0 (mfc140u)
        XOleObject m_xOleObject;                  // interface part +0x278; ctor RVA 0x2657b0 (mfc140u)
        void* m_xDataObjectVftable;               // interface part +0x280; ctor RVA 0x2657b0 (mfc140u)
        XOleInPlaceObject m_xOleInPlaceObject;             // +0x288
        XOleInPlaceActiveObject m_xOleInPlaceActiveObject; // +0x290
    };
    RetailTailStorage m_retailTail{};
};
static_assert(sizeof(COleServerDoc)==0x298 && offsetof(COleServerDoc,m_retailTail)==0x230 &&
              offsetof(COleServerDoc::RetailTailStorage,m_pInPlaceFrame)==0x20 &&
              offsetof(COleServerDoc::RetailTailStorage,m_xOleObject)==0x48,"retail server document members");


class COleServerDocEx : public COleServerDoc {
public:
    COleServerDocEx() = default;
    ~COleServerDocEx() override;
    static CRuntimeClass* AFXAPI GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;

    void Serialize(CArchive& archive) override;
    BOOL OnNewDocument() override;
    void OnDocWindowActivate(BOOL active) override;
    void OnResizeBorder(LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) override;
    void OnShowControlBars(CFrameWnd* frame, BOOL show) override;
};

//=============================================================================
// COleClientItem - OLE Client Item
//=============================================================================
class COleClientItem : public CDocItem {
    DECLARE_DYNAMIC(COleClientItem)
public:
    COleClientItem(COleDocument* pContainerDoc = nullptr);
    virtual ~COleClientItem();

    // Creation
    BOOL CreateFromClipboard(OLERENDER render = OLERENDER_DRAW,
                             CLIPFORMAT cfFormat = 0, FORMATETC* lpFormatEtc = nullptr);
    BOOL CreateNewItem(REFCLSID clsid, OLERENDER render = OLERENDER_DRAW,
                       CLIPFORMAT cfFormat = 0, FORMATETC* lpFormatEtc = nullptr);
    BOOL CreateStaticFromClipboard(OLERENDER render = OLERENDER_DRAW,
                                   CLIPFORMAT cfFormat = 0, FORMATETC* lpFormatEtc = nullptr);
    BOOL CreateFromData(COleDataObject* pDataObject, OLERENDER render = OLERENDER_DRAW,
                        CLIPFORMAT cfFormat = 0, FORMATETC* lpFormatEtc = nullptr);
    BOOL CreateLinkFromClipboard(OLERENDER render = OLERENDER_DRAW,
                                 CLIPFORMAT cfFormat = 0, FORMATETC* lpFormatEtc = nullptr);

    // Activation
    void Activate(LONG nVerb = OLEIVERB_PRIMARY, CView* pView = nullptr, HWND hwndParent = nullptr,
                  LPCRECT lpRect = nullptr, LPCRECT lpClipRect = nullptr,
                  BOOL bSplit = FALSE);
    void Deactivate();
    BOOL IsInPlaceActive() const;

    // State
    OLE_STATUS GetItemState() const;
    void SetItemState(OLE_STATUS nNewState);
    void Close(OLE_CLOSE dwCloseOption = OLECLOSE_SAVEIFDIRTY);

    // Drawing
    BOOL Draw(CDC* pDC, LPCRECT lpBounds, DVASPECT nDrawAspect = DVASPECT_CONTENT);

    // Linking
    BOOL GetExtent(LPSIZE lpSize, DVASPECT nDrawAspect = DVASPECT_CONTENT);
    BOOL SetExtent(const CSize& size, DVASPECT nDrawAspect = DVASPECT_CONTENT);

    // Storage
    void GetClassID(CLSID* pClassID);
    LPOLEOBJECT GetObject() const { return m_lpObject; }
    LPOLELINK GetLinkObject() const { return LinkRef(); }
    LPOLEINPLACEOBJECT GetInPlaceObject() const { return InPlaceObjectRef(); }

    // Clipboard
    void CopyToClipboard(BOOL bIncludeLink = FALSE);
    static COleClientItem* PASCAL GetClipboardData();

    // Overrides
    virtual void OnChange(OLE_NOTIFICATION nCode, DWORD dwParam);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnGetItemPosition(CRect& rPosition);
    virtual BOOL OnChangeItemPosition(const CRect& rectPos);
    virtual void OnDiscardUndoState();
    virtual void OnShowItem();
    virtual void OnOpen();
    virtual void OnClose();
    virtual BOOL OnShowControlBars(CFrameWnd* pFrameWnd, BOOL bShow);
    virtual void OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths);
    virtual void OnSetMenu(CMenu* shared, HOLEMENU descriptor, HWND activeWindow);
    virtual void OnRemoveMenus(CMenu* shared);

    // Additional drawing / rendering
    HGLOBAL GetIconicMetafile();
    BOOL SetIconicMetafile(HGLOBAL hMetaPict);
    HGLOBAL GetMetaFile();
    void SetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj);

    // Conversion
    BOOL ConvertTo(REFCLSID clsidNew);
    BOOL ActivateAs(REFCLSID clsidNew, REFCLSID clsidOld);
    BOOL Reload();
    BOOL UpdateLink();
    BOOL IsLinkUpToDate() const;
    BOOL CanActivate();
    BOOL IsOpen() const;
    BOOL IsRunning() const;

    // Verb operations
    HRESULT EnumVerbs(IEnumOLEVERB** ppEnumOleVerb);
    LONG GetActiveVerb() const;
    void SetActiveVerb(LONG nVerb);

    // Misc
    void AssertValid() const;
    void Serialize(CArchive& ar) override;
    BOOL IsModified() const;
    void SetModifiedFlag(BOOL bModified = TRUE);

    // OLE Control support
    void SetControlSite(COleControlSite* pSite);
    COleControlSite* GetControlSite() const;
    void AttachDataObject(COleDataObject& dataObject) const;
    virtual int DoVerb(LONG nVerb, CView* pView = nullptr, MSG* lpMsg = nullptr);
    virtual void Release(OLECLOSE closeOption = OLECLOSE_NOSAVE);

protected:
    virtual IOleClientSite* GetClientSite();
    virtual void OnGetClipRect(CRect& clip);
    virtual BOOL OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, OLEINPLACEFRAMEINFO* info);
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

private:
    HRESULT InvokeOleVerb(LONG verb, CView* view, MSG* message, HWND parent, LPCRECT position);

public:
    // Retail client-item prefix, afxole.h / constructor 0x244200.
    LPOLEOBJECT m_lpObject;
    IViewObject2* m_lpViewObject;
    DWORD m_dwItemNumber;
    DWORD m_nDrawAspect;
    SCODE m_scLast;
    IStorage* m_lpStorage;
    ILockBytes* m_lpLockBytes;
    DWORD m_dwConnection;
    BYTE m_bLinkUnavail, m_bMoniker, m_bLocked, m_bNeedCommit;
    BYTE m_bClosing;
    BYTE m_bReserved[3];
    IStorage* m_lpNewStorage;

    // Compatibility accessors for OpenMFC's cached, non-retail conveniences.
    // These are not part of the retail object representation.
    COleDocument*& ContainerDocRef() const;
    IOleLink*& LinkRef() const;
    IOleInPlaceObject*& InPlaceObjectRef() const;
    OLE_STATUS& StatusRef() const;
    COleControlSite*& ControlSiteRef() const;
    IOleInPlaceFrame*& FrameRef() const;
    IOleInPlaceUIWindow*& DocFrameRef() const;
    BOOL& InPlaceActiveRef() const;

#ifdef __GNUC__
protected:
    // Keep the existing MinGW/Itanium declaration unchanged. This compiler is
    // a source/link check only; the retail overlay below is for MSVC ABI.
    char _oleclientitem_padding[96];
#else
public:
    struct XOleClientSite : IOleClientSite {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE SaveObject() override;
        HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override;
        HRESULT STDMETHODCALLTYPE GetContainer(IOleContainer**) override;
        HRESULT STDMETHODCALLTYPE ShowObject() override;
        HRESULT STDMETHODCALLTYPE OnShowWindow(BOOL) override;
        HRESULT STDMETHODCALLTYPE RequestNewObjectLayout() override;
    };
    struct XAdviseSink : IAdviseSink {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        void STDMETHODCALLTYPE OnDataChange(FORMATETC*, STGMEDIUM*) override;
        void STDMETHODCALLTYPE OnViewChange(DWORD, LONG) override;
        void STDMETHODCALLTYPE OnRename(IMoniker*) override;
        void STDMETHODCALLTYPE OnSave() override;
        void STDMETHODCALLTYPE OnClose() override;
    };
    struct XOleIPSite : IOleInPlaceSite {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetWindow(HWND*) override;
        HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override;
        HRESULT STDMETHODCALLTYPE CanInPlaceActivate() override;
        HRESULT STDMETHODCALLTYPE OnInPlaceActivate() override;
        HRESULT STDMETHODCALLTYPE OnUIActivate() override;
        HRESULT STDMETHODCALLTYPE GetWindowContext(IOleInPlaceFrame**, IOleInPlaceUIWindow**,
                                                   RECT*, RECT*, OLEINPLACEFRAMEINFO*) override;
        HRESULT STDMETHODCALLTYPE Scroll(SIZE) override;
        HRESULT STDMETHODCALLTYPE OnUIDeactivate(BOOL) override;
        HRESULT STDMETHODCALLTYPE OnInPlaceDeactivate() override;
        HRESULT STDMETHODCALLTYPE DiscardUndoState() override;
        HRESULT STDMETHODCALLTYPE DeactivateAndUndo() override;
        HRESULT STDMETHODCALLTYPE OnPosRectChange(LPCRECT) override;
    };

    // Retail fields that fit this class's current tail. Earlier retail
    // members whose offsets overlap the existing OpenMFC declarations are
    // represented in the COleClientItem side table (OlecoreSupport.h). The
    // four-byte packing keeps this overlay at +0x8c rather than aligning it up.
#pragma pack(push, 4)
    struct RetailTailStorage {
        int m_nItemState;                        // +0x90; ctor RVA 0x244200 (mfc140u)
        DWORD m_nItemType;                       // +0x94; UpdateItemType RVA 0x244b20 (mfc140u)
        CView* m_pView;                          // +0x98; OnActivateUI RVA 0x248760 (mfc140u)
        DWORD m_dwContainerStyle;                // +0xa0; OnActivateUI RVA 0x248760 (mfc140u)
        DWORD m_reserved_a4;                     // +0xa4; gap before hook field, ctor RVA 0x244200 (mfc140u)
        COleFrameHook* m_pInPlaceFrame;          // +0xa8; ctor RVA 0x244200 (mfc140u)
        COleFrameHook* m_pInPlaceDoc;            // +0xb0; ctor RVA 0x244200 (mfc140u)
        HWND m_hWndServer;                       // +0xb8; OnActivateUI RVA 0x248760 (mfc140u)
        DWORD m_dwFrameMenuBarVisibility;        // +0xc0; OnActivateUI RVA 0x248760 (mfc140u)
        DWORD m_reserved_c4;                     // +0xc4; gap before ClassesAllowed, retail afxole.h order
        void* m_ClassesAllowedInStorage;         // union +0xc8; retail afxole.h member order
        DWORD m_nClassesAllowedInStorage;        // +0xd0; ctor RVA 0x244200 (mfc140u)
        DWORD m_reserved_d4;                     // +0xd4; alignment before interface part, ctor RVA 0x244200 (mfc140u)
        XOleClientSite m_xOleClientSite;          // interface part +0xd8
        XAdviseSink m_xAdviseSink;                // interface part +0xe0
        XOleIPSite m_xOleIPSite;                  // interface part +0xe8
    };
#pragma pack(pop)
    RetailTailStorage m_retailTail{};
#endif
};
static_assert(sizeof(COleClientItem)==0xf0 && offsetof(COleClientItem,m_lpObject)==0x48 &&
              offsetof(COleClientItem,m_lpViewObject)==0x50 && offsetof(COleClientItem,m_nDrawAspect)==0x5c &&
              offsetof(COleClientItem,m_lpStorage)==0x68 && offsetof(COleClientItem,m_lpNewStorage)==0x88,
              "retail OLE client-item prefix");


//=============================================================================
// CRichEditDoc / CRichEditCntrItem - Rich Edit OLE item helpers
//=============================================================================
class CRichEditDoc : public COleServerDoc {
    DECLARE_DYNAMIC(CRichEditDoc)
public:
    CRichEditDoc();
    virtual ~CRichEditDoc();

    virtual COleClientItem* GetInPlaceActiveItem(CWnd* pWnd);
    virtual COleClientItem* GetPrimarySelectedItem(CView* pView);
    CRichEditCntrItem* LookupItem(IOleObject* pOleObject) const;

public:
    BOOL m_bRTF;
    BOOL m_bUpdateObjectCache;
    void InvalidateObjectCache() { m_bUpdateObjectCache = TRUE; }
};
static_assert(sizeof(CRichEditDoc) == 0x2a0, "retail CRichEditDoc size");
static_assert(offsetof(CRichEditDoc,m_bRTF) == 0x298, "retail CRichEditDoc::m_bRTF");


class CRichEditCntrItem : public COleClientItem {
    DECLARE_DYNAMIC(CRichEditCntrItem)
public:
    explicit CRichEditCntrItem(COleDocument* pContainerDoc = nullptr);
    CRichEditCntrItem(struct _reobject*, CRichEditDoc*);
    virtual ~CRichEditCntrItem();

    virtual IOleClientSite* GetClientSite();
    HRESULT GetWindowContext(IOleInPlaceFrame** ppFrame,
                             IOleInPlaceUIWindow** ppDoc,
                             LPOLEINPLACEFRAMEINFO lpFrameInfo);

public:
    IOleClientSite* m_lpClientSite;
    BOOL m_bMark;
    BOOL m_bLock;
};
static_assert(sizeof(CRichEditCntrItem) == 0x100, "retail CRichEditCntrItem size");
static_assert(offsetof(CRichEditCntrItem,m_lpClientSite) == 0xf0, "retail CRichEditCntrItem::m_lpClientSite");
static_assert(offsetof(CRichEditCntrItem,m_bMark) == 0xf8, "retail CRichEditCntrItem::m_bMark");


//=============================================================================
// COleDocObjectItem - Active Document Container Item
//=============================================================================
class COleDocObjectItem : public COleClientItem {
    DECLARE_DYNAMIC(COleDocObjectItem)
public:
    COleDocObjectItem(COleDocument* pContainerDoc = nullptr);
    virtual ~COleDocObjectItem();

    BOOL IsDocObject() const;
    BOOL IsActive() const;
    // Borrowed until the current view is replaced or released.
    IOleDocumentView* GetActiveView() const;
    void Release(OLECLOSE closeOption = OLECLOSE_NOSAVE) override;
    HRESULT GetDocument(IUnknown** ppDocument);
    void ActivateAndShow();
    BOOL IsOpen() const;
    void OnActivateView();
    virtual BOOL OnPreparePrinting(void* pInfo);
    virtual void OnBeginPrinting(CDC* pDC, void* pInfo);
    virtual void OnPrint(CDC* pDC, void* pInfo);
    virtual void OnEndPrinting(CDC* pDC, void* pInfo);
    HRESULT ExecCommand(DWORD nCmdID, DWORD nCmdExecOpt = OLECMDEXECOPT_DONTPROMPTUSER,
                        const GUID* pguidCmdGroup = nullptr);

protected:
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
    void OnGetItemPosition(CRect& position) override;
    virtual CMenu* GetHelpMenu(UINT& position);

public:
    void OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) override;
    void OnRemoveMenus(CMenu* shared) override;

private:
    void ReleaseDocumentView();

public:
    struct XOleDocumentSite : IOleDocumentSite {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE ActivateMe(IOleDocumentView*) override;
    };

#pragma pack(push, 4)
    struct RetailTailStorage {
        CMenu* m_pHelpPopupMenu;                 // +0xf0; COleDocObjectItem ctor RVA 0x2557b0 (mfc140u)
        IOleDocumentView* m_pActiveView;          // +0xf8; ctor RVA 0x2557b0 (mfc140u)
        IPrint* m_pIPrint;                       // +0x100; ctor RVA 0x2557b0 (mfc140u)
        BOOL m_bInHelpMenu;                      // +0x108; ctor RVA 0x2557b0 (mfc140u)
        DWORD m_reserved_10c;                    // +0x10c; gap before interface part, ctor RVA 0x2557b0 (mfc140u)
        XOleDocumentSite m_xOleDocumentSite;     // interface part +0x110
    };
#pragma pack(pop)
    RetailTailStorage m_retailTail{};
};

//=============================================================================
// COleServerItem - OLE Server Item
//=============================================================================
class COleServerItem : public CDocItem {
    DECLARE_DYNAMIC(COleServerItem)
public:
    COleServerItem(COleServerDoc* pServerDoc, BOOL bAutoDelete = FALSE);
    virtual ~COleServerItem();

    // Drawing / rendering
    virtual BOOL OnDraw(CDC* pDC, CSize& rSize);
    virtual BOOL OnDrawEx(CDC* pDC, DVASPECT nDrawAspect, CSize& rSize);
    virtual BOOL OnGetExtent(DVASPECT nDrawAspect, CSize& rSize);
    virtual BOOL OnSetExtent(DVASPECT nDrawAspect, const CSize& size);

    // Data
    virtual void Serialize(CArchive& ar) override;
    COleDataSource* GetDataSource();
    void CopyToClipboard(BOOL bIncludeLink = FALSE);

    // Embedding support
    void NotifyChanged();
    BOOL IsConnected() const;

    // Document
    COleServerDoc* GetDocument() const;

public:
    COleServerDoc* m_pServerDoc;
    BOOL m_bAutoDelete;

protected:
    char _oleserveritem_padding[136];
};

//=============================================================================
// COleObjectFactory - OLE Class Factory
//=============================================================================
class COleObjectFactory : public CCmdTarget {
    DECLARE_DYNAMIC(COleObjectFactory)
public:
    COleObjectFactory();
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass,
                      BOOL bMultiInstance, const wchar_t* lpszProgID);
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass,
                      BOOL bMultiInstance, BOOL bFreeOnRelease, const wchar_t* lpszProgID);
    virtual ~COleObjectFactory();

    BOOL Register();
    void Revoke();
    BOOL IsRegistered() const;
    BOOL IsLicenseValid();
    static int RegisterAll();
    static BOOL PASCAL UpdateRegistryAll(BOOL bRegister = TRUE);
    static void PASCAL RevokeAll();
    BOOL Unregister();
    static BOOL PASCAL UnregisterAll();

    virtual CCmdTarget* OnCreateObject();
    virtual BOOL OnVerifyFile(LPCTSTR lpszFileName);
    virtual BOOL UpdateRegistry(BOOL bRegister = TRUE);
    virtual BOOL VerifyUserLicense();
    virtual BOOL VerifyLicenseKey(BSTR bstrKey);
    virtual BOOL GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey);

    CLSID GetClassID() const { return m_clsid; }
    const wchar_t* GetProgID() const { return m_lpszProgID; }

    // Connection points
    void ConnectTemplate(COleTemplateServer* pTemplate);
    COleTemplateServer* GetTemplate() const;

    void CommonConstruct(REFCLSID clsid, CRuntimeClass* pRuntimeClass,
                         BOOL bMultiInstance, BOOL bFreeOnRelease, const wchar_t* lpszProgID);

    // Nested COM class factory (implements IClassFactory2)
    class XClassFactory : public IClassFactory2 {
    public:
        explicit XClassFactory(COleObjectFactory* pOuter);

        // IUnknown
        STDMETHOD(QueryInterface)(REFIID riid, void** ppv);
        STDMETHOD_(ULONG, AddRef)();
        STDMETHOD_(ULONG, Release)();
        // IClassFactory
        STDMETHOD(CreateInstance)(IUnknown* pUnkOuter, REFIID riid, void** ppv);
        STDMETHOD(LockServer)(BOOL fLock);
        // IClassFactory2
        STDMETHOD(GetLicInfo)(LICINFO* pLicInfo);
        STDMETHOD(RequestLicKey)(DWORD dwReserved, BSTR* pbstrKey);
        STDMETHOD(CreateInstanceLic)(IUnknown* pUnkOuter, IUnknown* pUnkReserved,
                                     REFIID riid, BSTR bstrKey, void** ppv);

        COleObjectFactory* Outer() { return reinterpret_cast<COleObjectFactory*>(reinterpret_cast<BYTE*>(this)-0x80); }
    };

public:
    COleObjectFactory* m_pNextFactory;
    DWORD m_dwRegister;
    CLSID m_clsid;
    CRuntimeClass* m_pRuntimeClass;
    BOOL m_bMultiInstance;
    int m_nFlags;
    LPCTSTR m_lpszProgID;
    BYTE m_bLicenseChecked;
    BYTE m_bLicenseValid;
    BYTE m_bRegistered;
    BYTE m_bOAT;
    XClassFactory m_xClassFactory;
};
static_assert(sizeof(COleObjectFactory) == 0x88, "retail COleObjectFactory size");
static_assert(offsetof(COleObjectFactory,m_pNextFactory) == 0x40, "retail COleObjectFactory::m_pNextFactory");
static_assert(offsetof(COleObjectFactory,m_clsid) == 0x4c, "retail COleObjectFactory::m_clsid");
static_assert(offsetof(COleObjectFactory,m_lpszProgID) == 0x70, "retail COleObjectFactory::m_lpszProgID");
static_assert(offsetof(COleObjectFactory,m_xClassFactory) == 0x80, "retail COleObjectFactory::m_xClassFactory");


//=============================================================================
// COleTemplateServer - OLE Template Server
//=============================================================================
class COleTemplateServer : public COleObjectFactory {
    DECLARE_DYNAMIC(COleTemplateServer)
public:
    COleTemplateServer();
    virtual ~COleTemplateServer();

    void ConnectTemplate(REFCLSID clsid, CDocTemplate* pDocTemplate, BOOL bMultiInstance);
    CDocTemplate* GetDocTemplate() const { return m_pDocTemplate; }

    // Registration
    BOOL Register();
    BOOL Unregister();
    virtual void UpdateRegistry(OLE_APPTYPE nAppType = OAT_INPLACE_SERVER,
                               const wchar_t** rglpszRegister = nullptr,
                               const wchar_t** rglpszOverwrite = nullptr,
                               BOOL bRegister = TRUE);
    virtual CCmdTarget* OnCreateObject();
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);

public:
    CDocTemplate* m_pDocTemplate;

protected:
};
static_assert(sizeof(COleTemplateServer) == 0x90, "retail COleTemplateServer size");
static_assert(offsetof(COleTemplateServer,m_pDocTemplate) == 0x88, "retail COleTemplateServer::m_pDocTemplate");


//=============================================================================
// COleControlSite - OLE Control Site
//=============================================================================
class COleControlSite : public CCmdTarget {
    DECLARE_DYNAMIC(COleControlSite)
public:
    COleControlSite(COleControlContainer* pCtrlCont = nullptr);
    virtual ~COleControlSite();

    // Control management
    BOOL CreateControl(CWnd* pWndCtrl, REFCLSID clsid, const wchar_t* lpszWindowName,
                       DWORD dwStyle, const RECT& rect, UINT nID, CFile* pPersist = nullptr,
                       BOOL bStorage = FALSE, BSTR bstrLicKey = nullptr);
    BOOL CreateControl(CWnd* pWndCtrl, const wchar_t* lpszProgID,
                       DWORD dwStyle, const RECT& rect, UINT nID);
    virtual BOOL DestroyControl();

    // Activation
    void Activate(BOOL bActivate);
    void Deactivate();
    BOOL IsInPlaceActive() const;

    // Properties / Methods
    void SetProperty(DISPID dwDispID, VARTYPE vtProp, ...);
    void GetProperty(DISPID dwDispID, VARTYPE vtProp, void* pvProp);
    HRESULT InvokeHelper(DISPID dwDispID, WORD wFlags, VARTYPE vtRet,
                         void* pvRet, const BYTE* pbParamInfo, ...);
    HRESULT InvokeHelperV(DISPID dwDispID, WORD wFlags, VARTYPE vtRet,
                          void* pvRet, const BYTE* pbParamInfo, va_list argList);

    // Ambient properties
    BOOL GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp);

    // Extended control features
    void ShowPropertyFrame();
    void EnableWindow(BOOL bEnable);

    // CWnd wrapper
    CWnd* GetWindow() const;
    long GetWindow(HWND__** phWnd);
    COleControlContainer* GetContainer() const;
    long GetContainer(IOleContainer** ppContainer);
    COleControl* GetControl() const;

    // IOleControlSite / IDispatch support
    LPOLEOBJECT GetOleObject();
    LPOLEINPLACEOBJECT GetInPlaceObject();
    LPDISPATCH GetDispatch();

public:
    COleControlContainer* m_pCtrlCont;
    COleControl* m_pControl;
    LPOLEOBJECT m_lpObject;
    LPOLEINPLACEOBJECT m_lpInPlaceObject;
    LPDISPATCH m_lpDispatch;
    HWND m_hWnd;
    BOOL m_bInPlaceActive;
    DWORD m_dwStyle;

public:
    // Retail state beyond the compact public prefix overlays the existing
    // 296-byte tail. Embedded CString/VARIANT/dispatch-driver values are raw
    // storage only; their constructors are not added to this compact class.
    // RetailCOleControlSiteLayout and per-field offset assertions live in the
    // OLE support/family sources. Evidence is cited beside each overlay field.
    struct RetailTailStorage {
        BYTE m_reserved_78[8];                  // through +0x80; ctor RVA 0x2394e0 (mfc140u)
        LPOLEOBJECT m_pObject;                  // +0x80; ctor RVA 0x2394e0 (mfc140u)
        LPOLEINPLACEOBJECT m_pInPlaceObject;    // +0x88; ctor RVA 0x2394e0 (mfc140u)
        void* m_pActiveObject;                  // +0x90; ctor RVA 0x2394e0 (mfc140u)
        void* m_pWindowlessObject;              // +0x98; ctor RVA 0x2394e0 (mfc140u)
        DWORD m_dwEventSink;                    // +0xa0; CreateControlCommon RVA 0x239c90 (mfc140u)
        DWORD m_dwPropNotifySink;               // +0xa4; CreateControlCommon RVA 0x239c90 (mfc140u)
        DWORD m_dwStyleMask;                    // +0xa8; CreateControlCommon RVA 0x239c90 (mfc140u)
        DWORD m_dwStyleRetail;                  // +0xac; CreateControlCommon RVA 0x239c90 (mfc140u)
        DWORD m_dwMiscStatus;                   // +0xb0; ctor RVA 0x2394e0 (mfc140u)
        BOOL m_bIsWindowless;                   // +0xb4; GetStyle entry RVA 0x23b820 (mfc140u)
        CONTROLINFO m_ctlInfo;                  // +0xb8; GetControlInfo RVA 0x23b1b0 (mfc140u)
        BOOL m_bIgnoreNotify;                   // +0xd0; ctor RVA 0x2394e0 (mfc140u)
        DWORD m_dwNotifyDBEvents;               // +0xd4; CreateControlCommon RVA 0x239c90 (mfc140u)
        void* m_pDataSourceControl;             // +0xd8; ctor RVA 0x2394e0 (mfc140u)
        void* m_pBindings;                      // +0xe0; ctor RVA 0x2394e0 (mfc140u)
        void* m_pDSCSiteOrRowSource;            // +0xe8; ctor RVA 0x2394e0 (mfc140u)
        DISPID m_defdispid;                     // +0xf0; ctor RVA 0x2394e0 (mfc140u)
        UINT m_dwType;                          // +0xf4; retail afxocc.h member order
        void* m_strDataFieldStorage;            // CString +0xf8; ctor RVA 0x2394e0 (mfc140u)
        BOOL m_bIsDirty;                        // +0x100; retail afxocc.h member order
        DWORD m_reserved_104;                   // +0x104; alignment before VARIANT
        BYTE m_varResult[0x18];                 // VARIANT +0x108; VariantInit clears 0x18 bytes, ctor RVA 0x2394e0 (mfc140u)
        void* m_dispDriverStorage[2];           // COleDispatchDriver +0x120 (lpDispatch, +0x128 m_bAutoRelease); ctor RVA 0x2394e0 (mfc140u)
        CDC* m_pDC;                             // +0x130; ctor RVA 0x2394e0 (mfc140u)
        void* m_xOleClientSiteVftable;          // interface part +0x138; ctor RVA 0x2394e0 (mfc140u)
        void* m_xOleIPSiteVftable;              // interface part +0x140; ctor RVA 0x2394e0 (mfc140u)
        void* m_xOleControlSiteVftable;          // interface part +0x148; ctor RVA 0x2394e0 (mfc140u)
        void* m_xAmbientPropsVftable;            // interface part +0x150; ctor RVA 0x2394e0 (mfc140u)
        void* m_xPropertyNotifySinkVftable;      // interface part +0x158; ctor RVA 0x2394e0 (mfc140u)
        void* m_xEventSinkVftable;               // interface part +0x160; ctor RVA 0x2394e0 (mfc140u)
        void* m_xBoundObjectSiteVftable;         // interface part +0x168; ctor RVA 0x2394e0 (mfc140u)
        void* m_xNotifyDBEventsVftable;          // interface part +0x170; ctor RVA 0x2394e0 (mfc140u)
        void* m_xRowsetNotifyVftable;            // interface part +0x178; ctor RVA 0x2394e0 (mfc140u)
    };
    union {
        RetailTailStorage m_retailTail;
        char _olecontrolsite_padding[0x180 - 0x78];   // retail sizeof 0x180
    };
};

//=============================================================================
// COleControlContainer - OLE Control Container
//=============================================================================
class COleControlContainer : public CCmdTarget {
    DECLARE_DYNAMIC(COleControlContainer)
public:
    COleControlContainer(CWnd* pWnd);
    virtual ~COleControlContainer();

    COleControlSite* CreateSite(COleControlContainer* pCtrlCont);
    BOOL DeleteSite(COleControlSite* pSite);
    COleControlSite* FindItem(UINT nID) const;

    CWnd* GetWnd() const { return m_pWnd; }

public:
    CWnd* m_pWnd;
    CMapPtrToPtr m_siteMap;
    CPtrList m_listSitesOrWnds;
    COLORREF m_crBack;
    COLORREF m_crFore;
    IFont* m_pOleFont;
    COleControlSite* m_pSiteUIActive;
    COleControlSite* m_pSiteCapture;
    COleControlSite* m_pSiteFocus;
    int m_nWindowlessControls;
    void* const* m_xOleIPFrame;   // IOleInPlaceFrame interface part
    void* const* m_xOleContainer; // IOleContainer interface part
};
static_assert(sizeof(COleControlContainer) == 0xf8, "retail COleControlContainer size");
static_assert(offsetof(COleControlContainer,m_siteMap) == 0x48, "retail COleControlContainer::m_siteMap");
static_assert(offsetof(COleControlContainer,m_listSitesOrWnds) == 0x80, "retail COleControlContainer::m_listSitesOrWnds");
static_assert(offsetof(COleControlContainer,m_pOleFont) == 0xc0, "retail COleControlContainer::m_pOleFont");
static_assert(offsetof(COleControlContainer,m_xOleContainer) == 0xf0, "retail COleControlContainer::m_xOleContainer");


//=============================================================================
// COleIPFrameWnd - OLE In-place Frame Window
//=============================================================================
extern "C" int __cdecl impl__OnCreate_COleIPFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(COleIPFrameWnd*, CREATESTRUCTW*);
extern "C" void __cdecl impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd*);
class COleIPFrameWnd : public CFrameWnd {
    DECLARE_DYNCREATE(COleIPFrameWnd)
public:
    COleIPFrameWnd();
    virtual ~COleIPFrameWnd();
    BOOL LoadFrame(UINT resourceId, DWORD style, CWnd* parent, CCreateContext* context) override;
    void RecalcLayout(BOOL notify = TRUE) override;
    virtual void RepositionFrame(LPCRECT position, LPCRECT clip);
    RECT GetInPlacePosition() const;
    RECT GetInPlaceClipRect() const;
    HRESULT BuildSharedMenu(BOOL docObject = FALSE);
    HRESULT InstallSharedMenu(IOleInPlaceFrame* container, BOOL docObject);
    HRESULT SetSharedMenuActive(BOOL active);
    void SetInPlaceControlBarFrames(COleCntrFrameWnd* main, COleCntrFrameWnd* document,
                                    IOleInPlaceUIWindow* documentWindow, const OLEINPLACEFRAMEINFO& info);
    void RecalcContainerControlBars(CFrameWnd* frame);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    virtual BOOL OnCreateAggregates();
    virtual BOOL OnCreateControlBars(CFrameWnd* pWndFrame, CFrameWnd* pWndDoc);
    virtual void OnRequestPositionChange(LPCRECT lpRect);
    virtual HMENU GetInPlaceMenu();
    void DestroySharedMenu();

    // Command UI update handlers
    void OnUpdateControlBarMenu(CCmdUI* pCmdUI);

    COleResizeBar* m_pResizeBar;

protected:
    friend int __cdecl impl__OnCreate_COleIPFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(COleIPFrameWnd*, CREATESTRUCTW*);
    friend void __cdecl impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd*);
    int OnCreate(CREATESTRUCTW* creation);
    LRESULT OnInPlaceIdleUpdate(WPARAM, LPARAM);
    char _oleipframewnd_padding[160];
};

//=============================================================================
// COleConnPtContainer - OLE Connection Point Container
//=============================================================================
class COleConnPtContainer {
public:
    COleConnPtContainer();
    ~COleConnPtContainer();
    alignas(void*) char _oleconnptcontainer_padding[sizeof(void*)];
};

//=============================================================================
// CEnumOleVerb - native OLE verb enumerator
//=============================================================================
class CEnumOleVerb : public CCmdTarget {
public:
    CEnumOleVerb();
    ~CEnumOleVerb() override;
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
    virtual BOOL OnNext(void* value);
    virtual BOOL OnSkip();
    virtual void OnReset();
    virtual void* OnClone();
    void SetVerbs(OLEVERB* verbs,ULONG count);
    IEnumOLEVERB* Interface();
    size_t m_elementSize;                     // +0x40
    CEnumOleVerb* m_clonedFrom;               // +0x48
    OLEVERB* m_verbs;                         // +0x50
    ULONG m_position,m_count;                // +0x58/+0x5c
    BOOL m_needFree;DWORD m_enumPadding;      // +0x60
    void* const* m_enumTable;                 // +0x68
};
static_assert(sizeof(CEnumOleVerb)==0x70,"native verb enumerator size");

// Native message-map records used by CCmdTarget's OLE verb walker.
#define ON_STDOLEVERB(verb, memberFxn) \
    {0xc002,0,static_cast<UINT>(verb),static_cast<UINT>(verb),static_cast<UINT>(-1), \
     (AFX_PMSG)(BOOL (AFXAPI CCmdTarget::*)(MSG*,HWND,const RECT*))&memberFxn},
#define ON_OLEVERB(resource, memberFxn) \
    {0xc002,0,1,1,resource, \
     (AFX_PMSG)(BOOL (AFXAPI CCmdTarget::*)(MSG*,HWND,const RECT*))&memberFxn},

//=============================================================================
// CEnumFormatEtc - FORMATETC Enumerator
//=============================================================================
struct IEnumVOID : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Next(ULONG,void*,ULONG*)=0;
    virtual HRESULT STDMETHODCALLTYPE Skip(ULONG)=0;
    virtual HRESULT STDMETHODCALLTYPE Reset()=0;
    virtual HRESULT STDMETHODCALLTYPE Clone(IEnumVOID**)=0;
};
class CEnumArray : public CCmdTarget {
public:
    CEnumArray(size_t,const void*,UINT,BOOL);
    ~CEnumArray() override;
protected:
    virtual BOOL OnNext(void*);
    virtual BOOL OnSkip();
    virtual void OnReset();
    virtual CEnumArray* OnClone();
public:
    size_t m_nSizeElem;
    CEnumArray* m_pClonedFrom;
    const void* m_pvEnum;
    UINT m_nCurPos,m_nSize;
    BOOL m_bNeedFree;
    class XEnumVOID : public IEnumVOID {
    public:
        STDMETHOD(QueryInterface)(REFIID,void**);
        STDMETHOD_(ULONG,AddRef)();
        STDMETHOD_(ULONG,Release)();
        STDMETHOD(Next)(ULONG,void*,ULONG*);
        STDMETHOD(Skip)(ULONG);
        STDMETHOD(Reset)();
        STDMETHOD(Clone)(IEnumVOID**);
    } m_xEnumVOID;
};
static_assert(sizeof(CEnumArray)==0x70 && offsetof(CEnumArray,m_nSizeElem)==0x40 &&
              offsetof(CEnumArray,m_pClonedFrom)==0x48 && offsetof(CEnumArray,m_pvEnum)==0x50 &&
              offsetof(CEnumArray,m_nCurPos)==0x58 && offsetof(CEnumArray,m_nSize)==0x5c &&
              offsetof(CEnumArray,m_bNeedFree)==0x60 && offsetof(CEnumArray,m_xEnumVOID)==0x68,
              "native CEnumArray layout");
namespace openmfc { namespace detail { struct EnumFormatAccess; } }
class CEnumFormatEtc : public CEnumArray {
    friend struct openmfc::detail::EnumFormatAccess;
public:
    CEnumFormatEtc();
    ~CEnumFormatEtc() override;
protected:
    BOOL OnNext(void*) override;
public:
    void AddFormat(const FORMATETC*);
    void AddFormat(const FORMATETC& format){AddFormat(&format);}
    IEnumFORMATETC* Interface(){return reinterpret_cast<IEnumFORMATETC*>(&m_xEnumVOID);}
    HRESULT QueryInterface(REFIID iid,void** out){return m_xEnumVOID.QueryInterface(iid,out);}
    ULONG AddRef(){return m_xEnumVOID.AddRef();}
    ULONG Release(){return m_xEnumVOID.Release();}
    HRESULT Next(ULONG count,FORMATETC* out,ULONG* fetched){return m_xEnumVOID.Next(count,out,fetched);}
    HRESULT Skip(ULONG count){return m_xEnumVOID.Skip(count);}
    HRESULT Reset(){return m_xEnumVOID.Reset();}
    HRESULT Clone(IEnumFORMATETC** out){return m_xEnumVOID.Clone(reinterpret_cast<IEnumVOID**>(out));}
    UINT m_nMaxSize;
protected:
    static const AFX_INTERFACEMAP* AFXAPI GetThisInterfaceMap();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
};
static_assert(sizeof(CEnumFormatEtc)==0x78 && offsetof(CEnumFormatEtc,m_nMaxSize)==0x70,
              "native FORMATETC enumerator layout");

//=============================================================================
// COleControlSiteOrWnd - OLE Control Site or Window wrapper
//=============================================================================
class COleControlSiteOrWnd {
public:
    HWND GetSafeHwnd() const;
    DWORD GetStyle() const;
    DWORD GetExStyle() const;
    COleControlSiteOrWnd() : m_hWnd(nullptr), m_pSite(nullptr), m_bAutoRadioButton(FALSE) {}
    COleControlSiteOrWnd(HWND wnd, BOOL radio) : m_hWnd(wnd), m_pSite(nullptr), m_bAutoRadioButton(radio) {}
    explicit COleControlSiteOrWnd(COleControlSite* site) : m_hWnd(nullptr), m_pSite(site), m_bAutoRadioButton(FALSE) {}
    ~COleControlSiteOrWnd();
    HWND m_hWnd;
    COleControlSite* m_pSite;
    BOOL m_bAutoRadioButton;
};
static_assert(sizeof(COleControlSiteOrWnd) == 0x18, "retail COleControlSiteOrWnd size");
static_assert(offsetof(COleControlSiteOrWnd,m_hWnd) == 0x0, "retail COleControlSiteOrWnd::m_hWnd");
static_assert(offsetof(COleControlSiteOrWnd,m_pSite) == 0x8, "retail COleControlSiteOrWnd::m_pSite");
static_assert(offsetof(COleControlSiteOrWnd,m_bAutoRadioButton) == 0x10, "retail COleControlSiteOrWnd::m_bAutoRadioButton");


//=============================================================================
// OLE Dialog Base Class
//=============================================================================
class COleDialog : public CDialog {
    DECLARE_DYNAMIC(COleDialog)
public:
    COleDialog(UINT nIDTemplate, CWnd* pParentWnd = nullptr);
    explicit COleDialog(CWnd* pParentWnd);
    virtual ~COleDialog();
    int MapResult(UINT nResult);
    char _olediag_padding[8];
};

//=============================================================================
// COleBusyDialog - OLE Server Busy Dialog
//=============================================================================
class COleBusyDialog : public COleDialog {
    DECLARE_DYNAMIC(COleBusyDialog)
public:
    COleBusyDialog(HTASK hTaskBusy, BOOL bNotResponding = FALSE,
                   DWORD dwFlags = 0, CWnd* pParentWnd = nullptr);
    virtual ~COleBusyDialog();

    intptr_t DoModal();
    OLEUIBUSYW* GetOleUIBusy() { return &m_bz; }

public:
    OLEUIBUSYW m_bz;
    DWORD m_dwFlags;

protected:
};

//=============================================================================
// COleChangeIconDialog - OLE Change Icon Dialog
//=============================================================================
class COleChangeIconDialog : public COleDialog {
    DECLARE_DYNAMIC(COleChangeIconDialog)
public:
    COleChangeIconDialog(COleClientItem* pItem, DWORD dwFlags = CIF_SELECTCURRENT,
                         CWnd* pParentWnd = nullptr);
    virtual ~COleChangeIconDialog();

    intptr_t DoModal();
    int DoChangeIcon(COleClientItem* pItem);
    OLEUICHANGEICONW* GetOleUIChangeIcon() { return &m_ci; }

public:
    // Faithful MSVC layout: COleDialog (312) + OLEUICHANGEICONW m_ci@312 only,
    // total 928. dwFlags/the item live inside m_ci (m_ci.dwFlags etc.).
    OLEUICHANGEICONW m_ci;
};

//=============================================================================
// COleChangeSourceDialog - OLE Change Source Dialog
//=============================================================================
class COleChangeSourceDialog : public COleDialog {
    DECLARE_DYNAMIC(COleChangeSourceDialog)
public:
    COleChangeSourceDialog(COleClientItem* pItem, DWORD dwFlags = 0,
                           CWnd* pParentWnd = nullptr);
    virtual ~COleChangeSourceDialog();

    intptr_t DoModal();
    OLEUICHANGESOURCEW* GetOleUIChangeSource() { return &m_cs; }
    CString GetDisplayName();
    CString GetFrom();
    CString GetTo();
    virtual void PreInitDialog();

public:
    OLEUICHANGESOURCEW m_cs;
    DWORD m_dwFlags;
    COleClientItem* m_pItem;

protected:
    char _olechangesourcedialog_padding[32];
};

//=============================================================================
// COleConvertDialog - OLE Convert Dialog
//=============================================================================
class COleConvertDialog : public COleDialog {
    DECLARE_DYNAMIC(COleConvertDialog)
public:
    COleConvertDialog(COleClientItem* pItem, DWORD dwFlags = CF_SELECTCONVERTTO,
                      CLSID* pClassID = nullptr, CWnd* pParentWnd = nullptr);
    virtual ~COleConvertDialog();

    intptr_t DoModal();
    OLEUICONVERTW* GetOleUIConvert() { return &m_cv; }
    CLSID GetClassID() const;
    BOOL IsConvertTo() const;
    BOOL IsActivateAs() const;
    CString GetDisplayIcon() const;
    int DoConvert(COleClientItem* pItem);
    UINT GetSelectionType() const;

public:
    // Faithful MSVC layout: COleDialog (312) + OLEUICONVERTW m_cv@312 only,
    // total 504. dwFlags/the item live inside m_cv (m_cv.dwFlags etc.).
    OLEUICONVERTW m_cv;
};

//=============================================================================
// COleInsertDialog - OLE Insert Object Dialog
//=============================================================================
class COleInsertDialog : public COleDialog {
    DECLARE_DYNAMIC(COleInsertDialog)
public:
    COleInsertDialog(DWORD dwFlags = IOF_SELECTCREATENEW,
                     CWnd* pParentWnd = nullptr);
    virtual ~COleInsertDialog();

    virtual __int64 DoModal();
    __int64 DoModal(unsigned long);
    OLEUIINSERTOBJECTW* GetOleUIInsertObject() { return &m_io; }

    // Helpers
    CLSID GetClassID() const;
    CString GetPathName() const;
    BOOL IsCreateNew() const;
    BOOL IsDisplayAsIcon() const;
    int CreateItem(COleClientItem* pItem);
    COleClientItem* CreateItem(COleDocument* pDoc = nullptr);
    void GetIconMetafile(HGLOBAL* phMetaPict);
    UINT GetSelectionType() const;
    void AddClassIDToList(CLSID*& rgclsid, int& nCount, int& nAlloc, CLSID* pClassID);

public:
    OLEUIINSERTOBJECTW m_io;
    DWORD m_dwFlags;

protected:
    char _oleinsertdialog_padding[512];
};

//=============================================================================
// COleLinksDialog - OLE Edit Links Dialog
//=============================================================================
class COleLinksDialog : public COleDialog {
    DECLARE_DYNAMIC(COleLinksDialog)
public:
    COleLinksDialog(COleDocument* pDoc, CView* pView = nullptr,
                    DWORD dwFlags = 0, CWnd* pParentWnd = nullptr);
    virtual ~COleLinksDialog();

    intptr_t DoModal();
    OLEUIEDITLINKSW* GetOleUIEditLinks() { return &m_el; }

public:
    OLEUIEDITLINKSW m_el;
    DWORD m_dwFlags;
    COleDocument* m_pDoc;

protected:
    char _olelinksdialog_padding[32];
};

//=============================================================================
// COlePasteSpecialDialog - OLE Paste Special Dialog
//=============================================================================
class COlePasteSpecialDialog : public COleDialog {
    DECLARE_DYNAMIC(COlePasteSpecialDialog)
public:
    COlePasteSpecialDialog(DWORD dwFlags = PSF_SELECTPASTE,
                           COleDataObject* pDataObject = nullptr,
                           CWnd* pParentWnd = nullptr);
    virtual ~COlePasteSpecialDialog();

    intptr_t DoModal();
    OLEUIPASTESPECIALW* GetOleUIPasteSpecial() { return &m_ps; }

    // Helpers
    CLSID GetClassID() const;
    BOOL IsPasteLink() const;
    int CreateItem(COleClientItem* pItem);
    COleClientItem* CreateItem(COleDocument* pDoc);
    UINT GetSelectionType() const;
    void AddFormat(const FORMATETC& formatEtc, wchar_t* lpszFormat,
                   wchar_t* lpszResult, DWORD flags);
    void AddFormat(UINT cfFormat, TYMED tymed, UINT nFormatID,
                   BOOL bEnableIcon, BOOL bLink);
    OLEUIPASTEFLAG AddLinkEntry(UINT nFormatID);
    void AddStandardFormats(BOOL bEnableLink = TRUE);

public:
    OLEUIPASTESPECIALW m_ps;
    DWORD m_dwFlags;
    COleDataObject* m_pDataObject;

protected:
    char _olepastepecialdialog_padding[16];
};

//=============================================================================
// COlePropertiesDialog - OLE Properties Dialog
//=============================================================================
class COlePropertiesDialog : public COleDialog {
    DECLARE_DYNAMIC(COlePropertiesDialog)
public:
    COlePropertiesDialog(COleClientItem* pItem, UINT nScaleMin = 10, UINT nScaleMax = 500,
                         CWnd* pParentWnd = nullptr);
    virtual ~COlePropertiesDialog();

    intptr_t DoModal();
    OLEUIOBJECTPROPSW* GetOleUIObjectProps() { return &m_op; }

public:
    OLEUIOBJECTPROPSW m_op;
    COleClientItem* m_pItem;

protected:
    char _olepropertiesdialog_padding[328];
};

//=============================================================================
// COleUpdateDialog - OLE Update Links Dialog
//=============================================================================
class COleUpdateDialog : public COleDialog {
    DECLARE_DYNAMIC(COleUpdateDialog)
public:
    COleUpdateDialog(COleDocument* pDoc, BOOL bUpdateLinks = TRUE,
                     BOOL bUpdateEmbeddings = FALSE, CWnd* pParentWnd = nullptr);
    virtual ~COleUpdateDialog();

    intptr_t DoModal();

protected:
    COleDocument* m_pDoc;
    BOOL m_bUpdateLinks;
    BOOL m_bUpdateEmbeddings;

    char _oleupdatedialog_padding[112];
};

//=============================================================================
// CFontHolder - font wrapper embedded by value in COleControl
//=============================================================================
// Layout harvested from retail with /d1reportSingleClassLayoutCFontHolder:
//   0 m_pFont, 8 m_dwConnectCookie (+4 pad), 16 m_pNotify  => sizeof 24.
// No vtable in retail, so this must not gain virtual functions.
class CFontHolder {
public:
    CFontHolder(IPropertyNotifySink* pNotify = nullptr)
        : m_pFont(nullptr), m_dwConnectCookie(0), m_pNotify(pNotify) {}

    IFontDisp*           m_pFont;            // 0x00
    DWORD                m_dwConnectCookie;  // 0x08 (+4 tail pad)
    IPropertyNotifySink* m_pNotify;          // 0x10
};                                           // sizeof 24

//=============================================================================
// COleControl - ActiveX Control Base Class
//=============================================================================
class COleControl : public CWnd {
    DECLARE_DYNAMIC(COleControl)
public:
    // Nested control data source
    class CControlDataSource {
    public:
        CControlDataSource(COleControl*);
        char _pad[16];
    };

    COleControl();
    virtual ~COleControl();

    // Control creation
    BOOL CreateControl(REFCLSID clsid, const wchar_t* lpszWindowName,
                       DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                       UINT nID, CFile* pPersist = nullptr, BOOL bStorage = FALSE,
                       BSTR bstrLicKey = nullptr);
    BOOL CreateControl(const wchar_t* lpszProgID, const wchar_t* lpszWindowName,
                       DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                       UINT nID, CFile* pPersist = nullptr, BOOL bStorage = FALSE,
                       BSTR bstrLicKey = nullptr);

    // Licensing
    BOOL GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey);
    static BSTR PASCAL GetLicenseKey(REFCLSID clsid);
    virtual BOOL VerifyUserLicense();
    virtual BOOL VerifyLicenseKey(BSTR bstrKey);
    BOOL SetLicenseKey(const wchar_t* lpszLicenseKey);

    // Persistence
    void Serialize(CArchive& ar) override;
    BOOL DoPropExchange(CPropExchange* pPX);
    virtual void DoDataExchange(void* pDX);
    virtual void OnResetState();
    virtual DWORD GetControlFlags();
    virtual BOOL OnSetExtent(DVASPECT dwDrawAspect, const SIZE& size);
    virtual BOOL OnGetExtent(DVASPECT dwDrawAspect, SIZE& size);
    virtual BOOL OnMapPropertyToPage(DISPID dispid, CLSID* pclsid, BOOL* pbPageOptional);

    // Ambient properties
    BOOL GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp);
    COLORREF AmbientBackColor();
    COLORREF AmbientForeColor();
    COLORREF AmbientAppearance();
    OLE_COLOR AmbientBackColorOle();
    OLE_COLOR AmbientForeColorOle();
    IFontDisp* AmbientFont();
    IDispatch* AmbientFontDisp();
    short AmbientTextAlign();
    BOOL AmbientUserMode();
    BOOL AmbientUIDead();
    BOOL AmbientShowGrabHandles();
    BOOL AmbientShowHatching();
    CString AmbientDisplayName();
    BOOL AmbientDisplayAsDefault();
    BOOL AmbientAutoClip();
    BOOL AmbientSupportsMnemonics();
    CString AmbientScaleUnits();
    unsigned long AmbientLocaleID();

    // Events
    void FireEvent(DISPID dispId, BYTE* pbParams, ...);
    void FireEventV(DISPID dispId, BYTE* pbParams, va_list argList);
    void FireClick();
    void FireDblClick();
    void FireKeyDown(USHORT* pnChar, short nShiftState);
    void FireKeyPress(USHORT* pnChar);
    void FireKeyUp(USHORT* pnChar, short nShiftState);
    void FireMouseDown(short nButton, short nShiftState, long x, long y);
    void FireMouseMove(short nButton, short nShiftState, long x, long y);
    void FireMouseUp(short nButton, short nShiftState, long x, long y);
    void FireReadyStateChange();

    // Stock properties
    COLORREF GetBackColor() const;
    void SetBackColor(COLORREF clr);
    COLORREF GetForeColor() const;
    void SetForeColor(COLORREF clr);
    BOOL GetEnabled() const;
    void SetEnabled(BOOL bEnabled);
    void* InternalGetFont() { return nullptr; }
    void SetFont(LPFONTDISP pFontDisp);
    void SetFont(CFont* pFont);
    unsigned int GetHwnd();
    void SetHwnd(HWND hWnd);
    OLE_COLOR GetBackColorOle() const;
    OLE_COLOR GetForeColorOle() const;
    void SetBackColorOle(OLE_COLOR clr);
    void SetForeColorOle(OLE_COLOR clr);
    short GetAppearance() const;
    void SetAppearance(short nAppearance);
    short GetBorderStyle() const;
    void SetBorderStyle(short nBorderStyle);
    wchar_t* GetText();
    const CString& InternalGetText();
    void SetText(const wchar_t* lpszText);
    void GetText(CString& strText) const;
    long GetReadyState() const;

    // Control state
    BOOL IsOptimizedDraw() const;
    void SetInitialSize(int cx, int cy);
    BOOL IsSubclassedControl();
    void SetModifiedFlag(BOOL bModified = TRUE);
    BOOL GetModifiedFlag() const;
    ULONG InternalAddRef();
    ULONG InternalRelease();
    ULONG InternalQueryInterface(REFIID riid, void** ppv);
    void GetControlSize(int* pCX, int* pCY);
    BOOL SetControlSize(int cx, int cy);
    virtual void OnSetClientSite();
    virtual void OnGetControlInfo(LPCONTROLINFO pControlInfo);
    virtual BOOL OnMnemonic(LPMSG pMsg);
    virtual void OnAmbientPropertyChange(DISPID dispid);
    void BoundPropertyChanged(DISPID dispid);
    BOOL BoundPropertyRequestEdit(DISPID dispid);
    void InvalidateControl(LPCRECT lpRect = nullptr, BOOL bErase = TRUE);

    // Property pages
    virtual int OnProperties(MSG* pMsg, HWND hWnd, const RECT* lpRect);
    void ShowPropertyPages();
    int GetPropertyPageCount() const;
    BOOL IsPropertyPage(LPUNKNOWN lpUnk);

    // Connection points
    BOOL CanCreateConnectionPoints();
    void EnableConnectionPoints();
    BOOL IsConnectionPointEnabled(REFIID riid);
    void FirePropChanged(DISPID dispid);

    // Message handling
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    virtual void OnDraw(CDC* pDC, const CRect& rcBounds, const CRect& rcInvalid);

    // Window
    virtual LONG OnPosRectChange(LPCRECT lprcPosRect);
    virtual BOOL OnSetObjectRects(LPCRECT lprcPosRect, LPCRECT lprcClipRect);
    virtual void OnClose(DWORD dwSaveOption);
    CWnd* SetCapture();
    BOOL ReleaseCapture();
    void BringWindowToTop();
    void MoveWindow(int X, int Y, int nWidth, int nHeight, BOOL bRepaint = TRUE);
    void MoveWindow(LPCRECT lpRect, BOOL bRepaint = TRUE);

public:
    // Data members transcribed from the retail mfc140u layout, harvested with
    // cl.exe /d1reportSingleClassLayoutCOleControl against the shipping MFC
    // headers. Offsets in the comments are absolute and are asserted in
    // phase4/src/olecore.cpp; sizeof(COleControl) must stay 912.
    //
    // The previous member set (m_pContainer, a COleControlSite* m_pControlSite,
    // and CSize extents) was invented: it produced the right total size only
    // because of a trailing padding blob, so every member landed at the wrong
    // offset for a real MFC client. The two members with no retail counterpart
    // (the owning container and OpenMFC's own site object) now live in the
    // OleControlState side table keyed by `this`.
    const IID*          m_piidPrimary;              // 0x0E8 232
    const IID*          m_piidEvents;               // 0x0F0 240
    DWORD               m_dwVersionLoaded;          // 0x0F8 248 (+4 tail pad)
    COleDispatchDriver  m_ambientDispDriver;        // 0x100 256 (16 bytes)
    int                 m_cEventsFrozen;            // 0x110 272 (+4 tail pad)
    union {                                         // 0x118 280
        CWnd*           m_pWndOpenFrame;
        void*           m_pRectTracker;             // CRectTracker* in retail
    };
    CRect               m_rcPos;                    // 0x120 288
    CRect               m_rcBounds;                 // 0x130 304
    CPoint              m_ptOffset;                 // 0x140 320
    long                m_cxExtent;                 // 0x148 328  (retail: long,
    long                m_cyExtent;                 // 0x14C 332   not CSize)
    CWnd*               m_pReflect;                 // 0x150 336
    UINT                m_nIDTracking;              // 0x158 344
    UINT                m_nIDLastMessage;           // 0x15C 348

    // 0x160 352: a single 4-byte bitfield word in retail. Bit positions are
    // load-bearing for any client that reads control state directly.
    unsigned m_bAutoMenuEnable       : 1;   // bit  0
    unsigned m_bFinalReleaseCalled   : 1;   // bit  1
    unsigned m_bModified             : 1;   // bit  2
    unsigned m_bCountOnAmbients      : 1;   // bit  3
    unsigned m_iButtonState          : 3;   // bits 4-6
    unsigned m_iDblClkState          : 3;   // bits 7-9
    unsigned m_bInPlaceActive        : 1;   // bit 10
    unsigned m_bUIActive             : 1;   // bit 11
    unsigned m_bPendingUIActivation  : 1;   // bit 12
    unsigned m_bOpen                 : 1;   // bit 13
    unsigned m_bChangingExtent       : 1;   // bit 14
    unsigned m_bConvertVBX           : 1;   // bit 15
    unsigned m_bSimpleFrame          : 1;   // bit 16
    unsigned m_bUIDead               : 1;   // bit 17
    unsigned m_bInitialized          : 1;   // bit 18
    unsigned m_bAutoClip             : 1;   // bit 19
    unsigned m_bMsgReflect           : 1;   // bit 20
    unsigned m_bInPlaceSiteEx        : 1;   // bit 21
    unsigned m_bInPlaceSiteWndless   : 1;   // bit 22
    unsigned m_bNoRedraw             : 1;   // bit 23
    unsigned m_bOptimizedDraw        : 1;   // bit 24

    OLE_COLOR           m_clrBackColor;             // 0x164 356
    OLE_COLOR           m_clrForeColor;             // 0x168 360 (+4 tail pad)
    CString             m_strText;                  // 0x170 368
    CFontHolder         m_font;                     // 0x178 376 (24 bytes)
    HFONT               m_hFontPrev;                // 0x190 400
    short               m_sAppearance;              // 0x198 408
    short               m_sBorderStyle;             // 0x19A 410
    BOOL                m_bEnabled;                 // 0x19C 412
    long                m_lReadyState;              // 0x1A0 416 (+4 tail pad)

    // Interface pointers held by the control. Typed as void* where OpenMFC does
    // not yet model the interface; the slot width is what the ABI fixes.
    void*               m_pUIActiveInfo;            // 0x1A8 424
    IUnknown*           m_pDefIUnknown;             // 0x1B0 432
    void*               m_pAdviseInfo;              // 0x1B8 440
    void*               m_pDefIPersistStorage;      // 0x1C0 448
    void*               m_pDefIViewObject;          // 0x1C8 456
    void*               m_pDefIOleCache;            // 0x1D0 464
    IOleClientSite*     m_pClientSite;              // 0x1D8 472
    union {                                         // 0x1E0 480
        void*           m_pInPlaceSite;
        void*           m_pInPlaceSiteEx;
        void*           m_pInPlaceSiteWndless;
    };
    void*               m_pControlSite;             // 0x1E8 488 (IOleControlSite*)
    IOleAdviseHolder*   m_pOleAdviseHolder;         // 0x1F0 496
    IDataAdviseHolder*  m_pDataAdviseHolder;        // 0x1F8 504
    void*               m_pSimpleFrameSite;         // 0x200 512
    void*               m_pInPlaceFrame;            // 0x208 520
    OLEINPLACEFRAMEINFO m_frameInfo;                // 0x210 528 (32 bytes)
    void*               m_pInPlaceDoc;              // 0x230 560
    void*               m_pDataSource;              // 0x238 568
    BOOL                m_bDataPathPropertiesLoaded;// 0x240 576
    DWORD               m_dwDataPathVersionToReport;// 0x244 580

    // Nested BEGIN_INTERFACE_PART sub-objects. Each is exactly one vtable
    // pointer wide in retail; the two connection points carry extra state.
    void* m_xPersistStorage;          // 0x248 584
    void* m_xPersistStreamInit;       // 0x250 592
    void* m_xPersistMemory;           // 0x258 600
    void* m_xPersistPropertyBag;      // 0x260 608
    void* m_xOleObject;               // 0x268 616
    void* m_xViewObject;              // 0x270 624
    void* m_xDataObject;              // 0x278 632
    void* m_xOleInPlaceObject;        // 0x280 640
    void* m_xOleInPlaceActiveObject;  // 0x288 648
    void* m_xOleCache;                // 0x290 656
    void* m_xOleControl;              // 0x298 664
    void* m_xProvideClassInfo;        // 0x2A0 672
    void* m_xSpecifyPropertyPages;    // 0x2A8 680
    void* m_xPerPropertyBrowsing;     // 0x2B0 688
    void* m_xFontNotification;        // 0x2B8 696
    void* m_xQuickActivate;           // 0x2C0 704
    void* m_xPointerInactive;         // 0x2C8 712
    struct ConnectionPointStorage {
        BYTE m_ccmdTargetPrefix[0x40]; // CCmdTarget prefix; CConnectionPoint ctor RVA 0x24b390 (mfc140u)
        size_t m_nOffset;             // +0x40; COleControl ctor RVA 0x1df5c0 (mfc140u)
        IUnknown* m_pUnkFirstConnection; // +0x48; CConnectionPoint ctor RVA 0x24b390 (mfc140u)
        void* m_pConnections;          // +0x50; CConnectionPoint ctor RVA 0x24b390 (mfc140u)
        void* m_xConnPtVftable;        // IConnectionPoint view +0x58; ctor RVA 0x24b390 (mfc140u)
    };
    ConnectionPointStorage m_xEventConnPt; // +0x2d0; COleControl ctor RVA 0x1df5c0 (mfc140u)
    ConnectionPointStorage m_xPropConnPt;  // +0x330; COleControl ctor RVA 0x1df5c0 (mfc140u)
};                                    // 0x390 912

//=============================================================================
// Forward references for OLE helper functions
//=============================================================================

// OLE initialization (implemented as extern "C" thunks)
extern "C" {
#ifdef __GNUC__
    BOOL __attribute__((ms_abi)) impl__AfxOleInit();
    void __attribute__((ms_abi)) impl__AfxOleTerm(int bJustRevoke);
    void __attribute__((ms_abi)) impl__AfxOleLockApp();
#else
    BOOL impl__AfxOleInit();
    void impl__AfxOleTerm(int bJustRevoke);
    void impl__AfxOleLockApp();
#endif
}
inline BOOL AFXAPI AfxOleInit() { return impl__AfxOleInit(); }
inline void AFXAPI AfxOleTerm(int bJustRevoke = 0) { impl__AfxOleTerm(bJustRevoke); }
inline void AFXAPI AfxOleLockApp() { impl__AfxOleLockApp(); }
void AFXAPI AfxOleUnlockApp();
BOOL AFXAPI AfxOleCanExitApp();
BOOL AFXAPI AfxOleGetMessageFilter();

// OLE registration
BOOL AFXAPI AfxOleRegisterTypeLib(REFGUID guid, const wchar_t* lpszFileName);
BOOL AFXAPI AfxOleRegisterServerClass(REFCLSID clsid, const wchar_t* lpszClassName,
                                       const wchar_t* lpszShortTypeName, const wchar_t* lpszLongTypeName,
                                       OLE_APPTYPE nAppType, const wchar_t** rglpszRegister = nullptr,
                                       const wchar_t** rglpszOverwrite = nullptr);
BOOL AFXAPI AfxOleRegisterControlClass(REFCLSID clsid, const wchar_t* lpszClassName,
                                        const wchar_t* lpszShortTypeName, const wchar_t* lpszLongTypeName,
                                        DWORD dwMiscStatus, DWORD dwFlags, DWORD dwVersion);
BOOL AFXAPI AfxOleUnregisterClass(REFCLSID clsid, const wchar_t* lpszClassName);

// HINSTANCE-based registration helpers (used by MFC control/server registration)
BOOL AFXAPI AfxOleRegisterServerClass(REFCLSID clsid, const wchar_t* lpszClassName,
                                       const wchar_t* lpszShortTypeName,
                                       const wchar_t* lpszLongTypeName,
                                       OLE_APPTYPE nAppType, const wchar_t** rglpszRegister,
                                       const wchar_t** rglpszOverwrite,
                                       int nFlags, const wchar_t* lpszLocalServerPath);
BOOL AFXAPI AfxOleRegisterControlClass(HINSTANCE hInstance, REFCLSID clsid,
                                        const wchar_t* lpszProgID, UINT idTypeName,
                                        UINT idBitmap, int nRegFlags,
                                        DWORD dwMiscStatus, REFGUID tlid,
                                        WORD wVerMajor, WORD wVerMinor);
BOOL AFXAPI AfxOleRegisterPropertyPageClass(HINSTANCE hInstance, REFCLSID clsid, UINT idTypeName);
BOOL AFXAPI AfxOleRegisterPropertyPageClass(HINSTANCE hInstance, REFCLSID clsid,
                                             UINT idTypeName, int nHelpContext);
BOOL AFXAPI AfxOleRegisterTypeLib(HINSTANCE hInstance, REFGUID tlid,
                                   const wchar_t* lpszFileName = nullptr,
                                   const wchar_t* lpszHelpDir = nullptr);
BOOL AFXAPI AfxOleRegisterHelper(const wchar_t* const* rglpszRegister,
                                  const wchar_t* const* rglpszOverwrite,
                                  int nRegFlags, BOOL bRegister,
                                  HKEY hkey = nullptr);

// OLE utilities
BOOL AFXAPI AfxOleSetEditMenu(COleClientItem* pItem, CMenu* pMenu, UINT iMenuItem,
                               UINT nIDVerbMin, UINT nIDVerbMax = 0, UINT nIDConvert = 0);
void AFXAPI AfxOleSetUserCtrl(BOOL bUserCtrl);

// In-place activation helpers
BOOL AFXAPI AfxOleInProcessRegister(COleObjectFactory* pFactory);
BOOL AFXAPI AfxOleCanActivate();
void AFXAPI AfxOleOnFrameClosed(CFrameWnd* pFrameWnd);

// Control helpers
BOOL AFXAPI AfxOleRegisterPropertyPageClass(REFCLSID clsid);
COLORREF AFXAPI AfxOleTranslateColor(OLE_COLOR clrColor, HPALETTE hpal = nullptr);

// Type library
BOOL AFXAPI AfxOleRegisterTypeLib(REFGUID guid, const wchar_t* lpszFileName);
BOOL AFXAPI AfxOleUnregisterTypeLib(REFGUID guid, WORD wVerMajor, WORD wVerMinor, LCID lcid = LOCALE_NEUTRAL);

#endif // OPENMFC_AFXOLE_H
