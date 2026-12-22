// COleControlSiteOrWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp, ole_olectors_exports.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/OlecoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

static_assert(sizeof(COleControlSiteOrWnd) == 24);
static_assert(offsetof(COleControlSiteOrWnd, m_pSite) == 8);

extern "C" COleControlSiteOrWnd* MS_ABI impl___0COleControlSiteOrWnd__QEAA_PEAUHWND____H_Z(
    COleControlSiteOrWnd* self, HWND window, BOOL autoRadio) {
    return self ? ::new(self) COleControlSiteOrWnd{window, nullptr, autoRadio} : nullptr;
}

extern "C" COleControlSiteOrWnd* MS_ABI impl___0COleControlSiteOrWnd__QEAA_PEAVCOleControlSite___Z(
    COleControlSiteOrWnd* self, COleControlSite* site) {
    return self ? ::new(self) COleControlSiteOrWnd{nullptr, site, FALSE} : nullptr;
}

HWND COleControlSiteOrWnd::GetSafeHwnd() const {
    return m_pSite ? m_pSite->m_hWnd : m_hWnd;
}

DWORD COleControlSiteOrWnd::GetStyle() const {
    if (m_pSite) return m_pSite->GetStyle();
    return m_hWnd ? static_cast<DWORD>(::GetWindowLongPtrW(m_hWnd, GWL_STYLE)) : 0;
}

DWORD COleControlSiteOrWnd::GetExStyle() const {
    if (m_pSite) return m_pSite->GetExStyle();
    return m_hWnd ? static_cast<DWORD>(::GetWindowLongPtrW(m_hWnd, GWL_EXSTYLE)) : 0;
}
