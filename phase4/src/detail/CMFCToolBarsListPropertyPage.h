#pragma once

#include "detail/CMFCToolBarsListCheckBox.h"
#include "openmfc/afxmfc.h"

class CMFCToolBarsListPropertyPage : public CPropertyPage {
public:
    explicit CMFCToolBarsListPropertyPage(CFrameWnd* parent = nullptr);

    CButton m_wndTextLabels;
    CButton m_bntRenameToolbar;
    CButton m_btnNewToolbar;
    CButton m_btnDelete;
    CButton m_btnReset;
    CMFCToolBarsListCheckBox m_wndToolbarList;
    BOOL m_bTextLabels = FALSE;
    CMFCToolBar* m_pSelectedToolbar = nullptr;
    BOOL m_bUserDefinedToolbars = FALSE;
    CFrameWnd* m_pParentFrame;

    CRuntimeClass* GetRuntimeClass() const override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    BOOL OnInitDialog() override;
    void OnSelchangeToolbarList();
    void OnDblClkToolBarList();
    void OnResetToolbar();
    void OnResetAllToolbars();
    void OnDeleteToolbar();
    void OnNewToolbar();
    void OnRenameToolbar();
    void OnTextLabels();
    void ShowToolBar(CMFCToolBar* toolbar, BOOL show);

private:
    CMFCToolBar* ToolbarAt(int index) const;
    void SelectToolbar(CMFCToolBar& toolbar, const CString& title, BOOL visible);
};

static_assert(sizeof(CMFCToolBarsListPropertyPage) == 0x718);
static_assert(offsetof(CMFCToolBarsListPropertyPage, m_wndToolbarList) == 0x5e0);
static_assert(offsetof(CMFCToolBarsListPropertyPage, m_bUserDefinedToolbars) == 0x708);
