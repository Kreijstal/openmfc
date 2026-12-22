// Document events are delivered to the IDispatch subobject of CDHtmlDialog.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/OleStorage.h"

using openmfc::detail::storage::Owner;

HRESULT CDHtmlEventSink::QueryInterface(REFIID iid, void** object) {
    if (!object) return E_POINTER;
    *object = nullptr;
    if (iid != IID_IUnknown && iid != IID_IDispatch) return E_NOINTERFACE;
    *object = static_cast<IDispatch*>(this);
    AddRef();
    return S_OK;
}

// The enclosing dialog owns this sink. Type information is unavailable
// because all events are dispatched by DISPID through the dialog's map.
ULONG CDHtmlEventSink::AddRef() { return 1; }
ULONG CDHtmlEventSink::Release() { return 1; }
HRESULT CDHtmlEventSink::GetTypeInfoCount(UINT* count) {
    if (!count) return E_POINTER;
    *count = 0;
    return E_NOTIMPL;
}
HRESULT CDHtmlEventSink::GetTypeInfo(UINT, LCID, ITypeInfo** info) {
    if (!info) return E_POINTER;
    *info = nullptr;
    return E_NOTIMPL;
}
HRESULT CDHtmlEventSink::GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) { return E_NOTIMPL; }
BOOL CDHtmlEventSink::DHtmlEventHook(HRESULT*, DISPID, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) {
    return FALSE;
}

int CDHtmlEventSink::FindDHtmlEventEntry(const DHtmlEventMapEntry* map, DISPID id, IHTMLElement** element) {
    if (!element) return E_POINTER;
    *element = nullptr;
    if (!map) return -1;

    IHTMLDocument2* document = nullptr;
    GetDHtmlDocument(&document);
    Owner<IHTMLDocument2> doc(document);
    if (!doc) return -1;
    IHTMLWindow2* window = nullptr;
    doc->get_parentWindow(&window);
    Owner<IHTMLWindow2> parent(window);
    if (!parent) return -1;
    IHTMLEventObj* event = nullptr;
    HRESULT hr = parent->get_event(&event);
    Owner<IHTMLEventObj> current(event);
    if (FAILED(hr) || !current) return -1;
    current->get_srcElement(element);

    // Events can have several entries for the same DISPID. Cache each DOM
    // attribute while matching so that named handlers observe one value.
    struct Attribute {
        BSTR value = nullptr;
        ~Attribute() { ::SysFreeString(value); }
    } name, css, tag;
    for (int i = 0; map[i].nType != DHtmlEventMapEntry::End; ++i) {
        const auto& entry = map[i];
        if (entry.dispId != id) continue;
        if (!*element) {
            if (entry.nType == DHtmlEventMapEntry::Name) return i;
            continue;
        }
        if (!entry.szName) continue;
        switch (entry.nType) {
        case DHtmlEventMapEntry::Name:
            if (!name.value) (*element)->get_id(&name.value);
            if (name.value && std::wcscmp(name.value, entry.szName) == 0) return i;
            break;
        case DHtmlEventMapEntry::Class:
            if (!css.value) (*element)->get_className(&css.value);
            if (css.value && std::wcscmp(css.value, entry.szName) == 0) return i;
            break;
        case DHtmlEventMapEntry::Tag:
            if (!tag.value) (*element)->get_tagName(&tag.value);
            if (tag.value && ::_wcsicmp(tag.value, entry.szName) == 0) return i;
            break;
        }
    }
    return -1;
}

HRESULT CDHtmlEventSink::Invoke(DISPID id, REFIID, LCID, WORD, DISPPARAMS* params,
                               VARIANT* result, EXCEPINFO* exception, UINT* error) {
    if (result) ::VariantInit(result);
    HRESULT hr = S_OK;
    if (DHtmlEventHook(&hr, id, params, result, exception, error)) return hr;
    const auto* map = GetDHtmlEventMap();
    IHTMLElement* element = nullptr;
    int index = FindDHtmlEventEntry(map, id, &element);
    Owner<IHTMLElement> source(element);
    if (index < 0 || !map || !map[index].handler) return DISP_E_MEMBERNOTFOUND;
    const auto& entry = map[index];
    auto* target = reinterpret_cast<BYTE*>(this) + entry.thisAdjust;
    hr = entry.handler(target, source.get());
    if (result && entry.nType != DHtmlEventMapEntry::Control) {
        result->vt = VT_BOOL;
        result->boolVal = hr == S_OK ? VARIANT_TRUE : VARIANT_FALSE;
    }
    return hr;
}

// Symbol: ?AddRef@CDHtmlEventSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__AddRef_CDHtmlEventSink__UEAAKXZ(void* pThis) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::AddRef();
}

// Symbol: ?CDHtmlSinkHandlerQueryInterface@CDHtmlEventSink@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__CDHtmlSinkHandlerQueryInterface_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEAX_Z(
    void* pThis, const GUID* iid, void** ppvObj) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::QueryInterface(*iid, ppvObj);
}

// Symbol: ?ConnectToConnectionPoint@CDHtmlEventSink@@QEAAJPEAUIUnknown@@AEBU_GUID@@PEAK@Z
extern "C" long MS_ABI impl__ConnectToConnectionPoint_CDHtmlEventSink__QEAAJPEAUIUnknown__AEBU_GUID__PEAK_Z(
    void* pThis, IUnknown* pUnk, const GUID* iid, unsigned long* pdwCookie) {
    if (!pUnk || !iid || !pdwCookie) return E_POINTER;
    IConnectionPointContainer* pCPC = nullptr;
    HRESULT hr = pUnk->QueryInterface(IID_IConnectionPointContainer, (void**)&pCPC);
    if (FAILED(hr)) return hr;
    IConnectionPoint* pCP = nullptr;
    hr = pCPC->FindConnectionPoint(*iid, &pCP);
    pCPC->Release();
    if (FAILED(hr)) return hr;
    hr = pCP->Advise(reinterpret_cast<IUnknown*>(pThis), pdwCookie);
    pCP->Release();
    return hr;
}

// Symbol: ?DHtmlEventHook@CDHtmlEventSink@@UEAAHPEAJJPEAUtagDISPPARAMS@@PEAUtagVARIANT@@PEAUtagEXCEPINFO@@PEAI@Z
extern "C" int MS_ABI impl__DHtmlEventHook_CDHtmlEventSink__UEAAHPEAJJPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThis, long* pDispId, long lDispId, DISPPARAMS* pDispParams, VARIANT* pVarResult,
    EXCEPINFO* pExcepInfo, unsigned int* puArgErr) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::DHtmlEventHook(pDispId, lDispId, pDispParams, pVarResult, pExcepInfo, puArgErr);
}

// Symbol: ?DisconnectFromConnectionPoint@CDHtmlEventSink@@QEAAXPEAUIUnknown@@AEBU_GUID@@AEAK@Z
extern "C" void MS_ABI impl__DisconnectFromConnectionPoint_CDHtmlEventSink__QEAAXPEAUIUnknown__AEBU_GUID__AEAK_Z(
    void* pThis, IUnknown* pUnk, const GUID* iid, unsigned long* pdwCookie) {
    (void)pThis;
    if (!pUnk || !iid || !pdwCookie) return;
    IConnectionPointContainer* pCPC = nullptr;
    if (FAILED(pUnk->QueryInterface(IID_IConnectionPointContainer, (void**)&pCPC))) return;
    IConnectionPoint* pCP = nullptr;
    if (SUCCEEDED(pCPC->FindConnectionPoint(*iid, &pCP))) {
        pCP->Unadvise(*pdwCookie);
        pCP->Release();
    }
    pCPC->Release();
}

// Symbol: ?FindDHtmlEventEntry@CDHtmlEventSink@@QEAAHPEBUDHtmlEventMapEntry@@JPEAPEAUIHTMLElement@@@Z
extern "C" int MS_ABI impl__FindDHtmlEventEntry_CDHtmlEventSink__QEAAHPEBUDHtmlEventMapEntry__JPEAPEAUIHTMLElement___Z(
    CDHtmlEventSink* pThis, const DHtmlEventMapEntry* map, DISPID id, IHTMLElement** element) {
    return pThis->FindDHtmlEventEntry(map, id, element);
}

// Symbol: ?GetIDsOfNames@CDHtmlEventSink@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_CDHtmlEventSink__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void* pThis, const GUID* riid, wchar_t** rgszNames, unsigned int cNames,
    unsigned long lcid, long* rgDispId) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::GetIDsOfNames(*riid, rgszNames, cNames, lcid, rgDispId);
}

// Symbol: ?GetTypeInfo@CDHtmlEventSink@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_CDHtmlEventSink__UEAAJIKPEAPEAUITypeInfo___Z(
    void* pThis, unsigned int iTInfo, unsigned long lcid, ITypeInfo** ppTInfo) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::GetTypeInfo(iTInfo, lcid, ppTInfo);
}

// Symbol: ?GetTypeInfoCount@CDHtmlEventSink@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_CDHtmlEventSink__UEAAJPEAI_Z(
    void* pThis, unsigned int* pctinfo) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::GetTypeInfoCount(pctinfo);
}

// Symbol: ?Invoke@CDHtmlEventSink@@UEAAJJAEBU_GUID@@KGPEAUtagDISPPARAMS@@PEAUtagVARIANT@@PEAUtagEXCEPINFO@@PEAI@Z
extern "C" long MS_ABI impl__Invoke_CDHtmlEventSink__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThis, long dispIdMember, const GUID* riid, unsigned long lcid,
    unsigned short wFlags, DISPPARAMS* pDispParams, VARIANT* pVarResult,
    EXCEPINFO* pExcepInfo, unsigned int* puArgErr) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::Invoke(dispIdMember, *riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}

// Symbol: ?Release@CDHtmlEventSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_CDHtmlEventSink__UEAAKXZ(void* pThis) {
    return static_cast<CDHtmlEventSink*>(pThis)->CDHtmlEventSink::Release();
}
