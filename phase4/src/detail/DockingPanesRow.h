#pragma once

#include "openmfc/afxmfc.h"

class CDockSite;

// A row of a dock site. Its bars keep the place where they were docked: when
// the frame is too narrow they move together, and the virtual rectangle of
// each bar remembers where it belongs.
class CDockingPanesRow : public CObject {
public:
    CDockingPanesRow(CDockSite* site, int offset, int height);
    ~CDockingPanesRow() override;
    CRuntimeClass* GetRuntimeClass() const override;

    // Virtual functions in the order of the public headers.
    virtual BOOL Create() { return TRUE; }
    virtual void GetAvailableSpace(CRect& rect);
    virtual int GetVisibleCount();
    virtual CSize CalcFixedLayout(BOOL stretch, BOOL horizontal);
    virtual void AddPane(CPane* pane, AFX_DOCK_METHOD method, LPCRECT screen, BOOL last);
    virtual void AddPaneFromRow(CPane* pane, AFX_DOCK_METHOD method);
    virtual void RemovePane(CPane* pane);
    virtual void ArrangePanes(int margin, int spacing);
    virtual int ResizeByPaneDivider(int) { return 0; }
    virtual int Resize(int offset);
    virtual void Move(int offset);
    virtual void ArrangePanes(CPane* initial);
    virtual void RepositionPanes(CRect& area, UINT side, BOOL expand, int offset);
    virtual BOOL IsEmpty() const { return m_lstControlBars.IsEmpty(); }
    virtual void UpdateVisibleState(BOOL delay);
    virtual void ShowDockSiteRow(BOOL show, BOOL delay);
    virtual BOOL ReplacePane(CPane* pane, CPane* replacement);
    virtual BOOL ShowPane(CPane* pane, BOOL show, BOOL delay);
    virtual void OnResizePane(CBasePane*) {}
    virtual BOOL IsVisible() const { return m_bVisible; }
    virtual int GetAvailableLength(BOOL useVirtual) const;
    virtual BOOL IsExclusiveRow() const;
    virtual void OnInsertPane(CPane* pane);

    using Position = CObList::POSITION;

    bool IsHorizontal() const { return (m_dwRowAlignment & (CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM)) != 0; }
    void GetWindowRect(CRect& rect) const;
    void GetClientRect(CRect& rect) const;
    void ScreenToClient(CRect& rect) const;
    CPane* FindFirstVisiblePane(BOOL forward) const;
    int GetMaxPaneSize(BOOL skipHidden) const;
    void GetGroupFromPane(CPane* pane, CObList& group) const;
    int CalcLastPaneOffset() const;
    void SetExtra(int space, int alignment) { m_nExtraSpace = space; m_nExtraAlignment = alignment; }

    void MovePane(CPane* pane, CPoint offset, BOOL swap, HDWP& positions);
    void MovePane(CPane* pane, const CRect& screen, HDWP& positions);
    void MovePane(CPane* pane, int offset, bool forward, HDWP& positions);
    void MovePane(CPane* pane, int absoluteOffset, HDWP& positions);
    BOOL CheckPanes(const CRect& target, CPane* pane, bool forward, CPoint offset, BOOL swap, HDWP& positions);
    void OffsetFromRect(const CRect& rect, CPoint& offset, bool forward) const;
    BOOL IsEnoughSpaceToMove(CPane* pane, bool forward, int& allowed);
    void MoveTrailingPanes(Position start, CPoint offset, bool forward, CPane* skip, HDWP& positions);
    void ResolveIntersection(CPane* pane, bool forward, HDWP& positions);
    int GetOutOfBoundsOffset(CPane* pane, BOOL leftTop) const;
    void ShiftPanes(CPane* pane, int offset, BOOL forward);
    void AdjustPaneToRowArea(CPane* pane, const CRect& screenRow, HDWP& positions);
    void FixupVirtualRects(bool moveBack, CPane* exclude);
    void ExpandStretchedPanes();
    void RedrawAll();

    // A transaction moves the rectangles of the bars first and the windows at the end.
    void BeginTrans();
    void CommitTrans();
    void ExpandStretchedPanesRect();
    int GetAvailableLengthRect() const;
    int StretchPaneRect(CPane* pane, int size);
    void ArrangePanesRect(CPane* initial);
    void ResolveIntersectionRect(CPane* pane, bool forward);
    int GetOutOfBoundsOffsetRect(CPane* pane, BOOL leftTop) const;
    void ShiftPanesRect(CPane* pane, int offset, BOOL forward);
    void MovePaneRect(CPane* pane, int offset, bool forward);

    // Members in the order of the public headers.
    BOOL m_bIgnoreBarVisibility = FALSE;
    BOOL m_bVisible = TRUE;
    int m_nRowHeight;
    int m_nRowSavedHeight = 0;
    int m_nMinHeight = 0;
    int m_nRowOffset;
    int m_nExtraSpace = 0;
    int m_nExtraAlignment = 0;
    CObList m_lstControlBars;
    DWORD m_dwRowAlignment;
    CDockSite* m_pParentDockBar;

private:
    std::vector<CPane*> Panes() const;
    bool Counts(CPane* pane) const { return pane->IsVisible() || m_bIgnoreBarVisibility; }
    int Lead(const CRect& rect) const { return IsHorizontal() ? rect.left : rect.top; }
    int Trail(const CRect& rect) const { return IsHorizontal() ? rect.right : rect.bottom; }
    int Length(const CRect& rect) const { return Trail(rect) - Lead(rect); }
    int Across(const CRect& rect) const { return IsHorizontal() ? rect.Height() : rect.Width(); }
    CPoint Along(int offset) const { return IsHorizontal() ? CPoint(offset, 0) : CPoint(0, offset); }
    CRect PaneRect(CPane* pane) const;   // in the client area of the dock site
    void MoveAlong(CPane* pane, const CRect& target, HDWP& positions);
    void PlacePane(CPane* pane, const CRect& rect, HDWP& positions);
    void ShrinkFromEnd(int excessLength);
    void AttachPane(CPane* pane, const CRect& rect, UINT flags);
    void MoveTowardsVirtualRects(int step);
};
