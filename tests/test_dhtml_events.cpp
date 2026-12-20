// Exercise the x64 DHTML event interfaces without installing a browser engine.
#define CINTERFACE
#include <windows.h>
#include <exdisp.h>
#include <mshtml.h>
#include <ocidl.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cstring>

namespace {
HMODULE dll;
#define CHECK(expr) do { if (!(expr)) { std::printf("FAIL line %d, %s\n", __LINE__, #expr); std::exit(1); } } while (0)

template<class Fn>
Fn* method(const char* name) {
    auto entry = ::GetProcAddress(dll, name);
    if (!entry) {
        std::printf("Missing export %s\n", name);
        std::exit(2);
    }
    return reinterpret_cast<Fn*>(entry);
}

template<class T> T& field(void* object, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<BYTE*>(object) + offset);
}

// An MSHTML document can expose the same element under several names.
// Its identity through IUnknown determines which events require a new sink.
IWebBrowser2Vtbl browserTable{};
IHTMLDocument2Vtbl documentTable{};
IHTMLElementCollectionVtbl allTable{};
IHTMLWindow2Vtbl windowTable{};
IHTMLEventObjVtbl eventTable{};
IHTMLElementVtbl elementTable{};
IWebBrowser2 browser{&browserTable};
IHTMLDocument2 document{&documentTable};
IHTMLElementCollection all{&allTable};
IHTMLWindow2 windowObject{&windowTable};
IHTMLEventObj eventObject{&eventTable};
IHTMLElement element{&elementTable};
int outstandingReferences = 0;
LPCWSTR ready = L"complete";

struct Connection {
    IConnectionPointContainer container;
    IConnectionPoint point;
    IID iid;
    DWORD cookie;
    IDispatch* sink = nullptr;
    unsigned advised = 0, unadvised = 0;
};
IConnectionPointContainerVtbl containerTable{};
IConnectionPointVtbl pointTable{};
Connection page{{&containerTable}, {&pointTable}, DIID_HTMLDocumentEvents, 17};
Connection button{{&containerTable}, {&pointTable}, IID_IDispatch, 42};

template<class T> ULONG STDMETHODCALLTYPE retain(T*) { return ++outstandingReferences; }
template<class T> ULONG STDMETHODCALLTYPE release(T*) {
    CHECK(outstandingReferences > 0);
    return --outstandingReferences;
}
template<class T> HRESULT STDMETHODCALLTYPE query(T* object, REFIID iid, void** result) {
    *result = nullptr;
    if (iid == IID_IUnknown || iid == IID_IDispatch) *result = object;
    if (static_cast<void*>(object) == &document) {
        if (iid == IID_IHTMLDocument2) *result = &document;
        if (iid == IID_IConnectionPointContainer) *result = &page.container;
    }
    if (static_cast<void*>(object) == &element) {
        if (iid == IID_IHTMLElement) *result = &element;
        if (iid == IID_IConnectionPointContainer) *result = &button.container;
    }
    if (!*result) return E_NOINTERFACE;
    retain(object);
    return S_OK;
}
template<class T> void setup(T& table) {
    table.QueryInterface = query;
    table.AddRef = retain;
    table.Release = release;
}
template<class T> HRESULT supply(T** result, T* value) {
    *result = value;
    retain(value);
    return S_OK;
}
Connection* connection(IConnectionPoint* point) {
    return CONTAINING_RECORD(point, Connection, point);
}

void SetUpBrowser() {
    setup(browserTable);
    setup(documentTable);
    setup(allTable);
    setup(windowTable);
    setup(eventTable);
    setup(elementTable);
    setup(containerTable);
    setup(pointTable);
    browserTable.get_Document = [](IWebBrowser2*, IDispatch** result) {
        return supply(result, reinterpret_cast<IDispatch*>(&document));
    };
    documentTable.get_all = [](IHTMLDocument2*, IHTMLElementCollection** result) { return supply(result, &all); };
    documentTable.get_parentWindow = [](IHTMLDocument2*, IHTMLWindow2** result) { return supply(result, &windowObject); };
    documentTable.get_readyState = [](IHTMLDocument2*, BSTR* result) {
        *result = ::SysAllocString(ready);
        return S_OK;
    };
    windowTable.get_event = [](IHTMLWindow2*, IHTMLEventObj** result) { return supply(result, &eventObject); };
    eventTable.get_srcElement = [](IHTMLEventObj*, IHTMLElement** result) { return supply(result, &element); };
    allTable.item = [](IHTMLElementCollection*, VARIANT name, VARIANT, IDispatch** result) {
        CHECK(name.vt == VT_BSTR && name.bstrVal);
        CHECK(!std::wcscmp(name.bstrVal, L"save") || !std::wcscmp(name.bstrVal, L"alias"));
        return supply(result, reinterpret_cast<IDispatch*>(&element));
    };
    elementTable.get_id = [](IHTMLElement*, BSTR* result) { *result = ::SysAllocString(L"save"); return S_OK; };
    elementTable.get_className = [](IHTMLElement*, BSTR* result) { *result = ::SysAllocString(L"Action"); return S_OK; };
    elementTable.get_tagName = [](IHTMLElement*, BSTR* result) { *result = ::SysAllocString(L"BUTTON"); return S_OK; };
    containerTable.FindConnectionPoint = [](IConnectionPointContainer* container, REFIID iid, IConnectionPoint** out) {
        auto* source = CONTAINING_RECORD(container, Connection, container);
        CHECK(iid == source->iid);
        return supply(out, &source->point);
    };
    pointTable.Advise = [](IConnectionPoint* point, IUnknown* sink, DWORD* cookie) {
        auto* source = connection(point);
        CHECK(!source->sink && sink);
        CHECK(sink->lpVtbl->QueryInterface(sink, IID_IDispatch, reinterpret_cast<void**>(&source->sink)) == S_OK);
        *cookie = source->cookie;
        ++source->advised;
        return S_OK;
    };
    pointTable.Unadvise = [](IConnectionPoint* point, DWORD cookie) {
        auto* source = connection(point);
        CHECK(source->sink && cookie == source->cookie);
        source->sink->lpVtbl->Release(source->sink);
        source->sink = nullptr;
        ++source->unadvised;
        return S_OK;
    };
}

struct Entry {
    int type;
    DISPID id;
    LPCWSTR name;
    HRESULT (*handler)(void*, IHTMLElement*);
    int adjustment;
};
static_assert(sizeof(Entry) == 32);
void* activeDialog;
int called = 0;
HRESULT accepted(void* target, IHTMLElement* source) {
    CHECK(target == activeDialog && source == &element);
    ++called;
    return S_OK;
}
HRESULT cancelled(void* target, IHTMLElement* source) {
    accepted(target, source);
    return S_FALSE;
}
const Entry handlers[] = {
    {0, 7, L"wrong", cancelled, -0x130}, {0, 7, L"save", accepted, -0x130},
    {1, 8, L"action", accepted, -0x130}, {1, 8, L"Action", cancelled, -0x130},
    {2, 9, L"button", accepted, -0x130},
    {3, 10, L"save", accepted, -0x130}, {3, 11, L"alias", cancelled, -0x130},
    {5}
};
const Entry* PageMap(void* target, LPCWSTR pageName) {
    CHECK(target == activeDialog && !std::wcscmp(pageName, L"one.html"));
    return handlers;
}
void Fire(IDispatch* sink, DISPID id, HRESULT expected, VARTYPE type, VARIANT_BOOL value = VARIANT_TRUE) {
    CHECK(sink);
    VARIANT result{};
    result.vt = VT_ERROR;
    DISPPARAMS params{};
    CHECK(sink->lpVtbl->Invoke(sink, id, IID_NULL, 0, DISPATCH_METHOD,
                               &params, &result, nullptr, nullptr) == expected);
    CHECK(result.vt == type);
    if (type == VT_BOOL) CHECK(result.boolVal == value);
}

void CheckDialog() {
    alignas(8) BYTE dialog[0x2a0]{};
    activeDialog = dialog;
    CHECK(method<void*(void*, UINT, UINT, void*)>("??0CMultiPageDHtmlDialog@@QEAA@IIPEAVCWnd@@@Z")(
        dialog, 203, 319, nullptr) == dialog);
    auto* sink = reinterpret_cast<IDispatch*>(dialog + 0x130);
    CHECK(sink->lpVtbl && field<UINT>(dialog, 0x150) == 319 && field<DWORD>(dialog, 0x288) == 12);
    auto getDocument = method<HRESULT(void*, IHTMLDocument2**)>(
        "?GetDHtmlDocument@CDHtmlDialog@@UEAAJPEAPEAUIHTMLDocument2@@@Z");
    IHTMLDocument2* current = nullptr;
    CHECK(getDocument(sink, &current) == E_NOINTERFACE && !current);
    UINT count = 19;
    CHECK(sink->lpVtbl->GetTypeInfoCount(sink, &count) == E_NOTIMPL && count == 0);
    auto* baseMap = method<const Entry*()>("?GetDHtmlEventMap@@YAPEBUDHtmlEventMapEntry@@XZ")();
    CHECK(baseMap && baseMap->type == 0 && baseMap->id == -609 && baseMap->handler);
    CHECK(baseMap->adjustment == -0x130 && baseMap[1].type == 5);

    auto url = method<void(void*, void*, LPCWSTR)>(
        "?OnNavigateComplete@CMultiPageDHtmlDialog@@MEAAXPEAUIDispatch@@PEB_W@Z");
    auto complete = method<void(void*, void*, LPCWSTR)>(
        "?OnDocumentComplete@CDHtmlDialog@@UEAAXPEAUIDispatch@@PEB_W@Z");
    auto before = method<void(void*, void*, LPCWSTR)>(
        "?OnBeforeNavigate@CDHtmlDialog@@UEAAXPEAUIDispatch@@PEB_W@Z");
    auto getMap = method<const Entry*(void*)>(
        "?GetDHtmlEventMap@CMultiPageDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@XZ");
    CHECK(!getMap(sink));
    field<IWebBrowser2*>(dialog, 0x158) = &browser;
    url(dialog, &element, L"frame");
    CHECK(!getMap(sink) && !page.sink);
    void* slots[122]{};
    slots[121] = reinterpret_cast<void*>(&PageMap);
    auto* original = field<void*>(dialog, 0);
    field<void*>(dialog, 0) = slots;
    url(dialog, &browser, L"RES://Control.dll/one.html");
    field<void*>(dialog, 0) = original;
    CHECK(getMap(sink) == handlers && page.sink == sink && page.advised == 1);
    CHECK(!std::wcscmp(field<LPCWSTR>(dialog, 0x140), L"RES://Control.dll/one.html"));
    CHECK(field<DWORD>(dialog, 0x260) == 17);
    CHECK(getDocument(sink, &current) == S_OK && current == &document);
    current->lpVtbl->Release(current);
    Fire(sink, 7, S_OK, VT_BOOL);
    Fire(sink, 8, S_FALSE, VT_BOOL, VARIANT_FALSE);
    Fire(sink, 9, S_OK, VT_BOOL);
    Fire(sink, 10, DISP_E_MEMBERNOTFOUND, VT_EMPTY);
    CHECK(called == 3);

    complete(dialog, &browser, L"one.html");
    CHECK(button.advised == 1 && field<int>(dialog, 0x280) == 1);
    auto attached = method<BOOL(void*, void*)>("?IsSinkedElement@CDHtmlDialog@@IEAAHPEAUIDispatch@@@Z");
    CHECK(attached(dialog, &element) && !attached(dialog, &document));
    Fire(button.sink, 10, S_OK, VT_BOOL);
    CHECK(called == 4);
    ready = L"loading";
    CHECK(baseMap->handler(dialog, nullptr) == S_OK);
    CHECK(!attached(dialog, &element) && !button.sink && button.unadvised == 1);
    ready = L"complete";
    CHECK(baseMap->handler(dialog, nullptr) == S_OK);
    CHECK(button.advised == 2);
    before(dialog, &element, L"frame");
    CHECK(page.sink && button.sink);
    before(dialog, &browser, L"next");
    CHECK(!page.sink && !button.sink && page.unadvised == 1 && button.unadvised == 2);
    CHECK(!*field<LPCWSTR>(dialog, 0x140) && !field<void*>(dialog, 0x160));
    field<IWebBrowser2*>(dialog, 0x158) = nullptr;
    method<void(void*)>("??1CMultiPageDHtmlDialog@@UEAA@XZ")(dialog);
    CHECK(outstandingReferences == 0);
}
}

int main() {
    dll = ::LoadLibraryW(L"openmfc.dll");
    CHECK(dll);
    SetUpBrowser();
    CheckDialog();
    ::FreeLibrary(dll);
    std::puts("DHTML event checks passed");
}
