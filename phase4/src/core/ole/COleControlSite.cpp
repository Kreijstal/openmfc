// COleControlSite: the site of one ActiveX control and the interfaces it offers to it.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CControlCreationInfoSupport.h"
#include "detail/OleSiteParts.h"
#include "detail/OleDataBinding.h"
#include "detail/OleSitePersistence.h"
#include "detail/InterfaceMapsSupport.h"
#include <oledb.h>

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <initializer_list>
#include <new>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

#define ASSERT_CONTROLSITE_OFFSET(member, offset) \
    static_assert(offsetof(COleControlSite, member) == (offset), "COleControlSite::" #member)
static_assert(sizeof(COleControlSite) == 0x180);
ASSERT_CONTROLSITE_OFFSET(m_pCtrlCont, 0x40);
ASSERT_CONTROLSITE_OFFSET(m_hWnd, 0x48);
ASSERT_CONTROLSITE_OFFSET(m_pWndCtrl, 0x50);
ASSERT_CONTROLSITE_OFFSET(m_nID, 0x58);
ASSERT_CONTROLSITE_OFFSET(m_rect, 0x5c);
ASSERT_CONTROLSITE_OFFSET(m_iidEvents, 0x6c);
ASSERT_CONTROLSITE_OFFSET(m_pObject, 0x80);
ASSERT_CONTROLSITE_OFFSET(m_pInPlaceObject, 0x88);
ASSERT_CONTROLSITE_OFFSET(m_pActiveObject, 0x90);
ASSERT_CONTROLSITE_OFFSET(m_pWindowlessObject, 0x98);
ASSERT_CONTROLSITE_OFFSET(m_dwEventSink, 0xa0);
ASSERT_CONTROLSITE_OFFSET(m_dwPropNotifySink, 0xa4);
ASSERT_CONTROLSITE_OFFSET(m_dwStyleMask, 0xa8);
ASSERT_CONTROLSITE_OFFSET(m_dwStyle, 0xac);
ASSERT_CONTROLSITE_OFFSET(m_dwMiscStatus, 0xb0);
ASSERT_CONTROLSITE_OFFSET(m_bIsWindowless, 0xb4);
ASSERT_CONTROLSITE_OFFSET(m_ctlInfo, 0xb8);
ASSERT_CONTROLSITE_OFFSET(m_bIgnoreNotify, 0xd0);
ASSERT_CONTROLSITE_OFFSET(m_dwNotifyDBEvents, 0xd4);
ASSERT_CONTROLSITE_OFFSET(m_pDataSourceControl, 0xd8);
ASSERT_CONTROLSITE_OFFSET(m_pBindings, 0xe0);
ASSERT_CONTROLSITE_OFFSET(m_pDSCSite, 0xe8);
ASSERT_CONTROLSITE_OFFSET(m_defdispid, 0xf0);
ASSERT_CONTROLSITE_OFFSET(m_dwType, 0xf4);
ASSERT_CONTROLSITE_OFFSET(m_strDataField, 0xf8);
ASSERT_CONTROLSITE_OFFSET(m_bIsDirty, 0x100);
ASSERT_CONTROLSITE_OFFSET(m_varResult, 0x108);
ASSERT_CONTROLSITE_OFFSET(m_lpDispatch, 0x120);
ASSERT_CONTROLSITE_OFFSET(m_pDC, 0x130);
ASSERT_CONTROLSITE_OFFSET(m_xOleClientSiteVftable, 0x138);
ASSERT_CONTROLSITE_OFFSET(m_xOleIPSiteVftable, 0x140);
ASSERT_CONTROLSITE_OFFSET(m_xOleControlSiteVftable, 0x148);
ASSERT_CONTROLSITE_OFFSET(m_xAmbientPropsVftable, 0x150);
ASSERT_CONTROLSITE_OFFSET(m_xPropertyNotifySinkVftable, 0x158);
ASSERT_CONTROLSITE_OFFSET(m_xEventSinkVftable, 0x160);
ASSERT_CONTROLSITE_OFFSET(m_xBoundObjectSiteVftable, 0x168);
ASSERT_CONTROLSITE_OFFSET(m_xNotifyDBEventsVftable, 0x170);
ASSERT_CONTROLSITE_OFFSET(m_xRowsetNotifyVftable, 0x178);
#undef ASSERT_CONTROLSITE_OFFSET

extern "C" void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
    void*, AFX_MODULE_STATE*);
extern "C" void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void*);
extern "C" DWORD MS_ABI impl__ConnectSink_COleControlSite__IEAAKAEBU_GUID__PEAUIUnknown___Z(
    COleControlSite*, const GUID*, IUnknown*);
extern "C" void MS_ABI impl__DisconnectSink_COleControlSite__IEAAXAEBU_GUID__K_Z(
    COleControlSite*, const GUID*, DWORD);
extern "C" int MS_ABI impl__GetEventIID_COleControlSite__QEAAHPEAU_GUID___Z(COleControlSite*, GUID*);
extern "C" void MS_ABI impl__GetControlInfo_COleControlSite__IEAAXXZ(COleControlSite*);
extern "C" int MS_ABI impl__SetExtent_COleControlSite__IEAAHXZ(COleControlSite*);
extern "C" void MS_ABI impl__AttachWindow_COleControlSite__QEAAXXZ(COleControlSite*);
extern "C" void MS_ABI impl__DetachWindow_COleControlSite__QEAAXXZ(COleControlSite*);
extern "C" int MS_ABI impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(void*, void*);
extern "C" long MS_ABI impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
    void*, unsigned long, unsigned long, void*, int);
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);   // core/gdi/CDC.cpp

namespace {

namespace storage = openmfc::detail::storage;
constexpr VARTYPE ForcePutRef = 0x8000;      // VT_MFCFORCEPUTREF
constexpr BYTE ByReference = 0x40;           // VT_MFCBYREF
constexpr DWORD DefaultButtonStyle = BS_DEFPUSHBUTTON;

class SiteModuleStateGuard {
public:
    explicit SiteModuleStateGuard(AFX_MODULE_STATE* state) {
        impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(storage_, state);
    }
    ~SiteModuleStateGuard() {
        impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(storage_);
    }
    SiteModuleStateGuard(const SiteModuleStateGuard&) = delete;
    SiteModuleStateGuard& operator=(const SiteModuleStateGuard&) = delete;

private:
    void* storage_[2]{};
};

// The interfaces are members of the site, so a part finds its site by its own offset.
#define SITE_PART(part) offsetof(COleControlSite, m_x##part##Vftable)
COleControlSite* SiteFromPart(void* part, size_t offset) {
    return reinterpret_cast<COleControlSite*>(static_cast<char*>(part) - offset);
}

IOleObject* RequireObject(const COleControlSite* site) {
    if (!site || !site->m_pObject) AfxThrowInvalidArgException();
    return site->m_pObject;
}

SIZE ScreenDpi() {
    HDC screen = ::GetDC(nullptr);
    if (!screen) return {USER_DEFAULT_SCREEN_DPI, USER_DEFAULT_SCREEN_DPI};
    SIZE dpi{::GetDeviceCaps(screen, LOGPIXELSX), ::GetDeviceCaps(screen, LOGPIXELSY)};
    ::ReleaseDC(nullptr, screen);
    return dpi;
}
constexpr int HimetricPerInch = 2540;
SIZE PixelsToHimetric(SIZE size) {
    const SIZE dpi = ScreenDpi();
    return {::MulDiv(size.cx, HimetricPerInch, dpi.cx), ::MulDiv(size.cy, HimetricPerInch, dpi.cy)};
}
SIZE HimetricToPixels(SIZE size) {
    const SIZE dpi = ScreenDpi();
    return {::MulDiv(size.cx, dpi.cx, HimetricPerInch), ::MulDiv(size.cy, dpi.cy, HimetricPerInch)};
}

// ---- Properties and methods of the control ----

// The arguments of one IDispatch::Invoke, last one first. Strings are copies,
// objects and variants stay property of the caller.
class DispatchArguments {
public:
    DispatchArguments(const BYTE* types, va_list list) {
        for (; types && *types; ++types) {
            values_.push_back(Read(*types, list));
            if (*types == VT_BSTR) strings_.push_back(values_.back().bstrVal);
        }
        std::reverse(values_.begin(), values_.end());
    }
    ~DispatchArguments() {
        for (BSTR text : strings_) ::SysFreeString(text);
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
        if (type & ByReference) {
            value.vt = static_cast<VARTYPE>((type & ~ByReference) | VT_BYREF);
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

// Calls that ask the control for something it need not support.
template<class Call> BOOL Succeeds(Call call) {
    try {
        call();
        return TRUE;
    } catch (CException* error) {
        error->Delete();
        return FALSE;
    }
}
BOOL TryGetProperty(const COleControlSite* site, DISPID id, VARTYPE type, void* value) {
    return Succeeds([=] { site->GetProperty(id, type, value); });
}
BOOL TrySetPropertyV(COleControlSite* site, DISPID id, VARTYPE type, va_list list) {
    return Succeeds([=] { site->SetPropertyV(id, type, list); });
}

BOOL ModifyWindowStyle(HWND window, int index, DWORD remove, DWORD add, UINT flags) {
    const DWORD old = static_cast<DWORD>(::GetWindowLongW(window, index));
    const DWORD style = (old & ~remove) | add;
    if (style == old) return FALSE;
    ::SetWindowLongW(window, index, static_cast<LONG>(style));
    if (flags)
        ::SetWindowPos(window, nullptr, 0, 0, 0, 0,
                       SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | flags);
    return TRUE;
}

// Returns the window that had the focus before.
CWnd* ActivateSite(COleControlSite* site, MSG* message) {
    if ((site->m_dwMiscStatus & OLEMISC_NOUIACTIVATE) && !site->m_bIsWindowless)
        return CWnd::FromHandle(::SetFocus(site->m_hWnd));
    CWnd* old = CWnd::FromHandle(::GetFocus());
    if (!(site->m_dwMiscStatus & OLEMISC_INVISIBLEATRUNTIME) &&
        SUCCEEDED(site->DoVerb(OLEIVERB_UIACTIVATE, message)) && site->m_pCtrlCont)
        site->m_pCtrlCont->m_pSiteFocus = site;
    return old;
}

// ---- Events ----

constexpr int EventNotification = -2;   // CN_EVENT

struct SiteEvent {   // AFX_EVENT of afxpriv2.h
    enum Kind { Event, PropertyRequest, PropertyChanged, DataSourceNotify };

    explicit SiteEvent(Kind kind, DISPID id = DISPID_UNKNOWN) : m_eventKind(kind), m_dispid(id) {}

    int m_eventKind;
    DISPID m_dispid;
    DISPPARAMS* m_pDispParams = nullptr;
    EXCEPINFO* m_pExcepInfo = nullptr;
    UINT* m_puArgError = nullptr;
    BOOL m_bPropChanged = FALSE;
    HRESULT m_hResult = S_OK;
    int m_nDSCState = 0;
    int m_nDSCReason = 0;
};
static_assert(sizeof(SiteEvent) == 0x30);

HRESULT Send(COleControlSite* site, SiteEvent& event) {
    impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(site, &event);
    return event.m_hResult;
}

// DSCSTATE and DSCREASON of afxwin.h
enum DataState { NoState, OkToDo, Cancelled, SyncBefore, AboutToDo, FailedToDo, SyncAfter, DidEvent };
enum DataReason { NoReason, Close, Commit, Delete, Edit, Insert, Modify, Move };

HRESULT SendDataEvent(COleControlSite* site, int state, DataReason reason) {
    SiteEvent event(SiteEvent::DataSourceNotify);
    event.m_nDSCState = state;
    event.m_nDSCReason = reason;
    return Send(site, event);
}

// INotifyDBEvents of ocdb.h
namespace legacy {
struct Reason {   // DBNOTIFYREASON
    DWORD what;
    VARIANT arguments[2];
};
enum Event : DWORD { RowChanged = 1, RowDataChanged = 2, MetadataChanged = 128 };
enum What : DWORD {
    Deleted = 1, Inserted = 2, Modified = 3, Moved = 6, Find = 7, NewIndex = 8, RowFixup = 9, Recalc = 10,
    Refresh = 11, NewParameters = 12, QuerySpecChanged = 15, Seek = 16, SetRangeChanged = 19, AddNew = 20,
    MovePercent = 21, Rollback = 23, Committed = 24, Closed = 25, SetColumn = 30, Edited = 31
};

DataReason Translate(DWORD what) {
    switch (what) {
    case Closed:
        return Close;
    case Committed:
        return Commit;
    case Deleted:
        return Delete;
    case Edited:
        return Edit;
    case Inserted: case AddNew:
        return Insert;
    case Modified: case RowFixup: case Recalc: case Rollback:
        return Modify;
    case Moved: case Find: case NewIndex: case Refresh: case NewParameters: case QuerySpecChanged:
    case Seek: case SetRangeChanged: case MovePercent:
        return Move;
    default:
        return NoReason;
    }
}

bool IsOneOf(DWORD count, const void* reasons, std::initializer_list<DWORD> list) {
    if (!count || !reasons) return false;
    const DWORD what = static_cast<const Reason*>(reasons)->what;
    return std::find(list.begin(), list.end(), what) != list.end();
}
}

DataState StateOfPhase(DBEVENTPHASE phase) {
    switch (phase) {
    case DBEVENTPHASE_OKTODO:
        return OkToDo;
    case DBEVENTPHASE_ABOUTTODO:
        return AboutToDo;
    case DBEVENTPHASE_SYNCHAFTER:
        return SyncAfter;
    case DBEVENTPHASE_FAILEDTODO:
        return FailedToDo;
    case DBEVENTPHASE_DIDEVENT:
        return DidEvent;
    default:
        return NoState;
    }
}

// ---- Data binding ----

void UnbindDefault(COleControlSite* site) {
    auto* old = site->m_pDSCSite;
    site->m_pDSCSite = nullptr;
    // DLGINIT temporarily stores the source control ID in this union.
    if (reinterpret_cast<UINT_PTR>(old) <= MAXWORD || !old->m_pDataSourceControl) return;
    auto* source = old->m_pDataSourceControl;
    source->BindProp(site, FALSE);
    source->BindColumns();
}

void RemoveBinding(CDataBoundProperty*& link) {
    auto* node = link;
    link = node->m_pNext;
    auto* site = node->m_pDSCSite;
    if (site && site->m_pDataSourceControl) site->m_pDataSourceControl->BindProp(node, FALSE);
    delete node;
}

}  // namespace

namespace openmfc { namespace detail { namespace olecore {
COleControlSite* GetOccContainerCaptureSite(const COleControlContainer* pCont) {
    return pCont ? pCont->m_pSiteCapture : nullptr;
}
void SetOccContainerCaptureSite(COleControlContainer* pCont, COleControlSite* pSite) {
    if (pCont) pCont->m_pSiteCapture = pSite;
}
int GetOccContainerWindowlessCount(const COleControlContainer* pCont) {
    return pCont ? pCont->m_nWindowlessControls : 0;
}
void AdjustOccContainerWindowlessCount(COleControlContainer* pCont, int delta) {
    if (pCont) pCont->m_nWindowlessControls += delta;
}
} } }

// Symbol: ??0COleControlSite@@QEAA@PEAVCOleControlContainer@@@Z
namespace { void InitializeOleControlSiteInterfaces(COleControlSite* self); }

extern "C" COleControlSite* MS_ABI impl___0COleControlSite__QEAA_PEAVCOleControlContainer___Z(
    COleControlSite* pThis, COleControlContainer* pCtrlCont) {
    return pThis ? ::new(pThis) COleControlSite(pCtrlCont) : nullptr;
}
COleControlSite::COleControlSite(COleControlContainer* pCtrlCont)
    : m_pCtrlCont(pCtrlCont), m_nID(static_cast<UINT>(-1)), m_defdispid(DISPID_VALUE) {
    InitializeOleControlSiteInterfaces(this);
    m_ctlInfo.cb = sizeof(m_ctlInfo);
}
namespace {

void ReleaseControl(COleControlSite* site) {
    UnbindDefault(site);
    while (site->m_pBindings) RemoveBinding(site->m_pBindings);
    delete site->m_pDataSourceControl;
    site->m_pDataSourceControl = nullptr;
    auto disconnect = [site](REFIID id, DWORD& cookie) {
        DWORD old = cookie;
        cookie = 0;
        if (old) impl__DisconnectSink_COleControlSite__IEAAXAEBU_GUID__K_Z(site, &id, old);
    };
    disconnect(site->m_iidEvents, site->m_dwEventSink);
    disconnect(IID_IPropertyNotifySink, site->m_dwPropNotifySink);
    disconnect(NotifyDBEventsId, site->m_dwNotifyDBEvents);

    if (site->m_pActiveObject) {
        auto* active = site->m_pActiveObject;
        site->m_pActiveObject = nullptr;
        active->Release();
    }
    if (site->m_pCtrlCont) {
        if (site->m_pCtrlCont->m_pSiteUIActive == site) site->m_pCtrlCont->OnUIDeactivate(site);
        if (site->m_pCtrlCont->m_pSiteFocus == site) site->m_pCtrlCont->m_pSiteFocus = nullptr;
        if (site->m_pCtrlCont->m_pSiteCapture == site) site->m_pCtrlCont->m_pSiteCapture = nullptr;
    }
    site->m_bInPlaceActive = FALSE;
    if (site->m_pInPlaceObject) site->m_pInPlaceObject->InPlaceDeactivate();
    impl__DetachWindow_COleControlSite__QEAAXXZ(site);
    if (site->m_pWndCtrl && site->m_pWndCtrl->m_pCtrlSite == site)
        site->m_pWndCtrl->m_pCtrlSite = nullptr;
    site->m_pWndCtrl = nullptr;
    if (site->m_bIsWindowless) {
        AdjustOccContainerWindowlessCount(site->m_pCtrlCont, -1);
        site->m_bIsWindowless = FALSE;
    }
    if (site->m_pWindowlessObject) {
        site->m_pWindowlessObject->Release();
        site->m_pWindowlessObject = nullptr;
    }
    if (site->m_pInPlaceObject) {
        site->m_pInPlaceObject->Release();
        site->m_pInPlaceObject = nullptr;
    }
    if (site->m_lpDispatch && site->m_bAutoRelease) site->m_lpDispatch->Release();
    site->m_lpDispatch = nullptr;
    if (site->m_pObject) {
        auto* object = site->m_pObject;
        site->m_pObject = nullptr;
        object->SetClientSite(nullptr);
        object->Close(OLECLOSE_NOSAVE);
        object->Release();
    }
}

} // namespace

COleControlSite::~COleControlSite() {
    ReleaseControl(this);
    ::VariantClear(&m_varResult);
}
HRESULT COleControlSite::CreateControl(CWnd* pWndCtrl, REFCLSID clsid, const wchar_t* lpszWindowName,
                                     DWORD dwStyle, const RECT& rect, UINT nID, CFile* pPersist,
                                     BOOL bStorage, BSTR bstrLicKey) {
    const POINT point{rect.left, rect.top};
    const SIZE size{rect.right - rect.left, rect.bottom - rect.top};
    return CreateControl(pWndCtrl, clsid, lpszWindowName, dwStyle, &point, &size, nID,
                         pPersist, bStorage, bstrLicKey);
}
BOOL COleControlSite::CreateControl(CWnd* pWndCtrl, const wchar_t* lpszProgID,
                                     DWORD dwStyle, const RECT& rect, UINT nID) {
    if (!lpszProgID) return FALSE;
    CLSID clsid;
    HRESULT hr = CLSIDFromProgID(lpszProgID, &clsid);
    if (FAILED(hr)) return FALSE;
    return SUCCEEDED(CreateControl(pWndCtrl, clsid, L"", dwStyle, rect, nID));
}
BOOL COleControlSite::DestroyControl() {
    if (m_pObject) Succeeds([this] { ShowWindow(SW_HIDE); });
    if (!m_pCtrlCont || !m_pCtrlCont->DeleteSite(this)) delete this;
    return TRUE;
}
void COleControlSite::Activate(BOOL bActivate) {
    if (!bActivate) {
        Deactivate();
        return;
    }
    if (!m_bInPlaceActive && SUCCEEDED(DoVerb(OLEIVERB_INPLACEACTIVATE))) {
        m_bInPlaceActive = TRUE;
        if (m_pInPlaceObject) {
            if (!m_bIsWindowless) m_pInPlaceObject->GetWindow(&m_hWnd);
            m_pInPlaceObject->SetObjectRects(&m_rect, &m_rect);
        }
    }
}
void COleControlSite::Deactivate() {
    if (m_bInPlaceActive && m_lpInPlaceObject) {
        m_lpInPlaceObject->InPlaceDeactivate();
    }
    m_bInPlaceActive = FALSE;
}
BOOL COleControlSite::IsInPlaceActive() const {
    return m_bInPlaceActive;
}
void COleControlSite::SetProperty(DISPID dwDispID, VARTYPE vtProp, ...) {
    va_list args;
    va_start(args, vtProp);
    SetPropertyV(dwDispID, vtProp, args);
    va_end(args);
}
BOOL COleControlSite::SafeSetProperty(DISPID id, VARTYPE type, ...) {
    va_list args;
    va_start(args, type);
    const BOOL done = TrySetPropertyV(this, id, type, args);
    va_end(args);
    return done;
}
void COleControlSite::GetProperty(DISPID id, VARTYPE type, void* value) const {
    const_cast<COleControlSite*>(this)->InvokeHelper(id, DISPATCH_PROPERTYGET, type, value, nullptr);
}
void COleControlSite::InvokeHelper(DISPID id, WORD flags, VARTYPE type,
                                   void* value, const BYTE* info, ...) {
    va_list args;
    va_start(args, info);
    InvokeHelperV(id, flags, type, value, info, args);
    va_end(args);
}
void COleControlSite::InvokeHelperV(DISPID id, WORD flags, VARTYPE type,
                                    void* value, const BYTE* info, va_list args) {
    if (!m_lpDispatch && m_pObject) m_pObject->QueryInterface(IID_PPV_ARGS(&m_lpDispatch));
    if (!m_lpDispatch) return;   // a control without properties ignores them

    DispatchArguments arguments(info, args);
    DISPPARAMS params{arguments.Data(), nullptr, arguments.Count(), 0};
    DISPID put = DISPID_PROPERTYPUT;
    if (flags & (DISPATCH_PROPERTYPUT | DISPATCH_PROPERTYPUTREF)) {
        params.rgdispidNamedArgs = &put;
        params.cNamedArgs = 1;
    }
    ResultVariant result;
    EXCEPINFO error{};
    UINT badArgument = 0;
    HRESULT hr = m_lpDispatch->Invoke(id, IID_NULL, 0, flags, &params,
                                      type == VT_EMPTY ? nullptr : &result, &error, &badArgument);
    if (FAILED(hr)) ThrowDispatchError(hr, error);
    if (type != VT_EMPTY && value) StoreResult(result, type, value);
}
BOOL COleControlSite::GetAmbientProperty(DISPID dwDispid, VARTYPE vtProp, void* pvProp) {
    if (!pvProp) {
        return FALSE;
    }

    VARIANT value{};
    if (m_pCtrlCont && m_pCtrlCont->GetAmbientProp(this, dwDispid, &value)) {
        const HRESULT result = CopyDispatchResult(vtProp, pvProp, &value);
        ::VariantClear(&value);
        return SUCCEEDED(result);
    }

    switch (dwDispid) {
    case DISPID_AMBIENT_USERMODE:
        if (vtProp == VT_BOOL) {
            *static_cast<VARIANT_BOOL*>(pvProp) = VARIANT_TRUE;
            return TRUE;
        }
        break;
    case DISPID_AMBIENT_BACKCOLOR:
        if (vtProp == VT_COLOR || vtProp == VT_I4) {
            *static_cast<long*>(pvProp) = static_cast<long>(GetSysColor(COLOR_WINDOW));
            return TRUE;
        }
        break;
    case DISPID_AMBIENT_FORECOLOR:
        if (vtProp == VT_COLOR || vtProp == VT_I4) {
            *static_cast<long*>(pvProp) = static_cast<long>(GetSysColor(COLOR_WINDOWTEXT));
            return TRUE;
        }
        break;
    default:
        break;
    }

    return FALSE;
}
long COleControlSite::GetWindow(HWND__** phWnd) {
    if (!phWnd) return E_POINTER;
    *phWnd = GetSiteParentWindow(this);
    return *phWnd ? S_OK : E_FAIL;
}
CWnd* COleControlSite::GetWindow() const {
    return CWnd::FromHandle(m_hWnd);
}
long COleControlSite::GetContainer(IOleContainer** ppContainer) {
    if (!ppContainer) return E_POINTER;
    *ppContainer = nullptr;
    if (!m_pCtrlCont) return E_NOINTERFACE;
    auto* container = reinterpret_cast<IOleContainer*>(&m_pCtrlCont->m_xOleContainer);
    container->AddRef();
    *ppContainer = container;
    return S_OK;
}
void COleControlSite::ShowPropertyFrame() {
    if (auto* control = GetControl()) {
        control->ShowPropertyPages();
        return;
    }
    if (!m_lpObject) {
        return;
    }

    ISpecifyPropertyPages* pSPP = nullptr;
    if (FAILED(m_lpObject->QueryInterface(IID_ISpecifyPropertyPages,
                                          reinterpret_cast<void**>(&pSPP))) || !pSPP) {
        return;
    }

    CAUUID pages = {};
    if (SUCCEEDED(pSPP->GetPages(&pages)) && pages.cElems > 0 && pages.pElems) {
        IUnknown* pUnk = nullptr;
        m_lpObject->QueryInterface(IID_IUnknown, reinterpret_cast<void**>(&pUnk));
        HWND hwndOwner = m_hWnd ? m_hWnd : GetSiteParentWindow(this);
        OleCreatePropertyFrame(hwndOwner, 0, 0, nullptr,
                               pUnk ? 1u : 0u, pUnk ? &pUnk : nullptr,
                               pages.cElems, pages.pElems,
                               LOCALE_USER_DEFAULT, 0, nullptr);
        if (pUnk) {
            pUnk->Release();
        }
    }
    CoTaskMemFree(pages.pElems);
    pSPP->Release();
}
BOOL COleControlSite::EnableWindow(BOOL enable) {
    BOOL enabled = TRUE;
    TryGetProperty(this, DISPID_ENABLED, VT_BOOL, &enabled);
    Succeeds([this, enable] { SetProperty(DISPID_ENABLED, VT_BOOL, enable); });
    return !enabled;
}
COleControlContainer* COleControlSite::GetContainer() const {
    return m_pCtrlCont;
}
COleControl* COleControlSite::GetControl() const {
    return m_pWndCtrl && m_pWndCtrl->IsKindOf(COleControl::GetThisClass())
        ? static_cast<COleControl*>(m_pWndCtrl) : nullptr;
}
LPOLEOBJECT COleControlSite::GetOleObject() {
    return m_lpObject;
}
LPOLEINPLACEOBJECT COleControlSite::GetInPlaceObject() {
    return m_lpInPlaceObject;
}
LPDISPATCH COleControlSite::GetDispatch() {
    return m_lpDispatch;
}

extern "C" long MS_ABI impl__CreateControl_COleControlSite__QEAAJPEAVCWnd__AEBVCControlCreationInfo__KPEBUtagPOINT__PEBUtagSIZE__I_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const CControlCreationInfo& creationInfo,
    DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID) {
    const GUID& clsid = reinterpret_cast<const S_Ccontrolcreationinfo&>(creationInfo).m_clsid;
    return pThis->CreateControlCommon(pWndCtrl, clsid, creationInfo, nullptr, dwStyle, ppt, psize, nID,
        nullptr, FALSE, nullptr);
}

extern "C" long MS_ABI impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const GUID& clsid, const wchar_t* lpszWindowName,
    DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID, CFile* pPersist,
    BOOL bStorage, wchar_t* bstrLicKey) {
    S_Ccontrolcreationinfo info{};
    info.m_hk = NullHandle;
    return pThis->CreateControlCommon(pWndCtrl, clsid, reinterpret_cast<const CControlCreationInfo&>(info),
        lpszWindowName, dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey);
}

// Symbol: ?GetProperty@COleControlSite@@UEBAXJGPEAX@Z
extern "C" void MS_ABI impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z(
    COleControlSite* pThis, long dispid, unsigned short vtProp, void* pvProp) {
    pThis->COleControlSite::GetProperty(dispid, vtProp, pvProp);
}

extern "C" void MS_ABI impl__AttachWindow_COleControlSite__QEAAXXZ(COleControlSite* pThis) {
    if (!pThis || !pThis->m_pInPlaceObject || pThis->m_bIsWindowless) return;
    HWND child = nullptr;
    if (FAILED(pThis->m_pInPlaceObject->GetWindow(&child)) || !child) return;
    if (pThis->m_hWnd && pThis->m_hWnd != child)
        impl__DetachWindow_COleControlSite__QEAAXXZ(pThis);
    pThis->m_hWnd = child;
    if (pThis->m_pCtrlCont) pThis->m_pCtrlCont->m_siteMap.SetAt(child, pThis);
    if (pThis->m_pWndCtrl) {
        if (!pThis->m_pWndCtrl->m_hWnd) pThis->m_pWndCtrl->Attach(child);
        pThis->m_pWndCtrl->m_pCtrlSite = pThis;
    }
}

extern "C" void MS_ABI impl__BindDefaultProperty_COleControlSite__UEAAXJGPEB_WPEAVCWnd___Z(
    void* pThis, DISPID dispid, VARTYPE type, LPCWSTR field, CWnd* window) {
    auto* site = static_cast<COleControlSite*>(pThis);
    UnbindDefault(site);
    auto* source = window ? window->m_pCtrlSite : nullptr;
    if (!source) return;
    source->EnableDSC();
    site->m_defdispid = dispid;
    site->m_dwType = type;
    site->m_strDataField = field ? field : L"";
    if (auto* control = source->m_pDataSourceControl) {
        control->BindProp(site, TRUE);
        control->BindColumns();
    }
}

extern "C" void MS_ABI impl__BindProperty_COleControlSite__UEAAXJPEAVCWnd___Z(
    void* pThis, DISPID dispid, CWnd* window) {
    auto* site = static_cast<COleControlSite*>(pThis);
    auto* source = window ? window->m_pCtrlSite : nullptr;
    if (window && !source) return;
    if (source && dispid != DISPID_UNKNOWN) {
        source->EnableDSC();
        auto* node = new CDataBoundProperty(site->m_pBindings, dispid, 0);
        site->m_pBindings = node;
        node->SetClientSite(site);
        node->m_pDSCSite = source;
        if (source->m_pDataSourceControl) source->m_pDataSourceControl->BindProp(node, TRUE);
        return;
    }
    for (auto** link = &site->m_pBindings; *link; link = &(*link)->m_pNext) {
        if ((dispid == DISPID_UNKNOWN || (*link)->m_dispid == dispid) &&
            (!source || (*link)->m_pDSCSite == source)) {
            RemoveBinding(*link);
            return;
        }
    }
}

namespace {
storage::Owner<IConnectionPoint> ConnectionPointOf(COleControlSite* site, REFIID id) {
    IConnectionPoint* point = nullptr;
    if (auto points = storage::Query<IConnectionPointContainer>(site->m_pObject))
        if (FAILED(points->FindConnectionPoint(id, &point))) point = nullptr;
    return storage::Owner<IConnectionPoint>(point);
}
}

// Symbol: ?ConnectSink@COleControlSite@@IEAAKAEBU_GUID@@PEAUIUnknown@@@Z
extern "C" unsigned long MS_ABI impl__ConnectSink_COleControlSite__IEAAKAEBU_GUID__PEAUIUnknown___Z(
    COleControlSite* pThis, const GUID* piid, IUnknown* pUnkSink) {
    DWORD cookie = 0;
    if (auto point = ConnectionPointOf(pThis, *piid))
        if (FAILED(point->Advise(pUnkSink, &cookie))) cookie = 0;
    return cookie;
}

extern "C" long MS_ABI impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const GUID& clsid,
    const CControlCreationInfo& creationInfo, const wchar_t* lpszWindowName,
    DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID, CFile* pPersist,
    BOOL bStorage, wchar_t* bstrLicKey) {
    if (!pThis || !ppt) return E_POINTER;
    const bool managed = reinterpret_cast<const S_Ccontrolcreationinfo&>(creationInfo).m_hk != NullHandle;
    HRESULT hr = !managed ? pThis->CreateOrLoad(clsid, pPersist, bStorage, bstrLicKey)
                           : pThis->CreateOrLoad(creationInfo);
    if (FAILED(hr)) return hr;
    if (!pThis->m_pObject) return E_NOINTERFACE;
    const bool quick = hr == S_FALSE;
    pThis->m_nID = nID;
    pThis->m_pWndCtrl = pWndCtrl;
    if (pWndCtrl) pWndCtrl->m_pCtrlSite = pThis;
    SIZE extent{};
    if (psize) {
        extent = *psize;
    } else {
        pThis->m_pObject->GetExtent(DVASPECT_CONTENT, &extent);
        extent = HimetricToPixels(extent);
    }
    pThis->m_rect = {ppt->x, ppt->y, ppt->x + extent.cx, ppt->y + extent.cy};
    pThis->m_dwStyleMask = WS_TABSTOP | WS_GROUP;
    if (pThis->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON) pThis->m_dwStyleMask |= BS_DEFPUSHBUTTON;
    if (pThis->m_dwMiscStatus & OLEMISC_INVISIBLEATRUNTIME) dwStyle &= ~WS_VISIBLE;
    pThis->m_dwStyle = pThis->m_dwStyleMask & dwStyle;

    auto advise = [pThis](REFIID id, void** part) {
        return impl__ConnectSink_COleControlSite__IEAAKAEBU_GUID__PEAUIUnknown___Z(
            pThis, &id, reinterpret_cast<IUnknown*>(part));
    };
    if (!quick) {
        if (pThis->m_iidEvents != IID_NULL)
            pThis->m_dwEventSink = advise(pThis->m_iidEvents, &pThis->m_xEventSinkVftable);
        pThis->m_dwPropNotifySink = advise(IID_IPropertyNotifySink, &pThis->m_xPropertyNotifySinkVftable);
    }
    pThis->m_dwNotifyDBEvents = advise(NotifyDBEventsId, &pThis->m_xNotifyDBEventsVftable);
    impl__SetExtent_COleControlSite__IEAAHXZ(pThis);
    hr = pThis->m_pObject->QueryInterface(IID_PPV_ARGS(&pThis->m_pInPlaceObject));
    if (SUCCEEDED(hr)) {
        // A hidden control is activated outside of the visible area.
        const RECT actual = pThis->m_rect;
        const bool hidden = !(dwStyle & WS_VISIBLE);
        if (hidden) ::OffsetRect(&pThis->m_rect, -32000, -32000);
        hr = pThis->DoVerb(OLEIVERB_INPLACEACTIVATE);
        if (hidden) {
            if (SUCCEEDED(hr)) pThis->DoVerb(OLEIVERB_HIDE);
            pThis->m_rect = actual;
            if (SUCCEEDED(hr)) pThis->m_pInPlaceObject->SetObjectRects(&actual, &actual);
        }
    }
    if (FAILED(hr)) {
        ReleaseControl(pThis);
        return hr;
    }
    pThis->m_bInPlaceActive = TRUE;
    if (pThis->m_pCtrlCont) pThis->m_pCtrlCont->m_pSiteFocus = pThis;
    impl__GetControlInfo_COleControlSite__IEAAXXZ(pThis);
    impl__AttachWindow_COleControlSite__QEAAXXZ(pThis);
    if (lpszWindowName) pThis->SetWindowTextW(lpszWindowName);
    pThis->ModifyStyle(0, pThis->m_dwStyle | (dwStyle & (WS_DISABLED | WS_BORDER)), 0);
    return hr;
}

extern "C" long MS_ABI impl__CreateOrLoad_COleControlSite__MEAAJAEBU_GUID__PEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, const GUID& clsid, CFile* pPersist, BOOL bStorage,
    wchar_t* bstrLicKey) {
    if (!pThis) return E_POINTER;
    if (!pThis->m_pObject) {
        HRESULT hr = CreateSiteObject(clsid, bstrLicKey, &pThis->m_pObject);
        if (FAILED(hr)) return hr;
    }
    auto* object = pThis->m_pObject;
    if (!object) return E_NOINTERFACE;
    impl__GetEventIID_COleControlSite__QEAAHPEAU_GUID___Z(pThis, &pThis->m_iidEvents);
    const bool quick = pThis->QuickActivate() != FALSE;
    HRESULT hr = S_OK;
    if (!quick) {
        object->GetMiscStatus(DVASPECT_CONTENT, &pThis->m_dwMiscStatus);
        if (pThis->m_dwMiscStatus & OLEMISC_SETCLIENTSITEFIRST)
            hr = object->SetClientSite(ControlClientSite(pThis));
    }
    if (SUCCEEDED(hr)) hr = InitializeSiteObject(object, pPersist, bStorage);
    if (SUCCEEDED(hr) && !quick && !(pThis->m_dwMiscStatus & OLEMISC_SETCLIENTSITEFIRST))
        hr = object->SetClientSite(ControlClientSite(pThis));
    if (FAILED(hr)) {
        ReleaseControl(pThis);
        return hr;
    }
    return quick ? S_FALSE : S_OK;
}

// Symbol: ?CreateOrLoad@COleControlSite@@MEAAJAEBVCControlCreationInfo@@@Z
extern "C" long MS_ABI impl__CreateOrLoad_COleControlSite__MEAAJAEBVCControlCreationInfo___Z(
    COleControlSite* pThis, const CControlCreationInfo& creationInfo) {
    // Managed controls need a site that hosts the .NET runtime.
    return E_UNEXPECTED;
}

extern "C" void MS_ABI impl__DetachWindow_COleControlSite__QEAAXXZ(COleControlSite* pThis) {
    if (!pThis || !pThis->m_hWnd) return;
    HWND child = pThis->m_hWnd;
    pThis->m_hWnd = nullptr;
    if (pThis->m_pCtrlCont && pThis->m_pCtrlCont->m_siteMap.GetValueAt(child) == pThis)
        pThis->m_pCtrlCont->m_siteMap.RemoveKey(child);
    if (pThis->m_pWndCtrl && pThis->m_pWndCtrl->m_hWnd == child) {
        pThis->m_pWndCtrl->Detach();
        pThis->m_pWndCtrl->m_pCtrlSite = pThis;
    }
}

// Symbol: ?DisconnectSink@COleControlSite@@IEAAXAEBU_GUID@@K@Z
extern "C" void MS_ABI impl__DisconnectSink_COleControlSite__IEAAXAEBU_GUID__K_Z(
    COleControlSite* pThis, const GUID* piid, unsigned long dwCookie) {
    if (!dwCookie) return;
    if (auto point = ConnectionPointOf(pThis, *piid)) point->Unadvise(dwCookie);
}

extern "C" long MS_ABI impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(
    COleControlSite* pThis, long nVerb, MSG* lpMsg) {
    IOleObject* object = RequireObject(pThis);
    HWND parent = GetSiteParentWindow(pThis);
    if (!parent) return E_UNEXPECTED;
    return object->DoVerb(nVerb, lpMsg, ControlClientSite(pThis), 0, parent, &pThis->m_rect);
}

extern "C" void MS_ABI impl__EnableDSC_COleControlSite__UEAAXXZ(void* pThis) {
    auto* site = static_cast<COleControlSite*>(pThis);
    if (!site || site->m_pDataSourceControl) return;
    site->m_pDataSourceControl = new CDataSourceControl(site);
    site->m_pDataSourceControl->Initialize();
}

// Symbol: ?FreezeEvents@COleControlSite@@QEAAXH@Z
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bFreeze) {
    if (auto control = storage::Query<IOleControl>(RequireObject(pThis))) control->FreezeEvents(bFreeze);
}

// Symbol: ?GetControlInfo@COleControlSite@@IEAAXXZ
extern "C" void MS_ABI impl__GetControlInfo_COleControlSite__IEAAXXZ(COleControlSite* pThis) {
    pThis->m_ctlInfo = {sizeof(CONTROLINFO)};
    if (auto control = storage::Query<IOleControl>(pThis->m_pObject)) control->GetControlInfo(&pThis->m_ctlInfo);
}

extern "C" long MS_ABI impl__GetCursor_COleControlSite__IEAAJJPEAPEAUIUnknown__PEAPEAX_Z(
    void* pThis, DISPID id, IUnknown** cursor, void** reserved) {
    if (reserved) *reserved = nullptr;
    if (!cursor) return E_POINTER;
    auto* site = static_cast<COleControlSite*>(pThis);
    for (auto* node = site->m_pBindings; node; node = node->GetNext()) {
        if (node->m_dispid == id) {
            *cursor = node->GetCursor();
            break;
        }
    }
    return S_OK;
}

// Symbol: ?GetDefBtnCode@COleControlSite@@QEAAKXZ
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COleControlSite__QEAAKXZ(COleControlSite* pThis) {
    if (!(pThis->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON)) return 0;
    return pThis->m_dwStyle & DefaultButtonStyle ? DLGC_DEFPUSHBUTTON : DLGC_UNDEFPUSHBUTTON;
}

// Symbol: ?GetDlgCtrlID@COleControlSite@@UEBAHXZ
extern "C" int MS_ABI impl__GetDlgCtrlID_COleControlSite__UEBAHXZ(COleControlSite* pThis) {
    return static_cast<int>(pThis->m_nID);
}

namespace {
struct TypeAttributes {
    explicit TypeAttributes(ITypeInfo* type) : type_(type) {
        if (FAILED(type->GetTypeAttr(&value))) value = nullptr;
    }
    ~TypeAttributes() { if (value) type_->ReleaseTypeAttr(value); }
    TypeAttributes(const TypeAttributes&) = delete;
    TypeAttributes& operator=(const TypeAttributes&) = delete;
    TYPEATTR* value = nullptr;
private:
    ITypeInfo* type_;
};

// The interface a coclass marks as [default, source].
BOOL DefaultSourceOf(ITypeInfo* coclass, IID* id) {
    TypeAttributes attributes(coclass);
    if (!attributes.value) return FALSE;
    constexpr int wanted = IMPLTYPEFLAG_FDEFAULT | IMPLTYPEFLAG_FSOURCE;
    for (UINT i = 0; i < attributes.value->cImplTypes; ++i) {
        int flags = 0;
        if (FAILED(coclass->GetImplTypeFlags(i, &flags)) ||
            (flags & (wanted | IMPLTYPEFLAG_FRESTRICTED)) != wanted) continue;
        HREFTYPE reference = 0;
        ITypeInfo* events = nullptr;
        if (FAILED(coclass->GetRefTypeOfImplType(i, &reference)) ||
            FAILED(coclass->GetRefTypeInfo(reference, &events)) || !events) return FALSE;
        storage::Owner<ITypeInfo> owner(events);
        TypeAttributes source(events);
        if (!source.value) return FALSE;
        *id = source.value->guid;
        return TRUE;
    }
    return FALSE;
}
}

// Symbol: ?GetEventIID@COleControlSite@@QEAAHPEAU_GUID@@@Z
extern "C" int MS_ABI impl__GetEventIID_COleControlSite__QEAAHPEAU_GUID___Z(
    COleControlSite* pThis, GUID* pIID) {
    *pIID = IID_NULL;
    if (auto info = storage::Query<IProvideClassInfo2>(pThis->m_pObject))
        if (SUCCEEDED(info->GetGUID(GUIDKIND_DEFAULT_SOURCE_DISP_IID, pIID))) return TRUE;
    *pIID = IID_NULL;
    auto provider = storage::Query<IProvideClassInfo>(pThis->m_pObject);
    ITypeInfo* type = nullptr;
    if (!provider || FAILED(provider->GetClassInfo(&type)) || !type) return FALSE;
    storage::Owner<ITypeInfo> owner(type);
    return DefaultSourceOf(type, pIID);
}

// Symbol: ?GetExStyle@COleControlSite@@UEBAKXZ
extern "C" unsigned long MS_ABI impl__GetExStyle_COleControlSite__UEBAKXZ(COleControlSite* pThis) {
    DWORD style = pThis->m_hWnd ? static_cast<DWORD>(::GetWindowLongW(pThis->m_hWnd, GWL_EXSTYLE)) : 0;
    short appearance = 0;
    TryGetProperty(pThis, DISPID_APPEARANCE, VT_I2, &appearance);
    return appearance == 1 ? style | WS_EX_CLIENTEDGE : style;
}

// Symbol: ?GetStyle@COleControlSite@@UEBAKXZ
extern "C" unsigned long MS_ABI impl__GetStyle_COleControlSite__UEBAKXZ(COleControlSite* pThis) {
    DWORD style = pThis->m_dwStyle;
    if (pThis->m_hWnd)
        style |= static_cast<DWORD>(::GetWindowLongW(pThis->m_hWnd, GWL_STYLE)) & (WS_VISIBLE | WS_DISABLED);
    BOOL enabled = !(style & WS_DISABLED);
    if (TryGetProperty(pThis, DISPID_ENABLED, VT_BOOL, &enabled))
        style = enabled ? style & ~static_cast<DWORD>(WS_DISABLED) : style | WS_DISABLED;
    short border = 0;
    TryGetProperty(pThis, DISPID_BORDERSTYLE, VT_I2, &border);
    return border == 1 ? style | WS_BORDER : style;
}

extern "C" void MS_ABI impl__GetWindowTextW_COleControlSite__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleControlSite* pThis, CString* pString) {
    if (!TryGetProperty(pThis, DISPID_CAPTION, VT_BSTR, pString))
        TryGetProperty(pThis, DISPID_TEXT, VT_BSTR, pString);
}

// Symbol: ?IsDefaultButton@COleControlSite@@QEAAHXZ
extern "C" int MS_ABI impl__IsDefaultButton_COleControlSite__QEAAHXZ(COleControlSite* pThis) {
    return (pThis->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON) && (pThis->m_dwStyle & DefaultButtonStyle);
}

// Symbol: ?IsMatchingMnemonic@COleControlSite@@QEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    const CONTROLINFO& info = pThis->m_ctlInfo;
    if (!pMsg || !info.cAccel || !info.hAccel) return FALSE;
    std::vector<ACCEL> keys(info.cAccel);
    const int count = ::CopyAcceleratorTableW(info.hAccel, keys.data(), info.cAccel);
    // Mnemonics are characters: virtual keys and other modifiers do not match.
    const int modifiers = pMsg->message == WM_SYSCHAR ? FALT : 0;
    return std::any_of(keys.begin(), keys.begin() + count, [=](const ACCEL& key) {
        return (key.fVirt & ~FNOINVERT) == modifiers && key.key == LOWORD(pMsg->wParam);
    });
}

// Symbol: ?IsWindowEnabled@COleControlSite@@UEBAHXZ
extern "C" int MS_ABI impl__IsWindowEnabled_COleControlSite__UEBAHXZ(COleControlSite* pThis) {
    BOOL enabled = pThis->m_bIsWindowless || ::IsWindowEnabled(pThis->m_hWnd);
    TryGetProperty(pThis, DISPID_ENABLED, VT_BOOL, &enabled);
    return enabled;
}

// Symbol: ?ModifyStyle@COleControlSite@@UEAAHKKI@Z
extern "C" int MS_ABI impl__ModifyStyle_COleControlSite__UEAAHKKI_Z(
    COleControlSite* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags) {
    pThis->m_dwStyle = ((pThis->m_dwStyle & ~dwRemove) | dwAdd) & pThis->m_dwStyleMask;
    const DWORD changed = dwRemove | dwAdd;
    // What the control has a property for is not set at its window as well.
    DWORD handled = 0;
    if ((changed & WS_DISABLED) &&
        pThis->SafeSetProperty(DISPID_ENABLED, VT_BOOL, static_cast<int>(~dwAdd & WS_DISABLED)))
        handled |= WS_DISABLED;
    // The bit does not fit into the short property: controls always receive 0, "no border".
    if ((changed & WS_BORDER) &&
        pThis->SafeSetProperty(DISPID_BORDERSTYLE, VT_I2, static_cast<int>(dwAdd & WS_BORDER)))
        handled |= WS_BORDER;
    return pThis->m_hWnd ? ModifyWindowStyle(pThis->m_hWnd, GWL_STYLE, dwRemove & ~handled,
                                             dwAdd & ~handled, nFlags) : TRUE;
}

// Symbol: ?ModifyStyleEx@COleControlSite@@UEAAHKKI@Z
extern "C" int MS_ABI impl__ModifyStyleEx_COleControlSite__UEAAHKKI_Z(
    COleControlSite* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags) {
    DWORD handled = 0;
    if (((dwRemove | dwAdd) & WS_EX_CLIENTEDGE) &&
        pThis->SafeSetProperty(DISPID_APPEARANCE, VT_I2, static_cast<int>(dwAdd & WS_EX_CLIENTEDGE)))
        handled = WS_EX_CLIENTEDGE;
    return pThis->m_hWnd ? ModifyWindowStyle(pThis->m_hWnd, GWL_EXSTYLE, dwRemove & ~handled,
                                             dwAdd & ~handled, nFlags) : TRUE;
}

// Symbol: ?MoveWindow@COleControlSite@@UEAAXHHHH@Z
extern "C" void MS_ABI impl__MoveWindow_COleControlSite__UEAAXHHHH_Z(
    COleControlSite* pThis, int x, int y, int cx, int cy) {
    RequireObject(pThis);
    const RECT old = pThis->m_rect;
    pThis->m_rect = {x, y, x + cx, y + cy};
    if (!impl__SetExtent_COleControlSite__IEAAHXZ(pThis)) {
        pThis->m_rect = old;
        return;
    }
    if (pThis->m_pInPlaceObject) pThis->m_pInPlaceObject->SetObjectRects(&pThis->m_rect, &pThis->m_rect);
}

extern "C" int MS_ABI impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(void* pThis, void* pEvent) {
    auto* site = static_cast<COleControlSite*>(pThis);
    // The wrapper of the control can reflect the event before the container handles it.
    if (site->m_pWndCtrl && site->m_pWndCtrl->OnCmdMsg(site->m_nID, EventNotification, pEvent, nullptr))
        return TRUE;
    CWnd* host = site->m_pCtrlCont ? site->m_pCtrlCont->m_pWnd : nullptr;
    return host && host->OnCmdMsg(site->m_nID, EventNotification, pEvent, nullptr);
}

extern "C" int MS_ABI impl__QuickActivate_COleControlSite__UEAAHXZ(void* pThis) {
    auto* site = static_cast<COleControlSite*>(pThis);
    if (!site || !site->m_pObject) return FALSE;
    auto activation = openmfc::detail::storage::Query<IQuickActivate>(site->m_pObject);
    if (!activation) return FALSE;

    QACONTAINER container{};
    container.cbSize = sizeof(container);
    container.pClientSite = ControlClientSite(site);
    container.pPropertyNotifySink = reinterpret_cast<IPropertyNotifySink*>(&site->m_xPropertyNotifySinkVftable);
    container.pUnkEventSink = reinterpret_cast<IUnknown*>(&site->m_xEventSinkVftable);
    auto ambient = [site](DISPID id, VARIANT& value) {
        auto* host = site->m_pCtrlCont;
        ::VariantInit(&value);
        return host && (host->m_pWnd ? host->m_pWnd->OnAmbientProperty(site, id, &value)
                                     : host->GetAmbientProp(site, id, &value));
    };
    constexpr struct { DISPID id; DWORD flag; } options[] = {
        {DISPID_AMBIENT_SHOWHATCHING, QACONTAINER_SHOWHATCHING},
        {DISPID_AMBIENT_SHOWGRABHANDLES, QACONTAINER_SHOWGRABHANDLES},
        {DISPID_AMBIENT_USERMODE, QACONTAINER_USERMODE},
        {DISPID_AMBIENT_DISPLAYASDEFAULT, QACONTAINER_DISPLAYASDEFAULT},
        {DISPID_AMBIENT_UIDEAD, QACONTAINER_UIDEAD},
        {DISPID_AMBIENT_AUTOCLIP, QACONTAINER_AUTOCLIP},
        {DISPID_AMBIENT_MESSAGEREFLECT, QACONTAINER_MESSAGEREFLECT},
        {DISPID_AMBIENT_SUPPORTSMNEMONICS, QACONTAINER_SUPPORTSMNEMONICS}
    };
    for (auto option : options) {
        VARIANT value{};
        if (ambient(option.id, value) && value.vt == VT_BOOL && value.boolVal)
            container.dwAmbientFlags |= option.flag;
        ::VariantClear(&value);
    }
    auto numeric = [&ambient](DISPID id) -> DWORD {
        VARIANT value{};
        DWORD result = 0;
        if (ambient(id, value)) {
            if (value.vt == VT_I2) result = value.iVal;
            if (value.vt == VT_I4 || value.vt == VT_UI4) result = value.ulVal;
        }
        ::VariantClear(&value);
        return result;
    };
    container.colorBack = numeric(DISPID_AMBIENT_BACKCOLOR);
    container.colorFore = numeric(DISPID_AMBIENT_FORECOLOR);
    container.dwAppearance = numeric(DISPID_AMBIENT_APPEARANCE);
    container.lcid = numeric(DISPID_AMBIENT_LOCALEID);
    VARIANT font{};
    if (ambient(DISPID_AMBIENT_FONT, font) && font.vt == VT_DISPATCH && font.pdispVal)
        font.pdispVal->QueryInterface(IID_PPV_ARGS(&container.pFont));
    ::VariantClear(&font);
    QACONTROL control{};
    control.cbSize = sizeof(control);
    const HRESULT hr = activation->QuickActivate(&container, &control);
    if (container.pFont) container.pFont->Release();
    if (FAILED(hr)) return FALSE;
    site->m_dwMiscStatus = control.dwMiscStatus;
    site->m_dwEventSink = control.dwEventCookie;
    site->m_dwPropNotifySink = control.dwPropNotifyCookie;
    return TRUE;
}

// Symbol: ?SafeSetProperty@COleControlSite@@UEAAHJGZZ
extern "C" int MS_ABI impl__SafeSetProperty_COleControlSite__UEAAHJGZZ(
    COleControlSite* pThis, long dispid, unsigned short vtProp, ...) {
    va_list args;
    va_start(args, vtProp);
    const BOOL done = TrySetPropertyV(pThis, dispid, vtProp, args);
    va_end(args);
    return done;
}

// Symbol: ?SendMnemonic@COleControlSite@@QEAAXPEAUtagMSG@@@Z
extern "C" void MS_ABI impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    IOleObject* object = RequireObject(pThis);
    pThis->SetFocus();
    if (auto control = storage::Query<IOleControl>(object)) control->OnMnemonic(pMsg);
}

// Symbol: ?SetDefaultButton@COleControlSite@@QEAAXH@Z
extern "C" void MS_ABI impl__SetDefaultButton_COleControlSite__QEAAXH_Z(
    COleControlSite* pThis, int bDefault) {
    if (!(pThis->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON)) return;
    if (!bDefault == !(pThis->m_dwStyle & DefaultButtonStyle)) return;
    pThis->m_dwStyle ^= DefaultButtonStyle;
    if (auto control = storage::Query<IOleControl>(pThis->m_pObject))
        control->OnAmbientPropertyChange(DISPID_AMBIENT_DISPLAYASDEFAULT);
}

// Symbol: ?SetDlgCtrlID@COleControlSite@@UEAAHH@Z
extern "C" int MS_ABI impl__SetDlgCtrlID_COleControlSite__UEAAHH_Z(COleControlSite* pThis, int nID) {
    const UINT old = pThis->m_nID;
    pThis->m_nID = static_cast<UINT>(nID);
    return static_cast<int>(old);
}

// Symbol: ?SetExtent@COleControlSite@@IEAAHXZ
extern "C" int MS_ABI impl__SetExtent_COleControlSite__IEAAHXZ(COleControlSite* pThis) {
    IOleObject* object = RequireObject(pThis);
    RECT& rect = pThis->m_rect;
    SIZE size = PixelsToHimetric({rect.right - rect.left, rect.bottom - rect.top});
    if (FAILED(object->SetExtent(DVASPECT_CONTENT, &size))) return FALSE;
    // The control may have settled for another size.
    if (SUCCEEDED(object->GetExtent(DVASPECT_CONTENT, &size))) {
        size = HimetricToPixels(size);
        rect.right = rect.left + size.cx;
        rect.bottom = rect.top + size.cy;
    }
    return TRUE;
}

extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    return ActivateSite(pThis, pMsg);
}

// Symbol: ?SetFocus@COleControlSite@@UEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(COleControlSite* pThis) {
    return ActivateSite(pThis, nullptr);
}

// Symbol: ?SetPropertyV@COleControlSite@@UEAAXJGPEAD@Z
extern "C" void MS_ABI impl__SetPropertyV_COleControlSite__UEAAXJGPEAD_Z(
    COleControlSite* pThis, long dispid, unsigned short vtProp, char* pArgList) {
    const VARTYPE type = vtProp & ~ForcePutRef;
    const BYTE marker = type & VT_BYREF ? ByReference : BYTE{0};
    const BYTE types[] = {static_cast<BYTE>(type | marker), 0};
    // Objects are assigned by reference, like Set in Visual Basic.
    const bool reference = type == VT_DISPATCH || (vtProp & ForcePutRef);
    pThis->InvokeHelperV(dispid, reference ? DISPATCH_PROPERTYPUTREF : DISPATCH_PROPERTYPUT,
                         VT_EMPTY, nullptr, types, pArgList);
}

// Symbol: ?SetWindowPos@COleControlSite@@UEAAHPEBVCWnd@@HHHHI@Z
extern "C" int MS_ABI impl__SetWindowPos_COleControlSite__UEAAHPEBVCWnd__HHHHI_Z(
    COleControlSite* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy,
    unsigned int nFlags) {
    constexpr UINT stay = SWP_NOMOVE | SWP_NOSIZE;
    if (nFlags & SWP_HIDEWINDOW) pThis->ShowWindow(SW_HIDE);
    if ((nFlags & stay) != stay) {
        const RECT& rect = pThis->m_rect;
        const POINT origin = nFlags & SWP_NOMOVE ? POINT{rect.left, rect.top} : POINT{x, y};
        const SIZE size = nFlags & SWP_NOSIZE ? SIZE{rect.right - rect.left, rect.bottom - rect.top} : SIZE{cx, cy};
        pThis->MoveWindow(origin.x, origin.y, size.cx, size.cy);
    }
    if (nFlags & SWP_SHOWWINDOW) pThis->ShowWindow(SW_SHOW);
    // The control did the rest itself, only its place among the windows is left.
    return ::SetWindowPos(pThis->m_hWnd, pWndInsertAfter ? pWndInsertAfter->m_hWnd : nullptr, x, y, cx, cy,
                          (nFlags & ~(SWP_SHOWWINDOW | SWP_HIDEWINDOW)) | stay);
}

// Symbol: ?SetWindowTextW@COleControlSite@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetWindowTextW_COleControlSite__UEAAXPEB_W_Z(
    COleControlSite* pThis, const wchar_t* lpszString) {
    if (!lpszString) AfxThrowInvalidArgException();
    if (!pThis->SafeSetProperty(DISPID_CAPTION, VT_BSTR, lpszString))
        pThis->SafeSetProperty(DISPID_TEXT, VT_BSTR, lpszString);
}

// Symbol: ?ShowWindow@COleControlSite@@UEAAHH@Z
extern "C" int MS_ABI impl__ShowWindow_COleControlSite__UEAAHH_Z(COleControlSite* pThis, int nCmdShow) {
    const BOOL visible = ::IsWindowVisible(pThis->m_hWnd);
    switch (nCmdShow) {
    case SW_SHOW: case SW_SHOWNORMAL: case SW_SHOWNOACTIVATE:
        pThis->DoVerb(OLEIVERB_SHOW);
        break;
    case SW_HIDE:
        pThis->DoVerb(OLEIVERB_HIDE);
        break;
    }
    return visible;
}

namespace {
// A program can veto with a failure only, other results do not reach the data source.
HRESULT NotifyProgram(void* part, DWORD what, ULONG count, void* reasons, DataState state) {
    HRESULT hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        part, what, count, reasons, state);
    return FAILED(hr) ? hr : S_OK;
}
}

extern "C" long MS_ABI impl__AboutToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    return NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, AboutToDo);
}

extern "C" long MS_ABI impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z(
    void* pThisItf, RECT* lprcRect) {
    return E_NOTIMPL;
}

// Symbol: ?CanInPlaceActivate@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThis) {
    return S_OK;
}

// Symbol: ?CanWindowlessActivate@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return S_OK;
}

extern "C" long MS_ABI impl__Cancelled_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    return NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, Cancelled);
}

// Symbol: ?ContextSensitiveHelp@XOleIPSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThis, int fEnterMode) {
    return E_NOTIMPL;
}

// Symbol: ?DeactivateAndUndo@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__DeactivateAndUndo_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    if (site->m_pInPlaceObject) site->m_pInPlaceObject->UIDeactivate();
    return S_OK;
}

extern "C" long MS_ABI impl__DidEvent_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    HRESULT hr = NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, DidEvent);
    if (FAILED(hr)) return hr;
    auto* source = SiteFromPart(pThisItf, SITE_PART(NotifyDBEvents))->m_pDataSourceControl;
    if (source && (dwEventWhat & legacy::MetadataChanged))
        source->Refresh();
    return S_OK;
}

// Symbol: ?DiscardUndoState@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__DiscardUndoState_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return S_OK;
}

extern "C" long MS_ABI impl__FailedToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    return NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, FailedToDo);
}

extern "C" long MS_ABI impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons, int dscState) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(NotifyDBEvents));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (!(dwEventWhat & (legacy::RowChanged | legacy::RowDataChanged)) || !rgReasons) return S_OK;
    auto* reasons = static_cast<const legacy::Reason*>(rgReasons);
    for (ULONG i = 0; i < cReasons; ++i)
        if (DataReason reason = legacy::Translate(reasons[i].what))
            return SendDataEvent(site, dscState, reason);
    return S_OK;
}

extern "C" long MS_ABI impl__GetCapture_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    return site->m_pCtrlCont && site->m_pCtrlCont->m_pSiteCapture == site ? S_OK : S_FALSE;
}

extern "C" long MS_ABI impl__GetContainer_XOleClientSite_COleControlSite__UEAAJPEAPEAUIOleContainer___Z(
    void* pThisItf, void** ppContainer) {
    return SiteFromPart(pThisItf, SITE_PART(OleClientSite))->GetContainer(reinterpret_cast<IOleContainer**>(ppContainer));
}

extern "C" long MS_ABI impl__GetCursor_XBoundObjectSite_COleControlSite__UEAAJJPEAPEAUICursor__PEAPEAX_Z(
    void* pThisItf, DISPID id, void** cursor, void** reserved) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(BoundObjectSite));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    return impl__GetCursor_COleControlSite__IEAAJJPEAPEAUIUnknown__PEAPEAX_Z(
        site, id, reinterpret_cast<IUnknown**>(cursor), reserved);
}

extern "C" long MS_ABI impl__GetDC_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__KPEAPEAUHDC_____Z(
    void* pThisItf, const RECT* lprcRect, unsigned long grfFlags, HDC* phDC) {
    (void)grfFlags;
    if (!phDC) return E_POINTER;
    *phDC = nullptr;
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (site->m_pDC) return E_FAIL;   // one at a time
    HWND host = GetSiteParentWindow(site);
    HDC dc = host ? ::GetDC(host) : nullptr;
    if (!dc) return E_FAIL;
    RECT area = site->m_rect;
    if (lprcRect) ::IntersectRect(&area, lprcRect, &site->m_rect);
    ::IntersectClipRect(dc, area.left, area.top, area.right, area.bottom);
    site->m_pDC = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(dc);
    *phDC = dc;
    return S_OK;
}

// Symbol: ?GetExtendedControl@XOleControlSite@COleControlSite@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z(
    void* pThisItf, void** ppDisp) {
    return E_NOTIMPL;
}

// Symbol: ?GetFocus@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__GetFocus_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return E_NOTIMPL;
}

// Symbol: ?GetIDsOfNames@XAmbientProps@COleControlSite@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void* pThisItf, const GUID* riid, wchar_t** rgszNames, unsigned int cNames,
    unsigned long lcid, long* rgDispId) {
    return E_NOTIMPL;
}

// Symbol: ?GetIDsOfNames@XEventSink@COleControlSite@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
extern "C" long MS_ABI impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void* pThisItf, const GUID* riid, wchar_t** rgszNames, unsigned int cNames,
    unsigned long lcid, long* rgDispId) {
    return E_NOTIMPL;
}

// Symbol: ?GetMoniker@XOleClientSite@COleControlSite@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z(
    void* pThisItf, unsigned long dwAssign, unsigned long dwWhichMoniker, void** ppmk) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@XAmbientProps@COleControlSite@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_XAmbientProps_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(
    void* pThisItf, unsigned int iTInfo, unsigned long lcid, void** ppTInfo) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@XEventSink@COleControlSite@@UEAAJIKPEAPEAUITypeInfo@@@Z
extern "C" long MS_ABI impl__GetTypeInfo_XEventSink_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(
    void* pThisItf, unsigned int iTInfo, unsigned long lcid, void** ppTInfo) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@XAmbientProps@COleControlSite@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_XAmbientProps_COleControlSite__UEAAJPEAI_Z(
    void* pThisItf, unsigned int* pctinfo) {
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@XEventSink@COleControlSite@@UEAAJPEAI@Z
extern "C" long MS_ABI impl__GetTypeInfoCount_XEventSink_COleControlSite__UEAAJPEAI_Z(
    void* pThisItf, unsigned int* pctinfo) {
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__GetWindow_XOleIPSite_COleControlSite__UEAAJPEAPEAUHWND_____Z(
    void* pThisItf, HWND* phWnd) {
    return SiteFromPart(pThisItf, SITE_PART(OleIPSite))->GetWindow(phWnd);
}

extern "C" long MS_ABI impl__GetWindowContext_XOleIPSite_COleControlSite__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
    void* pThisItf, void** ppFrame, void** ppDoc, RECT* lprcPosRect,
    RECT* lprcClipRect, void* lpFrameInfo) {
    if (ppDoc) *ppDoc = nullptr;
    if (ppFrame) *ppFrame = nullptr;
    if (!ppDoc || !ppFrame || !lprcPosRect || !lprcClipRect || !lpFrameInfo) return E_POINTER;
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    auto* host = site->m_pCtrlCont;
    HWND parent = GetSiteParentWindow(site);
    if (!host || !parent) return E_FAIL;
    auto* frame = reinterpret_cast<IOleInPlaceFrame*>(&host->m_xOleIPFrame);
    frame->AddRef();
    *ppFrame = frame;
    *lprcPosRect = site->m_rect;
    ::GetClientRect(parent, lprcClipRect);
    auto* info = static_cast<OLEINPLACEFRAMEINFO*>(lpFrameInfo);
    *info = {sizeof(*info), FALSE, parent, nullptr, 0};
    return S_OK;
}

extern "C" long MS_ABI impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z(
    void* pThisItf, const RECT* lprcRect, int fErase) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    RECT area = site->m_rect;
    if (lprcRect && !::IntersectRect(&area, lprcRect, &site->m_rect)) return S_OK;
    if (HWND host = GetSiteParentWindow(site)) ::InvalidateRect(host, &area, fErase);
    return S_OK;
}

extern "C" long MS_ABI impl__InvalidateRgn_XOleIPSite_COleControlSite__UEAAJPEAUHRGN____H_Z(
    void* pThisItf, HRGN hRgn, int fErase) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    RECT box{}, inside{};
    if (hRgn && ::GetRgnBox(hRgn, &box) != RGN_ERROR) {
        ::IntersectRect(&inside, &box, &site->m_rect);
        if (::EqualRect(&inside, &box)) {
            if (HWND host = GetSiteParentWindow(site)) ::InvalidateRgn(host, hRgn, fErase);
            return S_OK;
        }
    }
    // A region that leaves the control is not clipped, the whole control is redrawn instead.
    return impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z(pThisItf, nullptr, fErase);
}

extern "C" long MS_ABI impl__Invoke_XAmbientProps_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThisItf, long dispIdMember, const GUID* riid, unsigned long lcid,
    unsigned short wFlags, void* pDispParams, void* pVarResult,
    void* pExcepInfo, unsigned int* puArgErr) {
    if (!pVarResult) return E_POINTER;
    auto* site = SiteFromPart(pThisItf, SITE_PART(AmbientProps));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    auto* value = static_cast<VARIANT*>(pVarResult);
    ::VariantInit(value);
    auto* container = site->m_pCtrlCont;
    if (!container) return DISP_E_MEMBERNOTFOUND;
    const BOOL found = container->m_pWnd ? container->m_pWnd->OnAmbientProperty(site, dispIdMember, value)
                                         : container->GetAmbientProp(site, dispIdMember, value);
    return found ? S_OK : DISP_E_MEMBERNOTFOUND;
}

extern "C" long MS_ABI impl__Invoke_XEventSink_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThisItf, long dispIdMember, const GUID* riid, unsigned long lcid,
    unsigned short wFlags, void* pDispParams, void* pVarResult,
    void* pExcepInfo, unsigned int* puArgErr) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(EventSink));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (pVarResult) ::VariantInit(static_cast<VARIANT*>(pVarResult));
    SiteEvent event(SiteEvent::Event, dispIdMember);
    event.m_pDispParams = static_cast<DISPPARAMS*>(pDispParams);
    event.m_pExcepInfo = static_cast<EXCEPINFO*>(pExcepInfo);
    event.m_puArgError = puArgErr;
    return Send(site, event);
}

// Symbol: ?LockInPlaceActive@XOleControlSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__LockInPlaceActive_XOleControlSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fLock) {
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__OKToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    HRESULT hr = NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, OkToDo);
    if (FAILED(hr)) return hr;
    auto* source = SiteFromPart(pThisItf, SITE_PART(NotifyDBEvents))->m_pDataSourceControl;
    // The row is about to be left: store what the user changed in the bound controls.
    if (source && (dwEventWhat & legacy::RowChanged) && cReasons &&
        !legacy::IsOneOf(cReasons, rgReasons, {legacy::Inserted, legacy::Modified, legacy::SetColumn}))
        source->UpdateCursor();
    return S_OK;
}

extern "C" long MS_ABI impl__OnChanged_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(
    void* pThisItf, long dispid) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(PropertyNotifySink));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (site->m_bIgnoreNotify) return S_OK;
    if (!site->m_pDataSourceControl) {
        SiteEvent event(SiteEvent::PropertyChanged, dispid);
        if (Send(site, event) != S_OK) return event.m_hResult;
    }
    if (dispid != site->m_defdispid) return S_OK;
    // Keep the value of the bound property until the data source asks for it.
    ::VariantClear(&site->m_varResult);
    auto properties = storage::Query<IDispatch>(site->m_pObject);
    if (!properties) return S_OK;
    DISPPARAMS none{};
    if (SUCCEEDED(properties->Invoke(dispid, IID_NULL, 0, DISPATCH_PROPERTYGET, &none, &site->m_varResult,
                                     nullptr, nullptr)))
        site->m_bIsDirty = TRUE;
    return S_OK;
}

// Symbol: ?OnControlInfoChanged@XOleControlSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__OnControlInfoChanged_XOleControlSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    impl__GetControlInfo_COleControlSite__IEAAXXZ(SiteFromPart(pThisItf, SITE_PART(OleControlSite)));
    return S_OK;
}

extern "C" long MS_ABI impl__OnDefWindowMessage_XOleIPSite_COleControlSite__UEAAJI_K_JPEA_J_Z(
    void* pThisItf, unsigned int msg, unsigned long long wParam, long long lParam,
    long long* plResult) {
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__OnFieldChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___K1QEA_KKKH_Z(
    void* pThisItf, void* pRowset, unsigned __int64 hRow, unsigned __int64 cColumns,
    unsigned __int64* rgColumns, unsigned long eReason, unsigned long eNotifyPhase,
    int fIsRecoverable) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(RowsetNotify));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (eNotifyPhase == DBEVENTPHASE_DIDEVENT) {
        if (!site->m_pDataSourceControl) return S_OK;
        site->m_pDataSourceControl->Refresh(hRow);
    }
    return SendDataEvent(site, StateOfPhase(eNotifyPhase), Modify);
}

// Symbol: ?OnFocus@XOleControlSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFocus_XOleControlSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fGotFocus) {
    return S_OK;
}

extern "C" long MS_ABI impl__OnInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    site->m_bInPlaceActive = TRUE;
    return S_OK;
}

extern "C" long MS_ABI impl__OnInPlaceActivateEx_XOleIPSite_COleControlSite__UEAAJPEAHK_Z(
    void* pThisItf, int* pfNoRedraw, unsigned long dwFlags) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    if (pfNoRedraw) *pfNoRedraw = FALSE;
    if ((dwFlags & ACTIVATE_WINDOWLESS) && !site->m_bIsWindowless) {
        if (!site->m_pObject) return E_UNEXPECTED;
        HRESULT hr = site->m_pObject->QueryInterface(IID_PPV_ARGS(&site->m_pWindowlessObject));
        if (FAILED(hr)) return hr;
        site->m_bIsWindowless = TRUE;
        AdjustOccContainerWindowlessCount(site->m_pCtrlCont, 1);
    }
    site->m_bInPlaceActive = TRUE;
    return S_OK;
}

extern "C" long MS_ABI impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    site->m_bInPlaceActive = FALSE;
    impl__DetachWindow_COleControlSite__QEAAXXZ(site);
    if (site->m_bIsWindowless) {
        storage::Owner<IOleInPlaceObjectWindowless> object(site->m_pWindowlessObject);
        site->m_pWindowlessObject = nullptr;
        site->m_bIsWindowless = FALSE;
        AdjustOccContainerWindowlessCount(site->m_pCtrlCont, -1);
    }
    return S_OK;
}

// Symbol: ?OnInPlaceDeactivateEx@XOleIPSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__OnInPlaceDeactivateEx_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fNoRedraw) {
    (void)fNoRedraw;
    return impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ(pThisItf);
}

extern "C" long MS_ABI impl__OnPosRectChange_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT___Z(
    void* pThisItf, const RECT* lprcPosRect) {
    if (!lprcPosRect) return E_POINTER;
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    if (!site->m_pInPlaceObject) return E_UNEXPECTED;
    RECT visible{};
    if (HWND host = GetSiteParentWindow(site)) ::GetClientRect(host, &visible);
    const RECT position = *lprcPosRect;   // may point to the member that changes here
    site->m_rect = position;
    site->m_pInPlaceObject->SetObjectRects(&position, &visible);
    return S_OK;
}

extern "C" long MS_ABI impl__OnRequestEdit_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(
    void* pThisItf, long dispid) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(PropertyNotifySink));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (site->m_bIgnoreNotify || site->m_pDataSourceControl) return S_OK;
    SiteEvent event(SiteEvent::PropertyRequest, dispid);
    return Send(site, event);
}

extern "C" long MS_ABI impl__OnRowChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___KQEB_KKKH_Z(
    void* pThisItf, void* pRowset, unsigned __int64 cRows, const unsigned __int64* rghRows,
    unsigned long eReason, unsigned long eNotifyPhase, int fIsRecoverable) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(RowsetNotify));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    auto* source = site->m_pDataSourceControl;
    if (!source) return S_OK;
    DataReason reason = NoReason;
    bool store = false, load = false;
    switch (eReason) {
    case DBREASON_ROW_ACTIVATE:
        reason = Move;
        store = load = true;
        break;
    case DBREASON_ROW_DELETE:
        reason = Delete;
        break;
    case DBREASON_ROW_INSERT:
        reason = Insert;
        store = load = eNotifyPhase == DBEVENTPHASE_SYNCHAFTER;
        break;
    case DBREASON_ROW_UPDATE:
        reason = Commit;
        store = eNotifyPhase == DBEVENTPHASE_ABOUTTODO;
        break;
    default:
        return S_OK;
    }
    if (store) source->UpdateCursor();
    if (load) source->Refresh(cRows && rghRows ? rghRows[0] : DB_NULL_HROW);
    HRESULT hr = SendDataEvent(site, StateOfPhase(eNotifyPhase), reason);
    return FAILED(hr) ? hr : S_OK;
}

extern "C" long MS_ABI impl__OnRowsetChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset__KKH_Z(
    void* part, void*, unsigned long reason, unsigned long, int) {
    auto* site = SiteFromPart(part, SITE_PART(RowsetNotify));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (reason == DBREASON_ROWSET_CHANGED && site->m_pDataSourceControl)
        site->m_pDataSourceControl->RefreshColumns();
    return S_OK;
}

// Symbol: ?OnShowWindow@XOleClientSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__OnShowWindow_XOleClientSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fShow) {
    return S_OK;
}

// Symbol: ?OnUIActivate@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__OnUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    SiteModuleStateGuard stateGuard(site->m_pModuleState);
    if (site->m_pCtrlCont) site->m_pCtrlCont->OnUIActivate(site);
    return S_OK;
}

extern "C" long MS_ABI impl__OnUIDeactivate_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fUndoable) {
    (void)fUndoable;
    COleControlSite* pSite = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    if (pSite->m_pCtrlCont) pSite->m_pCtrlCont->OnUIDeactivate(pSite);
    return S_OK;
}

extern "C" long MS_ABI impl__ReleaseDC_XOleIPSite_COleControlSite__UEAAJPEAUHDC_____Z(
    void* pThisItf, HDC hDC) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    if (!site->m_pDC) return S_OK;
    ::ReleaseDC(GetSiteParentWindow(site), hDC ? hDC : site->m_pDC->m_hDC);
    site->m_pDC = nullptr;
    return S_OK;
}

// Symbol: ?RequestNewObjectLayout@XOleClientSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__RequestNewObjectLayout_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return E_NOTIMPL;
}

// Symbol: ?RequestUIActivate@XOleIPSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__RequestUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return S_OK;
}

// Symbol: ?SaveObject@XOleClientSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__SaveObject_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return E_NOTIMPL;
}

// Symbol: ?Scroll@XOleIPSite@COleControlSite@@UEAAJUtagSIZE@@@Z
extern "C" long MS_ABI impl__Scroll_XOleIPSite_COleControlSite__UEAAJUtagSIZE___Z(
    void* pThisItf, SIZE scrollExtant) {
    return S_FALSE;
}

extern "C" long MS_ABI impl__ScrollRect_XOleIPSite_COleControlSite__UEAAJHHPEBUtagRECT__0_Z(
    void* pThisItf, int dx, int dy, const RECT* prcScroll, const RECT* prcClip) {
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__SetCapture_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fCapture) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    auto* container = site->m_pCtrlCont;
    if (!container) return E_UNEXPECTED;
    // The pointer comes first: the window procedure sees it when the messages arrive.
    container->m_pSiteCapture = fCapture ? site : nullptr;
    if (fCapture) ::SetCapture(GetSiteParentWindow(site));
    else ::ReleaseCapture();
    return S_OK;
}

extern "C" long MS_ABI impl__SetFocus_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fFocus) {
    auto* site = SiteFromPart(pThisItf, SITE_PART(OleIPSite));
    auto* container = site->m_pCtrlCont;
    if (!container) return E_UNEXPECTED;
    container->m_pSiteFocus = fFocus ? site : nullptr;
    if (fFocus) ::SetFocus(GetSiteParentWindow(site));
    return S_OK;
}

// Symbol: ?ShowObject@XOleClientSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__ShowObject_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return S_OK;
}

// Symbol: ?ShowPropertyFrame@XOleControlSite@COleControlSite@@UEAAJXZ
extern "C" long MS_ABI impl__ShowPropertyFrame_XOleControlSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    return E_NOTIMPL;   // the control shows its own
}

extern "C" long MS_ABI impl__SyncAfter_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    HRESULT hr = NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, SyncAfter);
    if (FAILED(hr)) return hr;
    auto* source = SiteFromPart(pThisItf, SITE_PART(NotifyDBEvents))->m_pDataSourceControl;
    if (source && (dwEventWhat & (legacy::RowChanged | legacy::RowDataChanged)) &&
        !legacy::IsOneOf(cReasons, rgReasons,
                         {legacy::Inserted, legacy::Modified, legacy::SetColumn, legacy::Edited}))
        source->Refresh();
    return S_OK;
}

extern "C" long MS_ABI impl__SyncBefore_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    HRESULT hr = NotifyProgram(pThisItf, dwEventWhat, cReasons, rgReasons, SyncBefore);
    if (FAILED(hr)) return hr;
    auto* source = SiteFromPart(pThisItf, SITE_PART(NotifyDBEvents))->m_pDataSourceControl;
    if (source && (dwEventWhat & legacy::MetadataChanged) &&
        legacy::IsOneOf(cReasons, rgReasons, {legacy::Inserted, legacy::Modified, legacy::AddNew}))
        source->UpdateCursor();
    return S_OK;
}

extern "C" long MS_ABI impl__TransformCoords_XOleControlSite_COleControlSite__UEAAJPEAU_POINTL__PEAUtagPOINTF__K_Z(
    void* pThisItf, void* pPtlHimetric, void* pPtfContainer, unsigned long dwFlags) {
    if (!pPtlHimetric || !pPtfContainer) return E_POINTER;
    // Positions and sizes scale alike because both have their origin at the host window.
    if (!(dwFlags & (XFORMCOORDS_POSITION | XFORMCOORDS_SIZE))) return E_INVALIDARG;
    auto& himetric = *static_cast<POINTL*>(pPtlHimetric);
    auto& pixels = *static_cast<POINTF*>(pPtfContainer);
    if (dwFlags & XFORMCOORDS_HIMETRICTOCONTAINER) {
        const SIZE size = HimetricToPixels({himetric.x, himetric.y});
        pixels = {static_cast<float>(size.cx), static_cast<float>(size.cy)};
        return S_OK;
    }
    if (dwFlags & XFORMCOORDS_CONTAINERTOHIMETRIC) {
        const SIZE size = PixelsToHimetric({static_cast<LONG>(pixels.x), static_cast<LONG>(pixels.y)});
        himetric = {size.cx, size.cy};
        return S_OK;
    }
    return E_INVALIDARG;
}

// Symbol: ?TranslateAcceleratorW@XOleControlSite@COleControlSite@@UEAAJPEAUtagMSG@@K@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleControlSite_COleControlSite__UEAAJPEAUtagMSG__K_Z(
    void* pThisItf, MSG* pMsg, unsigned long grfModifiers) {
    return E_NOTIMPL;
}

// SDK virtual entry points.
HRESULT COleControlSite::CreateControl(CWnd* pWndCtrl, REFCLSID clsid, LPCWSTR lpszWindowName,
                                       DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID,
                                       CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    return impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
        this, pWndCtrl, clsid, lpszWindowName, dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey);
}
HRESULT COleControlSite::DoVerb(LONG nVerb, MSG* lpMsg) {
    return impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(this, nVerb, lpMsg);
}
void COleControlSite::SetPropertyV(DISPID dispid, VARTYPE vtProp, va_list pArgList) {
    impl__SetPropertyV_COleControlSite__UEAAXJGPEAD_Z(this, dispid, vtProp, pArgList);
}
DWORD COleControlSite::GetStyle() const {
    return impl__GetStyle_COleControlSite__UEBAKXZ(const_cast<COleControlSite*>(this));
}
DWORD COleControlSite::GetExStyle() const {
    return impl__GetExStyle_COleControlSite__UEBAKXZ(const_cast<COleControlSite*>(this));
}
BOOL COleControlSite::ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags) {
    return impl__ModifyStyle_COleControlSite__UEAAHKKI_Z(this, dwRemove, dwAdd, nFlags);
}
BOOL COleControlSite::ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags) {
    return impl__ModifyStyleEx_COleControlSite__UEAAHKKI_Z(this, dwRemove, dwAdd, nFlags);
}
void COleControlSite::SetWindowTextW(LPCWSTR lpszString) {
    impl__SetWindowTextW_COleControlSite__UEAAXPEB_W_Z(this, lpszString);
}
void COleControlSite::GetWindowTextW(CString& pString) const {
    impl__GetWindowTextW_COleControlSite__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        const_cast<COleControlSite*>(this), &pString);
}
int COleControlSite::GetDlgCtrlID() const {
    return impl__GetDlgCtrlID_COleControlSite__UEBAHXZ(const_cast<COleControlSite*>(this));
}
int COleControlSite::SetDlgCtrlID(int nID) {
    return impl__SetDlgCtrlID_COleControlSite__UEAAHH_Z(this, nID);
}
void COleControlSite::MoveWindow(int x, int y, int cx, int cy) {
    impl__MoveWindow_COleControlSite__UEAAXHHHH_Z(this, x, y, cx, cy);
}
BOOL COleControlSite::SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy,
                                   UINT nFlags) {
    return impl__SetWindowPos_COleControlSite__UEAAHPEBVCWnd__HHHHI_Z(
        this, pWndInsertAfter, x, y, cx, cy, nFlags);
}
BOOL COleControlSite::ShowWindow(int nCmdShow) {
    return impl__ShowWindow_COleControlSite__UEAAHH_Z(this, nCmdShow);
}
BOOL COleControlSite::IsWindowEnabled() const {
    return impl__IsWindowEnabled_COleControlSite__UEBAHXZ(const_cast<COleControlSite*>(this));
}
CWnd* COleControlSite::SetFocus() {
    return impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(this);
}
CWnd* COleControlSite::SetFocus(MSG* pMsg) {
    return impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z(this, pMsg);
}
void COleControlSite::EnableDSC() {
    impl__EnableDSC_COleControlSite__UEAAXXZ(this);
}
void COleControlSite::BindDefaultProperty(DISPID dispid, VARTYPE vtProp, LPCWSTR lpszFieldName,
                                          CWnd* pDSCWnd) {
    impl__BindDefaultProperty_COleControlSite__UEAAXJGPEB_WPEAVCWnd___Z(
        this, dispid, vtProp, lpszFieldName, pDSCWnd);
}
void COleControlSite::BindProperty(DISPID dispid, CWnd* pDSCWnd) {
    impl__BindProperty_COleControlSite__UEAAXJPEAVCWnd___Z(this, dispid, pDSCWnd);
}
BOOL COleControlSite::QuickActivate() {
    return impl__QuickActivate_COleControlSite__UEAAHXZ(this);
}
HRESULT COleControlSite::CreateControlCommon(CWnd* pWndCtrl, REFCLSID clsid,
                                             const CControlCreationInfo& creationInfo,
                                             LPCWSTR lpszWindowName, DWORD dwStyle, const POINT* ppt,
                                             const SIZE* psize, UINT nID, CFile* pPersist,
                                             BOOL bStorage, BSTR bstrLicKey) {
    return impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
        this, pWndCtrl, clsid, creationInfo, lpszWindowName, dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey);
}
HRESULT COleControlSite::CreateOrLoad(const CControlCreationInfo& creationInfo) {
    return impl__CreateOrLoad_COleControlSite__MEAAJAEBVCControlCreationInfo___Z(this, creationInfo);
}
HRESULT COleControlSite::CreateOrLoad(REFCLSID clsid, CFile* pPersist, BOOL bStorage, BSTR bstrLicKey) {
    return impl__CreateOrLoad_COleControlSite__MEAAJAEBU_GUID__PEAVCFile__HPEA_W_Z(
        this, clsid, pPersist, bStorage, bstrLicKey);
}

const AFX_INTERFACEMAP* COleControlSite::GetInterfaceMap() const {
    return &openmfc::detail::interfacemaps::g_imap_COleControlSite;
}

namespace {
struct OleClientSitePart final : ControlPart<COleControlSite, IOleClientSite,
        offsetof(COleControlSite, m_xOleClientSiteVftable)> {
    HRESULT STDMETHODCALLTYPE GetContainer(IOleContainer** ppContainer) override {
        return impl__GetContainer_XOleClientSite_COleControlSite__UEAAJPEAPEAUIOleContainer___Z(this,
            reinterpret_cast<void**>(ppContainer));
    }
    HRESULT STDMETHODCALLTYPE GetMoniker(DWORD dwAssign, DWORD dwWhichMoniker, IMoniker** ppmk) override {
        return impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z(this,
            dwAssign, dwWhichMoniker, reinterpret_cast<void**>(ppmk));
    }
    HRESULT STDMETHODCALLTYPE OnShowWindow(BOOL fShow) override {
        return impl__OnShowWindow_XOleClientSite_COleControlSite__UEAAJH_Z(this, fShow);
    }
    HRESULT STDMETHODCALLTYPE RequestNewObjectLayout() override {
        return impl__RequestNewObjectLayout_XOleClientSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE SaveObject() override {
        return impl__SaveObject_XOleClientSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE ShowObject() override {
        return impl__ShowObject_XOleClientSite_COleControlSite__UEAAJXZ(this);
    }
};

struct OleIPSitePart final : ControlPart<COleControlSite, IOleInPlaceSiteWindowless,
        offsetof(COleControlSite, m_xOleIPSiteVftable)> {
    HRESULT STDMETHODCALLTYPE AdjustRect(RECT* lprcRect) override {
        return impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z(this, lprcRect);
    }
    HRESULT STDMETHODCALLTYPE CanInPlaceActivate() override {
        return impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE CanWindowlessActivate() override {
        return impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL fEnterMode) override {
        return impl__ContextSensitiveHelp_XOleIPSite_COleControlSite__UEAAJH_Z(this, fEnterMode);
    }
    HRESULT STDMETHODCALLTYPE DeactivateAndUndo() override {
        return impl__DeactivateAndUndo_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE DiscardUndoState() override {
        return impl__DiscardUndoState_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE GetCapture() override {
        return impl__GetCapture_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE GetDC(const RECT* lprcRect, DWORD grfFlags, HDC* phDC) override {
        return impl__GetDC_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__KPEAPEAUHDC_____Z(this,
            lprcRect, grfFlags, phDC);
    }
    HRESULT STDMETHODCALLTYPE GetFocus() override {
        return impl__GetFocus_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* phWnd) override {
        return impl__GetWindow_XOleIPSite_COleControlSite__UEAAJPEAPEAUHWND_____Z(this, phWnd);
    }
    HRESULT STDMETHODCALLTYPE GetWindowContext(IOleInPlaceFrame** ppFrame, IOleInPlaceUIWindow** ppDoc,
            RECT* lprcPosRect, RECT* lprcClipRect, OLEINPLACEFRAMEINFO* lpFrameInfo) override {
        return impl__GetWindowContext_XOleIPSite_COleControlSite__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
            this, reinterpret_cast<void**>(ppFrame), reinterpret_cast<void**>(ppDoc), lprcPosRect,
            lprcClipRect, lpFrameInfo);
    }
    HRESULT STDMETHODCALLTYPE InvalidateRect(const RECT* lprcRect, BOOL fErase) override {
        return impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z(this, lprcRect,
            fErase);
    }
    HRESULT STDMETHODCALLTYPE InvalidateRgn(HRGN hRgn, BOOL fErase) override {
        return impl__InvalidateRgn_XOleIPSite_COleControlSite__UEAAJPEAUHRGN____H_Z(this, hRgn, fErase);
    }
    HRESULT STDMETHODCALLTYPE OnDefWindowMessage(UINT msg, WPARAM wParam, LPARAM lParam,
            LRESULT* plResult) override {
        return impl__OnDefWindowMessage_XOleIPSite_COleControlSite__UEAAJI_K_JPEA_J_Z(this, msg, wParam,
            lParam, plResult);
    }
    HRESULT STDMETHODCALLTYPE OnInPlaceActivate() override {
        return impl__OnInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE OnInPlaceActivateEx(int* pfNoRedraw, DWORD dwFlags) override {
        return impl__OnInPlaceActivateEx_XOleIPSite_COleControlSite__UEAAJPEAHK_Z(this, pfNoRedraw,
            dwFlags);
    }
    HRESULT STDMETHODCALLTYPE OnInPlaceDeactivate() override {
        return impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE OnInPlaceDeactivateEx(BOOL fNoRedraw) override {
        return impl__OnInPlaceDeactivateEx_XOleIPSite_COleControlSite__UEAAJH_Z(this, fNoRedraw);
    }
    HRESULT STDMETHODCALLTYPE OnPosRectChange(const RECT* lprcPosRect) override {
        return impl__OnPosRectChange_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT___Z(this, lprcPosRect);
    }
    HRESULT STDMETHODCALLTYPE OnUIActivate() override {
        return impl__OnUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE OnUIDeactivate(BOOL fUndoable) override {
        return impl__OnUIDeactivate_XOleIPSite_COleControlSite__UEAAJH_Z(this, fUndoable);
    }
    HRESULT STDMETHODCALLTYPE ReleaseDC(HDC hDC) override {
        return impl__ReleaseDC_XOleIPSite_COleControlSite__UEAAJPEAUHDC_____Z(this, hDC);
    }
    HRESULT STDMETHODCALLTYPE RequestUIActivate() override {
        return impl__RequestUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE Scroll(SIZE scrollExtant) override {
        return impl__Scroll_XOleIPSite_COleControlSite__UEAAJUtagSIZE___Z(this, scrollExtant);
    }
    HRESULT STDMETHODCALLTYPE ScrollRect(BOOL dx, BOOL dy, const RECT* prcScroll, const RECT* prcClip) override {
        return impl__ScrollRect_XOleIPSite_COleControlSite__UEAAJHHPEBUtagRECT__0_Z(this, dx, dy,
            prcScroll, prcClip);
    }
    HRESULT STDMETHODCALLTYPE SetCapture(BOOL fCapture) override {
        return impl__SetCapture_XOleIPSite_COleControlSite__UEAAJH_Z(this, fCapture);
    }
    HRESULT STDMETHODCALLTYPE SetFocus(BOOL fFocus) override {
        return impl__SetFocus_XOleIPSite_COleControlSite__UEAAJH_Z(this, fFocus);
    }
};

struct OleControlSitePart final : ControlPart<COleControlSite, IOleControlSite,
        offsetof(COleControlSite, m_xOleControlSiteVftable)> {
    HRESULT STDMETHODCALLTYPE GetExtendedControl(IDispatch** ppDisp) override {
        return impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z(this,
            reinterpret_cast<void**>(ppDisp));
    }
    HRESULT STDMETHODCALLTYPE LockInPlaceActive(BOOL fLock) override {
        return impl__LockInPlaceActive_XOleControlSite_COleControlSite__UEAAJH_Z(this, fLock);
    }
    HRESULT STDMETHODCALLTYPE OnControlInfoChanged() override {
        return impl__OnControlInfoChanged_XOleControlSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE OnFocus(BOOL fGotFocus) override {
        return impl__OnFocus_XOleControlSite_COleControlSite__UEAAJH_Z(this, fGotFocus);
    }
    HRESULT STDMETHODCALLTYPE ShowPropertyFrame() override {
        return impl__ShowPropertyFrame_XOleControlSite_COleControlSite__UEAAJXZ(this);
    }
    HRESULT STDMETHODCALLTYPE TransformCoords(POINTL* pPtlHimetric, POINTF* pPtfContainer,
            DWORD dwFlags) override {
        return impl__TransformCoords_XOleControlSite_COleControlSite__UEAAJPEAU_POINTL__PEAUtagPOINTF__K_Z(
            this, pPtlHimetric, pPtfContainer, dwFlags);
    }
    HRESULT STDMETHODCALLTYPE TranslateAcceleratorW(MSG* pMsg, DWORD grfModifiers) override {
        return impl__TranslateAcceleratorW_XOleControlSite_COleControlSite__UEAAJPEAUtagMSG__K_Z(this,
            pMsg, grfModifiers);
    }
};

struct AmbientPropsPart final : ControlPart<COleControlSite, IDispatch,
        offsetof(COleControlSite, m_xAmbientPropsVftable)> {
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID riid, wchar_t** rgszNames, UINT cNames, DWORD lcid,
            long* rgDispId) override {
        return impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(this,
            &riid, rgszNames, cNames, lcid, rgDispId);
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT iTInfo, DWORD lcid, ITypeInfo** ppTInfo) override {
        return impl__GetTypeInfo_XAmbientProps_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(this, iTInfo,
            lcid, reinterpret_cast<void**>(ppTInfo));
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(unsigned int* pctinfo) override {
        return impl__GetTypeInfoCount_XAmbientProps_COleControlSite__UEAAJPEAI_Z(this, pctinfo);
    }
    HRESULT STDMETHODCALLTYPE Invoke(LONG dispIdMember, REFIID riid, DWORD lcid, WORD wFlags,
            DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo,
            unsigned int* puArgErr) override {
        return impl__Invoke_XAmbientProps_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
            this, dispIdMember, &riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
    }
};

struct PropertyNotifySinkPart final : ControlPart<COleControlSite, IPropertyNotifySink,
        offsetof(COleControlSite, m_xPropertyNotifySinkVftable)> {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        if (id == IID_IPropertyNotifySink) {
            *out = static_cast<IPropertyNotifySink*>(this);
            AddRef();
            return S_OK;
        }
        return ControlPart::QueryInterface(id, out);
    }
    HRESULT STDMETHODCALLTYPE OnChanged(LONG dispid) override {
        return impl__OnChanged_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(this, dispid);
    }
    HRESULT STDMETHODCALLTYPE OnRequestEdit(LONG dispid) override {
        return impl__OnRequestEdit_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(this, dispid);
    }
};

struct EventSinkPart final : ControlPart<COleControlSite, IDispatch,
        offsetof(COleControlSite, m_xEventSinkVftable)> {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        if (id == IID_IDispatch || (id != IID_NULL && id == OwnerObject()->m_iidEvents)) {
            *out = static_cast<IDispatch*>(this);
            AddRef();
            return S_OK;
        }
        return ControlPart::QueryInterface(id, out);
    }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID riid, wchar_t** rgszNames, UINT cNames, DWORD lcid,
            long* rgDispId) override {
        return impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(this,
            &riid, rgszNames, cNames, lcid, rgDispId);
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT iTInfo, DWORD lcid, ITypeInfo** ppTInfo) override {
        return impl__GetTypeInfo_XEventSink_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(this, iTInfo,
            lcid, reinterpret_cast<void**>(ppTInfo));
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(unsigned int* pctinfo) override {
        return impl__GetTypeInfoCount_XEventSink_COleControlSite__UEAAJPEAI_Z(this, pctinfo);
    }
    HRESULT STDMETHODCALLTYPE Invoke(LONG dispIdMember, REFIID riid, DWORD lcid, WORD wFlags,
            DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo,
            unsigned int* puArgErr) override {
        return impl__Invoke_XEventSink_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
            this, dispIdMember, &riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
    }
};

struct BoundObjectSitePart final : ControlPart<COleControlSite, BoundObjectSiteInterface,
        offsetof(COleControlSite, m_xBoundObjectSiteVftable)> {
    HRESULT STDMETHODCALLTYPE GetCursor(LONG lIndex, void** ppCursor, void** ppUnk) override {
        return impl__GetCursor_XBoundObjectSite_COleControlSite__UEAAJJPEAPEAUICursor__PEAPEAX_Z(this,
            lIndex, ppCursor, ppUnk);
    }
};

struct NotifyDBEventsPart final : ControlPart<COleControlSite, NotifyDBEventsInterface,
        offsetof(COleControlSite, m_xNotifyDBEventsVftable)> {
    HRESULT STDMETHODCALLTYPE AboutToDo(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__AboutToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE Cancelled(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__Cancelled_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE DidEvent(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__DidEvent_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE FailedToDo(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__FailedToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE OKToDo(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__OKToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE SyncAfter(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__SyncAfter_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
    HRESULT STDMETHODCALLTYPE SyncBefore(DWORD dwEventWhat, DWORD cReasons, void* rgReasons) override {
        return impl__SyncBefore_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(this,
            dwEventWhat, cReasons, rgReasons);
    }
};

struct RowsetNotifyPart final : ControlPart<COleControlSite, IRowsetNotify,
        offsetof(COleControlSite, m_xRowsetNotifyVftable)> {
    HRESULT STDMETHODCALLTYPE OnFieldChange(IRowset* pRowset, HROW hRow, DBORDINAL cColumns,
            DBORDINAL* rgColumns, DBREASON eReason, DBEVENTPHASE eNotifyPhase, BOOL fIsRecoverable) override {
        return impl__OnFieldChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___K1QEA_KKKH_Z(this,
            pRowset, hRow, cColumns, rgColumns, eReason, eNotifyPhase, fIsRecoverable);
    }
    HRESULT STDMETHODCALLTYPE OnRowChange(IRowset* pRowset, DBCOUNTITEM cRows, const HROW* rghRows,
            DBREASON eReason, DBEVENTPHASE eNotifyPhase, BOOL fIsRecoverable) override {
        return impl__OnRowChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___KQEB_KKKH_Z(this,
            pRowset, cRows, rghRows, eReason, eNotifyPhase, fIsRecoverable);
    }
    HRESULT STDMETHODCALLTYPE OnRowsetChange(IRowset* pRowset, DBREASON eReason,
            DBEVENTPHASE eNotifyPhase, BOOL fIsRecoverable) override {
        return impl__OnRowsetChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset__KKH_Z(this, pRowset,
            eReason, eNotifyPhase, fIsRecoverable);
    }
};

void InitializeOleControlSiteInterfaces(COleControlSite* self) {
    InitializeControlPart<OleClientSitePart>(self->m_xOleClientSiteVftable);
    InitializeControlPart<OleIPSitePart>(self->m_xOleIPSiteVftable);
    InitializeControlPart<OleControlSitePart>(self->m_xOleControlSiteVftable);
    InitializeControlPart<AmbientPropsPart>(self->m_xAmbientPropsVftable);
    InitializeControlPart<PropertyNotifySinkPart>(self->m_xPropertyNotifySinkVftable);
    InitializeControlPart<EventSinkPart>(self->m_xEventSinkVftable);
    InitializeControlPart<BoundObjectSitePart>(self->m_xBoundObjectSiteVftable);
    InitializeControlPart<NotifyDBEventsPart>(self->m_xNotifyDBEventsVftable);
    InitializeControlPart<RowsetNotifyPart>(self->m_xRowsetNotifyVftable);
}
} // namespace
