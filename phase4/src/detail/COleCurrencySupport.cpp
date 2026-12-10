#include "COleCurrencySupport.h"

static_assert(offsetof(COleCurrency, m_status) == 8, "m_status @8");
namespace openmfc { namespace detail { namespace colecurrency {
// Symbol: ?Format@COleCurrency@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@KK@Z
extern "C" CString* MS_ABI impl__Format_COleCurrency__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__KK_Z(
    const COleCurrency* currency, CString* result, DWORD flags, LCID lcid) {
    // Retail RVA 0x26f7a0: this precedes the hidden CString result pointer.
    new(result) CString;
    if(currency->m_status==COleCurrency::CY_NULL)return result;
    if(currency->m_status==COleCurrency::CY_INVALID) {
        if(!result->LoadString(0xf098))AfxThrowInvalidArgException();
        return result;
    }
    BSTR text=nullptr;
    HRESULT status=::VarBstrFromCy(currency->m_cur,lcid,flags,&text);
    if(FAILED(status)) {
        if(status==E_OUTOFMEMORY)AfxThrowMemoryException();
        AfxThrowOleException(status);
    }
    *result=text;
    ::SysFreeString(text);
    return result;
}
ComparisonStatus CurrencyStatusFromPair(const COleCurrency* lhs, const COleCurrency* rhs) {
    if (!lhs || !rhs) return CMP_INVALID;
    if (lhs->m_status == COleCurrency::CY_NULL || rhs->m_status == COleCurrency::CY_NULL) {
        return CMP_NULL;
    }
    if (lhs->m_status != COleCurrency::CY_VALID || rhs->m_status != COleCurrency::CY_VALID) {
        return CMP_INVALID;
    }
    return CMP_VALID;
}
ComparisonStatus CurrencyStatusSingle(const COleCurrency* value) {
    if (!value) return CMP_INVALID;
    if (value->m_status == COleCurrency::CY_NULL) return CMP_NULL;
    if (value->m_status != COleCurrency::CY_VALID) return CMP_INVALID;
    return CMP_VALID;
}
} } }  // namespace openmfc::detail::colecurrency
