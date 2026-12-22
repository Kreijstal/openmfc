// CStringArray — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include <algorithm>
#include <cstring>
#include <new>
IMPLEMENT_SERIAL(CStringArray,CObject,0)

#define OPENMFC_WRAP_CTOR0(fn_name, class_name) \
extern "C" void* MS_ABI fn_name(class_name* pThis) { \
    return pThis ? new (pThis) class_name() : nullptr; \
}
// Symbol: ??0CStringArray@@QEAA@XZ
OPENMFC_WRAP_CTOR0(impl___0CStringArray__QEAA_XZ, CStringArray)
#undef OPENMFC_WRAP_CTOR0
#define OPENMFC_WRAP_DTOR(fn_name, class_name) \
extern "C" void MS_ABI fn_name(class_name* pThis) { \
    if (pThis) pThis->class_name::~class_name(); \
}
// Symbol: ??1CStringArray@@UEAA@XZ
OPENMFC_WRAP_DTOR(impl___1CStringArray__UEAA_XZ, CStringArray)
#undef OPENMFC_WRAP_DTOR
// Symbol: ?Append@CStringArray@@QEAA_JAEBV1@@Z
extern "C" long long MS_ABI impl__Append_CStringArray__QEAA_JAEBV1__Z(CStringArray* pThis, const CStringArray* pSrc) { return (pThis && pSrc) ? pThis->Append(*pSrc) : 0; }
// Symbol: ?Copy@CStringArray@@QEAAXAEBV1@@Z
extern "C" void MS_ABI impl__Copy_CStringArray__QEAAXAEBV1__Z(CStringArray* pThis, const CStringArray* pSrc) { if (pThis && pSrc) pThis->Copy(*pSrc); }
#define OPENMFC_WRAP_CREATEOBJECT(fn_name, class_name) \
extern "C" CObject* MS_ABI fn_name() { \
    return class_name::CreateObject(); \
}
// Symbol: ?CreateObject@CStringArray@@SAPEAVCObject@@XZ
OPENMFC_WRAP_CREATEOBJECT(impl__CreateObject_CStringArray__SAPEAVCObject__XZ, CStringArray)
#undef OPENMFC_WRAP_CREATEOBJECT
// Symbol: ?FreeExtra@CStringArray@@QEAAXXZ
extern "C" void MS_ABI impl__FreeExtra_CStringArray__QEAAXXZ(CStringArray* pThis) { if (pThis) pThis->FreeExtra(); }
#define OPENMFC_WRAP_GETRUNTIMECLASS(fn_name, class_name) \
extern "C" CRuntimeClass* MS_ABI fn_name(const class_name* pThis) { \
    return class_name::GetThisClass(); \
}
// Symbol: ?GetRuntimeClass@CStringArray@@UEBAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETRUNTIMECLASS(impl__GetRuntimeClass_CStringArray__UEBAPEAUCRuntimeClass__XZ, CStringArray)
#undef OPENMFC_WRAP_GETRUNTIMECLASS
#define OPENMFC_WRAP_GETTHISCLASS(fn_name, class_name) \
extern "C" CRuntimeClass* MS_ABI fn_name() { \
    return class_name::GetThisClass(); \
}
// Symbol: ?GetThisClass@CStringArray@@SAPEAUCRuntimeClass@@XZ
OPENMFC_WRAP_GETTHISCLASS(impl__GetThisClass_CStringArray__SAPEAUCRuntimeClass__XZ, CStringArray)
#undef OPENMFC_WRAP_GETTHISCLASS
// Symbol: ?InsertAt@CStringArray@@QEAAX_JAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@0@Z
extern "C" void MS_ABI impl__InsertAt_CStringArray__QEAAX_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__0_Z(CStringArray* pThis, long long nIndex, const CString& value, long long nCount) { if (pThis) pThis->InsertAt(nIndex, value, nCount); }
// Symbol: ?InsertAt@CStringArray@@QEAAX_JPEB_W0@Z
extern "C" void MS_ABI impl__InsertAt_CStringArray__QEAAX_JPEB_W0_Z(CStringArray* pThis, long long nIndex, const wchar_t* value, long long nCount) { if (pThis) pThis->InsertAt(nIndex, value, nCount); }
// Symbol: ?InsertAt@CStringArray@@QEAAX_JPEBV1@@Z
extern "C" void MS_ABI impl__InsertAt_CStringArray__QEAAX_JPEBV1__Z(CStringArray* pThis, long long nIndex, CStringArray* pNewArray) { if (pThis) pThis->InsertAt(nIndex, pNewArray); }
// Symbol: ?InsertEmpty@CStringArray@@IEAAX_J0@Z
extern "C" void MS_ABI impl__InsertEmpty_CStringArray__IEAAX_J0_Z(CStringArray* pThis, long long nIndex, long long nCount) { if (pThis) pThis->InsertEmpty(nIndex, nCount); }
// Symbol: ?RemoveAt@CStringArray@@QEAAX_J0@Z
extern "C" void MS_ABI impl__RemoveAt_CStringArray__QEAAX_J0_Z(CStringArray* pThis, long long nIndex, long long nCount) { if (pThis) pThis->RemoveAt(nIndex, nCount); }
// Symbol: ?Serialize@CStringArray@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringArray__UEAAXAEAVCArchive___Z(CStringArray* pThis, CArchive& ar) { if (pThis) pThis->CStringArray::Serialize(ar); }
// Symbol: ?SetAtGrow@CStringArray@@QEAAX_JAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringArray* pThis, long long nIndex, const CString& value) { if (pThis) pThis->SetAtGrow(nIndex, value); }
// Symbol: ?SetAtGrow@CStringArray@@QEAAX_JPEB_W@Z
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JPEB_W_Z(CStringArray* pThis, long long nIndex, const wchar_t* value) { if (pThis) pThis->SetAtGrow(nIndex, value); }
// Symbol: ?SetSize@CStringArray@@QEAAX_J0@Z
extern "C" void MS_ABI impl__SetSize_CStringArray__QEAAX_J0_Z(CStringArray* pThis, long long nNewSize, long long nGrowBy) { if (pThis) pThis->SetSize(nNewSize, nGrowBy); }
CStringArray::CStringArray() = default;
CStringArray::~CStringArray() { SetSize(0, -1); }

namespace {
void DestroyStrings(CString* first, INT_PTR count) {
    for (INT_PTR i = 0; i < count; ++i) first[i].~CString();
}
void ConstructStrings(CString* first, INT_PTR count) {
    for (INT_PTR i = 0; i < count; ++i) ::new (static_cast<void*>(first + i)) CString();
}
}

CString& CStringArray::ElementAt(INT_PTR index) {
    if (index < 0 || index >= m_nSize) AfxThrowInvalidArgException();
    return m_pData[index];
}

// A string is one pointer that may be moved, so the block is copied as it is.
void CStringArray::SetSize(INT_PTR size, INT_PTR growBy) {
    if (size < 0) AfxThrowInvalidArgException();
    if (growBy >= 0) m_nGrowBy = growBy;
    if (size == 0) {
        DestroyStrings(m_pData, m_nSize);
        ::operator delete(m_pData);
        m_pData = nullptr;
        m_nSize = m_nMaxSize = 0;
        return;
    }
    if (size > m_nMaxSize) {
        // Without a growth step the array grows by an eighth of its size.
        const INT_PTR step = m_nGrowBy ? m_nGrowBy : std::clamp<INT_PTR>(m_nSize / 8, 4, 1024);
        const INT_PTR capacity = m_pData ? std::max(size, m_nMaxSize + step) : std::max(size, m_nGrowBy);
        auto* data = static_cast<CString*>(::operator new(capacity * sizeof(CString)));
        if (m_pData) std::memcpy(static_cast<void*>(data), m_pData, m_nSize * sizeof(CString));
        ::operator delete(m_pData);
        m_pData = data;
        m_nMaxSize = capacity;
    }
    if (size > m_nSize) ConstructStrings(m_pData + m_nSize, size - m_nSize);
    else DestroyStrings(m_pData + size, m_nSize - size);
    m_nSize = size;
}

void CStringArray::FreeExtra() {
    if (m_nSize == m_nMaxSize) return;
    CString* data = nullptr;
    if (m_nSize) {
        data = static_cast<CString*>(::operator new(m_nSize * sizeof(CString)));
        std::memcpy(static_cast<void*>(data), m_pData, m_nSize * sizeof(CString));
    }
    ::operator delete(m_pData);
    m_pData = data;
    m_nMaxSize = m_nSize;
}

INT_PTR CStringArray::Append(const CStringArray& source) {
    if (this == &source) AfxThrowInvalidArgException();
    const INT_PTR old = m_nSize;
    SetSize(old + source.m_nSize);
    for (INT_PTR i = 0; i < source.m_nSize; ++i) m_pData[old + i] = source.m_pData[i];
    return old;
}
void CStringArray::Copy(const CStringArray& source) {
    if (this == &source) return;
    SetSize(source.m_nSize);
    for (INT_PTR i = 0; i < source.m_nSize; ++i) m_pData[i] = source.m_pData[i];
}

void CStringArray::SetAtGrow(INT_PTR index, const CString& element) {
    if (index < 0) AfxThrowInvalidArgException();
    const CString copy(element);   // it may be an element of this array
    if (index >= m_nSize) SetSize(index + 1);
    m_pData[index] = copy;
}
void CStringArray::SetAtGrow(INT_PTR index, const wchar_t* element) { SetAtGrow(index, CString(element)); }

void CStringArray::InsertEmpty(INT_PTR index, INT_PTR count) {
    if (index < 0 || count <= 0) AfxThrowInvalidArgException();
    if (index >= m_nSize) {
        SetSize(index + count);
        return;
    }
    const INT_PTR old = m_nSize;
    SetSize(old + count);
    DestroyStrings(m_pData + old, count);
    std::memmove(static_cast<void*>(m_pData + index + count), m_pData + index, (old - index) * sizeof(CString));
    ConstructStrings(m_pData + index, count);
}
void CStringArray::InsertAt(INT_PTR index, const CString& element, INT_PTR count) {
    const CString copy(element);
    InsertEmpty(index, count);
    for (INT_PTR i = 0; i < count; ++i) m_pData[index + i] = copy;
}
void CStringArray::InsertAt(INT_PTR index, const wchar_t* element, INT_PTR count) { InsertAt(index, CString(element), count); }
void CStringArray::InsertAt(INT_PTR start, const CStringArray* source) {
    if (!source || start < 0) AfxThrowInvalidArgException();
    if (!source->m_nSize) return;
    InsertAt(start, source->m_pData[0], source->m_nSize);
    for (INT_PTR i = 0; i < source->m_nSize; ++i) SetAt(start + i, source->m_pData[i]);
}
void CStringArray::RemoveAt(INT_PTR index, INT_PTR count) {
    if (index < 0 || count < 0 || index > m_nSize || count > m_nSize - index) AfxThrowInvalidArgException();
    DestroyStrings(m_pData + index, count);
    std::memmove(static_cast<void*>(m_pData + index), m_pData + index + count, (m_nSize - index - count) * sizeof(CString));
    m_nSize -= count;
}

void CStringArray::Serialize(CArchive& ar) {
    if (ar.IsStoring()) ar.WriteCount(m_nSize);
    else SetSize(static_cast<INT_PTR>(ar.ReadCount()), -1);
    for (INT_PTR i = 0; i < m_nSize; ++i) {
        if (ar.IsStoring()) ar << m_pData[i];
        else ar >> m_pData[i];
    }
}
