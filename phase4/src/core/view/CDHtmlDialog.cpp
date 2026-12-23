// CDHtmlDialog: a dialog whose contents are a page in a web browser control.

#define OPENMFC_APPCORE_IMPL

#include "detail/ViewrichSupport.h"

#include "detail/DHtmlSinkSupport.h"
#include "detail/HtmlControlSite.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include <urlmon.h>
#include "detail/OleStorage.h"
#include <exdispid.h>
#include <cfloat>
#include <climits>
#include <cstdarg>
#include <cstdlib>
#include <utility>

namespace dh = openmfc::dhtml;
using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

extern "C" HRESULT MS_ABI impl__ConnectDHtmlElementEvents_CDHtmlDialog__IEAAJ_K_Z(CDHtmlDialog*, UINT_PTR);
extern "C" HRESULT MS_ABI impl__ConnectDHtmlEvents_CDHtmlDialog__IEAAJPEAUIUnknown___Z(CDHtmlDialog*, IUnknown*);
extern "C" void MS_ABI impl__DisconnectDHtmlElementEvents_CDHtmlDialog__IEAAXXZ(CDHtmlDialog*);
extern "C" void MS_ABI impl__DisconnectDHtmlEvents_CDHtmlDialog__IEAAXXZ(CDHtmlDialog*);
extern "C" BOOL MS_ABI impl__IsSinkedElement_CDHtmlDialog__IEAAHPEAUIDispatch___Z(CDHtmlDialog*, IDispatch*);
extern "C" HRESULT MS_ABI impl__ConnectToConnectionPoint_CDHtmlEventSink__QEAAJPEAUIUnknown__AEBU_GUID__PEAK_Z(
    void*, IUnknown*, const GUID*, DWORD*);
extern "C" void MS_ABI impl__DisconnectFromConnectionPoint_CDHtmlEventSink__QEAAXPEAUIUnknown__AEBU_GUID__AEAK_Z(
    void*, IUnknown*, const GUID*, DWORD*);

extern "C" int AFXAPI impl__AfxMessageBox__YAHIII_Z(UINT prompt, UINT type, UINT help);

namespace {
constexpr UINT browserId = 0x66;

struct Value : VARIANT {
    Value() : VARIANT{} {}
    Value(const Value&) = delete;
    Value& operator=(const Value&) = delete;
    ~Value() { ::VariantClear(this); }
};

template<class Interface> Owner<Interface> Element(CDHtmlDialog* dialog, LPCWSTR id) {
    Interface* element = nullptr;
    dialog->GetElementInterface(id, IID_PPV_ARGS(&element));
    return Owner<Interface>(element);
}

Owner<IHTMLDocument2> Document(CDHtmlDialog* dialog) {
    IHTMLDocument2* document = nullptr;
    static_cast<CDHtmlEventSink*>(dialog)->GetDHtmlDocument(&document);
    return Owner<IHTMLDocument2>(document);
}

VARIANT ReadProperty(IDispatch* object, DISPID id) {
    VARIANT value{};
    DISPPARAMS none{};
    if (object) object->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &none, &value, nullptr, nullptr);
    return value;
}

HRESULT WriteProperty(IDispatch* object, DISPID id, VARIANT* value) {
    if (!object || !value) return E_POINTER;
    DISPID put = DISPID_PROPERTYPUT;
    DISPPARAMS argument{value, &put, 1, 1};
    return object->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, &argument, nullptr, nullptr, nullptr);
}

bool FindProperty(IDispatch* object, LPCWSTR name, DISPID* id) {
    auto* text = const_cast<LPWSTR>(name);
    return object && name && SUCCEEDED(object->GetIDsOfNames(IID_NULL, &text, 1, LOCALE_USER_DEFAULT, id));
}

Owner<IDispatch> Control(CDHtmlDialog* dialog, LPCWSTR id) {
    IDispatch* control = nullptr;
    dialog->GetControlDispatch(id, &control);
    return Owner<IDispatch>(control);
}

// Sets a string property of an element from text that ends with a null character.
template<class Interface>
void PutText(Interface* object, HRESULT (STDMETHODCALLTYPE Interface::*put)(BSTR), LPCWSTR text) {
    BSTR copy = ::SysAllocString(text);
    if (text && !copy) AfxThrowMemoryException();
    (object->*put)(copy);
    ::SysFreeString(copy);
}

UINT_PTR SinkOffset(CDHtmlDialog* dialog) {
    auto* sink = static_cast<CDHtmlEventSink*>(dialog);
    return reinterpret_cast<UINT_PTR>(sink) - reinterpret_cast<UINT_PTR>(dialog);
}
void ReleaseDocument(CDHtmlDialog* dialog) {
    impl__DisconnectDHtmlEvents_CDHtmlDialog__IEAAXXZ(dialog);
    if (auto* document = std::exchange(dialog->m_spHtmlDoc, nullptr)) document->Release();
    dialog->m_strCurrentUrl.Empty();
}
}

void CDHtmlDialog::SinkArray::Add(void* sink) {
    if (size == capacity) {
        if (capacity > INT_MAX / 2) AfxThrowMemoryException();
        int next = capacity ? capacity * 2 : 1;
        auto** storage = static_cast<void**>(std::realloc(data, sizeof(void*) * next));
        if (!storage) AfxThrowMemoryException();
        data = storage;
        capacity = next;
    }
    data[size++] = sink;
}
void CDHtmlDialog::SinkArray::Clear() {
    std::free(data);
    data = nullptr;
    size = capacity = 0;
}

// Symbol: ??0CDHtmlDialog@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_XZ(CDHtmlDialog* pThis) {
    new (pThis) CDHtmlDialog();
    return pThis;
}
// Symbol: ??0CDHtmlDialog@@QEAA@IIPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_IIPEAVCWnd___Z(
    CDHtmlDialog* pThis, unsigned int nIDTemplate, unsigned int nHtmlResID, CWnd* pParentWnd) {
    new (pThis) CDHtmlDialog(nIDTemplate, nHtmlResID, pParentWnd);
    return pThis;
}
// Symbol: ??0CDHtmlDialog@@QEAA@PEB_W0PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CDHtmlDialog__QEAA_PEB_W0PEAVCWnd___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszTemplateName,
    const wchar_t* lpszHtmlResID, CWnd* pParentWnd) {
    new (pThis) CDHtmlDialog(lpszTemplateName, lpszHtmlResID, pParentWnd);
    return pThis;
}
// Symbol: ??1CDHtmlDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CDHtmlDialog__UEAA_XZ(CDHtmlDialog* pThis) {
    pThis->CDHtmlDialog::~CDHtmlDialog();
}
// Symbol: ?OnInitDialog@CDHtmlDialog@@UEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CDHtmlDialog__UEAAHXZ(CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::OnInitDialog();
}
// Symbol: ?LoadFromResource@CDHtmlDialog@@QEAAHI@Z
extern "C" int MS_ABI impl__LoadFromResource_CDHtmlDialog__QEAAHI_Z(
    CDHtmlDialog* pThis, unsigned int nHtmlResID) {
    return pThis->LoadFromResource(nHtmlResID);
}
// Symbol: ?LoadFromResource@CDHtmlDialog@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromResource_CDHtmlDialog__QEAAHPEB_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszHtmlResID) {
    return pThis->LoadFromResource(lpszHtmlResID);
}
// Symbol: ?Navigate@CDHtmlDialog@@QEAAXPEB_WK00PEAXK@Z
extern "C" void MS_ABI impl__Navigate_CDHtmlDialog__QEAAXPEB_WK00PEAXK_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszURL, unsigned long dwFlags,
    const wchar_t* lpszTargetFrameName, const wchar_t* lpszHeaders,
    void* lpvPostData, unsigned long dwPostDataLen) {
    pThis->Navigate(lpszURL, dwFlags, lpszTargetFrameName, lpszHeaders,
                    lpvPostData, dwPostDataLen);
}
// Symbol: ?GetCurrentUrl@CDHtmlDialog@@QEAAXAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetCurrentUrl_CDHtmlDialog__QEAAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CDHtmlDialog* pThis, CString& strUrl) {
    pThis->GetCurrentUrl(strUrl);
}
namespace {
void ExchangeText(CDHtmlDialog* dialog, LPCWSTR id, DISPID property, CString& text, BOOL save) {
    if (!Document(dialog)) return;
    Value value;
    if (save) {
        static_cast<VARIANT&>(value) = dialog->GetElementProperty(id, property);
        const bool readable = SUCCEEDED(::VariantChangeType(&value, &value, 0, VT_BSTR)) && value.vt == VT_BSTR;
        text = readable && value.bstrVal ? value.bstrVal : L"";
    } else {
        value.vt = VT_BSTR;
        value.bstrVal = ::SysAllocString(text.GetString());
        if (!value.bstrVal) AfxThrowMemoryException();
        dialog->SetElementProperty(id, property, &value);
    }
}

// The value attribute of the selected option.
void ExchangeSelectValue(CDHtmlDialog* dialog, LPCWSTR id, CString& text, BOOL save) {
    auto select = Element<IHTMLSelectElement>(dialog, id);
    if (!select) return;
    if (!save) {
        PutText(select.get(), &IHTMLSelectElement::put_value, text.GetString());
        return;
    }
    BSTR value = nullptr;
    select->get_value(&value);
    text = value ? value : L"";
    ::SysFreeString(value);
}

bool OptionText(IHTMLSelectElement* select, long index, CString& text) {
    VARIANT name{}, unused{};
    name.vt = VT_I4;
    name.lVal = index;
    IDispatch* item = nullptr;
    select->item(name, unused, &item);
    Owner<IDispatch> entry(item);
    auto option = Query<IHTMLOptionElement>(entry.get());
    if (!option) return false;
    BSTR value = nullptr;
    HRESULT hr = option->get_text(&value);
    if (SUCCEEDED(hr)) text = value ? value : L"";
    ::SysFreeString(value);
    return SUCCEEDED(hr);
}

// The visible text of the selected option.
void ExchangeSelectString(CDHtmlDialog* dialog, LPCWSTR id, CString& text, BOOL save) {
    auto select = Element<IHTMLSelectElement>(dialog, id);
    if (!select) return;
    if (!save) {
        select->put_selectedIndex(static_cast<CDHtmlDialogAccess*>(dialog)->Select_FindString(
            select.get(), const_cast<LPWSTR>(text.GetString()), TRUE));
        return;
    }
    long index = -1;
    select->get_selectedIndex(&index);
    text.Empty();
    if (index >= 0) OptionText(select.get(), index, text);
}
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, long dispid, CString* pValue, int bSaveAndValidate) {
    ExchangeText(pThis, lpszId, dispid, *pValue, bSaveAndValidate);
}
// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* lpszId, long dispid, CString* pValue) {
    ExchangeText(pThis, lpszId, dispid, *pValue, DHtmlSaveAndValidate(pDX));
}
// Symbol: ?DDX_DHtml_SelectString@CDHtmlDialog@@IEAAXPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectString_CDHtmlDialog__IEAAXPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, CString* pValue, int bSaveAndValidate) {
    ExchangeSelectString(pThis, lpszId, *pValue, bSaveAndValidate);
}
// Symbol: ?DDX_DHtml_SelectString@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectString_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* lpszId, CString* pValue) {
    ExchangeSelectString(pThis, lpszId, *pValue, DHtmlSaveAndValidate(pDX));
}
// Symbol: ?DDX_DHtml_SelectValue@CDHtmlDialog@@IEAAXPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectValue_CDHtmlDialog__IEAAXPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, CString* pValue, int bSaveAndValidate) {
    ExchangeSelectValue(pThis, lpszId, *pValue, bSaveAndValidate);
}
// Symbol: ?DDX_DHtml_SelectValue@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectValue_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* lpszId, CString* pValue) {
    ExchangeSelectValue(pThis, lpszId, *pValue, DHtmlSaveAndValidate(pDX));
}
// Symbol: ?GetElement@CDHtmlDialog@@QEAAJPEB_WPEAPEAUIDispatch@@PEAH@Z
extern "C" long MS_ABI impl__GetElement_CDHtmlDialog__QEAAJPEB_WPEAPEAUIDispatch__PEAH_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, IDispatch** ppDisp, int* pfCollection) {
    return pThis->GetElement(lpszElementId, ppDisp, pfCollection);
}
// Symbol: ?GetElement@CDHtmlDialog@@QEAAJPEB_WPEAPEAUIHTMLElement@@@Z
extern "C" long MS_ABI impl__GetElement_CDHtmlDialog__QEAAJPEB_WPEAPEAUIHTMLElement___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, IHTMLElement** ppElement) {
    return pThis->GetElement(lpszElementId, ppElement);
}
// Symbol: ?GetElementInterface@CDHtmlDialog@@QEAAJPEB_WAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__GetElementInterface_CDHtmlDialog__QEAAJPEB_WAEBU_GUID__PEAPEAX_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, REFIID riid, void** ppUnk) {
    return pThis->GetElementInterface(lpszElementId, riid, ppUnk);
}
// Symbol: ?GetElementProperty@CDHtmlDialog@@QEAA?AUtagVARIANT@@PEB_WJ@Z
extern "C" VARIANT* MS_ABI impl__GetElementProperty_CDHtmlDialog__QEAA_AUtagVARIANT__PEB_WJ_Z(
    CDHtmlDialog* pThis, VARIANT* pRet, const wchar_t* lpszElementId, long lCookie) {
    return new (pRet) VARIANT(pThis->GetElementProperty(lpszElementId, lCookie));
}
// Symbol: ?SetElementProperty@CDHtmlDialog@@QEAAXPEB_WJPEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__SetElementProperty_CDHtmlDialog__QEAAXPEB_WJPEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, long dispId, VARIANT* pVar) {
    pThis->SetElementProperty(lpszElementId, (DISPID)dispId, pVar);
}
// Symbol: ?GetElementText@CDHtmlDialog@@QEAAPEA_WPEB_W@Z
extern "C" wchar_t* MS_ABI impl__GetElementText_CDHtmlDialog__QEAAPEA_WPEB_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId) {
    return pThis->GetElementText(lpszElementId);
}
// Symbol: ?SetElementText@CDHtmlDialog@@QEAAXPEB_WPEA_W@Z
extern "C" void MS_ABI impl__SetElementText_CDHtmlDialog__QEAAXPEB_WPEA_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, wchar_t* lpszText) {
    pThis->SetElementText(lpszElementId, lpszText);
}
// Symbol: ?GetElementHtml@CDHtmlDialog@@QEAAPEA_WPEB_W@Z
extern "C" wchar_t* MS_ABI impl__GetElementHtml_CDHtmlDialog__QEAAPEA_WPEB_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId) {
    return pThis->GetElementHtml(lpszElementId);
}
// Symbol: ?SetElementHtml@CDHtmlDialog@@QEAAXPEB_WPEA_W@Z
extern "C" void MS_ABI impl__SetElementHtml_CDHtmlDialog__QEAAXPEB_WPEA_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszElementId, wchar_t* lpszHtml) {
    pThis->SetElementHtml(lpszElementId, lpszHtml);
}
// Symbol: ?SetElementHtml@CDHtmlDialog@@QEAAXPEAUIUnknown@@PEA_W@Z
extern "C" void MS_ABI impl__SetElementHtml_CDHtmlDialog__QEAAXPEAUIUnknown__PEA_W_Z(
    CDHtmlDialog* pThis, IUnknown* punkElem, wchar_t* lpszHtml) {
    pThis->SetElementHtml(punkElem, lpszHtml);
}
// Symbol: ?SetElementText@CDHtmlDialog@@QEAAXPEAUIUnknown@@PEA_W@Z
extern "C" void MS_ABI impl__SetElementText_CDHtmlDialog__QEAAXPEAUIUnknown__PEA_W_Z(
    CDHtmlDialog* pThis, IUnknown* punkElem, wchar_t* lpszText) {
    pThis->SetElementText(punkElem, lpszText);
}
// Symbol: ?GetControlDispatch@CDHtmlDialog@@QEAAJPEB_WPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__GetControlDispatch_CDHtmlDialog__QEAAJPEB_WPEAPEAUIDispatch___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, IDispatch** ppDisp) {
    return pThis->GetControlDispatch(lpszId, ppDisp);
}
// Symbol: ?GetControlProperty@CDHtmlDialog@@QEAA?AUtagVARIANT@@PEB_W0@Z
extern "C" VARIANT* MS_ABI impl__GetControlProperty_CDHtmlDialog__QEAA_AUtagVARIANT__PEB_W0_Z(
    CDHtmlDialog* pThis, VARIANT* pRet, const wchar_t* lpszId, const wchar_t* lpszPropName) {
    return new (pRet) VARIANT(pThis->GetControlProperty(lpszId, lpszPropName));
}
// Symbol: ?GetControlProperty@CDHtmlDialog@@QEAA?AUtagVARIANT@@PEB_WJ@Z
extern "C" VARIANT* MS_ABI impl__GetControlProperty_CDHtmlDialog__QEAA_AUtagVARIANT__PEB_WJ_Z(
    CDHtmlDialog* pThis, VARIANT* pRet, const wchar_t* lpszId, long dispId) {
    return new (pRet) VARIANT(pThis->GetControlProperty(lpszId, (DISPID)dispId));
}
// Symbol: ?SetControlProperty@CDHtmlDialog@@QEAAXPEB_W0PEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__SetControlProperty_CDHtmlDialog__QEAAXPEB_W0PEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, const wchar_t* lpszPropName, VARIANT* pVar) {
    pThis->SetControlProperty(lpszId, lpszPropName, pVar);
}
// Symbol: ?SetControlProperty@CDHtmlDialog@@QEAAXPEB_WJPEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__SetControlProperty_CDHtmlDialog__QEAAXPEB_WJPEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, long dispId, VARIANT* pVar) {
    pThis->SetControlProperty(lpszId, (DISPID)dispId, pVar);
}
// Symbol: ?SetControlProperty@CDHtmlDialog@@QEAAXPEAUIDispatch@@JPEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__SetControlProperty_CDHtmlDialog__QEAAXPEAUIDispatch__JPEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, IDispatch* pDisp, long dispId, VARIANT* pVar) {
    pThis->SetControlProperty(pDisp, (DISPID)dispId, pVar);
}
// Symbol: ?GetEvent@CDHtmlDialog@@QEAAJPEAPEAUIHTMLEventObj@@@Z
extern "C" long MS_ABI impl__GetEvent_CDHtmlDialog__QEAAJPEAPEAUIHTMLEventObj___Z(
    CDHtmlDialog* pThis, IHTMLEventObj** ppEventObj) {
    return pThis->GetEvent(ppEventObj);
}
// Symbol: ?GetDHtmlDocument@CDHtmlDialog@@UEAAJPEAPEAUIHTMLDocument2@@@Z
extern "C" long MS_ABI impl__GetDHtmlDocument_CDHtmlDialog__UEAAJPEAPEAUIHTMLDocument2___Z(
    CDHtmlEventSink* sink, IHTMLDocument2** ppDocument) {
    return static_cast<CDHtmlDialog*>(sink)->CDHtmlDialog::GetDHtmlDocument(ppDocument);
}
// Symbol: ?OnDDXError@CDHtmlDialog@@IEAAXPEB_WIH@Z
extern "C" void MS_ABI impl__OnDDXError_CDHtmlDialog__IEAAXPEB_WIH_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId, unsigned int nErrorID, int bSaveAndValidate) {
    static_cast<CDHtmlDialogAccess*>(pThis)->OnDDXError(lpszId, nErrorID, bSaveAndValidate);
}
// Symbol: ?OnBeforeNavigate@CDHtmlDialog@@UEAAXPEAUIDispatch@@PEB_W@Z
extern "C" void MS_ABI impl__OnBeforeNavigate_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z(
    CDHtmlDialog* pThis, IDispatch* pDisp, const wchar_t* lpszURL) {
    pThis->CDHtmlDialog::OnBeforeNavigate(pDisp, lpszURL);
}
// Symbol: ?OnNavigateComplete@CDHtmlDialog@@UEAAXPEAUIDispatch@@PEB_W@Z
extern "C" void MS_ABI impl__OnNavigateComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z(
    CDHtmlDialog* pThis, IDispatch* pDisp, const wchar_t* lpszURL) {
    pThis->CDHtmlDialog::OnNavigateComplete(pDisp, lpszURL);
}
// Symbol: ?OnDocumentComplete@CDHtmlDialog@@UEAAXPEAUIDispatch@@PEB_W@Z
extern "C" void MS_ABI impl__OnDocumentComplete_CDHtmlDialog__UEAAXPEAUIDispatch__PEB_W_Z(
    CDHtmlDialog* pThis, IDispatch* pDisp, const wchar_t* lpszURL) {
    pThis->CDHtmlDialog::OnDocumentComplete(pDisp, lpszURL);
}
// Symbol: ?FindSinkForObject@CDHtmlDialog@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__FindSinkForObject_CDHtmlDialog__IEAAHPEB_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId) {
    return static_cast<CDHtmlDialogAccess*>(pThis)->FindSinkForObject(lpszId);
}
// Symbol: ?SetFocusToElement@CDHtmlDialog@@IEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetFocusToElement_CDHtmlDialog__IEAAXPEB_W_Z(
    CDHtmlDialog* pThis, const wchar_t* lpszId) {
    static_cast<CDHtmlDialogAccess*>(pThis)->SetFocusToElement(lpszId);
}
// Symbol: ?Select_FindString@CDHtmlDialog@@IEAAJPEAUIHTMLSelectElement@@PEA_WH@Z
extern "C" long MS_ABI impl__Select_FindString_CDHtmlDialog__IEAAJPEAUIHTMLSelectElement__PEA_WH_Z(
    CDHtmlDialog* pThis, IHTMLSelectElement* pSelect, wchar_t* lpszFind, int bExact) {
    return static_cast<CDHtmlDialogAccess*>(pThis)->Select_FindString(pSelect, lpszFind, bExact);
}
// Symbol: ?GetHostInfo@CDHtmlDialog@@UEAAJPEAU_DOCHOSTUIINFO@@@Z
extern "C" long MS_ABI impl__GetHostInfo_CDHtmlDialog__UEAAJPEAU_DOCHOSTUIINFO___Z(
    CDHtmlDialog* pThis, DOCHOSTUIINFO* pInfo) {
    return pThis->CDHtmlDialog::GetHostInfo(pInfo);
}
// Symbol: ?GetOptionKeyPath@CDHtmlDialog@@UEAAJPEAPEA_WK@Z
extern "C" long MS_ABI impl__GetOptionKeyPath_CDHtmlDialog__UEAAJPEAPEA_WK_Z(
    CDHtmlDialog* pThis, wchar_t** ppszKey, unsigned long dwReserved) {
    return pThis->CDHtmlDialog::GetOptionKeyPath(ppszKey, dwReserved);
}
// Symbol: ?TranslateUrl@CDHtmlDialog@@UEAAJKPEA_WPEAPEA_W@Z
extern "C" long MS_ABI impl__TranslateUrl_CDHtmlDialog__UEAAJKPEA_WPEAPEA_W_Z(
    CDHtmlDialog* pThis, unsigned long dwTranslate, wchar_t* pchURLIn, wchar_t** ppchURLOut) {
    return pThis->CDHtmlDialog::TranslateUrl(dwTranslate, pchURLIn, ppchURLOut);
}
// Symbol: ?ShowContextMenu@CDHtmlDialog@@UEAAJKPEAUtagPOINT@@PEAUIUnknown@@PEAUIDispatch@@@Z
extern "C" long MS_ABI impl__ShowContextMenu_CDHtmlDialog__UEAAJKPEAUtagPOINT__PEAUIUnknown__PEAUIDispatch___Z(
    CDHtmlDialog* pThis, unsigned long dwID, POINT* ppt, IUnknown* pReserved, IDispatch* pDisp) {
    return pThis->CDHtmlDialog::ShowContextMenu(dwID, ppt, pReserved, pDisp);
}
// Symbol: ?ShowUI@CDHtmlDialog@@UEAAJKPEAUIOleInPlaceActiveObject@@PEAUIOleCommandTarget@@PEAUIOleInPlaceFrame@@PEAUIOleInPlaceUIWindow@@@Z
extern "C" long MS_ABI impl__ShowUI_CDHtmlDialog__UEAAJKPEAUIOleInPlaceActiveObject__PEAUIOleCommandTarget__PEAUIOleInPlaceFrame__PEAUIOleInPlaceUIWindow___Z(
    CDHtmlDialog* pThis, unsigned long dwID, IOleInPlaceActiveObject* pActiveObject,
    IOleCommandTarget* pCommandTarget, IOleInPlaceFrame* pFrame,
    IOleInPlaceUIWindow* pDoc) {
    return pThis->CDHtmlDialog::ShowUI(dwID, pActiveObject, pCommandTarget, pFrame, pDoc);
}
// Symbol: ?HideUI@CDHtmlDialog@@UEAAJXZ
extern "C" long MS_ABI impl__HideUI_CDHtmlDialog__UEAAJXZ(CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::HideUI();
}
// Symbol: ?UpdateUI@CDHtmlDialog@@UEAAJXZ
extern "C" long MS_ABI impl__UpdateUI_CDHtmlDialog__UEAAJXZ(CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::UpdateUI();
}
// Symbol: ?EnableModeless@CDHtmlDialog@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog* pThis, int fEnable) {
    return pThis->CDHtmlDialog::EnableModeless(fEnable);
}
// Symbol: ?OnDocWindowActivate@CDHtmlDialog@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog* pThis, int fActivate) {
    return pThis->CDHtmlDialog::OnDocWindowActivate(fActivate);
}
// Symbol: ?OnFrameWindowActivate@CDHtmlDialog@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_CDHtmlDialog__UEAAJH_Z(
    CDHtmlDialog* pThis, int fActivate) {
    return pThis->CDHtmlDialog::OnFrameWindowActivate(fActivate);
}
// Symbol: ?ResizeBorder@CDHtmlDialog@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__ResizeBorder_CDHtmlDialog__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    CDHtmlDialog* pThis, const RECT* prcBorder, IOleInPlaceUIWindow* pUIWindow, int fRameWindow) {
    return pThis->CDHtmlDialog::ResizeBorder(prcBorder, pUIWindow, fRameWindow);
}
// Symbol: ?TranslateAcceleratorW@CDHtmlDialog@@UEAAJPEAUtagMSG@@PEBU_GUID@@K@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_CDHtmlDialog__UEAAJPEAUtagMSG__PEBU_GUID__K_Z(
    CDHtmlDialog* pThis, LPMSG lpMsg, const GUID* pguidCmdGroup, unsigned long nCmdID) {
    return pThis->CDHtmlDialog::TranslateAcceleratorW(lpMsg, pguidCmdGroup, nCmdID);
}
// Symbol: ?GetDropTarget@CDHtmlDialog@@UEAAJPEAUIDropTarget@@PEAPEAU2@@Z
extern "C" long MS_ABI impl__GetDropTarget_CDHtmlDialog__UEAAJPEAUIDropTarget__PEAPEAU2__Z(
    CDHtmlDialog* pThis, IDropTarget* pDropTarget, IDropTarget** ppDropTarget) {
    return pThis->CDHtmlDialog::GetDropTarget(pDropTarget, ppDropTarget);
}
// Symbol: ?GetExternal@CDHtmlDialog@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__GetExternal_CDHtmlDialog__UEAAJPEAPEAUIDispatch___Z(
    CDHtmlDialog* pThis, IDispatch** ppDispatch) {
    return pThis->CDHtmlDialog::GetExternal(ppDispatch);
}
// Symbol: ?FilterDataObject@CDHtmlDialog@@UEAAJPEAUIDataObject@@PEAPEAU2@@Z
extern "C" long MS_ABI impl__FilterDataObject_CDHtmlDialog__UEAAJPEAUIDataObject__PEAPEAU2__Z(
    CDHtmlDialog* pThis, IDataObject* pDO, IDataObject** ppDORet) {
    return pThis->CDHtmlDialog::FilterDataObject(pDO, ppDORet);
}
// Symbol: ?IsExternalDispatchSafe@CDHtmlDialog@@UEAAHXZ
extern "C" int MS_ABI impl__IsExternalDispatchSafe_CDHtmlDialog__UEAAHXZ(CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::IsExternalDispatchSafe();
}
// Symbol: ?CanAccessExternal@CDHtmlDialog@@UEAAHXZ
extern "C" int MS_ABI impl__CanAccessExternal_CDHtmlDialog__UEAAHXZ(CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::CanAccessExternal();
}
// Symbol: ?SetExternalDispatch@CDHtmlDialog@@QEAAXPEAUIDispatch@@@Z
extern "C" void MS_ABI impl__SetExternalDispatch_CDHtmlDialog__QEAAXPEAUIDispatch___Z(
    CDHtmlDialog* pThis, IDispatch* pDisp) {
    pThis->SetExternalDispatch(pDisp);
}
// Symbol: ?SetHostFlags@CDHtmlDialog@@QEAAXK@Z
extern "C" void MS_ABI impl__SetHostFlags_CDHtmlDialog__QEAAXK_Z(
    CDHtmlDialog* pThis, unsigned long dwFlags) {
    pThis->SetHostFlags(dwFlags);
}
// Symbol: ?OnDestroy@CDHtmlDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CDHtmlDialog__IEAAXXZ(CDHtmlDialog* pThis) {
    static_cast<CDHtmlDialogAccess*>(pThis)->OnDestroy();
}
extern CRuntimeClass classCDHtmlDialog;
CRuntimeClass* CDHtmlDialog::GetRuntimeClass() const { return &classCDHtmlDialog; }
const DHtmlEventMapEntry* CDHtmlDialog::GetDHtmlEventMap() { return nullptr; }

CDHtmlDialog::CDHtmlDialog() = default;
CDHtmlDialog::CDHtmlDialog(UINT nIDTemplate, UINT nHtmlResID, CWnd* pParentWnd)
    : CDialog(nIDTemplate, pParentWnd), m_nHtmlResID(nHtmlResID) {}
CDHtmlDialog::CDHtmlDialog(LPCWSTR lpszTemplateName, LPCWSTR lpszHtmlResID, CWnd* pParentWnd)
    : CDialog(lpszTemplateName, pParentWnd), m_lpszHtmlResID(lpszHtmlResID) {}
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CDHtmlDialog__KAPEBUAFX_MSGMAP__XZ();
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CDHtmlDialog__KAPEBUAFX_EVENTSINKMAP__XZ();
const AFX_MSGMAP* CDHtmlDialog::GetMessageMap() const {
    return impl__GetThisMessageMap_CDHtmlDialog__KAPEBUAFX_MSGMAP__XZ();
}
const AFX_EVENTSINKMAP* CDHtmlDialog::GetEventSinkMap() const {
    return static_cast<const AFX_EVENTSINKMAP*>(impl__GetThisEventSinkMap_CDHtmlDialog__KAPEBUAFX_EVENTSINKMAP__XZ());
}
CDHtmlDialog::~CDHtmlDialog() {
    ReleaseDocument(this);
    if (m_pExternalDispatch) m_pExternalDispatch->Release();
    if (m_pBrowser) m_pBrowser->Release();
    if (m_bAttachedControl && m_wndBrowser.m_hWnd) m_wndBrowser.Detach();
}
BOOL CDHtmlDialog::Create(LPCWSTR name, CWnd* parent) {
    return CDialog::Create(name, parent);
}
BOOL CDHtmlDialog::OnInitDialog() {
    impl__AfxEnableControlContainer__YAXPEAVCOccManager___Z(nullptr);
    CDialog::OnInitDialog();
    if (!m_lpszTemplateName) ::SetWindowTextW(m_hWnd, m_strTitle.GetString());
    if (auto* existing = GetDlgItem(browserId)) {
        auto browser = Query<IWebBrowser2>(existing->GetControlUnknown());
        if (browser) {
            m_pBrowser = browser.release();
            m_bAttachedControl = m_wndBrowser.Attach(existing->GetSafeHwnd());
        }
    }
    if (!m_pBrowser) {
        RECT client{};
        ::GetClientRect(m_hWnd, &client);
        m_wndBrowser.CreateControl(CLSID_WebBrowser, nullptr, WS_CHILD | WS_VISIBLE, client, this, browserId);
        m_pBrowser = Query<IWebBrowser2>(m_wndBrowser.GetControlUnknown()).release();
        if (!m_pBrowser) {
            m_wndBrowser.DestroyWindow();
            DestroyWindow();
            return TRUE;
        }
    }
    if (m_nHtmlResID) LoadFromResource(m_nHtmlResID);
    else if (m_lpszHtmlResID) LoadFromResource(m_lpszHtmlResID);
    else Navigate(m_strCurrentUrl.GetString());
    return TRUE;
}
BOOL CDHtmlDialog::LoadFromResource(UINT nHtmlResID) {
    CString name;
    name.Format(L"%u", nHtmlResID);
    return LoadFromResource(name.GetString());
}
BOOL CDHtmlDialog::LoadFromResource(const wchar_t* lpszHtmlResID) {
    if (!m_pBrowser) return FALSE;
    wchar_t module[MAX_PATH];
    if (!::GetModuleFileNameW(AfxGetInstanceHandle(), module, MAX_PATH)) return FALSE;
    CString url;
    url.Format(L"res://%s/%s", module, lpszHtmlResID);
    Navigate(url.GetString());
    return TRUE;
}
void CDHtmlDialog::Navigate(LPCWSTR url, DWORD flags, LPCWSTR target, LPCWSTR headers, void* data, DWORD size) {
    if (!m_pBrowser) {
        m_strCurrentUrl = url ? url : L"";
        return;
    }
    openmfc::dhtml::Navigate(m_pBrowser, url, flags, target, headers, data, size);
}
long CDHtmlDialog::GetElement(LPCWSTR id, IDispatch** result, int* collection) {
    if (!result) return E_POINTER;
    *result = nullptr;
    if (collection) *collection = FALSE;
    auto document = Document(this);
    if (!id) return E_INVALIDARG;
    if (!document) return E_NOINTERFACE;
    IHTMLElementCollection* elements = nullptr;
    HRESULT hr = document->get_all(&elements);
    Owner<IHTMLElementCollection> all(elements);
    if (!all) return hr;

    Value name;
    VARIANT unused{};
    name.vt = VT_BSTR;
    name.bstrVal = ::SysAllocString(id);
    if (!name.bstrVal) return E_OUTOFMEMORY;
    all->item(name, unused, result);
    if (!*result) return E_NOINTERFACE;
    // Several elements with the same name are found as a collection.
    if (collection) *collection = Query<IHTMLElementCollection>(*result) != nullptr;
    return S_OK;
}
long CDHtmlDialog::GetElement(LPCWSTR id, IHTMLElement** result) {
    return GetElementInterface(id, IID_IHTMLElement, reinterpret_cast<void**>(result));
}
HRESULT CDHtmlDialog::SetElementProperty(LPCWSTR id, DISPID property, VARIANT* value) {
    IDispatch* element = nullptr;
    HRESULT hr = GetElement(id, &element);
    Owner<IDispatch> owner(element);
    return owner ? WriteProperty(element, property, value) : hr;
}
VARIANT CDHtmlDialog::GetElementProperty(LPCWSTR id, long property) {
    IDispatch* element = nullptr;
    GetElement(id, &element);
    return ReadProperty(Owner<IDispatch>(element).get(), property);
}
HRESULT CDHtmlDialog::GetElementProperty(LPCWSTR id, DISPID property, VARIANT* value) {
    if (!value) return E_POINTER;
    ::VariantInit(value);
    IDispatch* element = nullptr;
    HRESULT hr = GetElement(id, &element);
    Owner<IDispatch> owner(element);
    if (!owner) return hr;
    DISPPARAMS none{};
    return owner->Invoke(property, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, &none, value, nullptr, nullptr);
}
HRESULT CDHtmlDialog::OnDDXError(const wchar_t* lpszId, const wchar_t* lpszError) {
    if (lpszId && lpszError && *lpszError) {
        SetFocusToElement(lpszId);
    }
    return S_OK;
}
void CDHtmlDialog::GetCurrentUrl(CString& url) {
    url = m_strCurrentUrl;
}
long CDHtmlDialog::GetElementInterface(LPCWSTR id, REFIID iid, void** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    IDispatch* dispatch = nullptr;
    HRESULT hr = GetElement(id, &dispatch);
    Owner<IDispatch> element(dispatch);
    return element ? element->QueryInterface(iid, result) : hr;
}
wchar_t* CDHtmlDialog::GetElementText(LPCWSTR id) {
    BSTR text = nullptr;
    if (auto element = Element<IHTMLElement>(this, id)) element->get_innerText(&text);
    return text;
}
void CDHtmlDialog::SetElementText(LPCWSTR id, wchar_t* text) {
    if (auto element = Element<IHTMLElement>(this, id)) element->put_innerText(text);
}
wchar_t* CDHtmlDialog::GetElementHtml(LPCWSTR id) {
    BSTR text = nullptr;
    if (auto element = Element<IHTMLElement>(this, id)) element->get_innerHTML(&text);
    return text;
}
void CDHtmlDialog::SetElementHtml(LPCWSTR id, wchar_t* html) {
    if (auto element = Element<IHTMLElement>(this, id)) element->put_innerHTML(html);
}
void CDHtmlDialog::SetElementHtml(IUnknown* object, wchar_t* html) {
    if (auto element = Query<IHTMLElement>(object)) element->put_innerHTML(html);
}
void CDHtmlDialog::SetElementText(IUnknown* object, wchar_t* text) {
    if (auto element = Query<IHTMLElement>(object)) element->put_innerText(text);
}
long CDHtmlDialog::GetControlDispatch(LPCWSTR id, IDispatch** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    IHTMLObjectElement* object = nullptr;
    HRESULT hr = GetElementInterface(id, IID_IHTMLObjectElement, reinterpret_cast<void**>(&object));
    Owner<IHTMLObjectElement> host(object);
    return host ? host->get_object(result) : hr;
}
VARIANT CDHtmlDialog::GetControlProperty(LPCWSTR id, LPCWSTR name) {
    auto control = Control(this, id);
    DISPID property = DISPID_UNKNOWN;
    const bool found = FindProperty(control.get(), name, &property);
    return ReadProperty(found ? control.get() : nullptr, property);
}
VARIANT CDHtmlDialog::GetControlProperty(LPCWSTR id, DISPID property) {
    return ReadProperty(Control(this, id).get(), property);
}
void CDHtmlDialog::SetControlProperty(LPCWSTR id, LPCWSTR name, VARIANT* value) {
    auto control = Control(this, id);
    DISPID property = DISPID_UNKNOWN;
    if (FindProperty(control.get(), name, &property)) WriteProperty(control.get(), property, value);
}
void CDHtmlDialog::SetControlProperty(LPCWSTR id, DISPID property, VARIANT* value) {
    WriteProperty(Control(this, id).get(), property, value);
}
void CDHtmlDialog::SetControlProperty(IDispatch* control, DISPID property, VARIANT* value) {
    WriteProperty(control, property, value);
}
long CDHtmlDialog::GetEvent(IHTMLEventObj** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    IHTMLDocument2* document = nullptr;
    HRESULT hr = GetDHtmlDocument(&document);
    Owner<IHTMLDocument2> doc(document);
    if (!doc) return hr;
    IHTMLWindow2* window = nullptr;
    hr = doc->get_parentWindow(&window);
    Owner<IHTMLWindow2> parent(window);
    return parent ? parent->get_event(result) : hr;
}
HRESULT CDHtmlDialog::GetDHtmlDocument(IHTMLDocument2** result) {
    if (!result) return E_POINTER;
    *result = m_spHtmlDoc;
    if (!m_spHtmlDoc) return E_NOINTERFACE;
    m_spHtmlDoc->AddRef();
    return S_OK;
}
void CDHtmlDialog::OnBeforeNavigate(IDispatch* source, LPCWSTR) {
    if (source == m_pBrowser) ReleaseDocument(this);
}
void CDHtmlDialog::OnNavigateComplete(IDispatch* source, LPCWSTR url) {
    if (!m_pBrowser || source != m_pBrowser) return;
    IDispatch* dispatch = nullptr;
    m_pBrowser->get_Document(&dispatch);
    Owner<IDispatch> document(dispatch);
    if (!document) return;
    if (m_spHtmlDoc) ReleaseDocument(this);
    m_spHtmlDoc = Query<IHTMLDocument2>(document.get()).release();
    if (m_spHtmlDoc && m_bUseHtmlTitle) {
        BSTR title = nullptr;
        m_spHtmlDoc->get_title(&title);
        if (m_hWnd) ::SetWindowTextW(m_hWnd, title);
        ::SysFreeString(title);
    }
    m_strCurrentUrl = url ? url : L"";
    impl__ConnectDHtmlEvents_CDHtmlDialog__IEAAJPEAUIUnknown___Z(this, document.get());
}
void CDHtmlDialog::OnDocumentComplete(IDispatch* source, LPCWSTR) {
    if (source != m_pBrowser) return;
    impl__ConnectDHtmlElementEvents_CDHtmlDialog__IEAAJ_K_Z(this, SinkOffset(this));
    if (m_hWnd) UpdateData(FALSE);
}
int CDHtmlDialog::FindSinkForObject(LPCWSTR id) {
    if (!id) return FALSE;
    for (int i = 0; i < m_ControlSinks.size; ++i) {
        const auto* name = dh::ControlName(m_ControlSinks.data[i]);
        if (name && std::wcscmp(id, name) == 0) return TRUE;
    }
    return FALSE;
}
void CDHtmlDialog::SetFocusToElement(LPCWSTR id) {
    if (auto control = Element<IHTMLControlElement>(this, id)) {
        control->focus();
    } else if (auto anchor = Element<IHTMLAnchorElement>(this, id)) {
        anchor->focus();
    } else if (auto element = Element<IHTMLElement>(this, id)) {
        VARIANT top{};
        top.vt = VT_BOOL;
        top.boolVal = VARIANT_TRUE;
        element->scrollIntoView(top);
    }
}
// The search is always for the complete text, with or without bExact.
long CDHtmlDialog::Select_FindString(IHTMLSelectElement* select, wchar_t* text, int) {
    if (!select || !text) return -1;
    long count = 0;
    select->get_length(&count);
    for (long i = 0; i < count; ++i) {
        CString option;
        if (OptionText(select, i, option) && std::wcscmp(option.GetString(), text) == 0) return i;
    }
    return -1;
}
HRESULT CDHtmlDialog::GetHostInfo(DOCHOSTUIINFO* info) {
    if (!info) return E_POINTER;
    info->dwFlags = m_dwHostFlags;
    return S_OK;
}
// These answers leave the host operations to the browser.
HRESULT CDHtmlDialog::GetOptionKeyPath(LPWSTR*, DWORD) { return E_NOTIMPL; }
HRESULT CDHtmlDialog::TranslateUrl(DWORD, LPWSTR, LPWSTR* out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    return S_FALSE;
}
HRESULT CDHtmlDialog::ShowContextMenu(DWORD, POINT*, IUnknown*, IDispatch*) { return S_FALSE; }
HRESULT CDHtmlDialog::ShowUI(DWORD, IOleInPlaceActiveObject*, IOleCommandTarget*,
                              IOleInPlaceFrame*, IOleInPlaceUIWindow*) { return S_FALSE; }
HRESULT CDHtmlDialog::HideUI() { return E_NOTIMPL; }
HRESULT CDHtmlDialog::UpdateUI() { return E_NOTIMPL; }
HRESULT CDHtmlDialog::EnableModeless(BOOL) { return E_NOTIMPL; }
HRESULT CDHtmlDialog::OnDocWindowActivate(BOOL) { return E_NOTIMPL; }
HRESULT CDHtmlDialog::OnFrameWindowActivate(BOOL) { return E_NOTIMPL; }
HRESULT CDHtmlDialog::ResizeBorder(LPCRECT, IOleInPlaceUIWindow*, BOOL) { return E_NOTIMPL; }
HRESULT CDHtmlDialog::TranslateAcceleratorW(LPMSG, const GUID*, DWORD) { return S_FALSE; }
HRESULT CDHtmlDialog::GetDropTarget(IDropTarget*, IDropTarget** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    return E_NOTIMPL;
}
HRESULT CDHtmlDialog::GetExternal(IDispatch** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    if (!m_pExternalDispatch || !CanAccessExternal()) return E_NOTIMPL;
    m_pExternalDispatch->AddRef();
    *out = m_pExternalDispatch;
    return S_OK;
}
HRESULT CDHtmlDialog::FilterDataObject(IDataObject*, IDataObject** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    return S_FALSE;
}
BOOL CDHtmlDialog::IsExternalDispatchSafe() { return FALSE; }
BOOL CDHtmlDialog::CanAccessExternal() {
    if (IsExternalDispatchSafe()) return TRUE;
    auto manager = Query<IInternetHostSecurityManager>(m_spHtmlDoc);
    return manager && manager->ProcessUrlAction(URLACTION_ACTIVEX_OVERRIDE_OBJECT_SAFETY,
        nullptr, 0, nullptr, 0, 0, 0) == S_OK;
}
BOOL CDHtmlDialog::CreateControlSite(COleControlContainer* container, COleControlSite** site, UINT, REFCLSID) {
    if (!site) return FALSE;
    *site = dh::NewDialogSite(container, this);
    return TRUE;
}
void CDHtmlDialog::SetExternalDispatch(IDispatch* dispatch) {
    if (dispatch) dispatch->AddRef();
    if (auto* old = std::exchange(m_pExternalDispatch, dispatch)) old->Release();
}
void CDHtmlDialog::SetHostFlags(DWORD dwFlags) {
    m_dwHostFlags = dwFlags;
}
void CDHtmlDialog::OnDDXError(LPCWSTR id, UINT prompt, int) {
    impl__AfxMessageBox__YAHIII_Z(prompt, MB_OK, prompt);
    SetFocusToElement(id);
    // The event that started the exchange must not have further effects on the page.
    IHTMLEventObj* event = nullptr;
    GetEvent(&event);
    Owner<IHTMLEventObj> current(event);
    if (current) current->put_cancelBubble(VARIANT_TRUE);
    AfxThrowUserException();
}
void CDHtmlDialog::OnDestroy() {
    ReleaseDocument(this);
    if (auto* browser = std::exchange(m_pBrowser, nullptr)) browser->Release();
    CDialog::OnDestroy();
}

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ();
extern "C" void MS_ABI impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, const wchar_t* lpszFormat,
    unsigned int nIDPrompt, int bSave, ...);
extern "C" void MS_ABI impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, void* pData, double value,
    int nSizeGcvt, int bSave);

namespace {
constexpr UINT promptInteger = 0xF110;   // AFX_IDP_PARSE_INT
constexpr UINT promptReal = 0xF111;      // AFX_IDP_PARSE_REAL
constexpr UINT promptUnsigned = 0xF117;  // AFX_IDP_PARSE_UINT

// DestroyModeless posts it, so that a handler of the page can close the dialog.
UINT destroyMessage = ::RegisterWindowMessageW(L"DHtmlDialogDestroy");

// Reads a complete number. Blanks may surround it. A result of zero counts only when the
// text starts with that digit, so "-0" and words are errors.
template<class Number, class Convert>
bool ParseNumber(LPCWSTR text, Convert convert, Number& result) {
    auto skipBlanks = [](LPCWSTR p) {
        while (*p == L' ' || *p == L'\t') ++p;
        return p;
    };
    text = skipBlanks(text);
    LPWSTR end = nullptr;
    result = convert(text, &end);
    if (result == 0 && *text != L'0') return false;
    return *skipBlanks(end) == L'\0';
}

// Understands %d and %u with the sizes l and s. Every conversion other than d is unsigned.
bool StoreNumber(LPCWSTR text, LPCWSTR format, void* target) {
    if (*format) ++format;
    const bool isShort = *format == L's';
    if (isShort || *format == L'l') ++format;
    long value = 0;
    if (*format == L'd') {
        if (!ParseNumber(text, [](LPCWSTR p, LPWSTR* end) { return std::wcstol(p, end, 10); }, value)) return false;
    } else {
        while (*text == L' ' || *text == L'\t') ++text;
        unsigned long number = 0;
        if (*text == L'-' ||
            !ParseNumber(text, [](LPCWSTR p, LPWSTR* end) { return std::wcstoul(p, end, 10); }, number)) return false;
        value = static_cast<long>(number);
    }
    if (!isShort) *static_cast<long*>(target) = value;
    else if (value < SHRT_MIN || value > SHRT_MAX) return false;
    else *static_cast<short*>(target) = static_cast<short>(value);
    return true;
}

void MS_ABI DHtml_OnBeforeNavigate2(CDHtmlDialog* pThis, IDispatch* pDisp, VARIANT* URL,
                                    VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL*) {
    CString url(URL ? URL->bstrVal : nullptr);
    pThis->OnBeforeNavigate(pDisp, url.GetString());
}
void MS_ABI DHtml_OnNavigateComplete2(CDHtmlDialog* pThis, IDispatch* pDisp, VARIANT* URL) {
    CString url(URL ? URL->bstrVal : nullptr);
    pThis->OnNavigateComplete(pDisp, url.GetString());
}
void MS_ABI DHtml_OnDocumentComplete(CDHtmlDialog* pThis, IDispatch* pDisp, VARIANT* URL) {
    CString url(URL ? URL->bstrVal : nullptr);
    pThis->OnDocumentComplete(pDisp, url.GetString());
}

AFX_EVENTSINKMAP_ENTRY BrowserEvent(DISPID id, const char* parameters, const void* handler) {
    AFX_EVENTSINKMAP_ENTRY entry{};
    entry.dispEntry.lpszName = L"";
    entry.dispEntry.lDispID = id;
    entry.dispEntry.lpszParams = parameters;
    entry.dispEntry.vt = VT_BOOL;
    entry.dispEntry.pfn = const_cast<void*>(handler);
    entry.nCtrlIDFirst = browserId;
    entry.nCtrlIDLast = UINT_MAX;
    return entry;
}

AFX_EVENTSINKMAP_ENTRY LastEvent() {
    AFX_EVENTSINKMAP_ENTRY entry{};
    entry.dispEntry.lDispID = DISPID_UNKNOWN;
    entry.dispEntry.vt = VT_VOID;
    entry.dispEntry.nPropOffset = static_cast<size_t>(-1);
    entry.nCtrlIDFirst = UINT_MAX;
    return entry;
}

// Parameters: 09 IDispatch*, 4c VARIANT*, 4b BOOL*.
const AFX_EVENTSINKMAP_ENTRY browserEvents[] = {
    BrowserEvent(DISPID_NAVIGATECOMPLETE2, "\x09\x4c", reinterpret_cast<const void*>(&DHtml_OnNavigateComplete2)),
    BrowserEvent(DISPID_BEFORENAVIGATE2, "\x09\x4c\x4c\x4c\x4c\x4c\x4b", reinterpret_cast<const void*>(&DHtml_OnBeforeNavigate2)),
    BrowserEvent(DISPID_DOCUMENTCOMPLETE, "\x09\x4c", reinterpret_cast<const void*>(&DHtml_OnDocumentComplete)),
    LastEvent(),
};
UINT browserEventCount = UINT_MAX;  // counted at the first use

const AFX_EVENTSINKMAP browserEventMap = {
    reinterpret_cast<const AFX_EVENTSINKMAP* (AFXAPI*)()>(
        &impl__GetThisEventSinkMap_CCmdTarget__KAPEBUAFX_EVENTSINKMAP__XZ),
    browserEvents, &browserEventCount};

} // namespace

// Symbol: ?GetControlProperty@CDHtmlDialog@@QEAA?AUtagVARIANT@@PEAUIDispatch@@J@Z
extern "C" VARIANT* MS_ABI impl__GetControlProperty_CDHtmlDialog__QEAA_AUtagVARIANT__PEAUIDispatch__J_Z(
    CDHtmlDialog* pThis, VARIANT* pRet, IDispatch* pdispControl, long dispid) {
    return new (pRet) VARIANT(ReadProperty(pdispControl, dispid));
}

// Symbol: ?ConnectDHtmlElementEvents@CDHtmlDialog@@IEAAJ_K@Z
extern "C" long MS_ABI impl__ConnectDHtmlElementEvents_CDHtmlDialog__IEAAJ_K_Z(
    CDHtmlDialog* pThis, unsigned __int64 dwThunkOffset) {
    auto* handler = static_cast<CDHtmlEventSink*>(pThis);
    const auto* map = handler->GetDHtmlEventMap();
    if (!map) return S_OK;
    HRESULT hr = S_OK;
    for (; map->nType != DHtmlEventMapEntry::End; ++map) {
        if (!map->szName) continue;
        IDispatch* dispatch = nullptr;
        if (map->nType == DHtmlEventMapEntry::Element) {
            pThis->GetElement(map->szName, &dispatch);
            Owner<IDispatch> element(dispatch);
            if (!element || impl__IsSinkedElement_CDHtmlDialog__IEAAHPEAUIDispatch___Z(pThis, element.get()))
                continue;
            void* sink = nullptr;
            hr = dh::AdviseElement(handler, element.get(), &sink);
            if (SUCCEEDED(hr)) {
                std::unique_ptr<void, decltype(&dh::DestroyElementSink)> guard(sink, dh::DestroyElementSink);
                pThis->m_SinkedElements.Add(sink);
                guard.release();
            }
        } else if (map->nType == DHtmlEventMapEntry::Control &&
                   !impl__FindSinkForObject_CDHtmlDialog__IEAAHPEB_W_Z(pThis, map->szName)) {
            pThis->GetControlDispatch(map->szName, &dispatch);
            Owner<IDispatch> control(dispatch);
            if (!control) continue;
            std::unique_ptr<void, decltype(&dh::DestroyControlSink)> sink(
                dh::AdviseControl(handler, control.get(), map->szName, dwThunkOffset), dh::DestroyControlSink);
            pThis->m_ControlSinks.Add(sink.get());
            sink.release();
        }
    }
    return hr;
}

// Symbol: ?ConnectDHtmlEvents@CDHtmlDialog@@IEAAJPEAUIUnknown@@@Z
extern "C" long MS_ABI impl__ConnectDHtmlEvents_CDHtmlDialog__IEAAJPEAUIUnknown___Z(
    CDHtmlDialog* pThis, IUnknown* punkDoc) {
    if (!punkDoc) return E_INVALIDARG;
    return impl__ConnectToConnectionPoint_CDHtmlEventSink__QEAAJPEAUIUnknown__AEBU_GUID__PEAK_Z(
        static_cast<CDHtmlEventSink*>(pThis), punkDoc, &DIID_HTMLDocumentEvents, &pThis->m_dwDHtmlEventSinkCookie);
}

// Symbol: ?DDX_DHtml_AxControl@CDHtmlDialog@@IEAAXPEB_W0AEAUtagVARIANT@@H@Z
extern "C" void MS_ABI impl__DDX_DHtml_AxControl_CDHtmlDialog__IEAAXPEB_W0AEAUtagVARIANT__H_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, const wchar_t* szPropName, VARIANT* pVar, int bSave) {
    if (bSave) {
        ::VariantClear(pVar);
        *pVar = pThis->GetControlProperty(szId, szPropName);
    } else {
        pThis->SetControlProperty(szId, szPropName, pVar);
    }
}

// Symbol: ?DDX_DHtml_AxControl@CDHtmlDialog@@IEAAXPEB_WJAEAUtagVARIANT@@H@Z
extern "C" void MS_ABI impl__DDX_DHtml_AxControl_CDHtmlDialog__IEAAXPEB_WJAEAUtagVARIANT__H_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, VARIANT* pVar, int bSave) {
    if (bSave) {
        ::VariantClear(pVar);
        *pVar = pThis->GetControlProperty(szId, static_cast<DISPID>(dispid));
    } else {
        pThis->SetControlProperty(szId, static_cast<DISPID>(dispid), pVar);
    }
}

// Symbol: ?DDX_DHtml_AxControl@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_W1AEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__DDX_DHtml_AxControl_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_W1AEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, const wchar_t* szPropName, VARIANT* pVar) {
    impl__DDX_DHtml_AxControl_CDHtmlDialog__IEAAXPEB_W0AEAUtagVARIANT__H_Z(
        pThis, szId, szPropName, pVar, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_AxControl@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAUtagVARIANT@@@Z
extern "C" void MS_ABI impl__DDX_DHtml_AxControl_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAUtagVARIANT___Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, VARIANT* pVar) {
    impl__DDX_DHtml_AxControl_CDHtmlDialog__IEAAXPEB_WJAEAUtagVARIANT__H_Z(
        pThis, szId, dispid, pVar, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_CheckBox@CDHtmlDialog@@IEAAXPEB_WAEAHH@Z
extern "C" void MS_ABI impl__DDX_DHtml_CheckBox_CDHtmlDialog__IEAAXPEB_WAEAHH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, int* pValue, int bSave) {
    // Bit 0 is the check mark, bit 1 the undetermined state.
    auto button = Element<IHTMLOptionButtonElement>(pThis, szId);
    if (!button) return;
    if (bSave) {
        VARIANT_BOOL checked = VARIANT_FALSE, undetermined = VARIANT_FALSE;
        if (SUCCEEDED(button->get_checked(&checked)) && SUCCEEDED(button->get_indeterminate(&undetermined)))
            *pValue = (checked ? BST_CHECKED : 0) | (undetermined ? BST_INDETERMINATE : 0);
    } else if (SUCCEEDED(button->put_checked(*pValue & BST_CHECKED ? VARIANT_TRUE : VARIANT_FALSE))) {
        button->put_indeterminate(*pValue & BST_INDETERMINATE ? VARIANT_TRUE : VARIANT_FALSE);
    }
}

// Symbol: ?DDX_DHtml_CheckBox@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WAEAH@Z
extern "C" void MS_ABI impl__DDX_DHtml_CheckBox_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WAEAH_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, int* pValue) {
    impl__DDX_DHtml_CheckBox_CDHtmlDialog__IEAAXPEB_WAEAHH_Z(pThis, szId, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAFH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAFH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, short* pValue, int bSave) {
    if (bSave)
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%sd", promptInteger, bSave, pValue);
    else
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%hd", promptInteger, bSave, *pValue);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAHH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAHH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, int* pValue, int bSave) {
    if (bSave)
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%d", promptInteger, bSave, pValue);
    else
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%d", promptInteger, bSave, *pValue);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAJH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAJH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, long* pValue, int bSave) {
    if (bSave)
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%ld", promptInteger, bSave, pValue);
    else
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%ld", promptInteger, bSave, *pValue);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAKH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAKH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, unsigned long* pValue, int bSave) {
    if (bSave)
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%lu", promptUnsigned, bSave, pValue);
    else
        impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
            pThis, szId, dispid, L"%lu", promptUnsigned, bSave, *pValue);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEAMH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAMH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, float* pValue, int bSave) {
    impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
        pThis, szId, dispid, pValue, static_cast<double>(*pValue), FLT_DIG, bSave);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@IEAAXPEB_WJAEANH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEANH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, double* pValue, int bSave) {
    impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
        pThis, szId, dispid, pValue, *pValue, DBL_DIG, bSave);
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAF@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAF_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, short* pValue) {
    impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAFH_Z(pThis, szId, dispid, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAH_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, int* pValue) {
    impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAHH_Z(pThis, szId, dispid, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAJ@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAJ_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, long* pValue) {
    impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAJH_Z(pThis, szId, dispid, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAK@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAK_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, unsigned long* pValue) {
    impl__DDX_DHtml_ElementText_CDHtmlDialog__IEAAXPEB_WJAEAKH_Z(pThis, szId, dispid, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAM@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAM_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, float* pValue) {
    impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
        pThis, szId, dispid, pValue, static_cast<double>(*pValue), FLT_DIG, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementText@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WJAEAN@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementText_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WJAEAN_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long dispid, double* pValue) {
    impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
        pThis, szId, dispid, pValue, *pValue, DBL_DIG, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_ElementTextFloatFormat@CDHtmlDialog@@IEAAXPEB_WJPEAXNHH@Z
extern "C" void MS_ABI impl__DDX_DHtml_ElementTextFloatFormat_CDHtmlDialog__IEAAXPEB_WJPEAXNHH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, void* pData, double value,
    int nSizeGcvt, int bSave) {
    // The number of digits also tells whether the target is a float or a double.
    CString text;
    if (!bSave) {
        text.Format(L"%.*g", nSizeGcvt, value);
        ExchangeText(pThis, szId, dispid, text, FALSE);
        return;
    }
    ExchangeText(pThis, szId, dispid, text, TRUE);
    double number = 0;
    if (!ParseNumber(text.GetString(), [](LPCWSTR p, LPWSTR* end) { return std::wcstod(p, end); }, number)) {
        impl__OnDDXError_CDHtmlDialog__IEAAXPEB_WIH_Z(pThis, szId, promptReal, bSave);
        return;
    }
    if (nSizeGcvt == FLT_DIG) *static_cast<float*>(pData) = static_cast<float>(number);
    else *static_cast<double*>(pData) = number;
}

// Symbol: ?DDX_DHtml_ElementTextWithFormat@CDHtmlDialog@@IEAAXPEB_WJ0IHZZ
extern "C" void MS_ABI impl__DDX_DHtml_ElementTextWithFormat_CDHtmlDialog__IEAAXPEB_WJ0IHZZ(
    CDHtmlDialog* pThis, const wchar_t* szId, long dispid, const wchar_t* lpszFormat,
    unsigned int nIDPrompt, int bSave, ...) {
    va_list arguments;
    va_start(arguments, bSave);
    CString text;
    bool valid = true;
    if (bSave) {
        ExchangeText(pThis, szId, dispid, text, TRUE);
        valid = StoreNumber(text.GetString(), lpszFormat, va_arg(arguments, void*));
    } else {
        text.FormatV(lpszFormat, arguments);
        ExchangeText(pThis, szId, dispid, text, FALSE);
    }
    va_end(arguments);
    if (!valid) {
        static_cast<CDHtmlDialogAccess*>(pThis)->SetFocusToElement(szId);
        impl__OnDDXError_CDHtmlDialog__IEAAXPEB_WIH_Z(pThis, szId, nIDPrompt, bSave);
    }
}

// Symbol: ?DDX_DHtml_Radio@CDHtmlDialog@@IEAAXPEB_WAEAJH@Z
extern "C" void MS_ABI impl__DDX_DHtml_Radio_CDHtmlDialog__IEAAXPEB_WAEAJH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long* pValue, int bSave) {
    // The value is the position in the group of buttons with this name.
    IDispatch* found = nullptr;
    BOOL several = FALSE;
    pThis->GetElement(szId, &found, &several);
    Owner<IDispatch> element(found);
    if (!element || !several) return;
    auto group = Query<IHTMLElementCollection>(element.get());
    if (!group) return;
    if (bSave) *pValue = -1;
    long count = 0;
    group->get_length(&count);
    for (long i = 0; i < count; ++i) {
        VARIANT index{}, unused{};
        index.vt = VT_I4;
        index.lVal = i;
        IDispatch* item = nullptr;
        group->item(index, unused, &item);
        Owner<IDispatch> member(item);
        auto button = Query<IHTMLOptionButtonElement>(member.get());
        if (!button) continue;
        if (bSave) {
            VARIANT_BOOL checked = VARIANT_FALSE;
            if (FAILED(button->get_checked(&checked))) return;
            if (checked) {
                *pValue = i;
                return;
            }
        } else if (i == *pValue) {
            button->put_checked(VARIANT_TRUE);
            return;
        }
    }
}

// Symbol: ?DDX_DHtml_Radio@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WAEAJ@Z
extern "C" void MS_ABI impl__DDX_DHtml_Radio_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WAEAJ_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long* pValue) {
    impl__DDX_DHtml_Radio_CDHtmlDialog__IEAAXPEB_WAEAJH_Z(pThis, szId, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DDX_DHtml_SelectIndex@CDHtmlDialog@@IEAAXPEB_WAEAJH@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectIndex_CDHtmlDialog__IEAAXPEB_WAEAJH_Z(
    CDHtmlDialog* pThis, const wchar_t* szId, long* pValue, int bSave) {
    auto select = Element<IHTMLSelectElement>(pThis, szId);
    if (!select) return;
    if (bSave) select->get_selectedIndex(pValue);
    else select->put_selectedIndex(*pValue);
}

// Symbol: ?DDX_DHtml_SelectIndex@CDHtmlDialog@@QEAAXPEAVCDataExchange@@PEB_WAEAJ@Z
extern "C" void MS_ABI impl__DDX_DHtml_SelectIndex_CDHtmlDialog__QEAAXPEAVCDataExchange__PEB_WAEAJ_Z(
    CDHtmlDialog* pThis, void* pDX, const wchar_t* szId, long* pValue) {
    impl__DDX_DHtml_SelectIndex_CDHtmlDialog__IEAAXPEB_WAEAJH_Z(pThis, szId, pValue, DHtmlSaveAndValidate(pDX));
}

// Symbol: ?DestroyModeless@CDHtmlDialog@@QEAAXXZ
extern "C" void MS_ABI impl__DestroyModeless_CDHtmlDialog__QEAAXXZ(CDHtmlDialog* pThis) {
    ::PostMessageW(pThis->m_hWnd, destroyMessage, 0, 0);
}

// Symbol: ?DisconnectDHtmlElementEvents@CDHtmlDialog@@IEAAXXZ
extern "C" void MS_ABI impl__DisconnectDHtmlElementEvents_CDHtmlDialog__IEAAXXZ(CDHtmlDialog* pThis) {
    // Detach the arrays first, as Unadvise may reenter the dialog.
    auto elements = std::exchange(pThis->m_SinkedElements, {});
    auto controls = std::exchange(pThis->m_ControlSinks, {});
    for (int i = 0; i < elements.size; ++i) dh::DestroyElementSink(elements.data[i]);
    elements.Clear();
    for (int i = 0; i < controls.size; ++i) dh::DestroyControlSink(controls.data[i]);
    controls.Clear();
}

// Symbol: ?DisconnectDHtmlEvents@CDHtmlDialog@@IEAAXXZ
extern "C" void MS_ABI impl__DisconnectDHtmlEvents_CDHtmlDialog__IEAAXXZ(CDHtmlDialog* pThis) {
    auto* handler = static_cast<CDHtmlEventSink*>(pThis);
    auto cookie = std::exchange(pThis->m_dwDHtmlEventSinkCookie, 0);
    if (cookie) {
        IHTMLDocument2* document = nullptr;
        handler->GetDHtmlDocument(&document);
        Owner<IHTMLDocument2> doc(document);
        if (doc) impl__DisconnectFromConnectionPoint_CDHtmlEventSink__QEAAXPEAUIUnknown__AEBU_GUID__AEAK_Z(
            handler, doc.get(), &DIID_HTMLDocumentEvents, &cookie);
    }
    impl__DisconnectDHtmlElementEvents_CDHtmlDialog__IEAAXXZ(pThis);
}

// Symbol: ?GetDHtmlEventMap@CDHtmlDialog@@MEAAPEBUDHtmlEventMapEntry@@XZ
extern "C" const void* MS_ABI impl__GetDHtmlEventMap_CDHtmlDialog__MEAAPEBUDHtmlEventMapEntry__XZ(CDHtmlEventSink* pThis) {
    return static_cast<CDHtmlDialog*>(pThis)->CDHtmlDialog::GetDHtmlEventMap();
}

// Symbol: ?GetEventSinkMap@CDHtmlDialog@@MEBAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetEventSinkMap_CDHtmlDialog__MEBAPEBUAFX_EVENTSINKMAP__XZ(const CDHtmlDialog* pThis) {
    return pThis->CDHtmlDialog::GetEventSinkMap();
}

// Symbol: ?GetThisEventSinkMap@CDHtmlDialog@@KAPEBUAFX_EVENTSINKMAP@@XZ
extern "C" const void* MS_ABI impl__GetThisEventSinkMap_CDHtmlDialog__KAPEBUAFX_EVENTSINKMAP__XZ() {
    return &browserEventMap;
}

// Symbol: ?Initialize@CDHtmlDialog@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CDHtmlDialog__IEAAXXZ(CDHtmlDialog* pThis) {
    pThis->m_dwHostFlags = DOCHOSTUIFLAG_NO3DBORDER | DOCHOSTUIFLAG_SCROLL_NO;
    pThis->m_bUseHtmlTitle = FALSE;
    if (auto* browser = std::exchange(pThis->m_pBrowser, nullptr)) browser->Release();
    pThis->m_dwDHtmlEventSinkCookie = 0;
    pThis->m_lpszHtmlResID = nullptr;
    pThis->m_nHtmlResID = 0;
}

// Symbol: ?IsSinkedElement@CDHtmlDialog@@IEAAHPEAUIDispatch@@@Z
extern "C" int MS_ABI impl__IsSinkedElement_CDHtmlDialog__IEAAHPEAUIDispatch___Z(
    CDHtmlDialog* pThis, IDispatch* pdispElem) {
    auto identity = Query<IUnknown>(pdispElem);
    if (!identity) return FALSE;
    for (int i = 0; i < pThis->m_SinkedElements.size; ++i)
        if (dh::ElementIdentity(pThis->m_SinkedElements.data[i]) == identity.get()) return TRUE;
    return FALSE;
}

// Symbol: ?OnDestroyModeless@CDHtmlDialog@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnDestroyModeless_CDHtmlDialog__IEAA_J_K_J_Z(
    CDHtmlDialog* pThis, unsigned __int64, __int64) {
    pThis->DestroyWindow();
    return 0;
}

// Symbol: ?OnDocumentReadyStateChange@CDHtmlDialog@@QEAAJPEAUIHTMLElement@@@Z
extern "C" long MS_ABI impl__OnDocumentReadyStateChange_CDHtmlDialog__QEAAJPEAUIHTMLElement___Z(
    CDHtmlDialog* pThis, IHTMLElement*) {
    auto document = Document(pThis);
    if (!document) return S_OK;
    BSTR state = nullptr;
    document->get_readyState(&state);
    if (state && std::wcscmp(state, L"complete") == 0)
        impl__ConnectDHtmlElementEvents_CDHtmlDialog__IEAAJ_K_Z(pThis, SinkOffset(pThis));
    else if (state && std::wcscmp(state, L"loading") == 0)
        impl__DisconnectDHtmlElementEvents_CDHtmlDialog__IEAAXXZ(pThis);
    ::SysFreeString(state);
    return S_OK;
}

// Symbol: ?OnSize@CDHtmlDialog@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CDHtmlDialog__IEAAXIHH_Z(
    CDHtmlDialog* pThis, unsigned int nType, int cx, int cy) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (!pThis->m_bAttachedControl && pThis->m_wndBrowser.GetSafeHwnd())
        pThis->m_wndBrowser.MoveWindow(0, 0, cx, cy, TRUE);
}

// Symbol: ?GetDHtmlEventMap@@YAPEBUDHtmlEventMapEntry@@XZ
extern "C" const DHtmlEventMapEntry* MS_ABI impl__GetDHtmlEventMap__YAPEBUDHtmlEventMapEntry__XZ() {
    // The exported base table handles document readiness. Its event handler
    // receives the full dialog after the sink's secondary-base adjustment.
    static const DHtmlEventMapEntry events[] = {
        {DHtmlEventMapEntry::Name, DISPID_READYSTATECHANGE, nullptr,
         reinterpret_cast<decltype(DHtmlEventMapEntry::handler)>(
             &impl__OnDocumentReadyStateChange_CDHtmlDialog__QEAAJPEAUIHTMLElement___Z),
         -static_cast<int>(sizeof(CDialog))},
        {DHtmlEventMapEntry::End}
    };
    return events;
}

extern const AFX_MSGMAP_ENTRY CDHtmlDialogEntries[] = {
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, dh::Handler(&impl__OnDestroy_CDHtmlDialog__IEAAXXZ)},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, dh::Handler(&impl__OnSize_CDHtmlDialog__IEAAXIHH_Z)},
    {0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&destroyMessage),
        dh::Handler(&impl__OnDestroyModeless_CDHtmlDialog__IEAA_J_K_J_Z)},
    {}
};
