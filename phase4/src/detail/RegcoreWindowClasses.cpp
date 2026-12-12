// Window class cleanup for the current module. Separate from RegcoreSupport.cpp because it
// needs the global locks and CString, which the focused module-state tests do not link.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxstat_.h"
#include "RegcoreSupport.h"

extern "C" void MS_ABI impl__AfxLockGlobals__YAXH_Z(int);
extern "C" void MS_ABI impl__AfxUnlockGlobals__YAXH_Z(int);
namespace openmfc { namespace detail { namespace regcore {
// Retail AfxUnregisterWndClasses 0x1ce470..0x1ce55d.
void UnregisterModuleWindowClasses()
{
    auto* module = ResolveCurrentModuleState();
    impl__AfxLockGlobals__YAXH_Z(1);
    struct Unlock { ~Unlock() { impl__AfxUnlockGlobals__YAXH_Z(1); } } unlock;
    const wchar_t* names = module->m_strUnregisterList.GetString();
    while (*names) {
        const wchar_t* end = ::wcschr(names, L'\n');
        if (!end) end = names + ::wcslen(names);
        if (end != names) {
            CString name(names, static_cast<int>(end - names));
            ::UnregisterClassW(name.GetString(), module->m_hCurrentInstanceHandle);
        }
        names = *end ? end + 1 : end;
    }
    module->m_strUnregisterList.Empty();
}
} } }
