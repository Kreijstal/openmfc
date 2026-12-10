// CStringList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
// Native CStringList: ctor 0x2322d0, FreeNode 0x232460, Serialize 0x232a40.
// Retail POSITION is a node pointer, returned in RAX, not the C++ helper
// POSITION aggregate (which has a hidden result-buffer parameter).
static CStringList::POSITION ListPosition(void* raw) {
    CStringList::POSITION position(nullptr); std::memcpy(&position,&raw,sizeof(raw)); return position;
}
IMPLEMENT_SERIAL(CStringList,CObject,0)

#define OPENMFC_WRAP_CTOR1(fn_name, class_name, arg_type) extern "C" void* MS_ABI fn_name(class_name* pThis, arg_type arg0) { return pThis ? new (pThis) class_name(arg0) : nullptr; }
// Retail mfc140u RVA 0x2322d0.
// Symbol: ??0CStringList@@QEAA@_J@Z
OPENMFC_WRAP_CTOR1(impl___0CStringList__QEAA__J_Z, CStringList, long long)
#undef OPENMFC_WRAP_CTOR1
#define OPENMFC_WRAP_DTOR(fn_name, class_name) extern "C" void MS_ABI fn_name(class_name* pThis) { if (pThis) pThis->class_name::~class_name(); }
// Symbol: ??1CStringList@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CStringList__UEAA_XZ, CStringList)
#undef OPENMFC_WRAP_DTOR
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? (pThis->AddHead(value)).pNode : nullptr; }
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" void* MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? (pThis->AddHead(value)).pNode : nullptr; }
// Symbol: ?AddHead@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? (pThis->AddTail(value)).pNode : nullptr; }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" void* MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? (pThis->AddTail(value)).pNode : nullptr; }
// Symbol: ?AddTail@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CStringList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CStringList__SAPEAVCObject__XZ, CStringList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CStringList@@QEBAPEAU__POSITION@@PEB_WPEAU2@@Z
extern "C" void* MS_ABI impl__Find_CStringList__QEBAPEAU__POSITION__PEB_WPEAU2__Z(const CStringList* pThis, const wchar_t* value, void* pStartAfter) { return pThis ? (pThis->Find(value, ListPosition(pStartAfter))).pNode : nullptr; }
// Retail mfc140u RVA 0x232130.
// Symbol: ?FindIndex@CStringList@@QEBAPEAU__POSITION@@_J@Z
extern "C" void* MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(const CStringList* pThis, long long nIndex) { return pThis ? (pThis->FindIndex(nIndex)).pNode : nullptr; }
// Symbol: ?FreeNode@CStringList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(CStringList* pThis, void* pNode) { pThis->ReleaseNode(pNode); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CStringList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CStringList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CStringList__SAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, void* pPos, const CString& value) { return pThis ? (pThis->InsertAfter(ListPosition(pPos), value)).pNode : nullptr; }
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" void* MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, void* pPos, const wchar_t* value) { return pThis ? (pThis->InsertAfter(ListPosition(pPos), value)).pNode : nullptr; }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, void* pPos, const CString& value) { return pThis ? (pThis->InsertBefore(ListPosition(pPos), value)).pNode : nullptr; }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" void* MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, void* pPos, const wchar_t* value) { return pThis ? (pThis->InsertBefore(ListPosition(pPos), value)).pNode : nullptr; }
// Symbol: ?NewNode@CStringList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(CStringList* pThis, void* pPrev, void* pNext) { return pThis->AllocateNode(pPrev,pNext); }
// Symbol: ?RemoveAll@CStringList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CStringList__QEAAXXZ(CStringList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CStringList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__RemoveAt_CStringList__QEAAXPEAU__POSITION___Z(CStringList* pThis, void* pPos) { if (pThis && pPos) pThis->RemoveAt(ListPosition(pPos)); }
// Symbol: ?RemoveHead@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveHead_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveHead() : CString()); return ret; }
// Symbol: ?RemoveTail@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveTail_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveTail() : CString()); return ret; }
// Retail mfc140u RVA 0x232a40.
// Symbol: ?Serialize@CStringList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringList__UEAAXAEAVCArchive___Z(CStringList* pThis, CArchive& ar) { if (pThis) pThis->CStringList::Serialize(ar); }
CStringList::CStringList(INT_PTR nBlockSize)
    : m_pNodeHead(nullptr), m_pNodeTail(nullptr), m_nCount(0),
      m_pNodeFree(nullptr), m_pBlocks(nullptr), m_nBlockSize(nBlockSize) {
}

CStringList::~CStringList() {
    RemoveAll();
}

CStringList::CNode* CStringList::NewNode(CNode* pPrev, CNode* pNext) {
    if (m_pNodeFree == nullptr) {
        const auto count = static_cast<size_t>(m_nBlockSize);
        if (count > (SIZE_MAX - sizeof(CBlock)) / sizeof(CNode)) AfxThrowMemoryException();
        const size_t blockSize = sizeof(CBlock) + count * sizeof(CNode);
        CBlock* pNewBlock = (CBlock*)malloc(blockSize);
        if (!pNewBlock) AfxThrowMemoryException();
        pNewBlock->pNext = m_pBlocks;
        m_pBlocks = pNewBlock;

        // Chain the new nodes onto the free list
        CNode* pNode = (CNode*)(pNewBlock + 1);
        for (INT_PTR i = 0; i < m_nBlockSize - 1; i++) {
            pNode[i].pNext = &pNode[i + 1];
        }
        pNode[m_nBlockSize - 1].pNext = nullptr;
        m_pNodeFree = pNode;
    }

    CNode* pNode = m_pNodeFree;
    m_pNodeFree = m_pNodeFree->pNext;

    pNode->pPrev = pPrev;
    pNode->pNext = pNext;
    new (&pNode->data) CString();
    m_nCount++;

    return pNode;
}

CString& CStringList::GetNext(POSITION& rPosition) {
    CNode* pNode = rPosition.pNode;
    rPosition.pNode = pNode->pNext;
    return pNode->data;
}

CString CStringList::GetNext(POSITION& rPosition) const {
    CNode* pNode = rPosition.pNode;
    rPosition.pNode = pNode->pNext;
    return pNode->data;
}

CString& CStringList::GetPrev(POSITION& rPosition) {
    CNode* pNode = rPosition.pNode;
    rPosition.pNode = pNode->pPrev;
    return pNode->data;
}

CString CStringList::GetPrev(POSITION& rPosition) const {
    CNode* pNode = rPosition.pNode;
    rPosition.pNode = pNode->pPrev;
    return pNode->data;
}

CString CStringList::GetAt(POSITION position) const {
    return position.pNode->data;
}

void CStringList::SetAt(POSITION pos, const CString& newElement) {
    pos.pNode->data = newElement;
}

void CStringList::RemoveAt(POSITION position) {
    CNode* pNode = position.pNode;

    if (pNode->pPrev != nullptr)
        pNode->pPrev->pNext = pNode->pNext;
    else
        m_pNodeHead = pNode->pNext;

    if (pNode->pNext != nullptr)
        pNode->pNext->pPrev = pNode->pPrev;
    else
        m_pNodeTail = pNode->pPrev;

    pNode->data.~CString();
    pNode->pNext = m_pNodeFree;
    m_pNodeFree = pNode;
    if (--m_nCount==0) RemoveAll();
}

CStringList::POSITION CStringList::FindIndex(INT_PTR nIndex) const {
    if (nIndex >= m_nCount || nIndex < 0)
        return POSITION(nullptr);

    CNode* pNode = m_pNodeHead;
    for (INT_PTR i = 0; i < nIndex; i++)
        pNode = pNode->pNext;
    return POSITION(pNode);
}

CStringList::POSITION CStringList::Find(const CString& searchValue, POSITION startAfter) const {
    CNode* pNode = (startAfter.pNode != nullptr) ? startAfter.pNode->pNext : m_pNodeHead;
    while (pNode != nullptr) {
        if (pNode->data == searchValue)
            return POSITION(pNode);
        pNode = pNode->pNext;
    }
    return POSITION(nullptr);
}

CStringList::POSITION CStringList::AddHead(const CString& newElement) {
    CNode* pNewNode = NewNode(nullptr, m_pNodeHead);
    pNewNode->data = newElement;
    if (m_pNodeHead != nullptr)
        m_pNodeHead->pPrev = pNewNode;
    else
        m_pNodeTail = pNewNode;
    m_pNodeHead = pNewNode;
    return POSITION(m_pNodeHead);
}

CStringList::POSITION CStringList::AddTail(const CString& newElement) {
    CNode* pNewNode = NewNode(m_pNodeTail, nullptr);
    pNewNode->data = newElement;
    if (m_pNodeTail != nullptr)
        m_pNodeTail->pNext = pNewNode;
    else
        m_pNodeHead = pNewNode;
    m_pNodeTail = pNewNode;
    return POSITION(m_pNodeTail);
}

void CStringList::AddHead(CStringList* pNewList) {
    POSITION pos = pNewList->GetTailPosition();
    while (pos != nullptr)
        AddHead(pNewList->GetPrev(pos));
}

void CStringList::AddTail(CStringList* pNewList) {
    POSITION pos = pNewList->GetHeadPosition();
    while (pos != nullptr)
        AddTail(pNewList->GetNext(pos));
}

CString CStringList::RemoveHead() {
    CNode* pOldNode = m_pNodeHead;
    CString returnValue = pOldNode->data;

    m_pNodeHead = pOldNode->pNext;
    if (m_pNodeHead != nullptr)
        m_pNodeHead->pPrev = nullptr;
    else
        m_pNodeTail = nullptr;

    pOldNode->data.~CString();
    pOldNode->pNext = m_pNodeFree;
    m_pNodeFree = pOldNode;
    if (--m_nCount==0) RemoveAll();

    return returnValue;
}

CString CStringList::RemoveTail() {
    CNode* pOldNode = m_pNodeTail;
    CString returnValue = pOldNode->data;

    m_pNodeTail = pOldNode->pPrev;
    if (m_pNodeTail != nullptr)
        m_pNodeTail->pNext = nullptr;
    else
        m_pNodeHead = nullptr;

    pOldNode->data.~CString();
    pOldNode->pNext = m_pNodeFree;
    m_pNodeFree = pOldNode;
    if (--m_nCount==0) RemoveAll();

    return returnValue;
}

CStringList::POSITION CStringList::InsertBefore(POSITION position, const CString& newElement) {
    if (position.pNode == nullptr) {
        return AddHead(newElement); // retail 0x23287a
    }

    CNode* pOldNode = position.pNode;
    CNode* pNewNode = NewNode(pOldNode->pPrev, pOldNode);
    pNewNode->data = newElement;

    if (pOldNode->pPrev != nullptr)
        pOldNode->pPrev->pNext = pNewNode;
    else
        m_pNodeHead = pNewNode;
    pOldNode->pPrev = pNewNode;
    return POSITION(pNewNode);
}

CStringList::POSITION CStringList::InsertAfter(POSITION position, const CString& newElement) {
    if (position.pNode == nullptr) {
        return AddTail(newElement); // retail 0x23294a
    }

    CNode* pOldNode = position.pNode;
    CNode* pNewNode = NewNode(pOldNode, pOldNode->pNext);
    pNewNode->data = newElement;

    if (pOldNode->pNext != nullptr)
        pOldNode->pNext->pPrev = pNewNode;
    else
        m_pNodeTail = pNewNode;
    pOldNode->pNext = pNewNode;
    return POSITION(pNewNode);
}

void CStringList::RemoveAll() {
    CNode* pNode = m_pNodeHead;
    while (pNode != nullptr) {
        CNode* pNext = pNode->pNext;
        pNode->data.~CString();
        pNode = pNext;
    }
    m_pNodeHead = m_pNodeTail = m_pNodeFree = nullptr;
    m_nCount = 0;
    while (m_pBlocks) {
        auto* next = m_pBlocks->pNext;
        free(m_pBlocks);
        m_pBlocks = next;
    }
}

void CStringList::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        ar.WriteCount(m_nCount);
        for (CNode* node = m_pNodeHead; node; node = node->pNext)
            SerializeElements(ar, &node->data, 1);
    } else {
        const auto count = ar.ReadCount();
        for (ULONGLONG i = 0; i < count; ++i) {
            CString value{};
            SerializeElements(ar, &value, 1);
            AddTail(value);
        }
    }
}


BOOL CStringList::IsEmpty() const { return !m_nCount; }
INT_PTR CStringList::GetCount() const { return m_nCount; }
CString& CStringList::GetHead() { return m_pNodeHead->data; }
CString CStringList::GetHead() const { return m_pNodeHead->data; }
CString& CStringList::GetTail() { return m_pNodeTail->data; }
CString CStringList::GetTail() const { return m_pNodeTail->data; }
CStringList::POSITION CStringList::GetHeadPosition() const { return POSITION(m_pNodeHead); }
CStringList::POSITION CStringList::GetTailPosition() const { return POSITION(m_pNodeTail); }
CStringList::POSITION CStringList::AddHead(const wchar_t* v) { return AddHead(CString(v)); }
CStringList::POSITION CStringList::AddTail(const wchar_t* v) { return AddTail(CString(v)); }
CStringList::POSITION CStringList::Find(const wchar_t* v,POSITION p) const { return Find(CString(v),p); }
CStringList::POSITION CStringList::InsertBefore(POSITION p,const wchar_t* v) { return InsertBefore(p,CString(v)); }
CStringList::POSITION CStringList::InsertAfter(POSITION p,const wchar_t* v) { return InsertAfter(p,CString(v)); }
void CStringList::ReleaseNode(void* raw) {
    auto* p=static_cast<CNode*>(raw); p->data.~CString(); p->pNext=m_pNodeFree; m_pNodeFree=p;
    if (--m_nCount==0) RemoveAll();
}
extern "C" void* MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION___J_Z(const CStringList* pThis, long long nIndex) { return impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(pThis, nIndex); }
