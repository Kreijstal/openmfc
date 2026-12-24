// CMFCToolBarDateTimeCtrlImpl: the control window of a date and time button.
// It tells its owner about a new time with the command of the button.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "ToolBarDateTimeWindow.h"

namespace {

CMFCToolBarDateTimeCtrlImpl& Own(void* control) { return *static_cast<CMFCToolBarDateTimeCtrlImpl*>(control); }

void PostCommand(CMFCToolBarDateTimeCtrlImpl& control, const NMHDR& header) {
    const HWND owner = control.m_hWndOwner ? control.m_hWndOwner : ::GetParent(control.m_hWnd);
    if (owner) ::PostMessageW(owner, WM_COMMAND, header.idFrom, 0);
}

}  // namespace

// Symbol: ?OnDateTimeChange@CMFCToolBarDateTimeCtrlImpl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDateTimeChange_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    void* pThis, void* pNotifyStruct, long long* pResult) {
    // The user may choose several days before the calendar closes.
    if (!Own(pThis).m_bMonthCtrlDisplayed) PostCommand(Own(pThis), *static_cast<const NMHDR*>(pNotifyStruct));
    *pResult = 0;
}

// Symbol: ?OnDateTimeCloseUp@CMFCToolBarDateTimeCtrlImpl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDateTimeCloseUp_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    void* pThis, void* pNotifyStruct, long long* pResult) {
    Own(pThis).m_bMonthCtrlDisplayed = false;
    PostCommand(Own(pThis), *static_cast<const NMHDR*>(pNotifyStruct));
    *pResult = 0;
}

// Symbol: ?OnDateTimeDropDown@CMFCToolBarDateTimeCtrlImpl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnDateTimeDropDown_CMFCToolBarDateTimeCtrlImpl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    void* pThis, void* /*pNotifyStruct*/, long long* pResult) {
    Own(pThis).m_bMonthCtrlDisplayed = true;
    *pResult = 0;
}
