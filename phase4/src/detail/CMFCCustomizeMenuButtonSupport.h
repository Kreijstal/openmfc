#pragma once

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

extern "C" CRuntimeClass* impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ();
extern "C" void* impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA;
extern "C" openmfc::detail::ButtonIndexMap impl__m_mapPresentIDs_CMFCCustomizeMenuButton__2V__CMap_IIHH__A;

namespace openmfc::detail::cmfccustomizemenubutton {

void PopulateQuickCustomizePane(CMFCPopupMenu& popup, CMFCToolBar& toolbar, void* frameImpl);

struct CZMenuButton final : CMFCToolBarMenuButton {
    CZMenuButton() = default;
    CZMenuButton(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user);
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ();
    }
    void CopyFrom(const CMFCToolBarButton& source) override;
    SIZE OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) override;
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL gray) override;
    BOOL OnClickMenuItem();
    void SetItemIndex(UINT index, BOOL exists, BOOL addSeparator);
    void DrawCheckBox(CDC* dc, const CRect& rect, BOOL hot) const;
    static CString CommandText(HMENU menu, UINT id);

    UINT m_uiIndex = UINT(-1);
    BOOL m_bShow = FALSE;
    BOOL bSeparator = FALSE;
    BOOL m_bExist = FALSE;
    BOOL m_bAddSpr = FALSE;
    BOOL m_bIsEnabled = TRUE;
    BOOL m_bBrothersBtn = FALSE;
};

inline CZMenuButton* AsCustomizeItem(CMFCToolBarButton* item) {
    return item && item->IsKindOf(impl__GetThisClass_CMFCCustomizeMenuButton__SAPEAUCRuntimeClass__XZ())
        ? static_cast<CZMenuButton*>(item) : nullptr;
}

inline auto& PresentCommands() {
    return impl__m_mapPresentIDs_CMFCCustomizeMenuButton__2V__CMap_IIHH__A;
}

} // namespace openmfc::detail::cmfccustomizemenubutton
