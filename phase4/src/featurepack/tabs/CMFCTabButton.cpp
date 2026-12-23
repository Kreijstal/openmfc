// CMFCTabButton: the scroll and close buttons of a tab control, which the
// visual manager draws.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

namespace {
CMFCBaseTabCtrl* Tabs(const CWnd* button) {
    CWnd* parent = button->GetParent();
    return parent && parent->IsKindOf(CMFCBaseTabCtrl::GetThisClass()) ? static_cast<CMFCBaseTabCtrl*>(parent) : nullptr;
}
}

// Symbol: ?OnDrawBorder@CMFCTabButton@@EEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void impl__OnDrawBorder_CMFCTabButton__EEAAXPEAVCDC__AEAVCRect__I_Z(
    CMFCButton* button, CDC* dc, CRect* bounds, UINT state) {
    if (!button || !dc || !bounds) return;
    CMFCVisualManager::GetInstance()->OnDrawTabsButtonBorder(dc, *bounds, button, state, Tabs(button));
}
// Symbol: ?OnFillBackground@CMFCTabButton@@EEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void impl__OnFillBackground_CMFCTabButton__EEAAXPEAVCDC__AEBVCRect___Z(
    CMFCButton* button, CDC* dc, const CRect* bounds) {
    if (!button || !dc || !bounds) return;
    CMFCVisualManager::GetInstance()->OnEraseTabsButton(dc, *bounds, button, Tabs(button));
}
