#pragma once

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "detail/ClassTables.h"

extern "C" CRuntimeClass* impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ();

namespace openmfc::detail::cmfccustomizebutton {

struct CZButton final : CMFCToolBarMenuButton {
    CZButton() { openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCCustomizeButton); }
    CZButton(int command, const CString& caption) : m_nCommandID(command), m_str138(caption) {
        openmfc::detail::tables::InstallOnReturn(this, openmfc::detail::tables::of::CMFCCustomizeButton);
    }
    ~CZButton() override;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
    }
    void CopyFrom(const CMFCToolBarButton& source) override;
    void OnChangeParentWnd(CWnd* parent) override;
    void OnCancelMode() override;
    BOOL IsEditable() const override { return FALSE; }
    BOOL CanBeStored() const override { return FALSE; }
    SIZE OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) override;
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL gray) override;
    CMFCPopupMenu* CreatePopupMenu();
    BOOL InvokeCommand(CMFCPopupMenuBar* menu, const CMFCToolBarButton* item);

    int m_nCommandID = 0;                 // 0x128
    CSize m_sizeExtra{0, 0};              // 0x12c
    CString m_str138;                     // 0x138
    CMFCToolBar* m_pToolbar = nullptr;    // 0x140
    BOOL m_bIsEmpty = FALSE;              // 0x148
    BOOL m_bDefaultDraw = TRUE;           // 0x14c
    BOOL m_bIsPipeStyle = TRUE;           // 0x150
    BOOL m_bOnRebar = FALSE;              // 0x154
    BOOL m_bMenuRightAlign = TRUE;        // 0x158
    CObList m_invisibleButtons;           // 0x160, non-owning
};

inline CZButton* AsCustomizeButton(CMFCToolBarMenuButton* button) {
    return button && button->IsKindOf(impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ())
        ? static_cast<CZButton*>(button) : nullptr;
}

}
