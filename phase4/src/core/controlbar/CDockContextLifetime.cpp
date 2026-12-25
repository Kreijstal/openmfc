#define OPENMFC_APPCORE_IMPL
#include "detail/ClassTables.h"
#include "detail/DockContextSupport.h"
#include <climits>
#include <cstdlib>
#include <new>

extern "C" void* impl___2_YAPEAX_K_Z(size_t);
extern "C" int impl__FindBar_CDockBar__QEAAHPEAVCControlBar__H_Z(void* dockBar, CControlBar* bar, int exclude);
extern "C" int impl__RemoveControlBar_CDockBar__QEAAHPEAVCControlBar__HH_Z(
    void* dockBar, CControlBar* bar, int exclude, int placeHolder);

using openmfc::detail::dock::DockContext;

namespace {
// The frame a bar gets when it floats for the first time.
DWORD FirstFloatStyle(DWORD style) {
    if (style & CBRS_SIZE_DYNAMIC) return style & (CBRS_SIZE_DYNAMIC | CBRS_ALIGN_TOP);
    return (style & CBRS_FLOAT_MULTI) | (style & CBRS_ORIENT_HORZ ? CBRS_ALIGN_TOP : CBRS_ALIGN_LEFT);
}
}

// Symbol: ??0CDockContext@@QEAA@PEAVCControlBar@@@Z
extern "C" void* impl___0CDockContext__QEAA_PEAVCControlBar___Z(void* pThis, CControlBar* pBar) {
    if (!pBar) AfxThrowInvalidArgException();
    openmfc::detail::tables::InstallOnReturn install(pThis, openmfc::detail::tables::of::CDockContext);
    auto& context = *::new (pThis) DockContext{};
    context.m_pBar = pBar;
    context.m_pDockSite = static_cast<CFrameWnd*>(pBar->m_pDockSite);
    context.m_dwMRUFloatStyle = FirstFloatStyle(pBar->m_dwStyle);
    context.m_ptMRUFloatPos = {CW_USEDEFAULT, 0};
    return pThis;
}

// Symbol: ??1CDockContext@@UEAA@XZ
extern "C" void impl___1CDockContext__UEAA_XZ(void* pThis) {
    auto& context = *static_cast<DockContext*>(pThis);
    openmfc::detail::dock::ContextIsGoing(context);
    // The dock bar must not keep a pointer to a bar that goes away.
    CControlBar* bar = context.m_pBar;
    if (bar && bar->m_pDockBar && impl__FindBar_CDockBar__QEAAHPEAVCControlBar__H_Z(bar->m_pDockBar, bar, -1) > 0)
        impl__RemoveControlBar_CDockBar__QEAAHPEAVCControlBar__HH_Z(bar->m_pDockBar, bar, -1, -1);
    context.~DockContext();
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
