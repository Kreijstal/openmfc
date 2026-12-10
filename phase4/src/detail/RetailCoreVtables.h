#pragma once
#include <cstddef>

extern void* const g_retailVft_CGopherConnection[6];
inline void OpenMFC_InstallRetailVft_CGopherConnection(void* p) { *static_cast<void* const**>(p)=g_retailVft_CGopherConnection; }
extern void* const g_retailVft_CSocket[20];
inline void OpenMFC_InstallRetailVft_CSocket(void* p) { *static_cast<void* const**>(p)=g_retailVft_CSocket; }
extern void* const g_retailVft_CFileFind[21];
inline void OpenMFC_InstallRetailVft_CFileFind(void* p) { *static_cast<void* const**>(p)=g_retailVft_CFileFind; }
extern void* const g_retailVft_CMutex[8];
inline void OpenMFC_InstallRetailVft_CMutex(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMutex; }
extern void* const g_retailVft_CCriticalSection[8];
inline void OpenMFC_InstallRetailVft_CCriticalSection(void* p) { *static_cast<void* const**>(p)=g_retailVft_CCriticalSection; }
extern void* const g_retailVft_CMapPtrToWord[5];
inline void OpenMFC_InstallRetailVft_CMapPtrToWord(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMapPtrToWord; }
extern void* const g_retailVft_CStringList[5];
inline void OpenMFC_InstallRetailVft_CStringList(void* p) { *static_cast<void* const**>(p)=g_retailVft_CStringList; }
extern void* const g_retailVft_CStringArray[5];
inline void OpenMFC_InstallRetailVft_CStringArray(void* p) { *static_cast<void* const**>(p)=g_retailVft_CStringArray; }
extern void* const g_retailVft_CHttpConnection[6];
inline void OpenMFC_InstallRetailVft_CHttpConnection(void* p) { *static_cast<void* const**>(p)=g_retailVft_CHttpConnection; }
extern void* const g_retailVft_CFtpConnection[6];
inline void OpenMFC_InstallRetailVft_CFtpConnection(void* p) { *static_cast<void* const**>(p)=g_retailVft_CFtpConnection; }
extern void* const g_retailVft_CGopherFile[27];
inline void OpenMFC_InstallRetailVft_CGopherFile(void* p) { *static_cast<void* const**>(p)=g_retailVft_CGopherFile; }
extern void* const g_retailVft_CMapWordToPtr[5];
inline void OpenMFC_InstallRetailVft_CMapWordToPtr(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMapWordToPtr; }
extern void* const g_retailVft_CInternetConnection[6];
inline void OpenMFC_InstallRetailVft_CInternetConnection(void* p) { *static_cast<void* const**>(p)=g_retailVft_CInternetConnection; }
extern void* const g_retailVft_CMapStringToPtr[5];
inline void OpenMFC_InstallRetailVft_CMapStringToPtr(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMapStringToPtr; }
extern void* const g_retailVft_CMapStringToOb[5];
inline void OpenMFC_InstallRetailVft_CMapStringToOb(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMapStringToOb; }
extern void* const g_retailVft_CEvent[8];
inline void OpenMFC_InstallRetailVft_CEvent(void* p) { *static_cast<void* const**>(p)=g_retailVft_CEvent; }
extern void* const g_retailVft_CMapStringToString[5];
inline void OpenMFC_InstallRetailVft_CMapStringToString(void* p) { *static_cast<void* const**>(p)=g_retailVft_CMapStringToString; }
extern void* const g_retailVft_CInternetSession[7];
inline void OpenMFC_InstallRetailVft_CInternetSession(void* p) { *static_cast<void* const**>(p)=g_retailVft_CInternetSession; }
extern void* const g_retailVft_CFtpFileFind[21];
inline void OpenMFC_InstallRetailVft_CFtpFileFind(void* p) { *static_cast<void* const**>(p)=g_retailVft_CFtpFileFind; }
extern void* const g_retailVft_CSyncObject[8];
inline void OpenMFC_InstallRetailVft_CSyncObject(void* p) { *static_cast<void* const**>(p)=g_retailVft_CSyncObject; }
extern void* const g_retailVft_CHttpFile[28];
inline void OpenMFC_InstallRetailVft_CHttpFile(void* p) { *static_cast<void* const**>(p)=g_retailVft_CHttpFile; }
extern void* const g_retailVft_CSocketFile[24];
inline void OpenMFC_InstallRetailVft_CSocketFile(void* p) { *static_cast<void* const**>(p)=g_retailVft_CSocketFile; }
extern void* const g_retailVft_CSemaphore[8];
inline void OpenMFC_InstallRetailVft_CSemaphore(void* p) { *static_cast<void* const**>(p)=g_retailVft_CSemaphore; }
extern void* const g_retailVft_CInternetFile[27];
inline void OpenMFC_InstallRetailVft_CInternetFile(void* p) { *static_cast<void* const**>(p)=g_retailVft_CInternetFile; }
extern void* const g_retailVft_CGopherLocator[5];
inline void OpenMFC_InstallRetailVft_CGopherLocator(void* p) { *static_cast<void* const**>(p)=g_retailVft_CGopherLocator; }
extern void* const g_retailVft_CAsyncSocket[18];
inline void OpenMFC_InstallRetailVft_CAsyncSocket(void* p) { *static_cast<void* const**>(p)=g_retailVft_CAsyncSocket; }

// Index-based calls for classes whose inherited declarations differ from retail.
template<class R, class... Args>
inline R OpenMFC_RetailCoreCall(void* p, size_t slot, Args... args) {
    using Fn = R (*)(void*, Args...);
    return reinterpret_cast<Fn>((*static_cast<void***>(p))[slot])(p,args...);
}
