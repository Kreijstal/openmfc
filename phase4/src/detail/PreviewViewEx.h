#pragma once
// The print preview of the feature pack (afxpreviewviewex.h).
#include "detail/CPreviewViewSupport.h"

class CMFCPrintPreviewToolBar : public CMFCToolBar {
public:
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override;
    INT_PTR OnToolHitTest(CPoint point, TOOLINFOW* info) const override { return CMFCToolBar::OnToolHitTest(point, info); }
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
};
static_assert(sizeof(CMFCPrintPreviewToolBar) == sizeof(CMFCToolBar));

// Shows the commands on the ribbon if the frame has one, otherwise on a
// toolbar of its own, which fills the dialog bar of the preview.
class CPreviewViewEx : public CPreviewView {
public:
    ~CPreviewViewEx() override;
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override;
    void OnDisplayPageNumber(UINT page, UINT displayed) override;

    int OnCreate(CREATESTRUCTW* create);
    void OnSize(UINT type, int cx, int cy);
    void OnUpdatePreviewNumPage(CCmdUI* ui);
    void SetToolbarSize();

    CMFCPrintPreviewToolBar m_wndToolBar;
    CMFCStatusBar* m_pWndStatusBar = nullptr;
    CMFCRibbonBar* m_pWndRibbonBar = nullptr;
    CMFCRibbonButton* m_pNumPageButton = nullptr;
    int m_iOnePageImageIndex = -1;
    int m_iTwoPageImageIndex = -1;
    int m_iPagesBtnIndex = -1;
    int m_nSimpleType = 0;
    BOOL m_bIsStatusBarSimple = FALSE;
    CSize m_recentToolbarSize{-1, -1};

private:
    BOOL CreateToolBar();
};
static_assert(sizeof(CPreviewViewEx) == 5536);
