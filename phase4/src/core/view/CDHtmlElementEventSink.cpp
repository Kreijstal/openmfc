// Events of a single HTML element, delivered to the handlers of a dialog.
#define OPENMFC_APPCORE_IMPL
#include "detail/ViewrichSupport.h"
#include "detail/ClassTables.h"
#include "detail/DHtmlSinkSupport.h"
#include "detail/OleStorage.h"
#include <utility>

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;
namespace tables = openmfc::detail::tables;

namespace {
// The members of CDHtmlElementEventSink. Its virtual functions are the exports below.
struct ElementSink {
    void** table;
    CDHtmlEventSink* handler;
    IUnknown* element;
    DWORD cookie;

    IDispatch* Dispatch() { return reinterpret_cast<IDispatch*>(this); }
};
static_assert(sizeof(ElementSink) == 32);

void* DeleteSink(void* object, unsigned flags) {
    auto* sink = static_cast<ElementSink*>(object);
    if (auto* element = std::exchange(sink->element, nullptr)) element->Release();
    if (flags & 1) ::operator delete(object);
    return object;
}

// A program can delete a sink through its table, which has to release the element.
const tables::Class sinkClass{".?AVCDHtmlElementEventSink@@", nullptr,
    &tables::of::CDHtmlElementEventSink, 8, 8, nullptr, 0, 7, &DeleteSink, nullptr};

HRESULT FindConnectionPoint(IUnknown* source, REFIID iid, Owner<IConnectionPoint>& point) {
    if (!source) return E_INVALIDARG;
    IConnectionPointContainer* container = nullptr;
    HRESULT hr = source->QueryInterface(IID_PPV_ARGS(&container));
    Owner<IConnectionPointContainer> points(container);
    if (FAILED(hr)) return hr;
    IConnectionPoint* found = nullptr;
    hr = points->FindConnectionPoint(iid, &found);
    point.reset(found);
    return hr;
}

// The element that caused the current event of the page. It can be missing without an error.
HRESULT EventSource(CDHtmlEventSink* handler, Owner<IHTMLElement>& source) {
    IHTMLDocument2* document = nullptr;
    HRESULT hr = handler->GetDHtmlDocument(&document);
    Owner<IHTMLDocument2> page(document);
    if (FAILED(hr)) return hr;
    if (!page) return E_NOINTERFACE;
    IHTMLWindow2* window = nullptr;
    hr = page->get_parentWindow(&window);
    Owner<IHTMLWindow2> parent(window);
    if (FAILED(hr)) return hr;
    if (!parent) return E_NOINTERFACE;
    IHTMLEventObj* event = nullptr;
    hr = parent->get_event(&event);
    Owner<IHTMLEventObj> current(event);
    if (FAILED(hr)) return hr;
    if (!current) return E_NOINTERFACE;
    IHTMLElement* element = nullptr;
    hr = current->get_srcElement(&element);
    source.reset(element);
    return hr;
}

int FindElementEntry(const DHtmlEventMapEntry* map, DISPID event, LPCWSTR id) {
    if (!map || !id) return -1;
    for (int i = 0; map[i].nType != DHtmlEventMapEntry::End; ++i) {
        const auto& entry = map[i];
        if (entry.nType == DHtmlEventMapEntry::Element && entry.dispId == event && entry.szName &&
            std::wcscmp(entry.szName, id) == 0) return i;
    }
    return -1;
}
}

namespace openmfc::dhtml {
HRESULT ConnectSource(IUnknown* source, REFIID iid, IUnknown* sink, DWORD* cookie) {
    Owner<IConnectionPoint> point;
    HRESULT hr = FindConnectionPoint(source, iid, point);
    return SUCCEEDED(hr) ? point->Advise(sink, cookie) : hr;
}

HRESULT DisconnectSource(IUnknown* source, REFIID iid, DWORD cookie) {
    Owner<IConnectionPoint> point;
    HRESULT hr = FindConnectionPoint(source, iid, point);
    return SUCCEEDED(hr) ? point->Unadvise(cookie) : hr;
}
}

// Symbol: ??0CDHtmlElementEventSink@@QEAA@PEAVCDHtmlEventSink@@PEAUIDispatch@@@Z
extern "C" void* MS_ABI impl___0CDHtmlElementEventSink__QEAA_PEAVCDHtmlEventSink__PEAUIDispatch___Z(
    void* pThis, void* pEventSink, void* pDispatch) {
    const tables::InstallOnReturn installTable(pThis, sinkClass);
    auto* element = Query<IUnknown>(static_cast<IDispatch*>(pDispatch)).release();
    return new (pThis) ElementSink{nullptr, static_cast<CDHtmlEventSink*>(pEventSink), element, 0};
}

// The dialog owns the sink, so references are not counted.
// Symbol: ?AddRef@CDHtmlElementEventSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__AddRef_CDHtmlElementEventSink__UEAAKXZ(void*) { return 1; }

// Symbol: ?Advise@CDHtmlElementEventSink@@QEAAJPEAUIUnknown@@AEBU_GUID@@@Z
extern "C" long MS_ABI impl__Advise_CDHtmlElementEventSink__QEAAJPEAUIUnknown__AEBU_GUID___Z(
    void* pThis, IUnknown* pUnkObj, const GUID* iid) {
    auto* sink = static_cast<ElementSink*>(pThis);
    return openmfc::dhtml::ConnectSource(pUnkObj, *iid, sink->Dispatch(), &sink->cookie);
}

// Symbol: ?GetIDsOfNames@CDHtmlElementEventSink@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_CDHtmlElementEventSink__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void*, const GUID*, wchar_t**, unsigned int, unsigned long, long*) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@CDHtmlElementEventSink@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_CDHtmlElementEventSink__UEAAJIKPEAPEAUITypeInfo___Z(
    void*, unsigned int, unsigned long, ITypeInfo** ppTInfo) {
    if (!ppTInfo) return E_POINTER;
    *ppTInfo = nullptr;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@CDHtmlElementEventSink@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_CDHtmlElementEventSink__UEAAJPEAI_Z(
    void*, unsigned int* pctinfo) {
    if (!pctinfo) return E_POINTER;
    *pctinfo = 0;
    return E_NOTIMPL;
}

// Symbol: ?Invoke@CDHtmlElementEventSink@@UEAAJJAEBU_GUID@@KGPEAUtagDISPPARAMS@@PEAUtagVARIANT@@PEAUtagEXCEPINFO@@PEAI@Z
extern "C" long MS_ABI impl__Invoke_CDHtmlElementEventSink__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThis, long dispIdMember, const GUID*, unsigned long, unsigned short,
    DISPPARAMS*, VARIANT* pVarResult, EXCEPINFO*, unsigned int*) {
    auto* sink = static_cast<ElementSink*>(pThis);
    if (pVarResult) ::VariantInit(pVarResult);
    if (!sink->element) return E_NOINTERFACE;

    // Read the id before a handler can change it.
    IHTMLElement* own = nullptr;
    HRESULT hr = sink->element->QueryInterface(IID_PPV_ARGS(&own));
    Owner<IHTMLElement> element(own);
    if (FAILED(hr)) return hr;
    BSTR name = nullptr;
    hr = element->get_id(&name);
    std::unique_ptr<OLECHAR, decltype(&::SysFreeString)> id(name, ::SysFreeString);
    if (FAILED(hr)) return hr;

    Owner<IHTMLElement> source;
    hr = EventSource(sink->handler, source);
    if (FAILED(hr)) return hr;

    int index = FindElementEntry(sink->handler->GetDHtmlEventMap(), dispIdMember, id.get());
    if (index < 0) return DISP_E_MEMBERNOTFOUND;
    const auto& entry = sink->handler->GetDHtmlEventMap()[index];
    if (!entry.handler) return DISP_E_MEMBERNOTFOUND;
    hr = entry.handler(reinterpret_cast<BYTE*>(sink->handler) + entry.thisAdjust, source.get());
    if (pVarResult) {
        pVarResult->vt = VT_BOOL;
        pVarResult->boolVal = hr == S_OK ? VARIANT_TRUE : VARIANT_FALSE;
    }
    return S_OK;
}

// Symbol: ?QueryInterface@CDHtmlElementEventSink@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__QueryInterface_CDHtmlElementEventSink__UEAAJAEBU_GUID__PEAPEAX_Z(
    void* pThis, const GUID* riid, void** ppvObj) {
    if (!ppvObj) return E_POINTER;
    const bool known = *riid == IID_IUnknown || *riid == IID_IDispatch;
    *ppvObj = known ? pThis : nullptr;
    return known ? S_OK : E_NOINTERFACE;
}

// Symbol: ?Release@CDHtmlElementEventSink@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_CDHtmlElementEventSink__UEAAKXZ(void*) { return 1; }

// The interface is always the one of Advise in the dialog, whatever the caller passes.
// Symbol: ?UnAdvise@CDHtmlElementEventSink@@QEAAJPEAUIUnknown@@AEBU_GUID@@@Z
extern "C" long MS_ABI impl__UnAdvise_CDHtmlElementEventSink__QEAAJPEAUIUnknown__AEBU_GUID___Z(
    void* pThis, IUnknown* pUnkObj, const GUID*) {
    return openmfc::dhtml::DisconnectSource(pUnkObj, DIID_HTMLElementEvents,
                                            static_cast<ElementSink*>(pThis)->cookie);
}

namespace openmfc::dhtml {
HRESULT AdviseElement(CDHtmlEventSink* handler, IDispatch* element, void** result) {
    *result = nullptr;
    void* storage = ::operator new(sizeof(ElementSink));
    auto* sink = static_cast<ElementSink*>(
        impl___0CDHtmlElementEventSink__QEAA_PEAVCDHtmlEventSink__PEAUIDispatch___Z(storage, handler, element));
    HRESULT hr = ConnectSource(element, IID_IDispatch, sink->Dispatch(), &sink->cookie);
    if (SUCCEEDED(hr)) {
        *result = sink;
        return hr;
    }
    DeleteSink(sink, 1);
    return hr;
}

void DestroyElementSink(void* object) {
    auto* sink = static_cast<ElementSink*>(object);
    if (!sink) return;
    DisconnectSource(sink->element, IID_IDispatch, sink->cookie);
    DeleteSink(sink, 1);
}

IUnknown* ElementIdentity(void* sink) { return static_cast<ElementSink*>(sink)->element; }
}
