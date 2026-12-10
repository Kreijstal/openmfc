// CStringList — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/NativeCoreCollections.h"
#include "detail/RetailCoreVtables.h"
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
extern "C" CStringList::POSITION MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? pThis->AddHead(value) : CStringList::POSITION(nullptr); }
// Symbol: ?AddHead@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" CStringList::POSITION MS_ABI impl__AddHead_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? pThis->AddHead(value) : CStringList::POSITION(nullptr); }
// Symbol: ?AddHead@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddHead_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddHead(pNewList); }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" CStringList::POSITION MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, const CString& value) { return pThis ? pThis->AddTail(value) : CStringList::POSITION(nullptr); }
// Symbol: ?AddTail@CStringList@@QEAAPEAU__POSITION@@PEB_W@Z
extern "C" CStringList::POSITION MS_ABI impl__AddTail_CStringList__QEAAPEAU__POSITION__PEB_W_Z(CStringList* pThis, const wchar_t* value) { return pThis ? pThis->AddTail(value) : CStringList::POSITION(nullptr); }
// Symbol: ?AddTail@CStringList@@QEAAXPEAV1@@Z
extern "C" void MS_ABI impl__AddTail_CStringList__QEAAXPEAV1__Z(CStringList* pThis, CStringList* pNewList) { if (pThis) pThis->AddTail(pNewList); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) extern "C" CObject* MS_ABI fn_name() { return class_name::CreateObject(); }
// Symbol: ?CreateObject@CStringList@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CStringList__SAPEAVCObject__XZ, CStringList)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?Find@CStringList@@QEBAPEAU__POSITION@@PEB_WPEAU2@@Z
extern "C" CStringList::POSITION MS_ABI impl__Find_CStringList__QEBAPEAU__POSITION__PEB_WPEAU2__Z(const CStringList* pThis, const wchar_t* value, CStringList::POSITION pStartAfter) { return pThis ? pThis->Find(value, pStartAfter) : CStringList::POSITION(nullptr); }
// Symbol: ?FindIndex@CStringList@@QEBAPEAU__POSITION@@_J@Z
extern "C" CStringList::POSITION MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(const CStringList* pThis, long long nIndex) { return pThis ? pThis->FindIndex(nIndex) : CStringList::POSITION(nullptr); }
// Symbol: ?FreeNode@CStringList@@IEAAXPEAUCNode@1@@Z
extern "C" void MS_ABI impl__FreeNode_CStringList__IEAAXPEAUCNode_1___Z(CStringList* pThis, void* pNode) { pThis->FreeNode(static_cast<CStringList::CNode*>(pNode)); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { return class_name::GetThisClass(); }
// Symbol: ?GetRuntimeClass@CStringList@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CStringList__UEBAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) extern "C" CRuntimeClass* MS_ABI fn_name() { return class_name::GetThisClass(); }
// Symbol: ?GetThisClass@CStringList@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CStringList__SAPEAUCRuntimeClass__XZ, CStringList)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" CStringList::POSITION MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, CStringList::POSITION pPos, const CString& value) { return pThis ? pThis->InsertAfter(pPos, value) : CStringList::POSITION(nullptr); }
// Symbol: ?InsertAfter@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" CStringList::POSITION MS_ABI impl__InsertAfter_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, CStringList::POSITION pPos, const wchar_t* value) { return pThis ? pThis->InsertAfter(pPos, value) : CStringList::POSITION(nullptr); }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" CStringList::POSITION MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringList* pThis, CStringList::POSITION pPos, const CString& value) { return pThis ? pThis->InsertBefore(pPos, value) : CStringList::POSITION(nullptr); }
// Symbol: ?InsertBefore@CStringList@@QEAAPEAU__POSITION@@PEAU2@PEB_W@Z
extern "C" CStringList::POSITION MS_ABI impl__InsertBefore_CStringList__QEAAPEAU__POSITION__PEAU2_PEB_W_Z(CStringList* pThis, CStringList::POSITION pPos, const wchar_t* value) { return pThis ? pThis->InsertBefore(pPos, value) : CStringList::POSITION(nullptr); }
// Symbol: ?NewNode@CStringList@@IEAAPEAUCNode@1@PEAU21@0@Z
extern "C" void* MS_ABI impl__NewNode_CStringList__IEAAPEAUCNode_1__PEAU21_0_Z(CStringList* pThis, void* pPrev, void* pNext) { return pThis->NewNode(static_cast<CStringList::CNode*>(pPrev),static_cast<CStringList::CNode*>(pNext)); }
// Symbol: ?RemoveAll@CStringList@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CStringList__QEAAXXZ(CStringList* pThis) { if (pThis) pThis->RemoveAll(); }
// Symbol: ?RemoveAt@CStringList@@QEAAXPEAU__POSITION@@@Z
extern "C" void MS_ABI impl__RemoveAt_CStringList__QEAAXPEAU__POSITION___Z(CStringList* pThis, CStringList::POSITION pPos) { if (pThis && pPos) pThis->RemoveAt(pPos); }
// Symbol: ?RemoveHead@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveHead_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveHead() : CString()); return ret; }
// Symbol: ?RemoveTail@CStringList@@QEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" void* MS_ABI impl__RemoveTail_CStringList__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(CStringList* pThis, void* ret) { new (ret) CString(pThis ? pThis->RemoveTail() : CString()); return ret; }
// Symbol: ?Serialize@CStringList@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringList__UEAAXAEAVCArchive___Z(CStringList* pThis, CArchive& ar) { if (pThis) pThis->CStringList::Serialize(ar); }
// Retail 0x2322d0: empty node/free/block chains and the supplied block size.
CStringList::CStringList(INT_PTR block) : m_pNodeHead(nullptr), m_pNodeTail(nullptr),
    m_nCount(0), m_pNodeFree(nullptr), m_pBlocks(nullptr), m_nBlockSize(block) { OpenMFC_InstallRetailVft_CStringList(this); }
CStringList::~CStringList() { RemoveAll(); }
CStringList::CNode* CStringList::NewNode(CNode* prev,CNode* next) {
    if (!m_pNodeFree) {
        auto* block=impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m_pBlocks,m_nBlockSize,sizeof(CNode));
        auto* nodes=static_cast<CNode*>(block->data());
        for (INT_PTR i=m_nBlockSize;i>0;--i) { nodes[i-1].pNext=m_pNodeFree; m_pNodeFree=nodes+i-1; }
    }
    CNode* node=m_pNodeFree; m_pNodeFree=node->pNext;
    node->pPrev=prev; node->pNext=next; ++m_nCount; new (&node->data) CString(); return node;
}
void CStringList::FreeNode(CNode* node) { node->data.~CString(); node->pNext=m_pNodeFree; m_pNodeFree=node; if (!--m_nCount) RemoveAll(); }
INT_PTR CStringList::GetCount() const { return m_nCount; }
BOOL CStringList::IsEmpty() const { return !m_nCount; }
CString& CStringList::GetHead() { return m_pNodeHead->data; }
CString CStringList::GetHead() const { return m_pNodeHead->data; }
CString& CStringList::GetTail() { return m_pNodeTail->data; }
CString CStringList::GetTail() const { return m_pNodeTail->data; }
CStringList::POSITION CStringList::GetHeadPosition() const { return reinterpret_cast<POSITION>(m_pNodeHead); }
CStringList::POSITION CStringList::GetTailPosition() const { return reinterpret_cast<POSITION>(m_pNodeTail); }
CString& CStringList::GetNext(POSITION& pos) { CNode* n=reinterpret_cast<CNode*>(pos); if (!n) AfxThrowInvalidArgException(); pos=reinterpret_cast<POSITION>(n->pNext); return n->data; }
CString CStringList::GetNext(POSITION& pos) const { CNode* n=reinterpret_cast<CNode*>(pos); if (!n) AfxThrowInvalidArgException(); pos=reinterpret_cast<POSITION>(n->pNext); return n->data; }
CString& CStringList::GetPrev(POSITION& pos) { CNode* n=reinterpret_cast<CNode*>(pos); if (!n) AfxThrowInvalidArgException(); pos=reinterpret_cast<POSITION>(n->pPrev); return n->data; }
CString CStringList::GetPrev(POSITION& pos) const { CNode* n=reinterpret_cast<CNode*>(pos); if (!n) AfxThrowInvalidArgException(); pos=reinterpret_cast<POSITION>(n->pPrev); return n->data; }
CString CStringList::GetAt(POSITION pos) const { if (!pos) AfxThrowInvalidArgException(); return reinterpret_cast<CNode*>(pos)->data; }
void CStringList::SetAt(POSITION pos,const CString& value) { if (!pos) AfxThrowInvalidArgException(); reinterpret_cast<CNode*>(pos)->data=value; }
void CStringList::RemoveAt(POSITION pos) {
    CNode* n=reinterpret_cast<CNode*>(pos); if (!n) AfxThrowInvalidArgException();
    if (n->pPrev) n->pPrev->pNext=n->pNext; else m_pNodeHead=n->pNext;
    if (n->pNext) n->pNext->pPrev=n->pPrev; else m_pNodeTail=n->pPrev;
    FreeNode(n);
}
CStringList::POSITION CStringList::FindIndex(INT_PTR index) const { if (index<0 || index>=m_nCount) return nullptr; CNode* n=m_pNodeHead; while (index--) n=n->pNext; return reinterpret_cast<POSITION>(n); }
CStringList::POSITION CStringList::Find(const CString& value,POSITION after) const { return Find(static_cast<const wchar_t*>(value),after); }
CStringList::POSITION CStringList::Find(const wchar_t* value,POSITION after) const { for (CNode* n=after ? reinterpret_cast<CNode*>(after)->pNext : m_pNodeHead;n;n=n->pNext) if (n->data==value) return reinterpret_cast<POSITION>(n); return nullptr; }
CStringList::POSITION CStringList::AddHead(const CString& value) { CNode* n=NewNode(nullptr,m_pNodeHead); n->data=value; if (m_pNodeHead) m_pNodeHead->pPrev=n; else m_pNodeTail=n; m_pNodeHead=n; return reinterpret_cast<POSITION>(n); }
CStringList::POSITION CStringList::AddHead(const wchar_t* value) { return AddHead(CString(value)); }
CStringList::POSITION CStringList::AddTail(const CString& value) { CNode* n=NewNode(m_pNodeTail,nullptr); n->data=value; if (m_pNodeTail) m_pNodeTail->pNext=n; else m_pNodeHead=n; m_pNodeTail=n; return reinterpret_cast<POSITION>(n); }
CStringList::POSITION CStringList::AddTail(const wchar_t* value) { return AddTail(CString(value)); }
void CStringList::AddHead(CStringList* list) { if (!list) AfxThrowInvalidArgException(); POSITION pos=list->GetTailPosition(); while (pos) AddHead(list->GetPrev(pos)); }
void CStringList::AddTail(CStringList* list) { if (!list) AfxThrowInvalidArgException(); POSITION pos=list->GetHeadPosition(); while (pos) AddTail(list->GetNext(pos)); }
CString CStringList::RemoveHead() { CString value=GetHead(); RemoveAt(GetHeadPosition()); return value; }
CString CStringList::RemoveTail() { CString value=GetTail(); RemoveAt(GetTailPosition()); return value; }
CStringList::POSITION CStringList::InsertBefore(POSITION pos,const CString& value) { if (!pos) return AddHead(value); CNode* old=reinterpret_cast<CNode*>(pos); CNode* n=NewNode(old->pPrev,old); n->data=value; if (old->pPrev) old->pPrev->pNext=n; else m_pNodeHead=n; old->pPrev=n; return reinterpret_cast<POSITION>(n); }
CStringList::POSITION CStringList::InsertBefore(POSITION pos,const wchar_t* value) { return InsertBefore(pos,CString(value)); }
CStringList::POSITION CStringList::InsertAfter(POSITION pos,const CString& value) { if (!pos) return AddTail(value); CNode* old=reinterpret_cast<CNode*>(pos); CNode* n=NewNode(old,old->pNext); n->data=value; if (old->pNext) old->pNext->pPrev=n; else m_pNodeTail=n; old->pNext=n; return reinterpret_cast<POSITION>(n); }
CStringList::POSITION CStringList::InsertAfter(POSITION pos,const wchar_t* value) { return InsertAfter(pos,CString(value)); }
void CStringList::RemoveAll() {
    for (CNode* n=m_pNodeHead;n;n=n->pNext) n->data.~CString();
    m_pNodeHead=m_pNodeTail=m_pNodeFree=nullptr; m_nCount=0;
    while (m_pBlocks) { CPlex* next=m_pBlocks->pNext; free(m_pBlocks); m_pBlocks=next; }
}
void CStringList::Serialize(CArchive& ar) { if (ar.IsStoring()) { ar.WriteCount(m_nCount); for (CNode* n=m_pNodeHead;n;n=n->pNext) ar << n->data; } else { auto count=ar.ReadCount(); while (count--) { CString value; ar >> value; AddTail(value); } } }
extern "C" CStringList::POSITION MS_ABI impl__FindIndex_CStringList__QEBAPEAU__POSITION___J_Z(const CStringList* pThis, long long nIndex) { return impl__FindIndex_CStringList__QEBAPEAU__POSITION____J_Z(pThis, nIndex); }
