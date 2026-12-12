// CMapStringToPtr — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapStringToPtr@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapStringToPtr__QEAA__J_Z, CMapStringToPtr, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapStringToPtr@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapStringToPtr__UEAA_XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapStringToPtr@@QEAAAEAPEAXPEB_W@Z
extern "C" void** MS_ABI impl___ACMapStringToPtr__QEAAAEAPEAXPEB_W_Z(CMapStringToPtr* pThis, const wchar_t* key) { return pThis ? &((*pThis)[key]) : nullptr; }
// Symbol: ?FreeAssoc@CMapStringToPtr@@IEAAXPEAUCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToPtr__IEAAXPEAUCAssoc_1___Z(CMapStringToPtr* pThis, void* pAssoc) { pThis->FreeAssoc(static_cast<CMapStringToPtr::CAssoc*>(pAssoc)); }
// Symbol: ?GetAssocAt@CMapStringToPtr@@IEBAPEAUCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToPtr__IEBAPEAUCAssoc_1_PEB_WAEAI1_Z(const CMapStringToPtr* pThis, const wchar_t* key, unsigned int& nHash, unsigned int& nHashBucket) { return pThis->GetAssocAt(key, nHash, nHashBucket); }
// Symbol: ?GetNextAssoc@CMapStringToPtr@@QEBAXAEAPEAU__POSITION@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAPEAX@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapStringToPtr__QEBAXAEAPEAU__POSITION__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAPEAX_Z(const CMapStringToPtr* pThis, CMapStringToPtr::POSITION& pos, CString& key, void*& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = L""; value = nullptr; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapStringToPtr@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapStringToPtr__UEBAPEAUCRuntimeClass__XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapStringToPtr@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapStringToPtr__SAPEAUCRuntimeClass__XZ, CMapStringToPtr)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapStringToPtr@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapStringToPtr__QEAAXIH_Z(CMapStringToPtr* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapStringToPtr@@QEBAHPEB_WAEAPEAX@Z
extern "C" int MS_ABI impl__Lookup_CMapStringToPtr__QEBAHPEB_WAEAPEAX_Z(const CMapStringToPtr* pThis, const wchar_t* key, void*& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?LookupKey@CMapStringToPtr@@QEBAHPEB_WAEAPEB_W@Z
extern "C" int MS_ABI impl__LookupKey_CMapStringToPtr__QEBAHPEB_WAEAPEB_W_Z(const CMapStringToPtr* pThis, const wchar_t* key, const wchar_t*& actualKey) { return (pThis && pThis->LookupKey(key, actualKey)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapStringToPtr@@IEAAPEAUCAssoc@1@XZ
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToPtr__IEAAPEAUCAssoc_1_XZ(CMapStringToPtr* pThis) { return pThis->NewAssoc(); }
// Symbol: ?RemoveAll@CMapStringToPtr@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToPtr__QEAAXXZ(CMapStringToPtr* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToPtr@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToPtr__QEAAHPEB_W_Z(CMapStringToPtr* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Retail constructor state at 0x2339a0: 17 buckets and empty allocation chains.
CMapStringToPtr::CMapStringToPtr(INT_PTR nBlockSize)
    : m_pHashTable(nullptr), m_nHashTableSize(17), m_nCount(0),
      m_pFreeList(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {
    OpenMFC_InstallRetailVft_CMapStringToPtr(this);
}
CMapStringToPtr::~CMapStringToPtr() { RemoveAll(); }
INT_PTR CMapStringToPtr::GetCount() const { return m_nCount; }
BOOL CMapStringToPtr::IsEmpty() const { return !m_nCount; }
UINT CMapStringToPtr::HashKey(const wchar_t* key) const { return openmfc::detail::NativeCoreStringHash(key); }
CMapStringToPtr::CAssoc* CMapStringToPtr::GetAssocAt(const wchar_t* key, UINT& bucket, UINT& hash) const { return openmfc::detail::NativeCoreMap<CMapStringToPtr>::Find(*this,key,bucket,hash); }
CMapStringToPtr::CAssoc* CMapStringToPtr::NewAssoc() { auto* a=openmfc::detail::NativeCoreMap<CMapStringToPtr>::New(*this); return a; }
void CMapStringToPtr::FreeAssoc(CAssoc* a) { openmfc::detail::NativeCoreMap<CMapStringToPtr>::Free(*this,a); }
BOOL CMapStringToPtr::Lookup(const wchar_t* key, void*& value) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; value=a->value; return TRUE; }
void*& CMapStringToPtr::operator[](const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToPtr>::At(*this,key); }
void CMapStringToPtr::SetAt(const wchar_t* key, void* value) { (*this)[key]=value; }
BOOL CMapStringToPtr::RemoveKey(const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToPtr>::Remove(*this,key); }
void CMapStringToPtr::RemoveAll() { openmfc::detail::NativeCoreMap<CMapStringToPtr>::RemoveAll(*this); }
UINT CMapStringToPtr::GetHashTableSize() const { return m_nHashTableSize; }
void CMapStringToPtr::InitHashTable(UINT size, BOOL allocate) { openmfc::detail::NativeCoreMap<CMapStringToPtr>::Init(*this,size,allocate); }
CMapStringToPtr::POSITION CMapStringToPtr::GetStartPosition() const { return m_nCount ? reinterpret_cast<POSITION>(INT_PTR(-1)) : nullptr; }
void CMapStringToPtr::GetNextAssoc(POSITION& pos, CString& key, void*& value) const {
    auto* a=pos==reinterpret_cast<POSITION>(INT_PTR(-1)) ? openmfc::detail::NativeCoreMap<CMapStringToPtr>::First(*this) : reinterpret_cast<CAssoc*>(pos);
    if (!a) AfxThrowInvalidArgException();
    pos=reinterpret_cast<POSITION>(openmfc::detail::NativeCoreMap<CMapStringToPtr>::Next(*this,a)); key=a->key; value=a->value;
}
BOOL CMapStringToPtr::Lookup(const CString& key, void*& value) const { return Lookup(static_cast<const wchar_t*>(key),value); }
BOOL CMapStringToPtr::LookupKey(const wchar_t* key, const wchar_t*& actual) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; actual=a->key; return TRUE; }
BOOL CMapStringToPtr::LookupKey(const CString& key, const wchar_t*& actual) const { return LookupKey(static_cast<const wchar_t*>(key),actual); }
void*& CMapStringToPtr::operator[](const CString& key) { return (*this)[static_cast<const wchar_t*>(key)]; }
void CMapStringToPtr::SetAt(const CString& key, void* value) { (*this)[key]=value; }
BOOL CMapStringToPtr::RemoveKey(const CString& key) { return RemoveKey(static_cast<const wchar_t*>(key)); }
const void* CMapStringToPtr::operator[](const wchar_t* key) const { void* value=nullptr; Lookup(key,value); return value; }
void CMapStringToPtr::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nCount); POSITION p=GetStartPosition(); while (p) { CString key; void* value; GetNextAssoc(p,key,value); ar.Write(&key,sizeof(key)); ar.Write(&value,sizeof(value)); } }
    else { auto n=ar.ReadCount(); while (n--) { CString key; void* value; ar.EnsureRead(&key,sizeof(key)); ar.EnsureRead(&value,sizeof(value)); SetAt(key,value); } }
}
