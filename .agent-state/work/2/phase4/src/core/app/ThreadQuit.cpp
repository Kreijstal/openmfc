#include "detail/ModuleThreadStateSupport.h"

// Symbol: ?AfxPostQuitMessage@@YAXH@Z
extern "C" void MS_ABI impl__AfxPostQuitMessage__YAXH_Z(int code) {
    // OLE objects are released while the thread still handles messages.
    auto* thread = impl__AfxGetModuleThreadState__YAPEAVAFX_MODULE_THREAD_STATE__XZ()->m_pCurrentWinThread;
    if (thread && thread->m_lpfnOleTermOrFreeLib) thread->m_lpfnOleTermOrFreeLib(TRUE, TRUE);
    ::PostQuitMessage(code);
}
