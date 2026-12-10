#include "FilecoreSupport.h"
#include "openmfc/afxwin.h"

// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__FreeAssoc_CMapPtrToWord__IEAAXPEAUCAssoc_1___Z(CMapPtrToWord* /*pThis*/, void* pAssoc);
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToOb__IEAAXPEAUCAssoc_1___Z(CMapStringToOb* /*pThis*/, void* pAssoc);
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToPtr__IEAAXPEAUCAssoc_1___Z(CMapStringToPtr* /*pThis*/, void* pAssoc);
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToString__IEAAXPEAVCAssoc_1___Z(CMapStringToString* /*pThis*/, void* pAssoc);
extern "C" void MS_ABI impl__FreeAssoc_CMapWordToPtr__IEAAXPEAUCAssoc_1___Z(CMapWordToPtr* /*pThis*/, void* pAssoc);
extern "C" void MS_ABI impl__FreeNode_CObList__IEAAXPEAUCNode_1___Z(CObList* /*pThis*/, void* pNode);
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(CStringList* /*pThis*/, void* pNode);
extern "C" void* MS_ABI impl__NewNode_CObList__IEAAPEAUCNode_1__PEAU21_0_Z(CObList* /*pThis*/, void* pPrev, void* pNext);
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(CStringList* /*pThis*/, void* pPrev, void* pNext);

IMPLEMENT_DYNAMIC(CMapPtrToWord, CObject)
IMPLEMENT_SERIAL(CMapStringToOb, CObject, 0)
IMPLEMENT_DYNAMIC(CMapStringToPtr, CObject)
IMPLEMENT_SERIAL(CMapStringToString, CObject, 0)
IMPLEMENT_DYNAMIC(CMapWordToPtr, CObject)
OPENMFC_DEFINE_MAP_METHODS(CMapPtrToWord, void*, void*, WORD, WORD)
OPENMFC_DEFINE_MAP_METHODS(CMapWordToPtr, WORD, WORD, void*, void*)
#undef OPENMFC_DEFINE_LIST_METHODS
#undef OPENMFC_DEFINE_MAP_METHODS
namespace openmfc { namespace detail { namespace filecore {
UINT HashCStringKey(const CString& key) {
    UINT hash = 0;
    const wchar_t* p = static_cast<const wchar_t*>(key);
    while (*p) {
        hash = (hash << 5) + hash + static_cast<UINT>(*p++);
    }
    return hash;
}
CStringMapStringState& EnsureCStringMapStringStorage(const CMapStringToString* self, int nBlockSize) {
    return EnsureCollectionState<CMapStringToString, CStringMapStringState>(self, ClampCollectionBlockSize(nBlockSize));
}
const CStringMapStringState* FindCStringMapStringStorage(const CMapStringToString* self) {
    return FindCollectionState<CMapStringToString, CStringMapStringState>(self);
}
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1__Z(CStringList* pThis, void* pNode) { impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(pThis, pNode); }
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1_PEAU21_0_Z(CStringList* pThis, void* pPrev, void* pNext) { return impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(pThis, pPrev, pNext); }
extern "C" void MS_ABI impl__FreeNode_CObList__IEAAXPEAUCNode_1__Z(CObList* pThis, void* pNode) { impl__FreeNode_CObList__IEAAXPEAUCNode_1___Z(pThis, pNode); }
extern "C" void* MS_ABI impl__NewNode_CObList__IEAAPEAUCNode_1_PEAU21_0_Z(CObList* pThis, void* pPrev, void* pNext) { return impl__NewNode_CObList__IEAAPEAUCNode_1__PEAU21_0_Z(pThis, pPrev, pNext); }
extern "C" void MS_ABI impl__FreeAssoc_CMapPtrToWord__IEAAXPEAUCAssoc_1__Z(CMapPtrToWord* pThis, void* pAssoc) { impl__FreeAssoc_CMapPtrToWord__IEAAXPEAUCAssoc_1___Z(pThis, pAssoc); }
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToOb__IEAAXPEAUCAssoc_1__Z(CMapStringToOb* pThis, void* pAssoc) { impl__FreeAssoc_CMapStringToOb__IEAAXPEAUCAssoc_1___Z(pThis, pAssoc); }
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToPtr__IEAAXPEAUCAssoc_1__Z(CMapStringToPtr* pThis, void* pAssoc) { impl__FreeAssoc_CMapStringToPtr__IEAAXPEAUCAssoc_1___Z(pThis, pAssoc); }
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToString__IEAAXPEAVCAssoc_1__Z(CMapStringToString* pThis, void* pAssoc) { impl__FreeAssoc_CMapStringToString__IEAAXPEAVCAssoc_1___Z(pThis, pAssoc); }
extern "C" void MS_ABI impl__FreeAssoc_CMapWordToPtr__IEAAXPEAUCAssoc_1__Z(CMapWordToPtr* pThis, void* pAssoc) { impl__FreeAssoc_CMapWordToPtr__IEAAXPEAUCAssoc_1___Z(pThis, pAssoc); }
BOOL OpenStdioFile(CStdioFile* pThis, const wchar_t* lpszFileName, unsigned int nOpenFlags, CFileException* error) {
    // Retail 0x22c460: CFile owns CreateFile/open/share semantics; CRT takes its handle.
    if (!pThis) return FALSE;
    CStdioFileAccessor::Stream(pThis) = nullptr;
    if (!pThis->CFile::Open(lpszFileName, nOpenFlags & ~CFile::typeText, error)) return FALSE;
    char mode[4] = {}; int length = 0;
    if (nOpenFlags & CFile::modeCreate) mode[length++] = (nOpenFlags & CFile::modeNoTruncate) ? 'a' : 'w';
    else mode[length++] = (nOpenFlags & CFile::modeWrite) ? 'a' : 'r';
    if ((mode[0] == 'r' && (nOpenFlags & CFile::modeReadWrite)) || (mode[0] != 'r' && !(nOpenFlags & CFile::modeWrite))) mode[length++] = '+';
    mode[length++] = nOpenFlags & CFile::typeBinary ? 'b' : 't';
    int crtFlags = nOpenFlags & CFile::typeBinary ? 0 : 0x4000;
    if (nOpenFlags & CFile::typeUnicode) crtFlags = (crtFlags ^ 0x4000) | 0x10000;
    int descriptor = _open_osfhandle(reinterpret_cast<intptr_t>(pThis->m_hFile), crtFlags);
    FILE* stream = descriptor < 0 ? nullptr : _fdopen(descriptor, mode);
    CStdioFileAccessor::Stream(pThis) = stream;
    if (stream) return TRUE;
    unsigned long osError = 0; _get_doserrno(&osError);
    if (error) { error->m_lOsError = long(osError); error->m_cause = CFileException::OsErrorToException(long(osError)); }
    if (descriptor >= 0) { _close(descriptor); pThis->m_hFile = CFile::hFileNull; }
    else pThis->CFile::Abort();
    return FALSE;
}
CRuntimeClass* AFXAPI gb_CStdioFile() { return &CFile::classCFile; }
CRuntimeClass g_classCStdioFile = {
    "CStdioFile", 48, 0xFFFF, nullptr, gb_CStdioFile, nullptr, nullptr
};
int FileExceptionFromErrno(int error) {return CFileException::ErrnoToException(error);}

} } }  // namespace openmfc::detail::filecore
