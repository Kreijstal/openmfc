// Retail tables generated with vtgen.py; inline entries completed from retail headers.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxinet.h"
#include "openmfc/afxsock.h"
#include <cstdlib>
#include <new>
#ifndef MS_ABI
#define MS_ABI
#endif
static_assert(sizeof(CFile)==0x28 && sizeof(CStdioFile)==0x30, "retail file bases");
static void MS_ABI RetailCoreNoop(void*) {} // retail 0x27d0: ret
static BOOL MS_ABI RetailCoreUnlockCount(void*, LONG, LPLONG) { return TRUE; } // afxmt.h; 0x3a60
extern "C" int _purecall();
static BOOL MS_ABI RetailCorePureUnlock(void*) { return _purecall(); }
static BOOL MS_ABI RetailCoreSemaphoreUnlock(CSemaphore* p) { return p->CSemaphore::Unlock(); } // afxmt.inl; 0x234cd0
static void MS_ABI RetailCoreSetFilePath(CFile* p, const wchar_t* name) { p->CFile::SetFilePath(name); } // afx.h; 0x21e530

// MSVC x64 RTTI uses image-relative references; the complete-object locator is
// vptr[-1]. Retail example: CAsyncSocket 0x331810 -> 0x36baa0.
#include <array>
#include <cstdint>
#include <typeinfo>
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace {
struct CoreRttiLocator { uint32_t signature, offset, constructionOffset, type, hierarchy, self; };
struct CoreRttiHierarchy { uint32_t signature, attributes, count, bases; };
struct CoreRttiBase { uint32_t type, contained; int32_t memberOffset, vbptrOffset, virtualOffset; uint32_t attributes, hierarchy; };
static_assert(sizeof(CoreRttiLocator)==24 && sizeof(CoreRttiHierarchy)==16 && sizeof(CoreRttiBase)==28,"MSVC RTTI records");
uint32_t CoreRva(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)-reinterpret_cast<uintptr_t>(&__ImageBase)); }
template<class T> struct CoreBase { using type=CObject; };
template<> struct CoreBase<CObject> { using type=void; };
#define CORE_BASE(T,B) template<> struct CoreBase<T> { using type=B; };
CORE_BASE(CStdioFile,CFile)
CORE_BASE(CInternetFile,CStdioFile)
CORE_BASE(CHttpFile,CInternetFile)
CORE_BASE(CGopherFile,CInternetFile)
CORE_BASE(CSocketFile,CFile)
CORE_BASE(CHttpConnection,CInternetConnection)
CORE_BASE(CFtpConnection,CInternetConnection)
CORE_BASE(CGopherConnection,CInternetConnection)
CORE_BASE(CFtpFileFind,CFileFind)
CORE_BASE(CGopherFileFind,CFileFind)
CORE_BASE(CSocket,CAsyncSocket)
CORE_BASE(CEvent,CSyncObject)
CORE_BASE(CMutex,CSyncObject)
CORE_BASE(CSemaphore,CSyncObject)
CORE_BASE(CCriticalSection,CSyncObject)
#undef CORE_BASE
template<class T> constexpr unsigned CoreDepth=1+CoreDepth<typename CoreBase<T>::type>;
template<> constexpr unsigned CoreDepth<void> = 0;
template<class T> struct CoreRtti {
    CoreRttiLocator locator;
    CoreRttiHierarchy hierarchy;
    CoreRttiBase base;
    std::array<uint32_t,CoreDepth<T>> bases;
    CoreRtti() {
        constexpr auto depth=CoreDepth<T>;
        hierarchy={0,0,depth,CoreRva(bases.data())};
        base={CoreRva(&typeid(T)),depth-1,0,-1,0,0x40,CoreRva(&hierarchy)};
        bases[0]=CoreRva(&base);
        if constexpr (depth>1) {
            auto& parent=CoreRtti<typename CoreBase<T>::type>::Get();
            for (unsigned i=1;i<depth;++i) bases[i]=parent.bases[i-1];
        }
        locator={1,0,0,CoreRva(&typeid(T)),CoreRva(&hierarchy),CoreRva(&locator)};
    }
    static CoreRtti& Get() { static CoreRtti records; return records; }
};
template<class T, size_t N> struct CoreVftable {
    const CoreRttiLocator* locator;
    void* slots[N];
};
// Retail vector iterator (0x2b7840) destroys from the end. Scalar flag 4
// selects the no-op deallocator at 0x27d0; flag 1 otherwise frees the object.
template<class T, bool Vector> void* CoreDeletingDestructor(void* object,unsigned flags,void (MS_ABI *destroy)(void*)) {
    if constexpr (Vector) {
        if (flags&2) {
            auto* cookie=static_cast<size_t*>(object)-1;
            size_t remaining=*cookie;
            auto destroyRest=[&]() { while (remaining) destroy(static_cast<char*>(object)+--remaining*sizeof(T)); };
            try { destroyRest(); }
            catch (...) { [&]() noexcept { destroyRest(); }(); throw; }
            if (flags&1) free(cookie);
            return cookie;
        }
    }
    destroy(object);
    if ((flags&1) && !(flags&4)) free(object);
    return object;
}
}

// Retail vftable of CGopherConnection: mfc140u RVA 0x32a500, 6 slots.
extern "C" void impl__Close_CInternetConnection__UEAAXXZ();
extern "C" void impl__GetRuntimeClass_CGopherConnection__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CGopherConnection__UEAA_XZ(void*);
static void* MS_ABI CGopherConnection_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CGopherConnection,false>(p,flags,impl___1CGopherConnection__UEAA_XZ); } // retail 0x22fd30
void* const* OpenMFC_RetailVft_CGopherConnection() {
    static const CoreVftable<CGopherConnection,6> table = { &CoreRtti<CGopherConnection>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CGopherConnection__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231ca0
    (void*)&CGopherConnection_DeletingDtor,   // 1 +0x8 CGopherConnection::~CGopherConnection() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Close_CInternetConnection__UEAAXXZ,   // 5 +0x28 0x22f4e0
    } };
    return table.slots;
}

// Retail vftable of CSocket: mfc140u RVA 0x3316a8, 20 slots.
extern "C" void impl__Accept_CSocket__UEAAHAEAVCAsyncSocket__PEAUsockaddr__PEAH_Z();
extern "C" void impl__Close_CSocket__UEAAXXZ();
extern "C" void impl__ConnectHelper_CSocket__MEAAHPEBUsockaddr__H_Z();
extern "C" void impl__GetRuntimeClass_CSocket__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnAccept_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnClose_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnConnect_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnMessagePending_CSocket__MEAAHXZ();
extern "C" void impl__OnOutOfBandData_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnReceive_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnSend_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__PumpMessages_CSocket__MEAAHI_Z();
extern "C" void impl__ReceiveFromHelper_CSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z();
extern "C" void impl__Receive_CSocket__UEAAHPEAXHH_Z();
extern "C" void impl__SendToHelper_CSocket__MEAAHPEBXHPEBUsockaddr__HH_Z();
extern "C" void impl__Send_CSocket__UEAAHPEBXHH_Z();
extern "C" void MS_ABI impl___1CSocket__UEAA_XZ(void*);
static void* MS_ABI CSocket_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CSocket,true>(p,flags,impl___1CSocket__UEAA_XZ); } // retail 0x2b2850
void* const* OpenMFC_RetailVft_CSocket() {
    static const CoreVftable<CSocket,20> table = { &CoreRtti<CSocket>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CSocket__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x272fb0
    (void*)&CSocket_DeletingDtor,   // 1 +0x8 CSocket::~CSocket() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Accept_CSocket__UEAAHAEAVCAsyncSocket__PEAUsockaddr__PEAH_Z,   // 5 +0x28 0x272670
    (void*)&impl__Close_CSocket__UEAAXXZ,   // 6 +0x30 0x2726f0
    (void*)&impl__Receive_CSocket__UEAAHPEAXHH_Z,   // 7 +0x38 0x272740
    (void*)&impl__Send_CSocket__UEAAHPEBXHH_Z,   // 8 +0x40 0x2727c0
    (void*)&impl__OnReceive_CAsyncSocket__MEAAXH_Z,   // 9 +0x48 0x27d0
    (void*)&impl__OnSend_CAsyncSocket__MEAAXH_Z,   // 10 +0x50 0x27d0
    (void*)&impl__OnOutOfBandData_CAsyncSocket__MEAAXH_Z,   // 11 +0x58 0x27d0
    (void*)&impl__OnAccept_CAsyncSocket__MEAAXH_Z,   // 12 +0x60 0x27d0
    (void*)&impl__OnConnect_CAsyncSocket__MEAAXH_Z,   // 13 +0x68 0x27d0
    (void*)&impl__OnClose_CAsyncSocket__MEAAXH_Z,   // 14 +0x70 0x27d0
    (void*)&impl__ConnectHelper_CSocket__MEAAHPEBUsockaddr__H_Z,   // 15 +0x78 0x2728a0
    (void*)&impl__ReceiveFromHelper_CSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z,   // 16 +0x80 0x272930
    (void*)&impl__SendToHelper_CSocket__MEAAHPEBXHPEBUsockaddr__HH_Z,   // 17 +0x88 0x2729d0
    (void*)&impl__OnMessagePending_CSocket__MEAAHXZ,   // 18 +0x90 0x2725c0
    (void*)&impl__PumpMessages_CSocket__MEAAHI_Z,   // 19 +0x98 0x272b40
    } };
    return table.slots;
}

// Retail vftable of CFileFind: mfc140u RVA 0x329a90, 21 slots.
extern "C" void impl__CloseContext_CFileFind__MEAAXXZ();
extern "C" void impl__FindFile_CFileFind__UEAAHPEB_WK_Z();
extern "C" void impl__FindNextFileW_CFileFind__UEAAHXZ();
extern "C" void impl__GetCreationTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetCreationTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetFileName_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileURL_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLastAccessTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastAccessTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetLastWriteTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastWriteTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetRoot_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetRuntimeClass_CFileFind__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsDots_CFileFind__UEBAHXZ();
extern "C" void impl__MatchesMask_CFileFind__UEBAHK_Z();
extern "C" void MS_ABI impl___1CFileFind__UEAA_XZ(void*);
static void* MS_ABI CFileFind_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CFileFind,true>(p,flags,impl___1CFileFind__UEAA_XZ); } // retail 0x2b0fc0
void* const* OpenMFC_RetailVft_CFileFind() {
    static const CoreVftable<CFileFind,21> table = { &CoreRtti<CFileFind>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CFileFind__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x229ca0
    (void*)&CFileFind_DeletingDtor,   // 1 +0x8 CFileFind::~CFileFind() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetFileName_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 5 +0x28 0x229c00
    (void*)&impl__GetFilePath_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x229a00
    (void*)&impl__GetFileTitle_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x229ad0
    (void*)&impl__GetFileURL_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x229940
    (void*)&impl__GetRoot_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 9 +0x48 0x2299d0
    (void*)&impl__GetLastWriteTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 10 +0x50 0x229740
    (void*)&impl__GetLastWriteTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 11 +0x58 0x229660
    (void*)&impl__GetLastAccessTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 12 +0x60 0x2296a0
    (void*)&impl__GetLastAccessTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 13 +0x68 0x229640
    (void*)&impl__GetCreationTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 14 +0x70 0x2297e0
    (void*)&impl__GetCreationTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 15 +0x78 0x229680
    (void*)&impl__MatchesMask_CFileFind__UEBAHK_Z,   // 16 +0x80 0x229620
    (void*)&impl__IsDots_CFileFind__UEBAHXZ,   // 17 +0x88 0x229880
    (void*)&impl__FindFile_CFileFind__UEAAHPEB_WK_Z,   // 18 +0x90 0x229340
    (void*)&impl__FindNextFileW_CFileFind__UEAAHXZ,   // 19 +0x98 0x2298f0
    (void*)&impl__CloseContext_CFileFind__MEAAXXZ,   // 20 +0xa0 0x229330
    } };
    return table.slots;
}

// Retail vftable of CMutex: mfc140u RVA 0x32ab48, 8 slots.
extern "C" void impl__GetRuntimeClass_CMutex__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Lock_CSyncObject__UEAAHK_Z();
extern "C" void impl__Unlock_CMutex__UEAAHXZ();
extern "C" void MS_ABI impl___1CMutex__UEAA_XZ(void*);
static void* MS_ABI CMutex_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMutex,true>(p,flags,impl___1CMutex__UEAA_XZ); } // retail 0x2b1da0
void* const* OpenMFC_RetailVft_CMutex() {
    static const CoreVftable<CMutex,8> table = { &CoreRtti<CMutex>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMutex__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x234cc0
    (void*)&CMutex_DeletingDtor,   // 1 +0x8 CMutex::~CMutex() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Lock_CSyncObject__UEAAHK_Z,   // 5 +0x28 0x234770
    (void*)&RetailCoreUnlockCount,   // 6 +0x30 UNRESOLVED RVA 0x3a60 BOOL CSyncObject::Unlock(LONG, LPLONG)
    (void*)&impl__Unlock_CMutex__UEAAHXZ,   // 7 +0x38 0x234880
    } };
    return table.slots;
}

// Retail CCriticalSection table: afxmt.h slot order (constructor is inline).
extern "C" void impl__GetRuntimeClass_CCriticalSection__UEBAPEAUCRuntimeClass__XZ();
static void MS_ABI RetailCriticalDestroy(void* p) { static_cast<CCriticalSection*>(p)->CCriticalSection::~CCriticalSection(); }
static void* MS_ABI CCriticalSection_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CCriticalSection,true>(p,flags,RetailCriticalDestroy); } // retail 0x2b1ee0
static BOOL MS_ABI RetailCriticalLock(CCriticalSection* p, DWORD timeout) { return p->CCriticalSection::Lock(timeout); }
static BOOL MS_ABI RetailCriticalUnlock(CCriticalSection* p) { return p->CCriticalSection::Unlock(); }
void* const* OpenMFC_RetailVft_CCriticalSection() {
    static const CoreVftable<CCriticalSection,8> table = { &CoreRtti<CCriticalSection>::Get().locator, {
(void*)&impl__GetRuntimeClass_CCriticalSection__UEBAPEAUCRuntimeClass__XZ,
(void*)&CCriticalSection_DeletingDtor, (void*)&RetailCoreNoop, (void*)&RetailCoreNoop,
(void*)&RetailCoreNoop, (void*)&RetailCriticalLock, (void*)&RetailCoreUnlockCount,
(void*)&RetailCriticalUnlock
    } };
    return table.slots;
}

// Retail vftable of CMapPtrToWord: mfc140u RVA 0x32a848, 5 slots.
extern "C" void impl__GetRuntimeClass_CMapPtrToWord__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CMapPtrToWord__UEAA_XZ(void*);
static void* MS_ABI CMapPtrToWord_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMapPtrToWord,true>(p,flags,impl___1CMapPtrToWord__UEAA_XZ); } // retail 0x2afed0
void* const* OpenMFC_RetailVft_CMapPtrToWord() {
    static const CoreVftable<CMapPtrToWord,5> table = { &CoreRtti<CMapPtrToWord>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMapPtrToWord__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x233290
    (void*)&CMapPtrToWord_DeletingDtor,   // 1 +0x8 CMapPtrToWord::~CMapPtrToWord() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CStringList: mfc140u RVA 0x32a788, 5 slots.
extern "C" void impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Serialize_CStringList__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1CStringList__UEAA_XZ(void*);
static void* MS_ABI CStringList_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CStringList,true>(p,flags,impl___1CStringList__UEAA_XZ); } // retail 0x2b0cc0
void* const* OpenMFC_RetailVft_CStringList() {
    static const CoreVftable<CStringList,5> table = { &CoreRtti<CStringList>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x232b60
    (void*)&CStringList_DeletingDtor,   // 1 +0x8 CStringList::~CStringList() [vector deleting]
    (void*)&impl__Serialize_CStringList__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x232a40
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CStringArray: mfc140u RVA 0x3211f0, 5 slots.
extern "C" void impl__GetRuntimeClass_CStringArray__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Serialize_CStringArray__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1CStringArray__UEAA_XZ(void*);
static void* MS_ABI CStringArray_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CStringArray,true>(p,flags,impl___1CStringArray__UEAA_XZ); } // retail 0x2b0c30
void* const* OpenMFC_RetailVft_CStringArray() {
    static const CoreVftable<CStringArray,5> table = { &CoreRtti<CStringArray>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CStringArray__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x1d55c0
    (void*)&CStringArray_DeletingDtor,   // 1 +0x8 CStringArray::~CStringArray() [vector deleting]
    (void*)&impl__Serialize_CStringArray__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x1d54e0
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CHttpConnection: mfc140u RVA 0x32a498, 6 slots.
extern "C" void impl__Close_CInternetConnection__UEAAXXZ();
extern "C" void impl__GetRuntimeClass_CHttpConnection__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CHttpConnection__UEAA_XZ(void*);
static void* MS_ABI CHttpConnection_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CHttpConnection,false>(p,flags,impl___1CHttpConnection__UEAA_XZ); } // retail 0x2302a0
void* const* OpenMFC_RetailVft_CHttpConnection() {
    static const CoreVftable<CHttpConnection,6> table = { &CoreRtti<CHttpConnection>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CHttpConnection__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c90
    (void*)&CHttpConnection_DeletingDtor,   // 1 +0x8 CHttpConnection::~CHttpConnection() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Close_CInternetConnection__UEAAXXZ,   // 5 +0x28 0x22f4e0
    } };
    return table.slots;
}

// Retail vftable of CFtpConnection: mfc140u RVA 0x32a538, 6 slots.
extern "C" void impl__Close_CInternetConnection__UEAAXXZ();
extern "C" void impl__GetRuntimeClass_CFtpConnection__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CFtpConnection__UEAA_XZ(void*);
static void* MS_ABI CFtpConnection_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CFtpConnection,false>(p,flags,impl___1CFtpConnection__UEAA_XZ); } // retail 0x22f5a0
void* const* OpenMFC_RetailVft_CFtpConnection() {
    static const CoreVftable<CFtpConnection,6> table = { &CoreRtti<CFtpConnection>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CFtpConnection__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c80
    (void*)&CFtpConnection_DeletingDtor,   // 1 +0x8 CFtpConnection::~CFtpConnection() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Close_CInternetConnection__UEAAXXZ,   // 5 +0x28 0x22f4e0
    } };
    return table.slots;
}

// Retail vftable of CGopherFile: mfc140u RVA 0x32a2d0, 27 slots.
extern "C" void impl__Abort_CInternetFile__UEAAXXZ();
extern "C" void impl__Close_CInternetFile__UEAAXXZ();
extern "C" void impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ();
extern "C" void impl__Flush_CInternetFile__UEAAXXZ();
extern "C" void impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z();
extern "C" void impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLength_CInternetFile__UEBA_KXZ();
extern "C" void impl__GetPosition_CStdioFile__UEBA_KXZ();
extern "C" void impl__GetRuntimeClass_CGopherFile__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z();
extern "C" void impl__Read_CInternetFile__UEAAIPEAXI_Z();
extern "C" void impl__Seek_CInternetFile__UEAA_K_JI_Z();
extern "C" void impl__SetLength_CInternetFile__UEAAX_K_Z();
extern "C" void impl__UnlockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__WriteString_CGopherFile__UEAAXPEB_W_Z();
extern "C" void impl__Write_CGopherFile__UEAAXPEBXI_Z();
extern "C" void MS_ABI impl___1CGopherFile__UEAA_XZ(void*);
static void* MS_ABI CGopherFile_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CGopherFile,false>(p,flags,impl___1CGopherFile__UEAA_XZ); } // retail 0x230ea0
void* const* OpenMFC_RetailVft_CGopherFile() {
    static const CoreVftable<CGopherFile,27> table = { &CoreRtti<CGopherFile>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CGopherFile__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c50
    (void*)&CGopherFile_DeletingDtor,   // 1 +0x8 CGopherFile::~CGopherFile() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetPosition_CStdioFile__UEBA_KXZ,   // 5 +0x28 0x22caf0
    (void*)&impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b660
    (void*)&impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b760
    (void*)&impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b860
    (void*)&RetailCoreSetFilePath,   // 9 +0x48 UNRESOLVED RVA 0x21e530 void CFile::SetFilePath(LPCTSTR)
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z,   // 10 +0x50 0x227c30
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z,   // 11 +0x58 0x22c460
    (void*)&impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ,   // 12 +0x60 0x22b370
    (void*)&impl__Seek_CInternetFile__UEAA_K_JI_Z,   // 13 +0x68 0x22e950
    (void*)&impl__SetLength_CInternetFile__UEAAX_K_Z,   // 14 +0x70 0x22b370
    (void*)&impl__GetLength_CInternetFile__UEBA_KXZ,   // 15 +0x78 0x22f330
    (void*)&impl__Read_CInternetFile__UEAAIPEAXI_Z,   // 16 +0x80 0x22ebc0
    (void*)&impl__Write_CGopherFile__UEAAXPEBXI_Z,   // 17 +0x88 0x22b370
    (void*)&impl__LockRange_CInternetFile__UEAAX_K0_Z,   // 18 +0x90 0x22b370
    (void*)&impl__UnlockRange_CInternetFile__UEAAX_K0_Z,   // 19 +0x98 0x22b370
    (void*)&impl__Abort_CInternetFile__UEAAXXZ,   // 20 +0xa0 0x22ea80
    (void*)&impl__Flush_CInternetFile__UEAAXXZ,   // 21 +0xa8 0x22eab0
    (void*)&impl__Close_CInternetFile__UEAAXXZ,   // 22 +0xb0 0x22eb10
    (void*)&impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z,   // 23 +0xb8 0x71e0
    (void*)&impl__WriteString_CGopherFile__UEAAXPEB_W_Z,   // 24 +0xc0 0x22b370
    (void*)&impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 25 +0xc8 0x22f1a0
    (void*)&impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z,   // 26 +0xd0 0x22f070
    } };
    return table.slots;
}

// Retail vftable of CMapWordToPtr: mfc140u RVA 0x32a968, 5 slots.
extern "C" void impl__GetRuntimeClass_CMapWordToPtr__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CMapWordToPtr__UEAA_XZ(void*);
static void* MS_ABI CMapWordToPtr_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMapWordToPtr,true>(p,flags,impl___1CMapWordToPtr__UEAA_XZ); } // retail 0x2b01c0
void* const* OpenMFC_RetailVft_CMapWordToPtr() {
    static const CoreVftable<CMapWordToPtr,5> table = { &CoreRtti<CMapWordToPtr>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMapWordToPtr__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x2346c0
    (void*)&CMapWordToPtr_DeletingDtor,   // 1 +0x8 CMapWordToPtr::~CMapWordToPtr() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CInternetConnection: mfc140u RVA 0x32a570, 6 slots.
extern "C" void impl__Close_CInternetConnection__UEAAXXZ();
extern "C" void impl__GetRuntimeClass_CInternetConnection__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CInternetConnection__UEAA_XZ(void*);
static void* MS_ABI CInternetConnection_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CInternetConnection,false>(p,flags,impl___1CInternetConnection__UEAA_XZ); } // retail 0x22f3e0
void* const* OpenMFC_RetailVft_CInternetConnection() {
    static const CoreVftable<CInternetConnection,6> table = { &CoreRtti<CInternetConnection>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CInternetConnection__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c70
    (void*)&CInternetConnection_DeletingDtor,   // 1 +0x8 CInternetConnection::~CInternetConnection() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Close_CInternetConnection__UEAAXXZ,   // 5 +0x28 0x22f4e0
    } };
    return table.slots;
}

// Retail vftable of CMapStringToPtr: mfc140u RVA 0x32a8d8, 5 slots.
extern "C" void impl__GetRuntimeClass_CMapStringToPtr__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CMapStringToPtr__UEAA_XZ(void*);
static void* MS_ABI CMapStringToPtr_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMapStringToPtr,true>(p,flags,impl___1CMapStringToPtr__UEAA_XZ); } // retail 0x2b0000
void* const* OpenMFC_RetailVft_CMapStringToPtr() {
    static const CoreVftable<CMapStringToPtr,5> table = { &CoreRtti<CMapStringToPtr>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMapStringToPtr__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x233a00
    (void*)&CMapStringToPtr_DeletingDtor,   // 1 +0x8 CMapStringToPtr::~CMapStringToPtr() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CMapStringToOb: mfc140u RVA 0x32a878, 5 slots.
extern "C" void impl__GetRuntimeClass_CMapStringToOb__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Serialize_CMapStringToOb__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1CMapStringToOb__UEAA_XZ(void*);
static void* MS_ABI CMapStringToOb_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMapStringToOb,true>(p,flags,impl___1CMapStringToOb__UEAA_XZ); } // retail 0x2aff60
void* const* OpenMFC_RetailVft_CMapStringToOb() {
    static const CoreVftable<CMapStringToOb,5> table = { &CoreRtti<CMapStringToOb>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMapStringToOb__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x233960
    (void*)&CMapStringToOb_DeletingDtor,   // 1 +0x8 CMapStringToOb::~CMapStringToOb() [vector deleting]
    (void*)&impl__Serialize_CMapStringToOb__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x233800
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CEvent: mfc140u RVA 0x32ab00, 8 slots.
extern "C" void impl__GetRuntimeClass_CEvent__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Lock_CSyncObject__UEAAHK_Z();
extern "C" void impl__Unlock_CEvent__UEAAHXZ();
extern "C" void MS_ABI impl___1CEvent__UEAA_XZ(void*);
static void* MS_ABI CEvent_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CEvent,true>(p,flags,impl___1CEvent__UEAA_XZ); } // retail 0x2b1e40
void* const* OpenMFC_RetailVft_CEvent() {
    static const CoreVftable<CEvent,8> table = { &CoreRtti<CEvent>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CEvent__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x234ca0
    (void*)&CEvent_DeletingDtor,   // 1 +0x8 CEvent::~CEvent() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Lock_CSyncObject__UEAAHK_Z,   // 5 +0x28 0x234770
    (void*)&impl__Unlock_CEvent__UEAAHXZ,   // 6 +0x30 0x3a60
    (void*)&impl__Unlock_CEvent__UEAAHXZ,   // 7 +0x38 0x3a60
    } };
    return table.slots;
}

// Retail vftable of CMapStringToString: mfc140u RVA 0x32a908, 5 slots.
extern "C" void impl__GetRuntimeClass_CMapStringToString__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Serialize_CMapStringToString__UEAAXAEAVCArchive___Z();
extern "C" void MS_ABI impl___1CMapStringToString__UEAA_XZ(void*);
static void* MS_ABI CMapStringToString_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CMapStringToString,true>(p,flags,impl___1CMapStringToString__UEAA_XZ); } // retail 0x2b00a0
void* const* OpenMFC_RetailVft_CMapStringToString() {
    static const CoreVftable<CMapStringToString,5> table = { &CoreRtti<CMapStringToString>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CMapStringToString__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x234100
    (void*)&CMapStringToString_DeletingDtor,   // 1 +0x8 CMapStringToString::~CMapStringToString() [vector deleting]
    (void*)&impl__Serialize_CMapStringToString__UEAAXAEAVCArchive___Z,   // 2 +0x10 0x233f30
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CInternetSession: mfc140u RVA 0x32a688, 7 slots.
extern "C" void impl__Close_CInternetSession__UEAAXXZ();
extern "C" void impl__GetRuntimeClass_CInternetSession__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnStatusCallback_CInternetSession__UEAAX_KKPEAXK_Z();
extern "C" void MS_ABI impl___1CInternetSession__UEAA_XZ(void*);
static void* MS_ABI CInternetSession_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CInternetSession,true>(p,flags,impl___1CInternetSession__UEAA_XZ); } // retail 0x2b1050
void* const* OpenMFC_RetailVft_CInternetSession() {
    static const CoreVftable<CInternetSession,7> table = { &CoreRtti<CInternetSession>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CInternetSession__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c60
    (void*)&CInternetSession_DeletingDtor,   // 1 +0x8 CInternetSession::~CInternetSession() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Close_CInternetSession__UEAAXXZ,   // 5 +0x28 0x22dc30
    (void*)&impl__OnStatusCallback_CInternetSession__UEAAX_KKPEAXK_Z,   // 6 +0x30 0x22e2a0
    } };
    return table.slots;
}

// Retail vftable of CFtpFileFind: mfc140u RVA 0x32a220, 21 slots.
extern "C" void impl__CloseContext_CFtpFileFind__MEAAXXZ();
extern "C" void impl__FindFile_CFtpFileFind__UEAAHPEB_WK_Z();
extern "C" void impl__FindNextFileW_CFtpFileFind__UEAAHXZ();
extern "C" void impl__GetCreationTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetCreationTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetFileName_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileURL_CFtpFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLastAccessTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastAccessTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetLastWriteTime_CFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastWriteTime_CFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetRoot_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetRuntimeClass_CFtpFileFind__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsDots_CFileFind__UEBAHXZ();
extern "C" void impl__MatchesMask_CFileFind__UEBAHK_Z();
extern "C" void MS_ABI impl___1CFtpFileFind__UEAA_XZ(void*);
static void* MS_ABI CFtpFileFind_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CFtpFileFind,false>(p,flags,impl___1CFtpFileFind__UEAA_XZ); } // retail 0x231000
void* const* OpenMFC_RetailVft_CFtpFileFind() {
    static const CoreVftable<CFtpFileFind,21> table = { &CoreRtti<CFtpFileFind>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CFtpFileFind__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231cb0
    (void*)&CFtpFileFind_DeletingDtor,   // 1 +0x8 CFtpFileFind::~CFtpFileFind() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetFileName_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 5 +0x28 0x229c00
    (void*)&impl__GetFilePath_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x229a00
    (void*)&impl__GetFileTitle_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x229ad0
    (void*)&impl__GetFileURL_CFtpFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x231360
    (void*)&impl__GetRoot_CFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 9 +0x48 0x2299d0
    (void*)&impl__GetLastWriteTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 10 +0x50 0x229740
    (void*)&impl__GetLastWriteTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 11 +0x58 0x229660
    (void*)&impl__GetLastAccessTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 12 +0x60 0x2296a0
    (void*)&impl__GetLastAccessTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 13 +0x68 0x229640
    (void*)&impl__GetCreationTime_CFileFind__UEBAHAEAVCTime_ATL___Z,   // 14 +0x70 0x2297e0
    (void*)&impl__GetCreationTime_CFileFind__UEBAHPEAU_FILETIME___Z,   // 15 +0x78 0x229680
    (void*)&impl__MatchesMask_CFileFind__UEBAHK_Z,   // 16 +0x80 0x229620
    (void*)&impl__IsDots_CFileFind__UEBAHXZ,   // 17 +0x88 0x229880
    (void*)&impl__FindFile_CFtpFileFind__UEAAHPEB_WK_Z,   // 18 +0x90 0x231080
    (void*)&impl__FindNextFileW_CFtpFileFind__UEAAHXZ,   // 19 +0x98 0x2312d0
    (void*)&impl__CloseContext_CFtpFileFind__MEAAXXZ,   // 20 +0xa0 0x231330
    } };
    return table.slots;
}

// Retail vftable of CSyncObject: mfc140u RVA 0x32aa28, 8 slots.
extern "C" void impl__GetRuntimeClass_CSyncObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Lock_CSyncObject__UEAAHK_Z();
extern "C" void MS_ABI impl___1CSyncObject__UEAA_XZ(void*);
static void* MS_ABI CSyncObject_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CSyncObject,false>(p,flags,impl___1CSyncObject__UEAA_XZ); } // retail 0x2346f0
void* const* OpenMFC_RetailVft_CSyncObject() {
    static const CoreVftable<CSyncObject,8> table = { &CoreRtti<CSyncObject>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CSyncObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x2347a0
    (void*)&CSyncObject_DeletingDtor,   // 1 +0x8 CSyncObject::~CSyncObject() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Lock_CSyncObject__UEAAHK_Z,   // 5 +0x28 0x234770
    (void*)&RetailCoreUnlockCount,   // 6 +0x30 UNRESOLVED RVA 0x3a60 BOOL CSyncObject::Unlock(LONG, LPLONG)
    (void*)&RetailCorePureUnlock,   // 7 +0x38 UNRESOLVED RVA 0x2b8170 BOOL CSyncObject::Unlock()
    } };
    return table.slots;
}

// Retail vftable of CHttpFile: mfc140u RVA 0x32a3b0, 28 slots.
extern "C" void impl__Abort_CInternetFile__UEAAXXZ();
extern "C" void impl__Close_CInternetFile__UEAAXXZ();
extern "C" void impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ();
extern "C" void impl__Flush_CInternetFile__UEAAXXZ();
extern "C" void impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z();
extern "C" void impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileURL_CHttpFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLength_CInternetFile__UEBA_KXZ();
extern "C" void impl__GetPosition_CStdioFile__UEBA_KXZ();
extern "C" void impl__GetRuntimeClass_CHttpFile__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z();
extern "C" void impl__Read_CInternetFile__UEAAIPEAXI_Z();
extern "C" void impl__Seek_CInternetFile__UEAA_K_JI_Z();
extern "C" void impl__SetLength_CInternetFile__UEAAX_K_Z();
extern "C" void impl__UnlockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__WriteString_CInternetFile__UEAAXPEB_W_Z();
extern "C" void impl__Write_CInternetFile__UEAAXPEBXI_Z();
extern "C" void MS_ABI impl___1CHttpFile__UEAA_XZ(void*);
static void* MS_ABI CHttpFile_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CHttpFile,false>(p,flags,impl___1CHttpFile__UEAA_XZ); } // retail 0x2307c0
void* const* OpenMFC_RetailVft_CHttpFile() {
    static const CoreVftable<CHttpFile,28> table = { &CoreRtti<CHttpFile>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CHttpFile__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c40
    (void*)&CHttpFile_DeletingDtor,   // 1 +0x8 CHttpFile::~CHttpFile() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetPosition_CStdioFile__UEBA_KXZ,   // 5 +0x28 0x22caf0
    (void*)&impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b660
    (void*)&impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b760
    (void*)&impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b860
    (void*)&RetailCoreSetFilePath,   // 9 +0x48 UNRESOLVED RVA 0x21e530 void CFile::SetFilePath(LPCTSTR)
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z,   // 10 +0x50 0x227c30
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z,   // 11 +0x58 0x22c460
    (void*)&impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ,   // 12 +0x60 0x22b370
    (void*)&impl__Seek_CInternetFile__UEAA_K_JI_Z,   // 13 +0x68 0x22e950
    (void*)&impl__SetLength_CInternetFile__UEAAX_K_Z,   // 14 +0x70 0x22b370
    (void*)&impl__GetLength_CInternetFile__UEBA_KXZ,   // 15 +0x78 0x22f330
    (void*)&impl__Read_CInternetFile__UEAAIPEAXI_Z,   // 16 +0x80 0x22ebc0
    (void*)&impl__Write_CInternetFile__UEAAXPEBXI_Z,   // 17 +0x88 0x22ee90
    (void*)&impl__LockRange_CInternetFile__UEAAX_K0_Z,   // 18 +0x90 0x22b370
    (void*)&impl__UnlockRange_CInternetFile__UEAAX_K0_Z,   // 19 +0x98 0x22b370
    (void*)&impl__Abort_CInternetFile__UEAAXXZ,   // 20 +0xa0 0x22ea80
    (void*)&impl__Flush_CInternetFile__UEAAXXZ,   // 21 +0xa8 0x22eab0
    (void*)&impl__Close_CInternetFile__UEAAXXZ,   // 22 +0xb0 0x22eb10
    (void*)&impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z,   // 23 +0xb8 0x71e0
    (void*)&impl__WriteString_CInternetFile__UEAAXPEB_W_Z,   // 24 +0xc0 0x22f000
    (void*)&impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 25 +0xc8 0x22f1a0
    (void*)&impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z,   // 26 +0xd0 0x22f070
    (void*)&impl__GetFileURL_CHttpFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 27 +0xd8 0x2309b0
    } };
    return table.slots;
}

// Retail vftable of CSocketFile: mfc140u RVA 0x331750, 24 slots.
extern "C" void impl__Abort_CSocketFile__UEAAXXZ();
extern "C" void impl__Close_CSocketFile__UEAAXXZ();
extern "C" void impl__Duplicate_CSocketFile__UEBAPEAVCFile__XZ();
extern "C" void impl__Flush_CSocketFile__UEAAXXZ();
extern "C" void impl__GetBufferPtr_CSocketFile__UEAAIIIPEAPEAX0_Z();
extern "C" void impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLength_CSocketFile__UEBA_KXZ();
extern "C" void impl__GetPosition_CSocketFile__UEBA_KXZ();
extern "C" void impl__GetRuntimeClass_CSocketFile__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LockRange_CSocketFile__UEAAX_K0_Z();
extern "C" void impl__Open_CFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z();
extern "C" void impl__Open_CSocketFile__UEAAHPEB_WIPEAVCFileException___Z();
extern "C" void impl__Read_CSocketFile__UEAAIPEAXI_Z();
extern "C" void impl__Seek_CSocketFile__UEAA_K_JI_Z();
extern "C" void impl__SetLength_CSocketFile__UEAAX_K_Z();
extern "C" void impl__UnlockRange_CSocketFile__UEAAX_K0_Z();
extern "C" void impl__Write_CSocketFile__UEAAXPEBXI_Z();
extern "C" void MS_ABI impl___1CSocketFile__UEAA_XZ(void*);
static void* MS_ABI CSocketFile_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CSocketFile,false>(p,flags,impl___1CSocketFile__UEAA_XZ); } // retail 0x272dc0
void* const* OpenMFC_RetailVft_CSocketFile() {
    static const CoreVftable<CSocketFile,24> table = { &CoreRtti<CSocketFile>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CSocketFile__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x272fc0
    (void*)&CSocketFile_DeletingDtor,   // 1 +0x8 CSocketFile::~CSocketFile() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetPosition_CSocketFile__UEBA_KXZ,   // 5 +0x28 0x22b370
    (void*)&impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b660
    (void*)&impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b760
    (void*)&impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b860
    (void*)&RetailCoreSetFilePath,   // 9 +0x48 UNRESOLVED RVA 0x21e530 void CFile::SetFilePath(LPCTSTR)
    (void*)&impl__Open_CFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z,   // 10 +0x50 0x227c30
    (void*)&impl__Open_CSocketFile__UEAAHPEB_WIPEAVCFileException___Z,   // 11 +0x58 0x22b370
    (void*)&impl__Duplicate_CSocketFile__UEBAPEAVCFile__XZ,   // 12 +0x60 0x22b370
    (void*)&impl__Seek_CSocketFile__UEAA_K_JI_Z,   // 13 +0x68 0x71e0
    (void*)&impl__SetLength_CSocketFile__UEAAX_K_Z,   // 14 +0x70 0x22b370
    (void*)&impl__GetLength_CSocketFile__UEBA_KXZ,   // 15 +0x78 0x22b370
    (void*)&impl__Read_CSocketFile__UEAAIPEAXI_Z,   // 16 +0x80 0x272e20
    (void*)&impl__Write_CSocketFile__UEAAXPEBXI_Z,   // 17 +0x88 0x272ed0
    (void*)&impl__LockRange_CSocketFile__UEAAX_K0_Z,   // 18 +0x90 0x22b370
    (void*)&impl__UnlockRange_CSocketFile__UEAAX_K0_Z,   // 19 +0x98 0x22b370
    (void*)&impl__Abort_CSocketFile__UEAAXXZ,   // 20 +0xa0 0x22b370
    (void*)&impl__Flush_CSocketFile__UEAAXXZ,   // 21 +0xa8 0x27d0
    (void*)&impl__Close_CSocketFile__UEAAXXZ,   // 22 +0xb0 0x242b10
    (void*)&impl__GetBufferPtr_CSocketFile__UEAAIIIPEAPEAX0_Z,   // 23 +0xb8 0xf3790
    } };
    return table.slots;
}

// Retail vftable of CSemaphore: mfc140u RVA 0x32ab90, 8 slots.
extern "C" void impl__GetRuntimeClass_CSemaphore__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__Lock_CSyncObject__UEAAHK_Z();
extern "C" void impl__Unlock_CSemaphore__UEAAHJPEAJ_Z();
extern "C" void MS_ABI impl___1CSemaphore__UEAA_XZ(void*);
static void* MS_ABI CSemaphore_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CSemaphore,true>(p,flags,impl___1CSemaphore__UEAA_XZ); } // retail 0x2b1d00
void* const* OpenMFC_RetailVft_CSemaphore() {
    static const CoreVftable<CSemaphore,8> table = { &CoreRtti<CSemaphore>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CSemaphore__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x234cb0
    (void*)&CSemaphore_DeletingDtor,   // 1 +0x8 CSemaphore::~CSemaphore() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Lock_CSyncObject__UEAAHK_Z,   // 5 +0x28 0x234770
    (void*)&impl__Unlock_CSemaphore__UEAAHJPEAJ_Z,   // 6 +0x30 0x234820
    (void*)&RetailCoreSemaphoreUnlock,   // 7 +0x38 UNRESOLVED RVA 0x234cd0 BOOL CSemaphore::Unlock()
    } };
    return table.slots;
}

// Retail vftable of CInternetFile: mfc140u RVA 0x32a5a8, 27 slots.
extern "C" void impl__Abort_CInternetFile__UEAAXXZ();
extern "C" void impl__Close_CInternetFile__UEAAXXZ();
extern "C" void impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ();
extern "C" void impl__Flush_CInternetFile__UEAAXXZ();
extern "C" void impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z();
extern "C" void impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLength_CInternetFile__UEBA_KXZ();
extern "C" void impl__GetPosition_CStdioFile__UEBA_KXZ();
extern "C" void impl__GetRuntimeClass_CInternetFile__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__LockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z();
extern "C" void impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z();
extern "C" void impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z();
extern "C" void impl__Read_CInternetFile__UEAAIPEAXI_Z();
extern "C" void impl__Seek_CInternetFile__UEAA_K_JI_Z();
extern "C" void impl__SetLength_CInternetFile__UEAAX_K_Z();
extern "C" void impl__UnlockRange_CInternetFile__UEAAX_K0_Z();
extern "C" void impl__WriteString_CInternetFile__UEAAXPEB_W_Z();
extern "C" void impl__Write_CInternetFile__UEAAXPEBXI_Z();
extern "C" void MS_ABI impl___1CInternetFile__UEAA_XZ(void*);
static void* MS_ABI CInternetFile_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CInternetFile,false>(p,flags,impl___1CInternetFile__UEAA_XZ); } // retail 0x22e560
void* const* OpenMFC_RetailVft_CInternetFile() {
    static const CoreVftable<CInternetFile,27> table = { &CoreRtti<CInternetFile>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CInternetFile__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231c30
    (void*)&CInternetFile_DeletingDtor,   // 1 +0x8 CInternetFile::~CInternetFile() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetPosition_CStdioFile__UEBA_KXZ,   // 5 +0x28 0x22caf0
    (void*)&impl__GetFileName_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b660
    (void*)&impl__GetFileTitle_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b760
    (void*)&impl__GetFilePath_CFile__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b860
    (void*)&RetailCoreSetFilePath,   // 9 +0x48 UNRESOLVED RVA 0x21e530 void CFile::SetFilePath(LPCTSTR)
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCAtlTransactionManager_ATL__PEAVCFileException___Z,   // 10 +0x50 0x227c30
    (void*)&impl__Open_CStdioFile__UEAAHPEB_WIPEAVCFileException___Z,   // 11 +0x58 0x22c460
    (void*)&impl__Duplicate_CInternetFile__UEBAPEAVCFile__XZ,   // 12 +0x60 0x22b370
    (void*)&impl__Seek_CInternetFile__UEAA_K_JI_Z,   // 13 +0x68 0x22e950
    (void*)&impl__SetLength_CInternetFile__UEAAX_K_Z,   // 14 +0x70 0x22b370
    (void*)&impl__GetLength_CInternetFile__UEBA_KXZ,   // 15 +0x78 0x22f330
    (void*)&impl__Read_CInternetFile__UEAAIPEAXI_Z,   // 16 +0x80 0x22ebc0
    (void*)&impl__Write_CInternetFile__UEAAXPEBXI_Z,   // 17 +0x88 0x22ee90
    (void*)&impl__LockRange_CInternetFile__UEAAX_K0_Z,   // 18 +0x90 0x22b370
    (void*)&impl__UnlockRange_CInternetFile__UEAAX_K0_Z,   // 19 +0x98 0x22b370
    (void*)&impl__Abort_CInternetFile__UEAAXXZ,   // 20 +0xa0 0x22ea80
    (void*)&impl__Flush_CInternetFile__UEAAXXZ,   // 21 +0xa8 0x22eab0
    (void*)&impl__Close_CInternetFile__UEAAXXZ,   // 22 +0xb0 0x22eb10
    (void*)&impl__GetBufferPtr_CFile__UEAAIIIPEAPEAX0_Z,   // 23 +0xb8 0x71e0
    (void*)&impl__WriteString_CInternetFile__UEAAXPEB_W_Z,   // 24 +0xc0 0x22f000
    (void*)&impl__ReadString_CInternetFile__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z,   // 25 +0xc8 0x22f1a0
    (void*)&impl__ReadString_CInternetFile__UEAAPEA_WPEA_WI_Z,   // 26 +0xd0 0x22f070
    } };
    return table.slots;
}

// Retail vftable of CGopherLocator: mfc140u RVA 0x32a4d0, 5 slots.
extern "C" void impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl___1CGopherLocator__UEAA_XZ(void*);
static void* MS_ABI CGopherLocator_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CGopherLocator,false>(p,flags,impl___1CGopherLocator__UEAA_XZ); } // retail 0x231cd0
void* const* OpenMFC_RetailVft_CGopherLocator() {
    static const CoreVftable<CGopherLocator,5> table = { &CoreRtti<CGopherLocator>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CObject__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x37a0
    (void*)&CGopherLocator_DeletingDtor,   // 1 +0x8 CGopherLocator::~CGopherLocator() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    } };
    return table.slots;
}

// Retail vftable of CAsyncSocket: mfc140u RVA 0x331818, 18 slots.
extern "C" void impl__Accept_CAsyncSocket__UEAAHAEAV1_PEAUsockaddr__PEAH_Z();
extern "C" void impl__Close_CAsyncSocket__UEAAXXZ();
extern "C" void impl__ConnectHelper_CAsyncSocket__MEAAHPEBUsockaddr__H_Z();
extern "C" void impl__GetRuntimeClass_CAsyncSocket__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__OnAccept_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnClose_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnConnect_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnOutOfBandData_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnReceive_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__OnSend_CAsyncSocket__MEAAXH_Z();
extern "C" void impl__ReceiveFromHelper_CAsyncSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z();
extern "C" void impl__Receive_CAsyncSocket__UEAAHPEAXHH_Z();
extern "C" void impl__SendToHelper_CAsyncSocket__MEAAHPEBXHPEBUsockaddr__HH_Z();
extern "C" void impl__Send_CAsyncSocket__UEAAHPEBXHH_Z();
extern "C" void MS_ABI impl___1CAsyncSocket__UEAA_XZ(void*);
static void* MS_ABI CAsyncSocket_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CAsyncSocket,true>(p,flags,impl___1CAsyncSocket__UEAA_XZ); } // retail 0x2b27c0
void* const* OpenMFC_RetailVft_CAsyncSocket() {
    static const CoreVftable<CAsyncSocket,18> table = { &CoreRtti<CAsyncSocket>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CAsyncSocket__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x272fa0
    (void*)&CAsyncSocket_DeletingDtor,   // 1 +0x8 CAsyncSocket::~CAsyncSocket() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__Accept_CAsyncSocket__UEAAHAEAV1_PEAUsockaddr__PEAH_Z,   // 5 +0x28 0x271790
    (void*)&impl__Close_CAsyncSocket__UEAAXXZ,   // 6 +0x30 0x271a20
    (void*)&impl__Receive_CAsyncSocket__UEAAHPEAXHH_Z,   // 7 +0x38 0x271c40
    (void*)&impl__Send_CAsyncSocket__UEAAHPEBXHH_Z,   // 8 +0x40 0x271d20
    (void*)&impl__OnReceive_CAsyncSocket__MEAAXH_Z,   // 9 +0x48 0x27d0
    (void*)&impl__OnSend_CAsyncSocket__MEAAXH_Z,   // 10 +0x50 0x27d0
    (void*)&impl__OnOutOfBandData_CAsyncSocket__MEAAXH_Z,   // 11 +0x58 0x27d0
    (void*)&impl__OnAccept_CAsyncSocket__MEAAXH_Z,   // 12 +0x60 0x27d0
    (void*)&impl__OnConnect_CAsyncSocket__MEAAXH_Z,   // 13 +0x68 0x27d0
    (void*)&impl__OnClose_CAsyncSocket__MEAAXH_Z,   // 14 +0x70 0x27d0
    (void*)&impl__ConnectHelper_CAsyncSocket__MEAAHPEBUsockaddr__H_Z,   // 15 +0x78 0x272550
    (void*)&impl__ReceiveFromHelper_CAsyncSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z,   // 16 +0x80 0x2724f0
    (void*)&impl__SendToHelper_CAsyncSocket__MEAAHPEBXHPEBUsockaddr__HH_Z,   // 17 +0x88 0x272520
    } };
    return table.slots;
}

// Retail vftable of CGopherFileFind: mfc140u RVA 0x32a160, 23 slots.
extern "C" void impl__CloseContext_CGopherFileFind__MEAAXXZ();
extern "C" void impl__FindFile_CGopherFileFind__UEAAHAEAVCGopherLocator__PEB_WK_Z();
extern "C" void impl__FindFile_CGopherFileFind__UEAAHPEB_WK_Z();
extern "C" void impl__FindNextFileW_CGopherFileFind__UEAAHXZ();
extern "C" void impl__GetCreationTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetCreationTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetFileName_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFilePath_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileTitle_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetFileURL_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetLastAccessTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastAccessTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetLastWriteTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z();
extern "C" void impl__GetLastWriteTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z();
extern "C" void impl__GetLength_CGopherFileFind__UEBA_KXZ();
extern "C" void impl__GetRoot_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ();
extern "C" void impl__GetRuntimeClass_CGopherFileFind__UEBAPEAUCRuntimeClass__XZ();
extern "C" void impl__IsDots_CGopherFileFind__UEBAHXZ();
extern "C" void impl__MatchesMask_CFileFind__UEBAHK_Z();
extern "C" void MS_ABI impl___1CGopherFileFind__UEAA_XZ(void*);
static void* MS_ABI CGopherFileFind_DeletingDtor(void* p, unsigned flags) { return CoreDeletingDestructor<CGopherFileFind,false>(p,flags,impl___1CGopherFileFind__UEAA_XZ); } // retail 0x2314e0
void* const* OpenMFC_RetailVft_CGopherFileFind() {
    static const CoreVftable<CGopherFileFind,23> table = { &CoreRtti<CGopherFileFind>::Get().locator, {
    (void*)&impl__GetRuntimeClass_CGopherFileFind__UEBAPEAUCRuntimeClass__XZ,   // 0 +0x0 0x231cc0
    (void*)&CGopherFileFind_DeletingDtor,   // 1 +0x8 CGopherFileFind::~CGopherFileFind() [vector deleting]
    (void*)&RetailCoreNoop,   // 2 +0x10 UNRESOLVED RVA 0x27d0 void CObject::Serialize(CArchive &)
    (void*)&RetailCoreNoop,   // 3 +0x18 UNRESOLVED RVA 0x27d0 void CObject::AssertValid() const
    (void*)&RetailCoreNoop,   // 4 +0x20 UNRESOLVED RVA 0x27d0 void CObject::Dump(CDumpContext &) const
    (void*)&impl__GetFileName_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 5 +0x28 0x22b370
    (void*)&impl__GetFilePath_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 6 +0x30 0x22b370
    (void*)&impl__GetFileTitle_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 7 +0x38 0x22b370
    (void*)&impl__GetFileURL_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 8 +0x40 0x22b370
    (void*)&impl__GetRoot_CGopherFileFind__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ,   // 9 +0x48 0x22b370
    (void*)&impl__GetLastWriteTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z,   // 10 +0x50 0x231720
    (void*)&impl__GetLastWriteTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z,   // 11 +0x58 0x2316f0
    (void*)&impl__GetLastAccessTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z,   // 12 +0x60 0x231760
    (void*)&impl__GetLastAccessTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z,   // 13 +0x68 0x129d90
    (void*)&impl__GetCreationTime_CGopherFileFind__UEBAHAEAVCTime_ATL___Z,   // 14 +0x70 0x231760
    (void*)&impl__GetCreationTime_CGopherFileFind__UEBAHPEAU_FILETIME___Z,   // 15 +0x78 0x129d90
    (void*)&impl__MatchesMask_CFileFind__UEBAHK_Z,   // 16 +0x80 0x229620
    (void*)&impl__IsDots_CGopherFileFind__UEBAHXZ,   // 17 +0x88 0x71e0
    (void*)&impl__FindFile_CGopherFileFind__UEAAHPEB_WK_Z,   // 18 +0x90 0x231560
    (void*)&impl__FindNextFileW_CGopherFileFind__UEAAHXZ,   // 19 +0x98 0x231690
    (void*)&impl__CloseContext_CGopherFileFind__MEAAXXZ,   // 20 +0xa0 0x231330
    (void*)&impl__FindFile_CGopherFileFind__UEAAHAEAVCGopherLocator__PEB_WK_Z,   // 21 +0xa8 0x2315e0
    (void*)&impl__GetLength_CGopherFileFind__UEBA_KXZ,   // 22 +0xb0 0x231820
    } };
    return table.slots;
}
