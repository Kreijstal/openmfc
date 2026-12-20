// CObList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"

IMPLEMENT_SERIAL(CObList, CObject, 0)
OPENMFC_DEFINE_LIST_METHODS(CObList, CObject*, CObject*)

void CObList::Serialize(CArchive& ar) {
    // Archive object references preserve class information, null entries
    // and aliases. The general CList serializer would copy pointer bytes.
    // Do not hold the collection mutex across user Serialize callbacks.
    if (ar.IsStoring()) {
        ar.WriteCount(GetCount());
        for (auto pos = GetHeadPosition(); pos.pNode; )
            ar.WriteObject(GetNext(pos));
    } else {
        for (auto remaining = ar.ReadCount(); remaining; --remaining)
            AddTail(ar.ReadObject(nullptr));
    }
}

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CObList@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CObList__QEAA__J_Z, CObList, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CObList@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CObList__UEAA_XZ, CObList)
#undef OPENMFC_WRAP_DTOR
// Symbol: ?AddHead@CObList@@QEAAPEAU__POSITION@@PEAVCObject@@@Z
extern "C" __POSITION* MS_ABI impl__AddHead_CObList__QEAAPEAU__POSITION__PEAVCObject___Z(
    CObList* pThis, CObject* value) {
    return pThis ? NativePosition(pThis->AddHead(value)) : nullptr;
}
// Symbol: ?AddHead@CObList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CObList__QEAAXPEAV1__Z(CObList* pThis, CObList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CObList@@QEAAPEAU__POSITION@@PEAVCObject@@@Z
extern "C" __POSITION* MS_ABI impl__AddTail_CObList__QEAAPEAU__POSITION__PEAVCObject___Z(
    CObList* pThis, CObject* value) {
    return pThis ? NativePosition(pThis->AddTail(value)) : nullptr;
}
// Symbol: ?AddTail@CObList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CObList__QEAAXPEAV1__Z(CObList* pThis, CObList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CObList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CObList__SAPEAVCObject__XZ, CObList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CObList@@QEBAPEAU__POSITION@@PEAVCObject@@PEAU2@@Z
extern "C" __POSITION* MS_ABI impl__Find_CObList__QEBAPEAU__POSITION__PEAVCObject__PEAU2__Z(
    const CObList* pThis, CObject* value, __POSITION* pStartAfter) {
    return pThis ? NativePosition(pThis->Find(value, ListPosition<CObList>(pStartAfter))) : nullptr;
}
// Symbol: ?FindIndex@CObList@@QEBAPEAU__POSITION@@_J@Z
extern "C" __POSITION* MS_ABI impl__FindIndex_CObList__QEBAPEAU__POSITION___J_Z(
    const CObList* pThis, long long nIndex) {
    return pThis ? NativePosition(pThis->FindIndex(nIndex)) : nullptr;
}
// Symbol: ?FreeNode@CObList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CObList__IEAAXPEAUCNode_1___Z(CObList* /*pThis*/, void* pNode) { delete static_cast<ListNodeSnapshot<CObject*>*>(pNode); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CObList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CObList__UEBAPEAUCRuntimeClass__XZ, CObList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CObList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CObList__SAPEAUCRuntimeClass__XZ, CObList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CObList@@QEAAPEAU__POSITION@@PEAU2@PEAVCObject@@@Z
extern "C" __POSITION* MS_ABI impl__InsertAfter_CObList__QEAAPEAU__POSITION__PEAU2_PEAVCObject___Z(
    CObList* pThis, __POSITION* pPos, CObject* value) {
    return pThis ? NativePosition(pThis->InsertAfter(ListPosition<CObList>(pPos), value)) : nullptr;
}
// Symbol: ?InsertBefore@CObList@@QEAAPEAU__POSITION@@PEAU2@PEAVCObject@@@Z
extern "C" __POSITION* MS_ABI impl__InsertBefore_CObList__QEAAPEAU__POSITION__PEAU2_PEAVCObject___Z(
    CObList* pThis, __POSITION* pPos, CObject* value) {
    return pThis ? NativePosition(pThis->InsertBefore(ListPosition<CObList>(pPos), value)) : nullptr;
}
// Symbol: ?NewNode@CObList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CObList__IEAAPEAUCNode_1__PEAU21_0_Z(CObList* /*pThis*/, void* pPrev, void* pNext) { auto* node = new ListNodeSnapshot<CObject*>(); node->pPrev = static_cast<ListNodeSnapshot<CObject*>*>(pPrev); node->pNext = static_cast<ListNodeSnapshot<CObject*>*>(pNext); return node; }
// Symbol: ?RemoveAll@CObList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CObList__QEAAXXZ(CObList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CObList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__RemoveAt_CObList__QEAAXPEAU__POSITION___Z(
    CObList* pThis, __POSITION* pPos) {
    if (pThis && pPos) pThis->RemoveAt(ListPosition<CObList>(pPos));
}
// Symbol: ?RemoveHead@CObList@@QEAAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__RemoveHead_CObList__QEAAPEAVCObject__XZ(CObList* pThis) { return pThis ? pThis->RemoveHead() : nullptr; }
// Symbol: ?RemoveTail@CObList@@QEAAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__RemoveTail_CObList__QEAAPEAVCObject__XZ(CObList* pThis) { return pThis ? pThis->RemoveTail() : nullptr; }
// Symbol: ?Serialize@CObList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CObList__UEAAXAEAVCArchive___Z(CObList* pThis, CArchive& ar) { if (pThis) pThis->CObList::Serialize(ar); }
