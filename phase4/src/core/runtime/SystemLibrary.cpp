// The DLL is the last library that an application searches for resources, such
// as the texts in openmfc.rc. Programs that link the objects do not need it.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxdll_.h"
#include <new>
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace {
struct SystemLibrary {
    // The application may still use its module state while the process ends.
    alignas(CDynLinkLibrary) unsigned char storage[sizeof(CDynLinkLibrary)];
    SystemLibrary() {
        const auto module = reinterpret_cast<HINSTANCE>(&__ImageBase);
        (new (storage) CDynLinkLibrary(module, module))->m_bSystem = TRUE;
    }
} systemLibrary;
}
