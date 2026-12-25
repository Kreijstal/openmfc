// COlePropertyPage: a dialog that a property frame shows as one of its pages (IPropertyPage2). It
// reads and writes the properties of the selected objects through IDispatch.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxstat_.h"
#include <cstddef>
#include <cwchar>
#include <type_traits>
#include <utility>

extern "C" {
int MS_ABI impl__AfxConnectionAdvise__YAHPEAUIUnknown__AEBU_GUID__0HPEAK_Z(IUnknown* pUnkSrc, const GUID* iid, IUnknown* pUnkSink, int bRefCount, unsigned long* pdwCookie);
int MS_ABI impl__AfxConnectionUnadvise__YAHPEAUIUnknown__AEBU_GUID__0HK_Z(IUnknown* pUnkSrc, const GUID* iid, IUnknown* pUnkSink, int bRefCount, unsigned long dwCookie);
unsigned long MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget* pThis);
void MS_ABI impl__GetProperty_COleDispatchDriver__QEBAXJGPEAX_Z(const COleDispatchDriver* pThis, long dwDispID, unsigned short vtProp, void* pvProp);
void MS_ABI impl__SetProperty_COleDispatchDriver__QEAAXJGZZ(COleDispatchDriver* pThis, long dwDispID, unsigned short vtProp, ...);
void* MS_ABI impl___0CDialogTemplate__QEAA_PEAX_Z(void* pThis, void* hTemplate);
void* MS_ABI impl___0CDialogTemplate__QEAA_PEBUDLGTEMPLATE___Z(void* pThis, const DLGTEMPLATE* pTemplate);
int MS_ABI impl__Load_CDialogTemplate__QEAAHPEB_W_Z(void* pThis, const wchar_t* lpDialogTemplateID);
void* MS_ABI impl__Detach_CDialogTemplate__QEAAPEAXXZ(void* pThis);
void MS_ABI impl___1CDialogTemplate__QEAA_XZ(void* pThis);
void MS_ABI impl__GetSizeInPixels_CDialogTemplate__QEBAXPEAUtagSIZE___Z(const void* pThis, SIZE* pSize);

void MS_ABI impl__CleanupObjectArray_COlePropertyPage__IEAAXXZ(COlePropertyPage* pThis);
int MS_ABI impl__EnumChildProc_COlePropertyPage__KAHPEAUHWND_____J_Z(HWND hWnd, __int64 lParam);
int MS_ABI impl__EnumControls_COlePropertyPage__KAHPEAUHWND_____J_Z(HWND hWnd, __int64 lParam);
int MS_ABI impl__GetControlStatus_COlePropertyPage__QEAAHI_Z(COlePropertyPage* pThis, unsigned int nID);
int MS_ABI impl__SetControlStatus_COlePropertyPage__QEAAHIH_Z(COlePropertyPage* pThis, unsigned int nID, int bDirty);
}

using openmfc::detail::CmdTargetModuleScope;

namespace {

// ---- controls ----
AFX_PPFIELDSTATUS* FindStatus(COlePropertyPage* page, UINT id) {
    for (int i = 0; page->m_pStatus && i < page->m_nControls; ++i)
        if (page->m_pStatus[i].nID == id) return &page->m_pStatus[i];
    return nullptr;
}

void ClearStatus(COlePropertyPage* page) {
    for (int i = 0; page->m_pStatus && i < page->m_nControls; ++i) page->m_pStatus[i].bDirty = FALSE;
}

void FindControls(COlePropertyPage* page) {
    delete[] std::exchange(page->m_pStatus, nullptr);
    page->m_nControls = 0;
    ::EnumChildWindows(page->m_hWnd, impl__EnumChildProc_COlePropertyPage__KAHPEAUHWND_____J_Z, reinterpret_cast<LPARAM>(page));
    page->m_pStatus = new AFX_PPFIELDSTATUS[page->m_nControls];
    page->m_nControls = 0;
    ::EnumChildWindows(page->m_hWnd, impl__EnumControls_COlePropertyPage__KAHPEAUHWND_____J_Z, reinterpret_cast<LPARAM>(page));
}

bool IsControl(HWND control, const wchar_t* type) {
    wchar_t name[32] = {};
    ::GetClassNameW(control, name, static_cast<int>(std::size(name)));
    return !_wcsicmp(name, type);
}

// What a notification of a control means for the frame: the user types, has chosen a value, or leaves
// a control with typed text. Returns 0 for all others.
DWORD StatusOfNotification(HWND control, UINT code) {
    constexpr DWORD kChosen = PROPPAGESTATUS_DIRTY | PROPPAGESTATUS_VALIDATE;
    if (IsControl(control, L"Edit")) {
        if (code == EN_CHANGE) return PROPPAGESTATUS_DIRTY;
        if (code == EN_KILLFOCUS) return PROPPAGESTATUS_VALIDATE;
    } else if (IsControl(control, L"ComboBox") || IsControl(control, L"ComboBoxEx32")) {
        if (code == CBN_EDITCHANGE) return PROPPAGESTATUS_DIRTY;
        if (code == CBN_KILLFOCUS) return PROPPAGESTATUS_VALIDATE;
        if (code == CBN_SELCHANGE) return kChosen;
    } else if (IsControl(control, L"ListBox")) {
        if (code == LBN_SELCHANGE) return kChosen;
    } else if (IsControl(control, L"Button")) {
        if (code == BN_CLICKED || code == BN_DOUBLECLICKED) return kChosen;
    }
    return 0;
}

// The first button of a group stands for the value of all its radio buttons.
UINT ControlWithValue(HWND control, UINT id) {
    if (!IsControl(control, L"Button")) return id;
    const LONG type = ::GetWindowLongW(control, GWL_STYLE) & BS_TYPEMASK;
    if (type != BS_RADIOBUTTON && type != BS_AUTORADIOBUTTON) return id;
    while (control && !(::GetWindowLongW(control, GWL_STYLE) & WS_GROUP)) control = ::GetWindow(control, GW_HWNDPREV);
    return control ? static_cast<UINT>(::GetDlgCtrlID(control)) : id;
}

// ---- dialog template ----
// The class CDialogTemplate of afxpriv.h.
class DialogTemplate {
public:
    explicit DialogTemplate(HGLOBAL handle) { impl___0CDialogTemplate__QEAA_PEAX_Z(this, handle); }
    explicit DialogTemplate(const DLGTEMPLATE* resource) { impl___0CDialogTemplate__QEAA_PEBUDLGTEMPLATE___Z(this, resource); }
    ~DialogTemplate() { impl___1CDialogTemplate__QEAA_XZ(this); }
    DialogTemplate(const DialogTemplate&) = delete;
    DialogTemplate& operator=(const DialogTemplate&) = delete;
    SIZE Size() const {
        SIZE pixels{};
        impl__GetSizeInPixels_CDialogTemplate__QEBAXPEAUtagSIZE___Z(this, &pixels);
        return pixels;
    }

private:
    HGLOBAL handle_;
    DWORD size_;
    BOOL systemFont_;
};

// ---- properties ----
// Calls work(property, id, index) for every object that has the property.
template<class Work>
BOOL ForProperty(COlePropertyPage* page, const wchar_t* name, Work work) {
    if (!name) return FALSE;
    BOOL found = FALSE;
    for (ULONG i = 0; page->m_ppDisp && i < page->m_nObjects; ++i) {
        IDispatch* object = page->m_ppDisp[i];
        LPOLESTR property = const_cast<LPOLESTR>(name);
        DISPID id = DISPID_UNKNOWN;
        if (FAILED(object->GetIDsOfNames(IID_NULL, &property, 1, 0, &id))) continue;
        object->AddRef();           // it may be replaced while it works
        COleDispatchDriver driver(object);
        work(driver, id, i);
        found = TRUE;
    }
    return found;
}

// Objects with different values result in the value that stands for "mixed".
template<class Read, class Value>
BOOL GetValue(COlePropertyPage* page, const wchar_t* name, Value* value, VARTYPE type, const Value& mixed) {
    if (!value) return FALSE;
    return ForProperty(page, name, [&](COleDispatchDriver& property, DISPID id, ULONG index) {
        Read read{};
        impl__GetProperty_COleDispatchDriver__QEBAXJGPEAX_Z(&property, id, type, &read);
        const Value found = static_cast<Value>(read);
        if (!index) *value = found;
        else if (*value != found) *value = mixed;
    });
}

template<class Argument>
BOOL SetValue(COlePropertyPage* page, const wchar_t* name, VARTYPE type, Argument value) {
    return ForProperty(page, name, [&](COleDispatchDriver& property, DISPID id, ULONG) {
        impl__SetProperty_COleDispatchDriver__QEAAXJGZZ(&property, id, type, value);
    });
}

// ---- interfaces ----
COlePropertyPage* Owner(COlePropertyPage::XPropertyPage* part) {
    return reinterpret_cast<COlePropertyPage*>(reinterpret_cast<BYTE*>(part) - offsetof(COlePropertyPage, m_xPropertyPage));
}
COlePropertyPage* Owner(COlePropertyPage::XPropNotifySink* part) {
    return reinterpret_cast<COlePropertyPage*>(reinterpret_cast<BYTE*>(part) - offsetof(COlePropertyPage, m_xPropNotifySink));
}

// Shows the values of the objects again. A change that they report meanwhile is remembered.
void ShowProperties(COlePropertyPage* page) {
    page->m_bPropsChanged = FALSE;
    page->UpdateData(FALSE);
}

bool IsExchangingData(const COlePropertyPage* page) {
    return AfxGetThreadState()->m_hLockoutNotifyWindow == page->m_hWnd;
}

LPOLESTR CopyForCaller(const CString& text) {
    const size_t bytes = (text.GetLength() + 1) * sizeof(OLECHAR);
    void* copy = ::CoTaskMemAlloc(bytes);
    if (copy) std::memcpy(copy, text.GetString(), bytes);
    return static_cast<LPOLESTR>(copy);
}

// The control that TAB, or SHIFT+TAB, reaches first when it comes into the page.
HWND EntryControl(COlePropertyPage* page, bool backwards) {
    const HWND first = ::GetNextDlgTabItem(page->m_hWnd, nullptr, FALSE);
    return first && backwards ? ::GetNextDlgTabItem(page->m_hWnd, first, TRUE) : first;
}

} // namespace

//=============================================================================
// Construction and settings
//=============================================================================
COlePropertyPage::COlePropertyPage(UINT nIDTemplate, UINT nIDCaption)
    : CDialog(nIDTemplate), m_idDlg(nIDTemplate), m_idCaption(nIDCaption) {
}
COlePropertyPage::~COlePropertyPage() {
    if (m_pPageSite) std::exchange(m_pPageSite, nullptr)->Release();
    impl__CleanupObjectArray_COlePropertyPage__IEAAXXZ(this);
    delete[] std::exchange(m_pStatus, nullptr);
    for (INT_PTR i = 0; i < m_arrayDDP.GetSize(); ++i) delete static_cast<CObject*>(m_arrayDDP[i]);
}
void COlePropertyPage::SetPageName(const wchar_t* pszName) {
    m_strPageName = pszName;
}
void COlePropertyPage::SetHelpInfo(const wchar_t* lpszDocString, const wchar_t* lpszHelpFile, DWORD dwHelpContext) {
    m_strDocString = lpszDocString;
    m_strHelpFile = lpszHelpFile;
    m_dwHelpContext = dwHelpContext;
}
void COlePropertyPage::OnSetPageSite() {
    if (!m_strPageName.LoadString(m_idCaption) && !m_strPageName.LoadString(0xFE01)) m_strPageName.Empty();  // AFX_IDS_PROPPAGE_UNKNOWN

    DialogTemplate dialog(static_cast<HGLOBAL>(nullptr));
    if (!impl__Load_CDialogTemplate__QEAAHPEB_W_Z(&dialog, MAKEINTRESOURCEW(m_idDlg))) AfxThrowMemoryException();
    m_sizePage = dialog.Size();
    m_hDialog = nullptr;        // Activate creates the dialog of the resource again
}
void COlePropertyPage::OnObjectsChanged() {
}
BOOL COlePropertyPage::OnEditProperty(DISPID /*dispid*/) {
    return FALSE;
}
void COlePropertyPage::SetModifiedFlag(BOOL bModified) {
    if (!bModified == !m_bDirty) return;
    m_bDirty = bModified;
    if (m_pPageSite) m_pPageSite->OnStatusChange(bModified ? PROPPAGESTATUS_DIRTY : 0);
}

// Symbol: ?CleanupObjectArray@COlePropertyPage@@IEAAXXZ
extern "C" void MS_ABI impl__CleanupObjectArray_COlePropertyPage__IEAAXXZ(
    COlePropertyPage* pThis) {
    IDispatch** objects = std::exchange(pThis->m_ppDisp, nullptr);
    DWORD* connections = std::exchange(pThis->m_pAdvisors, nullptr);
    for (ULONG i = 0; objects && i < pThis->m_nObjects; ++i) {
        if (connections[i]) impl__AfxConnectionUnadvise__YAHPEAUIUnknown__AEBU_GUID__0HK_Z(
            objects[i], &IID_IPropertyNotifySink, &pThis->m_xPropNotifySink, FALSE, connections[i]);
        objects[i]->Release();
    }
    delete[] objects;
    delete[] connections;
}

// Symbol: ?EnumChildProc@COlePropertyPage@@KAHPEAUHWND__@@_J@Z
extern "C" int MS_ABI impl__EnumChildProc_COlePropertyPage__KAHPEAUHWND_____J_Z(HWND /*hWnd*/, __int64 lParam) {
    ++reinterpret_cast<COlePropertyPage*>(lParam)->m_nControls;
    return TRUE;
}

// Symbol: ?EnumControls@COlePropertyPage@@KAHPEAUHWND__@@_J@Z
extern "C" int MS_ABI impl__EnumControls_COlePropertyPage__KAHPEAUHWND_____J_Z(HWND hWnd, __int64 lParam) {
    auto* page = reinterpret_cast<COlePropertyPage*>(lParam);
    page->m_pStatus[page->m_nControls++] = {static_cast<UINT>(::GetDlgCtrlID(hWnd)), FALSE};
    return TRUE;
}

// Symbol: ?GetControlStatus@COlePropertyPage@@QEAAHI@Z
extern "C" int MS_ABI impl__GetControlStatus_COlePropertyPage__QEAAHI_Z(
    COlePropertyPage* pThis, unsigned int nID) {
    const AFX_PPFIELDSTATUS* status = FindStatus(pThis, nID);
    return status ? status->bDirty : TRUE;      // the value of an unknown control is always written
}

// Symbol: ?GetObjectArray@COlePropertyPage@@QEAAPEAPEAUIDispatch@@PEAK@Z
extern "C" void* MS_ABI impl__GetObjectArray_COlePropertyPage__QEAAPEAPEAUIDispatch__PEAK_Z(
    COlePropertyPage* pThis, unsigned long* pnObjects) {
    if (pnObjects) *pnObjects = pThis->m_nObjects;
    return pThis->m_ppDisp;
}

// Symbol: ?GetPageSite@COlePropertyPage@@QEAAPEAUIPropertyPageSite@@XZ
extern "C" void* MS_ABI impl__GetPageSite_COlePropertyPage__QEAAPEAUIPropertyPageSite__XZ(
    COlePropertyPage* pThis) {
    return pThis->m_pPageSite;
}

//=============================================================================
// Properties of the objects
//=============================================================================
// Symbol: ?GetPropCheck@COlePropertyPage@@QEAAHPEB_WPEAH@Z
extern "C" int MS_ABI impl__GetPropCheck_COlePropertyPage__QEAAHPEB_WPEAH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int* pValue) {
    if (!pValue) return FALSE;
    return ForProperty(pThis, pszPropName, [&](COleDispatchDriver& property, DISPID id, ULONG index) {
        BOOL read = FALSE;
        impl__GetProperty_COleDispatchDriver__QEBAXJGPEAX_Z(&property, id, VT_BOOL, &read);
        const int state = read ? BST_CHECKED : BST_UNCHECKED;
        if (!index) *pValue = state;
        else if (*pValue != state) *pValue = BST_INDETERMINATE;
    });
}

// Symbol: ?GetPropIndex@COlePropertyPage@@QEAAHPEB_WPEAH@Z
extern "C" int MS_ABI impl__GetPropIndex_COlePropertyPage__QEAAHPEB_WPEAH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int* pValue) {
    return GetValue<short>(pThis, pszPropName, pValue, VT_I2, -1);
}

// Symbol: ?GetPropRadio@COlePropertyPage@@QEAAHPEB_WPEAH@Z
extern "C" int MS_ABI impl__GetPropRadio_COlePropertyPage__QEAAHPEB_WPEAH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int* pValue) {
    return GetValue<short>(pThis, pszPropName, pValue, VT_I2, -1);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAE@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAE_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned char* pValue) {
    return GetValue<BYTE, BYTE>(pThis, pszPropName, pValue, VT_UI1, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAF@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAF_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, short* pValue) {
    return GetValue<short, short>(pThis, pszPropName, pValue, VT_I2, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAH@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int* pValue) {
    return GetValue<long, int>(pThis, pszPropName, pValue, VT_I4, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAI@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAI_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned int* pValue) {
    return GetValue<long, UINT>(pThis, pszPropName, pValue, VT_I4, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAJ@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAJ_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, long* pValue) {
    return GetValue<long, long>(pThis, pszPropName, pValue, VT_I4, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAK@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAK_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned long* pValue) {
    return GetValue<long, DWORD>(pThis, pszPropName, pValue, VT_I4, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAM@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAM_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, float* pValue) {
    return GetValue<float, float>(pThis, pszPropName, pValue, VT_R4, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAN@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAN_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, double* pValue) {
    return GetValue<double, double>(pThis, pszPropName, pValue, VT_R8, 0);
}

// Symbol: ?GetPropText@COlePropertyPage@@QEAAHPEB_WPEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, void* pStrValueRaw) {
    return GetValue<CString>(pThis, pszPropName, static_cast<CString*>(pStrValueRaw), VT_BSTR, CString());
}

// Symbol: ?SetPropCheck@COlePropertyPage@@QEAAHPEB_WH@Z
extern "C" int MS_ABI impl__SetPropCheck_COlePropertyPage__QEAAHPEB_WH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int nValue) {
    return SetValue<int>(pThis, pszPropName, VT_BOOL, nValue == BST_CHECKED);
}

// Symbol: ?SetPropIndex@COlePropertyPage@@QEAAHPEB_WH@Z
extern "C" int MS_ABI impl__SetPropIndex_COlePropertyPage__QEAAHPEB_WH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int nValue) {
    return SetValue<int>(pThis, pszPropName, VT_I2, static_cast<short>(nValue));
}

// Symbol: ?SetPropRadio@COlePropertyPage@@QEAAHPEB_WH@Z
extern "C" int MS_ABI impl__SetPropRadio_COlePropertyPage__QEAAHPEB_WH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int nValue) {
    return SetValue<int>(pThis, pszPropName, VT_I2, static_cast<short>(nValue));
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAE@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAE_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned char* pValue) {
    return SetValue<int>(pThis, pszPropName, VT_UI1, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAF@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAF_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, short* pValue) {
    return SetValue<int>(pThis, pszPropName, VT_I2, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAH@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAH_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, int* pValue) {
    return SetValue<long>(pThis, pszPropName, VT_I4, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAI@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAI_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned int* pValue) {
    return SetValue<long>(pThis, pszPropName, VT_I4, static_cast<long>(*pValue));
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAJ@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAJ_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, long* pValue) {
    return SetValue<long>(pThis, pszPropName, VT_I4, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAK@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAK_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, unsigned long* pValue) {
    return SetValue<long>(pThis, pszPropName, VT_I4, static_cast<long>(*pValue));
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAM@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAM_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, float* pValue) {
    return SetValue<double>(pThis, pszPropName, VT_R4, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAN@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAN_Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, double* pValue) {
    return SetValue<double>(pThis, pszPropName, VT_R8, *pValue);
}

// Symbol: ?SetPropText@COlePropertyPage@@QEAAHPEB_WAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COlePropertyPage* pThis, const wchar_t* pszPropName, void* pStrValueRaw) {
    return SetValue<const wchar_t*>(pThis, pszPropName, VT_BSTR, static_cast<const CString*>(pStrValueRaw)->GetString());
}

//=============================================================================
// The dialog
//=============================================================================
// Symbol: ?IgnoreApply@COlePropertyPage@@QEAAXI@Z
extern "C" void MS_ABI impl__IgnoreApply_COlePropertyPage__QEAAXI_Z(
    COlePropertyPage* pThis, unsigned int nID) {
    pThis->m_IDArray.Add(nID);
}

// Symbol: ?IsModified@COlePropertyPage@@QEAAHXZ
extern "C" int MS_ABI impl__IsModified_COlePropertyPage__QEAAHXZ(COlePropertyPage* pThis) {
    return pThis->m_bDirty;
}

// Symbol: ?MessageBoxW@COlePropertyPage@@QEAAHPEB_W0I@Z
extern "C" int MS_ABI impl__MessageBoxW_COlePropertyPage__QEAAHPEB_W0I_Z(
    COlePropertyPage* pThis, const wchar_t* lpszText, const wchar_t* lpszCaption,
    unsigned int nType) {
    return ::MessageBoxW(pThis->GetSafeHwnd(), lpszText, lpszCaption ? lpszCaption : pThis->m_strPageName.GetString(), nType);
}

// Symbol: ?OnCommand@COlePropertyPage@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_COlePropertyPage__MEAAH_K_J_Z(
    COlePropertyPage* pThis, unsigned __int64 wParam, __int64 lParam) {
    const auto control = reinterpret_cast<HWND>(lParam);
    const UINT id = LOWORD(wParam);
    const DWORD status = control && pThis->m_nObjects && !pThis->m_bInitializing ? StatusOfNotification(control, HIWORD(wParam)) : 0;
    bool ignored = false;
    for (INT_PTR i = 0; i < pThis->m_IDArray.GetSize(); ++i) ignored |= pThis->m_IDArray[i] == id;
    if (status & PROPPAGESTATUS_DIRTY && !ignored) {
        impl__SetControlStatus_COlePropertyPage__QEAAHIH_Z(pThis, ControlWithValue(control, id), TRUE);
        pThis->m_bDirty = TRUE;
        if (pThis->m_pPageSite) pThis->m_pPageSite->OnStatusChange(status);
    } else if (status && !ignored && pThis->m_bDirty && impl__GetControlStatus_COlePropertyPage__QEAAHI_Z(pThis, id)) {
        if (pThis->m_pPageSite) pThis->m_pPageSite->OnStatusChange(status);
    }
    return pThis->CWnd::OnCommand(wParam, lParam);
}

// Symbol: ?OnCtlColor@COlePropertyPage@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" void* MS_ABI impl__OnCtlColor_COlePropertyPage__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    COlePropertyPage* pThis, CDC* pDC, CWnd* pWnd, unsigned int nCtlColor) {
    return pThis->CWnd::OnCtlColor(pDC, pWnd, nCtlColor);
}

// Symbol: ?OnFinalRelease@COlePropertyPage@@MEAAXXZ
extern "C" void MS_ABI impl__OnFinalRelease_COlePropertyPage__MEAAXXZ(COlePropertyPage* pThis) {
    if (pThis->m_hWnd) pThis->DestroyWindow();
    delete pThis;
}

// Symbol: ?OnHelp@COlePropertyPage@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnHelp_COlePropertyPage__UEAAHPEB_W_Z(
    COlePropertyPage* /*pThis*/, const wchar_t* /*lpszHelpDir*/) {
    return FALSE;
}

// Symbol: ?OnInitDialog@COlePropertyPage@@UEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_COlePropertyPage__UEAAHXZ(COlePropertyPage* pThis) {
    pThis->CDialog::OnInitDialog();
    return FALSE;       // the frame has the focus
}

// Symbol: ?PreTranslateMessage@COlePropertyPage@@MEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_COlePropertyPage__MEAAHPEAUtagMSG___Z(
    COlePropertyPage* pThis, MSG* pMsg) {
    // OK and Cancel are buttons of the frame.
    if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)) return FALSE;
    if (pThis->CDialog::PreTranslateMessage(pMsg)) return TRUE;
    // ALT and a letter while the frame has the focus: the character that follows may belong to a control here.
    if (pMsg->message != WM_SYSKEYDOWN) return FALSE;
    ::TranslateMessage(pMsg);
    return TRUE;
}

// Symbol: ?SetControlStatus@COlePropertyPage@@QEAAHIH@Z
extern "C" int MS_ABI impl__SetControlStatus_COlePropertyPage__QEAAHIH_Z(
    COlePropertyPage* pThis, unsigned int nID, int bDirty) {
    AFX_PPFIELDSTATUS* status = FindStatus(pThis, nID);
    if (!status) return FALSE;
    status->bDirty = bDirty;
    return TRUE;
}

// Symbol: ?SetDialogResource@COlePropertyPage@@QEAAXPEAX@Z
extern "C" void MS_ABI impl__SetDialogResource_COlePropertyPage__QEAAXPEAX_Z(
    COlePropertyPage* pThis, void* hDialog) {
    pThis->m_hDialog = hDialog;
    if (!hDialog) return;
    if (::GlobalLock(hDialog)) {
        ::GlobalUnlock(hDialog);
    } else if (const auto* resource = static_cast<const DLGTEMPLATE*>(::LockResource(hDialog))) {
        // From LoadResource. CreateIndirect needs a memory handle.
        DialogTemplate copy(resource);
        pThis->m_hDialog = impl__Detach_CDialogTemplate__QEAAPEAXXZ(&copy);
    }
    pThis->m_sizePage = DialogTemplate(pThis->m_hDialog).Size();
}

// Symbol: ?WindowProc@COlePropertyPage@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_COlePropertyPage__MEAA_JI_K_J_Z(
    COlePropertyPage* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam) {
    const CmdTargetModuleScope state(pThis->m_pModuleState);
    return pThis->CWnd::WindowProc(message, wParam, lParam);
}

//=============================================================================
// IPropertyPage2
//=============================================================================
HRESULT COlePropertyPage::XPropertyPage::QueryInterface(REFIID iid, void** object) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Owner(this), &iid, object);
}
ULONG COlePropertyPage::XPropertyPage::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Owner(this));
}
ULONG COlePropertyPage::XPropertyPage::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Owner(this));
}

HRESULT COlePropertyPage::XPropertyPage::SetPageSite(IPropertyPageSite* site) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (page->m_pPageSite) std::exchange(page->m_pPageSite, nullptr)->Release();
    page->m_pPageSite = site;
    if (site) {
        site->AddRef();
        page->OnSetPageSite();
    }
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::Activate(HWND parent, LPCRECT rect, BOOL /*modal*/) {
    if (!rect) return E_POINTER;
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (page->m_hWnd) page->DestroyWindow();
    CWnd* const owner = CWnd::FromHandle(parent);
    const BOOL created = page->m_hDialog ? page->CreateIndirect(page->m_hDialog, owner)
                                         : page->Create(MAKEINTRESOURCEW(page->m_idDlg), owner);
    if (!created) return E_FAIL;

    page->MoveWindow(rect->left, rect->top, rect->right - rect->left, rect->bottom - rect->top);
    page->m_bInitializing = TRUE;
    const BOOL shown = page->UpdateData(FALSE);
    if (shown) {
        FindControls(page);
        page->SetModifiedFlag(FALSE);
    }
    page->m_bInitializing = FALSE;
    return shown ? S_OK : E_FAIL;
}

HRESULT COlePropertyPage::XPropertyPage::Deactivate() {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (page->m_hWnd) page->DestroyWindow();
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::GetPageInfo(PROPPAGEINFO* info) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (!info) AfxThrowInvalidArgException();
    info->pszTitle = CopyForCaller(page->m_strPageName);
    info->size = page->m_sizePage;
    info->pszDocString = CopyForCaller(page->m_strDocString);
    info->pszHelpFile = CopyForCaller(page->m_strHelpFile);
    info->dwHelpContext = page->m_dwHelpContext;
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::SetObjects(ULONG count, IUnknown** objects) {
    if (count && !objects) return E_POINTER;
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    impl__CleanupObjectArray_COlePropertyPage__IEAAXXZ(page);
    page->m_nObjects = 0;
    if (count) {
        page->m_ppDisp = new IDispatch*[count]{};
        page->m_pAdvisors = new DWORD[count]{};
        for (ULONG i = 0; i < count; ++i) {
            IDispatch* object = nullptr;
            const HRESULT result = objects[i] ? objects[i]->QueryInterface(IID_IDispatch, reinterpret_cast<void**>(&object)) : E_POINTER;
            if (FAILED(result)) return result;
            page->m_ppDisp[i] = object;
            page->m_nObjects = i + 1;
            // An object without this connection does not report changes, but it has properties.
            impl__AfxConnectionAdvise__YAHPEAUIUnknown__AEBU_GUID__0HPEAK_Z(
                object, &IID_IPropertyNotifySink, &page->m_xPropNotifySink, FALSE, &page->m_pAdvisors[i]);
        }
    }
    page->OnObjectsChanged();
    if (count && page->m_hWnd) {
        ClearStatus(page);
        page->UpdateData(FALSE);
        page->SetModifiedFlag(FALSE);
    }
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::Show(UINT command) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (!page->m_hWnd) return S_OK;
    page->ShowWindow(command);
    if (command == SW_SHOWNORMAL) page->SetFocus();
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::Move(LPCRECT rect) {
    if (!rect) return E_POINTER;
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (page->m_hWnd) page->MoveWindow(rect->left, rect->top, rect->right - rect->left, rect->bottom - rect->top);
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::IsPageDirty() {
    return Owner(this)->m_bDirty ? S_OK : S_FALSE;
}

HRESULT COlePropertyPage::XPropertyPage::Apply() {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (!page->m_bDirty) return S_OK;
    if (!page->UpdateData(TRUE)) return E_FAIL;
    page->m_bDirty = FALSE;
    if (page->m_bPropsChanged) ShowProperties(page);     // an object may have corrected its value
    ClearStatus(page);
    return S_OK;
}

HRESULT COlePropertyPage::XPropertyPage::Help(LPCOLESTR folder) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    return page->OnHelp(folder) ? S_OK : S_FALSE;
}

HRESULT COlePropertyPage::XPropertyPage::TranslateAccelerator(MSG* message) {
    if (!message) return E_POINTER;
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (page->m_hWnd && message->message == WM_KEYDOWN && message->wParam == VK_TAB && ::GetKeyState(VK_CONTROL) >= 0) {
        // TAB goes through the controls of the page and of the frame.
        const bool backwards = ::GetKeyState(VK_SHIFT) < 0;
        const HWND focus = ::GetFocus(), entry = EntryControl(page, backwards);
        if (!focus || !::IsChild(page->m_hWnd, focus)) {
            page->SendMessage(WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(entry), TRUE);
            return S_OK;
        }
        if (::GetNextDlgTabItem(page->m_hWnd, focus, backwards) == entry && page->m_pPageSite &&
            page->m_pPageSite->TranslateAccelerator(message) == S_OK)
            return S_OK;
    }
    return page->PreTranslateMessage(message) ? S_OK : S_FALSE;
}

HRESULT COlePropertyPage::XPropertyPage::EditProperty(DISPID dispid) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    return page->OnEditProperty(dispid) ? S_OK : E_NOTIMPL;
}

//=============================================================================
// IPropertyNotifySink
//=============================================================================
HRESULT COlePropertyPage::XPropNotifySink::QueryInterface(REFIID iid, void** object) {
    if (!object) return E_POINTER;
    *object = iid == IID_IUnknown || iid == IID_IPropertyNotifySink ? this : nullptr;
    return *object ? S_OK : E_NOINTERFACE;
}
// The page ends the connections before it goes, therefore they do not count.
ULONG COlePropertyPage::XPropNotifySink::AddRef() { return 1; }
ULONG COlePropertyPage::XPropNotifySink::Release() { return 0; }

HRESULT COlePropertyPage::XPropNotifySink::OnChanged(DISPID /*dispid*/) {
    COlePropertyPage* page = Owner(this);
    const CmdTargetModuleScope state(page->m_pModuleState);
    if (!page->m_hWnd || IsExchangingData(page)) page->m_bPropsChanged = TRUE;
    else ShowProperties(page);
    return S_OK;
}
HRESULT COlePropertyPage::XPropNotifySink::OnRequestEdit(DISPID /*dispid*/) {
    return S_OK;
}

//=============================================================================
// The exported functions of the interfaces
//=============================================================================
namespace {
COlePropertyPage::XPropertyPage* PagePart(void* part) { return static_cast<COlePropertyPage::XPropertyPage*>(part); }
COlePropertyPage::XPropNotifySink* SinkPart(void* part) { return static_cast<COlePropertyPage::XPropNotifySink*>(part); }
}

// Symbol: ?Activate@XPropertyPage@COlePropertyPage@@UEAAJPEAUHWND__@@PEBUtagRECT@@H@Z
extern "C" long MS_ABI impl__Activate_XPropertyPage_COlePropertyPage__UEAAJPEAUHWND____PEBUtagRECT__H_Z(
    void* pThis, HWND hWndParent, const RECT* prc, int bModal) {
    return PagePart(pThis)->XPropertyPage::Activate(hWndParent, prc, bModal);
}

// Symbol: ?Apply@XPropertyPage@COlePropertyPage@@UEAAJXZ
extern "C" long MS_ABI impl__Apply_XPropertyPage_COlePropertyPage__UEAAJXZ(void* pThis) {
    return PagePart(pThis)->XPropertyPage::Apply();
}

// Symbol: ?Deactivate@XPropertyPage@COlePropertyPage@@UEAAJXZ
extern "C" long MS_ABI impl__Deactivate_XPropertyPage_COlePropertyPage__UEAAJXZ(void* pThis) {
    return PagePart(pThis)->XPropertyPage::Deactivate();
}

// Symbol: ?EditProperty@XPropertyPage@COlePropertyPage@@UEAAJJ@Z
extern "C" long MS_ABI impl__EditProperty_XPropertyPage_COlePropertyPage__UEAAJJ_Z(
    void* pThis, long dispid) {
    return PagePart(pThis)->XPropertyPage::EditProperty(dispid);
}

// Symbol: ?GetPageInfo@XPropertyPage@COlePropertyPage@@UEAAJPEAUtagPROPPAGEINFO@@@Z
extern "C" long MS_ABI impl__GetPageInfo_XPropertyPage_COlePropertyPage__UEAAJPEAUtagPROPPAGEINFO___Z(
    void* pThis, void* pPageInfoRaw) {
    return PagePart(pThis)->XPropertyPage::GetPageInfo(static_cast<PROPPAGEINFO*>(pPageInfoRaw));
}

// Symbol: ?Help@XPropertyPage@COlePropertyPage@@UEAAJPEB_W@Z
extern "C" long MS_ABI impl__Help_XPropertyPage_COlePropertyPage__UEAAJPEB_W_Z(
    void* pThis, const wchar_t* pszHelpDir) {
    return PagePart(pThis)->XPropertyPage::Help(pszHelpDir);
}

// Symbol: ?IsPageDirty@XPropertyPage@COlePropertyPage@@UEAAJXZ
extern "C" long MS_ABI impl__IsPageDirty_XPropertyPage_COlePropertyPage__UEAAJXZ(void* pThis) {
    return PagePart(pThis)->XPropertyPage::IsPageDirty();
}

// Symbol: ?Move@XPropertyPage@COlePropertyPage@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__Move_XPropertyPage_COlePropertyPage__UEAAJPEBUtagRECT___Z(
    void* pThis, const RECT* prc) {
    return PagePart(pThis)->XPropertyPage::Move(prc);
}

// Symbol: ?OnChanged@XPropNotifySink@COlePropertyPage@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnChanged_XPropNotifySink_COlePropertyPage__UEAAJJ_Z(
    void* pThis, long dispid) {
    return SinkPart(pThis)->XPropNotifySink::OnChanged(dispid);
}

// Symbol: ?OnRequestEdit@XPropNotifySink@COlePropertyPage@@UEAAJJ@Z
extern "C" long MS_ABI impl__OnRequestEdit_XPropNotifySink_COlePropertyPage__UEAAJJ_Z(
    void* pThis, long dispid) {
    return SinkPart(pThis)->XPropNotifySink::OnRequestEdit(dispid);
}

// Symbol: ?SetObjects@XPropertyPage@COlePropertyPage@@UEAAJKPEAPEAUIUnknown@@@Z
extern "C" long MS_ABI impl__SetObjects_XPropertyPage_COlePropertyPage__UEAAJKPEAPEAUIUnknown___Z(
    void* pThis, unsigned long nObjects, void** ppUnk) {
    return PagePart(pThis)->XPropertyPage::SetObjects(nObjects, reinterpret_cast<IUnknown**>(ppUnk));
}

// Symbol: ?SetPageSite@XPropertyPage@COlePropertyPage@@UEAAJPEAUIPropertyPageSite@@@Z
extern "C" long MS_ABI impl__SetPageSite_XPropertyPage_COlePropertyPage__UEAAJPEAUIPropertyPageSite___Z(
    void* pThis, void* pPageSiteRaw) {
    return PagePart(pThis)->XPropertyPage::SetPageSite(static_cast<IPropertyPageSite*>(pPageSiteRaw));
}

// Symbol: ?Show@XPropertyPage@COlePropertyPage@@UEAAJI@Z
extern "C" long MS_ABI impl__Show_XPropertyPage_COlePropertyPage__UEAAJI_Z(
    void* pThis, unsigned int nCmdShow) {
    return PagePart(pThis)->XPropertyPage::Show(nCmdShow);
}

// Symbol: ?TranslateAcceleratorW@XPropertyPage@COlePropertyPage@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XPropertyPage_COlePropertyPage__UEAAJPEAUtagMSG___Z(
    void* pThis, void* pMsgRaw) {
    return PagePart(pThis)->XPropertyPage::TranslateAccelerator(static_cast<MSG*>(pMsgRaw));
}
