#include "detail/CWndAccessibilityProtocol.h"
#include <cstddef>
#include <cwchar>
#include "detail/InterfaceMapsSupport.h"

namespace {

constexpr ptrdiff_t kCWndXAccessibleOffset = 0x60;
constexpr ptrdiff_t kCWndXAccessibleServerOffset = 0x68;

inline CWnd* OuterFromXAccessible(void* pIface) {
    return reinterpret_cast<CWnd*>(static_cast<char*>(pIface) - kCWndXAccessibleOffset);
}
inline CWnd* OuterFromXAccessibleServer(void* pIface) {
    return reinterpret_cast<CWnd*>(static_cast<char*>(pIface) - kCWndXAccessibleServerOffset);
}

}  // namespace

// --- IDispatch part of XAccessible ------------------------------------------

// Symbol: ?GetTypeInfoCount@XAccessible@CWnd@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_XAccessible_CWnd__UEAAJPEAI_Z(void* pThis, unsigned int* pctinfo)
{
    if (!pctinfo) return E_POINTER;
    *pctinfo = 1;
    return S_OK;
}

// Symbol: ?GetTypeInfo@XAccessible@CWnd@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_XAccessible_CWnd__UEAAJIKPEAPEAUITypeInfo___Z(void* pThis, unsigned int iTInfo, unsigned long lcid, void** ppTInfo)
{
    if (!ppTInfo) return E_POINTER;
    *ppTInfo = nullptr;
    return E_NOTIMPL;
}

namespace {

// The members of IAccessible as oleacc.idl declares them. The argument counts
// leave out the return value and the new value of a property.
struct Member {
    const wchar_t* name;
    DISPID id;
    WORD flags;
    UINT required;
    UINT accepted;
};
constexpr WORD kGet = DISPATCH_PROPERTYGET;
constexpr WORD kPut = DISPATCH_PROPERTYPUT;
constexpr WORD kCall = DISPATCH_METHOD;
constexpr Member kMembers[] = {
    {L"accParent", DISPID_ACC_PARENT, kGet, 0, 0},
    {L"accChildCount", DISPID_ACC_CHILDCOUNT, kGet, 0, 0},
    {L"accChild", DISPID_ACC_CHILD, kGet, 1, 1},
    {L"accName", DISPID_ACC_NAME, kGet | kPut, 0, 1},
    {L"accValue", DISPID_ACC_VALUE, kGet | kPut, 0, 1},
    {L"accDescription", DISPID_ACC_DESCRIPTION, kGet, 0, 1},
    {L"accRole", DISPID_ACC_ROLE, kGet, 0, 1},
    {L"accState", DISPID_ACC_STATE, kGet, 0, 1},
    {L"accHelp", DISPID_ACC_HELP, kGet, 0, 1},
    {L"accHelpTopic", DISPID_ACC_HELPTOPIC, kGet, 1, 2},
    {L"accKeyboardShortcut", DISPID_ACC_KEYBOARDSHORTCUT, kGet, 0, 1},
    {L"accFocus", DISPID_ACC_FOCUS, kGet, 0, 0},
    {L"accSelection", DISPID_ACC_SELECTION, kGet, 0, 0},
    {L"accDefaultAction", DISPID_ACC_DEFAULTACTION, kGet, 0, 1},
    {L"accSelect", DISPID_ACC_SELECT, kCall, 1, 2},
    {L"accLocation", DISPID_ACC_LOCATION, kCall, 4, 5},
    {L"accNavigate", DISPID_ACC_NAVIGATE, kCall, 1, 2},
    {L"accHitTest", DISPID_ACC_HITTEST, kCall, 2, 2},
    {L"accDoDefaultAction", DISPID_ACC_DODEFAULTACTION, kCall, 0, 1},
};

const Member* FindMember(const wchar_t* name) {
    if (!name) return nullptr;
    for (const Member& member : kMembers)
        if (_wcsicmp(member.name, name) == 0) return &member;
    return nullptr;
}
const Member* FindMember(DISPID id) {
    for (const Member& member : kMembers)
        if (member.id == id) return &member;
    return nullptr;
}

// The parameter is reserved and has to be IID_NULL.
bool IsReservedIID(const GUID* iid) { return !iid || *iid == GUID{}; }

}  // namespace

// Symbol: ?GetIDsOfNames@XAccessible@CWnd@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_XAccessible_CWnd__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(void* pThis, const GUID* riid, wchar_t** rgszNames, unsigned int cNames, unsigned long lcid, long* rgDispId)
{
    if (!IsReservedIID(riid)) return DISP_E_UNKNOWNINTERFACE;
    if (!rgszNames || !rgDispId) return E_POINTER;
    if (!cNames) return E_INVALIDARG;
    // The names after the first are parameters, and those have no identifiers.
    for (unsigned int i = 0; i < cNames; ++i) rgDispId[i] = DISPID_UNKNOWN;
    const Member* member = FindMember(rgszNames[0]);
    if (member) rgDispId[0] = member->id;
    return member && cNames == 1 ? S_OK : DISP_E_UNKNOWNNAME;
}


// Symbol: ?get_accParent@XAccessible@CWnd@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_XAccessible_CWnd__UEAAJPEAPEAUIDispatch___Z(void* pThis, void** ppdispParent)
{
    if (!ppdispParent) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accParent(reinterpret_cast<IDispatch**>(ppdispParent));
}

// Symbol: ?get_accChildCount@XAccessible@CWnd@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_XAccessible_CWnd__UEAAJPEAJ_Z(void* pThis, long* pcountChildren)
{
    if (!pcountChildren) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accChildCount(pcountChildren);
}

// Symbol: ?get_accChild@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(void* pThis, VARIANT varChild, void** ppdispChild)
{
    if (!ppdispChild) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accChild(varChild, reinterpret_cast<IDispatch**>(ppdispChild));
}

// Symbol: ?get_accName@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszName)
{
    if (!pszName) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accName(varChild, pszName);
}

// Symbol: ?get_accValue@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accValue_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszValue)
{
    if (!pszValue) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accValue(varChild, pszValue);
}

// Symbol: ?get_accDescription@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDescription_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszDescription)
{
    if (!pszDescription) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accDescription(varChild, pszDescription);
}

// Symbol: ?get_accRole@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAU3@@Z
extern "C" long MS_ABI impl__get_accRole_XAccessible_CWnd__UEAAJUtagVARIANT__PEAU3__Z(void* pThis, VARIANT varChild, VARIANT* pvarRole)
{
    if (!pvarRole) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accRole(varChild, pvarRole);
}

// Symbol: ?get_accState@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAU3@@Z
extern "C" long MS_ABI impl__get_accState_XAccessible_CWnd__UEAAJUtagVARIANT__PEAU3__Z(void* pThis, VARIANT varChild, VARIANT* pvarState)
{
    if (!pvarState) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accState(varChild, pvarState);
}

// Symbol: ?get_accHelp@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accHelp_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszHelp)
{
    if (!pszHelp) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accHelp(varChild, pszHelp);
}

// Symbol: ?get_accHelpTopic@XAccessible@CWnd@@UEAAJPEAPEA_WUtagVARIANT@@PEAJ@Z
extern "C" long MS_ABI impl__get_accHelpTopic_XAccessible_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z(void* pThis, wchar_t** pszHelpFile, VARIANT varChild, long* pidTopic)
{
    if (!pszHelpFile || !pidTopic) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accHelpTopic(pszHelpFile, varChild, pidTopic);
}

// Symbol: ?get_accKeyboardShortcut@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accKeyboardShortcut_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszKeyboardShortcut)
{
    if (!pszKeyboardShortcut) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accKeyboardShortcut(varChild, pszKeyboardShortcut);
}

// Symbol: ?get_accFocus@XAccessible@CWnd@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accFocus_XAccessible_CWnd__UEAAJPEAUtagVARIANT___Z(void* pThis, VARIANT* pvarChild)
{
    if (!pvarChild) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accFocus(pvarChild);
}

// Symbol: ?get_accSelection@XAccessible@CWnd@@UEAAJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__get_accSelection_XAccessible_CWnd__UEAAJPEAUtagVARIANT___Z(void* pThis, VARIANT* pvarChildren)
{
    if (!pvarChildren) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accSelection(pvarChildren);
}

// Symbol: ?get_accDefaultAction@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z(void* pThis, VARIANT varChild, wchar_t** pszDefaultAction)
{
    if (!pszDefaultAction) return E_POINTER;
    return OuterFromXAccessible(pThis)->get_accDefaultAction(varChild, pszDefaultAction);
}

// Symbol: ?accSelect@XAccessible@CWnd@@UEAAJJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accSelect_XAccessible_CWnd__UEAAJJUtagVARIANT___Z(void* pThis, long flagsSelect, VARIANT varChild)
{
    return OuterFromXAccessible(pThis)->accSelect(flagsSelect, varChild);
}

// Symbol: ?accLocation@XAccessible@CWnd@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_XAccessible_CWnd__UEAAJPEAJ000UtagVARIANT___Z(void* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild)
{
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_POINTER;
    return OuterFromXAccessible(pThis)->accLocation(pxLeft, pyTop, pcxWidth, pcyHeight, varChild);
}

// Symbol: ?accNavigate@XAccessible@CWnd@@UEAAJJUtagVARIANT@@PEAU3@@Z
extern "C" long MS_ABI impl__accNavigate_XAccessible_CWnd__UEAAJJUtagVARIANT__PEAU3__Z(void* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    if (!pvarEndUpAt) return E_POINTER;
    return OuterFromXAccessible(pThis)->accNavigate(navDir, varStart, pvarEndUpAt);
}

// Symbol: ?accHitTest@XAccessible@CWnd@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_XAccessible_CWnd__UEAAJJJPEAUtagVARIANT___Z(void* pThis, long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild) return E_POINTER;
    return OuterFromXAccessible(pThis)->accHitTest(xLeft, yTop, pvarChild);
}

// Symbol: ?accDoDefaultAction@XAccessible@CWnd@@UEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_XAccessible_CWnd__UEAAJUtagVARIANT___Z(void* pThis, VARIANT varChild)
{
    return OuterFromXAccessible(pThis)->accDoDefaultAction(varChild);
}

// Symbol: ?put_accName@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEA_W@Z
extern "C" long MS_ABI impl__put_accName_XAccessible_CWnd__UEAAJUtagVARIANT__PEA_W_Z(void* pThis, VARIANT varChild, wchar_t* szName)
{
    return OuterFromXAccessible(pThis)->put_accName(varChild, szName);
}

// Symbol: ?put_accValue@XAccessible@CWnd@@UEAAJUtagVARIANT@@PEA_W@Z
extern "C" long MS_ABI impl__put_accValue_XAccessible_CWnd__UEAAJUtagVARIANT__PEA_W_Z(void* pThis, VARIANT varChild, wchar_t* szValue)
{
    return OuterFromXAccessible(pThis)->put_accValue(varChild, szValue);
}

// --- IDispatch::Invoke of XAccessible ---------------------------------------

namespace {

// The arguments of an Invoke call by their position in the declaration;
// rgvarg holds them in reverse order.
class Arguments {
public:
    Arguments(DISPPARAMS& params, UINT* errorIndex) : params_(params), errorIndex_(errorIndex) {}
    UINT Count() const { return params_.cArgs; }

    // The caller clears the value.
    HRESULT Read(UINT position, VARTYPE type, VARIANT* value) const {
        VariantInit(value);
        HRESULT hr = VariantCopyInd(value, &At(position));
        if (SUCCEEDED(hr)) hr = VariantChangeType(value, value, 0, type);
        if (FAILED(hr)) {
            VariantClear(value);
            return Fail(position, hr);
        }
        return S_OK;
    }
    HRESULT ReadLong(UINT position, long* value) const {
        VARIANT number;
        const HRESULT hr = Read(position, VT_I4, &number);
        if (SUCCEEDED(hr)) *value = number.lVal;
        return hr;
    }
    // Without a child the call is about the object itself.
    HRESULT ReadChild(UINT position, VARIANT* child) const {
        VariantInit(child);
        child->vt = VT_I4;
        child->lVal = CHILDID_SELF;
        if (position >= Count()) return S_OK;
        const VARIANT& argument = At(position);
        if (argument.vt == VT_ERROR && argument.scode == DISP_E_PARAMNOTFOUND) return S_OK;
        return Read(position, VT_I4, child);
    }

    // An output is a reference to its type or to a VARIANT.
    HRESULT CheckOutput(UINT position, VARTYPE type) const {
        const VARIANT& argument = At(position);
        const bool matches = argument.vt == (VT_BYREF | type) || argument.vt == (VT_BYREF | VT_VARIANT);
        return matches && argument.byref ? S_OK : Fail(position, DISP_E_TYPEMISMATCH);
    }
    void StoreLong(UINT position, long value) const {
        const VARIANT& argument = At(position);
        if (argument.vt == (VT_BYREF | VT_I4)) {
            *argument.plVal = value;
            return;
        }
        VariantClear(argument.pvarVal);
        argument.pvarVal->vt = VT_I4;
        argument.pvarVal->lVal = value;
    }
    void StoreText(UINT position, BSTR value) const {
        const VARIANT& argument = At(position);
        if (argument.vt == (VT_BYREF | VT_BSTR)) {
            *argument.pbstrVal = value;
            return;
        }
        VariantClear(argument.pvarVal);
        argument.pvarVal->vt = VT_BSTR;
        argument.pvarVal->bstrVal = value;
    }

private:
    VARIANTARG& At(UINT position) const { return params_.rgvarg[Count() - 1 - position]; }
    HRESULT Fail(UINT position, HRESULT hr) const {
        if (errorIndex_) *errorIndex_ = Count() - 1 - position;
        return hr;
    }

    DISPPARAMS& params_;
    UINT* errorIndex_;
};

using TextGetter = HRESULT (CWnd::*)(VARIANT, BSTR*);
using VariantGetter = HRESULT (CWnd::*)(VARIANT, VARIANT*);

HRESULT GetText(CWnd* window, TextGetter getter, const Arguments& arguments, VARIANT* result) {
    VARIANT child;
    const HRESULT hr = arguments.ReadChild(0, &child);
    if (FAILED(hr)) return hr;
    result->vt = VT_BSTR;
    return (window->*getter)(child, &result->bstrVal);
}

HRESULT GetVariant(CWnd* window, VariantGetter getter, const Arguments& arguments, VARIANT* result) {
    VARIANT child;
    const HRESULT hr = arguments.ReadChild(0, &child);
    return FAILED(hr) ? hr : (window->*getter)(child, result);
}

HRESULT PutText(CWnd* window, DISPID id, const Arguments& arguments) {
    // The new value is the last argument, after the optional child.
    const UINT last = arguments.Count() - 1;
    VARIANT child;
    HRESULT hr = arguments.ReadChild(last ? 0 : arguments.Count(), &child);
    if (FAILED(hr)) return hr;
    VARIANT text;
    hr = arguments.Read(last, VT_BSTR, &text);
    if (FAILED(hr)) return hr;
    hr = id == DISPID_ACC_NAME ? window->put_accName(child, text.bstrVal) : window->put_accValue(child, text.bstrVal);
    VariantClear(&text);
    return hr;
}

HRESULT GetHelpTopic(CWnd* window, const Arguments& arguments, VARIANT* result) {
    VARIANT child;
    HRESULT hr = arguments.CheckOutput(0, VT_BSTR);
    if (SUCCEEDED(hr)) hr = arguments.ReadChild(1, &child);
    if (FAILED(hr)) return hr;
    BSTR file = nullptr;
    result->vt = VT_I4;
    hr = window->get_accHelpTopic(&file, child, &result->lVal);
    if (SUCCEEDED(hr)) arguments.StoreText(0, file);
    return hr;
}

HRESULT Locate(CWnd* window, const Arguments& arguments) {
    constexpr UINT kEdges = 4;
    HRESULT hr = S_OK;
    for (UINT i = 0; i < kEdges && SUCCEEDED(hr); ++i) hr = arguments.CheckOutput(i, VT_I4);
    VARIANT child;
    if (SUCCEEDED(hr)) hr = arguments.ReadChild(kEdges, &child);
    if (FAILED(hr)) return hr;
    long edges[kEdges]{};
    hr = window->accLocation(&edges[0], &edges[1], &edges[2], &edges[3], child);
    if (SUCCEEDED(hr))
        for (UINT i = 0; i < kEdges; ++i) arguments.StoreLong(i, edges[i]);
    return hr;
}

// Calls the member with arguments whose number is right. The result is empty.
HRESULT CallMember(CWnd* window, DISPID id, const Arguments& arguments, VARIANT* result) {
    VARIANT child;
    long first = 0, second = 0;
    HRESULT hr;
    switch (id) {
    case DISPID_ACC_PARENT:
        result->vt = VT_DISPATCH;
        return window->get_accParent(&result->pdispVal);
    case DISPID_ACC_CHILDCOUNT:
        result->vt = VT_I4;
        return window->get_accChildCount(&result->lVal);
    case DISPID_ACC_CHILD:
        if (FAILED(hr = arguments.ReadChild(0, &child))) return hr;
        result->vt = VT_DISPATCH;
        return window->get_accChild(child, &result->pdispVal);
    case DISPID_ACC_NAME: return GetText(window, &CWnd::get_accName, arguments, result);
    case DISPID_ACC_VALUE: return GetText(window, &CWnd::get_accValue, arguments, result);
    case DISPID_ACC_DESCRIPTION: return GetText(window, &CWnd::get_accDescription, arguments, result);
    case DISPID_ACC_HELP: return GetText(window, &CWnd::get_accHelp, arguments, result);
    case DISPID_ACC_KEYBOARDSHORTCUT: return GetText(window, &CWnd::get_accKeyboardShortcut, arguments, result);
    case DISPID_ACC_DEFAULTACTION: return GetText(window, &CWnd::get_accDefaultAction, arguments, result);
    case DISPID_ACC_ROLE: return GetVariant(window, &CWnd::get_accRole, arguments, result);
    case DISPID_ACC_STATE: return GetVariant(window, &CWnd::get_accState, arguments, result);
    case DISPID_ACC_HELPTOPIC: return GetHelpTopic(window, arguments, result);
    case DISPID_ACC_FOCUS: return window->get_accFocus(result);
    case DISPID_ACC_SELECTION: return window->get_accSelection(result);
    case DISPID_ACC_SELECT:
        if (FAILED(hr = arguments.ReadLong(0, &first)) || FAILED(hr = arguments.ReadChild(1, &child))) return hr;
        return window->accSelect(first, child);
    case DISPID_ACC_LOCATION: return Locate(window, arguments);
    case DISPID_ACC_NAVIGATE:
        if (FAILED(hr = arguments.ReadLong(0, &first)) || FAILED(hr = arguments.ReadChild(1, &child))) return hr;
        return window->accNavigate(first, child, result);
    case DISPID_ACC_HITTEST:
        if (FAILED(hr = arguments.ReadLong(0, &first)) || FAILED(hr = arguments.ReadLong(1, &second))) return hr;
        return window->accHitTest(first, second, result);
    case DISPID_ACC_DODEFAULTACTION:
        if (FAILED(hr = arguments.ReadChild(0, &child))) return hr;
        return window->accDoDefaultAction(child);
    default:
        return DISP_E_MEMBERNOTFOUND;
    }
}

HRESULT AccessibleInvoke(CWnd* window, DISPID id, WORD flags, DISPPARAMS* params, VARIANT* result, UINT* errorIndex) {
    const Member* member = FindMember(id);
    if (!member || !(member->flags & flags)) return DISP_E_MEMBERNOTFOUND;
    if (!params || (params->cArgs && !params->rgvarg)) return E_POINTER;

    const bool put = (member->flags & flags & kPut) != 0;
    if (params->cNamedArgs) {
        if (!params->rgdispidNamedArgs) return E_POINTER;
        // A property assignment names its new value; nothing else has a name.
        if (!put || params->cNamedArgs != 1 || params->rgdispidNamedArgs[0] != DISPID_PROPERTYPUT)
            return DISP_E_NONAMEDARGS;
    }
    const UINT values = put ? 1 : 0;
    if (params->cArgs < member->required + values || params->cArgs > member->accepted + values)
        return DISP_E_BADPARAMCOUNT;

    const Arguments arguments(*params, errorIndex);
    if (put) return PutText(window, id, arguments);

    VARIANT value{};
    const HRESULT hr = CallMember(window, id, arguments, &value);
    if (result) {
        VariantInit(result);
        if (SUCCEEDED(hr)) *result = value;
    } else if (SUCCEEDED(hr)) VariantClear(&value);
    return hr;
}

}  // namespace

// Symbol: ?Invoke@XAccessible@CWnd@@UEAAJJAEBU_GUID@@KGPEAUtagDISPPARAMS@@PEAUtagVARIANT@@PEAUtagEXCEPINFO@@PEAI@Z
extern "C" long MS_ABI impl__Invoke_XAccessible_CWnd__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(void* pThis, long dispIdMember, const GUID* riid, unsigned long lcid, unsigned short wFlags, DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo, unsigned int* puArgErr)
{
    if (!IsReservedIID(riid)) return DISP_E_UNKNOWNINTERFACE;
    return AccessibleInvoke(OuterFromXAccessible(pThis), dispIdMember, wFlags, pDispParams, pVarResult, puArgErr);
}

// --- XAccessibleServer ------------------------------------------------------

// Symbol: ?SetProxy@XAccessibleServer@CWnd@@UEAAJPEAUIAccessibleProxy@@@Z
extern "C" long MS_ABI impl__SetProxy_XAccessibleServer_CWnd__UEAAJPEAUIAccessibleProxy___Z(void* pThis, void* pProxy)
{
    return OuterFromXAccessibleServer(pThis)->SetProxy(static_cast<IAccessibleProxy*>(pProxy));
}

// Symbol: ?GetHWND@XAccessibleServer@CWnd@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetHWND_XAccessibleServer_CWnd__UEAAJPEAPEAUHWND_____Z(void* pThis, HWND* phWnd)
{
    if (!phWnd) return E_POINTER;
    *phWnd = OuterFromXAccessibleServer(pThis)->m_hWnd;
    return *phWnd ? S_OK : E_FAIL;
}

// Symbol: ?GetEnumVariant@XAccessibleServer@CWnd@@UEAAJPEAPEAUIEnumVARIANT@@@Z
extern "C" long MS_ABI impl__GetEnumVariant_XAccessibleServer_CWnd__UEAAJPEAPEAUIEnumVARIANT___Z(void* pThis, void** ppEnumVariant)
{
    if (!ppEnumVariant) return E_POINTER;
    *ppEnumVariant = nullptr;
    CWnd* window = OuterFromXAccessibleServer(pThis);
    const HRESULT hr = window->EnsureStdObj();
    if (FAILED(hr)) return hr;
    return window->m_pStdObject->QueryInterface(IID_IEnumVARIANT, ppEnumVariant);
}

namespace {
ULONG STDMETHODCALLTYPE EmbeddedAddRef(void*) { return 1; }
ULONG STDMETHODCALLTYPE EmbeddedRelease(void*) { return 1; }
HRESULT STDMETHODCALLTYPE EmbeddedAccessibleQuery(void* self, REFIID iid, void** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    CWnd* window = OuterFromXAccessible(self);
    return window->m_pProxy ? window->m_pProxy->QueryInterface(iid, out) : E_NOINTERFACE;
}
HRESULT STDMETHODCALLTYPE EmbeddedServerQuery(void* self, REFIID iid, void** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    CWnd* window = OuterFromXAccessibleServer(self);
    return window->m_pProxy ? window->m_pProxy->QueryInterface(iid, out) : E_NOINTERFACE;
}
}
void CWnd::InitializeAccessibility() {
    static void* accessible[] = {
        reinterpret_cast<void*>(EmbeddedAddRef),
        reinterpret_cast<void*>(EmbeddedRelease),
        reinterpret_cast<void*>(EmbeddedAccessibleQuery),
        reinterpret_cast<void*>(impl__Invoke_XAccessible_CWnd__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z),
        reinterpret_cast<void*>(impl__GetIDsOfNames_XAccessible_CWnd__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z),
        reinterpret_cast<void*>(impl__GetTypeInfoCount_XAccessible_CWnd__UEAAJPEAI_Z),
        reinterpret_cast<void*>(impl__GetTypeInfo_XAccessible_CWnd__UEAAJIKPEAPEAUITypeInfo___Z),
        reinterpret_cast<void*>(impl__get_accParent_XAccessible_CWnd__UEAAJPEAPEAUIDispatch___Z),
        reinterpret_cast<void*>(impl__get_accChildCount_XAccessible_CWnd__UEAAJPEAJ_Z),
        reinterpret_cast<void*>(impl__get_accChild_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z),
        reinterpret_cast<void*>(impl__get_accName_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__get_accValue_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__get_accDescription_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__get_accRole_XAccessible_CWnd__UEAAJUtagVARIANT__PEAU3__Z),
        reinterpret_cast<void*>(impl__get_accState_XAccessible_CWnd__UEAAJUtagVARIANT__PEAU3__Z),
        reinterpret_cast<void*>(impl__get_accHelp_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__get_accHelpTopic_XAccessible_CWnd__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z),
        reinterpret_cast<void*>(impl__get_accKeyboardShortcut_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__get_accFocus_XAccessible_CWnd__UEAAJPEAUtagVARIANT___Z),
        reinterpret_cast<void*>(impl__get_accSelection_XAccessible_CWnd__UEAAJPEAUtagVARIANT___Z),
        reinterpret_cast<void*>(impl__get_accDefaultAction_XAccessible_CWnd__UEAAJUtagVARIANT__PEAPEA_W_Z),
        reinterpret_cast<void*>(impl__accSelect_XAccessible_CWnd__UEAAJJUtagVARIANT___Z),
        reinterpret_cast<void*>(impl__accLocation_XAccessible_CWnd__UEAAJPEAJ000UtagVARIANT___Z),
        reinterpret_cast<void*>(impl__accNavigate_XAccessible_CWnd__UEAAJJUtagVARIANT__PEAU3__Z),
        reinterpret_cast<void*>(impl__accHitTest_XAccessible_CWnd__UEAAJJJPEAUtagVARIANT___Z),
        reinterpret_cast<void*>(impl__accDoDefaultAction_XAccessible_CWnd__UEAAJUtagVARIANT___Z),
        reinterpret_cast<void*>(impl__put_accName_XAccessible_CWnd__UEAAJUtagVARIANT__PEA_W_Z),
        reinterpret_cast<void*>(impl__put_accValue_XAccessible_CWnd__UEAAJUtagVARIANT__PEA_W_Z),
    };
    static void* server[] = {
        reinterpret_cast<void*>(EmbeddedAddRef),
        reinterpret_cast<void*>(EmbeddedRelease),
        reinterpret_cast<void*>(EmbeddedServerQuery),
        reinterpret_cast<void*>(impl__SetProxy_XAccessibleServer_CWnd__UEAAJPEAUIAccessibleProxy___Z),
        reinterpret_cast<void*>(impl__GetHWND_XAccessibleServer_CWnd__UEAAJPEAPEAUHWND_____Z),
        reinterpret_cast<void*>(impl__GetEnumVariant_XAccessibleServer_CWnd__UEAAJPEAPEAUIEnumVARIANT___Z)
    };
    m_xAccessible = accessible;
    m_xAccessibleServer = server;
}

const AFX_INTERFACEMAP* CWnd::GetThisInterfaceMap()
{
    static const AFX_INTERFACEMAP map{
        impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ,
        openmfc::detail::interfacemaps::g_ifaceEnd};
    return &map;
}

const AFX_INTERFACEMAP* CWnd::GetInterfaceMap() const
{
    return GetThisInterfaceMap();
}
