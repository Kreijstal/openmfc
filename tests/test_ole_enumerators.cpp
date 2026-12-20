#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <ocidl.h>
#include <cstdio>

namespace {
CWinApp app;
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "Line %d failed: %s\n", __LINE__, #test); return 1; } } while (0)

struct Point : IConnectionPoint {
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IConnectionPoint) return E_NOINTERFACE;
        *out = this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE GetConnectionInterface(IID* out) override {
        *out = IID_IPropertyNotifySink;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetConnectionPointContainer(IConnectionPointContainer**) override { return E_NOINTERFACE; }
    HRESULT STDMETHODCALLTYPE Advise(IUnknown*, DWORD*) override { return CONNECT_E_CANNOTCONNECT; }
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD) override { return CONNECT_E_NOCONNECTION; }
    HRESULT STDMETHODCALLTYPE EnumConnections(IEnumConnections**) override { return E_NOTIMPL; }
};

// Microsoft MFC exports these private types by ordinal. Exercise their constructors
// and the COM interface through the public x64 ABI.
int CheckData(HMODULE module) {
    struct Data {
        void* vtable;
        void* exchange;
        int control, type;
        void* value;
        UINT bytes;
        LPCWSTR property;
    } record{};
    using Construct = Data* (*)(Data*, void*, int, int, void*, UINT, LPCWSTR);
    auto construct = reinterpret_cast<Construct>(GetProcAddress(module, MAKEINTRESOURCEA(319)));
    CHECK(construct);
    int exchange, value;
    LPCWSTR name = L"Text";
    CHECK(construct(&record, &exchange, 37, 42, &value, sizeof(value), name) == &record);
    CHECK(record.vtable && record.exchange == &exchange && record.control == 37);
    CHECK(record.type == 42 && record.value == &value && record.bytes == sizeof(value));
    CHECK(record.property == name);
    reinterpret_cast<CObject*>(&record)->CObject::~CObject();
    return 0;
}

int CheckPoints(HMODULE module) {
    using Construct = void* (*)(void*, const void*, UINT);
    using Add = void (*)(void*, IConnectionPoint*);
    using Next = BOOL (*)(void*, IConnectionPoint**);
    using Destroy = void (*)(void*);
    auto construct = reinterpret_cast<Construct>(GetProcAddress(module, MAKEINTRESOURCEA(478)));
    auto add = reinterpret_cast<Add>(GetProcAddress(module, MAKEINTRESOURCEA(1827)));
    auto next = reinterpret_cast<Next>(GetProcAddress(module, MAKEINTRESOURCEA(10676)));
    auto destroy = reinterpret_cast<Destroy>(GetProcAddress(module, MAKEINTRESOURCEA(1115)));
    CHECK(construct && add && next && destroy);
    Point a, b, c;
    alignas(8) BYTE storage[0x78]{};
    CHECK(construct(storage, nullptr, 0) == storage);
    CHECK(*reinterpret_cast<SIZE_T*>(storage + 0x40) == sizeof(IConnectionPoint*));
    IConnectionPoint* point = nullptr;
    CHECK(!next(storage, &point));
    add(storage, &a);
    add(storage, &b);
    add(storage, &c);
    CHECK(a.refs == 2 && b.refs == 2 && c.refs == 2);
    CHECK(next(storage, &point) && point == &a && a.refs == 3);
    point->Release();
    auto* enumerator = reinterpret_cast<IEnumConnectionPoints*>(storage + 0x68);
    IEnumConnectionPoints* queried = nullptr;
    CHECK(enumerator->QueryInterface(IID_PPV_ARGS(&queried)) == S_OK && queried == enumerator);
    queried->Release();
    IConnectionPoint* results[3]{};
    ULONG fetched = 0;
    CHECK(enumerator->Next(3, results, &fetched) == S_FALSE && fetched == 2);
    CHECK(results[0] == &b && results[1] == &c && b.refs == 3 && c.refs == 3);
    results[0]->Release();
    results[1]->Release();
    CHECK(enumerator->Reset() == S_OK);
    CHECK(enumerator->Skip(1) == S_OK);
    CHECK(enumerator->Next(1, &point, nullptr) == S_OK && point == &b);
    point->Release();
    destroy(storage);
    CHECK(a.refs == 1 && b.refs == 1 && c.refs == 1);
    return 0;
}
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    HMODULE module = ::GetModuleHandleW(L"openmfc.dll");
    if (!module) module = ::GetModuleHandleW(L"mfc140u.dll");
    CHECK(module);
    CHECK(CheckData(module) == 0);
    CHECK(CheckPoints(module) == 0);
    std::puts("OLE property exchange records and connection point enumeration passed");
    return 0;
}
