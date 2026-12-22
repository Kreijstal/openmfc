#pragma once
// CMFCOutlookBarPane and CMFCOutlookBarPaneButton as native classes. Member
// names and order follow afxoutlookbarpane.h and afxoutlookbarpanebutton.h.

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>

#ifndef MS_ABI
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif
#endif

class CMFCOutlookBarPane;

class CMFCOutlookBarPaneButton : public CMFCToolBarButton {
public:
    CMFCOutlookBarPaneButton() = default;
    CRuntimeClass* GetRuntimeClass() const override;
    BOOL CanBeDropped(CMFCToolBar* toolbar) override;
    void OnDraw(CDC* dc, const CRect& rect, CMFCToolBarImages* images, BOOL horizontal, BOOL customize,
                BOOL highlight, BOOL drawBorder, BOOL grayDisabled) override;
    SIZE OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) override;
    void OnChangeParentWnd(CWnd* parent) override;
    void SetImage(int image) override;

    CMFCOutlookBarPane* m_pWndParentBar = nullptr;   // 0x88
    CSize        m_sizeImage{0, 0};           // 0x90
    BOOL         m_bIsWholeText = TRUE;       // 0x98
};
static_assert(offsetof(CMFCOutlookBarPaneButton, m_pWndParentBar) == 0x88);
static_assert(offsetof(CMFCOutlookBarPaneButton, m_bIsWholeText) == 0x98);
static_assert(sizeof(CMFCOutlookBarPaneButton) == 0xa0);

class CMFCOutlookBarPane : public CMFCToolBar {
public:
    CMFCOutlookBarPane();
    ~CMFCOutlookBarPane() override;
    CRuntimeClass* GetRuntimeClass() const override;
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    BOOL CanBeAttached() const override { return TRUE; }
    BOOL CanFloat() const override { return FALSE; }
    BOOL PreTranslateMessage(MSG* message) override;

    COLORREF m_clrRegText = CLR_INVALID;                  // 0x1350
    COLORREF m_clrTransparentColor = RGB(255, 0, 255);    // 0x1354
    COLORREF m_clrBackColor = 0;                          // 0x1358
    CMFCToolBarImages m_bmpBack;                          // 0x1360
    CMFCButton m_btnUp;                                   // 0x14f8
    CMFCButton m_btnDown;                                 // 0x2018
    UINT m_uiBackImageId = 0;                             // 0x2b38
    int  m_nSize = -1;                                    // 0x2b3c
    int  m_iScrollOffset = 0;                             // 0x2b40
    int  m_iFirstVisibleButton = 0;                       // 0x2b44
    int  m_nExtraSpace = 0;                               // 0x2b48
    HWND m_hRecentOutlookWnd = nullptr;                   // 0x2b50
    BOOL m_bScrollDown = FALSE;                           // 0x2b58
    BOOL m_bDrawShadedHighlight = FALSE;                  // 0x2b5c
    BOOL m_bDontAdjustLayout = FALSE;                     // 0x2b60
    BOOL m_bPageScrollMode = FALSE;                       // 0x2b64

public:
    // Virtual functions in the order of the public headers.
    virtual void OnEraseWorkArea(CDC *, CRect);
    virtual BOOL Create(CWnd *, DWORD, UINT, DWORD);
    const AFX_MSGMAP *GetMessageMap() const override;
    DWORD GetCurrentAlignment() const override;
    void DoPaint(CDC *) override;
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    AFX_CS_STATUS IsChangeState(int, CBasePane **) const override;
    BOOL OnBeforeFloat(CRect &, AFX_DOCK_METHOD) override;
    BOOL Dock(CBasePane *, LPCRECT, AFX_DOCK_METHOD) override;
    void RemoveAllButtons() override;
    BOOL CanBeRestored() const override;
    BOOL RestoreOriginalState() override;
    DROPEFFECT OnDragOver(COleDataObject *, DWORD, CPoint) override;
    void AdjustLocations() override;
    BOOL AllowShowOnList() const override { return FALSE; }
    CMFCToolBarButton *CreateDroppedButton(COleDataObject *) override;
    BOOL EnableContextMenuItems(CMFCToolBarButton *, CMenu *) override;
    void AddRemoveSeparator(const CMFCToolBarButton *, const CPoint &, const CPoint &) override { }
    BOOL SmartUpdate(const CObList &) override;
};
static_assert(offsetof(CMFCOutlookBarPane, m_clrRegText) == 0x1350);
static_assert(offsetof(CMFCOutlookBarPane, m_btnUp) == 0x14f8);
static_assert(offsetof(CMFCOutlookBarPane, m_btnDown) == 0x2018);
static_assert(offsetof(CMFCOutlookBarPane, m_uiBackImageId) == 0x2b38);
static_assert(offsetof(CMFCOutlookBarPane, m_hRecentOutlookWnd) == 0x2b50);
static_assert(sizeof(CMFCOutlookBarPane) == 0x2b68);

using OutlookBarPane = CMFCOutlookBarPane;

namespace openmfc::detail::outlook {
// Global UI colors and the regular toolbar font (?afxGlobalData@@).
enum class GlobalColor : unsigned {
    BtnFace = 0x28, BtnShadow = 0x2c, GrayedText = 0x44, BarHilite = 0x68, BarDkShadow = 0x6c,
    Window = 0x78, WindowText = 0x7c
};
COLORREF GetGlobalColor(GlobalColor color);
CFont* GetRegularFont();
int GetScreenColorDepth();

// The visual manager calls a pane needs. Managers defined by a client are
// called through the SDK virtual table; built-in ones by their overrides.
CSize ButtonExtraBorder();
void FillButtonInterior(CDC* dc, CMFCToolBarButton* button, const CRect& rect, CMFCVisualManager::AFX_BUTTON_STATE state);
void DrawButtonBorder(CDC* dc, CMFCToolBarButton* button, const CRect& rect, CMFCVisualManager::AFX_BUTTON_STATE state);
COLORREF ButtonTextColor(CMFCToolBarButton* button, CMFCVisualManager::AFX_BUTTON_STATE state);
}
