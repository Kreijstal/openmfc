#pragma once

#include <cstring>
#include "detail/ClassTables.h"
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CMFCRibbonPanelMenu__KAPEBUAFX_MSGMAP__XZ();

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl___0CMFCRibbonPanelMenuBar__IEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(void*);

namespace openmfc::ribbon_side {
struct PanelPopup : CMFCPopupMenu {
    alignas(8) BYTE bar[0x1590]{};
    BOOL forceClose = FALSE;

    template<typename Init, typename... Args>
    explicit PanelPopup(Init init, Args... args) {
        init(bar, args...);
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCRibbonPanelMenu);
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonPanelMenu__SAPEAUCRuntimeClass__XZ();
    }
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCRibbonPanelMenu__KAPEBUAFX_MSGMAP__XZ(); }
    CMFCRibbonPanel* Panel() const {
        CMFCRibbonPanel* panel;
        std::memcpy(&panel, bar + 0x1560, sizeof(panel));
        return panel;
    }
    ~PanelPopup() override {
        CloseMenu();
        forceClose = FALSE;
        impl___1CMFCRibbonPanelMenuBar__UEAA_XZ(bar);
    }
};
static_assert(offsetof(PanelPopup, bar) == 0x19c8);
static_assert(offsetof(PanelPopup, forceClose) == 0x2f58);
static_assert(sizeof(PanelPopup) == 0x2f60);
} // namespace openmfc::ribbon_side
