// CStringList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
namespace {
struct StringListOffsets : CStringList {
    static constexpr std::size_t Count() { return offsetof(StringListOffsets, m_nCount); }
    static constexpr std::size_t BlockSize() { return offsetof(StringListOffsets, m_nBlockSize); }
};
static_assert(StringListOffsets::Count() == 0x18);
static_assert(StringListOffsets::BlockSize() == 0x30);
struct StringListHeader {
    void* vft;
    ListNodeSnapshot<CString>* head;
    ListNodeSnapshot<CString>* tail;
    INT_PTR count;
    ListNodeSnapshot<CString>* free;
    void* blocks;
    INT_PTR blockSize;
};
static_assert(sizeof(StringListHeader) == sizeof(CStringList));
static_assert(offsetof(StringListHeader, count) == 0x18);
static_assert(offsetof(StringListHeader, blockSize) == 0x30);
}
IMPLEMENT_SERIAL(CStringList,CObject,0)

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Symbol: ??0CStringList@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CStringList__QEAA__J_Z, CStringList, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CStringList@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CStringList__UEAA_XZ, CStringList)
#undef OPENMFC_WRAP_DTOR
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? pThis->AddHead(value).pNode : nullptr; }
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" void* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? pThis->AddHead(value).pNode : nullptr; }
// Symbol: ?AddHead@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? pThis->AddTail(value).pNode : nullptr; }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" void* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? pThis->AddTail(value).pNode : nullptr; }
// Symbol: ?AddTail@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CStringList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CStringList__SAPEAVCObject__XZ, CStringList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CStringList@@QEBAPEAU__POSITION@@PEB_WPEAU2@@Z
extern "C" void* MS_ABI impl__Find_CStringList__QEBAPEAU__POSITION__PEB_WPEAU2__Z(const CStringList* pThis, const wchar_t* value, CStringList::POSITION pStartAfter) { return pThis ? pThis->Find(value, pStartAfter).pNode : nullptr; }
// Symbol: ?FindIndex@CStringList@@QEBAPEAU__POSITION@@_J@Z
extern "C" void* MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(const CStringList* pThis, long long nIndex) { return pThis ? pThis->FindIndex(nIndex).pNode : nullptr; }
// Symbol: ?FreeNode@CStringList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(CStringList* pThis, void* pNode) {
    auto& header = *reinterpret_cast<StringListHeader*>(pThis);
    auto* node = static_cast<ListNodeSnapshot<CString>*>(pNode);
    node->data.~CString();
    node->pNext = header.free; header.free = node;
    if (!--header.count) pThis->RemoveAll();
}
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CStringList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CStringList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CStringList__SAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, CStringList::POSITION pPos, const CString& value) { return pThis ? pThis->InsertAfter(pPos, value).pNode : nullptr; }
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" void* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, CStringList::POSITION pPos, const wchar_t* value) { return pThis ? pThis->InsertAfter(pPos, value).pNode : nullptr; }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, CStringList::POSITION pPos, const CString& value) { return pThis ? pThis->InsertBefore(pPos, value).pNode : nullptr; }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" void* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, CStringList::POSITION pPos, const wchar_t* value) { return pThis ? pThis->InsertBefore(pPos, value).pNode : nullptr; }
// Symbol: ?NewNode@CStringList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(CStringList* pThis, void* pPrev, void* pNext) {
    auto& header = *reinterpret_cast<StringListHeader*>(pThis);
    if (!header.free) {
        auto count = static_cast<std::size_t>(header.blockSize);
        auto* block = static_cast<unsigned char*>(::operator new(8 + count * sizeof(ListNodeSnapshot<CString>)));
        *reinterpret_cast<void**>(block) = header.blocks; header.blocks = block;
        auto* nodes = reinterpret_cast<ListNodeSnapshot<CString>*>(block + 8);
        while (count) { auto* node = &nodes[--count]; node->pNext = header.free; header.free = node; }
    }
    auto* node = header.free; header.free = node->pNext;
    node->pPrev = static_cast<ListNodeSnapshot<CString>*>(pPrev);
    node->pNext = static_cast<ListNodeSnapshot<CString>*>(pNext);
    new (&node->data) CString;
    ++header.count;
    return node;
}
// Symbol: ?RemoveAll@CStringList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CStringList__QEAAXXZ(CStringList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CStringList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__RemoveAt_CStringList__QEAAXPEAU__POSITION___Z(CStringList* pThis, CStringList::POSITION pPos) { if (pThis) pThis->RemoveAt(pPos); }
// Symbol: ?RemoveHead@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void MS_ABI impl__RemoveHead_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveHead() : CString()); }
// Symbol: ?RemoveTail@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void MS_ABI impl__RemoveTail_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveTail() : CString()); }
// Symbol: ?Serialize@CStringList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringList__UEAAXAEAVCArchive___Z(CStringList* pThis, CArchive& ar) { if (pThis) pThis->CStringList::Serialize(ar); }
// Retail 0x2322d0: CStringList shares CList<CString>'s native header/nodes.
namespace {
using NativeStrings = CList<CString, const CString&>;
NativeStrings& Native(CStringList* list) { return *reinterpret_cast<NativeStrings*>(list); }
const NativeStrings& Native(const CStringList* list) { return *reinterpret_cast<const NativeStrings*>(list); }
}
CStringList::CStringList(INT_PTR blockSize) : m_pNodeHead(nullptr), m_pNodeTail(nullptr), m_nCount(0),
    m_pNodeFree(nullptr), m_pBlocks(nullptr), m_nBlockSize(blockSize) {}
CStringList::~CStringList() { Native(this).RemoveAll(); }
INT_PTR CStringList::GetCount() const { return m_nCount; }
BOOL CStringList::IsEmpty() const { return m_nCount == 0; }
CString& CStringList::GetHead() { return Native(this).GetHead(); }
CString CStringList::GetHead() const { return Native(this).GetHead(); }
CString& CStringList::GetTail() { return Native(this).GetTail(); }
CString CStringList::GetTail() const { return Native(this).GetTail(); }
CStringList::POSITION CStringList::GetHeadPosition() const { return Native(this).GetHeadPosition(); }
CStringList::POSITION CStringList::GetTailPosition() const { return Native(this).GetTailPosition(); }
CString& CStringList::GetNext(POSITION& pos) { return Native(this).GetNext(pos); }
CString CStringList::GetNext(POSITION& pos) const { return Native(this).GetNext(pos); }
CString& CStringList::GetPrev(POSITION& pos) { return Native(this).GetPrev(pos); }
CString CStringList::GetPrev(POSITION& pos) const { return Native(this).GetPrev(pos); }
CString CStringList::GetAt(POSITION pos) const { return Native(this).GetAt(pos); }
void CStringList::SetAt(POSITION pos, const CString& value) { Native(this).SetAt(pos, value); }
void CStringList::RemoveAt(POSITION pos) { Native(this).RemoveAt(pos); if (!m_nCount) Native(this).RemoveAll(); }
CStringList::POSITION CStringList::FindIndex(INT_PTR index) const { return index < 0 ? POSITION(nullptr) : Native(this).FindIndex(index); }
CStringList::POSITION CStringList::Find(const CString& value, POSITION after) const { return Native(this).Find(value, after); }
CStringList::POSITION CStringList::Find(const wchar_t* value, POSITION after) const { return Find(CString(value), after); }
CStringList::POSITION CStringList::AddHead(const CString& value) { Native(this).AddHead(value); return GetHeadPosition(); }
CStringList::POSITION CStringList::AddHead(const wchar_t* value) { return AddHead(CString(value)); }
CStringList::POSITION CStringList::AddTail(const CString& value) { Native(this).AddTail(value); return GetTailPosition(); }
CStringList::POSITION CStringList::AddTail(const wchar_t* value) { return AddTail(CString(value)); }
void CStringList::AddHead(CStringList* other) { if (other && other != this) Native(this).AddHead(&Native(other)); }
void CStringList::AddTail(CStringList* other) { if (other && other != this) Native(this).AddTail(&Native(other)); }
CString CStringList::RemoveHead() { CString value = Native(this).RemoveHead(); if (!m_nCount) Native(this).RemoveAll(); return value; }
CString CStringList::RemoveTail() { CString value = Native(this).RemoveTail(); if (!m_nCount) Native(this).RemoveAll(); return value; }
CStringList::POSITION CStringList::InsertBefore(POSITION pos, const CString& value) {
    if (pos == POSITION(nullptr)) return AddHead(value);
    Native(this).InsertBefore(pos, value); Native(this).GetPrev(pos); return pos;
}
CStringList::POSITION CStringList::InsertBefore(POSITION pos, const wchar_t* value) { return InsertBefore(pos, CString(value)); }
CStringList::POSITION CStringList::InsertAfter(POSITION pos, const CString& value) {
    if (pos == POSITION(nullptr)) return AddTail(value);
    Native(this).InsertAfter(pos, value); Native(this).GetNext(pos); return pos;
}
CStringList::POSITION CStringList::InsertAfter(POSITION pos, const wchar_t* value) { return InsertAfter(pos, CString(value)); }
void CStringList::RemoveAll() { Native(this).RemoveAll(); }
void CStringList::Serialize(CArchive& ar) { Native(this).NativeStrings::Serialize(ar); }
extern "C" void* MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION___J_Z(const CStringList* pThis, long long nIndex) { return impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(pThis, nIndex); }
