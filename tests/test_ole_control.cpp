#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <atlcom.h>
#include <cstdio>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Host : CWnd {
    using CWnd::GetControlContainer;
};

// A windowless control supplied by an SDK site factory. It deliberately has
// no registry entry, server DLL or dependency on an installed web browser.
struct Control final : IOleObject, IOleInPlaceObjectWindowless, IQuickActivate,
                       IPersistStreamInit, IDispatch {
    LONG refs = 1;
    int activations = 0, quick = 0, loads = 0, initializations = 0, messages = 0;
    BOOL allowQuick = TRUE, reject = FALSE;
    long number = 0;
    SIZE extent{2540, 2540};
    CComPtr<IOleClientSite> client;
    CComBSTR caption;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IOleObject || id == IID_IUnknown) *out = static_cast<IOleObject*>(this);
        if (id == IID_IOleWindow || id == IID_IOleInPlaceObject || id == IID_IOleInPlaceObjectWindowless)
            *out = static_cast<IOleInPlaceObjectWindowless*>(this);
        if (allowQuick && id == IID_IQuickActivate) *out = static_cast<IQuickActivate*>(this);
        if (id == IID_IPersistStreamInit || id == IID_IPersistStream || id == IID_IPersist)
            *out = static_cast<IPersistStreamInit*>(this);
        if (id == IID_IDispatch) *out = static_cast<IDispatch*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { CHECK(refs > 1); return --refs; }

    HRESULT STDMETHODCALLTYPE SetClientSite(IOleClientSite* site) override { client = site; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetClientSite(IOleClientSite** site) override { return client.CopyTo(site); }
    HRESULT STDMETHODCALLTYPE SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE Close(DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetMoniker(DWORD, IMoniker*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD, DWORD, IMoniker**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetClipboardData(DWORD, IDataObject**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE DoVerb(LONG verb, MSG*, IOleClientSite* site, LONG, HWND host,
                                      LPCRECT bounds) override {
        if (verb != OLEIVERB_INPLACEACTIVATE) return S_OK;
        CHECK(::IsWindow(host) && site && bounds);
        if (reject) return E_FAIL;
        ++activations;
        CComQIPtr<IOleInPlaceSiteWindowless> inplace(site);
        CHECK(inplace);
        if (!inplace) return E_NOINTERFACE;
        BOOL noRedraw = TRUE;
        HRESULT hr = inplace->OnInPlaceActivateEx(&noRedraw, ACTIVATE_WINDOWLESS);
        CHECK(hr == S_OK && !noRedraw);
        return hr;
    }
    HRESULT STDMETHODCALLTYPE EnumVerbs(IEnumOLEVERB**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Update() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE IsUpToDate() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID* id) override { *id = CLSID_NULL; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetUserType(DWORD, LPOLESTR*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetExtent(DWORD, SIZEL* size) override { extent = *size; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetExtent(DWORD, SIZEL* size) override { *size = extent; return S_OK; }
    HRESULT STDMETHODCALLTYPE Advise(IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE Unadvise(DWORD) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE EnumAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetMiscStatus(DWORD, DWORD* status) override {
        *status = OLEMISC_SETCLIENTSITEFIRST;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetColorScheme(LOGPALETTE*) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetWindow(HWND* out) override { *out = nullptr; return E_FAIL; }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE InPlaceDeactivate() override {
        CComQIPtr<IOleInPlaceSite> inplace(client);
        return inplace ? inplace->OnInPlaceDeactivate() : S_OK;
    }
    HRESULT STDMETHODCALLTYPE UIDeactivate() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetObjectRects(LPCRECT, LPCRECT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ReactivateAndUndo() override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE OnWindowMessage(UINT, WPARAM, LPARAM, LRESULT* result) override {
        ++messages;
        *result = 462;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDropTarget(IDropTarget**) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE QuickActivate(QACONTAINER* host, QACONTROL* result) override {
        CHECK(host->cbSize == sizeof(*host) && result->cbSize == sizeof(*result));
        CHECK(host->pPropertyNotifySink && host->pClientSite);
        CHECK(host->dwAmbientFlags & QACONTAINER_USERMODE);
        client = host->pClientSite;
        result->dwMiscStatus = OLEMISC_SETCLIENTSITEFIRST;
        ++quick;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetContentExtent(LPSIZEL size) override { extent = *size; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetContentExtent(LPSIZEL size) override { *size = extent; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetClassID(CLSID* id) override { return GetUserClassID(id); }
    HRESULT STDMETHODCALLTYPE IsDirty() override { return S_FALSE; }
    HRESULT STDMETHODCALLTYPE InitNew() override { CHECK(client); ++initializations; return S_OK; }
    HRESULT STDMETHODCALLTYPE Load(IStream* stream) override {
        CHECK(client);
        ULONG count = 0;
        ++loads;
        HRESULT hr = stream->Read(&number, sizeof(number), &count);
        return count == sizeof(number) ? hr : STG_E_READFAULT;
    }
    HRESULT STDMETHODCALLTYPE Save(IStream*, BOOL) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetSizeMax(ULARGE_INTEGER*) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* size) override { *size = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID, WORD flags, DISPPARAMS* args,
                                      VARIANT* result, EXCEPINFO*, UINT*) override {
        if ((flags & DISPATCH_PROPERTYPUT) && args->cArgs == 1) {
            CHECK(args->cNamedArgs == 1 && args->rgdispidNamedArgs[0] == DISPID_PROPERTYPUT);
            if (id == DISPID_CAPTION) caption = args->rgvarg[0].bstrVal;
            if (id == 444) number = args->rgvarg[0].lVal;
            return S_OK;
        }
        if (result && (flags & DISPATCH_PROPERTYGET)) {
            if (id == DISPID_CAPTION) {
                result->vt = VT_BSTR;
                result->bstrVal = caption.Copy();
            } else if (id == DISPID_ENABLED) {
                result->vt = VT_BOOL;
                result->boolVal = VARIANT_TRUE;
            } else {
                result->vt = VT_I4;
                result->lVal = id == 444 ? number : 0;
            }
            return S_OK;
        }
        return DISP_E_MEMBERNOTFOUND;
    }
};

struct Factory final : IControlSiteFactory {
    Control object;
    int calls = 0;
    COleControlSite* CreateSite(COleControlContainer* parent, const CControlCreationInfo&) override {
        ++calls;
        auto* site = new COleControlSite(parent);
        site->m_pObject = &object;
        object.AddRef();
        return site;
    }
};

void testControl(Host& host, Factory& factory, bool stream) {
    CWnd wrapper;
    CMemFile file;
    LONG marker = 0x13456;
    file.Write(&marker, sizeof(marker));
    file.SeekToBegin();
    auto& object = factory.object;
    object.allowQuick = !stream;
    int previous = factory.calls;
    RECT rect{7, 11, 67, 45};
    BOOL created = wrapper.CreateControl(CLSID_NULL, L"Sample", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                                         rect, &host, 312, stream ? &file : nullptr);
    CHECK(created && factory.calls == previous + 1);
    if (!created) return;
    auto* container = host.GetControlContainer();
    auto* site = container ? container->FindItem(312) : nullptr;
    CHECK(site && site->m_pWndCtrl == &wrapper && site->m_bIsWindowless);
    CHECK(container && container->m_nWindowlessControls == 1);
    CHECK(wrapper.GetControlUnknown() == static_cast<IOleObject*>(&object));
    CHECK(object.caption == L"Sample");
    CHECK(object.quick == 1);
    if (stream) CHECK(object.loads == 1 && object.number == marker);
    else CHECK(object.initializations == 1);
    if (!site) return;
    site->SetProperty(444, VT_I4, 321L);
    LONG number = 0;
    site->GetProperty(444, VT_I4, &number);
    CHECK(number == 321);
    CString text;
    site->GetWindowText(text);
    CHECK(text == L"Sample");
    LRESULT result = -1;
    CHECK(!container->HandleWindowlessMessage(WM_MOUSEMOVE, 0, MAKELPARAM(1, 1), &result));
    CHECK(container->HandleWindowlessMessage(WM_MOUSEMOVE, 0, MAKELPARAM(12, 14), &result));
    CHECK(result == 462);
    CHECK(container->HandleWindowlessMessage(WM_KEYDOWN, VK_SPACE, 0, &result));
    CHECK(result == 462);
    {
        CComPtr<IOleContainer> parent;
        CHECK(object.client && object.client->GetContainer(&parent) == S_OK);
        CComPtr<IEnumUnknown> objects;
        if (parent) CHECK(parent->EnumObjects(OLECONTF_EMBEDDINGS, &objects) == S_OK);
        if (objects) {
            CComPtr<IUnknown> first;
            ULONG fetched = 0;
            CHECK(objects->Next(1, &first, &fetched) == S_OK && fetched == 1);
            CHECK(first == static_cast<IOleObject*>(&object));
            CHECK(objects->Reset() == S_OK);
            CComPtr<IEnumUnknown> clone;
            CHECK(objects->Clone(&clone) == S_OK);
            if (clone) {
                CHECK(clone->Skip(1) == S_FALSE);
                CComPtr<IUnknown> after;
                CHECK(clone->Next(1, &after, &fetched) == S_FALSE && !fetched);
                CHECK(objects->Next(1, &after, &fetched) == S_OK && fetched == 1);
            }
        }
    }
    CHECK(wrapper.DestroyWindow());
    CHECK(!wrapper.GetControlUnknown());
    CHECK(!container->FindItem(312));
    CHECK(!container->m_nWindowlessControls);
    CHECK(object.refs == 1);
}
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0) || !AfxOleInit())
        return 2;
    AfxEnableControlContainer();
    {
        Host host;
        Factory factory;
        HWND hwnd = ::CreateWindowW(L"STATIC", L"Control", WS_POPUP, 0, 0, 200, 150,
                                     nullptr, nullptr, nullptr, nullptr);
        CHECK(hwnd && host.Attach(hwnd));
        AfxRegisterSiteFactory(&factory);
        AfxRegisterSiteFactory(&factory);
        testControl(host, factory, false);
        testControl(host, factory, true);
        {
            CWnd rejected;
            factory.object.reject = TRUE;
            RECT rect{1, 2, 31, 32};
            CHECK(!rejected.CreateControl(CLSID_NULL, L"Rejected", WS_CHILD | WS_VISIBLE,
                                          rect, &host, 313));
            CHECK(!host.GetControlContainer()->FindItem(313));
            CHECK(!rejected.GetControlUnknown());
            CHECK(factory.object.refs == 1);
        }
        CHECK(AfxUnregisterSiteFactory(&factory));
        CHECK(!AfxUnregisterSiteFactory(&factory));
        host.Detach();
        ::DestroyWindow(hwnd);
    }
    AfxOleTerm(FALSE);
    if (!failures) std::puts("OLE activation, stream and windowless message tests passed");
    return failures ? 1 : 0;
}
