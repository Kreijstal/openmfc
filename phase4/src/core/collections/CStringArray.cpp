// CStringArray — OpenMFC implementation.
// Sources: filecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/FilecoreSupport.h"
// Native CStringArray: ctor 0x1d4d90, Serialize 0x1d54e0.
IMPLEMENT_SERIAL(CStringArray,CObject,0)

#define OPENMFC_WRAP_CTOR0(fn_name, class_name) \
extern "C" void* MS_ABI fn_name(class_name* pThis) { \
    return pThis ? new (pThis) class_name() : nullptr; \
}
// Retail mfc140u RVA 0x1d4d90.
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
// Retail mfc140u RVA 0x1d54e0.
// Symbol: ?Serialize@CStringArray@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CStringArray__UEAAXAEAVCArchive___Z(CStringArray* pThis, CArchive& ar) { if (pThis) pThis->CStringArray::Serialize(ar); }
// Symbol: ?SetAtGrow@CStringArray@@QEAAX_JAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CStringArray* pThis, long long nIndex, const CString& value) { if (pThis) pThis->SetAtGrow(nIndex, value); }
// Symbol: ?SetAtGrow@CStringArray@@QEAAX_JPEB_W@Z
extern "C" void MS_ABI impl__SetAtGrow_CStringArray__QEAAX_JPEB_W_Z(CStringArray* pThis, long long nIndex, const wchar_t* value) { if (pThis) pThis->SetAtGrow(nIndex, value); }
// Symbol: ?SetSize@CStringArray@@QEAAX_J0@Z
extern "C" void MS_ABI impl__SetSize_CStringArray__QEAAX_J0_Z(CStringArray* pThis, long long nNewSize, long long nGrowBy) { if (pThis) pThis->SetSize(nNewSize, nGrowBy); }
CStringArray::CStringArray():m_pData(nullptr),m_nSize(0),m_nMaxSize(0),m_nGrowBy(0) {}
CStringArray::~CStringArray() {if(m_pData){Destroy(m_pData,m_nSize);Free(m_pData);}}
void CStringArray::SetSize(INT_PTR size,INT_PTR grow) {
    if(size<0)AfxThrowInvalidArgException();
    if(grow>=0)m_nGrowBy=grow;
    if(!size) {
        if(m_pData){Destroy(m_pData,m_nSize);Free(m_pData);m_pData=nullptr;}
        m_nSize=m_nMaxSize=0;return;
    }
    if(!m_pData) {
        // Retail 0x1d4e77: the first allocation ignores the growth increment.
        INT_PTR capacity=size;
        m_pData=Allocate(capacity);memset(m_pData,0,Bytes(capacity));
        for(INT_PTR at=0;at<size;++at)::new(static_cast<void*>(m_pData+at)) CString;
        m_nSize=size;m_nMaxSize=capacity;return;
    }
    if(size<=m_nMaxSize) {
        if(size>m_nSize)Construct(m_pData+m_nSize,size-m_nSize);
        else if(size<m_nSize)Destroy(m_pData+size,m_nSize-size);
        m_nSize=size;return;
    }
    INT_PTR extra=m_nGrowBy;
    if(!extra){extra=m_nSize/8;if(extra<4)extra=4;if(extra>1024)extra=1024;}
    INT_PTR capacity=Sum(m_nMaxSize,extra);if(capacity<size)capacity=size;
    CString* data=Allocate(capacity);Relocate(data,capacity,m_pData,m_nSize);
    Construct(data+m_nSize,size-m_nSize);
    Free(m_pData);m_pData=data;m_nSize=size;m_nMaxSize=capacity;
}
void CStringArray::FreeExtra() {
    if(m_nSize==m_nMaxSize)return;
    CString* data=nullptr;if(m_nSize){data=Allocate(m_nSize);Relocate(data,m_nSize,m_pData,m_nSize);}
    Free(m_pData);m_pData=data;m_nMaxSize=m_nSize;
}
void CStringArray::SetAtGrow(INT_PTR index,const CString& value) {
    if(index<0)AfxThrowInvalidArgException();
    if(index>=m_nSize) {
        // Retail 0x1d5173: growth must not invalidate an aliased source.
        const auto address=reinterpret_cast<uintptr_t>(&value);
        const auto begin=reinterpret_cast<uintptr_t>(m_pData);
        if(index>=m_nMaxSize && address>=begin && address<begin+Bytes(m_nMaxSize)) AfxThrowInvalidArgException();
        SetSize(Sum(index,1));
    }
    m_pData[index]=value;
}
INT_PTR CStringArray::Append(const CStringArray& source) {
    if(this==&source)AfxThrowInvalidArgException();
    INT_PTR old=m_nSize;SetSize(Sum(old,source.m_nSize));
    for(INT_PTR at=0;at<source.m_nSize;++at)m_pData[old+at]=source.m_pData[at];
    return old;
}
void CStringArray::Copy(const CStringArray& source) {
    if(this==&source)return;
    SetSize(source.m_nSize);
    for(INT_PTR at=0;at<source.m_nSize;++at)m_pData[at]=source.m_pData[at];
}
void CStringArray::InsertAt(INT_PTR index,const CString& value,INT_PTR count) {
    if(index<0||count<=0)AfxThrowInvalidArgException();
    if(index>=m_nSize)SetSize(Sum(index,count));
    else {
        INT_PTR old=m_nSize;SetSize(Sum(m_nSize,count));
        Destroy(m_pData+old,count);
        if(memmove_s(m_pData+index+count,Bytes(old-index),m_pData+index,Bytes(old-index)))AfxThrowInvalidArgException();
        Construct(m_pData+index,count);
    }
    for(INT_PTR at=0;at<count;++at)m_pData[index+at]=value;
}
void CStringArray::RemoveAt(INT_PTR index,INT_PTR count) {
    INT_PTR end=Sum(index,count);
    if(index<0||count<0||end>m_nSize||end<index)AfxThrowInvalidArgException();
    Destroy(m_pData+index,count);
    INT_PTR remaining=m_nSize-end;
    if(remaining && memmove_s(m_pData+index,Bytes(remaining),m_pData+end,Bytes(remaining)))AfxThrowInvalidArgException();
    m_nSize-=count;
}
void CStringArray::InsertAt(INT_PTR index,CStringArray* source) {
    if(!source||index<0)AfxThrowInvalidArgException();
    if(source->GetSize()>0){InsertAt(index,source->GetAt(0),source->GetSize());for(INT_PTR at=0;at<source->GetSize();++at)SetAt(index+at,source->GetAt(at));}
}
void CStringArray::Serialize(CArchive& ar) {
    if(ar.IsStoring())ar.WriteCount(m_nSize);else SetSize(INT_PTR(ar.ReadCount()));
    SerializeElements(ar,m_pData,m_nSize);
}


INT_PTR CStringArray::GetSize() const { return m_nSize; }
INT_PTR CStringArray::GetCount() const { return m_nSize; }
BOOL CStringArray::IsEmpty() const { return !m_nSize; }
INT_PTR CStringArray::GetUpperBound() const { return m_nSize-1; }
void CStringArray::RemoveAll() { SetSize(0); }
CString CStringArray::GetAt(INT_PTR i) const { return ElementAt(i); }
void CStringArray::SetAt(INT_PTR i,const CString& v) { ElementAt(i)=v; }
CString& CStringArray::ElementAt(INT_PTR i) { if(i<0||i>=m_nSize) AfxThrowInvalidArgException(); return m_pData[i]; }
const CString& CStringArray::ElementAt(INT_PTR i) const { if(i<0||i>=m_nSize) AfxThrowInvalidArgException(); return m_pData[i]; }
CString CStringArray::operator[](INT_PTR i) const { return GetAt(i); }
CString& CStringArray::operator[](INT_PTR i) { return ElementAt(i); }
CString* CStringArray::GetData() { return m_pData; }
const CString* CStringArray::GetData() const { return m_pData; }
INT_PTR CStringArray::Add(const CString& v) { INT_PTR i=m_nSize; SetAtGrow(i,v); return i; }
void CStringArray::SetAtGrow(INT_PTR i,const wchar_t* v) { SetAtGrow(i,CString(v)); }
void CStringArray::InsertAt(INT_PTR i,const wchar_t* v,INT_PTR n) { InsertAt(i,CString(v),n); }
void CStringArray::InsertEmpty(INT_PTR i,INT_PTR n) { InsertAt(i,CString(),n); }
