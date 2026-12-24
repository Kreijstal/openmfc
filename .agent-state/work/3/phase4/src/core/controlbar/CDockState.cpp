// CDockState: the saved positions of all control bars of a frame window, in
// the profile of the program or in an archive. Positions that were saved on a
// screen of another size are scaled to this one.
#define OPENMFC_APPCORE_IMPL
#include "detail/DockStateSupport.h"
#include "detail/AppProfile.h"
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"
#include <cstdlib>
#include <cwchar>
#include <memory>
#include <new>

extern "C" void impl__Serialize_CControlBarInfo__QEAAXAEAVCArchive__PEAVCDockState___Z(void*, void*, void*);
extern "C" BOOL impl__LoadState_CControlBarInfo__QEAAHPEB_WHPEAVCDockState___Z(void*, const wchar_t*, int, void*);
extern "C" BOOL impl__SaveState_CControlBarInfo__QEAAHPEB_WH_Z(void*, const wchar_t*, int);
extern "C" CWinApp* impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" void* impl___2_YAPEAX_K_Z(size_t);

namespace {
using namespace openmfc::detail::dock;
using openmfc::detail::Virtual;

// The first version stored neither the screen size nor the data for docking again.
constexpr DWORD currentVersion = 2;

DockStateLayout& State(void* state) { return *static_cast<DockStateLayout*>(state); }

S_Ccontrolbarinfo* BarAt(const DockStateLayout& state, INT_PTR index) {
    return static_cast<S_Ccontrolbarinfo*>(state.bars.GetAt(index));
}

SIZE ScreenSize(const DockStateLayout& state) {
    return {state.m_rectDevice.right - state.m_rectDevice.left,
            state.m_rectDevice.bottom - state.m_rectDevice.top};
}

void SetSavedScreenSize(DockStateLayout& state, SIZE saved) {
    const SIZE screen = ScreenSize(state);
    state.m_sizeLogical = saved;
    state.m_bScaling = saved.cx != screen.cx || saved.cy != screen.cy;
}

void Clear(DockStateLayout& state) {
    for (INT_PTR i = 0; i < state.bars.GetSize(); ++i) DeleteBarInfo(BarAt(state, i));
    state.bars.RemoveAll();
}

POINT Scaled(const DockStateLayout& state, POINT point) {
    if (state.m_bScaling) {
        const SIZE screen = ScreenSize(state);
        point.x = ::MulDiv(point.x, screen.cx, state.m_sizeLogical.cx);
        point.y = ::MulDiv(point.y, screen.cy, state.m_sizeLogical.cy);
    }
    if (point.x > state.m_rectClip.right) point.x = state.m_rectClip.right;
    if (point.y > state.m_rectClip.bottom) point.y = state.m_rectClip.bottom;
    return point;
}

S_Ccontrolbarinfo* RequireBarInfo() {
    auto* info = NewBarInfo();
    if (!info) AfxThrowMemoryException();
    return info;
}

void Store(DockStateLayout& state, CArchive& archive) {
    archive << state.m_dwVersion;
    if (state.m_dwVersion > 1) {
        const SIZE screen = ScreenSize(state);
        archive.Write(&screen, sizeof(screen));
    }
    archive << static_cast<WORD>(state.bars.GetSize());
    for (INT_PTR i = 0; i < state.bars.GetSize(); ++i) {
        auto* info = BarAt(state, i);
        if (!info) AfxThrowInvalidArgException();
        impl__Serialize_CControlBarInfo__QEAAXAEAVCArchive__PEAVCDockState___Z(info, &archive, &state);
    }
}

void Load(DockStateLayout& state, CArchive& archive) {
    Clear(state);
    // The bars ask for the version while they are read.
    archive >> state.m_dwVersion;
    if (state.m_dwVersion > 1) {
        SIZE saved;
        archive.EnsureRead(&saved, sizeof(saved));
        SetSavedScreenSize(state, saved);
    }
    WORD count;
    archive >> count;
    state.bars.SetSize(count);
    for (INT_PTR i = 0; i < count; ++i) {
        auto* info = RequireBarInfo();
        state.bars.SetAt(i, info);
        impl__Serialize_CControlBarInfo__QEAAXAEAVCArchive__PEAVCDockState___Z(info, &archive, &state);
    }
    state.m_dwVersion = currentVersion;
}

class SummarySection {
public:
    explicit SummarySection(const wchar_t* profile) {
        _snwprintf_s(name_, _countof(name_), _TRUNCATE, L"%ls-Summary", profile ? profile : L"(null)");
    }
    operator const wchar_t*() const { return name_; }

private:
    wchar_t name_[256];
};
}  // namespace

// Symbol: ??0CDockState@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDockState__QEAA_XZ(void* pThis) {
    openmfc::detail::tables::InstallOnReturn install(pThis, openmfc::detail::tables::of::CDockState);
    auto& state = *::new (pThis) DockStateLayout{};
    state.m_dwVersion = currentVersion;
    const int left = ::GetSystemMetrics(SM_XVIRTUALSCREEN), top = ::GetSystemMetrics(SM_YVIRTUALSCREEN);
    state.m_rectDevice = {left, top, left + ::GetSystemMetrics(SM_CXVIRTUALSCREEN),
                          top + ::GetSystemMetrics(SM_CYVIRTUALSCREEN)};
    // A bar placed at the far edge keeps enough of its caption on the screen to be dragged back.
    state.m_rectClip = state.m_rectDevice;
    state.m_rectClip.right -= ::GetSystemMetrics(SM_CXICON);
    state.m_rectClip.bottom -= ::GetSystemMetrics(SM_CYICON) + ::GetSystemMetrics(SM_CYSMCAPTION);
    return pThis;
}

// Symbol: ??1CDockState@@UEAA@XZ
extern "C" void MS_ABI impl___1CDockState__UEAA_XZ(void* pThis) {
    auto& state = State(pThis);
    Clear(state);
    state.~DockStateLayout();
}

// Symbol: ?Clear@CDockState@@QEAAXXZ
extern "C" void MS_ABI impl__Clear_CDockState__QEAAXXZ(void* pThis) { Clear(State(pThis)); }

// Symbol: ?CreateObject@CDockState@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CDockState__SAPEAVCObject__XZ() {
    void* memory = impl___2_YAPEAX_K_Z(sizeof(DockStateLayout));
    return memory ? static_cast<CObject*>(impl___0CDockState__QEAA_XZ(memory)) : nullptr;
}

namespace {
CRuntimeClass* AFXAPI DockStateBase() { return CObject::GetThisClass(); }
extern AFX_CLASSINIT dockStateInit;
CRuntimeClass dockStateType{
    "CDockState", sizeof(DockStateLayout), 0, &impl__CreateObject_CDockState__SAPEAVCObject__XZ,
    &DockStateBase, nullptr, &dockStateInit
};
AFX_CLASSINIT dockStateInit(&dockStateType);
}

// Symbol: ?GetThisClass@CDockState@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* impl__GetThisClass_CDockState__SAPEAUCRuntimeClass__XZ() {
    return &dockStateType;
}

// Symbol: ?GetRuntimeClass@CDockState@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* impl__GetRuntimeClass_CDockState__UEBAPEAUCRuntimeClass__XZ(const void*) {
    return &dockStateType;
}

// Symbol: ??5@YAAEAVCArchive@@AEAV0@AEAPEAVCDockState@@@Z
extern "C" CArchive* impl___5_YAAEAVCArchive__AEAV0_AEAPEAVCDockState___Z(CArchive* ar, CObject** state) {
    *state = ar->ReadObject(&dockStateType);
    return ar;
}

// Symbol: ?GetScreenSize@CDockState@@QEAA?AVCSize@@XZ
extern "C" void* MS_ABI impl__GetScreenSize_CDockState__QEAA_AVCSize__XZ(void* pThis, SIZE* pRet) {
    return ::new (pRet) SIZE(ScreenSize(State(pThis)));
}

// Symbol: ?GetVersion@CDockState@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetVersion_CDockState__QEAAKXZ(void* pThis) {
    return State(pThis).m_dwVersion;
}

// Symbol: ?LoadState@CDockState@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__LoadState_CDockState__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (!app) return;
    auto& state = State(pThis);
    const SummarySection section(lpszProfileName);
    const auto read = [&](const wchar_t* entry) {
        return static_cast<int>(Virtual<33>(impl__GetProfileIntW_CWinApp__UEAAIPEB_W0H_Z)(app, section, entry, 0));
    };
    const int count = read(L"Bars");
    SIZE saved;
    saved.cx = read(L"ScreenCX");
    saved.cy = read(L"ScreenCY");
    SetSavedScreenSize(state, saved);
    Clear(state);
    for (int i = 0; i < count; ++i) {
        std::unique_ptr<S_Ccontrolbarinfo, decltype(&DeleteBarInfo)> info(RequireBarInfo(), &DeleteBarInfo);
        state.bars.Add(info.get());
        impl__LoadState_CControlBarInfo__QEAAHPEB_WHPEAVCDockState___Z(info.release(), lpszProfileName, i, pThis);
    }
}

// Symbol: ?SaveState@CDockState@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SaveState_CDockState__QEAAXPEB_W_Z(void* pThis, const wchar_t* lpszProfileName) {
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    if (!app) return;
    auto& state = State(pThis);
    // Dock bars without anything to remember save nothing and take no number.
    int saved = 0;
    for (INT_PTR i = 0; i < state.bars.GetSize(); ++i) {
        auto* info = BarAt(state, i);
        if (info && impl__SaveState_CControlBarInfo__QEAAHPEB_WH_Z(info, lpszProfileName, saved)) ++saved;
    }
    const SummarySection section(lpszProfileName);
    const auto write = [&](const wchar_t* entry, int value) {
        Virtual<34>(impl__WriteProfileInt_CWinApp__UEAAHPEB_W0H_Z)(app, section, entry, value);
    };
    const SIZE screen = ScreenSize(state);
    write(L"Bars", saved);
    write(L"ScreenCX", screen.cx);
    write(L"ScreenCY", screen.cy);
}

// Symbol: ?ScalePoint@CDockState@@QEAAXAEAVCPoint@@@Z
extern "C" void MS_ABI impl__ScalePoint_CDockState__QEAAXAEAVCPoint___Z(void* pThis, POINT* pPt) {
    *pPt = Scaled(State(pThis), *pPt);
}

// Symbol: ?ScaleRectPos@CDockState@@QEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__ScaleRectPos_CDockState__QEAAXAEAVCRect___Z(void* pThis, RECT* pRect) {
    const auto& state = State(pThis);
    POINT position = Scaled(state, {pRect->left, pRect->top});
    if (position.x < state.m_rectClip.left) position.x = state.m_rectClip.left;
    if (position.y < state.m_rectClip.top) position.y = state.m_rectClip.top;
    ::OffsetRect(pRect, position.x - pRect->left, position.y - pRect->top);
}

// Symbol: ?Serialize@CDockState@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CDockState__UEAAXAEAVCArchive___Z(void* pThis, CArchive* ar) {
    if (ar->IsStoring()) Store(State(pThis), *ar);
    else Load(State(pThis), *ar);
}

// Symbol: ?SetScreenSize@CDockState@@QEAAXAEAVCSize@@@Z
extern "C" void MS_ABI impl__SetScreenSize_CDockState__QEAAXAEAVCSize___Z(void* pThis, SIZE* pSize) {
    SetSavedScreenSize(State(pThis), *pSize);
}
