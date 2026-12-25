// COleDispatchDriver throws the error of the object as COleDispatchException and frees the
// strings of the EXCEPINFO.
#include <cstdio>
#include <cstring>
#include "openmfc/afxdisp.h"
#include <psapi.h>

class ErrorDispatch : public IDispatch {
public:
    ErrorDispatch() : m_ref(1) {}

    HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (riid == IID_IUnknown || riid == IID_IDispatch) {
            *ppvObject = static_cast<IDispatch*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG __stdcall AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_ref));
    }

    ULONG __stdcall Release() override {
        ULONG ref = static_cast<ULONG>(InterlockedDecrement(&m_ref));
        if (ref == 0) {
            delete this;
        }
        return ref;
    }

    HRESULT __stdcall GetTypeInfoCount(UINT* pctinfo) override {
        if (!pctinfo) {
            return E_POINTER;
        }
        *pctinfo = 0;
        return S_OK;
    }

    HRESULT __stdcall GetTypeInfo(UINT, LCID, ITypeInfo**) override {
        return E_NOTIMPL;
    }

    HRESULT __stdcall GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }

    HRESULT __stdcall Invoke(DISPID, REFIID, LCID, WORD,
                             DISPPARAMS*, VARIANT*, EXCEPINFO* pExcepInfo, UINT*) override {
        if (!pExcepInfo) {
            return E_POINTER;
        }
        pExcepInfo->wCode = 123;
        pExcepInfo->dwHelpContext = 77;
        pExcepInfo->bstrDescription = SysAllocString(L"boom");
        pExcepInfo->bstrSource = ::SysAllocStringLen(nullptr, 100000);
        pExcepInfo->bstrHelpFile = ::SysAllocStringLen(nullptr, 100000);
        ::memset(pExcepInfo->bstrSource, 1, 200000);
        ::memset(pExcepInfo->bstrHelpFile, 1, 200000);
        return DISP_E_EXCEPTION;
    }

private:
    ~ErrorDispatch() = default;
    LONG m_ref;
};

// Whether the call throws the error of the object.
bool Throws(COleDispatchDriver& driver) {
    try {
        driver.InvokeHelper(1, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
    } catch (COleDispatchException* error) {
        const bool same = error->m_wCode == 123 && error->m_dwHelpContext == 77 && error->m_strDescription == L"boom";
        error->Delete();
        return same;
    }
    return false;
}

SIZE_T UsedMemory() {
    PROCESS_MEMORY_COUNTERS counters{sizeof(counters)};
    ::K32GetProcessMemoryInfo(::GetCurrentProcess(), &counters, sizeof(counters));
    return counters.PagefileUsage;
}

int main() {
    auto* dispatch = new ErrorDispatch;
    int result = 0;
    {
        COleDispatchDriver driver(dispatch, FALSE);
        for (int i = 0; i < 20 && !result; ++i)
            if (!Throws(driver)) result = 1;
        if (result) std::printf("FAIL: the error of the object is not thrown\n");
        // 400 KB in each call.
        const SIZE_T before = UsedMemory();
        for (int i = 0; i < 500 && !result; ++i) Throws(driver);
        const SIZE_T after = UsedMemory();
        if (!result && after > before + 50000000) {
            std::printf("FAIL: the strings are not freed\n");
            result = 1;
        }
    }
    dispatch->Release();
    if (!result) std::printf("OK: COleDispatchDriver throws the error of the object and frees its strings\n");
    return result;
}
