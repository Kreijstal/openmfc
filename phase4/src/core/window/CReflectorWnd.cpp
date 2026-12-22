// CReflectorWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include <new>
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/SdkVirtual.h"

extern "C" void MS_ABI impl__OnReflectorDestroyed_COleControl__MEAAXXZ(COleControl*);

extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long flags);

static_assert(sizeof(CRect) == 16 && offsetof(CRect, left) == 0 && offsetof(CRect, top) == 4 &&
              offsetof(CRect, right) == 8 && offsetof(CRect, bottom) == 12,
              "CReflectorWnd::Create reads these CRect offsets (mfc140u RVA 0x1f39e0)");
static_assert(sizeof(void*) == 8 && 0xc8 / sizeof(void*) == 25,
              "CReflectorWnd::Create dispatches vtable slot 25 (mfc140u RVA 0x1f39e0)");

namespace {
// Retail constructor in COleControl::CreateControlWindow (0x1e0050).
struct ReflectorLayout { BYTE base[0xe8]; COleControl* control; };
static_assert(sizeof(CWnd) == 0xe8 && offsetof(ReflectorLayout, control) == 0xe8);
COleControl*& ReflectorControl(void* self) { return static_cast<ReflectorLayout*>(self)->control; }
}
extern "C" LRESULT MS_ABI impl__WindowProc_CWnd__MEAA_JI_K_J_Z(CWnd*, UINT, WPARAM, LPARAM);
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl*);

// Symbol: ?SetControl@CReflectorWnd@@QEAAXPEAVCOleControl@@@Z
extern "C" void MS_ABI impl__SetControl_CReflectorWnd__QEAAXPEAVCOleControl___Z(void* pThis, void* pControl) {
    // Retail mfc140u RVA 0x86c40: only the back pointer is assigned.
    ReflectorControl(pThis) = static_cast<COleControl*>(pControl);
}

// Symbol: ?PostNcDestroy@CReflectorWnd@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CReflectorWnd__MEAAXXZ(void* pThis) {
    // Retail mfc140u RVA 0x1f3a80: notify control, then delete this virtually.
    if (COleControl* control = ReflectorControl(pThis))
        openmfc::detail::sdk::Callback(control, 0x4d8, &impl__OnReflectorDestroyed_COleControl__MEAAXXZ)(control);
    void** table = *static_cast<void***>(pThis);
    reinterpret_cast<void* (MS_ABI*)(void*, UINT)>(table[1])(pThis, 1);
}

// Symbol: ?WindowProc@CReflectorWnd@@MEAA_JI_K_J@Z
extern "C" std::intptr_t MS_ABI impl__WindowProc_CReflectorWnd__MEAA_JI_K_J_Z(
    void* pThis, unsigned int message, std::uintptr_t wParam, std::intptr_t lParam) {
    // Retail mfc140u RVA 0x1f3ac0: focus forwarding and OCM reflection.
    COleControl* control = ReflectorControl(pThis);
    if (message == WM_SETFOCUS && control) {
        impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(control);
        return 0;
    }
    switch (message) {
    case WM_DRAWITEM: case WM_MEASUREITEM: case WM_DELETEITEM:
    case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_COMPAREITEM:
    case WM_NOTIFY: case WM_COMMAND: case WM_HSCROLL: case WM_VSCROLL:
    case WM_CTLCOLORMSGBOX: case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORBTN: case WM_CTLCOLORDLG: case WM_CTLCOLORSCROLLBAR:
    case WM_CTLCOLORSTATIC: case WM_PARENTNOTIFY:
        if (control) return ::SendMessageW(control->m_hWnd, message + 0x2000, wParam, lParam);
    }
    return impl__WindowProc_CWnd__MEAA_JI_K_J_Z(static_cast<CWnd*>(pThis), message, wParam, lParam);
}
// Symbol: ?Create@CReflectorWnd@@QEAAHAEBVCRect@@PEAUHWND__@@@Z
// Retail entry RVA 0x1f39e0 (mfc140u) first calls AfxEndDeferRegisterClass(0x20)
// (entry RVA 0x2918f0 (mfc140u)), ignoring its result, then calls through
// vtable byte offset 0xc8 (slot 25) with the CreateEx coordinate arguments
// (same slot/signature used by CWnd::Create at entry RVA 0x28b690 (mfc140u)),
// class name AfxOleControl140u (UTF-16 string at RVA 0x34b770 (mfc140u)),
// style 0x54000000, the rectangle edges/dimensions, parent HWND,
// and null menu/parameter. OpenMFC's AfxEndDeferRegisterClass only registers
// its generic AfxWnd class, not AfxOleControl140u, so the retail class is not
// reliably available to CreateWindowEx. Use a null class so CWnd's
// PreCreateWindow selects the registered OpenMFC class instead. This preserves
// usable window creation but intentionally differs from retail's class identity.
extern "C" int MS_ABI impl__Create_CReflectorWnd__QEAAHAEBVCRect__PEAUHWND_____Z(
    void* pThis, const CRect& rect, HWND parent) {
    impl__AfxEndDeferRegisterClass__YAHJ_Z(0x20);

    using CreateExFn = BOOL (MS_ABI *)(
        void*, DWORD, const wchar_t*, const wchar_t*, DWORD,
        int, int, int, int, HWND, HMENU, void*);
    auto** vtable = *reinterpret_cast<void***>(pThis);
    auto createEx = reinterpret_cast<CreateExFn>(vtable[0xc8 / sizeof(void*)]);
    const int width = static_cast<int>(static_cast<unsigned int>(rect.right) -
                                       static_cast<unsigned int>(rect.left));
    const int height = static_cast<int>(static_cast<unsigned int>(rect.bottom) -
                                        static_cast<unsigned int>(rect.top));
    return createEx(pThis, 0, nullptr, nullptr, 0x54000000,
                    rect.left, rect.top, width, height, parent, nullptr, nullptr);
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
