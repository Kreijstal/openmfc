#pragma once

#include "openmfc/afxwin.h"

class CMFCToolBarsListCheckBox : public CCheckListBox {
public:
    CMFCToolBarsListCheckBox() = default;
    ~CMFCToolBarsListCheckBox() override;
    void EnableCheck(int index, BOOL enable);
    BOOL IsCheckEnabled(int index) const;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonDblClk(UINT flags, CPoint point);
    void OnKeyDown(UINT key, UINT repeat, UINT flags);
    LRESULT OnLBAddString(WPARAM wp, LPARAM lp);
    LRESULT OnLBInsertString(WPARAM wp, LPARAM lp);
    LRESULT OnLBResetContent(WPARAM wp, LPARAM lp);
    LRESULT OnLBDeleteString(WPARAM wp, LPARAM lp);
    void OnNewString(int index);
    CArray<BOOL, BOOL> m_arCheckData;
};

static_assert(sizeof(CMFCToolBarsListCheckBox) == 0x118);
static_assert(offsetof(CMFCToolBarsListCheckBox, m_arCheckData) == 0xf0);
