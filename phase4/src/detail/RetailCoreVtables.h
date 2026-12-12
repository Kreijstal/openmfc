#pragma once
#include <cstddef>

void* const* OpenMFC_RetailVft_CGopherConnection();
inline void OpenMFC_InstallRetailVft_CGopherConnection(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CGopherConnection(); }
void* const* OpenMFC_RetailVft_CSocket();
inline void OpenMFC_InstallRetailVft_CSocket(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CSocket(); }
void* const* OpenMFC_RetailVft_CFileFind();
inline void OpenMFC_InstallRetailVft_CFileFind(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CFileFind(); }
void* const* OpenMFC_RetailVft_CMutex();
inline void OpenMFC_InstallRetailVft_CMutex(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMutex(); }
void* const* OpenMFC_RetailVft_CCriticalSection();
inline void OpenMFC_InstallRetailVft_CCriticalSection(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CCriticalSection(); }
void* const* OpenMFC_RetailVft_CMapPtrToWord();
inline void OpenMFC_InstallRetailVft_CMapPtrToWord(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMapPtrToWord(); }
void* const* OpenMFC_RetailVft_CStringList();
inline void OpenMFC_InstallRetailVft_CStringList(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CStringList(); }
void* const* OpenMFC_RetailVft_CStringArray();
inline void OpenMFC_InstallRetailVft_CStringArray(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CStringArray(); }
void* const* OpenMFC_RetailVft_CHttpConnection();
inline void OpenMFC_InstallRetailVft_CHttpConnection(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CHttpConnection(); }
void* const* OpenMFC_RetailVft_CFtpConnection();
inline void OpenMFC_InstallRetailVft_CFtpConnection(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CFtpConnection(); }
void* const* OpenMFC_RetailVft_CGopherFile();
inline void OpenMFC_InstallRetailVft_CGopherFile(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CGopherFile(); }
void* const* OpenMFC_RetailVft_CMapWordToPtr();
inline void OpenMFC_InstallRetailVft_CMapWordToPtr(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMapWordToPtr(); }
void* const* OpenMFC_RetailVft_CInternetConnection();
inline void OpenMFC_InstallRetailVft_CInternetConnection(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CInternetConnection(); }
void* const* OpenMFC_RetailVft_CMapStringToPtr();
inline void OpenMFC_InstallRetailVft_CMapStringToPtr(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMapStringToPtr(); }
void* const* OpenMFC_RetailVft_CMapStringToOb();
inline void OpenMFC_InstallRetailVft_CMapStringToOb(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMapStringToOb(); }
void* const* OpenMFC_RetailVft_CEvent();
inline void OpenMFC_InstallRetailVft_CEvent(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CEvent(); }
void* const* OpenMFC_RetailVft_CMapStringToString();
inline void OpenMFC_InstallRetailVft_CMapStringToString(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CMapStringToString(); }
void* const* OpenMFC_RetailVft_CInternetSession();
inline void OpenMFC_InstallRetailVft_CInternetSession(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CInternetSession(); }
void* const* OpenMFC_RetailVft_CFtpFileFind();
inline void OpenMFC_InstallRetailVft_CFtpFileFind(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CFtpFileFind(); }
void* const* OpenMFC_RetailVft_CSyncObject();
inline void OpenMFC_InstallRetailVft_CSyncObject(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CSyncObject(); }
void* const* OpenMFC_RetailVft_CHttpFile();
inline void OpenMFC_InstallRetailVft_CHttpFile(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CHttpFile(); }
void* const* OpenMFC_RetailVft_CSocketFile();
inline void OpenMFC_InstallRetailVft_CSocketFile(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CSocketFile(); }
void* const* OpenMFC_RetailVft_CSemaphore();
inline void OpenMFC_InstallRetailVft_CSemaphore(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CSemaphore(); }
void* const* OpenMFC_RetailVft_CInternetFile();
inline void OpenMFC_InstallRetailVft_CInternetFile(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CInternetFile(); }
void* const* OpenMFC_RetailVft_CGopherLocator();
inline void OpenMFC_InstallRetailVft_CGopherLocator(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CGopherLocator(); }
void* const* OpenMFC_RetailVft_CAsyncSocket();
inline void OpenMFC_InstallRetailVft_CAsyncSocket(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CAsyncSocket(); }

// Index-based calls for classes whose inherited declarations differ from retail.
template<class R, class... Args>
inline R OpenMFC_RetailCoreCall(void* p, size_t slot, Args... args) {
    using Fn = R (*)(void*, Args...);
    return reinterpret_cast<Fn>((*static_cast<void***>(p))[slot])(p,args...);
}

void* const* OpenMFC_RetailVft_CGopherFileFind();
inline void OpenMFC_InstallRetailVft_CGopherFileFind(void* p) { *static_cast<void* const**>(p)=OpenMFC_RetailVft_CGopherFileFind(); }
