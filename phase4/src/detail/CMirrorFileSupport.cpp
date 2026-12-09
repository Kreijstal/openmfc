#include "CMirrorFileSupport.h"

// CFile is 0x28 bytes (vptr, m_hFile, m_bCloseOnDelete, m_strFileName, m_pTM); m_strMirrorName follows at +0x28.
static_assert(sizeof(CFile) == 0x28 && sizeof(CMirrorFile) == 0x30, "CMirrorFile must be 48 bytes (0x30)");
int CMirrorFile::Open(const wchar_t* lpszFileName, UINT nOpenFlags, void* /*pException*/) {
    CMirrorFileAccessor::InvokeCommonInit(this, lpszFileName, nOpenFlags, nullptr);
    return m_hFile != (void*)INVALID_HANDLE_VALUE ? 1 : 0;
}
void CMirrorFile::Close() {
    if (m_hFile != (void*)INVALID_HANDLE_VALUE) {
        CloseHandle((HANDLE)m_hFile);
        m_hFile = (void*)INVALID_HANDLE_VALUE;
    }
}
void CMirrorFile::Abort() {
    if (m_hFile != (void*)INVALID_HANDLE_VALUE) {
        CloseHandle((HANDLE)m_hFile);
        m_hFile = (void*)INVALID_HANDLE_VALUE;
    }
}
namespace openmfc { namespace detail { namespace cmirrorfile {
CRuntimeClass g_runtimeClass_CMirrorFile = {
    "CMirrorFile",                 // m_lpszClassName
    (int)sizeof(CMirrorFile),      // m_nObjectSize == 48
    0xFFFF,                        // m_wSchema (no serialization)
    nullptr,                       // m_pfnCreateObject
    nullptr,                       // m_pfnGetBaseClass
    nullptr,                       // m_pNextClass
    nullptr                        // m_pNextClass
};
} } }  // namespace openmfc::detail::cmirrorfile
