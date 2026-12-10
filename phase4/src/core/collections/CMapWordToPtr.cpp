// CMapWordToPtr — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapWordToPtr@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapWordToPtr__QEAA__J_Z, CMapWordToPtr, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapWordToPtr@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapWordToPtr__UEAA_XZ, CMapWordToPtr)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapWordToPtr@@QEAAAEAPEAXG@Z
extern "C" void** MS_ABI impl___ACMapWordToPtr__QEAAAEAPEAXG_Z(CMapWordToPtr* pThis, unsigned short key) { return pThis ? &((*pThis)[key]) : nullptr; }
// Symbol: ?FreeAssoc@CMapWordToPtr@@IEAAXPEAUCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapWordToPtr__IEAAXPEAUCAssoc_1___Z(CMapWordToPtr* pThis, void* pAssoc) { pThis->FreeAssoc(static_cast<CMapWordToPtr::CAssoc*>(pAssoc)); }
// Symbol: ?GetAssocAt@CMapWordToPtr@@IEBAPEAUCAssoc@1@GAEAI0@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapWordToPtr__IEBAPEAUCAssoc_1_GAEAI0_Z(const CMapWordToPtr* pThis, unsigned short key, unsigned int& nHash, unsigned int& nHashBucket) { return pThis->GetAssocAt(key, nHash, nHashBucket); }
// Symbol: ?GetNextAssoc@CMapWordToPtr@@QEBAXAEAPEAU__POSITION@@AEAGAEAPEAX@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapWordToPtr__QEBAXAEAPEAU__POSITION__AEAGAEAPEAX_Z(const CMapWordToPtr* pThis, CMapWordToPtr::POSITION& pos, unsigned short& key, void*& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = 0; value = nullptr; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapWordToPtr@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapWordToPtr__UEBAPEAUCRuntimeClass__XZ, CMapWordToPtr)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapWordToPtr@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapWordToPtr__SAPEAUCRuntimeClass__XZ, CMapWordToPtr)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapWordToPtr@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapWordToPtr__QEAAXIH_Z(CMapWordToPtr* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapWordToPtr@@QEBAHGAEAPEAX@Z
extern "C" int MS_ABI impl__Lookup_CMapWordToPtr__QEBAHGAEAPEAX_Z(const CMapWordToPtr* pThis, unsigned short key, void*& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapWordToPtr@@IEAAPEAUCAssoc@1@XZ
extern "C" void* MS_ABI impl__NewAssoc_CMapWordToPtr__IEAAPEAUCAssoc_1_XZ(CMapWordToPtr* pThis) { return pThis->NewAssoc(); }
// Symbol: ?RemoveAll@CMapWordToPtr@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapWordToPtr__QEAAXXZ(CMapWordToPtr* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapWordToPtr@@QEAAHG@Z
extern "C" int MS_ABI impl__RemoveKey_CMapWordToPtr__QEAAHG_Z(CMapWordToPtr* pThis, unsigned short key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Retail constructor state at 0x234670: 17 buckets and empty allocation chains.
CMapWordToPtr::CMapWordToPtr(INT_PTR nBlockSize)
    : m_pHashTable(nullptr), m_nHashTableSize(17), m_nCount(0),
      m_pFreeList(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {
    OpenMFC_InstallRetailVft_CMapWordToPtr(this);
}
CMapWordToPtr::~CMapWordToPtr() { RemoveAll(); }
INT_PTR CMapWordToPtr::GetCount() const { return m_nCount; }
BOOL CMapWordToPtr::IsEmpty() const { return !m_nCount; }
UINT CMapWordToPtr::HashKey(WORD key) const { return openmfc::detail::NativeCorePointerHash(reinterpret_cast<void*>(UINT_PTR(key))); }
CMapWordToPtr::CAssoc* CMapWordToPtr::GetAssocAt(WORD key, UINT& bucket, UINT& hash) const { return openmfc::detail::NativeCoreMap<CMapWordToPtr>::Find(*this,key,bucket,hash); }
CMapWordToPtr::CAssoc* CMapWordToPtr::NewAssoc() { auto* a=openmfc::detail::NativeCoreMap<CMapWordToPtr>::New(*this); return a; }
void CMapWordToPtr::FreeAssoc(CAssoc* a) { openmfc::detail::NativeCoreMap<CMapWordToPtr>::Free(*this,a); }
BOOL CMapWordToPtr::Lookup(WORD key, void*& value) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; value=a->value; return TRUE; }
void*& CMapWordToPtr::operator[](WORD key) { return openmfc::detail::NativeCoreMap<CMapWordToPtr>::At(*this,key); }
void CMapWordToPtr::SetAt(WORD key, void* value) { (*this)[key]=value; }
BOOL CMapWordToPtr::RemoveKey(WORD key) { return openmfc::detail::NativeCoreMap<CMapWordToPtr>::Remove(*this,key); }
void CMapWordToPtr::RemoveAll() { openmfc::detail::NativeCoreMap<CMapWordToPtr>::RemoveAll(*this); }
UINT CMapWordToPtr::GetHashTableSize() const { return m_nHashTableSize; }
void CMapWordToPtr::InitHashTable(UINT size, BOOL allocate) { openmfc::detail::NativeCoreMap<CMapWordToPtr>::Init(*this,size,allocate); }
CMapWordToPtr::POSITION CMapWordToPtr::GetStartPosition() const { return m_nCount ? reinterpret_cast<POSITION>(INT_PTR(-1)) : nullptr; }
void CMapWordToPtr::GetNextAssoc(POSITION& pos, WORD& key, void*& value) const {
    auto* a=pos==reinterpret_cast<POSITION>(INT_PTR(-1)) ? openmfc::detail::NativeCoreMap<CMapWordToPtr>::First(*this) : reinterpret_cast<CAssoc*>(pos);
    if (!a) AfxThrowInvalidArgException();
    pos=reinterpret_cast<POSITION>(openmfc::detail::NativeCoreMap<CMapWordToPtr>::Next(*this,a)); key=a->key; value=a->value;
}
void* const& CMapWordToPtr::operator[](WORD key) const { UINT b,h; auto* a=GetAssocAt(key,b,h); if (!a) AfxThrowInvalidArgException(); return a->value; }
void CMapWordToPtr::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nCount); POSITION p=GetStartPosition(); while (p) { WORD key; void* value; GetNextAssoc(p,key,value); ar.Write(&key,sizeof(key)); ar.Write(&value,sizeof(value)); } }
    else { auto n=ar.ReadCount(); while (n--) { WORD key; void* value; ar.EnsureRead(&key,sizeof(key)); ar.EnsureRead(&value,sizeof(value)); SetAt(key,value); } }
}
