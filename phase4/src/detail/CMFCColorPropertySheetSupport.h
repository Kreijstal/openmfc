#pragma once
#include "openmfc/afxwin.h"

class CMFCColorPropertySheet : public CPropertySheet {
public:
    using CPropertySheet::CPropertySheet;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    CRuntimeClass* GetRuntimeClass() const override;
    BOOL OnNotify(WPARAM wp, LPARAM lp, LRESULT* result) override;
    BOOL PreTranslateMessage(MSG* message) override;
    BOOL OnInitDialog() override;
    void PostNcDestroy() override;
    void ResizeControl();
    void OnSize(UINT type, int width, int height);
    void LoadAcceleratorTable(UINT id);
    BOOL CreatePages(CWnd* parent, const CRect& bounds);
    HACCEL m_hAccelTable = nullptr;
};
static_assert(sizeof(CMFCColorPropertySheet) == 0x198);
