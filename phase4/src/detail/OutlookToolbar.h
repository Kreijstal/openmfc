#pragma once

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

namespace openmfc::detail::outlook {

class OutlookToolbar final : public CMFCToolBar {
public:
    explicit OutlookToolbar(CMFCBaseTabCtrl* parent) : tabs(parent) { m_bLocked = TRUE; }
    CRuntimeClass* GetRuntimeClass() const override;
    void AdjustLayout() override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;
    ButtonIndexMap buttonTabs;
    CMFCBaseTabCtrl* tabs;
};
static_assert(offsetof(OutlookToolbar, buttonTabs) == 0x1350);
static_assert(offsetof(OutlookToolbar, tabs) == 0x1388);
static_assert(sizeof(OutlookToolbar) == 0x1390);

} // namespace openmfc::detail::outlook
