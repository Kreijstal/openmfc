// COleControlSite — OpenMFC implementation.
// Sources: ole_olectors_exports.cpp, olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleSiteParts.h"
#include "detail/OleSitePersistence.h"
#include "detail/InterfaceMapsSupport.h"
#include <oledb.h>

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <new>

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
ASSERT_CONTROLSITE_OFFSET(m_pDSCSiteOrRowSource, 0xe8);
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

extern "C" void MS_ABI impl__DisconnectSink_COleControlSite__IEAAXAEBU_GUID__K_Z(
    COleControlSite*, const GUID*, DWORD);
extern "C" int MS_ABI impl__GetEventIID_COleControlSite__QEAAHPEAU_GUID___Z(COleControlSite*, GUID*);
extern "C" void MS_ABI impl__GetControlInfo_COleControlSite__IEAAXXZ(COleControlSite*);

// Forward declarations for the exports in this file that other exports here
// dispatch to (retail reaches them through the COleControlSite vtable slots
// listed above).
extern "C" long  MS_ABI impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(COleControlSite*, long, MSG*);
extern "C" int   MS_ABI impl__ShowWindow_COleControlSite__UEAAHH_Z(COleControlSite*, int);
extern "C" void  MS_ABI impl__MoveWindow_COleControlSite__UEAAXHHHH_Z(COleControlSite*, int, int, int, int);
extern "C" int   MS_ABI impl__SetExtent_COleControlSite__IEAAHXZ(COleControlSite*);
extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(COleControlSite*);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" void* MS_ABI impl___0CDataSourceControl__QEAA_PEAVCOleControlSite___Z(void*, void*);
extern "C" long MS_ABI impl__Initialize_CDataSourceControl__QEAAJXZ(void*);
extern "C" void* MS_ABI impl___1CDataSourceControl__UEAA_XZ(void*);
extern "C" void MS_ABI impl___3_YAXPEAX_Z(void*);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void* MS_ABI impl___0AFX_MAINTAIN_STATE2__QEAA_PEAVAFX_MODULE_STATE___Z(
    void*, AFX_MODULE_STATE*);
extern "C" void MS_ABI impl___1AFX_MAINTAIN_STATE2__QEAA_XZ(void*);
extern "C" void MS_ABI impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer*, COleControlSite*);
extern "C" void MS_ABI impl__OnUIDeactivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer*, COleControlSite*);                       // core/ole/COleControlContainer.cpp
extern "C" void MS_ABI impl__DetachWindow_COleControlSite__QEAAXXZ(COleControlSite*);
extern "C" void MS_ABI impl__EnableDSC_COleControlSite__UEAAXXZ(void*);
extern "C" int MS_ABI impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(void*, void*);
extern "C" long MS_ABI impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
    COleControlSite*, CWnd*, const GUID&, const CControlCreationInfo&, const wchar_t*,
    DWORD, const POINT*, const SIZE*, UINT, CFile*, BOOL, wchar_t*);
extern "C" long MS_ABI impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(void*);
extern "C" long MS_ABI impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
    void*, unsigned long, unsigned long, void*, int);   // core/db/CDataSourceControl.cpp
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);         // core/window/CWnd.cpp
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd*);                    // core/window/Thunks.cpp
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);             // core/gdi/CDC.cpp
extern "C" int MS_ABI impl__Attach_CGdiObject__QEAAHPEAX_Z(CGdiObject*, HGDIOBJ);    // core/gdi/CGdiObject.cpp
extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);  // core/gdi/CGdiObject.cpp
extern "C" int MS_ABI impl__SelectClipRgn_CDC__QEAAHPEAVCRgn__H_Z(CDC*, CRgn*, int); // core/gdi/CDC.cpp
extern "C" int MS_ABI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC*, HDC);               // core/gdi/CDCHandleMap.cpp
extern "C" HDC MS_ABI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC*);                     // core/gdi/CDCHandleMap.cpp
extern "C" void MS_ABI impl__HIMETRICtoDP_CDC__QEBAXPEAUtagSIZE___Z(const CDC*, SIZE*); // core/gdi/CDC.cpp
extern "C" void MS_ABI impl__DPtoHIMETRIC_CDC__QEBAXPEAUtagSIZE___Z(const CDC*, SIZE*); // core/gdi/CDC.cpp

namespace {

struct SiteExtra {
    const COleControlSite* site;
    SiteExtra* next;
    void* dataSourceControl;
};

// GetControlInfo entry RVA 0x23b1b0 (mfc140u) writes sizeof(CONTROLINFO) == 0x18 into ctlInfo.cb.
static_assert(sizeof(CONTROLINFO) == 0x18, "CONTROLINFO must match the retail 0x18-byte cb");
// Retail sizes its accelerator scratch buffer as cAccel * 6 (0x239885).
static_assert(sizeof(ACCEL) == 6, "ACCEL must be the packed 6-byte Win32 layout");

SiteExtra* g_pSiteExtraHead = nullptr;

SiteExtra& SiteExtraOf(COleControlSite* pSite) {
    for (SiteExtra* p = g_pSiteExtraHead; p; p = p->next) {
        if (p->site == pSite) return *p;
    }
    SiteExtra* p = new SiteExtra();
    p->site = pSite;
    p->next = g_pSiteExtraHead;
    p->dataSourceControl = nullptr;
    g_pSiteExtraHead = p;
    return *p;
}

void RemoveSiteExtra(const COleControlSite* pSite) {
    SiteExtra** pp = &g_pSiteExtraHead;
    while (*pp) {
        if ((*pp)->site == pSite) {
            SiteExtra* dead = *pp;
            *pp = dead->next;
            if (dead->dataSourceControl) {
                impl___1CDataSourceControl__UEAA_XZ(dead->dataSourceControl);
                impl___3_YAXPEAX_Z(dead->dataSourceControl);
            }
            delete dead;
            return;
        }
        pp = &(*pp)->next;
    }
}

RECT& SiteRect(COleControlSite* site) {
    return site->m_rect;
}

UINT SiteControlId(COleControlSite* site) {
    return site ? site->m_nID : 0;
}

void SetSiteControlId(COleControlSite* site, UINT id) {
    if (site) site->m_nID = id;
}

DWORD SiteMiscStatus(COleControlSite* site) {
    return site ? site->m_dwMiscStatus : 0;
}

template <class TInterface>
TInterface* SiteQueryObject(COleControlSite* pSite, REFIID iid) {
    TInterface* p = nullptr;
    if (pSite && pSite->m_lpObject) {
        if (FAILED(pSite->m_lpObject->QueryInterface(iid, reinterpret_cast<void**>(&p)))) {
            p = nullptr;
        }
    }
    return p;
}

// COleControlSite::SetPropertyV — retail 0x239ca0.  The retail body rewrites
// the VARTYPE into MFC's one-byte VTS parameter code and picks PROPERTYPUT vs
// PROPERTYPUTREF from it:
//    vt & VT_BYREF -> vt = (vt & ~VT_BYREF) | 0x40   (MFC's byref marker)
//    vt == VT_BSTR -> parameter code 0x0e, PROPERTYPUT
//    vt & 0x8000   -> strip the bit, PROPERTYPUTREF
//    vt == VT_DISPATCH -> PROPERTYPUTREF
//    otherwise     -> PROPERTYPUT
// OpenMFC's MakeDispatchVariant() uses plain VT_ codes, where VT_BSTR already
// means "an LPCWSTR argument" — the same thing retail's 0x0e means — so the
// VT_BSTR rewrite is a no-op here.  MakeDispatchVariant does not decode the
// 0x40 byref marker; a byref put therefore fails with DISP_E_TYPEMISMATCH
// rather than being marshalled.
HRESULT SitePutPropertyV(COleControlSite* pSite, DISPID dispid, VARTYPE vtProp, va_list argList) {
    if (!pSite) return E_POINTER;
    WORD wFlags = DISPATCH_PROPERTYPUT;
    unsigned vt = vtProp;
    if (vt & VT_BYREF) {
        vt = (vt & ~static_cast<unsigned>(VT_BYREF)) | 0x40u;
    }
    if (vt == VT_BSTR) {
        // retail: parameter code 0x0e; OpenMFC spells the same thing VT_BSTR.
    } else if (vt & 0x8000u) {
        vt &= 0x7fffu;
        wFlags = DISPATCH_PROPERTYPUTREF;
    } else if (vt == VT_DISPATCH) {
        wFlags = DISPATCH_PROPERTYPUTREF;
    }
    BYTE params[2] = { static_cast<BYTE>(vt), 0 };
    return pSite->TryInvokeHelperV(dispid, wFlags, VT_EMPTY, nullptr, params, argList);
}

// COleControlSite::SafeSetProperty — retail 0x239de0.  The straight-line path
// is `call SetPropertyV (slot 0xd8); mov $0x1,%eax`, and the exception
// continuation at 0x239e10 reloads eax from a stack slot that only the catch
// funclet writes, so the failure value is not visible in the linear
// disassembly; the documented contract is nonzero on success and 0 when the
// put throws.  TryInvokeHelperV reports failure as an HRESULT instead of
// throwing, so success is the SUCCEEDED() of that call.
BOOL SiteSafeSetProperty(COleControlSite* pSite, DISPID dispid, int vtProp, ...) {
    va_list argList;
    va_start(argList, vtProp);
    HRESULT hr = SitePutPropertyV(pSite, dispid, static_cast<VARTYPE>(vtProp), argList);
    va_end(argList);
    return SUCCEEDED(hr);
}

// The unexported style helper at retail 0x288bf8 (MFC calls it AfxModifyStyle;
// there is no export at that RVA, so the name is not verified here).  Both
// ModifyStyle and ModifyStyleEx call it once the property route has been
// tried, differing only in the GWL_STYLE/GWL_EXSTYLE offset they pass.
BOOL SiteModifyWindowStyle(HWND hWnd, int nStyleOffset, DWORD dwRemove, DWORD dwAdd, UINT nFlags) {
    DWORD dwStyle = static_cast<DWORD>(::GetWindowLongW(hWnd, nStyleOffset));
    DWORD dwNewStyle = (dwStyle & ~dwRemove) | dwAdd;
    if (dwStyle == dwNewStyle) return FALSE;
    ::SetWindowLongW(hWnd, nStyleOffset, static_cast<LONG>(dwNewStyle));
    if (nFlags != 0) {
        // retail ORs 0x17 = SWP_NOSIZE|SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE
        ::SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                       nFlags | SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return TRUE;
}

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

// AFX_EVENT (afxpriv2.h), the record COleControlSite::OnEvent routes.  The
// layout is the one the retail builders write: e.g. XNotifyDBEvents::FireEvent
// (mfc140u 0x240800) stores kind at +0x00, dispid at +0x04, zeroes +0x08..+0x1f,
// clears the HRESULT at +0x24 and writes DSCSTATE/DSCREASON at +0x28/+0x2c;
// XEventSink::Invoke (0x23d1f0) fills the three pointers at +0x08/+0x10/+0x18.
// Same layout as detail/CCmdTargetEventsSupport.h, which CCmdTarget::OnEvent
// reads; kept local because that header is not included here.
struct SiteEvent {
    int           m_eventKind;      // +0x00 event / propRequest / propChanged / propDSCNotify
    DISPID        m_dispid;         // +0x04
    DISPPARAMS*   m_pDispParams;    // +0x08
    EXCEPINFO*    m_pExcepInfo;     // +0x10
    UINT*         m_puArgError;     // +0x18
    BOOL          m_bPropChanged;   // +0x20 (no retail builder in this file writes it)
    HRESULT       m_hResult;        // +0x24
    int           m_nDSCState;      // +0x28
    int           m_nDSCReason;     // +0x2c
};
static_assert(offsetof(SiteEvent, m_dispid) == 0x04, "AFX_EVENT::m_dispid");
static_assert(offsetof(SiteEvent, m_pDispParams) == 0x08, "AFX_EVENT::m_pDispParams");
static_assert(offsetof(SiteEvent, m_pExcepInfo) == 0x10, "AFX_EVENT::m_pExcepInfo");
static_assert(offsetof(SiteEvent, m_puArgError) == 0x18, "AFX_EVENT::m_puArgError");
static_assert(offsetof(SiteEvent, m_hResult) == 0x24, "AFX_EVENT::m_hResult");
static_assert(offsetof(SiteEvent, m_nDSCState) == 0x28, "AFX_EVENT::m_nDSCState");
static_assert(offsetof(SiteEvent, m_nDSCReason) == 0x2c, "AFX_EVENT::m_nDSCReason");
static_assert(sizeof(SiteEvent) == 0x30, "AFX_EVENT size");

SiteEvent MakeSiteEvent(int kind, DISPID dispid) {
    SiteEvent e;
    e.m_eventKind = kind;
    e.m_dispid = dispid;
    e.m_pDispParams = nullptr;
    e.m_pExcepInfo = nullptr;
    e.m_puArgError = nullptr;
    e.m_bPropChanged = FALSE;
    e.m_hResult = S_OK;
    e.m_nDSCState = 0;   // dscNoState
    e.m_nDSCReason = 0;  // dscNoReason
    return e;
}

// CDataSourceControl as COleControlSite's notification sinks touch it.  The
// layout and the vtable slot order are those pinned in core/db/
// CDataSourceControl.cpp (retail vftable mfc140u 0x18032b4d0, whose order
// OpenMFC's g_dataSourceControlVtbl reproduces):
//   +0x88 m_bUpdateInProgress, +0xa0 m_pRowset (CRowset, m_hRow at +0x18);
//   slot 2 BindProp(CDataBoundProperty*, BOOL), slot 3 BindProp(COleControlSite*,
//   BOOL), slot 4 BindColumns, slot 5 UpdateControls, slot 6 UpdateCursor.
struct SiteDscView {
    void** vfptr;
    BYTE   m_reserved_08[0x80];
    DWORD  m_bUpdateInProgress;   // +0x88
    DWORD  m_reserved_8c;
    void*  m_reserved_90[2];
    BYTE*  m_pRowset;             // +0xa0
};
static_assert(offsetof(SiteDscView, m_bUpdateInProgress) == 0x88, "CDataSourceControl +0x88");
static_assert(offsetof(SiteDscView, m_pRowset) == 0xa0, "CDataSourceControl +0xa0");
constexpr size_t kRowsetHRowOffset = 0x18;   // CRowset::m_hRow, asserted in CDataSourceControl.cpp

using DscBindPropFn = void (MS_ABI*)(void*, void*, int);
using DscNoArgFn = long (MS_ABI*)(void*);
using DscVoidFn = void (MS_ABI*)(void*);

void DscBindPropProperty(void* pDsc, void* pProperty, int bBind) {   // slot 2
    reinterpret_cast<DscBindPropFn>(static_cast<SiteDscView*>(pDsc)->vfptr[2])(pDsc, pProperty, bBind);
}
void DscBindPropSite(void* pDsc, void* pSite, int bBind) {           // slot 3
    reinterpret_cast<DscBindPropFn>(static_cast<SiteDscView*>(pDsc)->vfptr[3])(pDsc, pSite, bBind);
}
void DscBindColumns(void* pDsc) {                                    // slot 4
    reinterpret_cast<DscVoidFn>(static_cast<SiteDscView*>(pDsc)->vfptr[4])(pDsc);
}
long DscUpdateControls(void* pDsc) {                                 // slot 5
    return reinterpret_cast<DscNoArgFn>(static_cast<SiteDscView*>(pDsc)->vfptr[5])(pDsc);
}
long DscUpdateCursor(void* pDsc) {                                   // slot 6
    return reinterpret_cast<DscNoArgFn>(static_cast<SiteDscView*>(pDsc)->vfptr[6])(pDsc);
}

void* SiteDataSourceControl(COleControlSite* pSite) {
    return pSite->m_pDataSourceControl;
}

// The owner of an MFC nested interface part: retail METHOD_PROLOGUE subtracts
// the part's fixed offset (table in the nested-interface banner below).
COleControlSite* SiteFromPart(void* pPart, size_t offset) {
    return reinterpret_cast<COleControlSite*>(static_cast<char*>(pPart) - offset);
}

HWND SiteContainerHwnd(COleControlSite* pSite) {
    // retail: m_pCtrlCont(+0x40)->m_pWnd(+0x40)->m_hWnd(+0x40), no null checks
    return GetSiteParentWindow(pSite);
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
void SetOccContainerFocusSite(COleControlContainer* pCont, COleControlSite* pSite);
} } }

// Symbol: ??0COleControlSite@@QEAA@PEAVCOleControlContainer@@@Z
namespace { void InitializeOleControlSiteInterfaces(COleControlSite* self); }

extern "C" COleControlSite* MS_ABI impl___0COleControlSite__QEAA_PEAVCOleControlContainer___Z(
    COleControlSite* pThis, COleControlContainer* pCtrlCont) {
    return pThis ? ::new(pThis) COleControlSite(pCtrlCont) : nullptr;
}
COleControlSite::COleControlSite(COleControlContainer* pCtrlCont)
    : m_pCtrlCont(pCtrlCont) {
    InitializeOleControlSiteInterfaces(this);
    m_ctlInfo.cb = sizeof(m_ctlInfo);
}
namespace {

void ReleaseControl(COleControlSite* site) {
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
    site->Deactivate();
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
        object->Close(OLECLOSE_NOSAVE);
        object->SetClientSite(nullptr);
        object->Release();
    }
}

} // namespace

COleControlSite::~COleControlSite() {
    ReleaseControl(this);
    RemoveSiteExtra(this);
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
    if (m_pCtrlCont && m_pCtrlCont->DeleteSite(this)) return TRUE;
    ReleaseControl(this);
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
    HRESULT hr = SitePutPropertyV(this, id, type, args);
    va_end(args);
    return SUCCEEDED(hr);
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
    TryInvokeHelperV(id, flags, type, value, info, args);
}
HRESULT COleControlSite::TryInvokeHelperV(DISPID dwDispID, WORD wFlags, VARTYPE vtRet,
                                           void* pvRet, const BYTE* pbParamInfo, va_list argList) {
    if (!m_lpDispatch && m_pObject) m_pObject->QueryInterface(IID_PPV_ARGS(&m_lpDispatch));
    if (!m_lpDispatch) return E_NOINTERFACE;

    int cParams = CountDispatchParams(pbParamInfo);
    std::vector<VARIANTARG> params(static_cast<size_t>(cParams));
    for (int i = 0; i < cParams; ++i) {
        HRESULT hr = MakeDispatchVariant(static_cast<VARTYPE>(pbParamInfo[i]), &argList, &params[static_cast<size_t>(i)]);
        if (FAILED(hr)) {
            for (int j = 0; j < i; ++j) VariantClear(&params[static_cast<size_t>(j)]);
            return hr;
        }
    }

    std::vector<VARIANTARG> reversed(static_cast<size_t>(cParams));
    for (int i = 0; i < cParams; ++i) {
        reversed[static_cast<size_t>(i)] = params[static_cast<size_t>(cParams - i - 1)];
    }

    DISPPARAMS dispParams = {};
    dispParams.cArgs = cParams;
    dispParams.rgvarg = cParams ? reversed.data() : nullptr;
    DISPID dispidNamed = DISPID_PROPERTYPUT;
    if (wFlags & (DISPATCH_PROPERTYPUT | DISPATCH_PROPERTYPUTREF)) {
        dispParams.cNamedArgs = 1;
        dispParams.rgdispidNamedArgs = &dispidNamed;
    }

    VARIANT result;
    VariantInit(&result);
    EXCEPINFO excep = {};
    UINT argErr = 0;
    HRESULT hr = m_lpDispatch->Invoke(dwDispID, IID_NULL, LOCALE_USER_DEFAULT, wFlags,
                                      &dispParams, &result, &excep, &argErr);

    for (int i = 0; i < cParams; ++i) {
        reversed[static_cast<size_t>(i)].vt = VT_EMPTY;
        VariantClear(&params[static_cast<size_t>(i)]);
    }

    if (FAILED(hr)) {
        if (excep.bstrDescription) SysFreeString(excep.bstrDescription);
        if (excep.bstrSource) SysFreeString(excep.bstrSource);
        if (excep.bstrHelpFile) SysFreeString(excep.bstrHelpFile);
        VariantClear(&result);
        return hr;
    }

    if (vtRet != VT_EMPTY && vtRet != VT_VARIANT && vtRet != result.vt)
        hr = ::VariantChangeType(&result, &result, 0, vtRet);
    if (SUCCEEDED(hr) && vtRet == VT_BSTR && pvRet)
        *static_cast<CString*>(pvRet) = result.bstrVal ? result.bstrVal : L"";
    else if (SUCCEEDED(hr))
        hr = CopyDispatchResult(vtRet, pvRet, &result);
    VariantClear(&result);
    return hr;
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
    const BOOL wasDisabled = !IsWindowEnabled();
    if (enable) m_dwStyle &= ~WS_DISABLED;
    else m_dwStyle |= WS_DISABLED;
    SafeSetProperty(DISPID_ENABLED, VT_BOOL, enable);
    if (m_hWnd) ::EnableWindow(m_hWnd, enable);
    return wasDisabled;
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
    const GUID& clsid = *reinterpret_cast<const GUID*>(
        reinterpret_cast<const BYTE*>(&creationInfo) + 0x10);
    return pThis->CreateControlCommon(pWndCtrl, clsid, creationInfo, nullptr, dwStyle, ppt, psize, nID,
        nullptr, FALSE, nullptr);
}

// COleControlSite::CreateControl(CWnd*, REFCLSID, ...) — mfc140u 0x239b30
// builds a default CControlCreationInfo on the stack (m_hk = NullHandle (2) at
// +0x00, m_nHandle = 0 at +0x08; the CLSID at +0x10 is left unwritten) and
// forwards every argument to CreateControlCommon (vtable slot 0x198).  The
// local record follows the layout pinned in detail/CControlCreationInfoSupport.h;
// its unread CLSID is zeroed here.
extern "C" long MS_ABI impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const GUID& clsid, const wchar_t* lpszWindowName,
    DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID, CFile* pPersist,
    BOOL bStorage, wchar_t* bstrLicKey) {
    struct CreationInfoRecord {
        int m_hk;
        int m_pad;
        INT_PTR m_nHandle;
        CLSID m_clsid;
    };
    static_assert(offsetof(CreationInfoRecord, m_nHandle) == 0x08, "CControlCreationInfo::m_nHandle");
    static_assert(offsetof(CreationInfoRecord, m_clsid) == 0x10, "CControlCreationInfo::m_clsid");
    static_assert(sizeof(CreationInfoRecord) == 0x20, "CControlCreationInfo size");
    CreationInfoRecord info = {};
    info.m_hk = 2;   // CControlCreationInfo::NullHandle
    info.m_nHandle = 0;
    return pThis->CreateControlCommon(pWndCtrl, clsid, *reinterpret_cast<const CControlCreationInfo*>(&info),
        lpszWindowName, dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey);
}

// Symbol: ?GetProperty@COleControlSite@@UEBAXJGPEAX@Z
// COleControlSite::GetProperty() — retail vtable slot 0xe8 (0x239d70); the
// other members of this class reach the control's property through it.  It is
// the same lookup OpenMFC's C++ COleControlSite::GetProperty performs
// (InvokeHelper with DISPATCH_PROPERTYGET), which is defined in this file.
extern "C" void MS_ABI impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z(
    COleControlSite* pThis, long dispid, unsigned short vtProp, void* pvProp) {
    if (!pThis) return;
    pThis->COleControlSite::GetProperty(dispid, static_cast<VARTYPE>(vtProp), pvProp);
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
    void* pThis, long dispid, unsigned short vtProp, const wchar_t* lpszFieldName, void* pDSCWnd) {
    COleControlSite* pSite = static_cast<COleControlSite*>(pThis);
    COleControlSite& tail = *pSite;
    if (tail.m_pDSCSiteOrRowSource) {
        COleControlSite* pOld = static_cast<COleControlSite*>(tail.m_pDSCSiteOrRowSource);
        DscBindPropSite(SiteDataSourceControl(pOld), pSite, FALSE);
        DscBindColumns(SiteDataSourceControl(pOld));
        tail.m_pDSCSiteOrRowSource = nullptr;
    }
    if (!pDSCWnd) return;
    COleControlSite* pDscSite = static_cast<CWnd*>(pDSCWnd)->m_pCtrlSite;
    if (!pDscSite) return;
    impl__EnableDSC_COleControlSite__UEAAXXZ(pDscSite);
    tail.m_pDSCSiteOrRowSource = pDscSite;
    tail.m_defdispid = dispid;
    tail.m_dwType = vtProp;
    pSite->m_strDataField = lpszFieldName ? lpszFieldName : L"";
    DscBindPropSite(SiteDataSourceControl(pDscSite), pSite, TRUE);
    DscBindColumns(SiteDataSourceControl(pDscSite));
}

// COleControlSite::BindProperty() — mfc140u 0x23c170.  The bound-property
// list head is m_pBindings (+0xe0), whose nodes are 0x28-byte
// CDataBoundProperty records (layout pinned in core/ole/CDataBoundProperty.cpp:
// m_pClientSite +0x00, m_ctlid +0x08, m_dispid +0x0c, m_pDSCSite +0x10,
// m_bIsDirty +0x1c, m_pNext +0x20).
//   if (pWndDSC && dispid != DISPID_UNKNOWN (-1)) {
//       node = new CDataBoundProperty(m_pBindings, dispid, 0);   // inlined ctor
//       m_pBindings = node;
//       node->m_pDSCSite = pWndDSC->m_pCtrlSite(CWnd+0xd0);
//       node->m_pClientSite = this;
//       node->m_pDSCSite->EnableDSC();                              // slot 0x178
//       node->m_pDSCSite->m_pDataSourceControl(+0xd8)->BindProp(node, TRUE);  // slot 2
//   } else {
//       walk m_pBindings for the first node with (dispid == -1 || node->m_dispid
//       == dispid) && (!pWndDSC || node->m_pDSCSite == pWndDSC->m_pCtrlSite);
//       unlink it; if (node->m_pDSCSite && its m_pDataSourceControl)
//           ->BindProp(node, FALSE);                                // slot 2
//       operator delete(node, 0x28);
//   }
extern "C" void MS_ABI impl__BindProperty_COleControlSite__UEAAXJPEAVCWnd___Z(
    void* pThis, long dispid, void* pDSCWnd) {
    struct BoundPropertyNode {
        COleControlSite* m_pClientSite;
        WORD m_ctlid;
        DISPID m_dispid;
        COleControlSite* m_pDSCSite;
        BOOL m_bOwnXferOut;
        BOOL m_bIsDirty;
        BoundPropertyNode* m_pNext;
    };
    static_assert(offsetof(BoundPropertyNode, m_ctlid) == 0x08, "CDataBoundProperty::m_ctlid");
    static_assert(offsetof(BoundPropertyNode, m_dispid) == 0x0c, "CDataBoundProperty::m_dispid");
    static_assert(offsetof(BoundPropertyNode, m_pDSCSite) == 0x10, "CDataBoundProperty::m_pDSCSite");
    static_assert(offsetof(BoundPropertyNode, m_bIsDirty) == 0x1c, "CDataBoundProperty::m_bIsDirty");
    static_assert(offsetof(BoundPropertyNode, m_pNext) == 0x20, "CDataBoundProperty::m_pNext");
    static_assert(sizeof(BoundPropertyNode) == 0x28, "CDataBoundProperty size");

    COleControlSite* pSite = static_cast<COleControlSite*>(pThis);
    void*& head = pSite->m_pBindings;
    CWnd* pWnd = static_cast<CWnd*>(pDSCWnd);
    if (pWnd && dispid != -1) {
        BoundPropertyNode* node = static_cast<BoundPropertyNode*>(impl___2_YAPEAX_K_Z(0x28));
        if (!node) return;
        node->m_ctlid = 0;
        node->m_pDSCSite = nullptr;
        node->m_bIsDirty = FALSE;
        node->m_pNext = static_cast<BoundPropertyNode*>(head);
        node->m_pClientSite = nullptr;
        node->m_dispid = dispid;
        head = node;
        node->m_pDSCSite = pWnd->m_pCtrlSite;
        node->m_pClientSite = pSite;
        impl__EnableDSC_COleControlSite__UEAAXXZ(node->m_pDSCSite);
        DscBindPropProperty(SiteDataSourceControl(node->m_pDSCSite), node, TRUE);
        return;
    }
    BoundPropertyNode* prev = nullptr;
    for (BoundPropertyNode* node = static_cast<BoundPropertyNode*>(head); node; node = node->m_pNext) {
        if ((dispid == -1 || node->m_dispid == dispid) &&
            (!pWnd || node->m_pDSCSite == pWnd->m_pCtrlSite)) {
            if (prev) prev->m_pNext = node->m_pNext;
            else head = node->m_pNext;
            if (node->m_pDSCSite) {
                void* pDsc = SiteDataSourceControl(node->m_pDSCSite);
                if (pDsc) DscBindPropProperty(pDsc, node, FALSE);
            }
            impl___3_YAXPEAX_Z(node);
            return;
        }
        prev = node;
    }
}

// Symbol: ?ConnectSink@COleControlSite@@IEAAKAEBU_GUID@@PEAUIUnknown@@@Z
// COleControlSite::ConnectSink() — retail 0x239400:
//   m_pObject(+0x80)->QueryInterface(IID_IConnectionPointContainer) (the GUID
//   at 0x2d7bf8 is B196B284-BAB4-101A-B69C-00AA00341D07), then
//   FindConnectionPoint(iid) (slot 4) and Advise(pUnkSink, &cookie) (slot 5).
//   The cookie slot starts at zero, so a failed FindConnectionPoint or Advise
//   yields 0.  Both interfaces are released before returning.
extern "C" unsigned long MS_ABI impl__ConnectSink_COleControlSite__IEAAKAEBU_GUID__PEAUIUnknown___Z(
    COleControlSite* pThis, const GUID* piid, IUnknown* pUnkSink) {
    if (!pThis || !piid) return 0;
    IConnectionPointContainer* pCPC =
        SiteQueryObject<IConnectionPointContainer>(pThis, IID_IConnectionPointContainer);
    if (!pCPC) return 0;
    DWORD dwCookie = 0;
    IConnectionPoint* pCP = nullptr;
    if (SUCCEEDED(pCPC->FindConnectionPoint(*piid, &pCP)) && pCP) {
        pCP->Advise(pUnkSink, &dwCookie);
        pCP->Release();
    }
    pCPC->Release();
    return dwCookie;
}

extern "C" long MS_ABI impl__CreateControlCommon_COleControlSite__MEAAJPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const GUID& clsid,
    const CControlCreationInfo& creationInfo, const wchar_t* lpszWindowName,
    DWORD dwStyle, const POINT* ppt, const SIZE* psize, UINT nID, CFile* pPersist,
    BOOL bStorage, wchar_t* bstrLicKey) {
    if (!pThis || !ppt) return E_POINTER;
    const auto kind = *reinterpret_cast<const int*>(&creationInfo);
    HRESULT hr = kind == 2 ? pThis->CreateOrLoad(clsid, pPersist, bStorage, bstrLicKey)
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
        HDC screen = ::GetDC(nullptr);
        extent.cx = ::MulDiv(extent.cx, screen ? ::GetDeviceCaps(screen, LOGPIXELSX) : 96, 2540);
        extent.cy = ::MulDiv(extent.cy, screen ? ::GetDeviceCaps(screen, LOGPIXELSY) : 96, 2540);
        if (screen) ::ReleaseDC(nullptr, screen);
    }
    pThis->m_rect = {ppt->x, ppt->y, ppt->x + extent.cx, ppt->y + extent.cy};
    pThis->m_dwStyleMask = WS_TABSTOP | WS_GROUP;
    if (pThis->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON) pThis->m_dwStyleMask |= BS_DEFPUSHBUTTON;
    if (pThis->m_dwMiscStatus & OLEMISC_INVISIBLEATRUNTIME) dwStyle &= ~WS_VISIBLE;
    pThis->m_dwStyle = pThis->m_dwStyleMask & dwStyle;
    if (!pThis->m_lpDispatch) pThis->m_pObject->QueryInterface(IID_PPV_ARGS(&pThis->m_lpDispatch));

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
    if (psize) impl__SetExtent_COleControlSite__IEAAHXZ(pThis);
    hr = pThis->m_pObject->QueryInterface(IID_PPV_ARGS(&pThis->m_pInPlaceObject));
    if (SUCCEEDED(hr)) {
        const RECT actual = pThis->m_rect;
        const bool hidden = !(dwStyle & WS_VISIBLE);
        if (hidden) ::OffsetRect(&pThis->m_rect, -32000, -32000);
        hr = pThis->DoVerb(OLEIVERB_INPLACEACTIVATE);
        if (hidden) {
            if (SUCCEEDED(hr)) pThis->DoVerb(OLEIVERB_HIDE);
            pThis->m_rect = actual;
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
    if (pThis->m_hWnd) ::SetWindowLongPtrW(pThis->m_hWnd, GWLP_ID, nID);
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
    ::OleSetContainedObject(object, TRUE);
    return quick ? S_FALSE : S_OK;
}

// Symbol: ?CreateOrLoad@COleControlSite@@MEAAJAEBVCControlCreationInfo@@@Z
// COleControlSite::CreateOrLoad(const CControlCreationInfo&) — retail 0x238d40
// (mfc140u.dll 0x23a740) is exactly two instructions:
//   mov $0x8000ffff,%eax ; ret
// i.e. an unconditional E_UNEXPECTED, with the creation info never read.  A
// derived site is expected to override it; the base never creates anything.
extern "C" long MS_ABI impl__CreateOrLoad_COleControlSite__MEAAJAEBVCControlCreationInfo___Z(
    COleControlSite* pThis, const CControlCreationInfo& creationInfo) {
    (void)pThis; (void)creationInfo;
    return static_cast<long>(0x8000FFFFL);  // E_UNEXPECTED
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
// COleControlSite::DisconnectSink() — retail 0x2394c0: a zero cookie returns
// immediately; otherwise QueryInterface(IID_IConnectionPointContainer) on
// m_pObject(+0x80), FindConnectionPoint(iid) (slot 4) and Unadvise(cookie)
// (slot 6), releasing both interfaces.
extern "C" void MS_ABI impl__DisconnectSink_COleControlSite__IEAAXAEBU_GUID__K_Z(
    COleControlSite* pThis, const GUID* piid, unsigned long dwCookie) {
    if (!dwCookie || !pThis || !piid) return;
    IConnectionPointContainer* pCPC =
        SiteQueryObject<IConnectionPointContainer>(pThis, IID_IConnectionPointContainer);
    if (!pCPC) return;
    IConnectionPoint* pCP = nullptr;
    if (SUCCEEDED(pCPC->FindConnectionPoint(*piid, &pCP)) && pCP) {
        pCP->Unadvise(dwCookie);
        pCP->Release();
    }
    pCPC->Release();
}

extern "C" long MS_ABI impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(
    COleControlSite* pThis, long nVerb, MSG* lpMsg) {
    if (!pThis || !pThis->m_pObject) return E_UNEXPECTED;
    HWND parent = GetSiteParentWindow(pThis);
    if (!parent) return E_UNEXPECTED;
    return pThis->m_pObject->DoVerb(nVerb, lpMsg, ControlClientSite(pThis), 0, parent, &pThis->m_rect);
}

// Symbol: ?EnableDSC@COleControlSite@@UEAAXXZ
// Retail mfc140u.dll RVA 0x23c000 returns if the site's +0xd8 pointer is
// already set; otherwise it allocates 0xb8 bytes, constructs
// CDataSourceControl with the site when allocation succeeds, stores the
// pointer, then calls Initialize even if allocation returned null. OpenMFC has
// the CDataSourceControl constructor/destructor thunks, but no +0xd8 site
// member, so SiteExtra holds the association. Its existing Initialize thunk is
// still a stub; this reproduces EnableDSC's allocation/construction/dispatch
// path without claiming the data-source initialization itself is implemented.
// This wrapper also returns for a null pThis, whereas retail dereferences it.
extern "C" void MS_ABI impl__EnableDSC_COleControlSite__UEAAXXZ(void* pThis) {
    if (!pThis) return;
    SiteExtra& extra = SiteExtraOf(static_cast<COleControlSite*>(pThis));
    if (extra.dataSourceControl) return;

    void* pDataSourceControl = impl___2_YAPEAX_K_Z(0xb8);
    if (pDataSourceControl) {
        impl___0CDataSourceControl__QEAA_PEAVCOleControlSite___Z(pDataSourceControl, pThis);
        extra.dataSourceControl = pDataSourceControl;
        static_cast<COleControlSite*>(pThis)->m_pDataSourceControl = pDataSourceControl;
    }
    impl__Initialize_CDataSourceControl__QEAAJXZ(pDataSourceControl);
}

// Symbol: ?FreezeEvents@COleControlSite@@QEAAXH@Z
// COleControlSite::FreezeEvents() — retail 0x2399c0: QueryInterface
// IID_IOleControl (GUID at 0x2d7c38 = B196B288-BAB4-101A-B69C-00AA00341D07) on
// m_pObject(+0x80), then IOleControl::FreezeEvents(bFreeze) (vtable slot 6 =
// 0x30) and Release.
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bFreeze) {
    IOleControl* pControl = SiteQueryObject<IOleControl>(pThis, IID_IOleControl);
    if (!pControl) return;
    pControl->FreezeEvents(bFreeze);
    pControl->Release();
}

// Symbol: ?GetControlInfo@COleControlSite@@IEAAXXZ
extern "C" void MS_ABI impl__GetControlInfo_COleControlSite__IEAAXXZ(COleControlSite* pThis) {
    if (!pThis) return;
    CONTROLINFO& info = pThis->m_ctlInfo;
    memset(&info, 0, sizeof(info));
    info.cb = sizeof(CONTROLINFO);
    IOleControl* pControl = SiteQueryObject<IOleControl>(pThis, IID_IOleControl);
    if (!pControl) return;
    pControl->GetControlInfo(&info);
    pControl->Release();
}

// Symbol: ?GetCursor@COleControlSite@@IEAAJJPEAPEAUIUnknown@@PEAPEAX@Z
// Not implemented.  Retail 0x23e8f0 (mfc140u.dll 0x2402f0) clears *ppReserved,
// walks the bound-property list at +0xe0 for the node whose dispid (node+0x0c)
// matches, and on a hit stores CDataBoundProperty::GetCursor() (0x23e880) into
// *ppUnkCursor.  It returns 0 on every path, and on a miss it leaves
// *ppUnkCursor untouched.  OpenMFC has no bound-property list, so the miss
// path is the only one reachable; *ppUnkCursor is cleared here rather than
// left undefined, which is the one deliberate departure from retail.
extern "C" long MS_ABI impl__GetCursor_COleControlSite__IEAAJJPEAPEAUIUnknown__PEAPEAX_Z(
    void* pThis, long dispid, IUnknown** ppUnkCursor, void** ppReserved) {
    (void)pThis; (void)dispid;
    if (ppReserved) *ppReserved = nullptr;   // retail clears this out-parameter first
    if (ppUnkCursor) *ppUnkCursor = nullptr; // see the note above: retail does not
    return S_OK;                             // retail returns 0 on every path
}

// Symbol: ?GetDefBtnCode@COleControlSite@@QEAAKXZ
// COleControlSite::GetDefBtnCode() — retail 0x239340:
//   if (!(m_dwMiscStatus(+0xb0) & OLEMISC_ACTSLIKEBUTTON)) return 0;
//   return ((~m_dwStyle(+0xac) & 1) + 1) << 4;
// i.e. DLGC_DEFPUSHBUTTON (0x10) when BS_DEFPUSHBUTTON is set in m_dwStyle and
// DLGC_UNDEFPUSHBUTTON (0x20) when it is not.
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COleControlSite__QEAAKXZ(COleControlSite* pThis) {
    if (!pThis) return 0;
    if (!(SiteMiscStatus(pThis) & OLEMISC_ACTSLIKEBUTTON)) return 0;
    return (pThis->m_dwStyle & BS_DEFPUSHBUTTON) ? DLGC_DEFPUSHBUTTON : DLGC_UNDEFPUSHBUTTON;
}

// Symbol: ?GetDlgCtrlID@COleControlSite@@UEBAHXZ
extern "C" int MS_ABI impl__GetDlgCtrlID_COleControlSite__UEBAHXZ(COleControlSite* pThis) {
    return static_cast<int>(SiteControlId(pThis));
}

// Symbol: ?GetEventIID@COleControlSite@@QEAAHPEAU_GUID@@@Z
// COleControlSite::GetEventIID() — retail 0x239570:
//   *pIID = GUID_NULL;
//   if IProvideClassInfo2 (0x2d7c28 = A6BC3AC0-DBAA-11CE-9DE3-00AA004BB851) is
//       available, call GetGUID(GUIDKIND_DEFAULT_SOURCE_DISP_IID, pIID) (slot 4);
//   if that left a non-null GUID (memcmp against GUID_NULL) return TRUE;
//   otherwise fall back to IProvideClassInfo (0x2d7c18 = B196B283-...):
//       GetClassInfo -> ITypeInfo::GetTypeAttr, scan cImplTypes (TYPEATTR+0x34)
//       for the first implemented type whose GetImplTypeFlags(i) & 7 == 3
//       (IMPLTYPEFLAG_FDEFAULT|IMPLTYPEFLAG_FSOURCE), then
//       GetRefTypeOfImplType -> GetRefTypeInfo -> GetTypeAttr and copy that
//       type's guid into *pIID.  Only the first matching entry is examined.
//   The result is again memcmp'd against GUID_NULL to build the BOOL return.
extern "C" int MS_ABI impl__GetEventIID_COleControlSite__QEAAHPEAU_GUID___Z(
    COleControlSite* pThis, GUID* pIID) {
    if (!pIID) return FALSE;
    memset(pIID, 0, sizeof(GUID));
    if (!pThis || !pThis->m_lpObject) return FALSE;

    IProvideClassInfo2* pPCI2 = SiteQueryObject<IProvideClassInfo2>(pThis, IID_IProvideClassInfo2);
    if (pPCI2) {
        pPCI2->GetGUID(GUIDKIND_DEFAULT_SOURCE_DISP_IID, pIID);
        pPCI2->Release();
    }
    static const GUID kNullGuid = { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    if (memcmp(pIID, &kNullGuid, sizeof(GUID)) != 0) return TRUE;

    IProvideClassInfo* pPCI = SiteQueryObject<IProvideClassInfo>(pThis, IID_IProvideClassInfo);
    if (!pPCI) return FALSE;
    ITypeInfo* pClassInfo = nullptr;
    if (SUCCEEDED(pPCI->GetClassInfo(&pClassInfo)) && pClassInfo) {
        TYPEATTR* pAttr = nullptr;
        if (SUCCEEDED(pClassInfo->GetTypeAttr(&pAttr)) && pAttr) {
            for (UINT i = 0; i < pAttr->cImplTypes; ++i) {
                int flags = 0;
                if (FAILED(pClassInfo->GetImplTypeFlags(static_cast<UINT>(i), &flags))) continue;
                if ((flags & 7) != (IMPLTYPEFLAG_FDEFAULT | IMPLTYPEFLAG_FSOURCE)) continue;
                HREFTYPE href = 0;
                ITypeInfo* pEventInfo = nullptr;
                if (SUCCEEDED(pClassInfo->GetRefTypeOfImplType(static_cast<UINT>(i), &href)) &&
                    SUCCEEDED(pClassInfo->GetRefTypeInfo(href, &pEventInfo)) && pEventInfo) {
                    TYPEATTR* pEventAttr = nullptr;
                    if (SUCCEEDED(pEventInfo->GetTypeAttr(&pEventAttr)) && pEventAttr) {
                        *pIID = pEventAttr->guid;
                        pEventInfo->ReleaseTypeAttr(pEventAttr);
                    }
                    pEventInfo->Release();
                }
                break;
            }
            pClassInfo->ReleaseTypeAttr(pAttr);
        }
        pClassInfo->Release();
    }
    pPCI->Release();
    return memcmp(pIID, &kNullGuid, sizeof(GUID)) != 0;
}

// Symbol: ?GetExStyle@COleControlSite@@UEBAKXZ
// COleControlSite::GetExStyle() — retail 0x239f10:
//   DWORD ex = ::GetWindowLong(m_hWnd(+0x48), GWL_EXSTYLE);
//   short appearance = 0;
//   GetProperty(DISPID_APPEARANCE, VT_I2, &appearance);   // vtable slot 0xe8
//   if (appearance == 1) ex |= 0x200;                     // WS_EX_CLIENTEDGE
//   return ex;
extern "C" unsigned long MS_ABI impl__GetExStyle_COleControlSite__UEBAKXZ(COleControlSite* pThis) {
    if (!pThis) return 0;
    DWORD dwExStyle = static_cast<DWORD>(::GetWindowLongW(pThis->m_hWnd, GWL_EXSTYLE));
    short nAppearance = 0;
    pThis->GetProperty(DISPID_APPEARANCE, VT_I2, &nAppearance);
    if (nAppearance == 1) dwExStyle |= WS_EX_CLIENTEDGE;
    return dwExStyle;
}

// Symbol: ?GetStyle@COleControlSite@@UEBAKXZ
extern "C" unsigned long MS_ABI impl__GetStyle_COleControlSite__UEBAKXZ(COleControlSite* pThis) {
    if (!pThis) return 0;
    DWORD dwStyle = pThis->m_dwStyle;
    if (pThis->m_hWnd) {
        dwStyle |= static_cast<DWORD>(::GetWindowLongW(pThis->m_hWnd, GWL_STYLE)) &
                   static_cast<DWORD>(WS_VISIBLE | WS_DISABLED);
    }
    BOOL bEnabled = TRUE;
    pThis->GetProperty(DISPID_ENABLED, VT_BOOL, &bEnabled);
    if (bEnabled) {
        dwStyle &= ~static_cast<DWORD>(WS_DISABLED);
    } else {
        dwStyle |= static_cast<DWORD>(WS_DISABLED);
    }
    short nBorder = 0;
    pThis->GetProperty(DISPID_BORDERSTYLE, VT_I2, &nBorder);
    if (nBorder == 1) dwStyle |= static_cast<DWORD>(WS_BORDER);
    return dwStyle;
}

extern "C" void MS_ABI impl__GetWindowTextW_COleControlSite__UEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleControlSite* pThis, CString* pString) {
    if (!pThis || !pString) return;
    pString->Empty();
    pThis->GetProperty(DISPID_CAPTION, VT_BSTR, pString);
    if (pString->IsEmpty()) pThis->GetProperty(DISPID_TEXT, VT_BSTR, pString);
}

// Symbol: ?IsDefaultButton@COleControlSite@@QEAAHXZ
// COleControlSite::IsDefaultButton() — retail 0x239320:
//   (m_dwMiscStatus(+0xb0) & OLEMISC_ACTSLIKEBUTTON) &&
//   (m_dwStyle(+0xac) & BS_DEFPUSHBUTTON)
extern "C" int MS_ABI impl__IsDefaultButton_COleControlSite__QEAAHXZ(COleControlSite* pThis) {
    if (!pThis) return FALSE;
    if (!(SiteMiscStatus(pThis) & OLEMISC_ACTSLIKEBUTTON)) return FALSE;
    return (pThis->m_dwStyle & BS_DEFPUSHBUTTON) ? TRUE : FALSE;
}

// Symbol: ?IsMatchingMnemonic@COleControlSite@@QEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    if (!pThis || !pMsg) return FALSE;
    const CONTROLINFO& info = pThis->m_ctlInfo;
    if (info.cAccel == 0 || info.hAccel == nullptr) return FALSE;
    std::vector<ACCEL> accel(static_cast<size_t>(info.cAccel));
    int nCopied = ::CopyAcceleratorTableW(info.hAccel, accel.data(), info.cAccel);
    const BYTE want = (pMsg->message == WM_SYSCHAR) ? static_cast<BYTE>(FALT) : static_cast<BYTE>(0);
    for (int i = 0; i < nCopied; ++i) {
        if (static_cast<BYTE>(accel[static_cast<size_t>(i)].fVirt & ~static_cast<BYTE>(FNOINVERT)) != want) continue;
        if (accel[static_cast<size_t>(i)].key == static_cast<WORD>(pMsg->wParam)) return TRUE;
    }
    return FALSE;
}

// Symbol: ?IsWindowEnabled@COleControlSite@@UEBAHXZ
// COleControlSite::IsWindowEnabled() — retail 0x23a3f0:
//   int enabled = 1;
//   if (*(int*)(this+0xb4) == 0) enabled = ::IsWindowEnabled(m_hWnd(+0x48));
//   GetProperty(DISPID_ENABLED, VT_BOOL, &enabled);   // vtable slot 0xe8
//   return enabled;                                   // the raw 4-byte slot
// The scratch slot really is a 4-byte int seeded with 1 (0x23a3f9), and
// GetProperty is asked for VT_BOOL (r8d == 0xb at 0x23a41b); the slot is
// returned verbatim, with no normalisation of its own.  The dispatch-result
// copy that fills it was decoded: COleControlSite::GetProperty (0x239d70)
// -> InvokeHelper (slot 0xe0) -> InvokeHelperV (0x239bf0) -> the shared
// COleDispatchDriver::InvokeHelperV (0x250ef0), whose VT_BOOL return arm at
// 0x251568 is `cmp %si,0x58(%rsp); setne %cl; mov %ecx,(pvRet)` -- a full
// 4-byte 0 or 1, not 0xFFFF -- after the result has been coerced to the
// requested VARTYPE by VariantChangeType (oleaut32 ordinal 12, called at
// 0x2514a4).  So retail's return is 0 or 1 and this body matches it.  One
// difference does survive, and it is not in this file: OpenMFC's shared
// CopyDispatchResult (detail/OlecoreSupport.cpp) neither coerces nor uses
// retail's `!= 0` test -- it compares the raw boolVal against VARIANT_TRUE --
// so a control answering VARIANT_BOOL 1 reads as FALSE here and TRUE in
// retail.  As in GetStyle, the +0xb4 windowless-active flag is replaced by
// "the site has a window".
extern "C" int MS_ABI impl__IsWindowEnabled_COleControlSite__UEBAHXZ(COleControlSite* pThis) {
    if (!pThis) return FALSE;
    BOOL bEnabled = TRUE;
    if (pThis->m_hWnd) bEnabled = ::IsWindowEnabled(pThis->m_hWnd);
    pThis->GetProperty(DISPID_ENABLED, VT_BOOL, &bEnabled);
    return bEnabled ? TRUE : FALSE;
}

// Symbol: ?ModifyStyle@COleControlSite@@UEAAHKKI@Z
extern "C" int MS_ABI impl__ModifyStyle_COleControlSite__UEAAHKKI_Z(
    COleControlSite* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags) {
    if (!pThis) return FALSE;
    pThis->m_dwStyle = (pThis->m_dwStyle & ~dwRemove) | dwAdd;
    if ((dwRemove | dwAdd) & static_cast<unsigned long>(WS_DISABLED)) {
        if (SiteSafeSetProperty(pThis, DISPID_ENABLED, VT_BOOL,
                                static_cast<int>(~dwAdd & static_cast<unsigned long>(WS_DISABLED)))) {
            dwRemove &= ~static_cast<unsigned long>(WS_DISABLED);
            dwAdd    &= ~static_cast<unsigned long>(WS_DISABLED);
        }
    }
    if ((dwRemove | dwAdd) & static_cast<unsigned long>(WS_BORDER)) {
        if (SiteSafeSetProperty(pThis, DISPID_BORDERSTYLE, VT_I2,
                                static_cast<int>(dwAdd & static_cast<unsigned long>(WS_BORDER)))) {
            dwRemove &= ~static_cast<unsigned long>(WS_BORDER);
            dwAdd    &= ~static_cast<unsigned long>(WS_BORDER);
        }
    }
    if (!pThis->m_hWnd) return TRUE;
    return SiteModifyWindowStyle(pThis->m_hWnd, GWL_STYLE, dwRemove, dwAdd, nFlags);
}

// Symbol: ?ModifyStyleEx@COleControlSite@@UEAAHKKI@Z
// COleControlSite::ModifyStyleEx() — retail 0x23a060:
//   if ((dwRemove|dwAdd) & WS_EX_CLIENTEDGE)
//       if (SafeSetProperty(DISPID_APPEARANCE, VT_I2, dwAdd & WS_EX_CLIENTEDGE))
//           dwRemove &= ~WS_EX_CLIENTEDGE, dwAdd &= ~WS_EX_CLIENTEDGE;
//   return m_hWnd ? AfxModifyStyle(m_hWnd, GWL_EXSTYLE, dwRemove, dwAdd, nFlags)
//                 : TRUE;
// Note that retail never touches m_dwStyle here, and that the appearance value
// it passes is the raw dwAdd & 0x200 rather than 0/1.
extern "C" int MS_ABI impl__ModifyStyleEx_COleControlSite__UEAAHKKI_Z(
    COleControlSite* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags) {
    if (!pThis) return FALSE;
    if ((dwRemove | dwAdd) & static_cast<unsigned long>(WS_EX_CLIENTEDGE)) {
        if (SiteSafeSetProperty(pThis, DISPID_APPEARANCE, VT_I2,
                                static_cast<int>(dwAdd & static_cast<unsigned long>(WS_EX_CLIENTEDGE)))) {
            dwRemove &= ~static_cast<unsigned long>(WS_EX_CLIENTEDGE);
            dwAdd    &= ~static_cast<unsigned long>(WS_EX_CLIENTEDGE);
        }
    }
    if (!pThis->m_hWnd) return TRUE;
    return SiteModifyWindowStyle(pThis->m_hWnd, GWL_EXSTYLE, dwRemove, dwAdd, nFlags);
}

// Symbol: ?MoveWindow@COleControlSite@@UEAAXHHHH@Z
// COleControlSite::MoveWindow() — retail 0x23a1c0:
//   RECT saved = m_rect(+0x5c);
//   ::SetRect(&m_rect, x, y, x + cx, y + cy);
//   if (!SetExtent()) { m_rect = saved; return; }        // SetExtent may resize m_rect
//   ::SetRect(&m_rect, x, y, x + Width(m_rect), y + Height(m_rect));
//   m_pInPlaceObject(+0x88)->SetObjectRects(&m_rect, &m_rect);   // slot 7 = 0x38
//   A null in-place object or object makes retail throw.
extern "C" void MS_ABI impl__MoveWindow_COleControlSite__UEAAXHHHH_Z(
    COleControlSite* pThis, int x, int y, int cx, int cy) {
    if (!pThis || !pThis->m_lpInPlaceObject || !pThis->m_lpObject) return;
    RECT& rect = SiteRect(pThis);
    const RECT saved = rect;
    ::SetRect(&rect, x, y, x + cx, y + cy);
    if (!impl__SetExtent_COleControlSite__IEAAHXZ(pThis)) {
        rect = saved;
        return;
    }
    ::SetRect(&rect, x, y, x + (rect.right - rect.left), y + (rect.bottom - rect.top));
    pThis->m_lpInPlaceObject->SetObjectRects(&rect, &rect);
}

extern "C" int MS_ABI impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(void* pThis, void* pEvent) {
    using OnCmdMsgFn = int (MS_ABI*)(void*, unsigned int, int, void*, void*);
    COleControlSite* pSite = static_cast<COleControlSite*>(pThis);
    CWnd* pWndCtrl = pSite->m_pWndCtrl;
    const UINT nID = SiteControlId(pSite);
    if (pWndCtrl) {
        OnCmdMsgFn pfn = reinterpret_cast<OnCmdMsgFn>((*reinterpret_cast<void***>(pWndCtrl))[5]);
        if (pfn(pWndCtrl, nID, -2, pEvent, nullptr)) return TRUE;
    }
    if (!pSite->m_pCtrlCont || !pSite->m_pCtrlCont->m_pWnd) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return FALSE;
    }
    CWnd* pWnd = pSite->m_pCtrlCont->m_pWnd;
    OnCmdMsgFn pfn = reinterpret_cast<OnCmdMsgFn>((*reinterpret_cast<void***>(pWnd))[5]);
    return pfn(pWnd, nID, -2, pEvent, nullptr);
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
// COleControlSite::SafeSetProperty() — retail 0x239de0 forwards the varargs to
// SetPropertyV (vtable slot 0xd8) and returns TRUE (mov $0x1,%eax at
// 0x239e09); the exception continuation at 0x239e10 returns whatever the catch
// funclet left at [rsp+0x30], which the documented contract says is 0.
// TryInvokeHelperV reports failure as an HRESULT instead of throwing, so
// the SUCCEEDED() of that HRESULT is the return.  See SiteSafeSetProperty at
// the top of this file.
extern "C" int MS_ABI impl__SafeSetProperty_COleControlSite__UEAAHJGZZ(
    COleControlSite* pThis, long dispid, unsigned short vtProp, ...) {
    va_list argList;
    va_start(argList, vtProp);
    HRESULT hr = SitePutPropertyV(pThis, dispid, static_cast<VARTYPE>(vtProp), argList);
    va_end(argList);
    return SUCCEEDED(hr);
}

// Symbol: ?SendMnemonic@COleControlSite@@QEAAXPEAUtagMSG@@@Z
// COleControlSite::SendMnemonic() — retail 0x239920:
//   if (!(m_dwMiscStatus(+0xb0) & OLEMISC_NOUIACTIVATE)) SetFocus();  // slot 0x170
//   QueryInterface(IID_IOleControl) on m_pObject(+0x80), then
//   IOleControl::OnMnemonic(pMsg) (vtable slot 4 = 0x20) and Release.
extern "C" void MS_ABI impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    if (!pThis) return;
    if (!(SiteMiscStatus(pThis) & OLEMISC_NOUIACTIVATE)) {
        impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(pThis);
    }
    IOleControl* pControl = SiteQueryObject<IOleControl>(pThis, IID_IOleControl);
    if (!pControl) return;
    pControl->OnMnemonic(pMsg);
    pControl->Release();
}

// Symbol: ?SetDefaultButton@COleControlSite@@QEAAXH@Z
// COleControlSite::SetDefaultButton() — retail 0x239360:
//   if (!(m_dwMiscStatus(+0xb0) & OLEMISC_ACTSLIKEBUTTON)) return;
//   if (!!(m_dwStyle(+0xac) & BS_DEFPUSHBUTTON) == !!bDefault) return;
//   m_dwStyle ^= BS_DEFPUSHBUTTON;
//   QueryInterface(IID_IOleControl) on m_pObject(+0x80), then
//   IOleControl::OnAmbientPropertyChange(DISPID_AMBIENT_DISPLAYASDEFAULT)
//   (vtable slot 5 = 0x28) and Release.
extern "C" void MS_ABI impl__SetDefaultButton_COleControlSite__QEAAXH_Z(
    COleControlSite* pThis, int bDefault) {
    if (!pThis) return;
    if (!(SiteMiscStatus(pThis) & OLEMISC_ACTSLIKEBUTTON)) return;
    const BOOL bCurrent = (pThis->m_dwStyle & BS_DEFPUSHBUTTON) ? TRUE : FALSE;
    if (bCurrent == (bDefault ? TRUE : FALSE)) return;
    pThis->m_dwStyle ^= static_cast<DWORD>(BS_DEFPUSHBUTTON);
    IOleControl* pControl = SiteQueryObject<IOleControl>(pThis, IID_IOleControl);
    if (!pControl) return;
    pControl->OnAmbientPropertyChange(DISPID_AMBIENT_DISPLAYASDEFAULT);
    pControl->Release();
}

// Symbol: ?SetDlgCtrlID@COleControlSite@@UEAAHH@Z
extern "C" int MS_ABI impl__SetDlgCtrlID_COleControlSite__UEAAHH_Z(COleControlSite* pThis, int nID) {
    if (!pThis) return 0;
    const UINT nOld = SiteControlId(pThis);
    SetSiteControlId(pThis, static_cast<UINT>(nID));
    return static_cast<int>(nOld);
}

// Symbol: ?SetExtent@COleControlSite@@IEAAHXZ
// COleControlSite::SetExtent() — retail 0x237f70:
//   SIZE size = { Width(m_rect(+0x5c)), Height(m_rect) };
//   CClientDC dc(NULL); dc.DPtoHIMETRIC(&size);
//   HRESULT hr = m_pObject(+0x80)->SetExtent(DVASPECT_CONTENT, &size);  // slot 17
//   if (SUCCEEDED(hr) &&
//       SUCCEEDED(m_pObject->GetExtent(DVASPECT_CONTENT, &size))) {     // slot 18
//       dc.HIMETRICtoDP(&size);
//       m_rect.right  = m_rect.left + size.cx;
//       m_rect.bottom = m_rect.top  + size.cy;
//   }
//   return SUCCEEDED(hr);      // hr is SetExtent's; GetExtent's is discarded
// (0x237fd9 latches SetExtent's HRESULT into ebx and 0x238022 turns only that
// one into the BOOL -- a failing GetExtent leaves the rect alone but still
// returns TRUE.)
// CDC::DPtoHIMETRIC/HIMETRICtoDP are the MFC MulDiv conversions against
// LOGPIXELSX/LOGPIXELSY of the screen DC; they are inlined here because CDC's
// members are not linkable from inside the DLL.
extern "C" int MS_ABI impl__SetExtent_COleControlSite__IEAAHXZ(COleControlSite* pThis) {
    if (!pThis || !pThis->m_lpObject) return FALSE;
    RECT& rect = SiteRect(pThis);
    SIZE size;
    size.cx = rect.right - rect.left;
    size.cy = rect.bottom - rect.top;

    HDC hdcScreen = ::GetDC(nullptr);
    int nPixelsX = hdcScreen ? ::GetDeviceCaps(hdcScreen, LOGPIXELSX) : 96;
    int nPixelsY = hdcScreen ? ::GetDeviceCaps(hdcScreen, LOGPIXELSY) : 96;
    if (hdcScreen) ::ReleaseDC(nullptr, hdcScreen);
    if (nPixelsX <= 0) nPixelsX = 96;
    if (nPixelsY <= 0) nPixelsY = 96;

    size.cx = ::MulDiv(size.cx, 2540, nPixelsX);   // DPtoHIMETRIC
    size.cy = ::MulDiv(size.cy, 2540, nPixelsY);

    const HRESULT hr = pThis->m_lpObject->SetExtent(DVASPECT_CONTENT, &size);
    if (SUCCEEDED(hr) && SUCCEEDED(pThis->m_lpObject->GetExtent(DVASPECT_CONTENT, &size))) {
        size.cx = ::MulDiv(size.cx, nPixelsX, 2540);   // HIMETRICtoDP
        size.cy = ::MulDiv(size.cy, nPixelsY, 2540);
        rect.right  = rect.left + size.cx;
        rect.bottom = rect.top + size.cy;
    }
    return SUCCEEDED(hr);
}

extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg) {
    if (!pThis) return nullptr;
    const DWORD dwMisc = SiteMiscStatus(pThis);
    if ((dwMisc & OLEMISC_NOUIACTIVATE) && !pThis->m_bIsWindowless) {
        return CWnd::FromHandle(::SetFocus(pThis->m_hWnd));
    }
    CWnd* pOldFocus = CWnd::FromHandle(::GetFocus());
    if (!(dwMisc & OLEMISC_INVISIBLEATRUNTIME)) {
        if (SUCCEEDED(impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(pThis, OLEIVERB_UIACTIVATE, pMsg)) &&
            pThis->m_pCtrlCont) {
            SetOccContainerFocusSite(pThis->m_pCtrlCont, pThis);
        }
    }
    return pOldFocus;
}

// Symbol: ?SetFocus@COleControlSite@@UEAAPEAVCWnd@@XZ
// COleControlSite::SetFocus() — retail 0x23a4d0 is the same body as
// SetFocus(MSG*) above with a null message pointer.
extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(COleControlSite* pThis) {
    return impl__SetFocus_COleControlSite__UEAAPEAVCWnd__PEAUtagMSG___Z(pThis, nullptr);
}

// Symbol: ?SetPropertyV@COleControlSite@@UEAAXJGPEAD@Z
// COleControlSite::SetPropertyV() — retail 0x239ca0.  The VARTYPE-to-parameter
// -code and PROPERTYPUT/PROPERTYPUTREF rules are transcribed in
// SitePutPropertyV() at the top of this file.  The exported signature takes the
// va_list as a char*, which is exactly what a Microsoft-x64 va_list is.
extern "C" void MS_ABI impl__SetPropertyV_COleControlSite__UEAAXJGPEAD_Z(
    COleControlSite* pThis, long dispid, unsigned short vtProp, char* pArgList) {
    va_list argList;
    memcpy(&argList, &pArgList, sizeof(argList));
    SitePutPropertyV(pThis, dispid, static_cast<VARTYPE>(vtProp), argList);
}

// Symbol: ?SetWindowPos@COleControlSite@@UEAAHPEBVCWnd@@HHHHI@Z
// COleControlSite::SetWindowPos() — retail 0x23a280:
//   if (nFlags & SWP_HIDEWINDOW) ShowWindow(SW_HIDE);                  // slot 0x150
//   if ((nFlags & (SWP_NOSIZE|SWP_NOMOVE)) != (SWP_NOSIZE|SWP_NOMOVE))
//       MoveWindow(nFlags & SWP_NOMOVE ? m_rect.left : x,              // slot 0x140
//                  nFlags & SWP_NOMOVE ? m_rect.top  : y,
//                  nFlags & SWP_NOSIZE ? Width(m_rect)  : cx,
//                  nFlags & SWP_NOSIZE ? Height(m_rect) : cy);
//   if (nFlags & SWP_SHOWWINDOW) ShowWindow(SW_SHOW);
//   nFlags = (nFlags & ~(SWP_SHOWWINDOW|SWP_HIDEWINDOW)) | SWP_NOSIZE | SWP_NOMOVE;
//   return ::SetWindowPos(m_hWnd(+0x48),
//                         pWndInsertAfter ? pWndInsertAfter->m_hWnd : NULL,
//                         x, y, cx, cy, nFlags);      // a tail jump in retail
extern "C" int MS_ABI impl__SetWindowPos_COleControlSite__UEAAHPEBVCWnd__HHHHI_Z(
    COleControlSite* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy,
    unsigned int nFlags) {
    if (!pThis) return FALSE;
    if (nFlags & SWP_HIDEWINDOW) {
        impl__ShowWindow_COleControlSite__UEAAHH_Z(pThis, SW_HIDE);
    }
    if ((nFlags & (SWP_NOSIZE | SWP_NOMOVE)) != (SWP_NOSIZE | SWP_NOMOVE)) {
        const RECT& rect = SiteRect(pThis);
        const int mx  = (nFlags & SWP_NOMOVE) ? rect.left : x;
        const int my  = (nFlags & SWP_NOMOVE) ? rect.top : y;
        const int mcx = (nFlags & SWP_NOSIZE) ? (rect.right - rect.left) : cx;
        const int mcy = (nFlags & SWP_NOSIZE) ? (rect.bottom - rect.top) : cy;
        impl__MoveWindow_COleControlSite__UEAAXHHHH_Z(pThis, mx, my, mcx, mcy);
    }
    if (nFlags & SWP_SHOWWINDOW) {
        impl__ShowWindow_COleControlSite__UEAAHH_Z(pThis, SW_SHOW);
    }
    nFlags = (nFlags & ~static_cast<unsigned int>(SWP_SHOWWINDOW | SWP_HIDEWINDOW)) |
             SWP_NOSIZE | SWP_NOMOVE;
    HWND hwndAfter = pWndInsertAfter ? pWndInsertAfter->GetSafeHwnd() : nullptr;
    return ::SetWindowPos(pThis->m_hWnd, hwndAfter, x, y, cx, cy, nFlags);
}

// Symbol: ?SetWindowTextW@COleControlSite@@UEAAXPEB_W@Z
// COleControlSite::SetWindowText() — retail mfc140u.dll 0x23bae0:
//   if (!lpsz) AfxThrowInvalidArgException();               // 0x227720
//   if (!SafeSetProperty(DISPID_CAPTION (-518), VT_BSTR (8), lpsz))  // slot 0xf8
//       SafeSetProperty(DISPID_TEXT (-517), VT_BSTR, lpsz);
// (The ANSI twin ?SetWindowTextA@COleControlSite@@UEAAXPEBD@Z at mfc140.dll
// 0x23a0e0 is the same body.)  OpenMFC returns instead of throwing on a null
// string.
extern "C" void MS_ABI impl__SetWindowTextW_COleControlSite__UEAAXPEB_W_Z(
    COleControlSite* pThis, const wchar_t* lpszString) {
    if (!pThis || !lpszString) return;
    if (!SiteSafeSetProperty(pThis, DISPID_CAPTION, VT_BSTR, lpszString)) {
        SiteSafeSetProperty(pThis, DISPID_TEXT, VT_BSTR, lpszString);
    }
}

// Symbol: ?ShowWindow@COleControlSite@@UEAAHH@Z
// COleControlSite::ShowWindow() — ANSI twin mfc140.dll RVA 0x23a380;
// --u has no mapped RVA for this export. Retail reads m_hWnd at +0x48;
// this OpenMFC declaration places the C++ member at +0x68 (measured with the
// phase4 compiler), so the body intentionally accesses the local member rather
// than a raw retail offset; see the header request in the result.
//   BOOL bWasVisible = ::IsWindowVisible(m_hWnd(+0x48));
//   switch (nCmdShow) {
//     case SW_HIDE:                                     DoVerb(OLEIVERB_HIDE, NULL); break;
//     case SW_SHOWNORMAL: case SW_SHOWNOACTIVATE: case SW_SHOW:
//                                                       DoVerb(OLEIVERB_SHOW, NULL); break;
//     default: no verb;
//   }
//   return bWasVisible;
// (the switch is compiled as the chain nCmdShow==0, ==1, ==4, ==5; DoVerb is
// vtable slot 0xc8.)
//
// Retail does NOT call ::ShowWindow here. The call at mfc140.dll RVA 0x23a398
// uses IAT slot 0x1802c5350, resolved by iat.py to USER32!IsWindowVisible.
// CWnd::ShowWindow (ANSI mfc140.dll RVA 0x2a79e0) routes a CWnd without a
// control site to the distinct USER32 ShowWindow thunk at mfc140.dll RVA
// 0x2c52b8, and routes a sited control through slot 0x150, which is this method.
// Retail shows/hides the OLE control by verb alone and samples visibility on
// entry; this existing body preserves that behavior.
extern "C" int MS_ABI impl__ShowWindow_COleControlSite__UEAAHH_Z(COleControlSite* pThis, int nCmdShow) {
    if (!pThis) return FALSE;
    const BOOL bWasVisible = ::IsWindowVisible(pThis->m_hWnd);
    long nVerb = 0;
    bool bDoVerb = true;
    switch (nCmdShow) {
    case SW_HIDE:           nVerb = OLEIVERB_HIDE; break;
    case SW_SHOWNORMAL:
    case SW_SHOWNOACTIVATE:
    case SW_SHOW:           nVerb = OLEIVERB_SHOW; break;
    default:                bDoVerb = false; break;
    }
    if (bDoVerb) {
        impl__DoVerb_COleControlSite__UEAAJJPEAUtagMSG___Z(pThis, nVerb, nullptr);
    }
    return bWasVisible;
}

// COleControlSite::XNotifyDBEvents::AboutToDo() — mfc140u 0x2405c0: module
// state scope, FireEvent(..., dscAboutToDo (4)); a negative HRESULT is
// returned, anything else becomes S_OK (`cmovs`).
extern "C" long MS_ABI impl__AboutToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x170)->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 4);
    return hr < 0 ? hr : S_OK;
}

// COleControlSite::XOleIPSite::AdjustRect() — mfc140u 0x23c710, the body the
// linker folded for XOleIPSite AdjustRect/GetFocus/ScrollRect/
// OnDefWindowMessage: AFX_MAINTAIN_STATE2 on the owning site's m_pModuleState
// (`mov -0x108(%rcx)` = part+0x140 -> site+0x38) around `return E_NOTIMPL`.
// lprcRect is neither read nor written.
extern "C" long MS_ABI impl__AdjustRect_XOleIPSite_COleControlSite__UEAAJPEAUtagRECT___Z(
    void* pThisItf, RECT* lprcRect) {
    (void)lprcRect;
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x140)->m_pModuleState);
    return E_NOTIMPL;
}

// Symbol: ?CanInPlaceActivate@XOleIPSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA for this folded export. In the ANSI
// twin, the XOleIPSite vftable at RVA 0x328fa8 (mfc140) slot 5 points to the
// shared function body at RVA 0x7260 (mfc140), `xor %eax,%eax; ret`, so it
// returns S_OK without touching state. It remains a metric stub because its
// body is only a bare constant.
extern "C" long MS_ABI impl__CanInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThis) {
    (void)pThis;
    return S_OK;
}

// Symbol: ?CanWindowlessActivate@XOleIPSite@COleControlSite@@UEAAJXZ
// Retail mfc140u entry RVA 0x23c6e0 loads the owning site's m_pModuleState
// (the XOleIPSite part is at +0x140; the load is from site+0x38), enters an
// AFX_MAINTAIN_STATE2 scope, and returns S_OK. The state scope is reproduced
// through the existing constructor/destructor thunks.
extern "C" long MS_ABI impl__CanWindowlessActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    return S_OK;
}

// COleControlSite::XNotifyDBEvents::Cancelled() — mfc140u 0x2404c0: module
// state scope, FireEvent(..., dscCancelled (2)), and `cmovs`: the HRESULT is
// returned only when negative, S_OK otherwise.
extern "C" long MS_ABI impl__Cancelled_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x170)->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 2);
    return hr < 0 ? hr : S_OK;
}

// Symbol: ?ContextSensitiveHelp@XOleIPSite@COleControlSite@@UEAAJH@Z
// COleControlSite::XOleIPSite::ContextSensitiveHelp() — retail mfc140u.dll
// 0xf4d0 is `mov $0x80004001,%eax; ret`: E_NOTIMPL, with fEnterMode ignored.
// (An identical-code-folded two-instruction body, so there is no site state
// involved.)
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThis, int fEnterMode) {
    (void)pThis; (void)fEnterMode;
    return E_NOTIMPL;
}

// Symbol: ?DeactivateAndUndo@XOleIPSite@COleControlSite@@UEAAJXZ
// Retail mfc140u entry RVA 0x23c560 reads m_lpInPlaceObject at site+0x88,
// throws AfxThrowInvalidArgException when it is null, otherwise calls the
// IOleInPlaceObject vtable slot at byte offset 0x30 (UIDeactivate), ignores
// that HRESULT, and returns S_OK. The owner is recovered from the +0x140
// storage offset. OpenMFC reserves that offset but does not publish a valid
// XOleIPSite interface; this body assumes a direct call with site+0x140.
extern "C" long MS_ABI impl__DeactivateAndUndo_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x140);
    if (!pSite->m_lpInPlaceObject) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_UNEXPECTED;
    }
    pSite->m_lpInPlaceObject->UIDeactivate();
    return S_OK;
}

// COleControlSite::XNotifyDBEvents::DidEvent() — mfc140u 0x240760:
//   scope; hr = FireEvent(..., dscDidEvent (7)); if (FAILED(hr)) return hr;
//   if (dsc = m_pDataSourceControl(+0xd8)) && (dwEventWhat & 0x80) {
//       saved = dsc->m_bUpdateInProgress; dsc->m_bUpdateInProgress = TRUE;
//       dsc->GetBoundClientRow(); dsc->m_bUpdateInProgress = saved;
//       dsc->UpdateControls();                               // slot 5
//   }
//   return S_OK;
extern "C" long MS_ABI impl__DidEvent_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x170);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 7);
    if (hr < 0) return hr;
    SiteDscView* pDsc = static_cast<SiteDscView*>(SiteDataSourceControl(pSite));
    if (pDsc && (dwEventWhat & 0x80)) {
        const DWORD saved = pDsc->m_bUpdateInProgress;
        pDsc->m_bUpdateInProgress = 1;
        impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(pDsc);
        pDsc->m_bUpdateInProgress = saved;
        DscUpdateControls(pDsc);
    }
    return S_OK;
}

// Symbol: ?DiscardUndoState@XOleIPSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA. In the ANSI twin, the XOleIPSite
// vftable at RVA 0x328fa8 (mfc140) slot 12 points to the shared function body
// at RVA 0x7260 (mfc140), `xor %eax,%eax; ret` (S_OK). It remains a bare-return
// metric stub.
extern "C" long MS_ABI impl__DiscardUndoState_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    (void)pThisItf;
    return S_OK;
}

// COleControlSite::XNotifyDBEvents::FailedToDo() — mfc140u 0x240630: module
// state scope, FireEvent(..., dscFailedToDo (5)); negative HRESULT returned,
// otherwise S_OK.
extern "C" long MS_ABI impl__FailedToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x170)->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 5);
    return hr < 0 ? hr : S_OK;
}

// COleControlSite::XNotifyDBEvents::FireEvent() — mfc140u 0x240800.  Returns
// S_OK unless (dwEventWhat & 3) and cReasons are both non-zero.  Otherwise it
// scans rgReasons (0x38-byte DBNOTIFYREASON stride, dwReason at +0) and, for
// the first reason in the table below, raises an AFX_EVENT of kind 3
// (propDSCNotify), dispid -1, DSCSTATE nState and the mapped DSCREASON on the
// site (part-0x170) through OnEvent, returning the event's HRESULT.  Reasons
// outside the table are skipped; if none matches it returns S_OK.
//   1->3   2,20->5   3,9,10,23->6   6,7,8,11,12,15,16,19,21->7   24->2
//   25->1   31->4
// (decoded from the jump ladder 0x240827..0x2408ea and its targets.)
extern "C" long MS_ABI impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons, int dscState) {
    if (!(dwEventWhat & 3) || cReasons == 0) return S_OK;
    for (unsigned long i = 0; i < cReasons; ++i) {
        const DWORD dwReason = *reinterpret_cast<const DWORD*>(
            static_cast<const BYTE*>(rgReasons) + static_cast<size_t>(i) * 0x38);
        int dscReason;
        switch (dwReason) {
        case 1:  dscReason = 3; break;
        case 2: case 20: dscReason = 5; break;
        case 3: case 9: case 10: case 23: dscReason = 6; break;
        case 6: case 7: case 8: case 11: case 12: case 15: case 16: case 19: case 21:
            dscReason = 7; break;
        case 24: dscReason = 2; break;
        case 25: dscReason = 1; break;
        case 31: dscReason = 4; break;
        default: continue;
        }
        SiteEvent event = MakeSiteEvent(3, -1);
        event.m_nDSCState = dscState;
        event.m_nDSCReason = dscReason;
        impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(SiteFromPart(pThisItf, 0x170), &event);
        return event.m_hResult;
    }
    return S_OK;
}

// COleControlSite::XOleIPSite::GetCapture() — mfc140u 0x23c750 (ANSI twin
// 0x23ad50): after the module-state prologue,
//   return (m_pCtrlCont->m_pSiteCapture(+0xd0) == site) ? S_OK : S_FALSE;
// (`cmp %rbx,0xd0(%rcx); setne %al`).  The capture site is the
// OccContainerSiteState entry SetCapture writes.
extern "C" long MS_ABI impl__GetCapture_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    return GetOccContainerCaptureSite(pSite->m_pCtrlCont) == pSite ? S_OK : S_FALSE;
}

extern "C" long MS_ABI impl__GetContainer_XOleClientSite_COleControlSite__UEAAJPEAPEAUIOleContainer___Z(
    void* pThisItf, void** ppContainer) {
    return SiteFromPart(pThisItf, 0x138)->GetContainer(reinterpret_cast<IOleContainer**>(ppContainer));
}

// Symbol: ?GetCursor@XBoundObjectSite@COleControlSite@@UEAAJJPEAPEAUICursor@@PEAPEAX@Z
// COleControlSite::XBoundObjectSite::GetCursor() — retail 0x23e930 is the
// module-state prologue followed by a straight forward of all three arguments
// to COleControlSite::GetCursor (0x23e8f0) on the recovered site, returning
// its HRESULT.  OpenMFC exports that protected helper as a stub of its own and
// cannot recover the site here, so this is left as generated apart from the
// return value: it has two out-parameters, so it reports E_FAIL rather than a
// success it did not produce.
extern "C" long MS_ABI impl__GetCursor_XBoundObjectSite_COleControlSite__UEAAJJPEAPEAUICursor__PEAPEAX_Z(
    void* pThisItf, long lIndex, void** ppCursor, void** ppUnk) {
    (void)pThisItf; (void)lIndex; (void)ppCursor; (void)ppUnk;
    return E_FAIL;
}

extern "C" long MS_ABI impl__GetDC_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__KPEAPEAUHDC_____Z(
    void* pThisItf, const RECT* lprcRect, unsigned long grfFlags, HDC* phDC) {
    (void)grfFlags;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    CRgn rgn;
    if (!phDC) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_POINTER;
    }
    *phDC = nullptr;
    if (pSite->m_pDC) return E_FAIL;
    pSite->m_pDC = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(::GetDC(SiteContainerHwnd(pSite)));
    if (!pSite->m_pDC) return E_FAIL;
    RECT rc;
    const RECT& siteRect = SiteRect(pSite);
    if (lprcRect) {
        ::IntersectRect(&rc, lprcRect, &siteRect);
    } else {
        rc = siteRect;
    }
    impl__Attach_CGdiObject__QEAAHPEAX_Z(&rgn, ::CreateRectRgnIndirect(&rc));
    impl__SelectClipRgn_CDC__QEAAHPEAVCRgn__H_Z(pSite->m_pDC, &rgn, RGN_AND);
    *phDC = pSite->m_pDC ? pSite->m_pDC->m_hDC : nullptr;
    return S_OK;
}

// Symbol: ?GetExtendedControl@XOleControlSite@COleControlSite@@UEAAJPEAPEAUIDispatch@@@Z
// COleControlSite::XOleControlSite::GetExtendedControl() — no RVA of its own;
// slot 5 of the XOleControlSite vftable (0x3290a0) is the folded body 0xf540,
// `mov $0x80004001,%eax; ret`.  An unconditional E_NOTIMPL that reads nothing
// and never writes ppDisp, so it is transcribed exactly.
extern "C" long MS_ABI impl__GetExtendedControl_XOleControlSite_COleControlSite__UEAAJPEAPEAUIDispatch___Z(
    void* pThisItf, void** ppDisp) {
    (void)pThisItf; (void)ppDisp;
    return E_NOTIMPL;
}

// Symbol: ?GetFocus@XOleIPSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA. The ANSI twin's XOleIPSite vftable
// at RVA 0x328fa8 (mfc140) slot 21 points to shared function entry RVA
// 0x23ad10 (mfc140), which enters AFX_MAINTAIN_STATE2 using site+0x38 and
// returns E_NOTIMPL. The state scope is reproduced with the existing thunks.
extern "C" long MS_ABI impl__GetFocus_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    return E_NOTIMPL;
}

// Symbol: ?GetIDsOfNames@XAmbientProps@COleControlSite@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
// COleControlSite::XAmbientProps::GetIDsOfNames() — no RVA of its own; slot 5
// of the XAmbientProps vftable (0x328f38) is the folded 0xf540, an
// unconditional E_NOTIMPL that touches no argument.  Transcribed exactly.
extern "C" long MS_ABI impl__GetIDsOfNames_XAmbientProps_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void* pThisItf, const GUID* riid, wchar_t** rgszNames, unsigned int cNames,
    unsigned long lcid, long* rgDispId) {
    (void)pThisItf; (void)riid; (void)rgszNames; (void)cNames; (void)lcid; (void)rgDispId;
    return E_NOTIMPL;
}

// Symbol: ?GetIDsOfNames@XEventSink@COleControlSite@@UEAAJAEBU_GUID@@PEAPEA_WIKPEAJ@Z
// COleControlSite::XEventSink::GetIDsOfNames() — no RVA of its own; slot 5 of
// the XEventSink vftable (0x328ed0) is the same folded 0xf540 E_NOTIMPL.
extern "C" long MS_ABI impl__GetIDsOfNames_XEventSink_COleControlSite__UEAAJAEBU_GUID__PEAPEA_WIKPEAJ_Z(
    void* pThisItf, const GUID* riid, wchar_t** rgszNames, unsigned int cNames,
    unsigned long lcid, long* rgDispId) {
    (void)pThisItf; (void)riid; (void)rgszNames; (void)cNames; (void)lcid; (void)rgDispId;
    return E_NOTIMPL;
}

// Symbol: ?GetMoniker@XOleClientSite@COleControlSite@@UEAAJKKPEAPEAUIMoniker@@@Z
// COleControlSite::XOleClientSite::GetMoniker() — no RVA of its own; slot 4 of
// the XOleClientSite vftable (0x3290f8) is the folded 0xf540, an unconditional
// E_NOTIMPL that never writes ppmk.  Transcribed exactly.
extern "C" long MS_ABI impl__GetMoniker_XOleClientSite_COleControlSite__UEAAJKKPEAPEAUIMoniker___Z(
    void* pThisItf, unsigned long dwAssign, unsigned long dwWhichMoniker, void** ppmk) {
    (void)pThisItf; (void)dwAssign; (void)dwWhichMoniker; (void)ppmk;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@XAmbientProps@COleControlSite@@UEAAJIKPEAPEAUITypeInfo@@@Z
// COleControlSite::XAmbientProps::GetTypeInfo() — no RVA of its own; slot 4 of
// the XAmbientProps vftable (0x328f38) is the folded 0xf540 E_NOTIMPL.
extern "C" long MS_ABI impl__GetTypeInfo_XAmbientProps_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(
    void* pThisItf, unsigned int iTInfo, unsigned long lcid, void** ppTInfo) {
    (void)pThisItf; (void)iTInfo; (void)lcid; (void)ppTInfo;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfo@XEventSink@COleControlSite@@UEAAJIKPEAPEAUITypeInfo@@@Z
// COleControlSite::XEventSink::GetTypeInfo() — no RVA of its own; slot 4 of
// the XEventSink vftable (0x328ed0) is the folded 0xf540 E_NOTIMPL.
extern "C" long MS_ABI impl__GetTypeInfo_XEventSink_COleControlSite__UEAAJIKPEAPEAUITypeInfo___Z(
    void* pThisItf, unsigned int iTInfo, unsigned long lcid, void** ppTInfo) {
    (void)pThisItf; (void)iTInfo; (void)lcid; (void)ppTInfo;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@XAmbientProps@COleControlSite@@UEAAJPEAI@Z
// COleControlSite::XAmbientProps::GetTypeInfoCount() — no RVA of its own; slot
// 3 of the XAmbientProps vftable (0x328f38) is the folded 0xf540 E_NOTIMPL.
// Note retail does not write *pctinfo, so neither does this.
extern "C" long MS_ABI impl__GetTypeInfoCount_XAmbientProps_COleControlSite__UEAAJPEAI_Z(
    void* pThisItf, unsigned int* pctinfo) {
    (void)pThisItf; (void)pctinfo;
    return E_NOTIMPL;
}

// Symbol: ?GetTypeInfoCount@XEventSink@COleControlSite@@UEAAJPEAI@Z
// COleControlSite::XEventSink::GetTypeInfoCount() — no RVA of its own; slot 3
// of the XEventSink vftable (0x328ed0) is the folded 0xf540 E_NOTIMPL, and
// *pctinfo is left untouched there too.
extern "C" long MS_ABI impl__GetTypeInfoCount_XEventSink_COleControlSite__UEAAJPEAI_Z(
    void* pThisItf, unsigned int* pctinfo) {
    (void)pThisItf; (void)pctinfo;
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__GetWindow_XOleIPSite_COleControlSite__UEAAJPEAPEAUHWND_____Z(
    void* pThisItf, HWND* phWnd) {
    return SiteFromPart(pThisItf, 0x140)->GetWindow(phWnd);
}

extern "C" long MS_ABI impl__GetWindowContext_XOleIPSite_COleControlSite__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
    void* pThisItf, void** ppFrame, void** ppDoc, RECT* lprcPosRect,
    RECT* lprcClipRect, void* lpFrameInfo) {
    if (ppDoc) *ppDoc = nullptr;
    if (ppFrame) *ppFrame = nullptr;
    if (!ppDoc || !ppFrame || !lprcPosRect || !lprcClipRect || !lpFrameInfo) return E_POINTER;
    auto* site = SiteFromPart(pThisItf, 0x140);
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

// COleControlSite::XOleIPSite::InvalidateRect() — mfc140u 0x23c8f0:
//   AFX_MAINTAIN_STATE2(site->m_pModuleState);  RECT rc = {0};
//   if (!lprcRect) rc = m_rect(+0x5c);
//   else { ::IntersectRect(&rc, lprcRect, &m_rect); ::EqualRect(&rc, lprcRect); }
//   if (!::IsRectEmpty(&rc))
//       ::InvalidateRect(m_pCtrlCont->m_pWnd->m_hWnd, &rc, fErase);
//   return S_OK;
// The EqualRect result is discarded by retail; the call is kept.
extern "C" long MS_ABI impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z(
    void* pThisItf, const RECT* lprcRect, int fErase) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    RECT rc = {};
    const RECT& siteRect = SiteRect(pSite);
    if (!lprcRect) {
        rc = siteRect;
    } else {
        ::IntersectRect(&rc, lprcRect, &siteRect);
        ::EqualRect(&rc, lprcRect);
    }
    if (!::IsRectEmpty(&rc)) {
        ::InvalidateRect(SiteContainerHwnd(pSite), &rc, fErase);
    }
    return S_OK;
}

extern "C" long MS_ABI impl__InvalidateRgn_XOleIPSite_COleControlSite__UEAAJPEAUHRGN____H_Z(
    void* pThisItf, HRGN hRgn, int fErase) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (hRgn) {
        CGdiObject* pRgn = impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(hRgn);
        HRGN hWrapped = static_cast<HRGN>(pRgn->m_hObject);
        RECT box = {};
        RECT isect = {};
        ::GetRgnBox(hWrapped, &box);
        ::IntersectRect(&isect, &box, &SiteRect(pSite));
        if (::EqualRect(&isect, &box)) {
            ::InvalidateRgn(SiteContainerHwnd(pSite), hWrapped, fErase);
            return S_OK;
        }
    }
    return impl__InvalidateRect_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT__H_Z(
        pThisItf, nullptr, fErase);
}

extern "C" long MS_ABI impl__Invoke_XAmbientProps_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThisItf, long dispIdMember, const GUID* riid, unsigned long lcid,
    unsigned short wFlags, void* pDispParams, void* pVarResult,
    void* pExcepInfo, unsigned int* puArgErr) {
    if (riid && *riid != IID_NULL) return DISP_E_UNKNOWNINTERFACE;
    if (!(wFlags & DISPATCH_PROPERTYGET)) return DISP_E_MEMBERNOTFOUND;
    if (!pVarResult) return E_POINTER;
    auto* site = SiteFromPart(pThisItf, 0x150);
    auto* value = static_cast<VARIANT*>(pVarResult);
    ::VariantInit(value);
    auto* container = site->m_pCtrlCont;
    if (!container) return DISP_E_MEMBERNOTFOUND;
    BOOL found = container->m_pWnd
        ? container->m_pWnd->OnAmbientProperty(site, dispIdMember, value)
        : container->GetAmbientProp(site, dispIdMember, value);
    return found ? S_OK : DISP_E_MEMBERNOTFOUND;
}

// COleControlSite::XEventSink::Invoke() — mfc140u 0x23d1f0:
//   site = this-0x160; AFX_MAINTAIN_STATE2(site->m_pModuleState);
//   AFX_EVENT event(AFX_EVENT::event (0), dispIdMember, pDispParams, pExcepInfo, puArgErr);
//   site->OnEvent(&event);
//   if (pVarResult) VariantClear(pVarResult);               // oleaut32 #9
//   return event.m_hResult;
// riid, lcid and wFlags are not read.
extern "C" long MS_ABI impl__Invoke_XEventSink_COleControlSite__UEAAJJAEBU_GUID__KGPEAUtagDISPPARAMS__PEAUtagVARIANT__PEAUtagEXCEPINFO__PEAI_Z(
    void* pThisItf, long dispIdMember, const GUID* riid, unsigned long lcid,
    unsigned short wFlags, void* pDispParams, void* pVarResult,
    void* pExcepInfo, unsigned int* puArgErr) {
    (void)riid; (void)lcid; (void)wFlags;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x160);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    SiteEvent event = MakeSiteEvent(0, dispIdMember);
    event.m_pDispParams = static_cast<DISPPARAMS*>(pDispParams);
    event.m_pExcepInfo = static_cast<EXCEPINFO*>(pExcepInfo);
    event.m_puArgError = puArgErr;
    impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(pSite, &event);
    if (pVarResult) ::VariantClear(static_cast<VARIANT*>(pVarResult));
    return event.m_hResult;
}

// Symbol: ?LockInPlaceActive@XOleControlSite@COleControlSite@@UEAAJH@Z
// COleControlSite::XOleControlSite::LockInPlaceActive() — no RVA of its own;
// slot 4 of the XOleControlSite vftable (0x3290a0) is the folded 0xf540, an
// unconditional E_NOTIMPL with fLock ignored.  Transcribed exactly.
extern "C" long MS_ABI impl__LockInPlaceActive_XOleControlSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fLock) {
    (void)pThisItf; (void)fLock;
    return E_NOTIMPL;
}

// COleControlSite::XNotifyDBEvents::OKToDo() — mfc140u 0x240410:
//   AFX_MAINTAIN_STATE2(site->m_pModuleState);           // part-0x138 = site+0x38
//   hr = FireEvent(dwEventWhat, cReasons, rgReasons, dscOKToDo (1));
//   if (FAILED(hr)) return hr;
//   reason = rgReasons[0].dwReason;
//   if (reason == 0x1e || reason == 2 || reason == 3) return S_OK;
//   if (!(dwEventWhat & 1) && reason != 1 && reason != 0x14) return S_OK;
//   if (m_pDataSourceControl(+0xd8) && (dwEventWhat & 1))
//       return m_pDataSourceControl->UpdateCursor();      // slot 6
//   return S_OK;
extern "C" long MS_ABI impl__OKToDo_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x170);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 1);
    if (hr < 0) return hr;
    const DWORD reason = *static_cast<const DWORD*>(rgReasons);
    if (reason == 0x1e || reason == 2 || reason == 3) return S_OK;
    if (!(dwEventWhat & 1) && reason != 1 && reason != 0x14) return S_OK;
    void* pDsc = SiteDataSourceControl(pSite);
    if (pDsc && (dwEventWhat & 1)) return DscUpdateCursor(pDsc);
    return S_OK;
}

extern "C" long MS_ABI impl__OnChanged_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(
    void* pThisItf, long dispid) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x158);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    COleControlSite& tail = *pSite;
    if (tail.m_bIgnoreNotify) return S_OK;
    if (!SiteDataSourceControl(pSite)) {
        SiteEvent event = MakeSiteEvent(2, dispid);
        impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(pSite, &event);
        if (event.m_hResult != S_OK) return event.m_hResult;
    }
    if (dispid != tail.m_defdispid) return S_OK;
    VARIANT* pResult = &tail.m_varResult;
    ::VariantClear(pResult);
    if (!pSite->m_lpObject) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return S_OK;
    }
    IDispatch* pDisp = nullptr;
    if (FAILED(pSite->m_lpObject->QueryInterface(IID_IDispatch, reinterpret_cast<void**>(&pDisp)))) {
        return S_OK;
    }
    EXCEPINFO excep;
    memset(&excep, 0, sizeof(excep));
    DISPPARAMS params;
    memset(&params, 0, sizeof(params));
    UINT argErr = 0;
    if (!pDisp) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return S_OK;
    }
    HRESULT hr = pDisp->Invoke(dispid, IID_NULL, 0, DISPATCH_PROPERTYGET, &params, pResult,
                               &excep, &argErr);
    if (excep.bstrSource) ::SysFreeString(excep.bstrSource);
    if (excep.bstrDescription) ::SysFreeString(excep.bstrDescription);
    if (excep.bstrHelpFile) ::SysFreeString(excep.bstrHelpFile);
    pDisp->Release();
    if (SUCCEEDED(hr)) tail.m_bIsDirty = TRUE;
    return S_OK;
}

// Symbol: ?OnControlInfoChanged@XOleControlSite@COleControlSite@@UEAAJXZ
// Retail mfc140u entry RVA 0x23cc50 subtracts 0x148 from the XOleControlSite
// part, calls GetControlInfo (entry RVA 0x23b1b0, mfc140u), then returns S_OK.
// OpenMFC's getter refreshes the modeled side-table CONTROLINFO cache.
extern "C" long MS_ABI impl__OnControlInfoChanged_XOleControlSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x148);
    impl__GetControlInfo_COleControlSite__IEAAXXZ(pSite);
    return S_OK;
}

// COleControlSite::XOleIPSite::OnDefWindowMessage() — the folded body at
// mfc140u 0x23c710 (see AdjustRect): module-state scope, E_NOTIMPL; *plResult
// is not written.
extern "C" long MS_ABI impl__OnDefWindowMessage_XOleIPSite_COleControlSite__UEAAJI_K_JPEA_J_Z(
    void* pThisItf, unsigned int msg, unsigned long long wParam, long long lParam,
    long long* plResult) {
    (void)msg; (void)wParam; (void)lParam; (void)plResult;
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x140)->m_pModuleState);
    return E_NOTIMPL;
}

// COleControlSite::XRowsetNotify::OnFieldChange() — mfc140u 0x2409c0:
//   site = this-0x178; AFX_MAINTAIN_STATE2(site->m_pModuleState);
//   state = ePhase: OKTODO(0)->1, ABOUTTODO(1)->4, SYNCHAFTER(2)->6,
//           FAILEDTODO(3)->5, other->0, DIDEVENT(4)->7 where additionally
//       if (!m_pDataSourceControl(+0xd8)) return S_OK;
//       if (!dsc->m_bUpdateInProgress) { = TRUE; GetBoundClientRow();
//                                        = FALSE; UpdateControls(); }  // slot 5
//   AFX_EVENT event(propDSCNotify (3), -1); m_nDSCState = state;
//   m_nDSCReason = 6 (dscFieldChange?: the literal is 6);
//   OnEvent(&event);  return event.m_hResult;
extern "C" long MS_ABI impl__OnFieldChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___K1QEA_KKKH_Z(
    void* pThisItf, void* pRowset, unsigned __int64 hRow, unsigned __int64 cColumns,
    unsigned __int64* rgColumns, unsigned long eReason, unsigned long eNotifyPhase,
    int fIsRecoverable) {
    (void)pRowset; (void)hRow; (void)cColumns; (void)rgColumns; (void)eReason; (void)fIsRecoverable;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x178);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    int dscState = 0;
    switch (eNotifyPhase) {
    case 0: dscState = 1; break;
    case 1: dscState = 4; break;
    case 2: dscState = 6; break;
    case 3: dscState = 5; break;
    case 4: {
        SiteDscView* pDsc = static_cast<SiteDscView*>(SiteDataSourceControl(pSite));
        if (!pDsc) return S_OK;
        dscState = 7;
        if (pDsc->m_bUpdateInProgress == 0) {
            pDsc->m_bUpdateInProgress = 1;
            impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(pDsc);
            pDsc->m_bUpdateInProgress = 0;
            DscUpdateControls(pDsc);
        }
        break;
    }
    default: break;
    }
    SiteEvent event = MakeSiteEvent(3, -1);
    event.m_nDSCState = dscState;
    event.m_nDSCReason = 6;
    impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(pSite, &event);
    return event.m_hResult;
}

// Symbol: ?OnFocus@XOleControlSite@COleControlSite@@UEAAJH@Z
// COleControlSite::XOleControlSite::OnFocus() — no RVA of its own; slot 8 of
// the XOleControlSite vftable (0x3290a0) is the folded body 0x7260,
// `xor %eax,%eax; ret`.  An unconditional S_OK with fGotFocus ignored and no
// state touched, so it is transcribed exactly.
extern "C" long MS_ABI impl__OnFocus_XOleControlSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fGotFocus) {
    (void)pThisItf; (void)fGotFocus;
    return S_OK;
}

extern "C" long MS_ABI impl__OnInPlaceActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    auto* site = SiteFromPart(pThisItf, 0x140);
    site->m_bInPlaceActive = TRUE;
    return S_OK;
}

extern "C" long MS_ABI impl__OnInPlaceActivateEx_XOleIPSite_COleControlSite__UEAAJPEAHK_Z(
    void* pThisItf, int* pfNoRedraw, unsigned long dwFlags) {
    auto* site = SiteFromPart(pThisItf, 0x140);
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
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    pSite->m_bInPlaceActive = FALSE;
    impl__DetachWindow_COleControlSite__QEAAXXZ(pSite);
    if (pSite->m_bIsWindowless) {
        IUnknown* pWindowless = static_cast<IUnknown*>(pSite->m_pWindowlessObject);
        if (pWindowless) {
            pWindowless->Release();
            pSite->m_pWindowlessObject = nullptr;
        }
        AdjustOccContainerWindowlessCount(pSite->m_pCtrlCont, -1);
        pSite->m_bIsWindowless = FALSE;
    }
    return S_OK;
}

// Symbol: ?OnInPlaceDeactivateEx@XOleIPSite@COleControlSite@@UEAAJH@Z
extern "C" long MS_ABI impl__OnInPlaceDeactivateEx_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fNoRedraw) {
    (void)fNoRedraw;
    return impl__OnInPlaceDeactivate_XOleIPSite_COleControlSite__UEAAJXZ(pThisItf);
}

// COleControlSite::XOleIPSite::OnPosRectChange() — mfc140u 0x23c590, no
// module-state scope:
//   if (!m_pCtrlCont || !m_pCtrlCont->m_pWnd || !m_pInPlaceObject(+0x88))
//       AfxThrowInvalidArgException();
//   RECT clip = {0}; ::GetClientRect(m_pCtrlCont->m_pWnd->m_hWnd, &clip);
//   RECT tmp; ::CopyRect(&tmp, lprcPosRect); m_rect(+0x5c) = tmp;
//   return m_pInPlaceObject->SetObjectRects(&m_rect, &clip);   // slot 7
extern "C" long MS_ABI impl__OnPosRectChange_XOleIPSite_COleControlSite__UEAAJPEBUtagRECT___Z(
    void* pThisItf, const RECT* lprcPosRect) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    if (!pSite->m_pCtrlCont || !pSite->m_pCtrlCont->m_pWnd || !pSite->m_lpInPlaceObject) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_UNEXPECTED;
    }
    RECT clip = {};
    ::GetClientRect(pSite->m_pCtrlCont->m_pWnd->m_hWnd, &clip);
    RECT tmp;
    ::CopyRect(&tmp, lprcPosRect);
    RECT& siteRect = SiteRect(pSite);
    siteRect = tmp;
    return pSite->m_lpInPlaceObject->SetObjectRects(&siteRect, &clip);
}

extern "C" long MS_ABI impl__OnRequestEdit_XPropertyNotifySink_COleControlSite__UEAAJJ_Z(
    void* pThisItf, long dispid) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x158);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (pSite->m_bIgnoreNotify || SiteDataSourceControl(pSite)) return S_OK;
    SiteEvent event = MakeSiteEvent(1, dispid);
    impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(pSite, &event);
    return event.m_hResult;
}

// COleControlSite::XRowsetNotify::OnRowChange() — mfc140u 0x240ac0:
//   site = this-0x178; AFX_MAINTAIN_STATE2(site->m_pModuleState);
//   state = ePhase: 0->1, 1->4, 2->6, 3->5, 4->7, other->0;
//   reason = eReason: 4->7, 6->3, 8->5, 13->2, other->0;
//   dsc = m_pDataSourceControl(+0xd8); if (!dsc) return S_OK;
//   if (reason == 2 && state == 4) { dsc->UpdateCursor(); goto fire; }  // slot 6
//   if ((reason == 7 && cRows == 1) || (state == 6 && reason == 5)) {
//       dsc->UpdateCursor();
//       dsc->m_pRowset(+0xa0)->m_hRow(+0x18) = rghRows[0];
//       saved = dsc->m_bUpdateInProgress; = TRUE; GetBoundClientRow(); = saved;
//       if (!saved) dsc->UpdateControls();                              // slot 5
//   }
//   if (reason == 0) return S_OK;
// fire:
//   AFX_EVENT event(propDSCNotify (3), -1); state/reason as above;
//   OnEvent(&event);  return FAILED(event.m_hResult) ? event.m_hResult : S_OK;
extern "C" long MS_ABI impl__OnRowChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset___KQEB_KKKH_Z(
    void* pThisItf, void* pRowset, unsigned __int64 cRows, const unsigned __int64* rghRows,
    unsigned long eReason, unsigned long eNotifyPhase, int fIsRecoverable) {
    (void)pRowset; (void)fIsRecoverable;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x178);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    int dscState = 0;
    switch (eNotifyPhase) {
    case 0: dscState = 1; break;
    case 1: dscState = 4; break;
    case 2: dscState = 6; break;
    case 3: dscState = 5; break;
    case 4: dscState = 7; break;
    default: break;
    }
    int dscReason = 0;
    switch (eReason) {
    case 4:  dscReason = 7; break;
    case 6:  dscReason = 3; break;
    case 8:  dscReason = 5; break;
    case 13: dscReason = 2; break;
    default: break;
    }
    SiteDscView* pDsc = static_cast<SiteDscView*>(SiteDataSourceControl(pSite));
    if (!pDsc) return S_OK;
    if (dscReason == 2 && dscState == 4) {
        DscUpdateCursor(pDsc);
    } else {
        if ((dscReason == 7 && cRows == 1) || (dscState == 6 && dscReason == 5)) {
            DscUpdateCursor(pDsc);
            *reinterpret_cast<unsigned __int64*>(pDsc->m_pRowset + kRowsetHRowOffset) = rghRows[0];
            const DWORD saved = pDsc->m_bUpdateInProgress;
            pDsc->m_bUpdateInProgress = 1;
            impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(pDsc);
            pDsc->m_bUpdateInProgress = saved;
            if (saved == 0) DscUpdateControls(pDsc);
        }
        if (dscReason == 0) return S_OK;
    }
    SiteEvent event = MakeSiteEvent(3, -1);
    event.m_nDSCState = dscState;
    event.m_nDSCReason = dscReason;
    impl__OnEvent_COleControlSite__IEAAHPEAUAFX_EVENT___Z(pSite, &event);
    return event.m_hResult < 0 ? event.m_hResult : S_OK;
}

// COleControlSite::XRowsetNotify::OnRowsetChange() — mfc140u 0x240c60.  Under
// the module-state scope it does nothing unless eReason == 0xe
// (DBREASON_ROWSET_CHANGED) and the site has a CDataSourceControl (+0xd8);
// then it throws AfxThrowInvalidArgException unless both dsc->m_pRowset (+0xa0)
// and dsc->m_pDynamicAccessor (+0xa8) exist, and rebinds the ATL
// CDynamicAccessor in place: the unexported ATL helpers at 0x2386ec and
// 0x23892c (column-info fetch and bind), CoTaskMemFree/free of the accessor's
// +0x28/+0x30/+0x10/+0x20 buffers, and a CoTaskMemAlloc'd, zeroed 0x40-byte-
// per-column buffer at dsc+0x28 when the column count (dsc+0x20) changed.
// Always returns S_OK.
// STUB: needs an ATL OLE DB CDynamicAccessor implementation (0x2386ec/0x23892c);
// OpenMFC's CDataSourceControl never builds m_pRowset/m_pDynamicAccessor.
extern "C" long MS_ABI impl__OnRowsetChange_XRowsetNotify_COleControlSite__UEAAJPEAUIRowset__KKH_Z(
    void* pThisItf, void* pRowset, unsigned long eReason, unsigned long eNotifyPhase,
    int fIsRecoverable) {
    (void)pThisItf; (void)pRowset; (void)eReason; (void)eNotifyPhase; (void)fIsRecoverable;
    return 0;
}

// Symbol: ?OnShowWindow@XOleClientSite@COleControlSite@@UEAAJH@Z
// COleControlSite::XOleClientSite::OnShowWindow() — no RVA of its own; slot 7
// of the XOleClientSite vftable (0x3290f8) is the folded body 0x7260, an
// unconditional S_OK with fShow ignored.  (COleClientItem's same-named method
// at 0x245e70 does real work; COleControlSite's does not — they are different
// functions.)  Transcribed exactly.
extern "C" long MS_ABI impl__OnShowWindow_XOleClientSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fShow) {
    (void)pThisItf; (void)fShow;
    return S_OK;
}

// Symbol: ?OnUIActivate@XOleIPSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA. Its ANSI-twin entry RVA 0x23a9a0
// (mfc140) first enters AFX_MAINTAIN_STATE2 using the module state at site+0x38,
// then subtracts 0x140, validates m_pCtrlCont, calls the container's vtable
// slot at byte offset 0xd0 with the site, and returns S_OK. OpenMFC dispatches
// to the verified COleControlContainer thunk instead of the retail slot; when
// no container exists it raises the same invalid-argument exception.
extern "C" long MS_ABI impl__OnUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (!pSite->m_pCtrlCont) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_UNEXPECTED;
    }
    pSite->m_pCtrlCont->OnUIActivate(pSite);
    return S_OK;
}

extern "C" long MS_ABI impl__OnUIDeactivate_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fUndoable) {
    (void)fUndoable;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    if (pSite->m_pCtrlCont) pSite->m_pCtrlCont->OnUIDeactivate(pSite);
    return S_OK;
}

extern "C" long MS_ABI impl__ReleaseDC_XOleIPSite_COleControlSite__UEAAJPEAUHDC_____Z(
    void* pThisItf, HDC hDC) {
    (void)hDC;
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (pSite->m_pDC) ::ReleaseDC(SiteContainerHwnd(pSite), pSite->m_pDC->m_hDC);
    pSite->m_pDC = nullptr;
    return S_OK;
}

// Symbol: ?RequestNewObjectLayout@XOleClientSite@COleControlSite@@UEAAJXZ
// No Unicode mapped RVA is available. In the ANSI twin, XOleClientSite
// vftable RVA 0x3290f8 slot 8 points to folded body RVA 0xf540, which returns
// E_NOTIMPL. The existing constant body remains a metric stub.
extern "C" long MS_ABI impl__RequestNewObjectLayout_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;
}

// Symbol: ?RequestUIActivate@XOleIPSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA. The ANSI-twin entry RVA 0x23ace0
// (mfc140) reads the owning site's m_pModuleState at site+0x38 through the
// XOleIPSite part, enters AFX_MAINTAIN_STATE2, and returns S_OK. The same
// existing state thunks reproduce that scope here.
extern "C" long MS_ABI impl__RequestUIActivate_XOleIPSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    return S_OK;
}

// Symbol: ?SaveObject@XOleClientSite@COleControlSite@@UEAAJXZ
// No Unicode mapped RVA is available. In the ANSI twin, XOleClientSite
// vftable RVA 0x3290f8 slot 3 points to folded body RVA 0xf540, disassembled
// as `mov $0x80004001,%eax; ret` (E_NOTIMPL). The constant body is retained
// as a metric stub, not reported as an implementation.
extern "C" long MS_ABI impl__SaveObject_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;
}

// Symbol: ?Scroll@XOleIPSite@COleControlSite@@UEAAJUtagSIZE@@@Z
// COleControlSite::XOleIPSite::Scroll() — no RVA of its own; slot 9 of the
// XOleIPSite vftable (0x328fa8) is the folded body 0x3ae0,
// `mov $0x1,%eax; ret`.  As an HRESULT that is S_FALSE: the site refuses to
// scroll and touches nothing.  Transcribed exactly; the generated `return 0`
// (S_OK) was the opposite answer and would tell a windowless control the
// container had scrolled it.
extern "C" long MS_ABI impl__Scroll_XOleIPSite_COleControlSite__UEAAJUtagSIZE___Z(
    void* pThisItf, SIZE scrollExtant) {
    (void)pThisItf; (void)scrollExtant;
    return S_FALSE;
}

// COleControlSite::XOleIPSite::ScrollRect() — the folded body at mfc140u
// 0x23c710 (see AdjustRect): module-state scope, E_NOTIMPL, no argument read.
extern "C" long MS_ABI impl__ScrollRect_XOleIPSite_COleControlSite__UEAAJHHPEBUtagRECT__0_Z(
    void* pThisItf, int dx, int dy, const RECT* prcScroll, const RECT* prcClip) {
    (void)dx; (void)dy; (void)prcScroll; (void)prcClip;
    SiteModuleStateGuard stateGuard(SiteFromPart(pThisItf, 0x140)->m_pModuleState);
    return E_NOTIMPL;
}

// COleControlSite::XOleIPSite::SetCapture() — mfc140u 0x23cb30:
//   AFX_MAINTAIN_STATE2(site->m_pModuleState);
//   if (fCapture) { CWnd::FromHandle(::SetCapture(m_pCtrlCont->m_pWnd->m_hWnd));
//                   m_pCtrlCont->m_pSiteCapture(+0xd0) = site; }
//   else          { m_pCtrlCont->m_pSiteCapture = NULL; ::ReleaseCapture(); }
//   return S_OK;
// The container's capture site is the OccContainerSiteState entry.
extern "C" long MS_ABI impl__SetCapture_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fCapture) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (fCapture) {
        impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::SetCapture(SiteContainerHwnd(pSite)));
        SetOccContainerCaptureSite(pSite->m_pCtrlCont, pSite);
    } else {
        SetOccContainerCaptureSite(pSite->m_pCtrlCont, nullptr);
        ::ReleaseCapture();
    }
    return S_OK;
}

// COleControlSite::XOleIPSite::SetFocus() — mfc140u 0x23cbb0:
//   AFX_MAINTAIN_STATE2(site->m_pModuleState);
//   if (fFocus) { m_pCtrlCont->m_pSiteFocus(+0xd8) = site;
//                 CWnd::SetFocus(m_pCtrlCont->m_pWnd); }        // 0x2a9b60
//   else        m_pCtrlCont->m_pSiteFocus = NULL;
//   return S_OK;
// The focus site is modelled by core/ole/COleControlContainer.cpp
// (SetOccContainerFocusSite).
extern "C" long MS_ABI impl__SetFocus_XOleIPSite_COleControlSite__UEAAJH_Z(
    void* pThisItf, int fFocus) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x140);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (fFocus) {
        SetOccContainerFocusSite(pSite->m_pCtrlCont, pSite);
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(pSite->m_pCtrlCont->m_pWnd);
    } else {
        SetOccContainerFocusSite(pSite->m_pCtrlCont, nullptr);
    }
    return S_OK;
}

// Symbol: ?ShowObject@XOleClientSite@COleControlSite@@UEAAJXZ
// The mfc140u lookup has no mapped RVA. The ANSI-twin entry RVA 0x23a900
// (mfc140) enters AFX_MAINTAIN_STATE2 using the module state at site+0x38,
// subtracts 0x138 to recover the site, calls AttachWindow (entry RVA 0x239a30,
// mfc140), and returns S_OK. The site overlay reserves the interface-part
// offset, so this calls the local AttachWindow thunk. That thunk captures the
// in-place HWND but does not attach a missing CWnd wrapper or set its absent
// m_pCtrlSite backlink.
extern "C" long MS_ABI impl__ShowObject_XOleClientSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    COleControlSite* pSite = reinterpret_cast<COleControlSite*>(
        static_cast<char*>(pThisItf) - 0x138);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    if (!pSite->m_lpInPlaceObject) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return E_UNEXPECTED;
    }
    impl__AttachWindow_COleControlSite__QEAAXXZ(pSite);
    return S_OK;
}

// Symbol: ?ShowPropertyFrame@XOleControlSite@COleControlSite@@UEAAJXZ
// No Unicode mapped RVA is available. In the ANSI twin, XOleControlSite
// vftable RVA 0x3290a0 slot 9 points to folded body RVA 0xf540, which returns
// E_NOTIMPL. The current bare constant is retained as a metric stub; retail
// itself does not show a property frame through this interface method.
extern "C" long MS_ABI impl__ShowPropertyFrame_XOleControlSite_COleControlSite__UEAAJXZ(void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;
}

// COleControlSite::XNotifyDBEvents::SyncAfter() — mfc140u 0x2406a0:
//   scope; hr = FireEvent(..., dscSyncAfter (6)); if (FAILED(hr)) return hr;
//   dsc = m_pDataSourceControl(+0xd8);
//   if (dsc && !dsc->m_bUpdateInProgress(+0x88)) {
//       reason = rgReasons[0].dwReason;
//       if (reason != 0x1e && reason != 0x1f && (dwEventWhat & 3) &&
//           reason != 2 && reason != 3) {
//           dsc->m_bUpdateInProgress = TRUE;  dsc->GetBoundClientRow();
//           dsc->m_bUpdateInProgress = FALSE; dsc->UpdateControls();   // slot 5
//       }
//   }
//   return S_OK;
extern "C" long MS_ABI impl__SyncAfter_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x170);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 6);
    if (hr < 0) return hr;
    SiteDscView* pDsc = static_cast<SiteDscView*>(SiteDataSourceControl(pSite));
    if (pDsc && pDsc->m_bUpdateInProgress == 0) {
        const DWORD reason = *static_cast<const DWORD*>(rgReasons);
        if (reason != 0x1e && reason != 0x1f && (dwEventWhat & 3) && reason != 2 && reason != 3) {
            pDsc->m_bUpdateInProgress = 1;
            impl__GetBoundClientRow_CDataSourceControl__QEAAJXZ(pDsc);
            pDsc->m_bUpdateInProgress = 0;
            DscUpdateControls(pDsc);
        }
    }
    return S_OK;
}

// COleControlSite::XNotifyDBEvents::SyncBefore() — mfc140u 0x240530:
//   scope; hr = FireEvent(..., dscSyncBefore (3)); if (FAILED(hr)) return hr;
//   reason = rgReasons[0].dwReason;
//   if ((reason == 2 || reason == 3 || reason == 0x14) && m_pDataSourceControl
//       && (dwEventWhat & 0x80))          // `test %sil,%sil; jns`
//       m_pDataSourceControl->UpdateCursor();            // slot 6, result ignored
//   return S_OK;
extern "C" long MS_ABI impl__SyncBefore_XNotifyDBEvents_COleControlSite__UEAAJKKQEAUtagDBNOTIFYREASON___Z(
    void* pThisItf, unsigned long dwEventWhat, unsigned long cReasons, void* rgReasons) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x170);
    SiteModuleStateGuard stateGuard(pSite->m_pModuleState);
    long hr = impl__FireEvent_XNotifyDBEvents_COleControlSite__QEAAJKKQEAUtagDBNOTIFYREASON__W4DSCSTATE___Z(
        pThisItf, dwEventWhat, cReasons, rgReasons, 3);
    if (hr < 0) return hr;
    const DWORD reason = *static_cast<const DWORD*>(rgReasons);
    if (reason == 2 || reason == 3 || reason == 0x14) {
        void* pDsc = SiteDataSourceControl(pSite);
        if (pDsc && (dwEventWhat & 0x80)) DscUpdateCursor(pDsc);
    }
    return S_OK;
}

// COleControlSite::XOleControlSite::TransformCoords() — mfc140u 0x23cc70, no
// module-state scope:
//   CDC dc; dc.Attach(::GetDC(site->m_hWnd(+0x48)));      // part 0x148 - 0x100
//   if (dwFlags & XFORMCOORDS_HIMETRICTOCONTAINER) {
//       CSize sz(*pPtlHimetric); dc.HIMETRICtoDP(&sz);
//       if (dwFlags & XFORMCOORDS_SIZE)  ptf = ((float)labs(sz.cx), (float)labs(sz.cy));
//       else if (dwFlags & XFORMCOORDS_POSITION) ptf = ((float)sz.cx, (float)sz.cy);
//       else hr = E_INVALIDARG;
//   } else if (dwFlags & XFORMCOORDS_CONTAINERTOHIMETRIC) {
//       CSize sz((int)ptf.x, (int)ptf.y);                   // cvttss2si
//       dc.DPtoHIMETRIC(&sz);
//       if (dwFlags & XFORMCOORDS_SIZE)  ptl = (labs(sz.cx), labs(sz.cy));
//       else if (dwFlags & XFORMCOORDS_POSITION) ptl = sz;
//       else hr = E_INVALIDARG;
//   } else hr = E_INVALIDARG;
//   ~CDC: if (m_hDC) ::DeleteDC(Detach());   return hr;
// Retail really frees the ::GetDC handle with DeleteDC (the inlined ~CDC);
// that is reproduced.
extern "C" long MS_ABI impl__TransformCoords_XOleControlSite_COleControlSite__UEAAJPEAU_POINTL__PEAUtagPOINTF__K_Z(
    void* pThisItf, void* pPtlHimetric, void* pPtfContainer, unsigned long dwFlags) {
    COleControlSite* pSite = SiteFromPart(pThisItf, 0x148);
    POINTL* ptl = static_cast<POINTL*>(pPtlHimetric);
    POINTF* ptf = static_cast<POINTF*>(pPtfContainer);
    HRESULT hr = S_OK;
    CDC dc;
    impl__Attach_CDC__QEAAHPEAUHDC_____Z(&dc, ::GetDC(pSite->m_hWnd));
    if (dwFlags & XFORMCOORDS_HIMETRICTOCONTAINER) {
        SIZE sz = { ptl->x, ptl->y };
        impl__HIMETRICtoDP_CDC__QEBAXPEAUtagSIZE___Z(&dc, &sz);
        if (dwFlags & XFORMCOORDS_SIZE) {
            ptf->x = static_cast<float>(labs(sz.cx));
            ptf->y = static_cast<float>(labs(sz.cy));
        } else if (dwFlags & XFORMCOORDS_POSITION) {
            ptf->x = static_cast<float>(sz.cx);
            ptf->y = static_cast<float>(sz.cy);
        } else {
            hr = E_INVALIDARG;
        }
    } else if (dwFlags & XFORMCOORDS_CONTAINERTOHIMETRIC) {
        SIZE sz = { static_cast<LONG>(ptf->x), static_cast<LONG>(ptf->y) };
        impl__DPtoHIMETRIC_CDC__QEBAXPEAUtagSIZE___Z(&dc, &sz);
        if (dwFlags & XFORMCOORDS_SIZE) {
            ptl->x = labs(sz.cx);
            ptl->y = labs(sz.cy);
        } else if (dwFlags & XFORMCOORDS_POSITION) {
            ptl->x = sz.cx;
            ptl->y = sz.cy;
        } else {
            hr = E_INVALIDARG;
        }
    } else {
        hr = E_INVALIDARG;
    }
    return hr;
}

// Symbol: ?TranslateAcceleratorW@XOleControlSite@COleControlSite@@UEAAJPEAUtagMSG@@K@Z
// COleControlSite::XOleControlSite::TranslateAccelerator() — no RVA of its
// own; slot 7 of the XOleControlSite vftable (0x3290a0) is the folded 0xf540,
// an unconditional E_NOTIMPL that reads neither pMsg nor grfModifiers.
// Transcribed exactly; the generated `return 0` claimed the container had
// consumed the keystroke.
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleControlSite_COleControlSite__UEAAJPEAUtagMSG__K_Z(
    void* pThisItf, MSG* pMsg, unsigned long grfModifiers) {
    (void)pThisItf; (void)pMsg; (void)grfModifiers;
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
