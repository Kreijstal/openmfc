#pragma once

#include "openmfc/afxmfc.h"

class CDockSite : public CBasePane {
    DECLARE_DYNCREATE(CDockSite)
public:
    CDockSite() = default;
    ~CDockSite() override;

    void SetDockingManager(CDockingManager* manager);

    CObList m_lstControlBars;
    CObList m_lstDockBarRows;
    UINT m_nDockBarID = 0;

protected:
    void PostNcDestroy() override;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL IsDragMode() const;
    virtual CDockingPanesRow *CreateRow(CDockSite *, int, int);
    virtual void DockPane(CPane *, AFX_DOCK_METHOD, LPCRECT);
    virtual BOOL DockPaneLeftOf(CPane *, CPane *);
    virtual void RemovePane(CPane *, AFX_DOCK_METHOD);
    virtual BOOL MovePane(CPane *, UINT, CPoint);
    virtual void OnInsertRow(POSITION);
    virtual void OnRemoveRow(POSITION, BOOL);
    virtual int OnResizeRow(CDockingPanesRow *, int);
    virtual void OnShowRow(POSITION, BOOL);
    virtual void OnSizeParent(CRect &, UINT, BOOL, int) { }
    virtual void RepositionPanes(CRect &);
    virtual void FixupVirtualRects();
    virtual BOOL ShowPane(CBasePane *, BOOL, BOOL, BOOL);
    virtual CPane *PaneFromPoint(CPoint);
    virtual void AdjustDockingLayout();
    virtual UINT GetDockSiteID() const;
    virtual BOOL OnSetWindowPos(const CWnd *, const CRect &, UINT);
    virtual BOOL Create(DWORD style, const RECT& rect, CWnd* parent, DWORD controlBarStyle,
    CCreateContext* context);
    virtual BOOL CreateEx(DWORD extended, DWORD style, const RECT& rect, CWnd* parent,
    DWORD controlBarStyle, CCreateContext* context);
    const AFX_MSGMAP *GetMessageMap() const override;
    void CalcWindowRect(RECT*, UINT) override;
    BOOL IsResizable() const override { return FALSE; }
    BOOL DoesAllowDynInsertBefore() const override { return FALSE; }
    BOOL CanAcceptPane(const CBasePane*) const override;
    void AdjustLayout() override;
    BOOL IsAccessibilityCompatible() override { return FALSE; }
    CSize CalcFixedLayout(BOOL, BOOL) override;
};
static_assert(sizeof(CDockSite) == 0x220);
static_assert(offsetof(CDockSite, m_lstControlBars) == 0x1a8);
static_assert(offsetof(CDockSite, m_lstDockBarRows) == 0x1e0);
static_assert(offsetof(CDockSite, m_nDockBarID) == 0x218);

class CAutoHideDockSite : public CDockSite {
    DECLARE_DYNCREATE(CAutoHideDockSite)
public:
    BOOL CanAcceptPane(const CBasePane* pane) const override;

    int m_nOffsetLeft = 0;
    int m_nOffsetRight = 0;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL AllowShowOnPaneMenu() const { return FALSE; }
    const AFX_MSGMAP *GetMessageMap() const override;
    void DockPane(CPane *, AFX_DOCK_METHOD, LPCRECT) override;
    void RepositionPanes(CRect &) override;
};
static_assert(sizeof(CAutoHideDockSite) == 0x228);
static_assert(offsetof(CAutoHideDockSite, m_nOffsetLeft) == 0x220);

namespace openmfc::detail::mfccore {
RECT EmptyDockSiteBounds(RECT bounds, DWORD alignment);
void ForgetDockSite(CDockingManager* manager, CDockSite* site);

// The rows of toolbars and menu bars in a dock site.
void DockBarInSite(CDockSite& site, CPane& bar, const RECT* screen);
bool DockBarLeftOf(CPane& bar, CPane& neighbor);
void RemoveBarFromSite(CPane& bar);
// Places the bars and returns the thickness of the site.
int LayoutDockSiteRows(CDockSite& site, int available);
// A site has its new size before a row is in its list, or has left it.
bool DockSiteRowsChange();
// Makes a bar of the library a toolbar control of Windows.
void UseCommonControl(CMFCToolBar& bar);
// Lays out the frame that owns the bar, after the bar was shown or hidden.
void RelayoutBarOwner(CBasePane& bar);
void ConfigureAutoHideRow(void* row, int extraSpace, BOOL trailingEdge);
void ArrangeAutoHideRow(void* row, int offset);
}
