#pragma once

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/ClassTables.h"
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CMFCOutlookBarToolBar__KAPEBUAFX_MSGMAP__XZ();

namespace openmfc::detail::outlook {

class OutlookToolbar final : public CMFCToolBar {
public:
    explicit OutlookToolbar(CMFCBaseTabCtrl* parent) : tabs(parent) {
        m_bLocked = TRUE;
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCOutlookBarToolBar);
    }
    CRuntimeClass* GetRuntimeClass() const override;
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCOutlookBarToolBar__KAPEBUAFX_MSGMAP__XZ(); }
    void AdjustLayout() override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;
    ButtonIndexMap buttonTabs;
    CMFCBaseTabCtrl* tabs;
};
static_assert(offsetof(OutlookToolbar, buttonTabs) == 0x1350);
static_assert(offsetof(OutlookToolbar, tabs) == 0x1388);
static_assert(sizeof(OutlookToolbar) == 0x1390);

} // namespace openmfc::detail::outlook
