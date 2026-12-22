// CMapStringToOb — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/StringMapSupport.h"
using openmfc::detail::StringMap;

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
extern "C" void MS_ABI impl__FreeAssoc_CMapStringToOb__IEAAXPEAUCAssoc_1___Z(CMapStringToOb* pThis, void* assoc) { StringMap<CMapStringToOb>::Free(*pThis, static_cast<CMapStringToOb::CAssoc*>(assoc)); }
// Symbol: ?GetAssocAt@CMapStringToOb@@IEBAPEAUCAssoc@1@PEB_WAEAI1@Z
extern "C" void* MS_ABI impl__GetAssocAt_CMapStringToOb__IEBAPEAUCAssoc_1_PEB_WAEAI1_Z(const CMapStringToOb* pThis, const wchar_t* key, UINT& bucket, UINT& hash) { return StringMap<CMapStringToOb>::Find(*pThis, key, bucket, hash); }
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
extern "C" void* MS_ABI impl__NewAssoc_CMapStringToOb__IEAAPEAUCAssoc_1_XZ(CMapStringToOb* pThis) { return StringMap<CMapStringToOb>::New(*pThis); }
// Symbol: ?RemoveAll@CMapStringToOb@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMapStringToOb__QEAAXXZ(CMapStringToOb* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveKey@CMapStringToOb@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__RemoveKey_CMapStringToOb__QEAAHPEB_W_Z(CMapStringToOb* pThis, const wchar_t* key) { return (pThis && pThis->RemoveKey(key)) ? 1 : 0; }
// Symbol: ?Serialize@CMapStringToOb@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMapStringToOb__UEAAXAEAVCArchive___Z(CMapStringToOb* pThis, CArchive& ar) { if (pThis) pThis->CMapStringToOb::Serialize(ar); }
CMapStringToOb::CMapStringToOb(INT_PTR nBlockSize) : m_nBlockSize(nBlockSize > 0 ? nBlockSize : 10) {}
CMapStringToOb::~CMapStringToOb() { RemoveAll(); }
void CMapStringToOb::RemoveAll() { StringMap<CMapStringToOb>::RemoveAll(*this); }
BOOL CMapStringToOb::RemoveKey(const wchar_t* key) { return StringMap<CMapStringToOb>::Remove(*this, key); }
void CMapStringToOb::InitHashTable(UINT hashSize, BOOL allocate) { StringMap<CMapStringToOb>::Init(*this, hashSize, allocate); }
CObject*& CMapStringToOb::operator[](const wchar_t* key) { return StringMap<CMapStringToOb>::FindOrAdd(*this, key)->value; }
BOOL CMapStringToOb::Lookup(const wchar_t* key, CObject*& value) const {
    UINT bucket, hash;
    const auto* entry = StringMap<CMapStringToOb>::Find(*this, key, bucket, hash);
    if (!entry) return FALSE;
    value = entry->value;
    return TRUE;
}
BOOL CMapStringToOb::LookupKey(const wchar_t* key, const wchar_t*& actual) const {
    UINT bucket, hash;
    const auto* entry = StringMap<CMapStringToOb>::Find(*this, key, bucket, hash);
    if (!entry) return FALSE;
    actual = entry->key.GetString();
    return TRUE;
}
void CMapStringToOb::GetNextAssoc(POSITION& position, CString& key, CObject*& value) const {
    const auto* entry = StringMap<CMapStringToOb>::Advance(*this, position);
    key = entry->key;
    value = entry->value;
}
void CMapStringToOb::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(m_nCount);
        for (auto* entry = StringMap<CMapStringToOb>::First(*this); entry; entry = StringMap<CMapStringToOb>::Next(*this, entry))
            ar << entry->key << entry->value;
    } else {
        for (auto remaining = ar.ReadCount(); remaining; --remaining) {
            CString key;
            CObject* value = nullptr;
            ar >> key >> value;
            SetAt(key, value);
        }
    }
}
