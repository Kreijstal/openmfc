#pragma once
// CPaneContainer and CPaneContainerManager with the members and virtual
// functions of afxpanecontainer.h and afxpanecontainermanager.h.
//
// A manager owns a binary tree of containers. Each half of a container holds
// a pane, another container, or nothing; the divider separates the halves.
// The root only uses its left half. The functions of the manager and the
// destructors are exported C functions, so objects are created with
// NewPaneContainer or by the program.

#include "detail/CbarcoreSupport.h"

class CPaneContainerManager;

class CPaneContainer : public CObject {
public:
    enum BC_FIND_CRITERIA { BC_FIND_BY_LEFT_BAR, BC_FIND_BY_RIGHT_BAR, BC_FIND_BY_SLIDER, BC_FIND_BY_CONTAINER };

    CPaneContainer(CPaneContainerManager* pManager, CDockablePane* pLeftBar, CDockablePane* pRightBar, CPaneDivider* pSlider);
    ~CPaneContainer() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void Serialize(CArchive& ar) override;
    virtual void GetWindowRect(CRect& rect, BOOL bIgnoreVisibility) const;
    virtual void GetMinSize(CSize& size) const;
    virtual void GetMinSizeLeft(CSize& size) const;
    virtual void GetMinSizeRight(CSize& size) const;
    virtual int GetResizeStep() const;
    virtual void OnShowPane(CDockablePane* pBar, BOOL bShow);
    virtual void RemovePane(CDockablePane* pBar);
    virtual void DeletePane(CDockablePane* pBar, BC_FIND_CRITERIA barType);
    virtual void StoreRecentDockSiteInfo(CDockablePane* pBar);
    virtual void Move(CPoint ptNewLeftTop);
    virtual int StretchPaneContainer(int nOffset, BOOL bStretchHorz, BOOL bLeftBar, BOOL bMoveSlider, HDWP& hdwp);
    virtual int OnMoveInternalPaneDivider(int nOffset, HDWP& hdwp);
    virtual void ResizePane(int nOffset, CPane* pBar, CPaneContainer* pContainer, BOOL bHorz, BOOL bLeftBar, HDWP& hdwp);
    virtual int CalcAvailablePaneSpace(int nRequiredOffset, CPane* pBar, CPaneContainer* pContainer, BOOL bLeftBar);
    virtual CSize CalcAvailableSpace(CSize sizeStretch, BOOL bLeftBar);
    virtual void Resize(CRect rect, HDWP& hdwp, BOOL bRedraw);
    virtual void ResizePartOfPaneContainer(int nOffset, BOOL bLeftPart, HDWP& hdwp);
    virtual CPaneContainer* Copy(CPaneContainer* pParentContainer);

    CDockablePane* AddPane(CDockablePane* pBar);
    CDockablePane* AddRecentPane(CDockablePane* pBar, BOOL bLeft, int nPercent, const CRect& rectDocked);
    BOOL AddSubPaneContainer(CPaneContainer* pContainer, BOOL bRightNodeNew);
    void AddNode(CPaneContainer* pContainer);
    CPaneContainer* FindSubPaneContainer(const CObject* pObject, BC_FIND_CRITERIA findCriteria);
    CDockablePane* FindTabbedPane(UINT nID);
    CList<UINT, UINT>* GetAssociatedSiblingPaneIDs(CDockablePane* pBar);
    BOOL SetUpByID(UINT nID, CDockablePane* pBar);
    void SetPane(CDockablePane* pBar, BOOL bLeft);
    void SetPaneContainer(CPaneContainer* pContainer, BOOL bLeft);
    void SetPaneContainerManager(CPaneContainerManager* p, BOOL bDeep);

    BOOL IsEmpty() const { return IsLeftPartEmpty(FALSE) && IsRightPartEmpty(FALSE); }
    BOOL IsVisible() const { return !IsLeftPartEmpty(TRUE) || !IsRightPartEmpty(TRUE); }
    BOOL IsLeftPartEmpty(BOOL bCheckVisibility) const;
    BOOL IsRightPartEmpty(BOOL bCheckVisibility) const;
    BOOL IsLeftPane(CDockablePane* pBar) const { return pBar == m_pBarLeftTop; }
    BOOL IsLeftPaneContainer() const { return !m_pParentContainer || m_pParentContainer->m_pLeftContainer == this; }
    BOOL IsPaneDividerHorz() const;
    int GetNodeCount() const;
    int GetTotalReferenceCount() const;

    DWORD Release();
    void ReleaseEmptyPaneContainer();
    void RemoveNonValidPanes();
    void CalculateRecentSize();
    void CheckPaneDividerVisibility();
    void MoveWnd(CWnd* pWnd, int nOffset, BOOL bHorz);
    void SaveTabbedPane(CArchive& ar, CDockablePane* pBar);
    CDockablePane* LoadTabbedPane(CArchive& ar, CList<UINT, UINT>& lstBarIDs);

    CDockablePane* m_pBarLeftTop;
    CDockablePane* m_pBarRightBottom;
    CPaneDivider* m_pSlider;

    CPaneContainer* m_pLeftContainer;
    CPaneContainer* m_pRightContainer;
    CPaneContainer* m_pParentContainer;

    CPaneContainerManager* m_pContainerManager;

    int m_nRecentPercent;
    UINT m_nSavedLeftBarID;
    UINT m_nSavedRightBarID;
    UINT m_nSavedSliderID;
    LONG m_dwRefCount;

    BOOL m_bIsRecentSliderHorz;
    BOOL m_bSavedSliderVisibility;
    BOOL m_bDisposed;

    DWORD m_dwRecentSliderStyle;
    CRect m_rectRecentSlider;
    CRect m_rectSavedSliderRect;

    CList<UINT, UINT> m_lstSavedSiblingBarIDsLeft;
    CList<UINT, UINT> m_lstSavedSiblingBarIDsRight;
};

class CPaneContainerManager : public CObject {
public:
    CPaneContainerManager() = delete;
    ~CPaneContainerManager() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void Serialize(CArchive& ar) override;
    virtual BOOL Create(CWnd* pParentWnd, CPaneDivider* pDefaultSlider, CRuntimeClass* pContainerRTC);
    virtual BOOL AddPaneContainerManager(CPaneContainerManager& srcManager, BOOL bOuterEdge);
    virtual BOOL AddPaneContainerManager(CDockablePane* pTargetControlBar, DWORD dwAlignment,
        CPaneContainerManager& srcManager, BOOL bCopy);
    virtual BOOL AddPaneContainerManagerToDockablePane(CDockablePane* pTargetControlBar, CPaneContainerManager& srcManager);
    virtual void AddPane(CDockablePane* pControlBarToAdd);
    virtual CDockablePane* AddPaneToRecentPaneContainer(CDockablePane* pBarToAdd, CPaneContainer* pRecentContainer);
    virtual BOOL InsertPane(CDockablePane* pControlBarToInsert, CDockablePane* pTargetControlBar, DWORD dwAlignment,
        LPCRECT lpRect, AFX_DOCK_METHOD dockMethod);
    virtual int OnPaneDividerMove(CPaneDivider* pSlider, UINT uFlags, int nOffset, HDWP& hdwp);
    virtual void GetWindowRect(CRect& rect) const;
    virtual void GetAvailableSpace(CRect& rect) const;
    virtual BOOL RemovePaneFromPaneContainer(CDockablePane* pControlBar);
    virtual void ResizePaneContainers(UINT nSide, BOOL bExpand, int nOffset, HDWP& hdwp);
    virtual void ResizePaneContainers(CRect rect, HDWP& hdwp);
    virtual BOOL ReplacePane(CDockablePane* pBarOld, CDockablePane* pBarNew);
    virtual void GetMinMaxOffset(CPaneDivider* pSlider, int& nMinOffset, int& nMaxOffset, int& nStep);
    virtual BOOL OnShowPane(CDockablePane* pBar, BOOL bShow);
    virtual BOOL IsRootPaneContainerVisible() const;
    virtual void GetMinSize(CSize& size);
    virtual int GetVisiblePaneCount() const;
    virtual void EnableGrippers(BOOL bEnable);
    virtual void HideAll();
    virtual BOOL DoesContainFloatingPane();
    virtual BOOL DoesAllowDynInsertBefore() const;
    virtual CDockablePane* PaneFromPoint(CPoint point, int nSensitivity, BOOL bExactBar, BOOL& bIsTabArea, BOOL& bCaption);
    virtual BOOL CheckForMiniFrameAndCaption(CPoint point, CDockablePane** ppTargetControlBar);
    virtual CBasePane* GetFirstPane() const;
    virtual CWnd* GetDockSiteFrameWnd();
    virtual CWnd* GetFirstVisiblePane() const;
    virtual BOOL CanBeAttached() const;
    virtual void SetResizeMode(BOOL bResize);
    virtual void RemovePaneDivider(CPaneDivider* pSlider);
    virtual void StoreRecentDockSiteInfo(CDockablePane* pBar);
    virtual CPaneContainer* FindPaneContainer(CDockablePane* pBar, BOOL& bLeftBar);

    CObList m_lstControlBars;
    CObList m_lstSliders;

    CPaneContainer* m_pRootContainer;
    CRuntimeClass* m_pContainerRTC;
    CPaneDivider* m_pDefaultSlider;

    BOOL m_bDestroyRootContainer;
    CWnd* m_pDockSite;
};

namespace openmfc::detail {
// An empty container of the class that the manager uses.
CPaneContainer* NewPaneContainer(CPaneContainerManager& manager, CPaneContainer* parent = nullptr);
// The pane goes to this container when it is added to the divider again.
void ReservePlace(CPane& pane, CPaneContainer& container);
}
