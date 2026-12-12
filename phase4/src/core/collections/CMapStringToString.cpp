// CMapStringToString — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CMapStringToString@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CMapStringToString__QEAA__J_Z, CMapStringToString, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CMapStringToString@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CMapStringToString__UEAA_XZ, CMapStringToString)
#undef OPENMFC_WRAP_DTOR
// Symbol: ??ACMapStringToString@@QEAAAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@Z
extern "C" CString* MS_ABI impl___ACMapStringToString__QEAAAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(CMapStringToString* pThis, const wchar_t* key) { return pThis ? &((*pThis)[key]) : nullptr; }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CMapStringToString@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CMapStringToString__SAPEAVCObject__XZ, CMapStringToString)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?FreeAssoc@CMapStringToString@@IEAAXPEAVCAssoc@1@@Z
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToString__IEAAXPEAVCAssoc_1___Z(CMapStringToString* pThis, void* pAssoc) { pThis->FreeAssoc(static_cast<CMapStringToString::CAssoc*>(pAssoc)); }
// Symbol: ?GetAssocAt@CMapStringToString@@IEBAPEAVCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToString__IEBAPEAVCAssoc_1_PEB_WAEAI1_Z(const CMapStringToString* pThis, const wchar_t* key, unsigned int& nHash, unsigned int& nHashBucket) { return pThis->GetAssocAt(key, nHash, nHashBucket); }
// Symbol: ?GetNextAssoc@CMapStringToString@@QEBAXAEAPEAU__POSITION@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@1@Z
extern "C" void MS_ABI impl__GetNextAssoc_CMapStringToString__QEBAXAEAPEAU__POSITION__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__1_Z(const CMapStringToString* pThis, CMapStringToString::POSITION& pos, CString& key, CString& value) { if (pThis) pThis->GetNextAssoc(pos, key, value); else { key = L""; value = L""; } }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CMapStringToString@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CMapStringToString__UEBAPEAUCRuntimeClass__XZ, CMapStringToString)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CMapStringToString@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CMapStringToString__SAPEAUCRuntimeClass__XZ, CMapStringToString)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InitHashTable@CMapStringToString@@QEAAXIH@Z
extern "C" void MS_ABI impl__InitHashTable_CMapStringToString__QEAAXIH_Z(CMapStringToString* pThis, unsigned int hashSize, int bAllocNow) { if (pThis) pThis->InitHashTable(hashSize, bAllocNow); }
// Symbol: ?Lookup@CMapStringToString@@QEBAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__Lookup_CMapStringToString__QEBAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CMapStringToString* pThis, const wchar_t* key, CString& value) { return (pThis && pThis->Lookup(key, value)) ? 1 : 0; }
// Symbol: ?LookupKey@CMapStringToString@@QEBAHPEB_WAEAPEB_W@Z
extern "C" int MS_ABI impl__LookupKey_CMapStringToString__QEBAHPEB_WAEAPEB_W_Z(const CMapStringToString* pThis, const wchar_t* key, const wchar_t*& actualKey) { return (pThis && pThis->LookupKey(key, actualKey)) ? 1 : 0; }
// Symbol: ?NewAssoc@CMapStringToString@@IEAAPEAVCAssoc@1@PEB_W@Z
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToString__IEAAPEAVCAssoc_1_PEB_W_Z(CMapStringToString* pThis, const wchar_t* key) { return pThis->NewAssoc(key); }
// Symbol: ?PGetFirstAssoc@CMapStringToString@@QEAAPEAUCPair@1@XZ
extern "C" CMapStringToString::CPair* MS_ABI impl__PGetFirstAssoc_CMapStringToString__QEAAPEAUCPair_1_XZ(CMapStringToString* pThis) { return pThis ? pThis->PGetFirstAssoc() : nullptr; }
// Symbol: ?PGetFirstAssoc@CMapStringToString@@QEBAPEBUCPair@1@XZ
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetFirstAssoc_CMapStringToString__QEBAPEBUCPair_1_XZ(const CMapStringToString* pThis) { return pThis ? pThis->PGetFirstAssoc() : nullptr; }
// Symbol: ?PGetNextAssoc@CMapStringToString@@QEAAPEAUCPair@1@PEBU21@@Z
extern "C" CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEAAPEAUCPair_1_PEBU21___Z(CMapStringToString* pThis, const CMapStringToString::CPair* pAssoc) { return pThis ? pThis->PGetNextAssoc(pAssoc) : nullptr; }
// Symbol: ?PGetNextAssoc@CMapStringToString@@QEBAPEBUCPair@1@PEBU21@@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEBAPEBUCPair_1_PEBU21___Z(const CMapStringToString* pThis, const CMapStringToString::CPair* pAssoc) { return pThis ? pThis->PGetNextAssoc(pAssoc) : nullptr; }
// Symbol: ?PLookup@CMapStringToString@@QEAAPEAUCPair@1@PEB_W@Z
extern "C" CMapStringToString::CPair* MS_ABI impl__PLookup_CMapStringToString__QEAAPEAUCPair_1_PEB_W_Z(CMapStringToString* pThis, const wchar_t* key) { return pThis ? pThis->PLookup(key) : nullptr; }
// Symbol: ?PLookup@CMapStringToString@@QEBAPEBUCPair@1@PEB_W@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PLookup_CMapStringToString__QEBAPEBUCPair_1_PEB_W_Z(const CMapStringToString* pThis, const wchar_t* key) { return pThis ? pThis->PLookup(key) : nullptr; }
// Symbol: ?RemoveAll@CMapStringToString@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToString__QEAAXXZ(CMapStringToString* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToString@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToString__QEAAHPEB_W_Z(CMapStringToString* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Symbol: ?Serialize@CMapStringToString@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMapStringToString__UEAAXAEAVCArchive___Z(CMapStringToString* pThis, CArchive& ar) { if (pThis) pThis->CMapStringToString::Serialize(ar); }
// Retail constructor state at 0x233a10: 17 buckets and empty allocation chains.
CMapStringToString::CMapStringToString(INT_PTR nBlockSize)
    : m_pHashTable(nullptr), m_nHashTableSize(17), m_nCount(0),
      m_pFreeList(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {
    OpenMFC_InstallRetailVft_CMapStringToString(this);
}
CMapStringToString::~CMapStringToString() { RemoveAll(); }
INT_PTR CMapStringToString::GetCount() const { return m_nCount; }
BOOL CMapStringToString::IsEmpty() const { return !m_nCount; }
UINT CMapStringToString::HashKey(const wchar_t* key) const { return openmfc::detail::NativeCoreStringHash(key); }
CMapStringToString::CAssoc* CMapStringToString::GetAssocAt(const wchar_t* key, UINT& bucket, UINT& hash) const { return openmfc::detail::NativeCoreMap<CMapStringToString>::Find(*this,key,bucket,hash); }
CMapStringToString::CAssoc* CMapStringToString::NewAssoc(const wchar_t* key) { auto* a=openmfc::detail::NativeCoreMap<CMapStringToString>::New(*this); a->key=key; return a; }
void CMapStringToString::FreeAssoc(CAssoc* a) { openmfc::detail::NativeCoreMap<CMapStringToString>::Free(*this,a); }
BOOL CMapStringToString::Lookup(const wchar_t* key, CString& value) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; value=a->value; return TRUE; }
CString& CMapStringToString::operator[](const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToString>::At(*this,key); }
void CMapStringToString::SetAt(const wchar_t* key, const CString& value) { (*this)[key]=value; }
BOOL CMapStringToString::RemoveKey(const wchar_t* key) { return openmfc::detail::NativeCoreMap<CMapStringToString>::Remove(*this,key); }
void CMapStringToString::RemoveAll() { openmfc::detail::NativeCoreMap<CMapStringToString>::RemoveAll(*this); }
UINT CMapStringToString::GetHashTableSize() const { return m_nHashTableSize; }
void CMapStringToString::InitHashTable(UINT size, BOOL allocate) { openmfc::detail::NativeCoreMap<CMapStringToString>::Init(*this,size,allocate); }
CMapStringToString::POSITION CMapStringToString::GetStartPosition() const { return m_nCount ? reinterpret_cast<POSITION>(INT_PTR(-1)) : nullptr; }
void CMapStringToString::GetNextAssoc(POSITION& pos, CString& key, CString& value) const {
    auto* a=pos==reinterpret_cast<POSITION>(INT_PTR(-1)) ? openmfc::detail::NativeCoreMap<CMapStringToString>::First(*this) : reinterpret_cast<CAssoc*>(pos);
    if (!a) AfxThrowInvalidArgException();
    pos=reinterpret_cast<POSITION>(openmfc::detail::NativeCoreMap<CMapStringToString>::Next(*this,a)); key=a->key; value=a->value;
}
BOOL CMapStringToString::Lookup(const CString& key, CString& value) const { return Lookup(static_cast<const wchar_t*>(key),value); }
BOOL CMapStringToString::LookupKey(const wchar_t* key, const wchar_t*& actual) const { UINT bucket,hash; auto* a=GetAssocAt(key,bucket,hash); if (!a) return FALSE; actual=a->key; return TRUE; }
BOOL CMapStringToString::LookupKey(const CString& key, const wchar_t*& actual) const { return LookupKey(static_cast<const wchar_t*>(key),actual); }
CString& CMapStringToString::operator[](const CString& key) { return (*this)[static_cast<const wchar_t*>(key)]; }
void CMapStringToString::SetAt(const CString& key, const CString& value) { (*this)[key]=value; }
BOOL CMapStringToString::RemoveKey(const CString& key) { return RemoveKey(static_cast<const wchar_t*>(key)); }
const CString& CMapStringToString::operator[](const wchar_t* key) const { UINT b,h; auto* a=GetAssocAt(key,b,h); if (!a) AfxThrowInvalidArgException(); return a->value; }
void CMapStringToString::SetAt(const wchar_t* key, const wchar_t* value) { (*this)[key]=value; }
CMapStringToString::CPair* CMapStringToString::PLookup(const wchar_t* key) { UINT b,h; return GetAssocAt(key,b,h); }
const CMapStringToString::CPair* CMapStringToString::PLookup(const wchar_t* key) const { UINT b,h; return GetAssocAt(key,b,h); }
CMapStringToString::CPair* CMapStringToString::PGetFirstAssoc() { return openmfc::detail::NativeCoreMap<CMapStringToString>::First(*this); }
const CMapStringToString::CPair* CMapStringToString::PGetFirstAssoc() const { return openmfc::detail::NativeCoreMap<CMapStringToString>::First(*this); }
// Retail 0x233ef0 accepts a null association or an unallocated table.
CMapStringToString::CPair* CMapStringToString::PGetNextAssoc(const CPair* a) { if (!a || !m_pHashTable) return nullptr; return openmfc::detail::NativeCoreMap<CMapStringToString>::Next(*this,static_cast<const CAssoc*>(a)); }
const CMapStringToString::CPair* CMapStringToString::PGetNextAssoc(const CPair* a) const { if (!a || !m_pHashTable) return nullptr; return openmfc::detail::NativeCoreMap<CMapStringToString>::Next(*this,static_cast<const CAssoc*>(a)); }
void CMapStringToString::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nCount); POSITION p=GetStartPosition(); while (p) { CString key; CString value; GetNextAssoc(p,key,value); ar << key << value; } }
    // Retail 0x234031 assigns loaded values through LPCTSTR (wcslen).
    else { auto n=ar.ReadCount(); while (n--) { CString key; CString value; ar >> key >> value; SetAt(static_cast<const wchar_t*>(key),static_cast<const wchar_t*>(value)); } }
}
extern "C" CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEAAPEAUCPair_1_PEBU21__Z(CMapStringToString* pThis, const CMapStringToString::CPair* pAssoc) { return impl__PGetNextAssoc_CMapStringToString__QEAAPEAUCPair_1_PEBU21___Z(pThis, pAssoc); }
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEBAPEBUCPair_1_PEBU21__Z(const CMapStringToString* pThis, const CMapStringToString::CPair* pAssoc) { return impl__PGetNextAssoc_CMapStringToString__QEBAPEBUCPair_1_PEBU21___Z(pThis, pAssoc); }
