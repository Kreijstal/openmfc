#define OPENMFC_APPCORE_IMPL
#include "detail/WindowInputSupport.h"
#include <new>

extern "C" int MS_ABI impl__Modify_CGestureConfig__QEAAHKKK_Z(void*, DWORD, DWORD, DWORD);
extern "C" void MS_ABI impl__EnablePan_CGestureConfig__QEAAXHK_Z(void*, int, DWORD);

namespace {
GESTURECONFIG* Find(const CGestureConfig* config, DWORD id) {
    for (int i = 0; i < config->m_nConfigs; ++i)
        if (config->m_pConfigs[i].dwID == id) return &config->m_pConfigs[i];
    return nullptr;
}
void Enable(void* config, DWORD id, BOOL enable) {
    impl__Modify_CGestureConfig__QEAAHKKK_Z(config, id, enable ? GC_ALLGESTURES : 0, enable ? 0 : GC_ALLGESTURES);
}
}

CGestureConfig::CGestureConfig() : m_pConfigs(new GESTURECONFIG[5]), m_nConfigs(5) {
    for (int i = 0; i < m_nConfigs; ++i) {
        DWORD id = GID_ZOOM + i;
        m_pConfigs[i] = {id, id == GID_PAN ? 0u : 1u, 0};
    }
    impl__Modify_CGestureConfig__QEAAHKKK_Z(this, GID_ROTATE, 0, GC_ROTATE);
    impl__EnablePan_CGestureConfig__QEAAXHK_Z(this, TRUE,
        GC_PAN_WITH_SINGLE_FINGER_VERTICALLY | GC_PAN_WITH_GUTTER | GC_PAN_WITH_INERTIA);
}

CGestureConfig::~CGestureConfig() { delete[] m_pConfigs; }

// Symbol: ??0CGestureConfig@@QEAA@XZ
extern "C" void* MS_ABI impl___0CGestureConfig__QEAA_XZ(void* self) {
    return new (self) CGestureConfig();
}
// Symbol: ??1CGestureConfig@@UEAA@XZ
extern "C" void MS_ABI impl___1CGestureConfig__UEAA_XZ(CGestureConfig* self) {
    self->CGestureConfig::~CGestureConfig();
}

// Symbol: ?EnablePan@CGestureConfig@@QEAAXHK@Z
extern "C" void MS_ABI impl__EnablePan_CGestureConfig__QEAAXHK_Z(void* pThis, int bEnable, unsigned long dwFlags) {
    const unsigned long kAll = 0x1e; // GC_PAN_WITH_SINGLE_FINGER_VERTICALLY|HORIZONTALLY|GUTTER|INERTIA
    if (!bEnable) {
        impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 4, 0, kAll);
        return;
    }
    const unsigned long mask = (dwFlags & 1) ? kAll : dwFlags;
    impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 4, mask & kAll, ~mask & kAll);
}


// Symbol: ?EnablePressAndTap@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnablePressAndTap_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    Enable(pThis, GID_PRESSANDTAP, bEnable);
}

// Symbol: ?EnableRotate@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableRotate_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    Enable(pThis, GID_ROTATE, bEnable);
}

// Symbol: ?EnableTwoFingerTap@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTwoFingerTap_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    Enable(pThis, GID_TWOFINGERTAP, bEnable);
}

// Symbol: ?EnableZoom@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableZoom_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    Enable(pThis, GID_ZOOM, bEnable);
}

// Symbol: ?Get@CGestureConfig@@QEBAKKH@Z
extern "C" unsigned long MS_ABI impl__Get_CGestureConfig__QEBAKKH_Z(const void* pThis, unsigned long dwID, int bWant) {
    const auto* entry = Find(static_cast<const CGestureConfig*>(pThis), dwID);
    if (!entry) return MAXDWORD;
    return bWant ? entry->dwWant : entry->dwBlock;
}

// Symbol: ?Modify@CGestureConfig@@QEAAHKKK@Z
extern "C" int MS_ABI impl__Modify_CGestureConfig__QEAAHKKK_Z(void* pThis, unsigned long dwID,
                                                              unsigned long dwWant, unsigned long dwBlock) {
    auto* entry = Find(static_cast<CGestureConfig*>(pThis), dwID);
    if (!entry) return FALSE;
    entry->dwWant = (entry->dwWant | dwWant) & ~dwBlock;
    entry->dwBlock = (entry->dwBlock | dwBlock) & ~dwWant;
    return TRUE;
}
