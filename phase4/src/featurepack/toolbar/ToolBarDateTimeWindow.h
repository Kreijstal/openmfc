#pragma once
// The control window of CMFCToolBarDateTimeCtrl.

#include "openmfc/afxmfc.h"

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCToolBarDateTimeCtrlImpl__KAPEBUAFX_MSGMAP__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDateTimeCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__Create_CDateTimeCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CWnd* control, DWORD style, const RECT* bounds, CWnd* parent, UINT id);

class CMFCToolBarDateTimeCtrlImpl : public CWnd {
public:
    // The virtual function that CDateTimeCtrl adds.
    virtual BOOL Create(DWORD style, const RECT& bounds, CWnd* parent, UINT id) {
        return impl__Create_CDateTimeCtrl__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(this, style, &bounds, parent, id);
    }
    // The class has no type information of its own.
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CDateTimeCtrl__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CMFCToolBarDateTimeCtrlImpl__KAPEBUAFX_MSGMAP__XZ();
    }

    bool m_bMonthCtrlDisplayed = false;
};
static_assert(sizeof(CMFCToolBarDateTimeCtrlImpl) == 240);
