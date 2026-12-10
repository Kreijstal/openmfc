// COleControlSiteOrWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, ole_olectors_exports.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OlecoreSupport.h"
#include "detail/OleDialogAbi.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

























// Implemented in thunks.cpp; this unit had a second, unlinked copy.
// Symbol: ?GetStyle@COleControlSiteOrWnd@@QEBAKXZ
// Symbol: ??0COleControlSiteOrWnd@@QEAA@PEAUHWND__@@H@Z
// COleControlSiteOrWnd::COleControlSiteOrWnd(HWND hWnd, BOOL bNeedFont)
extern "C" void* MS_ABI impl___0COleControlSiteOrWnd__QEAA_PEAUHWND____H_Z(COleControlSiteOrWnd* pThis, HWND hWnd, int bNeedFont) {
    return new(pThis) COleControlSiteOrWnd(hWnd, bNeedFont);
}
// Symbol: ??0COleControlSiteOrWnd@@QEAA@PEAVCOleControlSite@@@Z
// COleControlSiteOrWnd::COleControlSiteOrWnd(COleControlSite* pSite)
extern "C" void* MS_ABI impl___0COleControlSiteOrWnd__QEAA_PEAVCOleControlSite___Z(COleControlSiteOrWnd* pThis, COleControlSite* pSite) {
    return new(pThis) COleControlSiteOrWnd(pSite);
}
HWND COleControlSiteOrWnd::GetSafeHwnd() const {
    if (m_pSite) {
        return m_pSite->m_hWnd;
    }
    return m_hWnd;
}
DWORD COleControlSiteOrWnd::GetStyle() const {
    if (m_pSite) {
        return openmfc::ole_dialog_abi::Call<32,DWORD>(m_pSite);
    }
    HWND hWnd = GetSafeHwnd();
    if (!hWnd) {
        return 0;
    }
    return static_cast<DWORD>(GetWindowLongPtrW(hWnd, GWL_STYLE));
}
DWORD COleControlSiteOrWnd::GetExStyle() const {
    if(m_pSite)return openmfc::ole_dialog_abi::Call<33,DWORD>(m_pSite);
    HWND hWnd = GetSafeHwnd();
    if (!hWnd) {
        return 0;
    }
    return static_cast<DWORD>(GetWindowLongPtrW(hWnd, GWL_EXSTYLE));
}

COleControlSiteOrWnd::~COleControlSiteOrWnd() { if (m_pSite) delete m_pSite; }
