#pragma once
#include <oledb.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>

extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);

namespace openmfc { namespace datasource {
// ATL consumer layouts verified in mfc140u 0x23db02..0x23dbc2.
struct AccessorInfo { HACCESSOR handle; bool automatic; };
struct Accessor {
    AccessorInfo* info;
    ULONG count;
    BYTE* buffer;
    DBORDINAL columns;
    bool* clientOwned;
    DBCOLUMNINFO* columnInfo;
    OLECHAR* strings;
    bool overrideColumns;
    DWORD blobHandling;
    DBLENGTH blobSize;
};
static_assert(sizeof(Accessor)==0x48 && offsetof(Accessor,columns)==0x18 &&
    offsetof(Accessor,columnInfo)==0x28 && offsetof(Accessor,blobSize)==0x40,"retail dynamic accessor");
static_assert(sizeof(DBCOLUMNINFO)==0x50 && sizeof(DBBINDING)==0x58,"retail OLE DB records");
inline size_t Align(size_t n,size_t a) { return (n+a-1)&~(a-1); }
// mfc140u 0x23939c.
inline size_t Alignment(DBTYPE t) {
    if(t & (DBTYPE_BYREF|DBTYPE_ARRAY|DBTYPE_VECTOR)) return 8;
    switch(t) {
    case 16: case 17: case 20: case 21: case 128: case 129: case 131: return 1;
    case 2: case 11: case 18: case 130: case 133: case 134: return 2;
    case 3: case 4: case 10: case 19: case 72: return 4;
    default: return 8;
    }
}
// mfc140u 0x2388c0 / inlined TranslateColumnNo.
inline DBCOLUMNINFO* Column(Accessor* a, DBORDINAL ordinal) {
    if(a->overrideColumns) {
        for(ULONG i=0;i<a->columns;++i) if(a->columnInfo[i].iOrdinal==ordinal) return a->columnInfo+i;
        return nullptr;
    }
    DBORDINAL first=a->columnInfo[0].iOrdinal;
    if(ordinal>first+a->columns-1) return nullptr;
    return a->columnInfo+(ordinal-first);
}
inline BYTE* Value(Accessor* a,DBORDINAL ordinal) {
    auto* c=Column(a,ordinal);
    return c ? a->buffer+reinterpret_cast<size_t>(c->pTypeInfo) : nullptr;
}
inline DBSTATUS* Status(Accessor* a, DBCOLUMNINFO* c) {
    return reinterpret_cast<DBSTATUS*>(a->buffer+Align(reinterpret_cast<size_t>(c->pTypeInfo)+c->ulColumnSize,8)+8);
}
// mfc140u 0x2385d0 (ATL record cleanup).
inline void FreeValue(DBTYPE type,BYTE* value,IRowset* rowset) {
    if(!value) return;
    if(type&DBTYPE_ARRAY) {
        if(*reinterpret_cast<SAFEARRAY**>(value)) { ::SafeArrayDestroy(*reinterpret_cast<SAFEARRAY**>(value)); *reinterpret_cast<void**>(value)=nullptr; }
    } else switch(type) {
    case DBTYPE_BSTR: ::SysFreeString(*reinterpret_cast<BSTR*>(value)); *reinterpret_cast<void**>(value)=nullptr; break;
    case DBTYPE_IDISPATCH: case DBTYPE_IUNKNOWN:
        if(*reinterpret_cast<IUnknown**>(value)) { (*reinterpret_cast<IUnknown**>(value))->Release(); *reinterpret_cast<void**>(value)=nullptr; } break;
    case DBTYPE_VARIANT: ::VariantClear(reinterpret_cast<VARIANT*>(value)); break;
    case DBTYPE_HCHAPTER: {
        IChapteredRowset* chapters=nullptr;
        if(rowset && SUCCEEDED(rowset->QueryInterface(__uuidof(IChapteredRowset),reinterpret_cast<void**>(&chapters)))) {
            chapters->ReleaseChapter(*reinterpret_cast<HCHAPTER*>(value),nullptr); chapters->Release();
        }
        break;
    }
    default: break;
    }
    if(type&DBTYPE_VECTOR) ::CoTaskMemFree(reinterpret_cast<DBVECTOR*>(value)->ptr);
}
// mfc140u 0x2386ec, including release of every accessor handle.
inline HRESULT ReleaseAccessors(Accessor* a, IRowset* rowset) {
    for(ULONG i=0;i<a->columns;++i) {
        auto* c=a->columnInfo+i;
        BYTE* value=a->buffer+reinterpret_cast<size_t>(c->pTypeInfo);
        if(a->clientOwned && a->clientOwned[i]) {
            if(*Status(a,c)!=DBSTATUS_S_ISNULL && value && *reinterpret_cast<void**>(value)) {
                ::CoTaskMemFree(*reinterpret_cast<void**>(value)); *reinterpret_cast<void**>(value)=nullptr;
            }
        } else if((c->wType!=DBTYPE_IDISPATCH && c->wType!=DBTYPE_IUNKNOWN) || *Status(a,c)==DBSTATUS_S_OK)
            FreeValue(c->wType,value,rowset);
    }
    if(!rowset) return E_FAIL;
    HRESULT hr=S_OK;
    if(a->count) {
        IAccessor* accessor=nullptr;
        hr=rowset->QueryInterface(__uuidof(IAccessor),reinterpret_cast<void**>(&accessor));
        if(SUCCEEDED(hr)) {
            if(!a->info) { accessor->Release(); return E_FAIL; }
            for(ULONG i=0;i<a->count;++i) accessor->ReleaseAccessor(a->info[i].handle,nullptr);
        }
        a->count=0; std::free(a->info); a->info=nullptr;
        if(accessor) accessor->Release();
    }
    return hr;
}
inline void Close(Accessor* a) {
    ::CoTaskMemFree(a->columnInfo); a->columnInfo=nullptr;
    ::CoTaskMemFree(a->strings); a->strings=nullptr;
    std::free(a->buffer); a->buffer=nullptr;
    std::free(a->clientOwned); a->clientOwned=nullptr;
    a->columns=0;
}
// mfc140u 0x23892c: dynamic native bindings, including stream and byref BLOBs.
inline HRESULT Bind(Accessor* a, IUnknown* rowset) {
    if(!rowset) return E_FAIL;
    IAccessor* accessor=nullptr;
    HRESULT hr=rowset->QueryInterface(__uuidof(IAccessor),reinterpret_cast<void**>(&accessor));
    if(FAILED(hr)) { if(accessor) accessor->Release(); return hr; }
    if(!a->columnInfo) {
        IColumnsInfo* columns=nullptr;
        hr=rowset->QueryInterface(__uuidof(IColumnsInfo),reinterpret_cast<void**>(&columns));
        if(SUCCEEDED(hr)) hr=columns->GetColumnInfo(&a->columns,&a->columnInfo,&a->strings);
        if(columns) columns->Release();
        if(FAILED(hr)) { accessor->Release(); return hr; }
        a->overrideColumns=false;
    } else a->overrideColumns=true;
    auto* bindings=static_cast<DBBINDING*>(impl___2_YAPEAX_K_Z(a->columns>SIZE_MAX/sizeof(DBBINDING)?SIZE_MAX:a->columns*sizeof(DBBINDING)));
    if(!bindings) { accessor->Release(); return E_OUTOFMEMORY; }
    a->clientOwned=static_cast<bool*>(impl___2_YAPEAX_K_Z(a->columns));
    if(!a->clientOwned) { std::free(bindings); accessor->Release(); return E_OUTOFMEMORY; }
    size_t offset=0;
    bool tested=false;
    IID stream=__uuidof(ISequentialStream);
    ULONG i=0;
    for(;i<a->columns;++i) {
        auto& c=a->columnInfo[i]; auto& b=bindings[i]; std::memset(&b,0,sizeof(b));
        a->clientOwned[i]=false;
        bool skip=false;
        if(c.ulColumnSize>a->blobSize && c.wType!=DBTYPE_IUNKNOWN) {
            if(a->blobHandling==2) { c.ulColumnSize=0; skip=true; }
            else if(a->blobHandling==1) { c.wType|=DBTYPE_BYREF; c.ulColumnSize=8; a->clientOwned[i]=true; }
            else {
                if(!tested) {
                    IRowsetInfo* info=nullptr;
                    if(SUCCEEDED(rowset->QueryInterface(__uuidof(IRowsetInfo),reinterpret_cast<void**>(&info)))) {
                        DBPROPID ids[2]={DBPROP_ISequentialStream,DBPROP_IStream};
                        DBPROPIDSET request={ids,2,DBPROPSET_ROWSET};
                        ULONG count=0; DBPROPSET* sets=nullptr;
                        hr=info->GetProperties(1,&request,&count,&sets);
                        if(SUCCEEDED(hr)) {
                            BOOL supported[2]={};
                            for(ULONG j=0;j<2 && j<sets[0].cProperties;++j) supported[j]=sets[0].rgProperties[j].vValue.boolVal;
                            if(supported[0]) stream=__uuidof(ISequentialStream);
                            else if(supported[1]) stream=__uuidof(IStream);
                            ::CoTaskMemFree(sets[0].rgProperties);
                        }
                        ::CoTaskMemFree(sets); info->Release();
                    }
                    tested=true;
                }
                b.pObject=static_cast<DBOBJECT*>(impl___2_YAPEAX_K_Z(sizeof(DBOBJECT)));
                if(!b.pObject) { hr=E_OUTOFMEMORY; break; }
                b.pObject->dwFlags=STGM_READ; b.pObject->iid=stream;
                c.wType=DBTYPE_IUNKNOWN; c.ulColumnSize=8;
            }
        } else if(c.wType==DBTYPE_IUNKNOWN) {
            b.pObject=static_cast<DBOBJECT*>(impl___2_YAPEAX_K_Z(sizeof(DBOBJECT)));
            if(!b.pObject) { hr=E_OUTOFMEMORY; break; }
            b.pObject->dwFlags=STGM_READ; b.pObject->iid=__uuidof(IUnknown); c.ulColumnSize=8;
        } else {
            if(c.wType==DBTYPE_STR) ++c.ulColumnSize;
            if(c.wType==DBTYPE_WSTR) c.ulColumnSize=c.ulColumnSize*2+2;
        }
        size_t data=skip?0:Align(offset,Alignment(c.wType));
        size_t length=Align(skip?offset:data+c.ulColumnSize,8);
        size_t status=Align(length+8,4);
        offset=status+4;
        b.iOrdinal=c.iOrdinal; b.wType=c.wType; b.cbMaxLen=c.ulColumnSize;
        b.bPrecision=c.bPrecision; b.bScale=c.bScale;
        // mfc140u 0x238c7d..0x238c80: BLOB BYREF bindings are client-owned.
        b.dwMemOwner=(skip || a->clientOwned[i])?DBMEMOWNER_CLIENTOWNED:static_cast<DBMEMOWNER>((c.wType>>14)&1);
        b.obValue=data; b.obLength=length; b.obStatus=status;
        b.dwPart=skip?0:DBPART_VALUE;
        if(length) b.dwPart|=DBPART_LENGTH;
        if(status) b.dwPart|=DBPART_STATUS;
        c.pTypeInfo=reinterpret_cast<ITypeInfo*>(data);
    }
    if(i==a->columns) {
        if(!a->info) {
            a->info=static_cast<AccessorInfo*>(impl___2_YAPEAX_K_Z(sizeof(AccessorInfo)));
            if(a->info) { a->count=1; a->info->automatic=true; } else hr=E_OUTOFMEMORY;
        }
        if(a->info) {
            a->buffer=static_cast<BYTE*>(impl___2_YAPEAX_K_Z(offset));
            if(a->buffer) {
                std::memset(a->buffer,0,offset);
                hr=accessor->CreateAccessor(bindings[0].eParamIO?DBACCESSOR_PARAMETERDATA:DBACCESSOR_ROWDATA,a->columns,bindings,offset,&a->info->handle,nullptr);
            } else hr=E_OUTOFMEMORY;
        }
    }
    for(ULONG j=0;j<i;++j) std::free(bindings[j].pObject);
    if(FAILED(hr)) { std::free(a->clientOwned); a->clientOwned=nullptr; }
    std::free(bindings); accessor->Release(); return hr;
}
} }
