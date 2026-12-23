// Events of an ActiveX control on the page, delivered to the handlers of a dialog. The type
// library of the control tells which arguments an event has.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/ClassTables.h"
#include "detail/DHtmlSinkSupport.h"
#include "detail/OleStorage.h"
#include <utility>

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;
namespace tables = openmfc::detail::tables;

// Defined in CDHtmlElementEventSink.cpp.
namespace openmfc::dhtml {
HRESULT ConnectSource(IUnknown* source, REFIID iid, IUnknown* sink, DWORD* cookie);
HRESULT DisconnectSource(IUnknown* source, REFIID iid, DWORD cookie);
}

namespace {
// The members of CDHtmlControlSink. Its virtual functions are the exports below.
struct ControlSink {
    void** table;
    LPCWSTR name;
    DWORD cookie;
    IUnknown* control;
    IID events;
    GUID library;
    WORD major;
    WORD minor;
    ITypeInfo* types;
    CDHtmlEventSink* handler;
    UINT_PTR handlerOffset;

    IDispatch* Dispatch() { return reinterpret_cast<IDispatch*>(this); }
};
static_assert(sizeof(ControlSink) == 96);

// The layout of ATL::_ATL_FUNC_INFO.
constexpr int maxParameters = 8;
struct FunctionInfo {
    CALLCONV convention;
    VARTYPE result;
    SHORT count;
    VARTYPE parameters[maxParameters];
};
static_assert(sizeof(FunctionInfo) == 24);

// The attributes of a type for the time of a scope.
class TypeAttributes {
public:
    explicit TypeAttributes(ITypeInfo* type) : type_(type), status_(type->GetTypeAttr(&value_)) {}
    ~TypeAttributes() { if (value_) type_->ReleaseTypeAttr(value_); }
    TypeAttributes(const TypeAttributes&) = delete;
    TypeAttributes& operator=(const TypeAttributes&) = delete;
    HRESULT Status() const { return SUCCEEDED(status_) && !value_ ? E_FAIL : status_; }
    const TYPEATTR* operator->() const { return value_; }

private:
    ITypeInfo* type_;
    TYPEATTR* value_ = nullptr;
    HRESULT status_;
};

class FunctionDescription {
public:
    explicit FunctionDescription(ITypeInfo* type) : type_(type) {}
    ~FunctionDescription() { Reset(); }
    FunctionDescription(const FunctionDescription&) = delete;
    FunctionDescription& operator=(const FunctionDescription&) = delete;
    HRESULT Load(UINT index) {
        Reset();
        return type_->GetFuncDesc(index, &value_);
    }
    void Reset() { if (auto* old = std::exchange(value_, nullptr)) type_->ReleaseFuncDesc(old); }
    explicit operator bool() const { return value_ != nullptr; }
    const FUNCDESC* operator->() const { return value_; }

private:
    ITypeInfo* type_;
    FUNCDESC* value_ = nullptr;
};

// Finds the interface that a coclass marks as its default source of events. A class without
// one is no error and leaves the identifier empty.
HRESULT DefaultSource(ITypeInfo* coclass, IID& events) {
    TypeAttributes attributes(coclass);
    if (FAILED(attributes.Status())) return attributes.Status();
    for (UINT i = 0; i < attributes->cImplTypes; ++i) {
        INT flags = 0;
        if (FAILED(coclass->GetImplTypeFlags(i, &flags))) continue;
        if (flags != (IMPLTYPEFLAG_FDEFAULT | IMPLTYPEFLAG_FSOURCE)) continue;
        HREFTYPE reference = 0;
        HRESULT hr = coclass->GetRefTypeOfImplType(i, &reference);
        if (FAILED(hr)) return hr;
        ITypeInfo* type = nullptr;
        hr = coclass->GetRefTypeInfo(reference, &type);
        Owner<ITypeInfo> source(type);
        if (FAILED(hr)) return hr;
        TypeAttributes sourceAttributes(source.get());
        if (FAILED(sourceAttributes.Status())) return sourceAttributes.Status();
        events = sourceAttributes->guid;
        return S_OK;
    }
    return S_OK;
}

// Asks the control for its type library and the events that it sends.
HRESULT DescribeControl(ControlSink& sink) {
    sink.events = IID_NULL;
    sink.library = GUID_NULL;
    sink.major = sink.minor = 0;
    if (!sink.control) return E_FAIL;

    IDispatch* dispatch = nullptr;
    HRESULT hr = sink.control->QueryInterface(IID_PPV_ARGS(&dispatch));
    Owner<IDispatch> control(dispatch);
    if (FAILED(hr)) return hr;
    ITypeInfo* information = nullptr;
    hr = control->GetTypeInfo(0, 0, &information);
    Owner<ITypeInfo> type(information);
    if (FAILED(hr)) return hr;
    ITypeLib* containing = nullptr;
    hr = type->GetContainingTypeLib(&containing, nullptr);
    Owner<ITypeLib> library(containing);
    if (FAILED(hr)) return hr;
    TLIBATTR* attributes = nullptr;
    hr = library->GetLibAttr(&attributes);
    if (FAILED(hr)) return hr;
    sink.library = attributes->guid;
    sink.major = attributes->wMajorVerNum;
    sink.minor = attributes->wMinorVerNum;
    library->ReleaseTLibAttr(attributes);

    if (auto provider = Query<IProvideClassInfo2>(sink.control))
        return provider->GetGUID(GUIDKIND_DEFAULT_SOURCE_DISP_IID, &sink.events);
    IPersist* persistent = nullptr;
    hr = sink.control->QueryInterface(IID_PPV_ARGS(&persistent));
    Owner<IPersist> persist(persistent);
    if (FAILED(hr)) return hr;
    CLSID clsid{};
    hr = persist->GetClassID(&clsid);
    if (FAILED(hr)) return hr;
    ITypeInfo* classType = nullptr;
    hr = library->GetTypeInfoOfGuid(clsid, &classType);
    Owner<ITypeInfo> coclass(classType);
    return FAILED(hr) ? hr : DefaultSource(coclass.get(), sink.events);
}

HRESULT LoadEventTypes(ControlSink& sink) {
    if (auto* old = std::exchange(sink.types, nullptr)) old->Release();
    ITypeLib* loaded = nullptr;
    HRESULT hr = ::LoadRegTypeLib(sink.library, sink.major, sink.minor, LOCALE_USER_DEFAULT, &loaded);
    Owner<ITypeLib> library(loaded);
    return FAILED(hr) ? hr : library->GetTypeInfoOfGuid(sink.events, &sink.types);
}

VARTYPE UserDefinedType(ITypeInfo* type, HREFTYPE reference) {
    if (!type) return VT_USERDEFINED;
    ITypeInfo* referenced = nullptr;
    if (FAILED(type->GetRefTypeInfo(reference, &referenced)) || !referenced) return VT_USERDEFINED;
    Owner<ITypeInfo> target(referenced);
    TypeAttributes attributes(target.get());
    if (FAILED(attributes.Status())) return VT_USERDEFINED;
    if (attributes->tdescAlias.vt == VT_USERDEFINED)
        return UserDefinedType(target.get(), attributes->tdescAlias.hreftype);
    if (attributes->typekind == TKIND_ENUM) return VT_I4;
    if (attributes->typekind == TKIND_ALIAS) return attributes->tdescAlias.vt;
    return VT_USERDEFINED;
}

VARTYPE ResultType(VARTYPE type) {
    switch (type) {
    case VT_VOID: return VT_EMPTY;
    case VT_HRESULT: return VT_ERROR;
    }
    return type;
}

// Only the outermost pointer or array counts, as in the VARIANT that carries the argument.
VARTYPE ParameterType(ITypeInfo* type, const TYPEDESC& description) {
    switch (description.vt) {
    case VT_PTR: return VT_BYREF | description.lptdesc->vt;
    case VT_SAFEARRAY: return VT_ARRAY | description.lptdesc->vt;
    case VT_USERDEFINED: return UserDefinedType(type, description.hreftype);
    }
    return description.vt;
}

HRESULT FindFunction(ITypeInfo* type, DISPID event, FunctionDescription& function) {
    TypeAttributes attributes(type);
    if (FAILED(attributes.Status())) return attributes.Status();
    for (UINT i = 0; i < attributes->cFuncs; ++i) {
        HRESULT hr = function.Load(i);
        if (FAILED(hr)) return hr;
        if (function && function->memid == event) return S_OK;
    }
    function.Reset();
    return E_FAIL;
}

HRESULT DescribeEvent(ControlSink& sink, DISPID event, FunctionInfo& info) {
    if (!sink.types) return E_FAIL;
    FunctionDescription function(sink.types);
    HRESULT hr = FindFunction(sink.types, event, function);
    if (FAILED(hr)) return hr;
    if (function->cParams > maxParameters) return E_FAIL;
    info.count = function->cParams;
    info.convention = function->callconv;
    info.result = ResultType(function->elemdescFunc.tdesc.vt);
    for (int i = 0; i < info.count; ++i)
        info.parameters[i] = ParameterType(sink.types, function->lprgelemdescParam[i].tdesc);
    return S_OK;
}

// Calls a member function of the dialog with the arguments of the event. On x64 it is an
// ordinary function whose first argument is the object, and DispCallFunc without an
// instance takes the address of a function in place of a table offset.
HRESULT CallHandler(ControlSink& sink, const void* function, const FunctionInfo& info,
                    const DISPPARAMS* params, VARIANT* result) {
    if (info.count < 0) return E_INVALIDARG;
    // Events without arguments never reach their handler in this version of the library.
    if (info.count == 0) return E_OUTOFMEMORY;
    if (!function || !params) return E_POINTER;
    if (info.count > maxParameters || params->cArgs < static_cast<UINT>(info.count)) return DISP_E_BADPARAMCOUNT;

    VARTYPE types[maxParameters + 2];
    VARIANTARG* arguments[maxParameters + 2];
    UINT count = 0;
    auto pass = [&](VARTYPE type, VARIANTARG* argument) {
        types[count] = type;
        arguments[count++] = argument;
    };
    VARIANTARG object{}, resultAddress{};
    object.vt = VT_I8;
    object.llVal = reinterpret_cast<LONGLONG>(sink.handler) - static_cast<LONGLONG>(sink.handlerOffset);
    pass(object.vt, &object);

    VARIANT ignored{};
    if (!result) result = &ignored;
    VARIANT* returned = result;
    VARTYPE resultType = info.result;
    VARIANT address{};
    if (resultType == VT_VARIANT) {
        // A member function gets the address of a returned structure after the object.
        resultAddress.vt = VT_I8;
        resultAddress.llVal = reinterpret_cast<LONGLONG>(result);
        pass(resultAddress.vt, &resultAddress);
        returned = &address;
        resultType = VT_I8;
    }
    for (int i = 0; i < info.count; ++i) pass(info.parameters[i], &params->rgvarg[info.count - 1 - i]);
    HRESULT hr = ::DispCallFunc(nullptr, reinterpret_cast<ULONG_PTR>(function), info.convention,
                                resultType, count, types, arguments, returned);
    ::VariantClear(&ignored);
    return hr;
}
}

extern "C" long MS_ABI impl__ConnectToControl_CDHtmlControlSink__QEAAJPEAUIUnknown___Z(void* pThis, IUnknown* punkObj);

// Symbol: ??0CDHtmlControlSink@@QEAA@PEAUIUnknown@@PEAVCDHtmlSinkHandler@@PEB_W_K@Z
extern "C" void* MS_ABI impl___0CDHtmlControlSink__QEAA_PEAUIUnknown__PEAVCDHtmlSinkHandler__PEB_W_K_Z(
    void* pThis, IUnknown* punkObj, void* pHandler, const wchar_t* szControlId,
    unsigned long long dwThunkOffset) {
    auto* sink = new (pThis) ControlSink{};
    // The control can ask for interfaces while it is connected.
    sink->table = tables::Table(tables::of::CDHtmlControlSink);
    sink->name = szControlId;
    sink->handler = static_cast<CDHtmlEventSink*>(pHandler);
    sink->handlerOffset = dwThunkOffset;
    impl__ConnectToControl_CDHtmlControlSink__QEAAJPEAUIUnknown___Z(sink, punkObj);
    return sink;
}

// Symbol: ??0CDHtmlControlSink@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDHtmlControlSink__QEAA_XZ(void* pThis) {
    const tables::InstallOnReturn installTable(pThis, tables::of::CDHtmlControlSink);
    return new (pThis) ControlSink{};
}

// Symbol: ??1CDHtmlControlSink@@UEAA@XZ
extern "C" void MS_ABI impl___1CDHtmlControlSink__UEAA_XZ(void* pThis) {
    auto* sink = static_cast<ControlSink*>(pThis);
    if (sink->cookie) openmfc::dhtml::DisconnectSource(sink->control, sink->events, sink->cookie);
    if (auto* types = std::exchange(sink->types, nullptr)) types->Release();
    if (auto* control = std::exchange(sink->control, nullptr)) control->Release();
}

// The dialog owns the sink, so references are not counted.
// Symbol: ?AddRef@CDHtmlControlSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__AddRef_CDHtmlControlSink__UEAAKXZ(void*) { return 1; }

// Symbol: ?ConnectToControl@CDHtmlControlSink@@QEAAJPEAUIUnknown@@@Z
extern "C" long MS_ABI impl__ConnectToControl_CDHtmlControlSink__QEAAJPEAUIUnknown___Z(void* pThis, IUnknown* punkObj) {
    auto* sink = static_cast<ControlSink*>(pThis);
    if (punkObj) punkObj->AddRef();
    if (auto* old = std::exchange(sink->control, punkObj)) old->Release();
    HRESULT hr = DescribeControl(*sink);
    if (SUCCEEDED(hr)) hr = LoadEventTypes(*sink);
    if (SUCCEEDED(hr))
        hr = openmfc::dhtml::ConnectSource(sink->control, sink->events, sink->Dispatch(), &sink->cookie);
    return hr;
}

// Symbol: ?GetFuncInfoFromId@CDHtmlControlSink@@QEAAJAEBU_GUID@@JKAEAU_ATL_FUNC_INFO@ATL@@@Z
extern "C" long MS_ABI impl__GetFuncInfoFromId_CDHtmlControlSink__QEAAJAEBU_GUID__JKAEAU_ATL_FUNC_INFO_ATL___Z(
    void* pThis, const GUID*, long dispidMember, unsigned long, FunctionInfo* info) {
    return DescribeEvent(*static_cast<ControlSink*>(pThis), dispidMember, *info);
}

// Symbol: ?GetIDsOfNames@CDHtmlControlSink@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_CDHtmlControlSink__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void*, const GUID*, wchar_t**, unsigned int, unsigned long, long*) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@CDHtmlControlSink@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_CDHtmlControlSink__UEAAJIKPEAPEAUITypeInfo___Z(
    void*, unsigned int, unsigned long, ITypeInfo** ppTInfo) {
    if (!ppTInfo) return E_POINTER;
    *ppTInfo = nullptr;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@CDHtmlControlSink@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_CDHtmlControlSink__UEAAJPEAI_Z(void*, unsigned int* pctinfo) {
    if (!pctinfo) return E_POINTER;
    *pctinfo = 0;
    return E_NOTIMPL;
}

// Symbol: ?GetUserDefinedType@CDHtmlControlSink@@QEAAGPEAUITypeInfo@@K@Z
extern "C" unsigned short MS_ABI impl__GetUserDefinedType_CDHtmlControlSink__QEAAGPEAUITypeInfo__K_Z(
    void*, ITypeInfo* pTI, unsigned long hrt) {
    return UserDefinedType(pTI, hrt);
}

// Symbol: ?InvokeFromFuncInfo@CDHtmlControlSink@@QEAAJP8CDHtmlSinkHandler@@EAAXXZAEAU_ATL_FUNC_INFO@ATL@@PEAUtagDISPPARAMS@@PEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__InvokeFromFuncInfo_CDHtmlControlSink__QEAAJP8CDHtmlSinkHandler__EAAXXZAEAU_ATL_FUNC_INFO_ATL__PEAUtagDISPPARAMS__PEAUtagVARIANT___Z(
    void* pThis, const void* pEvent, FunctionInfo* info, DISPPARAMS* pdispparams, VARIANT* pvarResult) {
    // The member pointer arrives by address and starts with the address of its code.
    return CallHandler(*static_cast<ControlSink*>(pThis), *static_cast<const void* const*>(pEvent),
                       *info, pdispparams, pvarResult);
}

// Symbol: ?Invoke@CDHtmlControlSink@@UEAAJJAEBU_GUID@@KGPEAUtagDISPPARAMS@@PEAUtagVARIANT@@PEAUtagEXCEPINFO@@PEAI@Z
extern "C" long MS_ABI impl__Invoke_CDHtmlControlSink__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThis, long dispidMember, const GUID*, unsigned long, unsigned short,
    DISPPARAMS* pdispparams, VARIANT* pvarResult, EXCEPINFO*, unsigned int*) {
    auto* sink = static_cast<ControlSink*>(pThis);
    const auto* entry = sink->handler->GetDHtmlEventMap();
    if (!entry || !sink->name) return DISP_E_MEMBERNOTFOUND;
    for (; entry->nType != DHtmlEventMapEntry::End; ++entry) {
        if (entry->nType != DHtmlEventMapEntry::Control || entry->dispId != dispidMember) continue;
        if (!entry->szName || std::wcscmp(entry->szName, sink->name) != 0) continue;
        // An event that the type library does not describe is ignored without an error.
        FunctionInfo info;
        if (FAILED(DescribeEvent(*sink, dispidMember, info))) return S_OK;
        return CallHandler(*sink, reinterpret_cast<const void*>(entry->handler), info, pdispparams, pvarResult);
    }
    return DISP_E_MEMBERNOTFOUND;
}

// Symbol: ?QueryInterface@CDHtmlControlSink@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__QueryInterface_CDHtmlControlSink__UEAAJAEBU_GUID__PEAPEAX_Z(void* pThis, const GUID* riid, void** ppvObj) {
    if (!ppvObj) return E_POINTER;
    const bool known = *riid == IID_IUnknown || *riid == IID_IDispatch ||
                       *riid == static_cast<ControlSink*>(pThis)->events;
    *ppvObj = known ? pThis : nullptr;
    return known ? S_OK : E_NOINTERFACE;
}

// Symbol: ?Release@CDHtmlControlSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_CDHtmlControlSink__UEAAKXZ(void*) { return 1; }

namespace openmfc::dhtml {
void* AdviseControl(CDHtmlEventSink* handler, IDispatch* control, LPCWSTR name, UINT_PTR adjust) {
    return impl___0CDHtmlControlSink__QEAA_PEAUIUnknown__PEAVCDHtmlSinkHandler__PEB_W_K_Z(
        ::operator new(sizeof(ControlSink)), control, handler, name, adjust);
}

void DestroyControlSink(void* sink) {
    if (!sink) return;
    impl___1CDHtmlControlSink__UEAA_XZ(sink);
    ::operator delete(sink);
}

LPCWSTR ControlName(void* sink) { return static_cast<ControlSink*>(sink)->name; }
}
