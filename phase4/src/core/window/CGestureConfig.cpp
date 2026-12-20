#define OPENMFC_APPCORE_IMPL
#include "detail/WindowInputSupport.h"
#include <new>

extern "C" int MS_ABI impl__Modify_CGestureConfig__QEAAHKKK_Z(void*, DWORD, DWORD, DWORD);
extern "C" void MS_ABI impl__EnablePan_CGestureConfig__QEAAXHK_Z(void*, int, DWORD);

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

// The four single-flag Enable* methods share one retail shape:
//   Modify(<GID>, bEnable != 0, bEnable == 0);    // tail-jump to Modify (RVA 0x2927c0)
// i.e. want GC_xxx (== 1) when enabling, block it when disabling.

// CGestureConfig::EnablePressAndTap -- retail RVA 0x2928d0 (mfc140u), GID 7 (GID_PRESSANDTAP).
// Signature corrected: the generated list had no `this`.
// Symbol: ?EnablePressAndTap@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnablePressAndTap_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 7, bEnable != 0, bEnable == 0);
}

// CGestureConfig::EnableRotate -- retail RVA 0x292890 (mfc140u), GID 5 (GID_ROTATE).
// Signature corrected: the generated list had no `this`.
// Symbol: ?EnableRotate@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableRotate_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 5, bEnable != 0, bEnable == 0);
}

// CGestureConfig::EnableTwoFingerTap -- retail RVA 0x2928b0 (mfc140u), GID 6 (GID_TWOFINGERTAP).
// Signature corrected: the generated list had no `this`.
// Symbol: ?EnableTwoFingerTap@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableTwoFingerTap_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 6, bEnable != 0, bEnable == 0);
}

// CGestureConfig::EnableZoom -- retail RVA 0x292870 (mfc140u), GID 3 (GID_ZOOM).
// Signature corrected: the generated list had no `this`.
// Symbol: ?EnableZoom@CGestureConfig@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableZoom_CGestureConfig__QEAAXH_Z(void* pThis, int bEnable) {
    impl__Modify_CGestureConfig__QEAAHKKK_Z(pThis, 3, bEnable != 0, bEnable == 0);
}

// CGestureConfig::Get(DWORD dwID, BOOL bWant) const -- retail RVA 0x292820 (mfc140u):
//   int n = m_nConfigs;                           // read once
//   for (int i = 0; i < n; i++)
//       if (m_pConfigs[i].dwID == dwID)
//           return bWant ? m_pConfigs[i].dwWant : m_pConfigs[i].dwBlock;
//   return (DWORD)-1;                             // `or $0xffffffff,%eax`
// Signature corrected: the generated list had no `this`.
// Symbol: ?Get@CGestureConfig@@QEBAKKH@Z
extern "C" unsigned long MS_ABI impl__Get_CGestureConfig__QEBAKKH_Z(const void* pThis, unsigned long dwID, int bWant) {
    auto* s = static_cast<const CGestureConfig*>(pThis);
    const int n = s->m_nConfigs;
    for (int i = 0; i < n; i++) {
        const GESTURECONFIG& c = s->m_pConfigs[i];
        if (c.dwID == dwID) {
            return bWant ? c.dwWant : c.dwBlock;
        }
    }
    return 0xFFFFFFFFul;
}

// CGestureConfig::Modify(DWORD dwID, DWORD dwWant, DWORD dwBlock) -- retail RVA 0x2927c0 (mfc140u):
//   for (int i = 0; i < m_nConfigs; i++) {        // m_nConfigs re-read each iteration
//       if (m_pConfigs[i].dwID == dwID) {
//           m_pConfigs[i].dwWant  |= dwWant;
//           m_pConfigs[i].dwBlock |= dwBlock;
//           m_pConfigs[i].dwWant  &= ~dwBlock;
//           m_pConfigs[i].dwBlock &= ~dwWant;
//           return TRUE;
//       }
//   }
//   return FALSE;
// Signature corrected: the generated list had no `this`.
// Symbol: ?Modify@CGestureConfig@@QEAAHKKK@Z
extern "C" int MS_ABI impl__Modify_CGestureConfig__QEAAHKKK_Z(void* pThis, unsigned long dwID,
                                                              unsigned long dwWant, unsigned long dwBlock) {
    auto* s = static_cast<CGestureConfig*>(pThis);
    for (int i = 0; i < s->m_nConfigs; i++) {
        GESTURECONFIG& c = s->m_pConfigs[i];
        if (c.dwID == dwID) {
            c.dwWant |= dwWant;
            c.dwBlock |= dwBlock;
            c.dwWant &= ~dwBlock;
            c.dwBlock &= ~dwWant;
            return TRUE;
        }
    }
    return FALSE;
}
