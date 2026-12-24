// The look of the smart docking guides, as the program sets it for all docking managers.
#include "detail/CSmartDockingInfoSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/ClassTables.h"

#include <algorithm>
#include <iterator>

// Symbol: ??0CSmartDockingInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingInfo__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingInfo);
    auto* info = static_cast<S_Csmartdockinginfo*>(pThis);
    *info = S_Csmartdockinginfo{};
    info->vfptr = const_cast<void**>(&g_CSmartDockingInfo_vtbl[0]);
    info->cx = info->cy = 93;
    info->m_nCentralGroupOffset = 5;
    info->m_clrTransparent = RGB(255, 0, 255);
    // Without colors of the program the visual manager chooses them.
    info->m_clrToneSrc = info->m_clrToneDest = CLR_INVALID;
    info->m_clrBaseBackground = info->m_clrBaseBorder = CLR_INVALID;
    return pThis;
}

// Symbol: ?CopyTo@CSmartDockingInfo@@QEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyTo_CSmartDockingInfo__QEAAXAEAV1__Z(
    void* pThis, void* pTarget) {
    const auto& from = *static_cast<const S_Csmartdockinginfo*>(pThis);
    auto& to = *static_cast<S_Csmartdockinginfo*>(pTarget);
    to.cx = from.cx;
    to.cy = from.cy;
    to.m_nCentralGroupOffset = from.m_nCentralGroupOffset;
    to.m_clrTransparent = from.m_clrTransparent;
    to.m_clrToneSrc = from.m_clrToneSrc;
    to.m_clrToneDest = from.m_clrToneDest;
    to.m_clrBaseBackground = from.m_clrBaseBackground;
    to.m_clrBaseBorder = from.m_clrBaseBorder;
    std::copy(std::begin(from.m_uiMarkerBmpResID), std::end(from.m_uiMarkerBmpResID), to.m_uiMarkerBmpResID);
    std::copy(std::begin(from.m_uiMarkerLightBmpResID), std::end(from.m_uiMarkerLightBmpResID), to.m_uiMarkerLightBmpResID);
    to.m_uiBaseBmpResID = from.m_uiBaseBmpResID;
    to.m_bUseThemeColorInShading = from.m_bUseThemeColorInShading;
    to.m_bIsAlphaMarkers = from.m_bIsAlphaMarkers;
}

// The virtual functions of the class; those of CObject are enough.
namespace openmfc { namespace detail { namespace csmartdockinginfo {
extern void* const g_CSmartDockingInfo_vtbl[5] = {
    reinterpret_cast<void*>(&sd_GetRuntimeClass),
    reinterpret_cast<void*>(&sd_VectorDeletingDtor),
    reinterpret_cast<void*>(&sd_Serialize),
    reinterpret_cast<void*>(&sd_AssertValid),
    reinterpret_cast<void*>(&sd_Dump),
};
} } }
