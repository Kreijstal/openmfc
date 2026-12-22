#pragma once

#include "openmfc/afxmfc.h"
#include <atomic>
#include <oleacc.h>

// Shared IDispatch and IAccessible methods for ribbon objects. The proxies
// obtain data on each request so they can detect deletion of the UI object.
class RibbonAccessible : public IAccessible {
    std::atomic<ULONG> references{1};
    virtual HRESULT Data(VARIANT child, CAccessibilityData& data) const = 0;
    virtual HRESULT Current(VARIANT* result, bool focus) const = 0;

    HRESULT String(VARIANT child, BSTR* result, CString CAccessibilityData::* member) const {
        if (!result) return E_POINTER;
        *result = nullptr;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        const auto& text = data.*member;
        if (text.IsEmpty()) return S_FALSE;
        *result = ::SysAllocStringLen(text.GetString(), text.GetLength());
        return *result ? S_OK : E_OUTOFMEMORY;
    }

protected:
    virtual ~RibbonAccessible() = default;

public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (iid != IID_IUnknown && iid != IID_IDispatch && iid != __uuidof(IAccessible)) return E_NOINTERFACE;
        *out = static_cast<IAccessible*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++references; }
    ULONG STDMETHODCALLTYPE Release() override {
        const auto count = --references;
        if (!count) delete this;
        return count;
    }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT index, LCID locale, ITypeInfo** info) override {
        if (!info) return E_POINTER;
        *info = nullptr;
        if (index) return DISP_E_BADINDEX;
        constexpr GUID library = {0x1ea4dbf0, 0x3c3b, 0x11cf, {0x81,0x0c,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        ITypeLib* types = nullptr;
        HRESULT hr = ::LoadRegTypeLib(library, 1, 1, locale, &types);
        if (FAILED(hr)) return hr;
        hr = types->GetTypeInfoOfGuid(__uuidof(IAccessible), info);
        types->Release();
        return hr;
    }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR* names, UINT count, LCID locale, DISPID* ids) override {
        ITypeInfo* info = nullptr;
        HRESULT hr = GetTypeInfo(0, locale, &info);
        if (FAILED(hr)) return hr;
        hr = ::DispGetIDsOfNames(info, names, count, ids);
        info->Release();
        return hr;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID locale, WORD flags, DISPPARAMS* args,
                                     VARIANT* result, EXCEPINFO* exception, UINT* error) override {
        ITypeInfo* info = nullptr;
        HRESULT hr = GetTypeInfo(0, locale, &info);
        if (FAILED(hr)) return hr;
        hr = ::DispInvoke(static_cast<IAccessible*>(this), info, id, flags, args, result, exception, error);
        info->Release();
        return hr;
    }

    HRESULT STDMETHODCALLTYPE get_accName(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccName);
    }
    HRESULT STDMETHODCALLTYPE get_accDescription(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strDescription);
    }
    HRESULT STDMETHODCALLTYPE get_accKeyboardShortcut(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccKeys);
    }
    HRESULT STDMETHODCALLTYPE get_accDefaultAction(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccDefAction);
    }
    HRESULT STDMETHODCALLTYPE get_accValue(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccValue);
    }
    HRESULT STDMETHODCALLTYPE get_accHelp(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccHelp);
    }
    HRESULT STDMETHODCALLTYPE get_accRole(VARIANT child, VARIANT* out) override {
        if (!out) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        out->vt = VT_I4;
        out->lVal = data.m_nAccRole;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accState(VARIANT child, VARIANT* out) override {
        if (!out) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        out->vt = VT_I4;
        out->lVal = data.m_bAccState;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accHelpTopic(BSTR* file, VARIANT, long* topic) override {
        if (!file || !topic) return E_POINTER;
        *file = nullptr;
        *topic = 0;
        return S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE get_accFocus(VARIANT* out) override { return Current(out, true); }
    HRESULT STDMETHODCALLTYPE get_accSelection(VARIANT* out) override { return Current(out, false); }
    HRESULT STDMETHODCALLTYPE accLocation(long* x, long* y, long* w, long* h, VARIANT child) override {
        if (!x || !y || !w || !h) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        *x = data.m_rectAccLocation.left;
        *y = data.m_rectAccLocation.top;
        *w = data.m_rectAccLocation.Width();
        *h = data.m_rectAccLocation.Height();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE put_accName(VARIANT, BSTR) override { return E_ACCESSDENIED; }
    HRESULT STDMETHODCALLTYPE put_accValue(VARIANT, BSTR) override { return E_ACCESSDENIED; }
};

IDispatch* OpenMfcCategoryAccessible(CMFCRibbonCategory*, CMFCRibbonPanel* = nullptr);
IDispatch* OpenMfcTabsAccessible(CMFCRibbonBar*);
