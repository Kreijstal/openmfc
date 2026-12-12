// CStringArray — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
#include "detail/RetailCoreVtables.h"
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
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
extern "C" void MS_ABI impl___1CStringArray__UEAA_XZ(CStringArray* pThis) {
 if(!pThis) return;
 pThis->CStringArray::~CStringArray();
}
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
// Retail 0x1d4d90: all four members start at zero.
CStringArray::CStringArray() : m_pData(nullptr), m_nSize(0), m_nMaxSize(0), m_nGrowBy(0) {
    OpenMFC_InstallRetailVft_CStringArray(this);
}
CStringArray::~CStringArray() {
    // Retail 0x1d4db0 releases elements/storage without clearing the member words.
    OpenMFC_InstallRetailVft_CStringArray(this);
    for (INT_PTR i=0;i<m_nSize;++i) m_pData[i].~CString();
    free(m_pData);
}
INT_PTR CStringArray::GetSize() const { return m_nSize; }
INT_PTR CStringArray::GetCount() const { return m_nSize; }
BOOL CStringArray::IsEmpty() const { return !m_nSize; }
INT_PTR CStringArray::GetUpperBound() const { return m_nSize-1; }
void CStringArray::SetSize(INT_PTR size, INT_PTR grow) {
    if (size<0 || size>INT_PTR(SIZE_MAX/sizeof(CString))) AfxThrowInvalidArgException();
    if (grow>=0) m_nGrowBy=grow;
    if (!size) {
        for (INT_PTR i=0;i<m_nSize;++i) m_pData[i].~CString();
        free(m_pData); m_pData=nullptr; m_nSize=m_nMaxSize=0; return;
    }
    if (size>m_nMaxSize) {
        INT_PTR extra=m_nGrowBy;
        if (!extra) { extra=m_nSize/8; if (extra<4) extra=4; if (extra>1024) extra=1024; }
        INT_PTR capacity=m_pData && size<m_nMaxSize+extra ? m_nMaxSize+extra : size;
        if (capacity<size || capacity>INT_PTR(SIZE_MAX/sizeof(CString))) AfxThrowInvalidArgException();
        CString* data=static_cast<CString*>(impl___2_YAPEAX_K_Z(size_t(capacity)*sizeof(CString)));
        if (m_nSize) memcpy(data,m_pData,size_t(m_nSize)*sizeof(CString));
        free(m_pData); m_pData=data; m_nMaxSize=capacity;
    }
    if (size>m_nSize) for (INT_PTR i=m_nSize;i<size;++i) new (m_pData+i) CString();
    else for (INT_PTR i=size;i<m_nSize;++i) m_pData[i].~CString();
    m_nSize=size;
}
void CStringArray::FreeExtra() {
    if (m_nSize==m_nMaxSize) return;
    CString* data=nullptr;
    if (m_nSize) { data=static_cast<CString*>(impl___2_YAPEAX_K_Z(size_t(m_nSize)*sizeof(CString))); memcpy(data,m_pData,size_t(m_nSize)*sizeof(CString)); }
    free(m_pData); m_pData=data; m_nMaxSize=m_nSize;
}
void CStringArray::RemoveAll() { SetSize(0); }
CString CStringArray::GetAt(INT_PTR i) const { return ElementAt(i); }
void CStringArray::SetAt(INT_PTR i, const CString& value) { ElementAt(i)=value; }
CString& CStringArray::ElementAt(INT_PTR i) { if (i<0 || i>=m_nSize) AfxThrowInvalidArgException(); return m_pData[i]; }
const CString& CStringArray::ElementAt(INT_PTR i) const { if (i<0 || i>=m_nSize) AfxThrowInvalidArgException(); return m_pData[i]; }
CString CStringArray::operator[](INT_PTR i) const { return GetAt(i); }
CString& CStringArray::operator[](INT_PTR i) { return ElementAt(i); }
CString* CStringArray::GetData() { return m_pData; }
const CString* CStringArray::GetData() const { return m_pData; }
void CStringArray::SetAtGrow(INT_PTR i, const CString& value) {
    if (i<0 || i==INTPTR_MAX) AfxThrowInvalidArgException();
    if (i>=m_nSize) {
        // Retail 0x1d5173 rejects a source in the allocation before reallocating it.
        const auto source=reinterpret_cast<UINT_PTR>(&value);
        const auto begin=reinterpret_cast<UINT_PTR>(m_pData);
        if (i>=m_nMaxSize && source>=begin && source<begin+size_t(m_nMaxSize)*sizeof(CString)) AfxThrowInvalidArgException();
        SetSize(i+1);
    }
    m_pData[i]=value;
}
void CStringArray::SetAtGrow(INT_PTR i, const wchar_t* value) { SetAtGrow(i,CString(value)); }
INT_PTR CStringArray::Add(const CString& value) { INT_PTR i=m_nSize; SetAtGrow(i,value); return i; }
INT_PTR CStringArray::Append(const CStringArray& src) {
    if (&src==this || src.m_nSize>INTPTR_MAX-m_nSize) AfxThrowInvalidArgException();
    INT_PTR old=m_nSize; SetSize(old+src.m_nSize);
    for (INT_PTR i=0;i<src.m_nSize;++i) m_pData[old+i]=src.m_pData[i];
    return old;
}
void CStringArray::Copy(const CStringArray& src) { if (&src==this) return; SetSize(src.m_nSize); for (INT_PTR i=0;i<m_nSize;++i) m_pData[i]=src.m_pData[i]; }
void CStringArray::InsertEmpty(INT_PTR i, INT_PTR count) {
    if (i<0 || count<=0 || count>INTPTR_MAX-i || count>INTPTR_MAX-m_nSize) AfxThrowInvalidArgException();
    if (i>=m_nSize) { SetSize(i+count); return; }
    INT_PTR old=m_nSize; SetSize(old+count);
    // Transfer the tail; the duplicate bytes are raw storage, not extra CString owners.
    for (INT_PTR n=old;n<old+count;++n) m_pData[n].~CString();
    memmove(m_pData+i+count,m_pData+i,size_t(old-i)*sizeof(CString));
    for (INT_PTR n=i;n<i+count;++n) new (m_pData+n) CString();
}
void CStringArray::InsertAt(INT_PTR i, const CString& value, INT_PTR count) { InsertEmpty(i,count); for (INT_PTR n=0;n<count;++n) m_pData[i+n]=value; }
void CStringArray::InsertAt(INT_PTR i, const wchar_t* value, INT_PTR count) { InsertEmpty(i,count); for (INT_PTR n=0;n<count;++n) m_pData[i+n]=value; }
void CStringArray::RemoveAt(INT_PTR i, INT_PTR count) {
    if (i<0 || count<0 || i>m_nSize || count>m_nSize-i) AfxThrowInvalidArgException();
    for (INT_PTR n=i;n<i+count;++n) m_pData[n].~CString();
    memmove(m_pData+i,m_pData+i+count,size_t(m_nSize-i-count)*sizeof(CString));
    m_nSize-=count;
}
void CStringArray::InsertAt(INT_PTR i, CStringArray* src) { if (!src || i<0) AfxThrowInvalidArgException(); if (src->m_nSize) { INT_PTR count=src->m_nSize; InsertEmpty(i,count); for (INT_PTR n=0;n<count;++n) m_pData[i+n]=src->m_pData[n]; } }
void CStringArray::Serialize(CArchive& ar) {
    if (ar.IsStoring()) { ar.WriteCount(m_nSize); for (INT_PTR i=0;i<m_nSize;++i) ar << m_pData[i]; }
    else { SetSize(static_cast<INT_PTR>(ar.ReadCount())); for (INT_PTR i=0;i<m_nSize;++i) ar >> m_pData[i]; }
}
