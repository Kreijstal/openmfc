#pragma once

#include "openmfc/afxwin.h"

class CMFCToolBarNameDialog : public CDialog {
public:
    explicit CMFCToolBarNameDialog(CWnd* parent = nullptr);

    CButton m_btnOk;
    CString m_strToolbarName;

    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void OnUpdateToolbarName();
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
};

static_assert(sizeof(CMFCToolBarNameDialog) == 0x220);
static_assert(offsetof(CMFCToolBarNameDialog, m_btnOk) == 0x130);
static_assert(offsetof(CMFCToolBarNameDialog, m_strToolbarName) == 0x218);
