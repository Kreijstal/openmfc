// COleControlContainer: the ActiveX controls in a window, windowed or not,
// their ambient properties, and the order of all controls of a dialog.
#define OPENMFC_APPCORE_IMPL

#include <olectl.h>

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/CControlCreationInfoSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include "detail/OleSiteParts.h"
#include "detail/RegcoreSupport.h"

#include <cstddef>
#include <cstdlib>
#include <cwctype>
#include <memory>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// core/ole/COleControlSite.cpp
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bFreeze);
extern "C" int MS_ABI impl__IsDefaultButton_COleControlSite__QEAAHXZ(COleControlSite* pThis);
// core/gdi
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);

extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const POINT* ppt, const SIZE* psize, unsigned int nID,
    CFile* pPersist, int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite);
extern "C" int MS_ABI impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const void* pInfo,
    const wchar_t* lpszWindowName, unsigned long dwStyle, const POINT* ppt, const SIZE* psize,
    unsigned int nID, CFile* pPersist, int bStorage, wchar_t* bstrLicKey,
    COleControlSite** ppSite);
extern "C" void MS_ABI impl__CreateOleFont_COleControlContainer__QEAAXPEAVCFont___Z(
    COleControlContainer* pThis, CFont* pFont);

namespace {
using namespace openmfc::detail::ccontrolcreationinfo;
using namespace openmfc::detail::olecore;

const AFX_DISPMAP* AFXAPI BaseDispatchMap() {
    return static_cast<const AFX_DISPMAP*>(impl__GetThisDispatchMap_CCmdTarget__KAPEBUAFX_DISPMAP__XZ());
}
// The container has no properties or methods of its own.
const AFX_DISPMAP_ENTRY dispatchEntries[] = {
    {nullptr, -1, nullptr, VT_VOID, nullptr, nullptr, static_cast<size_t>(-1), afxDispCustom_}
};
unsigned int dispatchEntryCount = static_cast<unsigned int>(-1);     // not counted yet
unsigned long dispatchStockProperties = static_cast<unsigned long>(-1);
const AFX_DISPMAP dispatchMap = {&BaseDispatchMap, dispatchEntries, &dispatchEntryCount, &dispatchStockProperties};

// A control can run code of the program that removes this or other controls.
template<class Function>
void ForEachSite(const COleControlContainer* container, Function function) {
    if (!container) return;
    const auto& list = container->m_listSitesOrWnds;
    std::vector<void*> entries;
    for (auto position = list.GetHeadPosition(); position != nullptr;) entries.push_back(list.GetNext(position));
    for (void* item : entries) {
        if (!item || list.Find(item) == nullptr) continue;
        if (auto* site = static_cast<COleControlSiteOrWnd*>(item)->m_pSite) function(site);
    }
}

// The colors that the window gives to a control in WM_CTLCOLORSTATIC.
void ReadColors(COleControlContainer* container) {
    const HWND window = container->m_pWnd ? container->m_pWnd->m_hWnd : nullptr;
    HDC dc = window ? ::GetDC(window) : nullptr;
    if (!dc) return;
    ::SendMessageW(window, WM_CTLCOLORSTATIC, reinterpret_cast<WPARAM>(dc), reinterpret_cast<LPARAM>(window));
    container->m_crBack = ::GetBkColor(dc);
    container->m_crFore = ::GetTextColor(dc);
    ::ReleaseDC(window, dc);
}

LONG PointsFromPixels(LONG pixels, LONG unitsPerPoint) {
    constexpr int pointsPerInch = 72;
    HDC screen = ::GetDC(nullptr);
    const int dpi = screen ? ::GetDeviceCaps(screen, LOGPIXELSY) : USER_DEFAULT_SCREEN_DPI;
    if (screen) ::ReleaseDC(nullptr, screen);
    return ::MulDiv(pixels, pointsPerInch * unitsPerPoint, dpi);
}

struct FreeString {
    void operator()(OLECHAR* text) const { ::SysFreeString(text); }
};

}  // namespace

namespace openmfc { namespace detail { namespace olecore {
void SetOccContainerFocusSite(COleControlContainer* pCont, COleControlSite* pSite) {
    if (pCont) pCont->m_pSiteFocus = pSite;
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
extern "C" void MS_ABI impl__BroadcastAmbientPropertyChange_COleControlContainer__UEAAXJ_Z(
    COleControlContainer* pThis, long dispid) {
    ForEachSite(pThis, [dispid](COleControlSite* site) {
        IOleControl* control = nullptr;
        if (!site->m_pObject || FAILED(site->m_pObject->QueryInterface(IID_PPV_ARGS(&control)))) return;
        control->OnAmbientPropertyChange(dispid);
        control->Release();
    });
}

// Symbol: ?CheckDlgButton@COleControlContainer@@UEAAXHI@Z
extern "C" void MS_ABI impl__CheckDlgButton_COleControlContainer__UEAAXHI_Z(
    COleControlContainer* pThis, int nIDButton, unsigned int nCheck) {
    CWnd* item = pThis->GetDlgItem(nIDButton);
    if (!item) return;
    if (item->m_pCtrlSite) item->m_pCtrlSite->SafeSetProperty(DISPID_VALUE, VT_I4, static_cast<long>(nCheck));
    else ::SendMessageW(item->m_hWnd, BM_SETCHECK, nCheck, 0);
}

// Symbol: ?CheckRadioButton@COleControlContainer@@UEAAXHHH@Z
extern "C" void MS_ABI impl__CheckRadioButton_COleControlContainer__UEAAXHHH_Z(
    COleControlContainer* pThis, int nIDFirstButton, int nIDLastButton, int nIDCheckButton) {
    for (int id = nIDFirstButton; id <= nIDLastButton; ++id) pThis->CheckDlgButton(id, id == nIDCheckButton);
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBU_GUID@@PEB_WKAEBUtagRECT@@IPEAVCFile@@HPEA_WPEAPEAVCOleControlSite@@@Z
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT* prect, unsigned int nID, CFile* pPersist,
    int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite) {
    const POINT point = {prect->left, prect->top};
    const SIZE size = {prect->right - prect->left, prect->bottom - prect->top};
    return impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, pClsid, lpszWindowName, dwStyle, &point, &size, nID, pPersist, bStorage, bstrLicKey, ppSite);
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBU_GUID@@PEB_WKPEBUtagPOINT@@PEBUtagSIZE@@IPEAVCFile@@HPEA_WPEAPEAVCOleControlSite@@@Z
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const POINT* ppt, const SIZE* psize, unsigned int nID,
    CFile* pPersist, int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite) {
    S_Ccontrolcreationinfo info{};
    info.m_hk = NullHandle;   // a COM class, not a managed control
    if (pClsid) info.m_clsid = *pClsid;
    return impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, pClsid, &info, lpszWindowName, dwStyle, ppt, psize, nID, pPersist, bStorage, bstrLicKey,
        ppSite);
}

// Symbol: ?CreateControl@COleControlContainer@@QEAAHPEAVCWnd@@AEBVCControlCreationInfo@@KPEBUtagPOINT@@PEBUtagSIZE@@I@Z
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBVCControlCreationInfo__KPEBUtagPOINT__PEBUtagSIZE__I_Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const void* pInfo, unsigned long dwStyle,
    const POINT* ppt, const SIZE* psize, unsigned int nID) {
    const auto* info = static_cast<const S_Ccontrolcreationinfo*>(pInfo);
    return info && impl__CreateControlCommon_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__AEBVCControlCreationInfo__PEB_WKPEBUtagPOINT__PEBUtagSIZE__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
        pThis, pWndCtrl, &info->m_clsid, info, nullptr, dwStyle, ppt, psize, nID, nullptr, FALSE, nullptr, nullptr);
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
    auto& info = *static_cast<const S_Ccontrolcreationinfo*>(pInfo);
    HRESULT hr = info.m_hk == NullHandle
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

// Symbol: ?CreateOleFont@COleControlContainer@@QEAAXPEAVCFont@@@Z
extern "C" void MS_ABI impl__CreateOleFont_COleControlContainer__QEAAXPEAVCFont___Z(
    COleControlContainer* pThis, CFont* pFont) {
    if (pThis->m_pOleFont) {
        pThis->m_pOleFont->Release();
        pThis->m_pOleFont = nullptr;
    }
    LOGFONTW font;
    if (!pFont || !::GetObjectW(pFont->m_hObject, sizeof(font), &font))
        ::GetObjectW(::GetStockObject(DEFAULT_GUI_FONT), sizeof(font), &font);
    FONTDESC description = {sizeof(description), font.lfFaceName};
    description.cySize.int64 = PointsFromPixels(std::abs(font.lfHeight), 10000);
    description.sWeight = static_cast<SHORT>(font.lfWeight);
    description.sCharset = font.lfCharSet;
    description.fItalic = font.lfItalic;
    description.fUnderline = font.lfUnderline;
    description.fStrikethrough = font.lfStrikeOut;
    if (FAILED(::OleCreateFontIndirect(&description, __uuidof(IFontDisp), reinterpret_cast<void**>(&pThis->m_pOleFont))))
        pThis->m_pOleFont = nullptr;
}

namespace {

// The next child with this ID, or the first one if there is none after previous.
// Several children can have the same ID, usually 0xFFFF.
HWND FindChild(HWND parent, HWND previous, UINT id) {
    for (HWND child = previous; child && (child = ::GetWindow(child, GW_HWNDNEXT)) != nullptr;)
        if (static_cast<UINT>(::GetDlgCtrlID(child)) == id) return child;
    return ::GetDlgItem(parent, static_cast<int>(id));
}

}  // namespace

// The sites are in the list already, in the order of the template. Windows of
// the template are added between them.
// Symbol: ?FillListSitesOrWnds@COleControlContainer@@UEAAHPEAU_AFX_OCC_DIALOG_INFO@@@Z
extern "C" int MS_ABI impl__FillListSitesOrWnds_COleControlContainer__UEAAHPEAU_AFX_OCC_DIALOG_INFO___Z(
    COleControlContainer* self, _AFX_OCC_DIALOG_INFO* info) {
    if (!info || !self->m_pWnd) return FALSE;
    const HWND parent = self->m_pWnd->m_hWnd;
    auto& entries = self->m_listSitesOrWnds;
    auto next = entries.GetHeadPosition();
    HWND previous = nullptr;
    for (UINT i = 0; i < info->m_cItems; ++i) {
        const auto& item = info->m_pItemInfo[i];
        const auto* entry = next != nullptr ? static_cast<COleControlSiteOrWnd*>(entries.GetAt(next)) : nullptr;
        if (entry && entry->m_pSite && entry->m_pSite->m_nID == item.nId) {
            if (entry->m_pSite->m_hWnd) previous = entry->m_pSite->m_hWnd;
            entries.GetNext(next);
            continue;
        }
        const HWND window = FindChild(parent, previous, item.nId);
        if (!window || self->m_siteMap.GetValueAt(window)) continue;   // the window of a control has an entry
        entries.InsertBefore(next, new COleControlSiteOrWnd{window, nullptr, item.bAutoRadioButton});
        previous = window;
    }
    return TRUE;
}

// Symbol: ?FreezeAllEvents@COleControlContainer@@QEAAXH@Z
extern "C" void MS_ABI impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(
    COleControlContainer* pThis, int bFreeze) {
    ForEachSite(pThis, [bFreeze](COleControlSite* site) {
        impl__FreezeEvents_COleControlSite__QEAAXH_Z(site, bFreeze);
    });
}

// Symbol: ?GetAmbientProp@COleControlContainer@@UEAAHPEAVCOleControlSite@@JPEAUtagVARIANT@@@Z
extern "C" int MS_ABI impl__GetAmbientProp_COleControlContainer__UEAAHPEAVCOleControlSite__JPEAUtagVARIANT___Z(
    COleControlContainer* pThis, COleControlSite* pSite, long dispid, VARIANT* pVar) {
    const auto flag = [pVar](BOOL value) {
        pVar->vt = VT_BOOL;
        pVar->boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
        return TRUE;
    };
    const auto number = [pVar](long value) {
        pVar->vt = VT_I4;
        pVar->lVal = value;
        return TRUE;
    };
    const auto text = [pVar](const wchar_t* value) {
        pVar->vt = VT_BSTR;
        pVar->bstrVal = ::SysAllocString(value);
        return TRUE;
    };

    switch (dispid) {
    case DISPID_AMBIENT_AUTOCLIP:
    case DISPID_AMBIENT_MESSAGEREFLECT:
    case DISPID_AMBIENT_SUPPORTSMNEMONICS:
    case DISPID_AMBIENT_USERMODE:
        return flag(TRUE);
    case DISPID_AMBIENT_SHOWGRABHANDLES:
    case DISPID_AMBIENT_SHOWHATCHING:
    case DISPID_AMBIENT_UIDEAD:
        return flag(FALSE);
    case DISPID_AMBIENT_DISPLAYASDEFAULT:
        return flag(pSite && impl__IsDefaultButton_COleControlSite__QEAAHXZ(pSite));
    case DISPID_AMBIENT_APPEARANCE:
        pVar->vt = VT_I2;
        pVar->iVal = 1;   // with 3D effects
        return TRUE;
    case DISPID_AMBIENT_LOCALEID:
        return number(::GetThreadLocale());
    case DISPID_AMBIENT_SCALEUNITS:
        return text(L"pixels");
    case DISPID_AMBIENT_DISPLAYNAME:
        return text(L"");
    // These come from the window when a control asks for the first time.
    case DISPID_AMBIENT_BACKCOLOR:
        if (pThis->m_crBack == CLR_INVALID) ReadColors(pThis);
        return number(pThis->m_crBack);
    case DISPID_AMBIENT_FORECOLOR:
        if (pThis->m_crFore == CLR_INVALID) ReadColors(pThis);
        return number(pThis->m_crFore);
    case DISPID_AMBIENT_FONT:
        if (!pThis->m_pOleFont) {
            CFont font;
            if (pThis->m_pWnd)
                font.m_hObject = reinterpret_cast<HFONT>(::SendMessageW(pThis->m_pWnd->m_hWnd, WM_GETFONT, 0, 0));
            impl__CreateOleFont_COleControlContainer__QEAAXPEAVCFont___Z(pThis, font.m_hObject ? &font : nullptr);
            font.m_hObject = nullptr;   // belongs to the window
        }
        if (!pThis->m_pOleFont) return FALSE;
        pVar->vt = VT_DISPATCH;
        pVar->pdispVal = pThis->m_pOleFont;
        pVar->pdispVal->AddRef();
        return TRUE;
    default:
        return FALSE;
    }
}

// Symbol: ?GetDispatchMap@COleControlContainer@@MEBAPEBUAFX_DISPMAP@@XZ
extern "C" void* MS_ABI impl__GetDispatchMap_COleControlContainer__MEBAPEBUAFX_DISPMAP__XZ(
    const COleControlContainer* pThis) {
    return const_cast<AFX_DISPMAP*>(&dispatchMap);
}

// Symbol: ?GetDlgItem@COleControlContainer@@UEBAPEAVCWnd@@H@Z
extern "C" CWnd* MS_ABI impl__GetDlgItem_COleControlContainer__UEBAPEAVCWnd__H_Z(
    const COleControlContainer* pThis, int nID) {
    HWND window = nullptr;
    pThis->GetDlgItem(nID, &window);
    return CWnd::FromHandle(window);
}

// Symbol: ?GetDlgItem@COleControlContainer@@UEBAXHPEAPEAUHWND__@@@Z
extern "C" void MS_ABI impl__GetDlgItem_COleControlContainer__UEBAXHPEAPEAUHWND_____Z(
    const COleControlContainer* pThis, int nID, HWND* phWnd) {
    // The window of a control has no ID, the site knows it.
    *phWnd = pThis->m_pWnd ? ::GetDlgItem(pThis->m_pWnd->m_hWnd, nID) : nullptr;
    if (*phWnd) return;
    if (const auto* site = pThis->FindItem(static_cast<UINT>(nID))) *phWnd = site->m_hWnd;
}

// Symbol: ?GetDlgItemInt@COleControlContainer@@UEBAIHPEAHH@Z
extern "C" unsigned int MS_ABI impl__GetDlgItemInt_COleControlContainer__UEBAIHPEAHH_Z(
    const COleControlContainer* pThis, int nID, int* lpTrans, int bSigned) {
    if (lpTrans) *lpTrans = FALSE;
    wchar_t text[256];
    if (!pThis->GetDlgItemTextW(nID, text, static_cast<int>(std::size(text)))) return 0;
    const wchar_t* digits = text;
    while (std::iswspace(*digits)) ++digits;
    if (*digits == L'-' || *digits == L'+') ++digits;
    const int isNumber = std::iswdigit(*digits);   // not always 1
    if (!isNumber) return 0;
    if (lpTrans) *lpTrans = isNumber;
    return bSigned ? static_cast<UINT>(std::wcstol(text, nullptr, 10)) : std::wcstoul(text, nullptr, 10);
}

// Symbol: ?GetDlgItemTextW@COleControlContainer@@UEBAHHPEA_WH@Z
extern "C" int MS_ABI impl__GetDlgItemTextW_COleControlContainer__UEBAHHPEA_WH_Z(
    const COleControlContainer* pThis, int nID, wchar_t* lpStr, int nMaxCount) {
    const CWnd* item = pThis->GetDlgItem(nID);
    if (!item || !lpStr || nMaxCount <= 0) return 0;
    if (!item->m_pCtrlSite) return ::GetWindowTextW(item->m_hWnd, lpStr, nMaxCount);
    CString text;
    item->m_pCtrlSite->GetWindowTextW(text);
    ::lstrcpynW(lpStr, text, nMaxCount);
    return ::lstrlenW(lpStr);
}

// Symbol: ?GetThisDispatchMap@COleControlContainer@@KAPEBUAFX_DISPMAP@@XZ
extern "C" void* MS_ABI impl__GetThisDispatchMap_COleControlContainer__KAPEBUAFX_DISPMAP__XZ() {
    return const_cast<AFX_DISPMAP*>(&dispatchMap);
}

// Symbol: ?HandleSetFocus@COleControlContainer@@UEAAHXZ
extern "C" int MS_ABI impl__HandleSetFocus_COleControlContainer__UEAAHXZ(
    COleControlContainer* pThis) {
    return pThis->m_pSiteFocus != nullptr;
}

namespace {

bool IsMouseMessage(UINT message) { return message >= WM_MOUSEMOVE && message <= WM_MBUTTONDBLCLK; }

// Messages for the control with the focus, see IOleInPlaceObjectWindowless::OnWindowMessage.
bool IsFocusMessage(UINT message) {
    switch (message) {
    case WM_CANCELMODE:
    case WM_HELP:
    case WM_KEYDOWN: case WM_KEYUP: case WM_CHAR: case WM_DEADCHAR:
    case WM_SYSKEYDOWN: case WM_SYSKEYUP: case WM_SYSDEADCHAR:
    case WM_IME_STARTCOMPOSITION: case WM_IME_ENDCOMPOSITION: case WM_IME_COMPOSITION:
    case WM_IME_SETCONTEXT: case WM_IME_NOTIFY: case WM_IME_CONTROL: case WM_IME_COMPOSITIONFULL:
    case WM_IME_SELECT: case WM_IME_CHAR: case WM_IME_KEYDOWN: case WM_IME_KEYUP:
        return true;
    default:
        return false;
    }
}

COleControlSite* WindowlessSiteAt(const COleControlContainer* container, POINT point) {
    COleControlSite* result = nullptr;
    ForEachSite(container, [&](COleControlSite* site) {
        if (!result && site->m_bIsWindowless && ::PtInRect(&site->m_rect, point)) result = site;
    });
    return result;
}

}  // namespace

// Symbol: ?HandleWindowlessMessage@COleControlContainer@@UEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__HandleWindowlessMessage_COleControlContainer__UEAAHI_K_JPEA_J_Z(
    COleControlContainer* pThis, unsigned int message, unsigned __int64 wParam,
    __int64 lParam, __int64* plResult) {
    *plResult = 0;
    const COleControlSite* site = nullptr;
    if (IsMouseMessage(message)) {
        const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        site = pThis->m_pSiteCapture ? pThis->m_pSiteCapture : WindowlessSiteAt(pThis, point);
    } else if (IsFocusMessage(message)) {
        site = pThis->m_pSiteFocus;
    }
    if (!site || !site->m_bIsWindowless || !site->m_pWindowlessObject) return FALSE;
    // The control may leave the dialog now.
    auto* control = site->m_pWindowlessObject;
    control->AddRef();
    const HRESULT result = control->OnWindowMessage(message, wParam, lParam, plResult);
    control->Release();
    return result == S_OK;
}

// Symbol: ?IsDlgButtonChecked@COleControlContainer@@UEBAIH@Z
extern "C" unsigned int MS_ABI impl__IsDlgButtonChecked_COleControlContainer__UEBAIH_Z(
    const COleControlContainer* pThis, int nIDButton) {
    const CWnd* item = pThis->GetDlgItem(nIDButton);
    if (!item) return 0;
    if (!item->m_pCtrlSite) return static_cast<UINT>(::SendMessageW(item->m_hWnd, BM_GETCHECK, 0, 0));
    long value = 0;
    try {
        item->m_pCtrlSite->GetProperty(DISPID_VALUE, VT_I4, &value);
    } catch (CException* error) {
        error->Delete();
    }
    // The property of a check box can be a Boolean that arrives in 16 bits.
    return value == 0xFFFF ? BST_CHECKED : static_cast<UINT>(value);
}

// Symbol: ?OnPaint@COleControlContainer@@UEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnPaint_COleControlContainer__UEAAHPEAVCDC___Z(
    COleControlContainer* pThis, CDC* pDC) {
    BOOL painted = FALSE;
    ForEachSite(pThis, [&](COleControlSite* site) {
        if (!site->m_bIsWindowless || !site->m_pObject || (site->m_dwMiscStatus & OLEMISC_INVISIBLEATRUNTIME)) return;
        IViewObject* view = nullptr;
        if (FAILED(site->m_pObject->QueryInterface(IID_PPV_ARGS(&view)))) return;
        // An active control without a window knows its place, it gets no rectangle.
        const int saved = ::SaveDC(pDC->m_hDC);
        if (SUCCEEDED(view->Draw(DVASPECT_CONTENT, -1, nullptr, nullptr, nullptr, pDC->m_hDC, nullptr, nullptr, nullptr, 0)))
            painted = TRUE;
        if (saved) ::RestoreDC(pDC->m_hDC, saved);
        view->Release();
    });
    return painted;
}

// Symbol: ?OnUIActivate@COleControlContainer@@UEAAXPEAVCOleControlSite@@@Z
extern "C" void MS_ABI impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer* pThis, COleControlSite* pSite) {
    auto* old = pThis->m_pSiteUIActive;
    // The old control reports back to OnUIDeactivate.
    if (old && old != pSite && old->m_pInPlaceObject) old->m_pInPlaceObject->UIDeactivate();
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
        if (pSite->m_pInPlaceObject) {
            pSite->m_pInPlaceObject->SetObjectRects(&pSite->m_rect, &pSite->m_rect);
        }
    });
}

// Symbol: ?SendDlgItemMessageW@COleControlContainer@@UEAA_JHI_K_J@Z
extern "C" __int64 MS_ABI impl__SendDlgItemMessageW_COleControlContainer__UEAA_JHI_K_J_Z(
    COleControlContainer* pThis, int nID, unsigned int message,
    unsigned __int64 wParam, __int64 lParam) {
    const CWnd* item = pThis->GetDlgItem(nID);
    return item ? ::SendMessageW(item->m_hWnd, message, wParam, lParam) : 0;
}

// Symbol: ?SetDlgItemInt@COleControlContainer@@UEAAXHIH@Z
extern "C" void MS_ABI impl__SetDlgItemInt_COleControlContainer__UEAAXHIH_Z(
    COleControlContainer* pThis, int nID, unsigned int nValue, int bSigned) {
    wchar_t text[16];
    ::wsprintfW(text, bSigned ? L"%d" : L"%u", nValue);
    pThis->SetDlgItemTextW(nID, text);
}

// Symbol: ?SetDlgItemTextW@COleControlContainer@@UEAAXHPEB_W@Z
extern "C" void MS_ABI impl__SetDlgItemTextW_COleControlContainer__UEAAXHPEB_W_Z(
    COleControlContainer* pThis, int nID, const wchar_t* lpszString) {
    CWnd* item = pThis->GetDlgItem(nID);
    if (!item) return;
    if (item->m_pCtrlSite) item->m_pCtrlSite->SetWindowTextW(lpszString);
    else ::SetWindowTextW(item->m_hWnd, lpszString);
}


// Symbol: ?ContextSensitiveHelp@XOleIPFrame@COleControlContainer@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPFrame_COleControlContainer__UEAAJH_Z(
    void* pThis, int fEnterMode) {
    return E_NOTIMPL;
}

// Symbol: ?EnableModeless@XOleIPFrame@COleControlContainer@@UEAAJH@Z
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
