// CObList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"

IMPLEMENT_SERIAL(CObList, CObject, 0)
// Retail CObList (0x38): use its own nodes, CPlex chain and count. This is
// needed by inline retail tasks-pane constructors and inline client list walks.
namespace {
using ObListStorage = CList<CObject*, CObject*>;
struct ObListAccess : ObListStorage {
    using ObListStorage::m_pNodeHead;
    using ObListStorage::m_pNodeTail;
    void* AllocateNode(void* prev, void* next) {
        // Retail 0x231d60: allocate a CPlex block, then pop the native free list.
        if (!m_pNodeFree) {
            size_t count = static_cast<size_t>(m_nBlockSize);
            if (count > (SIZE_MAX - sizeof(CBlock)) / sizeof(CNode)) AfxThrowMemoryException();
            auto* block = static_cast<CBlock*>(malloc(sizeof(CBlock) + count * sizeof(CNode)));
            if (!block) AfxThrowMemoryException();
            block->pNext = m_pBlocks; m_pBlocks = block;
            auto* nodes = reinterpret_cast<CNode*>(block + 1);
            for (size_t i = count; i; --i) { nodes[i - 1].pNext = m_pNodeFree; m_pNodeFree = nodes + i - 1; }
        }
        auto* node = m_pNodeFree; m_pNodeFree = node->pNext;
        node->pPrev = static_cast<CNode*>(prev); node->pNext = static_cast<CNode*>(next);
        node->data = nullptr; ++m_nCount;
        return node;
    }
    void ReleaseNode(void* raw) {
        auto* node = static_cast<CNode*>(raw);
        node->pNext = m_pNodeFree;
        m_pNodeFree = node;
        if (--m_nCount == 0) RemoveAll();
    }
};
static_assert(sizeof(ObListAccess) == 0x38 && sizeof(CObList) == 0x38);
ObListAccess& ObData(CObList* p) { return *reinterpret_cast<ObListAccess*>(p); }
const ObListAccess& ObData(const CObList* p) { return *reinterpret_cast<const ObListAccess*>(p); }
}
extern "C" void MS_ABI impl__RemoveAt_CObList__QEAAXPEAU__POSITION___Z(CObList*, decltype(CObList::POSITION(nullptr).pNode));
// Retail constructor/destructor 0x231cf0 / 0x231d40.
CObList::CObList(INT_PTR block) : m_pNodeHead(nullptr), m_pNodeTail(nullptr), m_nCount(0),
    m_pNodeFree(nullptr), m_pBlocks(nullptr), m_nBlockSize(block) {}
CObList::~CObList() { RemoveAll(); }
void CObList::SyncNativeList() {} // Native members are already authoritative.
INT_PTR CObList::GetCount() const { return m_nCount; }
BOOL CObList::IsEmpty() const { return m_nCount == 0; }
CObject*& CObList::GetHead() { return ObData(this).GetHead(); }
CObject* CObList::GetHead() const { return ObData(this).GetHead(); }
CObject*& CObList::GetTail() { return ObData(this).GetTail(); }
CObject* CObList::GetTail() const { return ObData(this).GetTail(); }
CObList::POSITION CObList::GetHeadPosition() const { return ObData(this).GetHeadPosition(); }
CObList::POSITION CObList::GetTailPosition() const { return ObData(this).GetTailPosition(); }
CObject*& CObList::GetNext(POSITION& p) { return ObData(this).GetNext(p); }
CObject* CObList::GetNext(POSITION& p) const { return ObData(this).GetNext(p); }
CObject*& CObList::GetPrev(POSITION& p) { return ObData(this).GetPrev(p); }
CObject* CObList::GetPrev(POSITION& p) const { return ObData(this).GetPrev(p); }
CObject* CObList::GetAt(POSITION p) const { return ObData(this).GetAt(p); }
void CObList::SetAt(POSITION p, CObject* value) { ObData(this).SetAt(p, value); }
void CObList::RemoveAt(POSITION p) { impl__RemoveAt_CObList__QEAAXPEAU__POSITION___Z(this, p.pNode); }
CObList::POSITION CObList::FindIndex(INT_PTR index) const { return index < 0 ? POSITION(nullptr) : ObData(this).FindIndex(index); }
CObList::POSITION CObList::Find(CObject* value, POSITION after) const { return ObData(this).Find(value, after); }
CObList::POSITION CObList::AddHead(CObject* value) { ObData(this).AddHead(value); return GetHeadPosition(); }
CObList::POSITION CObList::AddTail(CObject* value) { ObData(this).AddTail(value); return GetTailPosition(); }
void CObList::AddHead(CObList* list) {
    if (!list || list == this) return;
    for (auto pos = list->GetTailPosition(); pos != POSITION(nullptr);) AddHead(list->GetPrev(pos));
}
void CObList::AddTail(CObList* list) {
    if (!list || list == this) return;
    for (auto pos = list->GetHeadPosition(); pos != POSITION(nullptr);) AddTail(list->GetNext(pos));
}
CObject* CObList::RemoveHead() { auto* value = ObData(this).RemoveHead(); if (IsEmpty()) RemoveAll(); return value; }
CObject* CObList::RemoveTail() { auto* value = ObData(this).RemoveTail(); if (IsEmpty()) RemoveAll(); return value; }
// Retail InsertBefore/After 0x232010/0x232070: null means head/tail respectively.
CObList::POSITION CObList::InsertBefore(POSITION p, CObject* value) {
    if (p == POSITION(nullptr)) return AddHead(value);
    ObData(this).InsertBefore(p, value); return POSITION(p.pNode->pPrev);
}
CObList::POSITION CObList::InsertAfter(POSITION p, CObject* value) {
    if (p == POSITION(nullptr)) return AddTail(value);
    ObData(this).InsertAfter(p, value); return POSITION(p.pNode->pNext);
}
void CObList::RemoveAll() { ObData(this).RemoveAll(); }
// Retail 0x232170 serializes objects, rather than the pointer bytes.
void CObList::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(GetCount());
        for (auto pos = GetHeadPosition(); pos != POSITION(nullptr);) ar.WriteObject(GetNext(pos));
    } else for (auto count = ar.ReadCount(); count; --count) AddTail(ar.ReadObject(nullptr));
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
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__AddHead_CObList__QEAAPEAU__POSITION__PEAVCObject___Z(CObList* pThis, CObject* value) { return pThis ? pThis->AddHead(value).pNode : nullptr; }
// Symbol: ?AddHead@CObList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CObList__QEAAXPEAV1__Z(CObList* pThis, CObList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CObList@@QEAAPEAU__POSITION@@PEAVCObject@@@Z
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__AddTail_CObList__QEAAPEAU__POSITION__PEAVCObject___Z(CObList* pThis, CObject* value) { return pThis ? pThis->AddTail(value).pNode : nullptr; }
// Symbol: ?AddTail@CObList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CObList__QEAAXPEAV1__Z(CObList* pThis, CObList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CObList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CObList__SAPEAVCObject__XZ, CObList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CObList@@QEBAPEAU__POSITION@@PEAVCObject@@PEAU2@@Z
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__Find_CObList__QEBAPEAU__POSITION__PEAVCObject__PEAU2__Z(const CObList* pThis, CObject* value, decltype(CObList::POSITION(nullptr).pNode) startAfter) { return pThis ? pThis->Find(value, startAfter).pNode : nullptr; }
// Symbol: ?FindIndex@CObList@@QEBAPEAU__POSITION@@_J@Z
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__FindIndex_CObList__QEBAPEAU__POSITION____J_Z(const CObList* pThis, long long nIndex) { return pThis ? pThis->FindIndex(nIndex).pNode : nullptr; }
// Symbol: ?FreeNode@CObList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CObList__IEAAXPEAUCNode_1___Z(CObList* pThis, void* pNode) { ObData(pThis).ReleaseNode(pNode); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CObList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CObList__UEBAPEAUCRuntimeClass__XZ, CObList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CObList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CObList__SAPEAUCRuntimeClass__XZ, CObList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CObList@@QEAAPEAU__POSITION@@PEAU2@PEAVCObject@@@Z
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__InsertAfter_CObList__QEAAPEAU__POSITION__PEAU2_PEAVCObject___Z(CObList* pThis, decltype(CObList::POSITION(nullptr).pNode) pos, CObject* value) { return pThis ? pThis->InsertAfter(pos, value).pNode : nullptr; }
// Symbol: ?InsertBefore@CObList@@QEAAPEAU__POSITION@@PEAU2@PEAVCObject@@@Z
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__InsertBefore_CObList__QEAAPEAU__POSITION__PEAU2_PEAVCObject___Z(CObList* pThis, decltype(CObList::POSITION(nullptr).pNode) pos, CObject* value) { return pThis ? pThis->InsertBefore(pos, value).pNode : nullptr; }
// Symbol: ?NewNode@CObList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CObList__IEAAPEAUCNode_1__PEAU21_0_Z(CObList* pThis, void* pPrev, void* pNext) { return ObData(pThis).AllocateNode(pPrev, pNext); }
// Symbol: ?RemoveAll@CObList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CObList__QEAAXXZ(CObList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CObList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__RemoveAt_CObList__QEAAXPEAU__POSITION___Z(CObList* pThis, decltype(CObList::POSITION(nullptr).pNode) pos) {
    if (!pThis) return;
    // Retail 0x2320d0: unlink both ends, recycle the node, free the empty list.
    if (!pos) impl__AfxThrowInvalidArgException__YAXXZ();
    auto& data = ObData(pThis);
    if (pos == data.m_pNodeHead) data.m_pNodeHead = pos->pNext;
    else pos->pPrev->pNext = pos->pNext;
    if (pos == data.m_pNodeTail) data.m_pNodeTail = pos->pPrev;
    else pos->pNext->pPrev = pos->pPrev;
    data.ReleaseNode(pos);
}
// Symbol: ?RemoveHead@CObList@@QEAAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__RemoveHead_CObList__QEAAPEAVCObject__XZ(CObList* pThis) { return pThis ? pThis->RemoveHead() : nullptr; }
// Symbol: ?RemoveTail@CObList@@QEAAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__RemoveTail_CObList__QEAAPEAVCObject__XZ(CObList* pThis) { return pThis ? pThis->RemoveTail() : nullptr; }
// Symbol: ?Serialize@CObList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CObList__UEAAXAEAVCArchive___Z(CObList* pThis, CArchive& ar) { if (pThis) pThis->CObList::Serialize(ar); }
extern "C" decltype(CObList::POSITION(nullptr).pNode) MS_ABI impl__FindIndex_CObList__QEBAPEAU__POSITION___J_Z(const CObList* pThis, long long nIndex) { return impl__FindIndex_CObList__QEBAPEAU__POSITION____J_Z(pThis, nIndex); }
