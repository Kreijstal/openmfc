// CMFCBaseToolBar: what the toolbars add to CPane.

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

CMFCBaseToolBar::CMFCBaseToolBar() {
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    PaneCoreState& state = g_paneCoreState_Mfccore[this];
    state.canFloat = TRUE;
    state.canAutoHide = FALSE;
    state.hasGripper = FALSE;
    state.tabbed = FALSE;
}

CMFCBaseToolBar::~CMFCBaseToolBar() {
    // The elements belong to the pane. Without the pointer nobody frees them twice.
    std::free(m_pData);
    m_pData = nullptr;
    m_nCount = 0;
}

// Symbol: ??0CMFCBaseToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCBaseToolBar__QEAA_XZ(void* self) {
    return ::new (self) CMFCBaseToolBar();
}

// Symbol: ??1CMFCBaseToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCBaseToolBar__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMFCBaseToolBar*>(pThis)->CMFCBaseToolBar::~CMFCBaseToolBar();
}

// Symbol: ?CreateObject@CMFCBaseToolBar@@SAPEAVCObject@@XZ
extern "C" void* MS_ABI impl__CreateObject_CMFCBaseToolBar__SAPEAVCObject__XZ() {
    return CMFCBaseToolBar::CreateObject();
}

// Symbol: ?OnAfterStretch@CMFCBaseToolBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnAfterStretch_CMFCBaseToolBar__MEAAXH_Z(
    void* pThis, int /*width*/) {
    auto& bar = *static_cast<CMFCBaseToolBar*>(pThis);
    // Without a window the calls below would redraw the whole desktop.
    const HWND window = bar.GetSafeHwnd();
    if (!window) return;
    CRect client;
    ::GetClientRect(window, client);
    if (client.Width() == bar.m_rectVirtual.Width()) return;
    ::InvalidateRect(window, nullptr, TRUE);
    ::UpdateWindow(window);
}
// Symbol: ?OnAfterChangeParent@CMFCBaseToolBar@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnAfterChangeParent_CMFCBaseToolBar__UEAAXPEAVCWnd___Z(
    void* /*pThis*/, void* /*pWnd*/) {
    // CPane measures itself again here. A toolbar is laid out by its new parent.
}
