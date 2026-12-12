// CMapStringToOb — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapStringToOb@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapStringToOb__QEAA__J_Z, CMapStringToOb, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapStringToOb@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapStringToOb__UEAA_XZ, CMapStringToOb)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapStringToOb@@QEAAAEAPEAVCObject@@PEB_W@Z
extern "C" CObject** MS_ABI impl___ACMapStringToOb__QEAAAEAPEAVCObject__PEB_W_Z(CMapStringToOb* pThis, const wchar_t* key) { return pThis ? &((*pThis)[key]) : nullptr; }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CMapStringToOb@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CMapStringToOb__SAPEAVCObject__XZ, CMapStringToOb)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?FreeAssoc@CMapStringToOb@@IEAAXPEAUCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToOb__IEAAXPEAUCAssoc_1___Z(CMapStringToOb* pThis, void* pAssoc) { pThis->FreeAssoc(static_cast<CMapStringToOb::CAssoc*>(pAssoc)); }
// Symbol: ?GetAssocAt@CMapStringToOb@@IEBAPEAUCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToOb__IEBAPEAUCAssoc_1_PEB_WAEAI1_Z(const CMapStringToOb* pThis, const wchar_t* key, unsigned int& nHash, unsigned int& nHashBucket) { return pThis->GetAssocAt(key, nHash, nHashBucket); }
// Symbol: ?GetNextAssoc@CMapStringToOb@@QEBAXAEAPEAU__POSITION@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAPEAVCObject@@@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapStringToOb__QEBAXAEAPEAU__POSITION__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAPEAVCObject___Z(const CMapStringToOb* pThis, CMapStringToOb::POSITION& pos, CString& key, CObject*& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = L""; value = nullptr; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapStringToOb@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapStringToOb__UEBAPEAUCRuntimeClass__XZ, CMapStringToOb)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapStringToOb@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapStringToOb__SAPEAUCRuntimeClass__XZ, CMapStringToOb)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapStringToOb@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapStringToOb__QEAAXIH_Z(CMapStringToOb* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapStringToOb@@QEBAHPEB_WAEAPEAVCObject@@@Z
extern "C" int MS_ABI impl__Lookup_CMapStringToOb__QEBAHPEB_WAEAPEAVCObject___Z(const CMapStringToOb* pThis, const wchar_t* key, CObject*& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?LookupKey@CMapStringToOb@@QEBAHPEB_WAEAPEB_W@Z
extern "C" int MS_ABI impl__LookupKey_CMapStringToOb__QEBAHPEB_WAEAPEB_W_Z(const CMapStringToOb* pThis, const wchar_t* key, const wchar_t*& actualKey) { return (pThis && pThis->LookupKey(key, actualKey)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapStringToOb@@IEAAPEAUCAssoc@1@XZ
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToOb__IEAAPEAUCAssoc_1_XZ(CMapStringToOb* pThis) { return pThis->NewAssoc(); }
// Symbol: ?RemoveAll@CMapStringToOb@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToOb__QEAAXXZ(CMapStringToOb* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToOb@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToOb__QEAAHPEB_W_Z(CMapStringToOb* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Symbol: ?Serialize@CMapStringToOb@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMapStringToOb__UEAAXAEAVCArchive___Z(CMapStringToOb* pThis, CArchive& ar) { if (pThis) pThis->CMapStringToOb::Serialize(ar); }
// Retail constructor state at 0x2332a0: 17 buckets and empty allocation chains.
CMapStringToOb::CMapStringToOb(INT_PTR nBlockSize)
    : m_pHashTable(nullptr), m_nHashTableSize(17), m_nCount(0),
      m_pFreeList(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {
    OpenMFC_InstallRetailVft_CMapStringToOb(this);
}
CMapStringToOb::~CMapStringToOb() { RemoveAll(); }
INT_PTR CMapStringToOb::GetCount() const { return m_nCount; }
BOOL CMapStringToOb::IsEmpty() const { return !m_nCount; }
UINT CMapStringToOb::HashKey(const wchar_t* key) const { return openmfc::detail::NativeCoreStringHash(key); }
CMapStringToOb::CAssoc* CMapStringToOb::GetAssocAt(const wchar_t* key, UINT& bucket, UINT& hash) const { return openmfc::detail::NativeCoreMap<CMapStringToOb>::Find(*this,key,bucket,hash); }
CMapStringToOb::CAssoc* CMapStringToOb::NewAssoc() { auto* a=openmfc::detail::NativeCoreMap<CMapStringToOb>::New(*this); return a; }
void CMapStringToOb::FreeAssoc(CAssoc* a) { openmfc::detail::NativeCoreMap<CMapStringToOb>::Free(*this,a); }
BOOL CMapStringToOb::Lookup(const wchar_t* key, CObject*& value) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; value=a->value; return TRUE; }
CObject*& CMapStringToOb::operator[](const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToOb>::At(*this,key); }
void CMapStringToOb::SetAt(const wchar_t* key, CObject* value) { (*this)[key]=value; }
BOOL CMapStringToOb::RemoveKey(const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToOb>::Remove(*this,key); }
void CMapStringToOb::RemoveAll() { openmfc::detail::NativeCoreMap<CMapStringToOb>::RemoveAll(*this); }
UINT CMapStringToOb::GetHashTableSize() const { return m_nHashTableSize; }
void CMapStringToOb::InitHashTable(UINT size, BOOL allocate) { openmfc::detail::NativeCoreMap<CMapStringToOb>::Init(*this,size,allocate); }
CMapStringToOb::POSITION CMapStringToOb::GetStartPosition() const { return m_nCount ? reinterpret_cast<POSITION>(INT_PTR(-1)) : nullptr; }
void CMapStringToOb::GetNextAssoc(POSITION& pos, CString& key, CObject*& value) const {
    auto* a=pos==reinterpret_cast<POSITION>(INT_PTR(-1)) ? openmfc::detail::NativeCoreMap<CMapStringToOb>::First(*this) : reinterpret_cast<CAssoc*>(pos);
    if (!a) AfxThrowInvalidArgException();
    pos=reinterpret_cast<POSITION>(openmfc::detail::NativeCoreMap<CMapStringToOb>::Next(*this,a)); key=a->key; value=a->value;
}
BOOL CMapStringToOb::Lookup(const CString& key, CObject*& value) const { return Lookup(static_cast<const wchar_t*>(key),value); }
BOOL CMapStringToOb::LookupKey(const wchar_t* key, const wchar_t*& actual) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; actual=a->key; return TRUE; }
BOOL CMapStringToOb::LookupKey(const CString& key, const wchar_t*& actual) const { return LookupKey(static_cast<const wchar_t*>(key),actual); }
CObject*& CMapStringToOb::operator[](const CString& key) { return (*this)[static_cast<const wchar_t*>(key)]; }
void CMapStringToOb::SetAt(const CString& key, CObject* value) { (*this)[key]=value; }
BOOL CMapStringToOb::RemoveKey(const CString& key) { return RemoveKey(static_cast<const wchar_t*>(key)); }
const CObject* CMapStringToOb::operator[](const wchar_t* key) const { CObject* value=nullptr; Lookup(key,value); return value; }
void CMapStringToOb::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nCount); POSITION p=GetStartPosition(); while (p) { CString key; CObject* value; GetNextAssoc(p,key,value); ar << key << value; } }
    else { auto n=ar.ReadCount(); while (n--) { CString key; CObject* value; ar >> key >> value; SetAt(key,value); } }
}
