#define OPENMFC_APPCORE_IMPL
#include "detail/DispatchInvoke.h"
#include <algorithm>
#include <vector>

namespace {
constexpr BYTE kByReference = 0x40;     // VT_MFCBYREF

// The arguments of one IDispatch::Invoke, last one first. Strings are copies,
// objects and variants stay property of the caller.
class DispatchArguments {
public:
    DispatchArguments(const BYTE* types, va_list list) {
        for (; types && *types; ++types) {
            values_.push_back(Read(*types, list));
            if (*types == VT_BSTR) strings_.push_back(values_.back().bstrVal);
            if (*types == (VT_BOOL | kByReference) && values_.back().byref) {
                // The program has a BOOL, the object expects a VARIANT_BOOL.
                BOOL* const flag = static_cast<BOOL*>(values_.back().byref);
                *values_.back().pboolVal = *flag ? VARIANT_TRUE : VARIANT_FALSE;
                flags_.push_back(flag);
            }
        }
        std::reverse(values_.begin(), values_.end());
    }
    ~DispatchArguments() {
        for (BSTR text : strings_) ::SysFreeString(text);
        for (BOOL* flag : flags_) *flag = *reinterpret_cast<VARIANT_BOOL*>(flag) != VARIANT_FALSE;
    }
    DispatchArguments(const DispatchArguments&) = delete;
    DispatchArguments& operator=(const DispatchArguments&) = delete;

    VARIANTARG* Data() { return values_.empty() ? nullptr : values_.data(); }
    UINT Count() const { return static_cast<UINT>(values_.size()); }

private:
    static VARIANTARG Read(BYTE type, va_list& list) {
        VARIANTARG value;
        ::VariantInit(&value);
        value.vt = type;
        if (type & kByReference) {
            value.vt = static_cast<VARTYPE>((type & ~kByReference) | VT_BYREF);
            value.byref = va_arg(list, void*);
            return value;
        }
        switch (type) {
        case VT_BOOL:
            value.boolVal = va_arg(list, BOOL) ? VARIANT_TRUE : VARIANT_FALSE;
            break;
        case VT_I1: case VT_UI1:
            value.bVal = static_cast<BYTE>(va_arg(list, int));
            break;
        case VT_I2: case VT_UI2:
            value.iVal = static_cast<SHORT>(va_arg(list, int));
            break;
        case VT_I4: case VT_UI4: case VT_INT: case VT_UINT: case VT_ERROR:
            value.lVal = va_arg(list, long);
            break;
        case VT_R4:
            value.fltVal = static_cast<float>(va_arg(list, double));
            break;
        case VT_R8: case VT_DATE:
            value.dblVal = va_arg(list, double);
            break;
        case VT_CY:
            value.cyVal = *va_arg(list, CY*);
            break;
        case VT_BSTR: {
            const wchar_t* text = va_arg(list, const wchar_t*);
            value.bstrVal = ::SysAllocString(text);
            if (text && !value.bstrVal) AfxThrowMemoryException();
            break;
        }
        case VT_VARIANT:
            value = *va_arg(list, VARIANT*);
            break;
        default:
            value.llVal = va_arg(list, LONGLONG);
            break;
        }
        return value;
    }

    std::vector<VARIANTARG> values_;
    std::vector<BSTR> strings_;
    std::vector<BOOL*> flags_;
};

struct ResultVariant : VARIANT {
    ResultVariant() { ::VariantInit(this); }
    ~ResultVariant() { ::VariantClear(this); }
    ResultVariant(const ResultVariant&) = delete;
    ResultVariant& operator=(const ResultVariant&) = delete;
};

CString TakeString(BSTR text) {
    CString copy(text ? text : L"");
    ::SysFreeString(text);
    return copy;
}

[[noreturn]] void ThrowDispatchError(HRESULT hr, EXCEPINFO& info) {
    if (hr == DISP_E_EXCEPTION && info.pfnDeferredFillIn) info.pfnDeferredFillIn(&info);
    const CString source = TakeString(info.bstrSource);
    const CString description = TakeString(info.bstrDescription);
    const CString helpFile = TakeString(info.bstrHelpFile);
    if (hr == DISP_E_EXCEPTION) {
        auto* error = new COleDispatchException(description, info.dwHelpContext, info.wCode);
        error->m_strSource = source;
        error->m_strHelpFile = helpFile;
        error->m_scError = info.scode;
        error->m_dwHelpContext = info.dwHelpContext;   // the constructor adds a base to it
        throw error;
    }
    AfxThrowOleException(hr);
    throw;   // not reached
}

// Writes a result as the C++ type that belongs to the requested variant type.
void StoreResult(VARIANT& value, VARTYPE type, void* target) {
    if (type == VT_VARIANT) {
        *static_cast<VARIANT*>(target) = value;
        ::VariantInit(&value);
        return;
    }
    if (value.vt != type) {
        HRESULT hr = ::VariantChangeType(&value, &value, 0, type);
        if (FAILED(hr)) AfxThrowOleException(hr);
    }
    switch (type) {
    case VT_BOOL:
        *static_cast<BOOL*>(target) = value.boolVal != VARIANT_FALSE;
        break;
    case VT_I1: case VT_UI1:
        *static_cast<BYTE*>(target) = value.bVal;
        break;
    case VT_I2: case VT_UI2:
        *static_cast<SHORT*>(target) = value.iVal;
        break;
    case VT_I4: case VT_UI4: case VT_INT: case VT_UINT: case VT_ERROR:
        *static_cast<LONG*>(target) = value.lVal;
        break;
    case VT_R4:
        *static_cast<float*>(target) = value.fltVal;
        break;
    case VT_BSTR:
        *static_cast<CString*>(target) = value.bstrVal ? value.bstrVal : L"";
        break;
    case VT_DISPATCH: case VT_UNKNOWN:
        *static_cast<IUnknown**>(target) = value.punkVal;
        ::VariantInit(&value);
        break;
    default:   // the other types are eight bytes long
        *static_cast<LONGLONG*>(target) = value.llVal;
        break;
    }
}
}

void openmfc::detail::InvokeDispatch(IDispatch* object, DISPID id, WORD flags, VARTYPE type, void* value,
                                     const BYTE* types, va_list list) {
    DispatchArguments arguments(types, list);
    DISPPARAMS params{arguments.Data(), nullptr, arguments.Count(), 0};
    DISPID put = DISPID_PROPERTYPUT;
    if (flags & (DISPATCH_PROPERTYPUT | DISPATCH_PROPERTYPUTREF)) {
        params.rgdispidNamedArgs = &put;
        params.cNamedArgs = 1;
    }
    ResultVariant result;
    EXCEPINFO error{};
    UINT badArgument = 0;
    HRESULT hr = object->Invoke(id, IID_NULL, 0, flags, &params,
                                      type == VT_EMPTY ? nullptr : &result, &error, &badArgument);
    if (FAILED(hr)) ThrowDispatchError(hr, error);
    if (type != VT_EMPTY && value) StoreResult(result, type, value);
}

void COleDispatchDriver::InvokeHelperV(DISPID id, WORD flags, VARTYPE type, void* result, const BYTE* types, va_list list) {
    // A driver without an object ignores calls.
    if (m_lpDispatch) openmfc::detail::InvokeDispatch(m_lpDispatch, id, flags, type, result, types, list);
}
