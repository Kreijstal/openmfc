#pragma once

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
    using CWnd::InitControlContainer;
};

// A windowless control supplied by an SDK site factory. It deliberately has
// no registry entry, server DLL or dependency on an installed web browser.
struct Control final : IOleObject, IOleInPlaceObjectWindowless, IQuickActivate,
                       IPersistStreamInit, IDispatch {
    LONG refs = 1;
    IUnknown* provider = nullptr;
    int activations = 0, quick = 0, loads = 0, initializations = 0, messages = 0;
    BOOL allowQuick = TRUE, reject = FALSE;
    HRESULT verbResult = S_OK;
    HRESULT current = S_OK, updateResult = S_OK;
    int updates = 0;
    CLSID classID = CLSID_NULL;
    LONG verbIndex = 0;
    MSG* verbMessage = nullptr;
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
        if (!*out) return provider ? provider->QueryInterface(id, out) : E_NOINTERFACE;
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
    HRESULT STDMETHODCALLTYPE DoVerb(LONG verb, MSG* msg, IOleClientSite* site, LONG index, HWND host,
                                      LPCRECT bounds) override {
        verbIndex = index;
        verbMessage = msg;
        if (verb != OLEIVERB_INPLACEACTIVATE) return verbResult;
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
    HRESULT STDMETHODCALLTYPE Update() override { ++updates; return updateResult; }
    HRESULT STDMETHODCALLTYPE IsUpToDate() override { return current; }
    HRESULT STDMETHODCALLTYPE GetUserClassID(CLSID* id) override { *id = classID; return S_OK; }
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

} // namespace
