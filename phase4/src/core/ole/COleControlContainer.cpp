// ActiveX container and mixed dialog control order.
#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/RegcoreSupport.h"
#include "detail/OleSiteParts.h"
#include "detail/InterfaceMapsSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#include <cstddef>
#include <cstdlib>
#include <vector>
#include <olectl.h>
#include "detail/VirtualCall.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// Ambient DISPIDs the shared support header does not already define.
#ifndef DISPID_AMBIENT_AUTOCLIP
#define DISPID_AMBIENT_AUTOCLIP        (-715)
#endif
#ifndef DISPID_AMBIENT_MESSAGEREFLECT
#define DISPID_AMBIENT_MESSAGEREFLECT  (-706)
#endif

//-----------------------------------------------------------------------------
// Thunks used from this file.  C++ methods of other translation units exist in
// this DLL only as their extern "C" impl__ aliases, so they are called through
// those; each name below was verified to have a definition in phase4/src.
//-----------------------------------------------------------------------------
extern "C" int MS_ABI impl__GetWindowTextW_CWnd__QEBAHPEA_WH_Z(
    const CWnd* pThis, wchar_t* lpszStringBuf, int nMaxCount);
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(
    CWnd* pThis, const wchar_t* lpszString);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__CreateControlSite_CWnd__MEAAHPEAVCOleControlContainer__PEAPEAVCOleControlSite__IAEBU_GUID___Z(
    CWnd* pThis, COleControlContainer* pContainer, COleControlSite** ppSite,
    unsigned int nID, const GUID* pClsid);
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(
    COleControlSite* pThis, int bFreeze);
extern "C" void MS_ABI impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z(
    COleControlSite* pThis, long dispid, unsigned short vtProp, void* pvProp);
extern "C" int MS_ABI impl__SafeSetProperty_COleControlSite__UEAAHJGZZ(
    COleControlSite* pThis, long dispid, unsigned short vtProp, ...);
extern "C" long MS_ABI impl__CreateControl_COleControlSite__UEAAJPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_W_Z(
    COleControlSite* pThis, CWnd* pWndCtrl, const _GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT* prect, unsigned int nID, CFile* pPersist,
    int bStorage, wchar_t* bstrLicKey);
// CCmdTarget::GetThisDispatchMap -- the base map COleControlContainer's own
// AFX_DISPMAP chains to (retail 0x328d38+0x00 holds 0x1dc780, which the RVA map
// names ?GetThisDispatchMap@CCmdTarget@@KAPEBUAFX_DISPMAP@@XZ).  Defined in
// core/runtime/CCmdTarget.cpp:998.
extern "C" const void* MS_ABI impl__GetThisDispatchMap_CCmdTarget__KAPEBUAFX_DISPMAP__XZ();

// Forward declarations of this file's own exports that other bodies here call,
// exactly as the retail bodies call them through the container vftable.
extern "C" void MS_ABI impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z(
    COleControlContainer* pThis, int nIDButton, unsigned int nCheck);
extern "C" void MS_ABI impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z(
    const COleControlContainer* pThis, int nID, HWND* phWnd);
extern "C" CWnd* MS_ABI impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z(
    const COleControlContainer* pThis, int nID);
extern "C" int MS_ABI impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z(
    const COleControlContainer* pThis, int nID, wchar_t* lpStr, int nMaxCount);
extern "C" void MS_ABI impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z(
    COleControlContainer* pThis, int nID, const wchar_t* lpszString);
extern "C" void MS_ABI impl__CreateOleFont_COleControlContainer__QEAAXPEAVCFont___Z(
    COleControlContainer* pThis, CFont* pFont);
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const POINT* ppt, const SIZE* psize, unsigned int nID,
    CFile* pPersist, int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite);
extern "C" int MS_ABI impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const void* pInfo,
    const wchar_t* lpszWindowName, unsigned long dwStyle, const POINT* ppt, const SIZE* psize,
    unsigned int nID, CFile* pPersist, int bStorage, wchar_t* bstrLicKey,
    COleControlSite** ppSite);

static_assert(sizeof(COleControlContainer) == 0xf8);
static_assert(offsetof(COleControlContainer, m_siteMap) == 0x48);
static_assert(offsetof(COleControlContainer, m_listSitesOrWnds) == 0x80);
static_assert(offsetof(COleControlContainer, m_pOleFont) == 0xc0);
static_assert(offsetof(COleControlContainer, m_pSiteFocus) == 0xd8);
static_assert(offsetof(COleControlContainer, m_xOleIPFrame) == 0xe8);

namespace {

// The layout of CControlCreationInfo as pinned in
// phase4/src/detail/CControlCreationInfoSupport.h (HandleKind m_hk at 0,
// intptr_t m_nHandle at 8, CLSID m_clsid at 16; total size 32).
struct CreationInfoLayout {
    int      m_hk;
    int      _pad0;
    intptr_t m_nHandle;
    CLSID    m_clsid;
};
static_assert(sizeof(CreationInfoLayout) == 32, "CControlCreationInfo is 32 bytes");
static_assert(offsetof(CreationInfoLayout, m_nHandle) == 8, "m_nHandle at +0x08");
static_assert(offsetof(CreationInfoLayout, m_clsid) == 16, "m_clsid at +0x10");
const int kCreationInfoNullHandle = 2;   // HandleKind::NullHandle

//-----------------------------------------------------------------------------
// COleControlContainer's own AFX_DISPMAP, rebuilt from retail .rdata.
//
// The class's map lives at RVA 0x328d38 and its four qwords were read out of
// the image:
//     +0x00 pfnGetBaseMap  = 0x1dc780 = CCmdTarget::GetThisDispatchMap
//     +0x08 lpEntries      = 0x346ba0
//     +0x10 lpEntryCount   = 0x3ab728  (holds 0xffffffff, the "not counted
//                                       yet" sentinel BEGIN_DISPATCH_MAP seeds)
//     +0x18 lpStockPropMask= 0x3ab72c  (holds 0xffffffff, same sentinel)
// The entry array at 0x346ba0 is a single 0x40-byte terminator record whose 64
// bytes are, verbatim:
//     00..07 lpszName    = NULL
//     08..0f lDispID     = 0xffffffff (-1)
//     10..17 lpszParams  = NULL
//     18..1f vt          = 0x0018 = VT_VOID
//     20..2f pfn/pfnSet  = NULL
//     30..37 nPropOffset = (size_t)-1        <- the terminator test
//     38..3f flags       = 0
// i.e. COleControlContainer declares no dispatch entries of its own and simply
// chains to CCmdTarget.  The structure layout below mirrors the one pinned by
// static_asserts in core/runtime/CCmdTarget.cpp:100-120 (that translation unit
// declares the types privately, so they are re-declared here rather than
// shared); the same static_asserts are repeated so the two cannot drift.
struct DispMapEntryLayout {
    const wchar_t* lpszName;     // +0x00
    long           lDispID;      // +0x08
    const char*    lpszParams;   // +0x10
    unsigned short vt;           // +0x18
    void*          pfn;          // +0x20
    void*          pfnSet;       // +0x28
    size_t         nPropOffset;  // +0x30
    int            flags;        // +0x38
};
static_assert(offsetof(DispMapEntryLayout, lDispID) == 0x08, "lDispID at +0x08");
static_assert(offsetof(DispMapEntryLayout, vt) == 0x18, "vt at +0x18");
static_assert(offsetof(DispMapEntryLayout, nPropOffset) == 0x30, "nPropOffset at +0x30");
static_assert(sizeof(DispMapEntryLayout) == 0x40, "AFX_DISPMAP_ENTRY stride is 0x40");

typedef const void* (MS_ABI* PfnGetBaseDispMap)();

struct DispMapLayout {
    PfnGetBaseDispMap    pfnGetBaseMap;    // +0x00
    const DispMapEntryLayout* lpEntries;   // +0x08
    unsigned int*        lpEntryCount;     // +0x10
    unsigned long*       lpStockPropMask;  // +0x18
};
static_assert(sizeof(DispMapLayout) == 0x20, "AFX_DISPMAP is four pointers");

const DispMapEntryLayout g_dispEntries_COleControlContainer[] = {
    { nullptr, -1, nullptr, /*VT_VOID*/ 24, nullptr, nullptr, (size_t)-1, 0 }
};
unsigned int  g_dispEntryCount_COleControlContainer   = 0xffffffffu;
unsigned long g_dispStockPropMask_COleControlContainer = 0xffffffffu;
const DispMapLayout g_dispatchMap_COleControlContainer = {
    &impl__GetThisDispatchMap_CCmdTarget__KAPEBUAFX_DISPMAP__XZ,
    g_dispEntries_COleControlContainer,
    &g_dispEntryCount_COleControlContainer,
    &g_dispStockPropMask_COleControlContainer
};

HWND ContainerHwnd(const COleControlContainer* pThis) {
    return (pThis && pThis->m_pWnd) ? pThis->m_pWnd->m_hWnd : nullptr;
}

template <class F>
void ForEachSite(const COleControlContainer* pThis, F fn) {
    if (!pThis) {
        return;
    }
    CPtrList::POSITION pos = pThis->m_listSitesOrWnds.GetHeadPosition();
    while (pos != CPtrList::POSITION(nullptr)) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(pThis->m_listSitesOrWnds.GetNext(pos));
        COleControlSite* pSite = entry ? entry->m_pSite : nullptr;
        if (pSite) {
            fn(pSite);
        }
    }
}

DWORD SiteMiscStatusOf(COleControlSite* pSite) {
    DWORD dwMisc = 0;
    if (pSite && pSite->m_lpObject) {
        if (FAILED(pSite->m_lpObject->GetMiscStatus(DVASPECT_CONTENT, &dwMisc))) {
            dwMisc = 0;
        }
    }
    return dwMisc;
}

}  // namespace

// Cross-TU access to the two container members above that other OLE
// translation units touch in retail: COleControlSite::SetFocus(MSG*) stores
// the focus site (+0xd8), and COccManager::UIDeactivateIfNecessary reads the
// UI-active site (+0xc8).  Not exports; plain external-linkage helpers.
namespace openmfc { namespace detail { namespace olecore {
void SetOccContainerFocusSite(COleControlContainer* pCont, COleControlSite* pSite) {
    if (pCont) {
        pCont->m_pSiteFocus = pSite;
    }
}
COleControlSite* GetOccContainerUIActiveSite(const COleControlContainer* pCont) {
    return pCont ? pCont->m_pSiteUIActive : nullptr;
}
} } }

// Symbol: ??0COleControlContainer@@QEAA@PEAVCWnd@@@Z
namespace { void InitializeOleControlContainerInterfaces(COleControlContainer* self); }

extern "C" COleControlContainer* MS_ABI impl___0COleControlContainer__QEAA_PEAVCWnd___Z(
    COleControlContainer* self, CWnd* host) {
    return self ? ::new(self) COleControlContainer(host) : nullptr;
}

COleControlContainer::COleControlContainer(CWnd* host) : m_pWnd(host) {
    InitializeOleControlContainerInterfaces(this);
}

COleControlContainer::~COleControlContainer() {
    while (!m_listSitesOrWnds.IsEmpty()) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(m_listSitesOrWnds.RemoveHead());
        if (!entry) continue;
        delete entry->m_pSite;
        delete entry;
    }
    if (m_pOleFont) m_pOleFont->Release();
    if (m_pWnd && m_pWnd->m_pCtrlCont == this) m_pWnd->m_pCtrlCont = nullptr;
}

COleControlSite* COleControlContainer::CreateSite(COleControlContainer* owner) {
    auto* site = new COleControlSite(owner ? owner : this);
    m_listSitesOrWnds.AddTail(new COleControlSiteOrWnd{nullptr, site, FALSE});
    return site;
}

BOOL COleControlContainer::DeleteSite(COleControlSite* site) {
    if (!site) return FALSE;
    auto pos = m_listSitesOrWnds.GetHeadPosition();
    while (pos != nullptr) {
        auto here = pos;
        auto* entry = static_cast<COleControlSiteOrWnd*>(m_listSitesOrWnds.GetNext(pos));
        if (entry && entry->m_pSite == site) {
            m_listSitesOrWnds.RemoveAt(here);
            delete entry;
            delete site;
            return TRUE;
        }
    }
    return FALSE;
}

COleControlSite* COleControlContainer::FindItem(UINT id) const {
    auto pos = m_listSitesOrWnds.GetHeadPosition();
    while (pos != nullptr) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(m_listSitesOrWnds.GetNext(pos));
        if (entry && entry->m_pSite && static_cast<UINT>(entry->m_pSite->GetDlgCtrlID()) == id)
            return entry->m_pSite;
    }
    return nullptr;
}

extern "C" void MS_ABI impl__AttachControlSite_COleControlContainer__QEAAXPEAVCWnd__I_Z(
    COleControlContainer* pThis, CWnd* pWnd, unsigned int nIDC) {
    if (!pThis || !pWnd) return;
    auto* site = nIDC ? pThis->FindItem(nIDC)
                      : static_cast<COleControlSite*>(pThis->m_siteMap.GetValueAt(pWnd->m_hWnd));
    if (!site) return;
    if (site->m_pWndCtrl && site->m_pWndCtrl->m_pCtrlSite == site)
        site->m_pWndCtrl->m_pCtrlSite = nullptr;
    if (pWnd->m_pCtrlSite && pWnd->m_pCtrlSite->m_pWndCtrl == pWnd)
        pWnd->m_pCtrlSite->m_pWndCtrl = nullptr;
    site->m_pWndCtrl = pWnd;
    pWnd->m_pCtrlSite = site;
}

// Symbol: ?BroadcastAmbientPropertyChange@COleControlContainer@@UEAAXJ@Z
// COleControlContainer::BroadcastAmbientPropertyChange(DISPID) — retail
// 0x233bc0.  Walks m_listSitesOrWnds from its head (+0x88) and for every
// element whose site (+0x08) is non-null and whose site has an IOleObject
// (+0x80):
//     QueryInterface(IID_IOleControl, GUID at 0x2d7c38) on the IOleObject;
//     if it succeeds, OnAmbientPropertyChange(dispid) (IOleControl slot 5 =
//     0x28) then Release (slot 2 = 0x10).
// The GUID at 0x2d7c38 is identified as IID_IOleControl by
// COleControlSite::FreezeEvents (0x2399c0), which uses the same one.
extern "C" void MS_ABI impl__BroadcastAmbientPropertyChange_COleControlContainer__UEAAXJ_Z(
    COleControlContainer* pThis, long dispid) {
    ForEachSite(pThis, [dispid](COleControlSite* pSite) {
        if (!pSite->m_lpObject) {
            return;
        }
        IOleControl* pControl = nullptr;
        if (FAILED(pSite->m_lpObject->QueryInterface(
                IID_IOleControl, reinterpret_cast<void**>(&pControl))) || !pControl) {
            return;
        }
        pControl->OnAmbientPropertyChange(dispid);
        pControl->Release();
    });
}

// Symbol: ?CheckDlgButton@COleControlContainer@@UEAAXHI@Z
extern "C" void MS_ABI impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z(
    COleControlContainer* pThis, int nIDButton, unsigned int nCheck) {
    if (!pThis) {
        return;
    }
    HWND hWnd = nullptr;
    openmfc::detail::Virtual<30>(impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z)(pThis, nIDButton, &hWnd);
    if (!hWnd) {
        return;
    }
    COleControlSite* pSite = pThis->FindItem(static_cast<UINT>(nIDButton));
    if (pSite) {
        pSite->SafeSetProperty(DISPID_VALUE, VT_I4, static_cast<long>(nCheck));
        return;
    }
    ::SendMessageW(hWnd, BM_SETCHECK, static_cast<WPARAM>(nCheck), 0);
}

// Symbol: ?CheckRadioButton@COleControlContainer@@UEAAXHHH@Z
// COleControlContainer::CheckRadioButton(int, int, int) — retail 0x234740:
//     if (nIDFirstButton > nIDLastButton) return;            // the leading cmp/jg
//     for (int i = nIDFirstButton; i <= nIDLastButton; ++i)
//         CheckDlgButton(i, i == nIDCheckButton);            // vftable slot 0xe0
// (The `sete` feeding r8d is the i == nIDCheckButton test.)
extern "C" void MS_ABI impl__CheckRadioButton_COleControlContainer__UEAAXHHH_Z(
    COleControlContainer* pThis, int nIDFirstButton, int nIDLastButton, int nIDCheckButton) {
    if (!pThis || nIDFirstButton > nIDLastButton) {
        return;
    }
    for (int nID = nIDFirstButton; nID <= nIDLastButton; ++nID) {
        openmfc::detail::Virtual<28>(impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z)(
            pThis, nID, static_cast<unsigned int>(nID == nIDCheckButton));
    }
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBU_GUID@@PEB_WKAEBUtagRECT@@IPEAVCFile@@HPEA_WPEAPEAVCOleControlSite@@@Z
// COleControlContainer::CreateControl(..., const RECT&, ...) — retail 0x233c60
// (mfc140.dll's ...PEBD... overload; identical apart from the string type).
// It copies the rectangle to a local, splits it into a POINT (left, top) and a
// SIZE (right-left, bottom-top), and tail-calls the POINT/SIZE overload
// (0x233fe0) with every other argument unchanged.
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT* prect, unsigned int nID, CFile* pPersist,
    int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite) {
    if (!prect) {
        return FALSE;
    }
    POINT pt = { prect->left, prect->top };
    SIZE  sz = { prect->right - prect->left, prect->bottom - prect->top };
    return impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, pClsid, lpszWindowName, dwStyle, &pt, &sz, nID,
        pPersist, bStorage, bstrLicKey, ppSite);
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBU_GUID@@PEB_WKPEBUtagPOINT@@PEBUtagSIZE@@IPEAVCFile@@HPEA_WPEAPEAVCOleControlSite@@@Z
// COleControlContainer::CreateControl(..., const POINT*, const SIZE*, ...) —
// retail 0x233fe0.  Builds a CControlCreationInfo on the stack --
// {m_hk = 2 (NullHandle), m_nHandle = 0, m_clsid = *pClsid} -- and tail-calls
// CreateControlCommon (0x233da0) with it plus all of its own arguments.
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const POINT* ppt, const SIZE* psize, unsigned int nID,
    CFile* pPersist, int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite) {
    if (!pClsid) {
        return FALSE;
    }
    CreationInfoLayout info;
    info.m_hk = kCreationInfoNullHandle;
    info._pad0 = 0;
    info.m_nHandle = 0;
    info.m_clsid = *pClsid;
    return impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, pClsid, &info, lpszWindowName, dwStyle, ppt, psize, nID,
        pPersist, bStorage, bstrLicKey, ppSite);
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBVCControlCreationInfo@@KPEBUtagPOINT@@PEBUtagSIZE@@I@Z
// COleControlContainer::CreateControl(CWnd*, const CControlCreationInfo&, ...)
// — retail 0x233d40 tail-calls CreateControlCommon (0x233da0) passing
// &info.m_clsid (+0x10) as the CLSID and the info itself, with a NULL window
// name and zeroes for pPersist / bStorage / bstrLicKey / ppSite.
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBVCControlCreationInfo__KPEBUtagPOINT__PEBUtagSIZE__I_Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const void* pInfo, unsigned long dwStyle,
    const POINT* ppt, const SIZE* psize, unsigned int nID) {
    if (!pInfo) {
        return FALSE;
    }
    const CreationInfoLayout* info = static_cast<const CreationInfoLayout*>(pInfo);
    return impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, &info->m_clsid, pInfo, nullptr, dwStyle, ppt, psize, nID,
        nullptr, 0, nullptr, nullptr);
}

extern "C" int MS_ABI impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const void* pInfo,
    const wchar_t* lpszWindowName, unsigned long dwStyle, const POINT* ppt, const SIZE* psize,
    unsigned int nID, CFile* pPersist, int bStorage, wchar_t* bstrLicKey,
    COleControlSite** ppSite) {
    if (ppSite) *ppSite = nullptr;
    if (!pThis || !pThis->m_pWnd || !pClsid || !pInfo) return FALSE;
    COleControlSite* site = nullptr;
    if (!pThis->m_pWnd->CreateControlSite(pThis, &site, nID, *pClsid)) return FALSE;
    if (!site) {
        auto* manager = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager;
        site = manager ? manager->CreateSite(pThis, *static_cast<const CControlCreationInfo*>(pInfo))
                       : new COleControlSite(pThis);
    }
    if (!site) return FALSE;
    auto& info = *static_cast<const CreationInfoLayout*>(pInfo);
    HRESULT hr = info.m_hk == kCreationInfoNullHandle
        ? site->CreateControl(pWndCtrl, *pClsid, lpszWindowName, dwStyle, ppt, psize, nID,
                              pPersist, bStorage, bstrLicKey)
        : site->CreateControlCommon(pWndCtrl, *pClsid,
                *static_cast<const CControlCreationInfo*>(pInfo), lpszWindowName,
                dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey);
    if (FAILED(hr)) {
        delete site;
        return FALSE;
    }
    pThis->m_listSitesOrWnds.AddTail(new COleControlSiteOrWnd{nullptr, site, FALSE});
    if (site->m_hWnd) pThis->m_siteMap.SetAt(site->m_hWnd, site);
    if (ppSite) *ppSite = site;
    return TRUE;
}

namespace {

// The body of CreateOleFont below, reached both from the export and from
// GetAmbientProp's DISPID_AMBIENT_FONT arm (which is how retail reaches it
// too: 0x234245 calls 0x2343f0).
void CreateOleFontFromHandle(COleControlContainer* pThis, HFONT hFont) {
    if (!pThis) {
        return;
    }

    // Retail: if the CFont argument is NULL or carries no handle (+0x08), it
    // attaches DEFAULT_GUI_FONT (0x11); if that is NULL too, SYSTEM_FONT
    // (0x0d); if that is NULL as well it stores NULL in m_pOleFont and gives up.
    if (!hFont) {
        hFont = static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    }
    if (!hFont) {
        hFont = static_cast<HFONT>(::GetStockObject(SYSTEM_FONT));
    }
    if (!hFont) {
        if (pThis->m_pOleFont) {
            pThis->m_pOleFont->Release();
            pThis->m_pOleFont = nullptr;
        }
        return;
    }

    LOGFONTW lf;
    memset(&lf, 0, sizeof(lf));
    ::GetObjectW(hFont, static_cast<int>(sizeof(lf)), &lf);

    // Retail (0x234481 onwards) fills a FONTDESC from the LOGFONT: face name,
    // lfWeight, lfCharSet, lfItalic, lfUnderline, lfStrikeOut, and a size of
    // abs(lfHeight) * 720000 / GetDeviceCaps(dc, LOGPIXELSY) in CY units,
    // where dc is a CWindowDC on m_pWnd.  (720000 = 72 points-per-inch scaled
    // by CY's 10000.)
    HDC hdc = ::GetWindowDC(ContainerHwnd(pThis));
    int nLogPixelsY = hdc ? ::GetDeviceCaps(hdc, LOGPIXELSY) : 0;
    if (hdc) {
        ::ReleaseDC(ContainerHwnd(pThis), hdc);
    }
    if (nLogPixelsY == 0) {
        nLogPixelsY = 96;
    }
    long nHeight = lf.lfHeight < 0 ? -lf.lfHeight : lf.lfHeight;

    FONTDESC fd;
    memset(&fd, 0, sizeof(fd));
    fd.cbSizeofstruct = sizeof(FONTDESC);
    fd.lpstrName      = lf.lfFaceName;
    // Retail does this arithmetic in 32 bits (imul/cltd/idiv at 0x2344eb) and
    // stores the quotient in cySize.Lo with cySize.Hi = 0.
    fd.cySize.int64   = static_cast<LONGLONG>(
                            static_cast<long>(nHeight * 720000L / nLogPixelsY));
    fd.sWeight        = static_cast<SHORT>(lf.lfWeight);
    fd.sCharset       = static_cast<SHORT>(lf.lfCharSet);
    fd.fItalic        = lf.lfItalic;
    fd.fUnderline     = lf.lfUnderline;
    fd.fStrikethrough = lf.lfStrikeOut;

    // Retail releases the previous m_pOleFont (+0xc0) through IUnknown slot 2
    // and NULLs it before the create, and NULLs it again if the create fails.
    // (Deviation: on the "no stock font at all" path above, retail 0x23445e
    // simply stores NULL over m_pOleFont without releasing what was there;
    // this releases it first.  Deviation: retail divides by
    // GetDeviceCaps(LOGPIXELSY) unguarded, so a DC it could not open would
    // fault; the 96 dpi fallback above is OpenMFC's.)
    if (pThis->m_pOleFont) {
        pThis->m_pOleFont->Release();
        pThis->m_pOleFont = nullptr;
    }
    IFontDisp* pFont = nullptr;
    if (FAILED(::OleCreateFontIndirect(&fd, IID_IFontDisp, reinterpret_cast<void**>(&pFont)))) {
        pFont = nullptr;
    }
    pThis->m_pOleFont = pFont;
}

}  // namespace

// Symbol: ?CreateOleFont@COleControlContainer@@QEAAXPEAVCFont@@@Z
// COleControlContainer::CreateOleFont(CFont*) — retail 0x2343f0; the body is
// transcribed in CreateOleFontFromHandle above.  Retail reads the font handle
// out of the CFont at +0x08 (CGdiObject::m_hObject), which is where OpenMFC's
// CGdiObject keeps it too.
extern "C" void MS_ABI impl__CreateOleFont_COleControlContainer__QEAAXPEAVCFont___Z(
    COleControlContainer* pThis, CFont* pFont) {
    CreateOleFontFromHandle(pThis, pFont ? static_cast<HFONT>(pFont->m_hObject) : nullptr);
}

// Dialog templates include ordinary windows and hosted controls in tab order.
// Keep sites alive while replacing the window records, including repeated IDs.
extern "C" int MS_ABI impl__FillListSitesOrWnds_COleControlContainer__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z(
    COleControlContainer* self, _AFX_OCC_DIALOG_INFO* info) {
    if (!self || !info || (info->m_cItems && !info->m_pItemInfo)) return FALSE;
    auto& entries = self->m_listSitesOrWnds;
    std::vector<COleControlSiteOrWnd*> sites;
    while (!entries.IsEmpty()) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(entries.RemoveHead());
        if (entry && entry->m_pSite) sites.push_back(entry);
        else delete entry;
    }
    HWND parent = self->m_pWnd ? self->m_pWnd->m_hWnd : nullptr;
    std::vector<HWND> children;
    if (parent) {
        for (HWND child = ::GetWindow(parent, GW_CHILD); child; child = ::GetWindow(child, GW_HWNDNEXT)) {
            if (!self->m_siteMap.GetValueAt(child)) children.push_back(child);
        }
    }
    for (UINT i = 0; i < info->m_cItems; ++i) {
        const auto& item = info->m_pItemInfo[i];
        COleControlSiteOrWnd* match = nullptr;
        for (auto& site : sites) {
            if (site && static_cast<UINT>(site->m_pSite->GetDlgCtrlID()) == item.nId) {
                match = site;
                site = nullptr;
                break;
            }
        }
        if (!match) {
            for (auto& child : children) {
                if (child && static_cast<UINT>(::GetDlgCtrlID(child)) == item.nId) {
                    match = new COleControlSiteOrWnd{child, nullptr, item.bAutoRadioButton};
                    child = nullptr;
                    break;
                }
            }
        }
        if (match) entries.AddTail(match);
    }
    for (auto* site : sites) {
        if (site) entries.AddTail(site);
    }
    return TRUE;
}

// Symbol: ?FreezeAllEvents@COleControlContainer@@QEAAXH@Z
// COleControlContainer::FreezeAllEvents(BOOL) — retail 0x2345a0: walks
// m_listSitesOrWnds from its head (+0x88) and calls
// COleControlSite::FreezeEvents(bFreeze) (0x2399c0) on every element whose
// site (+0x08) is non-null.
extern "C" void MS_ABI impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(
    COleControlContainer* pThis, int bFreeze) {
    ForEachSite(pThis, [bFreeze](COleControlSite* pSite) {
        impl__FreezeEvents_COleControlSite__QEAAXH_Z(pSite, bFreeze);
    });
}

// Symbol: ?GetAmbientProp@COleControlContainer@@UEAAHPEAVCOleControlSite@@JPEAUtagVARIANT@@@Z
// COleControlContainer::GetAmbientProp(COleControlSite*, DISPID, VARIANT*) —
// retail 0x234120.  The body is a jump table over (dispid + 0x2cc), i.e. the
// 16 DISPIDs -716..-701; the table itself is at RVA 0x2343a4 and was read out
// of the image.  Anything outside that range, and DISPID_AMBIENT_TEXTALIGN,
// falls to 0x23438b: `xor %eax,%eax; ret` -- return FALSE, VARIANT untouched.
// Per-arm bodies:
//   -716 APPEARANCE        (0x23417f) vt = VT_I2,   iVal = 1
//   -715 AUTOCLIP          (0x23415f) vt = VT_BOOL, VARIANT_TRUE
//   -714 SUPPORTSMNEMONICS (0x23415f) vt = VT_BOOL, VARIANT_TRUE
//   -713 DISPLAYASDEFAULT  (0x234280) vt = VT_BOOL, TRUE iff the *site*'s
//                                     cached misc status (+0xb0) has
//                                     OLEMISC_ACTSLIKEBUTTON (0x1000) and its
//                                     m_dwStyle (+0xac) has bit 0
//                                     (BS_DEFPUSHBUTTON)
//   -712 SHOWHATCHING      (0x234176) vt = VT_BOOL, VARIANT_FALSE
//   -711 SHOWGRABHANDLES   (0x234176) vt = VT_BOOL, VARIANT_FALSE
//   -710 UIDEAD            (0x234176) vt = VT_BOOL, VARIANT_FALSE
//   -709 USERMODE          (0x23415f) vt = VT_BOOL, VARIANT_TRUE
//   -708 TEXTALIGN         (0x23438b) return FALSE
//   -707 SCALEUNITS        (0x2342ff) see below
//   -706 MESSAGEREFLECT    (0x23415f) vt = VT_BOOL, VARIANT_TRUE
//   -705 LOCALEID          (0x2342b4) vt = VT_I4,   lVal = ::GetThreadLocale()
//   -704 FORECOLOR         (0x234196) vt = VT_I4,   lVal = cached +0xbc
//   -703 FONT              (0x234215) see below
//   -702 DISPLAYNAME       (0x2342c5) see below
//   -701 BACKCOLOR         (0x234196) vt = VT_I4,   lVal = cached +0xb8
// The colour arm (0x234196) recomputes the pair whenever the cached back
// colour (+0xb8) is -1: it opens a CWindowDC on m_pWnd, sends
// WM_CTLCOLORSTATIC (0x138) to m_pWnd->m_hWnd with the DC as wParam and the
// same HWND as lParam, then caches ::GetBkColor into +0xb8 and
// ::GetTextColor into +0xbc.  (Verified by resolving the two IAT slots:
// 0x2c4178 = GDI32!GetBkColor, 0x2c4228 = GDI32!GetTextColor.)
// The font arm (0x234215) creates m_pOleFont (+0xc0) on first use from
// ::SendMessage(m_pWnd->m_hWnd, WM_GETFONT, 0, 0) via CreateOleFont, returns
// FALSE if that still leaves it NULL, and otherwise AddRefs it and stores the
// IFont* straight into the VT_DISPATCH slot without a QueryInterface.
//
// The SCALEUNITS (0x2342ff) and DISPLAYNAME (0x2342c5) arms both start by
// loading the qword at the process-global 0x3ab440 and calling its vtable slot
// 3 with 0x3ab440 itself as `this`.  That global is MFC's string manager: its
// vptr is 0x32f700, whose slot 3 is ?GetNilString@CAfxStringMgr@@, so the call
// is nothing more exotic than a default-constructed, EMPTY CString --
// `lea 0x18(%rax)` is the CStringData -> character-data step, and the
// `lock xadd %eax,0x10(%rdx)` at the end of both arms is that CString's
// destructor releasing the nil CStringData again.  So:
//   DISPLAYNAME (0x2342c5) is `CString str; pvar->vt = VT_BSTR;
//                              pvar->bstrVal = str.AllocSysString();
//                              return TRUE;` -- an empty BSTR, not a failure.
//   SCALEUNITS  (0x2342ff) is the same CString loaded from string resource
//                              0xF1C0 (= AFX_IDS_OCC_SCALEUNITS_PIXELS,
//                              afxres.h:525) through
//                              AfxFindStringResourceHandle (0x2accf0) and
//                              CStringA::LoadString (0xdc00), then returned as
//                              a BSTR; a missing handle or a zero-length load
//                              throws (0x225b80 = AfxThrowInvalidArgException).
//                              That resource is in mfc140.dll's own string
//                              table (RT_STRING block 3869, index 0) and its
//                              value there is the literal "pixels", extracted
//                              from the image.  OpenMFC ships no MFC string
//                              table, so the literal is used directly; an
//                              application that overrides 0xF1C0 -- which
//                              retail would honour through the module state's
//                              resource chain -- is not followed here.
extern "C" int MS_ABI impl__GetAmbientProp_COleControlContainer__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z(
    COleControlContainer* pThis, COleControlSite* pSite, long dispid, VARIANT* pVar) {
    if (!pThis || !pVar) {
        return FALSE;
    }
    switch (dispid) {
    case DISPID_AMBIENT_APPEARANCE:
        pVar->vt = VT_I2;
        pVar->iVal = 1;
        return TRUE;

    case DISPID_AMBIENT_AUTOCLIP:
    case DISPID_AMBIENT_SUPPORTSMNEMONICS:
    case DISPID_AMBIENT_USERMODE:
    case DISPID_AMBIENT_MESSAGEREFLECT:
        pVar->vt = VT_BOOL;
        pVar->boolVal = VARIANT_TRUE;
        return TRUE;

    case DISPID_AMBIENT_SHOWHATCHING:
    case DISPID_AMBIENT_SHOWGRABHANDLES:
    case DISPID_AMBIENT_UIDEAD:
        pVar->vt = VT_BOOL;
        pVar->boolVal = VARIANT_FALSE;
        return TRUE;

    case DISPID_AMBIENT_DISPLAYASDEFAULT: {
        // Retail dereferences pSite unconditionally here; the null check is
        // OpenMFC's own hardening.
        BOOL bDefault = FALSE;
        if (pSite) {
            bDefault = (SiteMiscStatusOf(pSite) & OLEMISC_ACTSLIKEBUTTON) &&
                       (pSite->m_dwStyle & 0x1);
        }
        pVar->vt = VT_BOOL;
        pVar->boolVal = bDefault ? VARIANT_TRUE : VARIANT_FALSE;
        return TRUE;
    }

    case DISPID_AMBIENT_LOCALEID:
        pVar->vt = VT_I4;
        pVar->lVal = static_cast<long>(::GetThreadLocale());
        return TRUE;

    case DISPID_AMBIENT_BACKCOLOR:
    case DISPID_AMBIENT_FORECOLOR: {
        if (pThis->m_crBack == static_cast<COLORREF>(-1)) {
            HWND hWnd = ContainerHwnd(pThis);
            HDC hdc = ::GetWindowDC(hWnd);      // retail: CWindowDC dc(m_pWnd)
            if (hdc) {
                ::SendMessageW(hWnd, WM_CTLCOLORSTATIC,
                               reinterpret_cast<WPARAM>(hdc),
                               reinterpret_cast<LPARAM>(hWnd));
                pThis->m_crBack = ::GetBkColor(hdc);
                pThis->m_crFore = ::GetTextColor(hdc);
                ::ReleaseDC(hWnd, hdc);
            }
        }
        pVar->vt = VT_I4;
        pVar->lVal = static_cast<long>(dispid == DISPID_AMBIENT_BACKCOLOR
                                           ? pThis->m_crBack : pThis->m_crFore);
        return TRUE;
    }

    case DISPID_AMBIENT_FONT: {
        if (!pThis->m_pOleFont) {
            HWND hWnd = ContainerHwnd(pThis);
            HFONT hFont = reinterpret_cast<HFONT>(::SendMessageW(hWnd, WM_GETFONT, 0, 0));
            CreateOleFontFromHandle(pThis, hFont);
            if (!pThis->m_pOleFont) {
                return FALSE;
            }
        }
        pVar->vt = VT_DISPATCH;
        pThis->m_pOleFont->AddRef();
        // Retail stores the IFont* into the VT_DISPATCH slot verbatim (no QI).
        pVar->pdispVal = pThis->m_pOleFont;
        return TRUE;
    }

    case DISPID_AMBIENT_SCALEUNITS:
        // Retail: CString::LoadString(AFX_IDS_OCC_SCALEUNITS_PIXELS) then
        // AllocSysString.  mfc140.dll's own copy of that resource is "pixels".
        pVar->vt = VT_BSTR;
        pVar->bstrVal = ::SysAllocString(L"pixels");
        return TRUE;

    case DISPID_AMBIENT_DISPLAYNAME:
        // Retail: an empty CString's AllocSysString (see the note above) --
        // the container reports a display name that is present but blank.
        pVar->vt = VT_BSTR;
        pVar->bstrVal = ::SysAllocString(L"");
        return TRUE;

    case DISPID_AMBIENT_TEXTALIGN:
    default:
        return FALSE;   // retail's default arm, 0x23438b
    }
}

// Symbol: ?GetDispatchMap@COleControlContainer@@MEBAPEBUAFX_DISPMAP@@XZ
// COleControlContainer::GetDispatchMap() — this override has no RVA of its
// own because MSVC folded it with the static GetThisDispatchMap: container
// vftable slot 14 (RVA 0x328be8 + 0x70) holds 0x233890, which is
// ?GetThisDispatchMap@COleControlContainer@@KAPEBUAFX_DISPMAP@@XZ, whose whole
// body is `lea 0x328d38(%rip),%rax; ret`.  Both therefore return the address
// of COleControlContainer's AFX_DISPMAP at RVA 0x328d38.
// That map is reproduced above (see g_dispatchMap_COleControlContainer): its
// four fields and its single terminator entry were read straight out of retail
// .rdata, and the base-map slot is the exported
// CCmdTarget::GetThisDispatchMap, which OpenMFC defines at
// core/runtime/CCmdTarget.cpp:998 and which returns CCmdTarget's own (equally
// entry-less) map.
extern "C" void* MS_ABI impl__GetDispatchMap_COleControlContainer__MEBAPEBUAFX_DISPMAP__XZ(
    const COleControlContainer* pThis) {
    (void)pThis;
    return const_cast<DispMapLayout*>(&g_dispatchMap_COleControlContainer);
}

// Symbol: ?GetDlgItem@COleControlContainer@@UEBAPEAVCWnd@@H@Z
// COleControlContainer::GetDlgItem(int) — retail 0x234790:
//     HWND hWnd; GetDlgItem(nID, &hWnd);      // vftable slot 0xf0
//     return CWnd::FromHandle(hWnd);          // 0x289180
extern "C" CWnd* MS_ABI impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z(
    const COleControlContainer* pThis, int nID) {
    HWND hWnd = nullptr;
    impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z(pThis, nID, &hWnd);
    return impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(hWnd);
}

// Symbol: ?GetDlgItem@COleControlContainer@@UEBAXHPEAPEAUHWND__@@@Z
// COleControlContainer::GetDlgItem(int, HWND*) — retail 0x2347c0:
//     HWND h = ::GetDlgItem(m_pWnd ? m_pWnd->m_hWnd : NULL, nID);
//     if (h == NULL) {
//         COleControlSite* pSite = FindItem(nID);   // vftable slot 0xb8
//         if (pSite != NULL) h = pSite->m_hWnd;     // site +0x48
//     }
//     *phWnd = h;
extern "C" void MS_ABI impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z(
    const COleControlContainer* pThis, int nID, HWND* phWnd) {
    if (!phWnd) {
        return;
    }
    HWND hWnd = ::GetDlgItem(ContainerHwnd(pThis), nID);
    if (!hWnd && pThis) {
        COleControlSite* pSite = pThis->FindItem(static_cast<UINT>(nID));
        if (pSite) {
            hWnd = pSite->m_hWnd;
        }
    }
    *phWnd = hWnd;
}

// Symbol: ?GetDlgItemInt@COleControlContainer@@UEBAIHPEAHH@Z
// COleControlContainer::GetDlgItemInt(int, BOOL*, BOOL) — retail 0x234820:
//     TCHAR sz[256];
//     if (!GetDlgItemText(nID, sz, 256)) {          // vftable slot 0x108
//         if (lpTrans) *lpTrans = 0;
//         return 0;
//     }
//     p = sz;
//     while (isspace(*p)) p = CharNext(p);
//     if (*p == '+' || *p == '-') p = CharNext(p);  // the (c-'+') & 0xfd test
//     int bOK = isdigit(*p);
//     if (lpTrans) *lpTrans = bOK;
//     if (!bOK) return 0;
//     return bSigned ? strtol(sz, NULL, 10) : strtoul(sz, NULL, 10);
// Note it hands the *original* buffer to strtol, not the scanned pointer.
extern "C" unsigned int MS_ABI impl__GetDlgItemInt_COleControlContainer__UEBAIHPEAHH_Z(
    const COleControlContainer* pThis, int nID, int* lpTrans, int bSigned) {
    wchar_t sz[256];
    sz[0] = L'\0';
    if (!openmfc::detail::Virtual<33>(impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z)(
            pThis, nID, sz, 256)) {
        if (lpTrans) {
            *lpTrans = 0;
        }
        return 0;
    }
    const wchar_t* p = sz;
    while (*p && iswspace(*p)) {
        ++p;
    }
    if (*p == L'+' || *p == L'-') {
        ++p;
    }
    int bOK = iswdigit(*p) ? 1 : 0;
    if (lpTrans) {
        *lpTrans = bOK;
    }
    if (!bOK) {
        return 0;
    }
    return bSigned ? static_cast<unsigned int>(wcstol(sz, nullptr, 10))
                   : static_cast<unsigned int>(wcstoul(sz, nullptr, 10));
}

// Symbol: ?GetDlgItemTextW@COleControlContainer@@UEBAHHPEA_WH@Z
// COleControlContainer::GetDlgItemText(int, LPTSTR, int) — retail 0x234900
// (mfc140.dll names it ...A; this is the same body):
//     CWnd* pWnd = GetDlgItem(nID);            // vftable slot 0xf8
//     if (pWnd == NULL) return 0;
//     return pWnd->GetWindowText(lpStr, nMaxCount);
extern "C" int MS_ABI impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z(
    const COleControlContainer* pThis, int nID, wchar_t* lpStr, int nMaxCount) {
    CWnd* pWnd = openmfc::detail::Virtual<31>(impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z)(pThis, nID);
    if (!pWnd) {
        return 0;
    }
    return impl__GetWindowTextW_CWnd__QEBAHPEA_WH_Z(pWnd, lpStr, nMaxCount);
}

// Symbol: ?GetThisDispatchMap@COleControlContainer@@KAPEBUAFX_DISPMAP@@XZ
// COleControlContainer::GetThisDispatchMap() — retail 0x233890 is exactly
// `lea 0x328d38(%rip),%rax; ret`: the address of the class's AFX_DISPMAP.
// Returns the same reconstructed map as GetDispatchMap above, which is what
// the folding in retail means.
extern "C" void* MS_ABI impl__GetThisDispatchMap_COleControlContainer__KAPEBUAFX_DISPMAP__XZ() {
    return const_cast<DispMapLayout*>(&g_dispatchMap_COleControlContainer);
}

// Symbol: ?HandleSetFocus@COleControlContainer@@UEAAHXZ
extern "C" int MS_ABI impl__HandleSetFocus_COleControlContainer__UEAAHXZ(
    COleControlContainer* pThis) {
    return pThis->m_pSiteFocus != nullptr;
}

extern "C" int MS_ABI impl__HandleWindowlessMessage_COleControlContainer__UEAAHI_K_JPEA_J_Z(
    COleControlContainer* pThis, unsigned int message, unsigned __int64 wParam,
    __int64 lParam, __int64* plResult) {
    if (!pThis || !plResult) return FALSE;
    *plResult = 0;
    COleControlSite* site = nullptr;
    if (message >= WM_MOUSEMOVE && message <= WM_MBUTTONDBLCLK) {
        site = pThis->m_pSiteCapture;
        if (!site) {
            POINT point{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            ForEachSite(pThis, [&](COleControlSite* candidate) {
                if (!site && candidate->m_bIsWindowless && ::PtInRect(&candidate->m_rect, point))
                    site = candidate;
            });
        }
    } else if (message == WM_CANCELMODE || message == WM_HELP ||
               (message >= WM_KEYDOWN && message <= WM_SYSDEADCHAR) ||
               (message >= WM_IME_STARTCOMPOSITION && message <= WM_IME_COMPOSITION) ||
               (message >= WM_IME_SETCONTEXT && message <= WM_IME_KEYUP)) {
        site = pThis->m_pSiteFocus;
    }
    if (!site || !site->m_bIsWindowless || !site->m_pWindowlessObject) return FALSE;
    auto* target = site->m_pWindowlessObject;
    target->AddRef();
    HRESULT hr = target->OnWindowMessage(message, wParam, lParam, plResult);
    target->Release();
    return hr == S_OK;
}

// Symbol: ?IsDlgButtonChecked@COleControlContainer@@UEBAIH@Z
extern "C" unsigned int MS_ABI impl__IsDlgButtonChecked_COleControlContainer__UEBAIH_Z(
    const COleControlContainer* pThis, int nIDButton) {
    if (!pThis) {
        return 0;
    }
    HWND hWnd = nullptr;
    openmfc::detail::Virtual<30>(impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z)(pThis, nIDButton, &hWnd);
    if (!hWnd) {
        return 0;
    }
    COleControlSite* pSite = pThis->FindItem(static_cast<UINT>(nIDButton));
    if (pSite) {
        long lValue = 0;
        openmfc::detail::Virtual<29>(impl__GetProperty_COleControlSite__UEBAXJGPEAX_Z)(pSite, DISPID_VALUE, VT_I4, &lValue);
        return (lValue == 0xffff) ? 1u : static_cast<unsigned int>(lValue);
    }
    return static_cast<unsigned int>(::SendMessageW(hWnd, BM_GETCHECK, 0, 0));
}

extern "C" int MS_ABI impl__OnPaint_COleControlContainer__UEAAHPEAVCDC___Z(
    COleControlContainer* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->m_hDC) return FALSE;
    BOOL painted = FALSE;
    ForEachSite(pThis, [&](COleControlSite* site) {
        if (!site->m_bIsWindowless || !site->m_pObject ||
            (site->m_dwMiscStatus & OLEMISC_INVISIBLEATRUNTIME)) return;
        IViewObject* view = nullptr;
        if (FAILED(site->m_pObject->QueryInterface(IID_PPV_ARGS(&view)))) return;
        const RECT& rect = site->m_rect;
        const RECTL bounds{rect.left, rect.top, rect.right, rect.bottom};
        int saved = ::SaveDC(pDC->m_hDC);
        HRESULT hr = view->Draw(DVASPECT_CONTENT, -1, nullptr, nullptr, nullptr,
                                pDC->m_hDC, &bounds, nullptr, nullptr, 0);
        if (saved) ::RestoreDC(pDC->m_hDC, saved);
        view->Release();
        if (SUCCEEDED(hr)) painted = TRUE;
    });
    return painted;
}

// Symbol: ?OnUIActivate@COleControlContainer@@UEAAXPEAVCOleControlSite@@@Z
// COleControlContainer::OnUIActivate(COleControlSite*) — retail 0x234650:
//     COleControlSite* pOld = m_pSiteUIActive(+0xc8);
//     if (pOld != NULL && pOld != pSite)
//         pOld->m_lpInPlaceObject(+0x88)->UIDeactivate();  // IOleInPlaceObject slot 6
//     m_pSiteUIActive = pSite;
// Retail does not null-check the old site's in-place object before the virtual
// call; the check below is OpenMFC's own hardening.
extern "C" void MS_ABI impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer* pThis, COleControlSite* pSite) {
    if (!pThis) {
        return;
    }
    COleControlSite* pOld = pThis->m_pSiteUIActive;
    if (pOld && pOld != pSite && pOld->m_lpInPlaceObject) {
        pOld->m_lpInPlaceObject->UIDeactivate();
    }
    pThis->m_pSiteUIActive = pSite;
}

// Symbol: ?OnUIDeactivate@COleControlContainer@@UEAAXPEAVCOleControlSite@@@Z
extern "C" void MS_ABI impl__OnUIDeactivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer* pThis, COleControlSite* pSite) {
    if (!pThis) {
        return;
    }
    if (pThis->m_pSiteUIActive == pSite) {
        pThis->m_pSiteUIActive = nullptr;
    }
    if (pThis->m_pSiteFocus == pSite) {
        pThis->m_pSiteFocus = nullptr;
    }
}

extern "C" void MS_ABI impl__ScrollChildren_COleControlContainer__UEAAXHH_Z(
    COleControlContainer* pThis, int dx, int dy) {
    ForEachSite(pThis, [dx, dy](COleControlSite* pSite) {
        ::OffsetRect(&pSite->m_rect, dx, dy);
        if (pSite->m_lpInPlaceObject) {
            pSite->m_lpInPlaceObject->SetObjectRects(&pSite->m_rect, &pSite->m_rect);
        }
    });
}

// Symbol: ?SendDlgItemMessageW@COleControlContainer@@UEAA_JHI_K_J@Z
// COleControlContainer::SendDlgItemMessage(int, UINT, WPARAM, LPARAM) —
// retail 0x234940 (mfc140.dll names it ...A; same body):
//     CWnd* pWnd = GetDlgItem(nID);          // vftable slot 0xf8
//     if (pWnd == NULL) return 0;
//     return ::SendMessage(pWnd->m_hWnd(+0x40), message, wParam, lParam);
// Retail does not check m_hWnd before the send; the extra guard below only
// short-circuits a ::SendMessage to a NULL window, which returns 0 anyway.
extern "C" __int64 MS_ABI impl__SendDlgItemMessageW_COleControlContainer__UEAA_JHI_K_J_Z(
    COleControlContainer* pThis, int nID, unsigned int message,
    unsigned __int64 wParam, __int64 lParam) {
    CWnd* pWnd = openmfc::detail::Virtual<31>(impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z)(pThis, nID);
    if (!pWnd || !pWnd->m_hWnd) {
        return 0;
    }
    return static_cast<__int64>(::SendMessageW(pWnd->m_hWnd, message,
                                               static_cast<WPARAM>(wParam),
                                               static_cast<LPARAM>(lParam)));
}

// Symbol: ?SetDlgItemInt@COleControlContainer@@UEAAXHIH@Z
// COleControlContainer::SetDlgItemInt(int, UINT, BOOL) — retail 0x234990:
//     TCHAR sz[34];
//     bSigned ? _ltoa_s((long)nValue, sz, 34, 10) : _ultoa_s(nValue, sz, 34, 10);
//     SetDlgItemText(nID, sz);            // vftable slot 0x120
// (The errno checks after the conversion are the CRT's invalid-parameter
// handling; only 0 continues, everything else throws.)
extern "C" void MS_ABI impl__SetDlgItemInt_COleControlContainer__UEAAXHIH_Z(
    COleControlContainer* pThis, int nID, unsigned int nValue, int bSigned) {
    wchar_t sz[34];
    if (bSigned) {
        _ltow_s(static_cast<long>(nValue), sz, 34, 10);
    } else {
        _ultow_s(static_cast<unsigned long>(nValue), sz, 34, 10);
    }
    openmfc::detail::Virtual<36>(impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z)(pThis, nID, sz);
}

// Symbol: ?SetDlgItemTextW@COleControlContainer@@UEAAXHPEB_W@Z
// COleControlContainer::SetDlgItemText(int, LPCTSTR) — retail 0x234a30
// (mfc140.dll names it ...A; same body):
//     CWnd* pWnd = GetDlgItem(nID);        // vftable slot 0xf8
//     if (pWnd != NULL) pWnd->SetWindowText(lpszString);
extern "C" void MS_ABI impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z(
    COleControlContainer* pThis, int nID, const wchar_t* lpszString) {
    CWnd* pWnd = openmfc::detail::Virtual<31>(impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z)(pThis, nID);
    if (pWnd) {
        impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(pWnd, lpszString);
    }
}

//=============================================================================
// COleControlContainer::XOleIPFrame  (retail nested part at container +0xe8,
// vftable RVA 0x328b30)  and  ::XOleContainer  (nested part at +0xf0, vftable
// RVA 0x328bb0).
//
// Ten of these entry points have no RVA of their own in the export map because
// their bodies were folded by the linker with other two-instruction functions.
// They were recovered by reading the two vftables out of the image and
// disassembling the slots:
//   XOleIPFrame slot 4 ContextSensitiveHelp -> 0xf540
//               slot 5 GetBorder            -> 0xf540
//               slot 6 RequestBorderSpace   -> 0xf540
//               slot 7 SetBorderSpace       -> 0xf540
//               slot 9 InsertMenus          -> 0xf540
//               slot 10 SetMenu             -> 0xf540
//               slot 11 RemoveMenus         -> 0xf540
//               slot 12 SetStatusText       -> 0xf540
//               slot 13 EnableModeless      -> 0x7260
//               slot 14 TranslateAccelerator-> 0xf540
//   XOleContainer slot 3 ParseDisplayName   -> 0xf540
//                 slot 5 LockContainer      -> 0xf540
// RVA 0xf540 is `mov $0x80004001,%eax; ret` (E_NOTIMPL) and RVA 0x7260 is
// `xor %eax,%eax; ret` (S_OK).  Neither touches any argument.  (Those two RVAs
// reverse-map to ?UpdateUI@CDHtmlDialog@@ and ?Update@XOleObject@COleControl@@
// respectively, which is just the folding; the vftable slot is the reliable
// direction.)
//=============================================================================

// Symbol: ?ContextSensitiveHelp@XOleIPFrame@COleControlContainer@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z(
    void* pThis, int fEnterMode) {
    (void)pThis; (void)fEnterMode;
    return E_NOTIMPL;
}

// Symbol: ?EnableModeless@XOleIPFrame@COleControlContainer@@UEAAJH@Z
// The one slot in this group whose folded body is S_OK rather than E_NOTIMPL.
extern "C" long MS_ABI impl__EnableModeless_XOleIPFrame_COleControlContainer__UEAAJH_Z(
    void* pThis, int fEnable) {
    (void)pThis; (void)fEnable;
    return S_OK;
}

namespace {

// Keep the snapshot alive even if the enumerated controls leave the dialog.
class ControlEnumerator final : public IEnumUnknown {
public:
    explicit ControlEnumerator(std::vector<IUnknown*> controls, size_t position = 0)
        : m_controls(std::move(controls)), m_position(position) {
        for (auto* object : m_controls) object->AddRef();
    }
    ~ControlEnumerator() {
        for (auto* object : m_controls) object->Release();
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IEnumUnknown)) {
            *ppv = static_cast<IEnumUnknown*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_refs));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG n = InterlockedDecrement(&m_refs);
        if (n == 0) {
            delete this;
        }
        return static_cast<ULONG>(n);
    }
    HRESULT STDMETHODCALLTYPE Next(ULONG count, IUnknown** out, ULONG* fetched) override {
        if (fetched) *fetched = 0;
        if ((count && !out) || (count > 1 && !fetched)) return E_POINTER;
        ULONG copied = 0;
        while (copied < count && m_position < m_controls.size()) {
            auto* control = m_controls[m_position++];
            control->AddRef();
            out[copied++] = control;
        }
        if (fetched) *fetched = copied;
        return copied == count ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE Skip(ULONG count) override {
        const size_t remaining = m_controls.size() - m_position;
        m_position += count <= remaining ? count : remaining;
        // CEnumArray::OnSkip reports whether a subsequent item exists.
        return count == 0 || count < remaining ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE Reset() override { m_position = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE Clone(IEnumUnknown** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        try {
            *out = new ControlEnumerator(m_controls, m_position);
            return S_OK;
        } catch (const std::bad_alloc&) {
            return E_OUTOFMEMORY;
        }
    }

private:
    volatile LONG m_refs = 1;
    std::vector<IUnknown*> m_controls;
    size_t m_position;
};

COleControlContainer* ContainerFromFrame(void* frame) {
    return reinterpret_cast<COleControlContainer*>(static_cast<BYTE*>(frame) -
        offsetof(COleControlContainer, m_xOleIPFrame));
}

}  // namespace

extern "C" long MS_ABI impl__EnumObjects_XOleContainer_COleControlContainer__UEAAJKPEAPEAUIEnumUnknown___Z(
    void* pThis, unsigned long grfFlags, IEnumUnknown** ppenum) {
    if (!ppenum) return E_POINTER;
    *ppenum = nullptr;
    auto* self = reinterpret_cast<COleControlContainer*>(static_cast<BYTE*>(pThis) -
        offsetof(COleControlContainer, m_xOleContainer));
    try {
        std::vector<IUnknown*> controls;
        if (grfFlags & OLECONTF_EMBEDDINGS) {
            ForEachSite(self, [&](COleControlSite* site) {
                if (site->m_pObject) controls.push_back(site->m_pObject);
            });
        }
        *ppenum = new ControlEnumerator(std::move(controls));
        return S_OK;
    } catch (const std::bad_alloc&) {
        return E_OUTOFMEMORY;
    }
}

// Symbol: ?GetBorder@XOleIPFrame@COleControlContainer@@UEAAJPEAUtagRECT@@@Z
extern "C" long MS_ABI impl__GetBorder_XOleIPFrame_COleControlContainer__UEAAJPEAUtagRECT___Z(
    void* pThis, RECT* lprectBorder) {
    (void)pThis; (void)lprectBorder;
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__GetWindow_XOleIPFrame_COleControlContainer__UEAAJPEAPEAUHWND_____Z(
    void* pThis, HWND* phWnd) {
    if (!phWnd) return E_POINTER;
    auto* host = ContainerFromFrame(pThis)->m_pWnd;
    *phWnd = host ? host->m_hWnd : nullptr;
    return S_OK;
}

// Symbol: ?InsertMenus@XOleIPFrame@COleControlContainer@@UEAAJPEAUHMENU__@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" long MS_ABI impl__InsertMenus_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU____PEAUtagOleMenuGroupWidths___Z(
    void* pThis, HMENU hmenuShared, OLEMENUGROUPWIDTHS* lpMenuWidths) {
    (void)pThis; (void)hmenuShared; (void)lpMenuWidths;
    return E_NOTIMPL;
}

// Symbol: ?LockContainer@XOleContainer@COleControlContainer@@UEAAJH@Z
extern "C" long MS_ABI impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z(
    void* pThis, int fLock) {
    (void)pThis; (void)fLock;
    return E_NOTIMPL;
}

// Symbol: ?ParseDisplayName@XOleContainer@COleControlContainer@@UEAAJPEAUIBindCtx@@PEA_WPEAKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__ParseDisplayName_XOleContainer_COleControlContainer__UEAAJPEAUIBindCtx__PEA_WPEAKPEAPEAUIMoniker___Z(
    void* pThis, IBindCtx* pbc, wchar_t* pszDisplayName, unsigned long* pchEaten,
    IMoniker** ppmkOut) {
    (void)pThis; (void)pbc; (void)pszDisplayName; (void)pchEaten; (void)ppmkOut;
    return E_NOTIMPL;
}

// Symbol: ?RemoveMenus@XOleIPFrame@COleControlContainer@@UEAAJPEAUHMENU__@@@Z
extern "C" long MS_ABI impl__RemoveMenus_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU_____Z(
    void* pThis, HMENU hmenuShared) {
    (void)pThis; (void)hmenuShared;
    return E_NOTIMPL;
}

// Symbol: ?RequestBorderSpace@XOleIPFrame@COleControlContainer@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__RequestBorderSpace_XOleIPFrame_COleControlContainer__UEAAJPEBUtagRECT___Z(
    void* pThis, const RECT* pborderwidths) {
    (void)pThis; (void)pborderwidths;
    return E_NOTIMPL;
}

extern "C" long MS_ABI impl__SetActiveObject_XOleIPFrame_COleControlContainer__UEAAJPEAUIOleInPlaceActiveObject__PEB_W_Z(
    void* pThis, IOleInPlaceActiveObject* pActiveObject, const wchar_t* pszObjName) {
    auto* site = ContainerFromFrame(pThis)->m_pSiteUIActive;
    if (site) {
        if (pActiveObject) pActiveObject->AddRef();
        auto* previous = site->m_pActiveObject;
        site->m_pActiveObject = pActiveObject;
        if (previous) previous->Release();
    }
    return S_OK;
}

// Symbol: ?SetBorderSpace@XOleIPFrame@COleControlContainer@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__SetBorderSpace_XOleIPFrame_COleControlContainer__UEAAJPEBUtagRECT___Z(
    void* pThis, const RECT* pborderwidths) {
    (void)pThis; (void)pborderwidths;
    return E_NOTIMPL;
}

// Symbol: ?SetMenu@XOleIPFrame@COleControlContainer@@UEAAJPEAUHMENU__@@PEAXPEAUHWND__@@@Z
extern "C" long MS_ABI impl__SetMenu_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU____PEAXPEAUHWND_____Z(
    void* pThis, HMENU hmenuShared, void* holemenu, HWND hwndActiveObject) {
    (void)pThis; (void)hmenuShared; (void)holemenu; (void)hwndActiveObject;
    return E_NOTIMPL;
}

// Symbol: ?SetStatusText@XOleIPFrame@COleControlContainer@@UEAAJPEB_W@Z
extern "C" long MS_ABI impl__SetStatusText_XOleIPFrame_COleControlContainer__UEAAJPEB_W_Z(
    void* pThis, const wchar_t* pszStatusText) {
    (void)pThis; (void)pszStatusText;
    return E_NOTIMPL;
}

// Symbol: ?TranslateAcceleratorW@XOleIPFrame@COleControlContainer@@UEAAJPEAUtagMSG@@G@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleIPFrame_COleControlContainer__UEAAJPEAUtagMSG__G_Z(
    void* pThis, MSG* lpmsg, unsigned short wID) {
    (void)pThis; (void)lpmsg; (void)wID;
    return E_NOTIMPL;
}

// SDK virtual entry points.
void COleControlContainer::BroadcastAmbientPropertyChange(DISPID dispid) {
    impl__BroadcastAmbientPropertyChange_COleControlContainer__UEAAXJ_Z(this, dispid);
}
BOOL COleControlContainer::GetAmbientProp(COleControlSite* pSite, DISPID dispid, VARIANT* pVar) {
    return impl__GetAmbientProp_COleControlContainer__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z(
        this, pSite, dispid, pVar);
}
void COleControlContainer::ScrollChildren(int dx, int dy) {
    impl__ScrollChildren_COleControlContainer__UEAAXHH_Z(this, dx, dy);
}
void COleControlContainer::OnUIActivate(COleControlSite* pSite) {
    impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(this, pSite);
}
void COleControlContainer::OnUIDeactivate(COleControlSite* pSite) {
    impl__OnUIDeactivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(this, pSite);
}
void COleControlContainer::CheckDlgButton(int nIDButton, UINT nCheck) {
    impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z(this, nIDButton, nCheck);
}
void COleControlContainer::CheckRadioButton(int nIDFirstButton, int nIDLastButton, int nIDCheckButton) {
    impl__CheckRadioButton_COleControlContainer__UEAAXHHH_Z(
        this, nIDFirstButton, nIDLastButton, nIDCheckButton);
}
CWnd* COleControlContainer::GetDlgItem(int nID) const {
    return impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z(this, nID);
}
void COleControlContainer::GetDlgItem(int nID, HWND* phWnd) const {
    impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z(this, nID, phWnd);
}
UINT COleControlContainer::GetDlgItemInt(int nID, BOOL* lpTrans, BOOL bSigned) const {
    return impl__GetDlgItemInt_COleControlContainer__UEBAIHPEAHH_Z(this, nID, lpTrans, bSigned);
}
int COleControlContainer::GetDlgItemTextW(int nID, LPWSTR lpStr, int nMaxCount) const {
    return impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z(this, nID, lpStr, nMaxCount);
}
LRESULT COleControlContainer::SendDlgItemMessageW(int nID, UINT message, WPARAM wParam, LPARAM lParam) {
    return impl__SendDlgItemMessageW_COleControlContainer__UEAA_JHI_K_J_Z(
        this, nID, message, wParam, lParam);
}
void COleControlContainer::SetDlgItemInt(int nID, UINT nValue, BOOL bSigned) {
    impl__SetDlgItemInt_COleControlContainer__UEAAXHIH_Z(this, nID, nValue, bSigned);
}
void COleControlContainer::SetDlgItemTextW(int nID, LPCWSTR lpszString) {
    impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z(this, nID, lpszString);
}
UINT COleControlContainer::IsDlgButtonChecked(int nIDButton) const {
    return impl__IsDlgButtonChecked_COleControlContainer__UEBAIH_Z(this, nIDButton);
}
BOOL COleControlContainer::HandleSetFocus() {
    return impl__HandleSetFocus_COleControlContainer__UEAAHXZ(this);
}
BOOL COleControlContainer::HandleWindowlessMessage(UINT message, WPARAM wParam, LPARAM lParam,
                                                   LRESULT* plResult) {
    return impl__HandleWindowlessMessage_COleControlContainer__UEAAHI_K_JPEA_J_Z(
        this, message, wParam, lParam, plResult);
}
BOOL COleControlContainer::OnPaint(CDC* pDC) {
    return impl__OnPaint_COleControlContainer__UEAAHPEAVCDC___Z(this, pDC);
}
BOOL COleControlContainer::FillListSitesOrWnds(_AFX_OCC_DIALOG_INFO* info) {
    return impl__FillListSitesOrWnds_COleControlContainer__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z(this, info);
}

const AFX_INTERFACEMAP* COleControlContainer::GetInterfaceMap() const {
    return &openmfc::detail::interfacemaps::g_imap_COleControlContainer;
}

namespace {
struct OleIPFramePart final : ControlPart<COleControlContainer, IOleInPlaceFrame,
        offsetof(COleControlContainer, m_xOleIPFrame)> {
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL fEnterMode) override {
        return impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z(this, fEnterMode);
    }
    HRESULT STDMETHODCALLTYPE EnableModeless(BOOL fEnable) override {
        return impl__EnableModeless_XOleIPFrame_COleControlContainer__UEAAJH_Z(this, fEnable);
    }
    HRESULT STDMETHODCALLTYPE GetBorder(RECT* lprectBorder) override {
        return impl__GetBorder_XOleIPFrame_COleControlContainer__UEAAJPEAUtagRECT___Z(this, lprectBorder);
    }
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* phWnd) override {
        return impl__GetWindow_XOleIPFrame_COleControlContainer__UEAAJPEAPEAUHWND_____Z(this, phWnd);
    }
    HRESULT STDMETHODCALLTYPE InsertMenus(HMENU hmenuShared, OLEMENUGROUPWIDTHS* lpMenuWidths) override {
        return impl__InsertMenus_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU____PEAUtagOleMenuGroupWidths___Z(
            this, hmenuShared, lpMenuWidths);
    }
    HRESULT STDMETHODCALLTYPE RemoveMenus(HMENU hmenuShared) override {
        return impl__RemoveMenus_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU_____Z(this,
            hmenuShared);
    }
    HRESULT STDMETHODCALLTYPE RequestBorderSpace(LPCBORDERWIDTHS pborderwidths) override {
        return impl__RequestBorderSpace_XOleIPFrame_COleControlContainer__UEAAJPEBUtagRECT___Z(this,
            pborderwidths);
    }
    HRESULT STDMETHODCALLTYPE SetActiveObject(IOleInPlaceActiveObject* pActiveObject,
            const wchar_t* pszObjName) override {
        return impl__SetActiveObject_XOleIPFrame_COleControlContainer__UEAAJPEAUIOleInPlaceActiveObject__PEB_W_Z(
            this, pActiveObject, pszObjName);
    }
    HRESULT STDMETHODCALLTYPE SetBorderSpace(LPCBORDERWIDTHS pborderwidths) override {
        return impl__SetBorderSpace_XOleIPFrame_COleControlContainer__UEAAJPEBUtagRECT___Z(this,
            pborderwidths);
    }
    HRESULT STDMETHODCALLTYPE SetMenu(HMENU hmenuShared, HOLEMENU holemenu, HWND hwndActiveObject) override {
        return impl__SetMenu_XOleIPFrame_COleControlContainer__UEAAJPEAUHMENU____PEAXPEAUHWND_____Z(this,
            hmenuShared, holemenu, hwndActiveObject);
    }
    HRESULT STDMETHODCALLTYPE SetStatusText(const wchar_t* pszStatusText) override {
        return impl__SetStatusText_XOleIPFrame_COleControlContainer__UEAAJPEB_W_Z(this, pszStatusText);
    }
    HRESULT STDMETHODCALLTYPE TranslateAcceleratorW(MSG* lpmsg, WORD wID) override {
        return impl__TranslateAcceleratorW_XOleIPFrame_COleControlContainer__UEAAJPEAUtagMSG__G_Z(this,
            lpmsg, wID);
    }
};

struct OleContainerPart final : ControlPart<COleControlContainer, IOleContainer,
        offsetof(COleControlContainer, m_xOleContainer)> {
    HRESULT STDMETHODCALLTYPE EnumObjects(DWORD grfFlags, IEnumUnknown** ppenum) override {
        return impl__EnumObjects_XOleContainer_COleControlContainer__UEAAJKPEAPEAUIEnumUnknown___Z(this,
            grfFlags, ppenum);
    }
    HRESULT STDMETHODCALLTYPE LockContainer(BOOL fLock) override {
        return impl__LockContainer_XOleContainer_COleControlContainer__UEAAJH_Z(this, fLock);
    }
    HRESULT STDMETHODCALLTYPE ParseDisplayName(IBindCtx* pbc, wchar_t* pszDisplayName,
            unsigned long* pchEaten, IMoniker** ppmkOut) override {
        return impl__ParseDisplayName_XOleContainer_COleControlContainer__UEAAJPEAUIBindCtx__PEA_WPEAKPEAPEAUIMoniker___Z(
            this, pbc, pszDisplayName, pchEaten, ppmkOut);
    }
};

void InitializeOleControlContainerInterfaces(COleControlContainer* self) {
    InitializeControlPart<OleIPFramePart>(self->m_xOleIPFrame);
    InitializeControlPart<OleContainerPart>(self->m_xOleContainer);
}
} // namespace
