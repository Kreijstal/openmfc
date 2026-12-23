// CReflectorWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include <new>
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/VirtualCall.h"
#include <olectl.h>

extern "C" void MS_ABI impl__OnReflectorDestroyed_COleControl__MEAAXXZ(COleControl*);

extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long flags);

namespace {
struct ReflectorLayout { BYTE base[0xe8]; COleControl* control; };
static_assert(sizeof(CWnd) == 0xe8 && offsetof(ReflectorLayout, control) == 0xe8);
COleControl*& ReflectorControl(void* self) { return static_cast<ReflectorLayout*>(self)->control; }
constexpr long kOleControlClass = 0x20;   // AFX_WNDOLECONTROL_REG

bool IsReflected(UINT message) {
    switch (message) {
    case WM_COMMAND: case WM_NOTIFY: case WM_PARENTNOTIFY:
    case WM_DRAWITEM: case WM_MEASUREITEM: case WM_DELETEITEM: case WM_COMPAREITEM:
    case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_HSCROLL: case WM_VSCROLL:
        return true;
    }
    return message >= WM_CTLCOLORMSGBOX && message <= WM_CTLCOLORSTATIC;
}
}
extern "C" LRESULT MS_ABI impl__WindowProc_CWnd__MEAA_JI_K_J_Z(CWnd*, UINT, WPARAM, LPARAM);
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl*);

// Symbol: ?SetControl@CReflectorWnd@@QEAAXPEAVCOleControl@@@Z
extern "C" void MS_ABI impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(void* pThis, void* pControl) {
    ReflectorControl(pThis) = static_cast<COleControl*>(pControl);
}

// Symbol: ?PostNcDestroy@CReflectorWnd@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CReflectorWnd__MEAAXXZ(void* pThis) {
    if (auto* control = ReflectorControl(pThis))
        openmfc::detail::Virtual<155>(impl__OnReflectorDestroyed_COleControl__MEAAXXZ)(control);
    delete static_cast<CWnd*>(pThis);
}

// Symbol: ?WindowProc@CReflectorWnd@@MEAA_JI_K_J@Z
extern "C" std::intptr_t MS_ABI impl__WindowProc_CReflectorWnd__MEAA_JI_K_J_Z(
    void* pThis, unsigned int message, std::uintptr_t wParam, std::intptr_t lParam) {
    auto* window = static_cast<CWnd*>(pThis);
    auto* control = ReflectorControl(pThis);
    if (control && control->m_hWnd) {
        // The control gets the messages about itself back, under the OCM_ numbers.
        if (IsReflected(message)) return ::SendMessageW(control->m_hWnd, OCM__BASE + message, wParam, lParam);
        if (message == WM_SETFOCUS) {
            impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(control);
            return 0;
        }
    }
    return impl__WindowProc_CWnd__MEAA_JI_K_J_Z(window, message, wParam, lParam);
}
// Symbol: ?Create@CReflectorWnd@@QEAAHAEBVCRect@@PEAUHWND__@@@Z
extern "C" int MS_ABI impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(
    void* pThis, const CRect& rect, HWND parent) {
    impl__AfxEndDeferRegisterClass__YAHJ_Z(kOleControlClass);
    return static_cast<CWnd*>(pThis)->CreateEx(0, L"AfxOleControl140u", nullptr, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
        rect.left, rect.top, rect.Width(), rect.Height(), parent, nullptr, nullptr);
}

namespace {
// The compiler supplies the CWnd vtable; only the two reflector slots differ.
class ReflectorWindow : public CWnd {
public:
    COleControl* control = nullptr;
protected:
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        return impl__WindowProc_CReflectorWnd__MEAA_JI_K_J_Z(this, message, wParam, lParam);
    }
    void PostNcDestroy() override { impl__PostNcDestroy_CReflectorWnd__MEAAXXZ(this); }
};
static_assert(sizeof(ReflectorWindow) == sizeof(ReflectorLayout), "native CReflectorWnd size");
}

// Constructs the private reflector in storage allocated by COleControl::CreateControlWindow.
void CtlConstructReflector(void* storage) { new (storage) ReflectorWindow; }
