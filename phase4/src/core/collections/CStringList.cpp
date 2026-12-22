// CStringList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
IMPLEMENT_SERIAL(CStringList, CObject, 0)
OPENMFC_DEFINE_LIST_METHODS(CStringList, CString, const CString&)

void CStringList::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(GetCount());
        for (auto pos = GetHeadPosition(); pos.pNode; ) ar << GetNext(pos);
    } else {
        for (auto remaining = ar.ReadCount(); remaining; --remaining) {
            CString value;
            ar >> value;
            AddTail(value);
        }
    }
}

CStringList::POSITION CStringList::Find(const wchar_t* value, POSITION after) const {
    return Find(NormalizeStringKey(value), after);
}
CStringList::POSITION CStringList::AddHead(const wchar_t* value) {
    return AddHead(NormalizeStringKey(value));
}
CStringList::POSITION CStringList::AddTail(const wchar_t* value) {
    return AddTail(NormalizeStringKey(value));
}
CStringList::POSITION CStringList::InsertBefore(POSITION pos, const wchar_t* value) {
    return InsertBefore(pos, NormalizeStringKey(value));
}
CStringList::POSITION CStringList::InsertAfter(POSITION pos, const wchar_t* value) {
    return InsertAfter(pos, NormalizeStringKey(value));
}

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CStringList@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CStringList__QEAA__J_Z, CStringList, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CStringList@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CStringList__UEAA_XZ, CStringList)
#undef OPENMFC_WRAP_DTOR
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" __POSITION* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CStringList* pThis, const CString& value) {
    return pThis ? NativePosition(pThis->AddHead(value)) : nullptr;
}
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" __POSITION* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__PEB_W_Z(
    CStringList* pThis, const wchar_t* value) {
    return pThis ? NativePosition(pThis->AddHead(value)) : nullptr;
}
// Symbol: ?AddHead@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" __POSITION* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CStringList* pThis, const CString& value) {
    return pThis ? NativePosition(pThis->AddTail(value)) : nullptr;
}
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" __POSITION* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__PEB_W_Z(
    CStringList* pThis, const wchar_t* value) {
    return pThis ? NativePosition(pThis->AddTail(value)) : nullptr;
}
// Symbol: ?AddTail@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CStringList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CStringList__SAPEAVCObject__XZ, CStringList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CStringList@@QEBAPEAU__POSITION@@PEB_WPEAU2@@Z
extern "C" __POSITION* MS_ABI impl__Find_CStringList__QEBAPEAU__POSITION__PEB_WPEAU2__Z(
    const CStringList* pThis, const wchar_t* value, __POSITION* pStartAfter) {
    return pThis ? NativePosition(pThis->Find(value, ListPosition<CStringList>(pStartAfter))) : nullptr;
}
// Symbol: ?FindIndex@CStringList@@QEBAPEAU__POSITION@@_J@Z
extern "C" __POSITION* MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION___J_Z(
    const CStringList* pThis, long long nIndex) {
    return pThis ? NativePosition(pThis->FindIndex(nIndex)) : nullptr;
}
// Symbol: ?FreeNode@CStringList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(CStringList* /*pThis*/, void* pNode) { delete static_cast<ListNodeSnapshot<CString>*>(pNode); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CStringList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CStringList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CStringList__SAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" __POSITION* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CStringList* pThis, __POSITION* pPos, const CString& value) {
    return pThis ? NativePosition(pThis->InsertAfter(ListPosition<CStringList>(pPos), value)) : nullptr;
}
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" __POSITION* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(
    CStringList* pThis, __POSITION* pPos, const wchar_t* value) {
    return pThis ? NativePosition(pThis->InsertAfter(ListPosition<CStringList>(pPos), value)) : nullptr;
}
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" __POSITION* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CStringList* pThis, __POSITION* pPos, const CString& value) {
    return pThis ? NativePosition(pThis->InsertBefore(ListPosition<CStringList>(pPos), value)) : nullptr;
}
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" __POSITION* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(
    CStringList* pThis, __POSITION* pPos, const wchar_t* value) {
    return pThis ? NativePosition(pThis->InsertBefore(ListPosition<CStringList>(pPos), value)) : nullptr;
}
// Symbol: ?NewNode@CStringList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(CStringList* /*pThis*/, void* pPrev, void* pNext) { auto* node = new ListNodeSnapshot<CString>(); node->pPrev = static_cast<ListNodeSnapshot<CString>*>(pPrev); node->pNext = static_cast<ListNodeSnapshot<CString>*>(pNext); return node; }
// Symbol: ?RemoveAll@CStringList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CStringList__QEAAXXZ(CStringList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CStringList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__RemoveAt_CStringList__QEAAXPEAU__POSITION___Z(
    CStringList* pThis, __POSITION* pPos) {
    if (pThis && pPos) pThis->RemoveAt(ListPosition<CStringList>(pPos));
}
// Symbol: ?RemoveHead@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveHead_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveHead() : CString()); return ret; }
// Symbol: ?RemoveTail@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveTail_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveTail() : CString()); return ret; }
// Symbol: ?Serialize@CStringList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringList__UEAAXAEAVCArchive___Z(CStringList* pThis, CArchive& ar) { if (pThis) pThis->CStringList::Serialize(ar); }
