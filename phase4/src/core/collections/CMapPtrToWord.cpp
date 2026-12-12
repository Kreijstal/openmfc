// CMapPtrToWord — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapPtrToWord@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapPtrToWord__QEAA__J_Z, CMapPtrToWord, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapPtrToWord@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapPtrToWord__UEAA_XZ, CMapPtrToWord)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapPtrToWord@@QEAAAEAGPEAX@Z
extern "C" unsigned short* MS_ABI impl___ACMapPtrToWord__QEAAAEAGPEAX_Z(CMapPtrToWord* pThis, void* key) { return pThis ? &((*pThis)[key]) : nullptr; }
// Symbol: ?FreeAssoc@CMapPtrToWord@@IEAAXPEAUCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapPtrToWord__IEAAXPEAUCAssoc_1___Z(CMapPtrToWord* pThis, void* pAssoc) { pThis->FreeAssoc(static_cast<CMapPtrToWord::CAssoc*>(pAssoc)); }
// Symbol: ?GetAssocAt@CMapPtrToWord@@IEBAPEAUCAssoc@1@PEAXAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapPtrToWord__IEBAPEAUCAssoc_1_PEAXAEAI1_Z(const CMapPtrToWord* pThis, void* key, unsigned int& nHash, unsigned int& nHashBucket) { return pThis->GetAssocAt(key, nHash, nHashBucket); }
// Symbol: ?GetNextAssoc@CMapPtrToWord@@QEBAXAEAPEAU__POSITION@@AEAPEAXAEAG@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapPtrToWord__QEBAXAEAPEAU__POSITION__AEAPEAXAEAG_Z(const CMapPtrToWord* pThis, CMapPtrToWord::POSITION& pos, void*& key, unsigned short& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = nullptr; value = 0; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapPtrToWord@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapPtrToWord__UEBAPEAUCRuntimeClass__XZ, CMapPtrToWord)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapPtrToWord@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapPtrToWord__SAPEAUCRuntimeClass__XZ, CMapPtrToWord)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapPtrToWord@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapPtrToWord__QEAAXIH_Z(CMapPtrToWord* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapPtrToWord@@QEBAHPEAXAEAG@Z
extern "C" int MS_ABI impl__Lookup_CMapPtrToWord__QEBAHPEAXAEAG_Z(const CMapPtrToWord* pThis, void* key, unsigned short& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapPtrToWord@@IEAAPEAUCAssoc@1@XZ
extern "C" void* MS_ABI impl__NewAssoc_CMapPtrToWord__IEAAPEAUCAssoc_1_XZ(CMapPtrToWord* pThis) { return pThis->NewAssoc(); }
// Symbol: ?RemoveAll@CMapPtrToWord@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapPtrToWord__QEAAXXZ(CMapPtrToWord* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapPtrToWord@@QEAAHPEAX@Z
extern "C" int MS_ABI impl__RemoveKey_CMapPtrToWord__QEAAHPEAX_Z(CMapPtrToWord* pThis, void* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Retail constructor state at 0x233050: 17 buckets and empty allocation chains.
CMapPtrToWord::CMapPtrToWord(INT_PTR nBlockSize)
    : m_pHashTable(nullptr), m_nHashTableSize(17), m_nCount(0),
      m_pFreeList(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {
    OpenMFC_InstallRetailVft_CMapPtrToWord(this);
}
CMapPtrToWord::~CMapPtrToWord() { RemoveAll(); }
INT_PTR CMapPtrToWord::GetCount() const { return m_nCount; }
BOOL CMapPtrToWord::IsEmpty() const { return !m_nCount; }
UINT CMapPtrToWord::HashKey(void* key) const { return openmfc::detail::NativeCorePointerHash(key); }
CMapPtrToWord::CAssoc* CMapPtrToWord::GetAssocAt(void* key, UINT& bucket, UINT& hash) const { return openmfc::detail::NativeCoreMap<CMapPtrToWord>::Find(*this,key,bucket,hash); }
CMapPtrToWord::CAssoc* CMapPtrToWord::NewAssoc() { auto* a=openmfc::detail::NativeCoreMap<CMapPtrToWord>::New(*this); return a; }
void CMapPtrToWord::FreeAssoc(CAssoc* a) { openmfc::detail::NativeCoreMap<CMapPtrToWord>::Free(*this,a); }
BOOL CMapPtrToWord::Lookup(void* key, WORD& value) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; value=a->value; return TRUE; }
WORD& CMapPtrToWord::operator[](void* key) { return openmfc::detail::NativeCoreMap<CMapPtrToWord>::At(*this,key); }
void CMapPtrToWord::SetAt(void* key, WORD value) { (*this)[key]=value; }
BOOL CMapPtrToWord::RemoveKey(void* key) { return openmfc::detail::NativeCoreMap<CMapPtrToWord>::Remove(*this,key); }
void CMapPtrToWord::RemoveAll() { openmfc::detail::NativeCoreMap<CMapPtrToWord>::RemoveAll(*this); }
UINT CMapPtrToWord::GetHashTableSize() const { return m_nHashTableSize; }
void CMapPtrToWord::InitHashTable(UINT size, BOOL allocate) { openmfc::detail::NativeCoreMap<CMapPtrToWord>::Init(*this,size,allocate); }
CMapPtrToWord::POSITION CMapPtrToWord::GetStartPosition() const { return m_nCount ? reinterpret_cast<POSITION>(INT_PTR(-1)) : nullptr; }
void CMapPtrToWord::GetNextAssoc(POSITION& pos, void*& key, WORD& value) const {
    auto* a=pos==reinterpret_cast<POSITION>(INT_PTR(-1)) ? openmfc::detail::NativeCoreMap<CMapPtrToWord>::First(*this) : reinterpret_cast<CAssoc*>(pos);
    if (!a) AfxThrowInvalidArgException();
    pos=reinterpret_cast<POSITION>(openmfc::detail::NativeCoreMap<CMapPtrToWord>::Next(*this,a)); key=a->key; value=a->value;
}
const WORD& CMapPtrToWord::operator[](void* key) const { UINT b,h; auto* a=GetAssocAt(key,b,h); if (!a) AfxThrowInvalidArgException(); return a->value; }
void CMapPtrToWord::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nCount); POSITION p=GetStartPosition(); while (p) { void* key; WORD value; GetNextAssoc(p,key,value); ar.Write(&key,sizeof(key)); ar.Write(&value,sizeof(value)); } }
    else { auto n=ar.ReadCount(); while (n--) { void* key; WORD value; ar.EnsureRead(&key,sizeof(key)); ar.EnsureRead(&value,sizeof(value)); SetAt(key,value); } }
}
