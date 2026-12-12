// CGopherFileFind — OpenMFC implementation.
// Sources: inetcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/InetcoreSupport.h"

// Symbol: ?CloseContext@CGopherFileFind@@MEAAXXZ
extern "C" void MS_ABI impl__CloseContext_CGopherFileFind__MEAAXXZ(GopherFileFind* pThis) {
    if (pThis) pThis->CGopherFileFind::CloseContext();
}
// Symbol: ?FindFile@CGopherFileFind@@UEAAHAEAVCGopherLocator@@PEB_WK@Z
extern "C" int MS_ABI impl__FindFile_CGopherFileFind__UEAAHAEAVCGopherLocator__PEB_WK_Z(
    GopherFileFind* pThis, CGopherLocator* pLocator, const wchar_t* pstrName, unsigned long dwFlags) {
    return pThis->CGopherFileFind::FindFile(*pLocator,pstrName,dwFlags);
}
// Symbol: ?FindFile@CGopherFileFind@@UEAAHPEB_WK@Z
extern "C" int MS_ABI impl__FindFile_CGopherFileFind__UEAAHPEB_WK_Z(
    GopherFileFind* pThis, const wchar_t* pstrName, unsigned long dwFlags) {
    return pThis ? pThis->CGopherFileFind::FindFile(pstrName,dwFlags) : FALSE;
}
// Symbol: ?FindNextFileW@CGopherFileFind@@UEAAHXZ
extern "C" int MS_ABI impl__FindNextFileW_CGopherFileFind__UEAAHXZ(GopherFileFind* pThis) {
    return pThis ? pThis->CGopherFileFind::FindNextFile() : FALSE;
}
// Symbol: ?GetCreationTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetCreationTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z(const GopherFileFind* pThis, void* pTime) {
    return pThis->CGopherFileFind::GetCreationTime(*static_cast<long long*>(pTime));
}
// Symbol: ?GetCreationTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
extern "C" int MS_ABI impl__GetCreationTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z(const GopherFileFind* pThis, FILETIME* pFileTime) {
    return pThis ? pThis->CGopherFileFind::GetCreationTime(pFileTime) : FALSE;
}
// Symbol: ?GetFileName@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileName_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetFileName());
    return pRet;
}
// Symbol: ?GetFilePath@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFilePath_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetFilePath());
    return pRet;
}
// Symbol: ?GetFileTitle@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileTitle_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetFileTitle());
    return pRet;
}
// Symbol: ?GetFileURL@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetFileURL_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetFileURL());
    return pRet;
}
// Symbol: ?GetLastAccessTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetLastAccessTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z(const GopherFileFind* pThis, void* pTime) {
    return pThis->CGopherFileFind::GetLastAccessTime(*static_cast<long long*>(pTime));
}
// Symbol: ?GetLastAccessTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
extern "C" int MS_ABI impl__GetLastAccessTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z(const GopherFileFind* pThis, FILETIME* pFileTime) {
    return pThis ? pThis->CGopherFileFind::GetLastAccessTime(pFileTime) : FALSE;
}
// Symbol: ?GetLastWriteTime@CGopherFileFind@@UEBAHAEAVCTime@ATL@@@Z
extern "C" int MS_ABI impl__GetLastWriteTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z(const GopherFileFind* pThis, void* pTime) {
    return pThis->CGopherFileFind::GetLastWriteTime(*static_cast<long long*>(pTime));
}
// Symbol: ?GetLastWriteTime@CGopherFileFind@@UEBAHPEAU_FILETIME@@@Z
extern "C" int MS_ABI impl__GetLastWriteTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z(const GopherFileFind* pThis, FILETIME* pFileTime) {
    return pThis ? pThis->CGopherFileFind::GetLastWriteTime(pFileTime) : FALSE;
}
// Symbol: ?GetLength@CGopherFileFind@@UEBA_KXZ
extern "C" unsigned __int64 MS_ABI impl__GetLength_CGopherFileFind__UEBA_KXZ(const GopherFileFind* pThis) {
    return pThis ? pThis->CGopherFileFind::GetLength() : 0;
}
// Symbol: ?GetLocator@CGopherFileFind@@QEBA?AVCGopherLocator@@XZ
extern "C" CGopherLocator* MS_ABI impl__GetLocator_CGopherFileFind__QEBA_AVCGopherLocator__XZ(const GopherFileFind* pThis,CGopherLocator* pRet) {
    new(pRet) CGopherLocator(pThis->CGopherFileFind::GetLocator());
    return pRet;
}
// Symbol: ?GetRoot@CGopherFileFind@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetRoot_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetRoot());
    return pRet;
}
// GetRuntimeClass/GetThisClass exports live in core/net/RuntimeClasses.cpp.
// Symbol: ?GetScreenName@CGopherFileFind@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetScreenName_CGopherFileFind__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const GopherFileFind* pThis, CString* pRet) {
    openmfcConstructString(pRet,pThis->CGopherFileFind::GetScreenName());
    return pRet;
}
// Symbol: ?IsDots@CGopherFileFind@@UEBAHXZ
extern "C" int MS_ABI impl__IsDots_CGopherFileFind__UEBAHXZ(const GopherFileFind* pThis) {
    return pThis ? pThis->CGopherFileFind::IsDots() : FALSE;
}
