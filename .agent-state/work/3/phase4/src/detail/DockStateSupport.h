#pragma once

#include "detail/CControlBarInfoSupport.h"

class CDockState;
extern "C" void* impl___0CDockState__QEAA_XZ(void*);
extern "C" void impl___1CDockState__UEAA_XZ(void*);
extern "C" void impl__Clear_CDockState__QEAAXXZ(void*);
extern "C" void impl__SaveState_CDockState__QEAAXPEB_W_Z(void*, const wchar_t*);
extern "C" void impl__LoadState_CDockState__QEAAXPEB_W_Z(void*, const wchar_t*);

namespace openmfc::detail::dock {
// The members of CDockState, see afxadv.h.
struct DockStateLayout {
    void* vfptr;
    CPtrArray bars;            // of S_Ccontrolbarinfo
    BOOL m_bScaling;
    RECT m_rectDevice;         // the screen
    RECT m_rectClip;
    SIZE m_sizeLogical;        // the screen the positions were saved on
    DWORD m_dwVersion;
};

inline const CPtrArray& Bars(const CDockState& state) {
    return reinterpret_cast<const DockStateLayout&>(state).bars;
}
inline CPtrArray& Bars(CDockState& state) {
    return reinterpret_cast<DockStateLayout&>(state).bars;
}

class ScopedDockState {
public:
    ScopedDockState() { impl___0CDockState__QEAA_XZ(storage); }
    ~ScopedDockState() { impl___1CDockState__UEAA_XZ(storage); }
    ScopedDockState(const ScopedDockState&) = delete;
    ScopedDockState& operator=(const ScopedDockState&) = delete;
    CDockState& Get() { return *reinterpret_cast<CDockState*>(storage); }
private:
    alignas(DockStateLayout) BYTE storage[sizeof(DockStateLayout)];
};

S_Ccontrolbarinfo* NewBarInfo();
void DeleteBarInfo(S_Ccontrolbarinfo* info);
}
