#include "RegcoreSupport.h"
#include "COleControlSupport.h"

static_assert(offsetof(COleControl, m_piidEvents) == 240, "m_piidEvents @240");
static_assert(offsetof(COleControl, m_rcPos) == 288, "m_rcPos @288");
static_assert(offsetof(COleControl, m_pControlSite) == 488, "m_pControlSite @488");
static_assert(offsetof(COleControl, m_xPropConnPt) == 816, "m_xPropConnPt @816");
namespace openmfc { namespace detail { namespace colecontrol {
long PtX(unsigned long long pt) { return (long)(unsigned int)(pt & 0xFFFFFFFFull); }
long PtY(unsigned long long pt) { return (long)(unsigned int)(pt >> 32); }
} } }  // namespace openmfc::detail::colecontrol

extern "C" void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(void*, AFX_MODULE_STATE*);
extern "C" void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void*);
extern "C" LRESULT MS_ABI impl__AfxWndProc__YA_JPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" int MS_ABI impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(WNDCLASSW*);
namespace openmfc { namespace detail { namespace colecontrol {
AFX_MODULE_STATE* ParkingModuleState();
// Like the retail library's module window procedure, restore its state before
// looking up the HWND in the module's permanent handle map.
static LRESULT CALLBACK ParkingWindowProcedure(HWND window, UINT message, WPARAM wp, LPARAM lp)
{
    void* saved[2];
    impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(saved, ParkingModuleState());
    struct Restore {
        void* p;
        ~Restore() { impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(p); }
    } restore{saved};
    return impl__AfxWndProc__YA_JPEAUHWND____I_K_J_Z(window, message, wp, lp);
}
// Retail's parking helper enters the library's module state (0x1df46a),
// independent of the client module active on the calling thread.
AFX_MODULE_STATE* ParkingModuleState()
{
    struct LibraryState : AFX_MODULE_STATE {
        LibraryState() : AFX_MODULE_STATE(TRUE, &ParkingWindowProcedure, 0x0e00, TRUE) {
            HMODULE module = nullptr;
            ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                 GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&ParkingModuleState), &module);
            m_hCurrentInstanceHandle = module;
            m_hCurrentResourceHandle = module;
        }
    };
    static LibraryState state;
    return &state;
}
// Retail AfxEndDeferRegisterClass's 0x20 branch (0x29197e..0x2919ab).
// Called with ParkingModuleState selected by CtlParkingWindow.
void RegisterParkingWindowClass()
{
    auto* module = ParkingModuleState();
    if (module->m_fRegisteredClasses & 0x20) return;
    WNDCLASSW cls = {};
    cls.style = 0x8b;
    cls.lpfnWndProc = ::DefWindowProcW;
    cls.hInstance = module->m_hCurrentInstanceHandle;
    cls.hCursor = ::LoadCursorW(nullptr, IDC_ARROW);
    cls.lpszClassName = L"AfxOleControl140u";
    if (impl__AfxRegisterClass__YAHPEAUtagWNDCLASSW___Z(&cls))
        module->m_fRegisteredClasses |= 0x20;
}
} } }
