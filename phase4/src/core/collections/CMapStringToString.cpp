// CMapStringToString — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/StringMapSupport.h"
using openmfc::detail::StringMap;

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
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToString__IEAAXPEAVCAssoc_1___Z(CMapStringToString* pThis, void* assoc) { StringMap<CMapStringToString>::Free(*pThis, static_cast<CMapStringToString::CAssoc*>(assoc)); }
// Symbol: ?GetAssocAt@CMapStringToString@@IEBAPEAVCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToString__IEBAPEAVCAssoc_1_PEB_WAEAI1_Z(const CMapStringToString* pThis, const wchar_t* key, UINT& bucket, UINT& hash) { return StringMap<CMapStringToString>::Find(*pThis, key, bucket, hash); }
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
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToString__IEAAPEAVCAssoc_1_PEB_W_Z(CMapStringToString* pThis, const wchar_t* key) {
    auto* assoc = StringMap<CMapStringToString>::New(*pThis);
    assoc->key = key;
    return assoc;
}
// Symbol: ?PGetFirstAssoc@CMapStringToString@@QEAAPEAUCPair@1@XZ
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetFirstAssoc_CMapStringToString__QEAAPEAUCPair_1_XZ(const CMapStringToString* pThis) { return pThis->PGetFirstAssoc(); }
// Symbol: ?PGetFirstAssoc@CMapStringToString@@QEBAPEBUCPair@1@XZ
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetFirstAssoc_CMapStringToString__QEBAPEBUCPair_1_XZ(const CMapStringToString* pThis) { return pThis->PGetFirstAssoc(); }
// Symbol: ?PGetNextAssoc@CMapStringToString@@QEAAPEAUCPair@1@PEBU21@@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEAAPEAUCPair_1_PEBU21__Z(const CMapStringToString* pThis, const CMapStringToString::CPair* pair) { return pThis->PGetNextAssoc(pair); }
// Symbol: ?PGetNextAssoc@CMapStringToString@@QEBAPEBUCPair@1@PEBU21@@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PGetNextAssoc_CMapStringToString__QEBAPEBUCPair_1_PEBU21__Z(const CMapStringToString* pThis, const CMapStringToString::CPair* pair) { return pThis->PGetNextAssoc(pair); }
// Symbol: ?PLookup@CMapStringToString@@QEAAPEAUCPair@1@PEB_W@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PLookup_CMapStringToString__QEAAPEAUCPair_1_PEB_W_Z(const CMapStringToString* pThis, const wchar_t* key) { return pThis->PLookup(key); }
// Symbol: ?PLookup@CMapStringToString@@QEBAPEBUCPair@1@PEB_W@Z
extern "C" const CMapStringToString::CPair* MS_ABI impl__PLookup_CMapStringToString__QEBAPEBUCPair_1_PEB_W_Z(const CMapStringToString* pThis, const wchar_t* key) { return pThis->PLookup(key); }
// Symbol: ?RemoveAll@CMapStringToString@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToString__QEAAXXZ(CMapStringToString* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToString@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToString__QEAAHPEB_W_Z(CMapStringToString* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Symbol: ?Serialize@CMapStringToString@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMapStringToString__UEAAXAEAVCArchive___Z(CMapStringToString* pThis, CArchive& ar) { if (pThis) pThis->CMapStringToString::Serialize(ar); }
CMapStringToString::CMapStringToString(INT_PTR nBlockSize) : m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {}
CMapStringToString::~CMapStringToString() { RemoveAll(); }
void CMapStringToString::RemoveAll() { StringMap<CMapStringToString>::RemoveAll(*this); }
BOOL CMapStringToString::RemoveKey(const wchar_t* key) { return StringMap<CMapStringToString>::Remove(*this, key); }
void CMapStringToString::InitHashTable(UINT hashSize, BOOL allocate) { StringMap<CMapStringToString>::Init(*this, hashSize, allocate); }
CString& CMapStringToString::operator[](const wchar_t* key) { return StringMap<CMapStringToString>::FindOrAdd(*this, key)->value; }
BOOL CMapStringToString::Lookup(const wchar_t* key, CString& value) const {
    UINT bucket, hash;
    const auto* entry = StringMap<CMapStringToString>::Find(*this, key, bucket, hash);
    if (!entry) return FALSE;
    value = entry->value;
    return TRUE;
}
BOOL CMapStringToString::LookupKey(const wchar_t* key, const wchar_t*& actual) const {
    UINT bucket, hash;
    const auto* entry = StringMap<CMapStringToString>::Find(*this, key, bucket, hash);
    if (!entry) return FALSE;
    actual = entry->key.GetString();
    return TRUE;
}
void CMapStringToString::GetNextAssoc(POSITION& position, CString& key, CString& value) const {
    const auto* entry = StringMap<CMapStringToString>::Advance(*this, position);
    key = entry->key;
    value = entry->value;
}
void CMapStringToString::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(m_nCount);
        for (auto* entry = StringMap<CMapStringToString>::First(*this); entry; entry = StringMap<CMapStringToString>::Next(*this, entry))
            ar << entry->key << entry->value;
    } else {
        for (auto remaining = ar.ReadCount(); remaining; --remaining) {
            CString key;
            CString value;
            ar >> key >> value;
            SetAt(key, value);
        }
    }
}
CMapStringToString::CPair* CMapStringToString::PLookup(const wchar_t* key) const {
    UINT bucket, hash;
    return StringMap<CMapStringToString>::Find(*this, key, bucket, hash);
}
CMapStringToString::CPair* CMapStringToString::PGetFirstAssoc() const { return StringMap<CMapStringToString>::First(*this); }
CMapStringToString::CPair* CMapStringToString::PGetNextAssoc(const CPair* pair) const {
    if (!pair) AfxThrowInvalidArgException();
    return StringMap<CMapStringToString>::Next(*this, static_cast<const CAssoc*>(pair));
}
