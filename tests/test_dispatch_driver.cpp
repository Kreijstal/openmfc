// COleDispatchDriver: how arguments reach IDispatch::Invoke, how results are converted to C++ types,
// and which exceptions follow from errors.
#include <afxwin.h>
#include <afxdisp.h>
#include <cstdio>
#include <cstring>

static int g_failed, g_checks;
#define CHECK(e) do { ++g_checks; if (!(e)) { ++g_failed; printf("FAILED line %d: %s\n", __LINE__, #e); } } while (0)

CWinApp theApp;

struct Target : IDispatch {
    long references = 1;
    WORD flags = 0;
    int calls = 0;
    UINT named = 0;
    COleVariant arguments[4], result;
    VARTYPE types[4] = {};
    HRESULT error = S_OK;
    bool deferred = false;

    static HRESULT STDMETHODCALLTYPE FillIn(EXCEPINFO* info) { info->bstrDescription = ::SysAllocString(L"later"); info->wCode = 77; return S_OK; }

    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = iid == IID_IUnknown || iid == IID_IDispatch ? this : nullptr;
        if (*object) AddRef();
        return *object ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP GetTypeInfoCount(UINT* count) override { *count = 0; return S_OK; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo** info) override { *info = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override { return DISP_E_UNKNOWNNAME; }
    STDMETHODIMP Invoke(DISPID, REFIID, LCID, WORD how, DISPPARAMS* params, VARIANT* value, EXCEPINFO* info, UINT*) override {
        ++calls;
        flags = how;
        named = params->cNamedArgs;
        for (UINT i = 0; i < params->cArgs && i < 4; ++i) {
            // Written from left to right, passed from right to left.
            const VARIANT& argument = params->rgvarg[params->cArgs - 1 - i];
            types[i] = argument.vt;
            if (argument.vt == (VT_BYREF | VT_I2)) *argument.piVal = 9;
            else if (argument.vt == (VT_BYREF | VT_BSTR)) { ::SysFreeString(*argument.pbstrVal); *argument.pbstrVal = ::SysAllocString(L"new"); }
            else if (!(argument.vt & VT_BYREF)) arguments[i] = argument;
        }
        if (error == DISP_E_EXCEPTION) {
            std::memset(info, 0, sizeof(*info));
            if (deferred) info->pfnDeferredFillIn = FillIn;
            else {
                info->wCode = 5;
                info->bstrDescription = ::SysAllocString(L"wrong");
                info->bstrSource = ::SysAllocString(L"target");
            }
        }
        if (FAILED(error)) return error;
        return value ? ::VariantCopy(value, &result) : S_OK;
    }
};

template<class Call> static CString Message(Call call) {
    try { call(); } catch (COleDispatchException* error) {
        CString text;
        text.Format(L"%d %s %s", error->m_wCode, error->m_strDescription.GetString(), error->m_strSource.GetString());
        error->Delete();
        return text;
    } catch (COleException* error) {
        CString text;
        text.Format(L"%08lx", error->m_sc);
        error->Delete();
        return text;
    }
    return L"";
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    Target target;
    COleDispatchDriver driver(&target, FALSE);

    static BYTE plain[] = VTS_I2 VTS_I4 VTS_WBSTR VTS_BOOL;
    driver.InvokeHelper(1, DISPATCH_METHOD, VT_EMPTY, nullptr, plain, 1, 70000L, L"text", TRUE);
    CHECK(target.calls == 1 && target.flags == DISPATCH_METHOD && target.named == 0);
    CHECK(target.arguments[0].iVal == 1 && target.arguments[1].lVal == 70000 && !wcscmp(target.arguments[2].bstrVal, L"text"));
    CHECK(target.types[3] == VT_BOOL && target.arguments[3].boolVal == VARIANT_TRUE);
    static BYTE real[] = VTS_R4 VTS_R8 VTS_UI1 VTS_DISPATCH;
    driver.InvokeHelper(1, DISPATCH_METHOD, VT_EMPTY, nullptr, real, 1.5f, -2.5, 200, &target);
    CHECK(target.arguments[0].fltVal == 1.5f && target.arguments[1].dblVal == -2.5 && target.arguments[2].bVal == 200);
    CHECK(target.arguments[3].pdispVal == &target);
    target.arguments[3].Clear();
    CHECK(target.references == 1);

    static BYTE references[] = VTS_PI2 VTS_PBSTR;
    short number = 1;
    BSTR text = ::SysAllocString(L"old");
    driver.InvokeHelper(1, DISPATCH_METHOD, VT_EMPTY, nullptr, references, &number, &text);
    CHECK(number == 9 && !wcscmp(text, L"new"));
    ::SysFreeString(text);

    driver.SetProperty(2, VT_BSTR, L"value");
    CHECK(target.flags == DISPATCH_PROPERTYPUT && target.named == 1 && !wcscmp(target.arguments[0].bstrVal, L"value"));
    driver.SetProperty(2, VT_DISPATCH, &target);
    CHECK(target.flags == DISPATCH_PROPERTYPUTREF);
    target.arguments[0].Clear();

    target.result = COleVariant(L"12");
    long whole = 0;
    double floating = 0;
    BOOL flag = 7;
    CString string;
    driver.GetProperty(3, VT_I4, &whole);
    driver.GetProperty(3, VT_R8, &floating);
    driver.GetProperty(3, VT_BSTR, &string);
    CHECK(target.flags == DISPATCH_PROPERTYGET && whole == 12 && floating == 12 && string == L"12");
    target.result = COleVariant(5L);
    driver.GetProperty(3, VT_BOOL, &flag);
    driver.GetProperty(3, VT_BSTR, &string);
    CHECK(flag == TRUE && string == L"5");
    target.result = COleVariant(L"text");
    CHECK(Message([&] { driver.GetProperty(3, VT_I4, &whole); }) == L"80020005" && whole == 12);

    target.error = E_ACCESSDENIED;
    CHECK(Message([&] { driver.SetProperty(2, VT_I4, 1L); }) == L"80070005");
    target.error = DISP_E_EXCEPTION;
    CHECK(Message([&] { driver.SetProperty(2, VT_I4, 1L); }) == L"5 wrong target");
    target.deferred = true;
    CHECK(Message([&] { driver.SetProperty(2, VT_I4, 1L); }) == L"77 later ");

    COleDispatchDriver none;
    none.SetProperty(2, VT_I4, 1L);
    none.GetProperty(2, VT_I4, &whole);
    CHECK(whole == 12 && target.references == 1);

    printf("dispatch driver: %d checks, %d failed\n", g_checks, g_failed);
    ::TerminateProcess(::GetCurrentProcess(), g_failed != 0);
}
