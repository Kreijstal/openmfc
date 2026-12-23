// CMFCOutlookBarPaneList, the page buttons of a CMFCPropertySheet with the look
// of an outlook bar.

#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/Mfc05MsgmapSupport.h"

namespace {
class OutlookBarPaneList : public CMFCOutlookBarPane {
public:
    CPropertySheet* m_pParent;
};
}

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCOutlookBarPane__KAPEBUAFX_MSGMAP__XZ();
extern "C" int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar*, const CMFCToolBarButton*);
extern "C" void MS_ABI impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(void*);
extern "C" void MS_ABI impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(void*);

// CMFCOutlookBarPaneList inherits CMFCOutlookBarPane without declaring its own
// message map, so both accessors use the base class's static map.
// Symbol: ?GetMessageMap@CMFCOutlookBarPaneList@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCOutlookBarPaneList__MEBAPEBUAFX_MSGMAP__XZ(
    void* pThis) {
    (void)pThis;
    return impl__GetThisMessageMap_CMFCOutlookBarPane__KAPEBUAFX_MSGMAP__XZ();
}
// Symbol: ?GetThisMessageMap@CMFCOutlookBarPaneList@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCOutlookBarPaneList__KAPEBUAFX_MSGMAP__XZ() {
    return impl__GetThisMessageMap_CMFCOutlookBarPane__KAPEBUAFX_MSGMAP__XZ();
}
// Symbol: ?EnsureVisible@CMFCOutlookBarPaneList@@AEAAXH@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCOutlookBarPaneList__AEAAXH_Z(
    void* pThis, int iButton) {
    auto* list = static_cast<OutlookBarPaneList*>(pThis);
    const auto* button = list && list->m_hWnd ? list->GetButton(iButton) : nullptr;
    if (!button) return;
    RECT client{};
    ::GetClientRect(list->m_hWnd, &client);
    if (client.bottom <= button->m_rect.Height()) return;   // no room for a button

    // Scroll one button at a time.
    for (int steps = list->GetCount(); steps > 0; --steps) {
        const int first = list->m_iFirstVisibleButton;
        if (iButton < first) impl__ScrollUp_CMFCOutlookBarPane__IEAAXXZ(list);
        else if (iButton > first && button->m_rect.bottom > client.bottom) impl__ScrollDown_CMFCOutlookBarPane__IEAAXXZ(list);
        if (list->m_iFirstVisibleButton == first) break;
    }
}
// Symbol: ?OnSendCommand@CMFCOutlookBarPaneList@@EEAAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSendCommand_CMFCOutlookBarPaneList__EEAAHPEBVCMFCToolBarButton___Z(
    void* pThis, const void* pButton) {
    auto* list = static_cast<OutlookBarPaneList*>(pThis);
    if (!list || !list->m_pParent || !pButton) return FALSE;
    list->m_pParent->SetActivePage(impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
        list, static_cast<const CMFCToolBarButton*>(pButton)));
    return TRUE;
}
