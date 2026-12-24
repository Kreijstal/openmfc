#define OPENMFC_APPCORE_IMPL
#include "detail/ClassTables.h"
#include "detail/DockContextSupport.h"
#include <climits>
#include <cstdlib>
#include <new>

extern "C" void* impl___2_YAPEAX_K_Z(size_t);

using openmfc::detail::dock::DockContext;

namespace {
// The frame a bar gets when it floats for the first time.
DWORD FirstFloatStyle(const CControlBar& bar) {
    const bool horizontal = (bar.m_dwStyle & CBRS_ORIENT_HORZ) != 0;
    if (bar.m_dwStyle & CBRS_SIZE_DYNAMIC) return CBRS_SIZE_DYNAMIC | (horizontal ? CBRS_ALIGN_TOP : 0);
    return (bar.m_dwStyle & CBRS_FLOAT_MULTI) | (horizontal ? CBRS_ALIGN_TOP : CBRS_ALIGN_LEFT);
}
}

// Symbol: ??0CDockContext@@QEAA@PEAVCControlBar@@@Z
extern "C" void* impl___0CDockContext__QEAA_PEAVCControlBar___Z(void* pThis, CControlBar* pBar) {
    if (!pBar) AfxThrowInvalidArgException();
    openmfc::detail::tables::InstallOnReturn install(pThis, openmfc::detail::tables::of::CDockContext);
    auto& context = *::new (pThis) DockContext{};
    context.m_pBar = pBar;
    context.m_pDockSite = static_cast<CFrameWnd*>(pBar->m_pDockSite);
    context.m_dwMRUFloatStyle = FirstFloatStyle(*pBar);
    context.m_ptMRUFloatPos = {CW_USEDEFAULT, 0};
    return pThis;
}

// Symbol: ??1CDockContext@@UEAA@XZ
extern "C" void impl___1CDockContext__UEAA_XZ(void* pThis) {
    static_cast<DockContext*>(pThis)->~DockContext();
}

// Symbol: ?EnableDocking@CControlBar@@QEAAXK@Z
extern "C" void impl__EnableDocking_CControlBar__QEAAXK_Z(CControlBar* bar, DWORD style) {
    bar->m_dwDockStyle = style;
    if (!bar->m_pDockContext) {
        if (void* memory = impl___2_YAPEAX_K_Z(sizeof(DockContext)))
            bar->m_pDockContext = impl___0CDockContext__QEAA_PEAVCControlBar___Z(memory, bar);
    }
    if (!bar->m_hWndOwner) bar->m_hWndOwner = ::GetParent(bar->m_hWnd);
}
