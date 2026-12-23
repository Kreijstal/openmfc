// CSmartDockingInfo — OpenMFC implementation.
// Sources: global_csmartdockinginfo.cpp, manual_small_stub_implementations.cpp

#include "detail/CSmartDockingInfoSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <cstddef>
#include "detail/ClassTables.h"

// Retail layout offsets used by CopyTo (RVA 0x4ed80 mfc140u).
static_assert(offsetof(S_Csmartdockinginfo, cx) == 0x08, "m_sizeTotal +0x08");
static_assert(offsetof(S_Csmartdockinginfo, m_nCentralGroupOffset) == 0x10, "+0x10");
static_assert(offsetof(S_Csmartdockinginfo, m_clrBaseBackground) == 0x20, "+0x20");
static_assert(offsetof(S_Csmartdockinginfo, m_uiMarkerBmpResID) == 0x28, "+0x28");
static_assert(offsetof(S_Csmartdockinginfo, m_uiMarkerLightBmpResID) == 0x3c, "+0x3c");
static_assert(offsetof(S_Csmartdockinginfo, m_uiBaseBmpResID) == 0x50, "+0x50");
static_assert(offsetof(S_Csmartdockinginfo, m_bIsAlphaMarkers) == 0x58, "+0x58");

#define AFX_SD_MARKERS_NUM 5
// Symbol: ??0CSmartDockingInfo@@QEAA@XZ
// CSmartDockingInfo::CSmartDockingInfo()
extern "C" void* MS_ABI impl___0CSmartDockingInfo__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingInfo);
    S_Csmartdockinginfo* p = static_cast<S_Csmartdockinginfo*>(pThis);
    p->vfptr = static_cast<void*>(const_cast<void**>(&g_CSmartDockingInfo_vtbl[0]));

    // Real mfc140u default-construction values (harvested via differential dump
    // against the real DLL): a 93x93 marker cluster, central-group offset 5, a
    // magenta (0x00FF00FF) transparency color key, and CLR_NONE (0xFFFFFFFF) for
    // the four tone/base colors.
    p->cx = 93;
    p->cy = 93;
    p->m_nCentralGroupOffset = 5;

    p->m_clrTransparent    = 0x00FF00FF;
    p->m_clrToneSrc        = 0xFFFFFFFF;
    p->m_clrToneDest       = 0xFFFFFFFF;
    p->m_clrBaseBackground = 0xFFFFFFFF;
    p->m_clrBaseBorder     = 0xFFFFFFFF;

    for (int i = 0; i < AFX_SD_MARKERS_NUM; ++i) {
        p->m_uiMarkerBmpResID[i]      = 0;
        p->m_uiMarkerLightBmpResID[i] = 0;
    }
    p->m_uiBaseBmpResID = 0;

    p->m_bUseThemeColorInShading = FALSE;
    p->m_bIsAlphaMarkers         = FALSE;

    return pThis;
}
#undef AFX_SD_MARKERS_NUM
// Symbol: ?CopyTo@CSmartDockingInfo@@QEAAXAEAV1@@Z
// Transcribed from retail RVA 0x4ed80 (mfc140u): copies every member except the
// vfptr into params, in retail order (m_sizeTotal as one qword, the scalar
// members, then both bitmap-ID arrays element by element).
extern "C" void MS_ABI impl__CopyTo_CSmartDockingInfo__QEAAXAEAV1__Z(
    void* pThis, void* pSrc) {
    const S_Csmartdockinginfo* s = static_cast<const S_Csmartdockinginfo*>(pThis);
    S_Csmartdockinginfo* d = static_cast<S_Csmartdockinginfo*>(pSrc);
    d->cx = s->cx;
    d->cy = s->cy;
    d->m_nCentralGroupOffset = s->m_nCentralGroupOffset;
    d->m_clrTransparent = s->m_clrTransparent;
    d->m_clrToneSrc = s->m_clrToneSrc;
    d->m_clrToneDest = s->m_clrToneDest;
    for (int i = 0; i < 5; ++i) {
        d->m_uiMarkerBmpResID[i] = s->m_uiMarkerBmpResID[i];
        d->m_uiMarkerLightBmpResID[i] = s->m_uiMarkerLightBmpResID[i];
    }
    d->m_clrBaseBackground = s->m_clrBaseBackground;
    d->m_clrBaseBorder = s->m_clrBaseBorder;
    d->m_bUseThemeColorInShading = s->m_bUseThemeColorInShading;
    d->m_uiBaseBmpResID = s->m_uiBaseBmpResID;
    d->m_bIsAlphaMarkers = s->m_bIsAlphaMarkers;
}

// CSmartDockingInfo's MSVC-layout vtable: defined here, next to the
// implementations it points at.
namespace openmfc { namespace detail { namespace csmartdockinginfo {
extern void* const g_CSmartDockingInfo_vtbl[5] = {
    reinterpret_cast<void*>(&sd_GetRuntimeClass),
    reinterpret_cast<void*>(&sd_VectorDeletingDtor),
    reinterpret_cast<void*>(&sd_Serialize),
    reinterpret_cast<void*>(&sd_AssertValid),
    reinterpret_cast<void*>(&sd_Dump),
};
} } }
