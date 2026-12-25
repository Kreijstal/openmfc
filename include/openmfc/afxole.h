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
enum OLE_NOTIFICATION {
    OLE_CHANGED, OLE_SAVED, OLE_CLOSED, OLE_RENAMED, OLE_CHANGED_STATE, OLE_CHANGED_ASPECT
};

// OLE item state constants
#ifndef OLE_EMPTY
#define OLE_EMPTY 0
#define OLE_LOADED 1
#define OLE_OPEN 2
#define OLE_ACTIVE 3
#define OLE_ACTIVE_UI 4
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
    CToolTipCtrl() = default;
    ~CToolTipCtrl() override;
    static CRuntimeClass* GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override { return GetThisClass(); }
    virtual BOOL Create(CWnd* pParentWnd, DWORD dwStyle = 0);
    virtual BOOL CreateEx(CWnd* pParentWnd, DWORD dwStyle = 0, DWORD dwExStyle = 0);
    BOOL AddTool(CWnd* pWnd, const wchar_t* pszText, LPCRECT lpRectTool = nullptr, UINT_PTR nIDTool = 0);
    void UpdateTipText(const wchar_t* pszText, CWnd* pWnd, UINT_PTR nIDTool = 0);
    void Activate(BOOL bActivate = TRUE);
    void SetMaxTipWidth(int iWidth);
    int GetText(CWnd* pWnd, UINT_PTR nIDTool, wchar_t* pszText, int cchMax) const;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    LRESULT OnAddTool(WPARAM, LPARAM);
    LRESULT OnWindowFromPoint(WPARAM, LPARAM);
    LRESULT OnDisableModal(WPARAM, LPARAM);
    void OnEnable(BOOL enable);
    CMapStringToPtr m_mapString;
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

public:
    HRESULT get_accName(VARIANT, BSTR*) override;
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

public:
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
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
                const CString& strWindowTitle, int first, int last, int nCommonButtons,
                int nTaskDialogOptions, const CString& strFooter);
    ~CTaskDialog() override;
    CRuntimeClass* GetRuntimeClass() const override;

    void SetDialogWidth(int width = 0);
    void SetMainIcon(HICON);
    void SetMainIcon(const wchar_t*);
    void SetMainIcon(UINT);
    void SetFooterIcon(HICON);
    void SetFooterIcon(const wchar_t*);
    void SetContent(const CString&);
    void SetMainInstruction(const CString&);
    void SetWindowTitle(const CString&);
    void SetFooterText(const wchar_t*);
    void SetFooterText(const CString&);
    void SetVerificationCheckboxText(const wchar_t*);
    void SetVerificationCheckboxText(const CString&);
    void SetVerificationCheckbox(BOOL);
    void SetExpansionArea(const CString&, const CString&, const CString&);
    void SetExpandedInformation(const wchar_t*);
    void SetExpandedControlText(const wchar_t*);
    void SetCollapsedControlText(const wchar_t*);
    void SetProgressBarRange(int, int);
    void SetProgressBarPosition(int);
    void SetProgressBarState(int state = PBST_NORMAL);
    void SetProgressBarMarquee(BOOL enabled = TRUE, int speed = 0);

    HRESULT AddCommandControl(int id, const wchar_t* label);
    void AddCommandControl(int id, const CString& label, BOOL enabled = TRUE, BOOL elevation = FALSE);
    HRESULT AddRadioButton(int id, const wchar_t* label);
    void AddRadioButton(int id, const CString& label, BOOL enabled = TRUE);
    HRESULT AddPushButton(int id, const wchar_t* label);
    void LoadCommandControls(int first, int last);
    void LoadRadioButtons(int first, int last);
    void RemoveAllCommandControls();
    void RemoveAllRadioButtons();
    void SetDefaultCommandControl(int id);
    void SetDefaultRadioButton(int id);
    void SetCommandControlOptions(int id, BOOL enabled, BOOL elevation = FALSE);
    void SetRadioButtonOptions(int id, BOOL enabled);
    BOOL IsCommandControlEnabled(int id) const;
    BOOL IsRadioButtonEnabled(int id) const;
    void SetCommonButtonOptions(int disabled, int elevation = 0);
    void SetCommonButtons(int buttons, int disabled = 0, int elevation = 0);

    INT_PTR DoModal(HWND parent = nullptr);
    BOOL GetVerificationCheckboxState() const;
    int GetSelectedCommandControlID() const;
    int GetSelectedRadioButtonID() const;
    BOOL IsExpanded() const { return (m_nTaskDialogOptions & TDF_EXPANDED_BY_DEFAULT) != 0; }
    void SetOptions(int options);
    int GetOptions() const;
    static BOOL IsSupported();

protected:
    void ClickCommandControl(int id) const;
    void ClickRadioButton(int id) const;
    void NavigateTo(CTaskDialog& page) const;
    virtual HRESULT OnCreate();
    virtual HRESULT OnInit();
    virtual HRESULT OnDestroy();
    virtual HRESULT OnCommandControlClick(int);
    virtual HRESULT OnRadioButtonClick(int);
    virtual HRESULT OnVerificationCheckboxClick(BOOL);
    virtual HRESULT OnExpandButtonClick(BOOL);
    virtual HRESULT OnHyperlinkClick(const CString&);
    virtual HRESULT OnHelp();
    virtual HRESULT OnTimer(long);
    virtual HRESULT OnNavigatePage();
    virtual int GetCommonButtonId(int flag) const;
    virtual int GetCommonButtonFlag(int id) const;
    virtual int GetCommonButtonCount() const;

private:
    friend HRESULT CALLBACK TaskDialogCallback(HWND, UINT, WPARAM, LPARAM, LONG_PTR);
    enum : BYTE { Enabled = 1, Elevation = 2 };
    struct _CTaskDialogButton {
        int id;
        CString caption;
        BYTE state;
    };
    using ButtonArray = CArray<_CTaskDialogButton>;
    INT_PTR GetButtonIndex(int, const ButtonArray&) const;
    TASKDIALOG_BUTTON* GetButtonData(const ButtonArray&) const;
    void FillStruct(TASKDIALOGCONFIG&);
    void FreeStruct(TASKDIALOGCONFIG&);
    void Notify(UINT, WPARAM = 0, LPARAM = 0) const;
    void ApplyControlOptions() const;

    HWND m_hWnd = nullptr;
    int m_nCommonButtons;
    int m_nButtonDisabled = 0;
    int m_nButtonElevation = 0;
    int m_nTaskDialogOptions;
    int m_nDialogWidth = 0;
    int m_nDefaultCommandControl = 0;
    int m_nDefaultRadioButton = 0;
    union { HICON m_hMainIcon = nullptr; const wchar_t* m_pszMainIcon; };
    union { HICON m_hFooterIcon = nullptr; const wchar_t* m_pszFooterIcon; };
    ButtonArray m_buttons;
    ButtonArray m_radios;
    CString m_strContent;
    CString m_strMainInstruction;
    CString m_strWindowTitle;
    CString m_strFooterText;
    CString m_strVerificationText;
    CString m_strExpandedInfo;
    CString m_strExpandedControlText;
    CString m_strCollapsedControlText;
    int m_nProgressMin = 0;
    int m_nProgressMax = 100;
    int m_nProgressState = PBST_NORMAL;
    int m_nProgressPos = 0;
    BOOL m_bVerificationChecked = FALSE;
    int m_nSelectedRadioButtonID = 0;
    int m_nSelectedCommandID = 0;
};
static_assert(sizeof(CTaskDialog) == 0xf0, "native task dialog size");

// CDocItem - base for OLE client/server items
class CDocItem : public CCmdTarget {
    DECLARE_DYNAMIC(CDocItem)
public:
    CDocItem();
    virtual ~CDocItem();
    virtual BOOL IsBlank() const { return FALSE; }
    CDocument* m_pDocument;

public:
    void Serialize(CArchive&) override;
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
class CDataSourceControl;
class CDataBoundProperty;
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
    static void PASCAL Revoke();

    // Busy dialog
    BOOL EnableBusyDialog(BOOL bEnableBusy = TRUE);
    BOOL EnableNotRespondingDialog(BOOL bEnableNotResponding = TRUE);
    void SetBusyReply(SERVERCALL nBusyReply);
    void SetRetryReply(DWORD nRetryReply);
    void SetMessagePendingDelay(DWORD nTimeout = 5000);
    BOOL IsBusy() const;

    // Filter overrides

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
        COleMessageFilter* Outer();
    };
    friend class XMessageFilter;
    XMessageFilter m_xMessageFilter;

public:
    // Virtual functions in the order of the public headers.
    virtual void BeginBusyState();
    virtual void EndBusyState();
    virtual BOOL OnMessagePending(const MSG* pMsg);
    virtual BOOL IsSignificantMessage(MSG* pMsg);
    virtual int OnBusyDialog(HTASK hTaskBusy);
    virtual int OnNotRespondingDialog(HTASK hTaskBusy);
    const AFX_INTERFACEMAP*GetInterfaceMap() const override;
};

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

protected:
    // A CRectTracker; its functions are the exported ones in CRectTracker.cpp.
    struct Tracker {
        void* const* table;
        UINT m_nStyle;
        RECT m_rect;
        SIZE m_sizeMin;
        int m_nHandleSize;
        BOOL m_bAllowInvert;
        RECT m_rectLast;
        SIZE m_sizeLast;
        BOOL m_bErase;
        BOOL m_bFinalErase;
    } m_tracker;
    friend struct ResizeBarHandlers;

public:
    const AFX_MSGMAP *GetMessageMap() const override;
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
struct AFX_PPFIELDSTATUS {
    UINT nID;
    BOOL bDirty;
};

class COlePropertyPage : public CDialog {
    DECLARE_DYNAMIC(COlePropertyPage)
public:
    COlePropertyPage(UINT nIDTemplate, UINT nIDCaption);
    virtual ~COlePropertyPage();

    void SetPageName(const wchar_t* pszName);
    void SetHelpInfo(const wchar_t* lpszDocString, const wchar_t* lpszHelpFile = nullptr, DWORD dwHelpContext = 0);
    void SetModifiedFlag(BOOL bModified = TRUE);

    // Virtual functions in the order of the public headers.
    virtual void OnSetPageSite();
    virtual void OnObjectsChanged();
    virtual BOOL OnHelp(LPCTSTR);
    virtual BOOL OnEditProperty(DISPID dispid);
    void OnFinalRelease() override;
    const AFX_MSGMAP *GetMessageMap() const override;
    const AFX_INTERFACEMAP*GetInterfaceMap() const override;
    BOOL OnCommand(WPARAM, LPARAM) override;
    BOOL PreTranslateMessage(MSG*) override;
    LRESULT WindowProc(UINT, WPARAM, LPARAM) override;
    BOOL OnInitDialog() override;

    struct XPropertyPage : IPropertyPage2 {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE SetPageSite(IPropertyPageSite*) override;
        HRESULT STDMETHODCALLTYPE Activate(HWND, LPCRECT, BOOL) override;
        HRESULT STDMETHODCALLTYPE Deactivate() override;
        HRESULT STDMETHODCALLTYPE GetPageInfo(PROPPAGEINFO*) override;
        HRESULT STDMETHODCALLTYPE SetObjects(ULONG, IUnknown**) override;
        HRESULT STDMETHODCALLTYPE Show(UINT) override;
        HRESULT STDMETHODCALLTYPE Move(LPCRECT) override;
        HRESULT STDMETHODCALLTYPE IsPageDirty() override;
        HRESULT STDMETHODCALLTYPE Apply() override;
        HRESULT STDMETHODCALLTYPE Help(LPCOLESTR) override;
        HRESULT STDMETHODCALLTYPE TranslateAccelerator(MSG*) override;
        HRESULT STDMETHODCALLTYPE EditProperty(DISPID) override;
    };
    struct XPropNotifySink : IPropertyNotifySink {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE OnChanged(DISPID) override;
        HRESULT STDMETHODCALLTYPE OnRequestEdit(DISPID) override;
    };

    // Properties that DDP_PostProcessing sets when all controls have been read. The only data member
    // that programs can use.
    CPtrArray m_arrayDDP;

    BOOL m_bDirty = FALSE;
    UINT m_idDlg;
    UINT m_idCaption;
    CString m_strPageName;
    SIZE m_sizePage{};
    CString m_strDocString;
    CString m_strHelpFile;
    DWORD m_dwHelpContext = 0;
    IPropertyPageSite* m_pPageSite = nullptr;
    IDispatch** m_ppDisp = nullptr;             // the objects with the properties
    DWORD* m_pAdvisors = nullptr;               // and the connections that report their changes
    BOOL m_bPropsChanged = FALSE;               // a property changed, but the page still shows the old value
    ULONG m_nObjects = 0;
    BOOL m_bInitializing = TRUE;                // changes of controls are not the user's
    int m_nControls = 0;
    AFX_PPFIELDSTATUS* m_pStatus = nullptr;     // which controls the user has changed
    CDWordArray m_IDArray;                      // controls that do not modify the page
    HGLOBAL m_hDialog = nullptr;
    XPropertyPage m_xPropertyPage;
    XPropNotifySink m_xPropNotifySink;
};
static_assert(offsetof(COlePropertyPage, m_arrayDDP) == sizeof(CDialog) && sizeof(COlePropertyPage) == 512, "the layout of afxctl.h");

//=============================================================================
// COleDocument - OLE Container Document
//=============================================================================
class COleDocument : public CDocument {
    DECLARE_DYNAMIC(COleDocument)
public:
    COleDocument();
    virtual ~COleDocument();

    void Serialize(CArchive& ar) override;
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override;
    void SetPathName(LPCWSTR path, BOOL addToMRU = TRUE) override;
    BOOL OnNewDocument() override;
    BOOL OnOpenDocument(LPCWSTR path) override;
    BOOL OnSaveDocument(LPCWSTR path) override;
    void OnCloseDocument() override;
    void DeleteContents() override;
    BOOL SaveModified() override;
    BOOL DoSave(LPCWSTR path = nullptr, BOOL replace = TRUE) override;
    void PreCloseFrame(CFrameWnd* frame) override;
    void OnIdle() override;
    HRESULT OnLoadDocumentFromStream(IStream* stream, DWORD mode) override;

    // The document extension starts after CDocument::OnDrawThumbnail.
    virtual COleClientItem* GetInPlaceActiveItem(CWnd* window);
    virtual POSITION GetStartPosition() const;
    virtual CDocItem* GetNextItem(POSITION& pos) const;
    virtual void AddItem(CDocItem* item);
    virtual void RemoveItem(CDocItem* item);
    virtual void UpdateModifiedFlag();
    virtual COleClientItem* GetPrimarySelectedItem(CView* view = nullptr);
    virtual void OnShowViews(BOOL visible);
    virtual IMoniker* GetMoniker(OLEGETMONIKER assign);
    virtual IOleItemContainer* GetContainer();
    virtual void LoadFromStorage();
    virtual void SaveToStorage(CObject* object = nullptr);

    COleClientItem* GetNextClientItem(POSITION& pos) const;
    COleServerItem* GetNextServerItem(POSITION& pos) const;
    COleClientItem* FindClientItem(LPCWSTR name);
    int GetItemCount() const;
    void EnableCompoundFile(BOOL enable = TRUE);
    BOOL HasBlankItems() const;
    BOOL IsInPlaceActive() const;
    void OnEditChangeIcon(COleClientItem* item);
    void OnEditConvert(COleClientItem* item);
    void OnEditLinks();
    IOleItemContainer* GetItemContainer();

    // Command UI update handlers
    void OnUpdateEditChangeIcon(CCmdUI* pCmdUI);
    void OnUpdateEditLinksMenu(CCmdUI* pCmdUI);
    void OnUpdateObjectVerbMenu(CCmdUI* pCmdUI);
    void OnUpdateObjectVerbPopup(CCmdUI* pCmdUI);
    void OnUpdatePasteLinkMenu(CCmdUI* pCmdUI);
    void OnUpdatePasteMenu(CCmdUI* pCmdUI);

public:
    CObList m_docItemList;
    DWORD m_dwNextItemNumber = 1;
    BOOL m_bLastVisible = FALSE;
    BOOL m_bCompoundFile = FALSE;
    IStorage* m_lpRootStg = nullptr;
    BOOL m_bSameAsLoad = TRUE;
    BOOL m_bRemember = TRUE;
    CString m_strStorageName;
    DVTARGETDEVICE* m_ptd = nullptr;
};

//=============================================================================
// COleLinkingDoc - OLE Linking Document
//=============================================================================
class COleLinkingDoc : public COleDocument {
    DECLARE_DYNAMIC(COleLinkingDoc)
public:
    COleLinkingDoc();
    virtual ~COleLinkingDoc();

    BOOL OnNewDocument() override;
    BOOL OnOpenDocument(LPCWSTR path) override;
    BOOL OnSaveDocument(LPCWSTR path) override;
    void OnCloseDocument() override;
    void ReportSaveLoadException(LPCWSTR path, CException* error, BOOL saving, UINT prompt) override;
    void OnShowViews(BOOL visible) override;
    IMoniker* GetMoniker(OLEGETMONIKER assign) override;
    IOleItemContainer* GetContainer() override;
    void SaveToStorage(CObject* object = nullptr) override;
    virtual COleServerItem* OnGetLinkedItem(LPCWSTR name);
    virtual COleClientItem* OnFindEmbeddedItem(LPCWSTR name);
    virtual BOOL RegisterIfServerAttached(LPCWSTR path, BOOL message);
    void Revoke();
    BOOL Announce(LPCWSTR path);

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

    COleObjectFactory* m_pFactory = nullptr;
    BOOL m_bDeferErrors = FALSE;   // counts the calls that must not show messages
    CException* m_pLastException = nullptr;
    DWORD m_dwRegister = 0;
    IMoniker* m_lpMonikerROT = nullptr;
    CString m_strMoniker;
    BOOL m_bVisibleLock = FALSE;

    XPersistFile m_xPersistFile;
    XOleItemContainer m_xOleItemContainer;
};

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

    COleServerItem* GetEmbeddedItem();
    COleServerItem* GetEmbeddedServerItem() { return GetEmbeddedItem(); }
    COleServerItem* GetLinkedServerItem(LPCWSTR name);
    BOOL CanCloseFrame(CFrameWnd* frame) override;
    BOOL SaveModified() override;
    void DeleteContents() override;
    BOOL OnSaveDocument(LPCWSTR path) override;
    HMENU GetDefaultMenu() override;
    HACCEL GetDefaultAccelerator() override;
    IMoniker* GetMoniker(OLEGETMONIKER assign) override;
    COleServerItem* OnGetLinkedItem(LPCWSTR name) override;
    void OnUpdateFileExit(CCmdUI* ui);
    void OnUpdateFileUpdate(CCmdUI* ui);
    void UpdateUsingHostObj(UINT id, CCmdUI* ui);

    virtual BOOL OnUpdateDocument();
    virtual COleServerItem* OnGetEmbeddedItem();
    virtual void OnClose(OLECLOSE closeOption);
    virtual void OnSetHostNames(LPCWSTR host, LPCWSTR object);
    virtual HRESULT OnExecOleCmd(const GUID* group, DWORD command, DWORD options, VARIANT* in, VARIANT* out);
    virtual CDocObjectServer* GetDocObjectServer(IOleDocumentSite* site);
    virtual void OnShowDocument(BOOL show);
    virtual void OnDeactivate();
    virtual void OnDeactivateUI(BOOL undoable);
    virtual void OnDocWindowActivate(BOOL active);
    virtual void OnShowControlBars(CFrameWnd* frame, BOOL show);
    virtual void OnSetItemRects(LPCRECT position, LPCRECT clip);
    virtual BOOL OnReactivateAndUndo();
    virtual void OnFrameWindowActivate(BOOL active);
    virtual COleIPFrameWnd* CreateInPlaceFrame(CWnd* parent);
    virtual void DestroyInPlaceFrame(COleIPFrameWnd* frame);
    virtual void OnResizeBorder(LPCRECT border, IOleInPlaceUIWindow* window, BOOL frame);
    virtual BOOL GetFileTypeString(CString& type);
    virtual void OnNewEmbedding(IStorage* storage);
    virtual void OnOpenEmbedding(IStorage* storage);
    virtual void OnSaveEmbedding(IStorage* storage);

    BOOL IsEmbedded() const { return m_bEmbedded; }

protected:
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
    IUnknown* GetInterfaceHook(const void* iid) override;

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
    BOOL m_bEmbedded;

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

    // Site references occupy formerly reserved fields in the server tail.
#pragma pack(push, 4)
    struct RetailTailStorage {
        BOOL m_inPlaceTransition;
        IOleClientSite* m_clientSite;           // OpenMFC uses +0x230 for m_bEmbedded.
        CDocObjectServer* m_ownedDocObjectServer; // Retained through a client-site disconnect.
        COleServerItem* m_pEmbeddedItem;        // +0x248
        COleIPFrameWnd* m_pInPlaceFrame;         // +0x250; ctor RVA 0x2657b0 (mfc140u)
        openmfc::detail::olecore::ServerInPlaceState* m_inPlaceState; // +0x258
        BOOL m_closing;                          // set while CanCloseFrame lets the document go
        BYTE m_reserved_264[4];
        CDocObjectServer* m_pDocObjectServer;    // +0x268; ctor RVA 0x2657b0 (mfc140u)
        void* m_xPersistStorageVftable;          // interface part +0x270; ctor RVA 0x2657b0 (mfc140u)
        XOleObject m_xOleObject;                  // interface part +0x278; ctor RVA 0x2657b0 (mfc140u)
        void* m_xDataObjectVftable;               // interface part +0x280; ctor RVA 0x2657b0 (mfc140u)
        XOleInPlaceObject m_xOleInPlaceObject;             // +0x288
        XOleInPlaceActiveObject m_xOleInPlaceActiveObject; // +0x290
    };
#pragma pack(pop)
    RetailTailStorage m_retailTail{};

public:
    const AFX_MSGMAP *GetMessageMap() const override;
};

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

public:
    const AFX_MSGMAP *GetMessageMap() const override;
    COleServerItem*OnGetEmbeddedItem() override;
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
    void Activate(LONG nVerb = OLEIVERB_PRIMARY, CView* pView = nullptr, MSG* message = nullptr);
    void Deactivate();
    BOOL IsInPlaceActive() const;

    // State
    OLE_STATUS GetItemState() const;
    void Close(OLE_CLOSE dwCloseOption = OLECLOSE_SAVEIFDIRTY);

    // Drawing
    // Without an aspect these use m_nDrawAspect.
    BOOL Draw(CDC* pDC, LPCRECT lpBounds, DVASPECT nDrawAspect = static_cast<DVASPECT>(-1));
    BOOL GetExtent(LPSIZE lpSize, DVASPECT nDrawAspect = static_cast<DVASPECT>(-1));
    BOOL SetExtent(const CSize& size, DVASPECT nDrawAspect = DVASPECT_CONTENT);

    // Storage
    void GetClassID(CLSID* pClassID);
    LPOLEOBJECT GetObject() const { return m_lpObject; }

    // Clipboard
    void CopyToClipboard(BOOL bIncludeLink = FALSE);

    // CDocItem adds IsBlank at slot 22. These methods follow the SDK's
    // declaration order so a container can supply its own item subclass.
    virtual void SetDrawAspect(DVASPECT aspect);
    virtual void Release(OLECLOSE closeOption = OLECLOSE_NOSAVE);
    virtual BOOL DoVerb(LONG verb, CView* view = nullptr, MSG* message = nullptr);
    virtual COleDataSource* OnGetClipboardData(BOOL includeLink, POINT* offset, SIZE* size);
    virtual BOOL ConvertTo(REFCLSID clsidNew);
    virtual BOOL ActivateAs(LPCWSTR type, REFCLSID clsidOld, REFCLSID clsidNew);
    virtual void OnChange(OLE_NOTIFICATION code, DWORD param);
    virtual void OnGetItemPosition(CRect& position);
    virtual BOOL OnScrollBy(CSize extent);
    virtual void OnDiscardUndoState();
    virtual void OnDeactivateAndUndo();
    virtual void OnDeactivateUI(BOOL undoable);
    virtual void OnShowItem();
    virtual void OnGetClipRect(CRect& clip);
    virtual BOOL CanActivate();
    virtual void OnActivate();
    virtual void OnActivateUI();
    virtual void OnDeactivate();
    virtual BOOL OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, OLEINPLACEFRAMEINFO* info);
    virtual BOOL OnChangeItemPosition(const CRect& position);
    virtual void OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths);
    virtual void OnSetMenu(CMenu* shared, HOLEMENU descriptor, HWND activeWindow);
    virtual void OnRemoveMenus(CMenu* shared);
    virtual BOOL OnUpdateFrameTitle();
    virtual BOOL OnShowControlBars(CFrameWnd* frame, BOOL show);
    virtual BOOL ReportError(SCODE error) const;
    virtual BOOL FreezeLink();
    virtual IOleClientSite* GetClientSite();
    virtual BOOL FinishCreate(SCODE result);
    virtual void CheckGeneral(SCODE result);
    virtual void OnDataChange(FORMATETC* format, STGMEDIUM* medium);
    virtual void GetItemStorage();
    virtual void ReadItem(CArchive& archive);
    virtual void WriteItem(CArchive& archive);
    virtual void CommitItem(BOOL success);

    // Additional drawing / rendering
    HGLOBAL GetIconicMetafile();
    BOOL SetIconicMetafile(HGLOBAL hMetaPict);
    void SetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj);

    // Conversion
    BOOL Reload();
    BOOL UpdateLink();
    BOOL IsLinkUpToDate() const;
    BOOL IsOpen() const;
    BOOL IsRunning() const;

    // Misc
    void AssertValid() const;
    void Serialize(CArchive& ar) override;
    BOOL IsModified() const;
    void AttachDataObject(COleDataObject& dataObject) const;
protected:
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

public:
    COleDocument* GetDocument() const { return static_cast<COleDocument*>(m_pDocument); }
    IOleObject* m_lpObject = nullptr;
    IViewObject2* m_lpViewObject = nullptr;
    DWORD m_dwItemNumber = 0;
    int m_nDrawAspect = DVASPECT_CONTENT;
    SCODE m_scLast = S_OK;
    IStorage* m_lpStorage = nullptr;
    ILockBytes* m_lpLockBytes = nullptr;
    DWORD m_dwConnection = 0;
    BYTE m_bLinkUnavail = FALSE;
    BYTE m_bMoniker = FALSE;
    BYTE m_bLocked = FALSE;
    BYTE m_bNeedCommit = FALSE;
    BYTE m_bClosing = FALSE;
    BYTE m_bReserved[3]{};
    IStorage* m_lpNewStorage = nullptr;

    // Interfaces cached by OpenMFC in addition to the SDK's in-place fields.
    struct Auxiliary {
        LPOLELINK link = nullptr;
        LPOLEINPLACEOBJECT inPlaceObject = nullptr;
        COleControlSite* site = nullptr;
        BOOL inPlaceActive = FALSE;
    };
    Auxiliary& AuxiliaryState() const;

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
    RetailTailStorage m_retailTail{};
};

//=============================================================================
// CRichEditDoc / CRichEditCntrItem - Rich Edit OLE item helpers
//=============================================================================
struct _reobject;
class CRichEditDoc : public COleServerDoc {
    DECLARE_DYNAMIC(CRichEditDoc)
public:
    CRichEditDoc();
    virtual ~CRichEditDoc();

    COleClientItem* GetInPlaceActiveItem(CWnd* pWnd) override;
    COleClientItem* GetPrimarySelectedItem(CView* pView) override;
    CRichEditCntrItem* LookupItem(IOleObject* pOleObject) const;

    BOOL m_bRTF = TRUE;
    BOOL m_bUpdateObjectCache = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual CRichEditCntrItem *CreateClientItem(REOBJECT *) const;
    virtual CRichEditView *GetView() const;
    void Serialize(CArchive&) override;
    void SetTitle(const wchar_t*) override;
    void SetPathName(const wchar_t*, BOOL) override;
    BOOL IsModified() override;
    void SetModifiedFlag(BOOL) override;
    void DeleteContents() override;
    void PreCloseFrame(CFrameWnd*) override;
    POSITION GetStartPosition() const override;
    void UpdateModifiedFlag() override;
    COleServerItem*OnGetEmbeddedItem() override;
};

class CRichEditCntrItem : public COleClientItem {
    DECLARE_DYNAMIC(CRichEditCntrItem)
public:
    explicit CRichEditCntrItem(_reobject* object = nullptr, CRichEditDoc* pContainerDoc = nullptr);
    virtual ~CRichEditCntrItem();

    virtual IOleClientSite* GetClientSite();
    HRESULT GetWindowContext(IOleInPlaceFrame** ppFrame,
                             IOleInPlaceUIWindow** ppDoc,
                             LPOLEINPLACEFRAMEINFO lpFrameInfo);

    IOleClientSite* m_lpClientSite = nullptr;
    BOOL m_bMark = FALSE;
    BOOL m_bLock = FALSE;

public:
    void SetDrawAspect(DVASPECT) override;
    BOOL ConvertTo(REFCLSID) override;
    BOOL ActivateAs(LPCWSTR, REFCLSID, REFCLSID) override;
    void OnDeactivateUI(BOOL) override;
    BOOL CanActivate() override;
    BOOL OnChangeItemPosition(const CRect&) override;
};

//=============================================================================
// COleDocObjectItem - Active Document Container Item
//=============================================================================
class COleDocObjectItem : public COleClientItem {
    DECLARE_DYNAMIC(COleDocObjectItem)
public:
    explicit COleDocObjectItem(COleDocument* pContainerDoc = nullptr);
    ~COleDocObjectItem() override;

    // Borrowed until the current view is replaced or released.
    IOleDocumentView* GetActiveView() const;
    void Release(OLECLOSE closeOption = OLECLOSE_NOSAVE) override;
    void OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) override;
    void OnRemoveMenus(CMenu* shared) override;

    static HRESULT DoDefaultPrinting(CView* caller, CPrintInfo* info);
    static BOOL OnPreparePrinting(CView* caller, CPrintInfo* info, BOOL printAll = TRUE);
    static void OnPrint(CView* caller, CPrintInfo* info, BOOL printAll = TRUE);
    BOOL GetPageCount(LONG* firstPage, LONG* pages);
    HRESULT ExecCommand(DWORD command, DWORD options = OLECMDEXECOPT_DONTPROMPTUSER, const GUID* group = nullptr);
    HRESULT QueryCommand(ULONG command, DWORD* status, OLECMDTEXT* text = nullptr, const GUID* group = nullptr);

    static const AFX_OLECMDMAP* AFXAPI GetThisCommandMap();
    const AFX_OLECMDMAP* GetCommandMap() const override;
    int OnCmdMsg(unsigned int nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) override;

    void ActivateAndShow();
    BOOL SupportsIPrint();

    // The menu "<program> Help" with the help menu of the frame, which the
    // help menu of the object contains. It is made once.
    CMenu* m_pHelpPopupMenu = nullptr;

protected:
    void OnGetItemPosition(CRect& position) override;
    virtual CMenu* GetHelpMenu(UINT& position);
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

private:
    void ReleaseDocumentView();
    CMenu* HelpPopup(HMENU frameHelp, const CString& title);

public:         // COleFrameHook and the interface map use them
    IOleDocumentView* m_pActiveView = nullptr;
    IPrint* m_pIPrint = nullptr;
    BOOL m_bInHelpMenu = FALSE;

    struct XOleDocumentSite : IOleDocumentSite {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE ActivateMe(IOleDocumentView*) override;

    private:
        COleDocObjectItem& Item();
    } m_xOleDocumentSite;
};

//=============================================================================
// COleServerItem - OLE Server Item
//=============================================================================
class COleServerItem : public CDocItem {
    DECLARE_DYNAMIC(COleServerItem)
protected:
    COleServerItem(COleServerDoc* document, BOOL autoDelete);
public:
    ~COleServerItem() override;
    void OnFinalRelease() override;
    void Serialize(CArchive& ar) override;
    COleServerDoc* GetDocument() const { return static_cast<COleServerDoc*>(m_pDocument); }
    COleDataSource* GetDataSource() { return &m_dataSource; }
    BOOL IsConnected() const;
    void NotifyClient(OLE_NOTIFICATION code, DWORD_PTR param);
    void NotifyChanged(DVASPECT aspect = DVASPECT_CONTENT) { NotifyClient(OLE_CHANGED, aspect); }
    void CopyToClipboard(BOOL includeLink = FALSE);
    DROPEFFECT DoDragDrop(LPCRECT bounds, CPoint offset, BOOL includeLink, DWORD effects, LPCRECT start);
    void GetClipboardData(COleDataSource* source, BOOL includeLink, POINT* offset, SIZE* size);
    void GetEmbedSourceData(STGMEDIUM* medium);
    void AddOtherClipboardData(COleDataSource* source);
    BOOL GetLinkSourceData(STGMEDIUM* medium);
    void GetObjectDescriptorData(POINT* offset, SIZE* size, STGMEDIUM* medium);
    IDataObject* GetDataObject();
    IOleObject* GetOleObject();
    IMoniker* GetMoniker(OLEGETMONIKER assign);

protected:
    BOOL IsBlank() const override;
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;
public:
    CSize m_sizeExtent{0, 0};
    BOOL m_bNeedUnlock = FALSE;
    BOOL m_bAutoDelete;
    CString m_strItemName;
    IOleAdviseHolder* m_lpOleAdviseHolder = nullptr;
    IDataAdviseHolder* m_lpDataAdviseHolder = nullptr;

    class CItemDataSource : public COleDataSource {
    protected:
        BOOL OnRenderGlobalData(FORMATETC*, HGLOBAL*) override;
        BOOL OnRenderFileData(FORMATETC*, CFile*) override;
        BOOL OnRenderData(FORMATETC*, STGMEDIUM*) override;
        BOOL OnSetData(FORMATETC*, STGMEDIUM*, BOOL) override;
    } m_dataSource;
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
    } m_xOleObject;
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

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL OnDraw(CDC* dc, CSize& size) = 0;
    virtual void OnUpdate(COleServerItem* sender, LPARAM hint, CObject* object, DVASPECT aspect);
    virtual BOOL OnDrawEx(CDC* dc, DVASPECT aspect, CSize& size);
    virtual BOOL OnSetExtent(DVASPECT aspect, const CSize& size);
    virtual BOOL OnGetExtent(DVASPECT aspect, CSize& size);
    virtual void OnDoVerb(LONG verb);
    virtual BOOL OnSetColorScheme(const LOGPALETTE* palette);
    virtual COleDataSource* OnGetClipboardData(BOOL includeLink, POINT* offset, SIZE* size);
    virtual BOOL OnQueryUpdateItems();
    virtual void OnUpdateItems();
protected:
    virtual void OnShow();
    virtual void OnOpen();
    virtual void OnHide();
public:
    virtual BOOL OnInitFromData(COleDataObject*, BOOL);
    virtual BOOL OnRenderGlobalData(FORMATETC*, HGLOBAL*);
    virtual BOOL OnRenderFileData(FORMATETC*, CFile*);
    virtual BOOL OnRenderData(FORMATETC*, STGMEDIUM*);
    virtual BOOL OnSetData(FORMATETC*, STGMEDIUM*, BOOL);
protected:
    virtual BOOL GetMetafileData(FORMATETC*, STGMEDIUM*);
    virtual void OnSaveEmbedding(IStorage*);
public:
};

//=============================================================================
// Active document server item
//=============================================================================
class CDocObjectServerItem : public COleServerItem {
    DECLARE_DYNAMIC(CDocObjectServerItem)
protected:
    CDocObjectServerItem(COleServerDoc* document, BOOL autoDelete);
public:
    ~CDocObjectServerItem() override;
protected:
    void OnDoVerb(LONG verb) override;
    void OnShow() override;
    void OnHide() override;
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

    void Revoke();
    BOOL IsLicenseValid();
    static int RegisterAll();
    static BOOL PASCAL UpdateRegistryAll(BOOL bRegister = TRUE);
    static void PASCAL RevokeAll();
    BOOL Unregister();
    static BOOL PASCAL UnregisterAll();

    BOOL OnVerifyFile(LPCTSTR lpszFileName);

    CLSID GetClassID() const { return m_clsid; }
    const wchar_t* GetProgID() const { return m_lpszProgID; }

    void CommonConstruct(REFCLSID clsid, CRuntimeClass* pRuntimeClass,
                         BOOL bMultiInstance, BOOL bFreeOnRelease, const wchar_t* lpszProgID);

    // Nested COM class factory (implements IClassFactory2)
    class XClassFactory : public IClassFactory2 {
    public:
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

        COleObjectFactory* Outer();
    };

public:
    COleObjectFactory* m_pNextFactory;
    DWORD m_dwRegister;
    CLSID m_clsid;
    CRuntimeClass* m_pRuntimeClass;
    BOOL m_bMultiInstance;
    int m_nFlags;
    LPCWSTR m_lpszProgID;
    BYTE m_bLicenseChecked;
    BYTE m_bLicenseValid;
    BYTE m_bRegistered;
    BYTE m_bOAT;
    XClassFactory m_xClassFactory;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsRegistered() const;
    virtual BOOL Register();
    virtual BOOL UpdateRegistry(BOOL bRegister = TRUE);
    virtual CCmdTarget* OnCreateObject();
    virtual BOOL VerifyUserLicense();
    virtual BOOL GetLicenseKey(DWORD dwReserved, BSTR* pbstrKey);
    virtual BOOL VerifyLicenseKey(BSTR bstrKey);
    const AFX_INTERFACEMAP*GetInterfaceMap() const override;
};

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
};
static_assert(sizeof(COleMessageFilter) == 104);
static_assert(sizeof(COleObjectFactory) == 136);
static_assert(sizeof(COleTemplateServer) == 144);

//=============================================================================
// COleControlSite - OLE Control Site
//=============================================================================
class COleControlSite : public CCmdTarget {
    DECLARE_DYNAMIC(COleControlSite)
public:
    COleControlSite(COleControlContainer* pCtrlCont = nullptr);
    virtual ~COleControlSite();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

    virtual HRESULT CreateControl(CWnd*, REFCLSID, LPCWSTR, DWORD, const RECT&, UINT,
                                  CFile* = nullptr, BOOL = FALSE, BSTR = nullptr);
    virtual HRESULT CreateControl(CWnd*, REFCLSID, LPCWSTR, DWORD, const POINT*, const SIZE*, UINT,
                                  CFile* = nullptr, BOOL = FALSE, BSTR = nullptr);
    virtual BOOL DestroyControl();
    virtual HRESULT DoVerb(LONG, MSG* = nullptr);
    virtual void InvokeHelperV(DISPID, WORD, VARTYPE, void*, const BYTE*, va_list);
    virtual void SetPropertyV(DISPID, VARTYPE, va_list);
    virtual void InvokeHelper(DISPID, WORD, VARTYPE, void*, const BYTE*, ...);
    virtual void GetProperty(DISPID, VARTYPE, void*) const;
    virtual void SetProperty(DISPID, VARTYPE, ...);
    virtual BOOL SafeSetProperty(DISPID, VARTYPE, ...);
    virtual DWORD GetStyle() const;
    virtual DWORD GetExStyle() const;
    virtual BOOL ModifyStyle(DWORD, DWORD, UINT = 0);
    virtual BOOL ModifyStyleEx(DWORD, DWORD, UINT = 0);
    virtual void SetWindowTextW(LPCWSTR);
    virtual void GetWindowTextW(CString&) const;
    virtual int GetDlgCtrlID() const;
    virtual int SetDlgCtrlID(int);
    virtual void MoveWindow(int, int, int, int);
    virtual BOOL SetWindowPos(const CWnd*, int, int, int, int, UINT);
    virtual BOOL ShowWindow(int);
    virtual BOOL IsWindowEnabled() const;
    virtual BOOL EnableWindow(BOOL);
    virtual CWnd* SetFocus();
    virtual CWnd* SetFocus(MSG*);
    virtual void EnableDSC();
    virtual void BindDefaultProperty(DISPID, VARTYPE, LPCWSTR, CWnd*);
    virtual void BindProperty(DISPID, CWnd*);
    virtual BOOL QuickActivate();
    virtual HRESULT CreateControlCommon(CWnd*, REFCLSID, const CControlCreationInfo&, LPCWSTR,
                                        DWORD, const POINT*, const SIZE*, UINT, CFile*, BOOL, BSTR);
    virtual HRESULT CreateOrLoad(const CControlCreationInfo&);
    virtual HRESULT CreateOrLoad(REFCLSID, CFile*, BOOL, BSTR);

    BOOL CreateControl(CWnd*, LPCWSTR, DWORD, const RECT&, UINT);
    HRESULT TryInvokeHelperV(DISPID, WORD, VARTYPE, void*, const BYTE*, va_list);
    void Activate(BOOL bActivate);
    void Deactivate();
    BOOL IsInPlaceActive() const;
    BOOL GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp);
    void ShowPropertyFrame();
    CWnd* GetWindow() const;
    long GetWindow(HWND__** phWnd);
    COleControlContainer* GetContainer() const;
    long GetContainer(IOleContainer** ppContainer);
    COleControl* GetControl() const;
    LPOLEOBJECT GetOleObject();
    LPOLEINPLACEOBJECT GetInPlaceObject();
    LPDISPATCH GetDispatch();

    COleControlContainer* m_pCtrlCont;
    HWND m_hWnd = nullptr;
    CWnd* m_pWndCtrl = nullptr;
    UINT m_nID = 0;
    RECT m_rect{};
    IID m_iidEvents{};
    BOOL m_bInPlaceActive = FALSE;
    union { IOleObject* m_pObject = nullptr; IOleObject* m_lpObject; };
    union { IOleInPlaceObject* m_pInPlaceObject = nullptr; IOleInPlaceObject* m_lpInPlaceObject; };
    IOleInPlaceActiveObject* m_pActiveObject = nullptr;
    IOleInPlaceObjectWindowless* m_pWindowlessObject = nullptr;
    DWORD m_dwEventSink = 0;
    DWORD m_dwPropNotifySink = 0;
    DWORD m_dwStyleMask = 0;
    DWORD m_dwStyle = 0;
    DWORD m_dwMiscStatus = 0;
    BOOL m_bIsWindowless = FALSE;
    CONTROLINFO m_ctlInfo{};
    BOOL m_bIgnoreNotify = FALSE;
    DWORD m_dwNotifyDBEvents = 0;
    CDataSourceControl* m_pDataSourceControl = nullptr;
    CDataBoundProperty* m_pBindings = nullptr;
    union {
        COleControlSite* m_pDSCSite = nullptr;
        WORD m_ctlidRowSource;
    };
    DISPID m_defdispid = DISPID_UNKNOWN;
    UINT m_dwType = 0;
    CString m_strDataField;
    BOOL m_bIsDirty = FALSE;
    VARIANT m_varResult{};
    LPDISPATCH m_lpDispatch = nullptr;
    BOOL m_bAutoRelease = TRUE;
    CDC* m_pDC = nullptr;
    void* m_xOleClientSiteVftable = nullptr;
    void* m_xOleIPSiteVftable = nullptr;
    void* m_xOleControlSiteVftable = nullptr;
    void* m_xAmbientPropsVftable = nullptr;
    void* m_xPropertyNotifySinkVftable = nullptr;
    void* m_xEventSinkVftable = nullptr;
    void* m_xBoundObjectSiteVftable = nullptr;
    void* m_xNotifyDBEventsVftable = nullptr;
    void* m_xRowsetNotifyVftable = nullptr;
};

//=============================================================================
// COleControlContainer - OLE Control Container
//=============================================================================
class COleControlContainer : public CCmdTarget {
    DECLARE_DYNAMIC(COleControlContainer)
public:
    COleControlContainer(CWnd* pWnd);
    virtual ~COleControlContainer();
    const AFX_INTERFACEMAP* GetInterfaceMap() const override;

    virtual void BroadcastAmbientPropertyChange(DISPID);
    virtual COleControlSite* FindItem(UINT nID) const;
    virtual BOOL GetAmbientProp(COleControlSite*, DISPID, VARIANT*);
    virtual void ScrollChildren(int, int);
    virtual void OnUIActivate(COleControlSite*);
    virtual void OnUIDeactivate(COleControlSite*);
    virtual void CheckDlgButton(int, UINT);
    virtual void CheckRadioButton(int, int, int);
    virtual CWnd* GetDlgItem(int) const;
    virtual void GetDlgItem(int, HWND*) const;
    virtual UINT GetDlgItemInt(int, BOOL*, BOOL) const;
    virtual int GetDlgItemTextW(int, LPWSTR, int) const;
    virtual LRESULT SendDlgItemMessageW(int, UINT, WPARAM, LPARAM);
    virtual void SetDlgItemInt(int, UINT, BOOL);
    virtual void SetDlgItemTextW(int, LPCWSTR);
    virtual UINT IsDlgButtonChecked(int) const;
    virtual BOOL HandleSetFocus();
    virtual BOOL HandleWindowlessMessage(UINT, WPARAM, LPARAM, LRESULT*);
    virtual BOOL OnPaint(CDC*);
    virtual BOOL FillListSitesOrWnds(_AFX_OCC_DIALOG_INFO*);

    COleControlSite* CreateSite(COleControlContainer* pCtrlCont);
    BOOL DeleteSite(COleControlSite* pSite);
    CWnd* GetWnd() const { return m_pWnd; }

    CWnd* m_pWnd;
    CMapPtrToPtr m_siteMap;
    CPtrList m_listSitesOrWnds;
    COLORREF m_crBack = CLR_INVALID;
    COLORREF m_crFore = CLR_INVALID;
    IFontDisp* m_pOleFont = nullptr;
    COleControlSite* m_pSiteUIActive = nullptr;
    COleControlSite* m_pSiteCapture = nullptr;
    COleControlSite* m_pSiteFocus = nullptr;
    int m_nWindowlessControls = 0;
    void* m_xOleIPFrame = nullptr;
    void* m_xOleContainer = nullptr;

public:
    const AFX_DISPMAP*GetDispatchMap() const override;
};

struct AFX_EVENT;
class COccManager {
public:
    virtual ~COccManager() = default;
    virtual BOOL OnEvent(CCmdTarget*, UINT, AFX_EVENT*, AFX_CMDHANDLERINFO*);
    virtual COleControlContainer* CreateContainer(CWnd*);
    virtual COleControlSite* CreateSite(COleControlContainer*);
    virtual COleControlSite* CreateSite(COleControlContainer*, const CControlCreationInfo&);
    virtual const DLGTEMPLATE* PreCreateDialog(_AFX_OCC_DIALOG_INFO*, const DLGTEMPLATE*);
    virtual void PostCreateDialog(_AFX_OCC_DIALOG_INFO*);
    virtual DLGTEMPLATE* SplitDialogTemplate(const DLGTEMPLATE*, DLGITEMTEMPLATE**);
    virtual BOOL CreateDlgControls(CWnd*, LPCWSTR, _AFX_OCC_DIALOG_INFO*);
    virtual BOOL CreateDlgControls(CWnd*, void*, _AFX_OCC_DIALOG_INFO*);
    virtual BOOL IsDialogMessageW(CWnd*, MSG*);
};

//=============================================================================
// COleIPFrameWnd - OLE In-place Frame Window
//=============================================================================
extern "C" void __cdecl impl__OnIdleUpdateCmdUI_COleIPFrameWnd__IEAAXXZ(COleIPFrameWnd*);
class COleIPFrameWnd : public CFrameWnd {
    DECLARE_DYNCREATE(COleIPFrameWnd)
public:
    COleIPFrameWnd();
    virtual ~COleIPFrameWnd();
    BOOL LoadFrame(UINT resourceId, DWORD style, CWnd* parent, CCreateContext* context) override;
    void RecalcLayout(BOOL notify = TRUE) override;
    void RecalcContainerControlBars(CFrameWnd* frame);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    virtual BOOL OnCreateAggregates();

    // Command UI update handlers
    void OnUpdateControlBarMenu(CCmdUI* pCmdUI);

    BOOL m_bUIActive;                      // the object has the menus and the bars

protected:
    friend struct InPlaceFrameHandlers;
    friend class COleServerDoc;
    friend class COleCntrFrameWnd;
    friend class CDocObjectServer;

    // The document fills these in while the object is active in place.
    OLEINPLACEFRAMEINFO m_frameInfo;       // the accelerators of the container
    IOleInPlaceFrame* m_lpFrame;
    IOleInPlaceUIWindow* m_lpDocFrame;     // null in an SDI container
    COleCntrFrameWnd* m_pMainFrame;        // for the bars in the windows of the container
    COleCntrFrameWnd* m_pDocFrame;

    HMENU m_hSharedMenu;                   // the menus of the container and the object
    OLEMENUGROUPWIDTHS m_menuWidths;
    HOLEMENU m_hOleMenu;
    RECT m_rectPos;                        // of the object, in the window of the container
    RECT m_rectClip;                       // the visible part of that window
    BOOL m_bInsideRecalc;
    BOOL m_bPreviewMode;
    HMENU m_hMenuHelpPopup;                // the help menu of the object inside that of the container
    HMENU _m_Reserved;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL OnCreateControlBars(CWnd *, CWnd *);
    virtual BOOL OnCreateControlBars(CFrameWnd* pWndFrame, CFrameWnd* pWndDoc);
    virtual void RepositionFrame(LPCRECT position, LPCRECT clip);
    virtual LRESULT OnSetMessageString(WPARAM, LPARAM);
    virtual BOOL BuildSharedMenu();
    virtual void DestroySharedMenu();
    virtual HMENU GetInPlaceMenu();
    virtual void OnRequestPositionChange(LPCRECT lpRect);
    BOOL PreTranslateMessage(MSG*) override;
    HRESULT BuildSharedMenu(BOOL docObject = FALSE);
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
    HWND m_hWnd = nullptr;
    COleControlSite* m_pSite = nullptr;
    BOOL m_bAutoRadioButton = FALSE;
};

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
    UINT GetLastError() const { return m_nLastError; }

protected:
    UINT m_nLastError = static_cast<UINT>(-1);      // what the OLE dialog function returned
};

//=============================================================================
// COleUILinkInfo - gives the OLE dialogs access to the links of a document
//=============================================================================
class COleUILinkInfo : public IOleUILinkInfoW {
public:
    explicit COleUILinkInfo(COleDocument* document);
    explicit COleUILinkInfo(COleClientItem* item);

    COleDocument* m_pDocument;
    COleClientItem* m_pSelectedItem;
    POSITION m_pos;
    COleClientItem* m_pItem;
    BOOL m_bUpdateLinks;
    BOOL m_bUpdateEmbeddings;

    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
    DWORD STDMETHODCALLTYPE GetNextLink(DWORD link) override;
    HRESULT STDMETHODCALLTYPE SetLinkUpdateOptions(DWORD link, DWORD options) override;
    HRESULT STDMETHODCALLTYPE GetLinkUpdateOptions(DWORD link, DWORD* options) override;
    HRESULT STDMETHODCALLTYPE SetLinkSource(DWORD link, LPWSTR name, ULONG fileLength, ULONG* eaten, BOOL validate) override;
    HRESULT STDMETHODCALLTYPE GetLinkSource(DWORD link, LPWSTR* name, ULONG* fileLength, LPWSTR* fullType,
                                            LPWSTR* shortType, BOOL* available, BOOL* selected) override;
    HRESULT STDMETHODCALLTYPE OpenLinkSource(DWORD link) override;
    HRESULT STDMETHODCALLTYPE UpdateLink(DWORD link, BOOL errorMessage, BOOL reserved) override;
    HRESULT STDMETHODCALLTYPE CancelLink(DWORD link) override;
    HRESULT STDMETHODCALLTYPE GetLastUpdate(DWORD link, FILETIME* time) override;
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
    enum Selection { createNewItem, insertFromFile, linkToFile };
    OLEUIINSERTOBJECTW m_io;
protected:
    WCHAR m_szFileName[MAX_PATH]{};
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
    enum Selection { pasteLink = 1, pasteNormal, pasteStatic, pasteOther };
    OLEUIPASTESPECIALW m_ps;
protected:
    UINT m_arrLinkTypes[8]{};
};

//=============================================================================
// COlePropertiesDialog - OLE Properties Dialog
//=============================================================================
class COlePropertiesDialog : public COleDialog {
    DECLARE_DYNAMIC(COlePropertiesDialog)
public:
    OLEUIOBJECTPROPSW m_op;
    OLEUIGNRLPROPSW m_gp;       // the page "General"
    OLEUIVIEWPROPSW m_vp;       // the page "View"
    OLEUILINKPROPSW m_lp;       // the page "Link"
    PROPSHEETHEADERW m_psh;

    COlePropertiesDialog(COleClientItem* pItem, UINT nScaleMin = 10, UINT nScaleMax = 500,
                         CWnd* pParentWnd = nullptr);
    ~COlePropertiesDialog() override;

    INT_PTR DoModal() override;
    virtual BOOL OnApplyScale(COleClientItem* item, int currentScale, BOOL relativeToOriginal);
    BOOL OnInitDialog() override;

    COleDocument* m_pDoc;

    // What the pages ask about the object and tell it.
    struct XOleUIObjInfo : IOleUIObjInfoW {
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
        ULONG STDMETHODCALLTYPE AddRef() override;
        ULONG STDMETHODCALLTYPE Release() override;
        HRESULT STDMETHODCALLTYPE GetObjectInfo(DWORD object, DWORD* size, LPWSTR* label, LPWSTR* type,
                                                LPWSTR* shortType, LPWSTR* location) override;
        HRESULT STDMETHODCALLTYPE GetConvertInfo(DWORD object, CLSID* classId, WORD* format, CLSID* convertDefault,
                                                 LPCLSID* excluded, UINT* excludedCount) override;
        HRESULT STDMETHODCALLTYPE ConvertObject(DWORD object, REFCLSID newClass) override;
        HRESULT STDMETHODCALLTYPE GetViewInfo(DWORD object, HGLOBAL* metafile, DWORD* aspect, int* currentScale) override;
        HRESULT STDMETHODCALLTYPE SetViewInfo(DWORD object, HGLOBAL metafile, DWORD aspect, int currentScale,
                                              BOOL relativeToOriginal) override;

    private:
        COlePropertiesDialog& Dialog();
        COleClientItem* Item(DWORD object);
    } m_xOleUIObjInfo;
    COleUILinkInfo m_xLinkInfo;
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
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    // Nested control data source
    class CControlDataSource : public COleDataSource {
    public:
        CControlDataSource(COleControl*);
        BOOL OnRenderGlobalData(FORMATETC*, HGLOBAL*) override;
        BOOL OnRenderFileData(FORMATETC*, CFile*) override;
        BOOL OnRenderData(FORMATETC*, STGMEDIUM*) override;
        BOOL OnSetData(FORMATETC*, STGMEDIUM*, BOOL) override;
        COleControl* m_pCtrl;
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
    BOOL VerifyUserLicense();
    BOOL VerifyLicenseKey(BSTR bstrKey);
    BOOL SetLicenseKey(const wchar_t* lpszLicenseKey);

    // Persistence
    void Serialize(CArchive& ar) override;
    void DoDataExchange(CDataExchange* pDX) override;
    BOOL OnGetExtent(DVASPECT dwDrawAspect, SIZE& size);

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
    void SetModifiedFlag(BOOL bModified = TRUE);
    BOOL GetModifiedFlag() const;
    ULONG InternalAddRef();
    ULONG InternalRelease();
    ULONG InternalQueryInterface(REFIID riid, void** ppv);
    void GetControlSize(int* pCX, int* pCY);
    BOOL SetControlSize(int cx, int cy);
    void BoundPropertyChanged(DISPID dispid);
    BOOL BoundPropertyRequestEdit(DISPID dispid);
    void InvalidateControl(LPCRECT lpRect = nullptr, BOOL bErase = TRUE);

    // Property pages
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

    // Window
    LONG OnPosRectChange(LPCRECT lprcPosRect);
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

public:
    // Virtual functions in the order of the public headers.
    virtual void GetClientRect(LPRECT) const;
    virtual BOOL DoPropExchange(CPropExchange* pPX);
    virtual void OnResetState();
    virtual void OnDraw(CDC* pDC, const CRect& rcBounds, const CRect& rcInvalid);
    virtual void OnDrawMetafile(CDC *, const CRect &);
    virtual HRESULT GetClassID(LPCLSID);
    virtual void GetMessageString(UINT, CString &) const;
    virtual void DisplayError(SCODE, LPCTSTR, LPCTSTR, LPCTSTR, UINT);
    virtual void OnSetClientSite();
    virtual BOOL OnSetExtent(LPSIZEL);
    virtual void OnClose(DWORD dwSaveOption);
    virtual BOOL OnSetObjectRects(LPCRECT lprcPosRect, LPCRECT lprcClipRect);
    virtual void OnEventAdvise(BOOL);
    virtual void OnClick(USHORT);
    virtual void OnKeyDownEvent(USHORT, USHORT);
    virtual void OnKeyUpEvent(USHORT, USHORT);
    virtual void OnKeyPressEvent(USHORT);
    virtual void OnAppearanceChanged();
    virtual void OnBackColorChanged();
    virtual void OnBorderStyleChanged();
    virtual void OnEnabledChanged();
    virtual void OnTextChanged();
    virtual void OnFontChanged();
    virtual void OnForeColorChanged();
    virtual void OnGetControlInfo(LPCONTROLINFO pControlInfo);
    virtual BOOL OnMnemonic(LPMSG pMsg);
    virtual void OnAmbientPropertyChange(DISPID dispid);
    virtual void OnFreezeEvents(BOOL);
    virtual HMENU OnGetInPlaceMenu();
    virtual void OnShowToolBars();
    virtual void OnHideToolBars();
    virtual BOOL OnGetColorSet(DVTARGETDEVICE *, HDC, LPLOGPALETTE *);
    virtual BOOL OnGetViewExtent(DWORD, LONG, DVTARGETDEVICE *, LPSIZEL);
    virtual BOOL OnGetViewRect(DWORD, LPRECTL);
    virtual DWORD OnGetViewStatus();
    virtual BOOL OnQueryHitPoint(DWORD, LPCRECT, POINT, LONG, DWORD *);
    virtual BOOL OnQueryHitRect(DWORD, LPCRECT, LPCRECT, LONG, DWORD *);
    virtual BOOL OnGetNaturalExtent(DWORD, LONG, DVTARGETDEVICE *, HDC, DVEXTENTINFO *, LPSIZEL);
    virtual BOOL OnRenderGlobalData(LPFORMATETC, HGLOBAL *);
    virtual BOOL OnRenderFileData(LPFORMATETC, CFile *);
    virtual BOOL OnRenderData(LPFORMATETC, LPSTGMEDIUM);
    virtual BOOL OnSetData(LPFORMATETC, LPSTGMEDIUM, BOOL);
    virtual BOOL OnEnumVerbs(LPENUMOLEVERB *);
    virtual BOOL OnDoVerb(LONG, LPMSG, HWND, LPCRECT);
    virtual BOOL OnEdit(LPMSG, HWND, LPCRECT);
    virtual int OnProperties(MSG* pMsg, HWND hWnd, const RECT* lpRect);
    virtual BOOL OnGetDisplayString(DISPID, CString &);
    virtual BOOL OnMapPropertyToPage(DISPID dispid, CLSID* pclsid, BOOL* pbPageOptional);
    virtual BOOL OnGetPredefinedStrings(DISPID, CStringArray *, CDWordArray *);
    virtual BOOL OnGetPredefinedValue(DISPID, DWORD, VARIANT *);
    virtual BOOL IsSubclassedControl();
    virtual void ReparentControlWindow(HWND, HWND);
    virtual DWORD GetControlFlags();
    virtual DWORD GetActivationPolicy();
    virtual BOOL OnInactiveSetCursor(LPCRECT, long, long, DWORD, BOOL);
    virtual void OnInactiveMouseMove(LPCRECT, long, long, DWORD);
    virtual BOOL OnWindowlessMessage(UINT, WPARAM, LPARAM, LRESULT *);
    virtual IDropTarget *GetWindowlessDropTarget();
    virtual void GetClientOffset(long *, long *) const;
    virtual UINT ParentToClient(LPCRECT, LPPOINT, BOOL) const;
    virtual void ClientToParent(LPCRECT, LPPOINT) const;
    virtual BOOL CreateControlWindow(HWND, const CRect &, LPCRECT);
    virtual void SetInitialDataFormats();
    virtual const AFX_EVENTMAP *GetEventMap() const;
    virtual void OnReflectorDestroyed();
    virtual HRESULT OnOpen(BOOL, LPMSG);
    virtual CControlFrameWnd *CreateFrameWindow();
    virtual void ResizeFrameWindow(int, int);
    virtual void OnFrameClose();
    virtual HRESULT OnHide();
    virtual HRESULT OnActivateInPlace(BOOL, LPMSG);
    virtual void AddFrameLevelUI();
    virtual void RemoveFrameLevelUI();
    virtual BOOL BuildSharedMenu();
    virtual void DestroySharedMenu();
    virtual LPCLSID GetPropPageIDs(ULONG &);
    virtual UINT GetUserTypeNameID();
    virtual DWORD GetMiscStatus();
    void OnFinalRelease() override;
    BOOL IsInvokeAllowed(DISPID) override;
    BOOL GetDispatchIID(IID*) override;
    const AFX_CONNECTIONMAP*GetConnectionMap() const override;
    const AFX_INTERFACEMAP*GetInterfaceMap() const override;
    BOOL OnCreateAggregates() override;
    IUnknown*GetInterfaceHook(const void*) override;
    BOOL GetExtraConnectionPoints(CPtrArray*) override;
    IConnectionPoint*GetConnectionHook(const IID&) override;
    LRESULT WindowProc(UINT, WPARAM, LPARAM) override;
    LRESULT DefWindowProcW(UINT, WPARAM, LPARAM) override;
    BOOL OnSetExtent(DVASPECT dwDrawAspect, const SIZE& size);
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
