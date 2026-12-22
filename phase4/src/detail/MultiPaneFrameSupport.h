#pragma once

#include "openmfc/afxmfc.h"
#include <vector>

class CMultiPaneFrameWnd : public CPaneFrameWnd {
public:
    CMultiPaneFrameWnd();
    ~CMultiPaneFrameWnd() override;

    static CRuntimeClass* AFXAPI GetThisClass();
    CRuntimeClass* GetRuntimeClass() const override;
    void AddPane(CBasePane* pane) override;
    void RemovePane(CBasePane* pane, BOOL destroy = FALSE);
    void AdjustLayout() override;
    CWnd* GetPane() const override;
    CWnd* GetFirstVisiblePane() const override;
    void Serialize(CArchive& archive) override;

    void* GetContainerManager() { return m_containerManager; }
    const void* GetContainerManager() const { return m_containerManager; }
    int OnCreate(CREATESTRUCTW* create);
    void OnClose();
    void OnGetMinMaxInfo(MINMAXINFO* limits);
    void OnSize(UINT type, int width, int height);
    LRESULT OnCaptionDoubleClick(WPARAM hit, LPARAM);

protected:
    const AFX_MSGMAP* GetMessageMap() const override;

private:
    alignas(void*) unsigned char m_containerManager[0xa0];

public:
    HWND m_hWndLastFocused = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL DockFrame(CPaneFrameWnd *, AFX_DOCK_METHOD);
    virtual BOOL DockPane(CDockablePane *);
    virtual BOOL AddRecentPane(CDockablePane *);
    virtual void DockRecentPaneToMainFrame(CDockablePane *);
    virtual BOOL InsertPane(CBasePane *, CBasePane *, BOOL);
    BOOL CanBeDockedToPane(const CDockablePane *) const override;
    BOOL CanBeAttached() const override;
    void RemovePane(CBasePane *, BOOL, BOOL) override;
    void ReplacePane(CBasePane *, CBasePane *) override;
    void CheckGripperVisibility() override;
    BOOL SetPreDockState(AFX_PREDOCK_STATE, CBasePane *, AFX_DOCK_METHOD) override;
    void OnDockToRecentPos() override;
    int GetPaneCount() const override;
    int GetVisiblePaneCount() const override;
    CString GetCaptionText() override;
    void CalcExpectedDockedRect(CWnd *, CPoint, CRect &, BOOL &, CDockablePane **) override;
    CBasePane *PaneFromPoint(CPoint, int, BOOL) override;
    void OnPaneRecalcLayout() override;
    BOOL SaveState(LPCTSTR, UINT) override;
    BOOL LoadState(LPCTSTR, UINT) override;
    void SetDockState(CDockingManager *) override;
    void StoreRecentDockSiteInfo(CPane *) override;
    void StoreRecentTabRelatedInfo(CDockablePane *, CDockablePane *) override;
    void OnShowPane(CDockablePane *, BOOL) override;
    void RemoveNonValidPanes() override;
    void OnSetRollUpTimer() override;
    void OnKillRollUpTimer() override;
    void AdjustPaneFrames() override;
    void ConvertToTabbedDocument() override;
    void SaveRecentFloatingState() override;
    void CloseMiniFrame() override;
    CDockablePane *DockPaneStandard(BOOL &) override;
};

namespace openmfc::detail {
int MiniFramePaneCount(void* frame);
void FinishTabInsertion(CBaseTabbedPane& group, CWnd& pane, HWND previous);
void ReplaceFloatingPaneRegistration(CPaneFrameWnd& frame, CBasePane& oldPane, CBasePane& newPane);
CDockablePane* MergeContainerTabs(CDockablePane& target, void* sourceManager);
CDockablePane* AttachContainerTabs(CDockablePane& target, CWnd& sourceHost,
    const std::vector<CDockablePane*>& panes, void* sourceManager);
void AdoptTransferredPane(CDockablePane& pane, CWnd& host, CWnd* previous, CPaneDivider* divider);
bool RestorePaneInFloatingFrame(CPane& pane, CPaneFrameWnd& frame, CDockingManager& manager, BOOL visible);
void FinishFloatingFrameRestore(CPaneFrameWnd& frame, bool show);
void ApplyDelayedMiniFrameVisibility(CPaneFrameWnd& frame, BOOL show);
CDockablePane* DockMultiPaneFrameAtPoint(CMultiPaneFrameWnd& frame, CPoint point, BOOL& docked, int method);
bool EndPaneFrameDockDrag(CPaneFrameWnd& frame);
void ClearPaneFrameDockPreview(CPaneFrameWnd& frame);
}
