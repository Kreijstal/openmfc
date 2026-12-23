// ActiveX dialog templates, control creation, navigation and event routing.

#include "openmfc/afxole.h"
#include "detail/OleDataBinding.h"
#include <memory>
#include <vector>
#include "detail/RegcoreSupport.h"
#include "detail/CControlSiteFactoryMgrSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"

#include <olectl.h>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include "detail/VirtualCall.h"

#ifdef __GNUC__
#  define MS_ABI __attribute__((ms_abi))
#else
#  define MS_ABI
#endif

// ---- sibling impl__ exports called by the bodies in this file ----
// (C++ methods of other classes exist in this DLL only as their extern "C"
// impl__ thunks.  Every declaration below matches a definition that exists
// today; the file and line of each is given.)

// core/window/CWnd.cpp:602 / :926 / :786; core/window/Thunks.cpp:1278, :1428,
// :1688 (in that order).
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__IsWindowEnabled_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" COleControlContainer* MS_ABI
impl__GetControlContainer_CWnd__QEAAPEAVCOleControlContainer__XZ(CWnd* pThis);
extern "C" int MS_ABI impl__InitControlContainer_CWnd__IEAAHH_Z(CWnd* pThis, int bCreateFromResource);
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);

// core/ole/COleControlContainer.cpp:476 / :744 / :733.
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT* prect, unsigned int nID, CFile* pPersist,
    int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite);
extern "C" void MS_ABI impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(
    COleControlContainer* pThis, int bFreeze);
// core/ole/COleControlSite.cpp:846 / :891 / :995 / :1058 / :1263 / :1363.
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bFreeze);
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COleControlSite__QEAAKXZ(COleControlSite* pThis);
extern "C" unsigned long MS_ABI impl__GetStyle_COleControlSite__UEBAKXZ(COleControlSite* pThis);
extern "C" void MS_ABI impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(COleControlSite*, MSG*);
extern "C" int MS_ABI impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__SetDefaultButton_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bDefault);
extern "C" CWnd* MS_ABI impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ(COleControlSite* pThis);

extern "C" int MS_ABI impl__OnEvent_CCmdTarget__QEAAHIPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int idCtrl, void* pEvent, void* pHandlerInfo);

// core/runtime/Globals.cpp:341; detail/MemcoreSupport.cpp:5 (std::malloc);
// detail/MfcExceptionsSupport.cpp:35 / :603 (both throw).
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* lpszResource, const wchar_t* lpszType);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t size);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

// This file's own exports that other bodies here call directly, as retail
// does (CreateDlgControls(void*) calls CreateDlgControl at 0x237ce0 and
// BindControls at 0x237ba0 non-virtually).
extern "C" int MS_ABI impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
    void* pThis, CWnd* pWndParent, HWND hwAfter, int bDialogEx, DLGITEMTEMPLATE* pDlgItem,
    unsigned short nMsg, unsigned char* lpData, unsigned long cb, HWND* phWnd);
extern "C" void MS_ABI impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(void* pThis, CWnd* pWndParent);

namespace {

// ---------------------------------------------------------------------------
// Layouts retail reads through raw offsets.
// ---------------------------------------------------------------------------

static_assert(offsetof(_AFX_OCC_DIALOG_INFO, m_ppOleDlgItems) == 0x08, "m_ppOleDlgItems at +0x08");
static_assert(offsetof(_AFX_OCC_DIALOG_INFO, m_cItems) == 0x10, "m_cItems at +0x10");
static_assert(offsetof(_AFX_OCC_DIALOG_INFO, m_pItemInfo) == 0x18, "m_pItemInfo at +0x18");
static_assert(sizeof(_AFX_OCC_DIALOG_INFO::ItemInfo) == 8, "ItemInfo is two dwords");
static_assert(sizeof(_AFX_OCC_DIALOG_INFO) == 0x20, "_AFX_OCC_DIALOG_INFO is 32 bytes");

// CControlCreationInfo (afxocc.h:77): HandleKind m_hk at +0, intptr_t
// m_nHandle at +8, CLSID m_clsid at +16 -- the same layout
// core/ole/COleControlContainer.cpp pins.  CreateSite reads only m_hk.
struct CreationInfoLayout {
    int      m_hk;
    int      _pad0;
    intptr_t m_nHandle;
    CLSID    m_clsid;
};
static_assert(sizeof(CreationInfoLayout) == 32, "CControlCreationInfo is 32 bytes");
const int kCreationInfoNullHandle = 2;   // CControlCreationInfo::NullHandle

// DLGTEMPLATEEX / DLGITEMTEMPLATEEX, verbatim from atlmfc/include/atlwin.h:412
// and :436 (pack(1)).  The retail template walkers use sizeof == 0x1a / 0x18
// and the field offsets asserted here.
#pragma pack(push, 1)
struct DlgTemplateExLayout {
    WORD  dlgVer;      // +0x00
    WORD  signature;   // +0x02  0xFFFF marks the EX form
    DWORD helpID;      // +0x04
    DWORD exStyle;     // +0x08
    DWORD style;       // +0x0c
    WORD  cDlgItems;   // +0x10
    short x, y, cx, cy;
};
struct DlgItemTemplateExLayout {
    DWORD helpID;      // +0x00
    DWORD exStyle;     // +0x04
    DWORD style;       // +0x08
    short x;           // +0x0c
    short y;           // +0x0e
    short cx;          // +0x10
    short cy;          // +0x12
    DWORD id;          // +0x14
};
#pragma pack(pop)
static_assert(sizeof(DlgTemplateExLayout) == 0x1a, "DLGTEMPLATEEX is 26 bytes");
static_assert(offsetof(DlgTemplateExLayout, style) == 0x0c, "DLGTEMPLATEEX::style at +0x0c");
static_assert(offsetof(DlgTemplateExLayout, cDlgItems) == 0x10, "DLGTEMPLATEEX::cDlgItems at +0x10");
static_assert(sizeof(DlgItemTemplateExLayout) == 0x18, "DLGITEMTEMPLATEEX is 24 bytes");
static_assert(offsetof(DlgItemTemplateExLayout, id) == 0x14, "DLGITEMTEMPLATEEX::id at +0x14");
static_assert(sizeof(DLGTEMPLATE) == 0x12, "DLGTEMPLATE is 18 bytes");
static_assert(sizeof(DLGITEMTEMPLATE) == 0x12, "DLGITEMTEMPLATE is 18 bytes");
static_assert(offsetof(DLGTEMPLATE, cdit) == 0x08, "DLGTEMPLATE::cdit at +0x08");
static_assert(offsetof(DLGITEMTEMPLATE, id) == 0x10, "DLGITEMTEMPLATE::id at +0x10");

// The OCC DLGINIT message numbers the retail bodies compare against
// (0x376..0x378 and 0x37a..0x37b at 0x1802379f5-0x180237a21 and
// 0x180237e16-0x180237e32).
const WORD kOccLoadFromStream    = 0x376;   // WM_OCC_LOADFROMSTREAM
const WORD kOccLoadFromStorage   = 0x377;   // WM_OCC_LOADFROMSTORAGE
const WORD kOccInitNew           = 0x378;   // WM_OCC_INITNEW
const WORD kOccLoadFromStreamEx  = 0x37a;   // WM_OCC_LOADFROMSTREAM_EX
const WORD kOccLoadFromStorageEx = 0x37b;   // WM_OCC_LOADFROMSTORAGE_EX
const DWORD kDispidDataSource    = 0x80010001;   // the default-binding record tag (0x180237e6a)
const WORD kRtDlgInit            = 240;          // RT_DLGINIT (0x1802378b0)

// Unaligned reads out of resource data (the retail bodies read these as
// UNALIGNED WORD/DWORD).
inline WORD  RdW(const void* p)  { WORD  v; std::memcpy(&v, p, sizeof(v)); return v; }
inline DWORD RdDW(const void* p) { DWORD v; std::memcpy(&v, p, sizeof(v)); return v; }

// ---------------------------------------------------------------------------
// Dialog-template walkers.  Retail keeps these as two unexported helpers that
// every template body here calls: 0x2372a4 (first item) and 0x237354 (next
// item).  MFC's published sources call them _AfxFindFirstDlgItem /
// _AfxFindNextDlgItem; neither name is in this host's headers or in the
// export table, so the naming is unverified -- the RVAs are what matter and
// the bodies below are transcribed from them.
// ---------------------------------------------------------------------------
inline bool IsDialogExTemplate(const void* pTemplate) {
    return RdW(static_cast<const BYTE*>(pTemplate) + 2) == 0xFFFF;
}
inline WORD DlgTemplateItemCount(const void* pTemplate) {
    return RdW(static_cast<const BYTE*>(pTemplate) + (IsDialogExTemplate(pTemplate) ? 0x10 : 0x08));
}
inline void SetDlgTemplateItemCount(void* pTemplate, WORD n) {
    std::memcpy(static_cast<BYTE*>(pTemplate) + (IsDialogExTemplate(pTemplate) ? 0x10 : 0x08), &n, sizeof(n));
}
// sz_Or_Ord: 0xFFFF followed by one ordinal word, else a NUL-terminated string.
inline const WORD* SkipOrdinalOrString(const WORD* pw) {
    if (*pw == 0xFFFF) {
        return pw + 2;
    }
    while (*pw++) {
    }
    return pw;
}

// 0x2372a4: a NULL template throws AfxThrowInvalidArgException (0x227720);
// the header is 0x1a bytes (EX) or 0x12 (classic) with the style at +0x0c /
// +0x00; skip menu, class and title; under DS_SETFONT skip 6 bytes (EX:
// pointsize, weight, italic+charset) or 2 (classic: pointsize) plus the face
// name; round up to a DWORD boundary.
DLGITEMTEMPLATE* FindFirstDlgItem(const DLGTEMPLATE* pTemplate) {
    if (!pTemplate) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    const bool bDialogEx = IsDialogExTemplate(pTemplate);
    const BYTE* pb = reinterpret_cast<const BYTE*>(pTemplate);
    const DWORD dwStyle = RdDW(pb + (bDialogEx ? 0x0c : 0x00));
    const WORD* pw = reinterpret_cast<const WORD*>(pb + (bDialogEx ? 0x1a : 0x12));
    pw = SkipOrdinalOrString(pw);   // menu
    pw = SkipOrdinalOrString(pw);   // class
    while (*pw++) {                 // title
    }
    if (dwStyle & DS_SETFONT) {
        pw = reinterpret_cast<const WORD*>(reinterpret_cast<const BYTE*>(pw) + (bDialogEx ? 6 : 2));
        while (*pw++) {             // face name
        }
    }
    return reinterpret_cast<DLGITEMTEMPLATE*>((reinterpret_cast<ULONG_PTR>(pw) + 3) & ~static_cast<ULONG_PTR>(3));
}

// 0x237354: the item header is 0x18 bytes (EX) or 0x12 (classic); skip class
// and title; then the creation-data word: an extra-data count of zero stays
// zero, otherwise the classic form's count includes its own word and is
// reduced by 2 while the EX form's is taken as is; round up to a DWORD
// boundary past the count word and the data.
DLGITEMTEMPLATE* FindNextDlgItem(const DLGITEMTEMPLATE* pItem, int bDialogEx) {
    const WORD* pw = reinterpret_cast<const WORD*>(
        reinterpret_cast<const BYTE*>(pItem) + (bDialogEx ? 0x18 : 0x12));
    pw = SkipOrdinalOrString(pw);   // class
    pw = SkipOrdinalOrString(pw);   // title
    WORD cbExtra = *pw;
    if (cbExtra != 0 && !bDialogEx) {
        cbExtra = static_cast<WORD>(cbExtra - 2);
    }
    return reinterpret_cast<DLGITEMTEMPLATE*>(
        (reinterpret_cast<ULONG_PTR>(pw) + 2 + cbExtra + 3) & ~static_cast<ULONG_PTR>(3));
}

// The item's window-class string: EX items carry it at +0x18, classic at +0x12.
inline const WORD* DlgItemClassName(const DLGITEMTEMPLATE* pItem, int bDialogEx) {
    return reinterpret_cast<const WORD*>(reinterpret_cast<const BYTE*>(pItem) + (bDialogEx ? 0x18 : 0x12));
}

COleControlSite* SiteOfWnd(const CWnd* window) {
    return window ? window->m_pCtrlSite : nullptr;
}

DWORD SiteMiscStatusOf(COleControlSite* site) {
    return site ? site->m_dwMiscStatus : 0;
}

struct DialogBindings {
    struct Entry { DISPID id; WORD source; };
    std::vector<Entry> properties;
    WORD source = 0;
    DISPID property = DISPID_UNKNOWN;
    DWORD type = VT_EMPTY;
    CString field;

    bool Read(const BYTE* data, DWORD bytes) {
        if (bytes < 12) return false;
        const BYTE* end = data + bytes;
        data += 12;
        while (data != end) {
            if (end - data < 6) return false;
            DWORD id = RdDW(data);
            WORD control = RdW(data + 4);
            data += 6;
            if (id != kDispidDataSource) {
                properties.push_back({static_cast<DISPID>(id), control});
                continue;
            }
            if (end - data < 17) return false;
            source = control;
            property = static_cast<DISPID>(RdDW(data));
            type = RdDW(data + 4);
            data += 16;
            auto* zero = static_cast<const BYTE*>(std::memchr(data, 0, end - data));
            if (!zero || zero - data >= INT_MAX) return false;
            const auto* name = reinterpret_cast<const char*>(data);
            const int length = ::MultiByteToWideChar(CP_ACP, 0, name, -1, nullptr, 0);
            if (!length) return false;
            std::vector<WCHAR> buffer(length);
            if (!::MultiByteToWideChar(CP_ACP, 0, name, -1, buffer.data(), length)) return false;
            field = buffer.data();
            data = zero + 1;
        }
        return true;
    }

    void Attach(COleControlSite* site) {
        for (auto entry : properties) {
            auto* item = new CDataBoundProperty(site->m_pBindings, entry.id, entry.source);
            item->SetClientSite(site);
            site->m_pBindings = item;
        }
        if (source) {
            // The source may occur later in DLGINIT. BindControls resolves the ID.
            site->m_ctlidRowSource = source;
            site->m_strDataField = field;
            site->m_defdispid = property;
            site->m_dwType = type;
        }
    }
};

}  // namespace

extern "C" void MS_ABI impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(void*, CWnd* parent) {
    auto* container = parent ? parent->m_pCtrlCont : nullptr;
    if (!container) return;
    auto& list = container->m_listSitesOrWnds;
    for (auto pos = list.GetHeadPosition(); pos != nullptr;) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        auto* site = entry ? entry->m_pSite : nullptr;
        if (!site) continue;
        for (auto* node = site->m_pBindings; node; node = node->GetNext()) {
            if (!node->m_ctlid) continue;
            auto* source = container->FindItem(node->m_ctlid);
            if (node->m_pDSCSite == source) continue;
            if (node->m_pDSCSite && node->m_pDSCSite->m_pDataSourceControl)
                node->m_pDSCSite->m_pDataSourceControl->BindProp(node, FALSE);
            if (source) {
                source->EnableDSC();
                if (source->m_pDataSourceControl) source->m_pDataSourceControl->BindProp(node, TRUE);
            }
            node->SetDSCSite(source);
        }
        auto id = reinterpret_cast<UINT_PTR>(site->m_pDSCSite);
        if (!id || id > MAXWORD) continue;
        site->m_pDSCSite = nullptr;
        if (auto* source = container->FindItem(static_cast<UINT>(id))) {
            source->EnableDSC();
            if (source->m_pDataSourceControl) source->m_pDataSourceControl->BindProp(site, TRUE);
        }
    }
    // Build accessors once, after all the clients have registered their fields.
    for (auto pos = list.GetHeadPosition(); pos != nullptr;) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        if (entry && entry->m_pSite && entry->m_pSite->m_pDataSourceControl)
            entry->m_pSite->m_pDataSourceControl->BindColumns();
    }
}

// Symbol: ?CreateContainer@COccManager@@UEAAPEAVCOleControlContainer@@PEAVCWnd@@@Z
// COccManager::CreateContainer(CWnd*) -- retail 0x2373f0 (mfc140u):
//     void* p = operator new(0xf8);                 // 0x27f0
//     return p ? COleControlContainer::COleControlContainer(p, pWnd)  // 0x235300
//              : NULL;
// i.e. `return new COleControlContainer(pWnd)`, 0xf8 being retail's
// sizeof(COleControlContainer).  In this DLL the object is OpenMFC's own
// COleControlContainer (include/openmfc/afxole.h), and the exported
// constructor thunk is the factory that allocates and constructs it (see its
// declaration above), so the whole body is that one call.  Retail does not
// register the container anywhere -- CWnd::InitControlContainer is what
// stores it -- and neither does this.
extern "C" COleControlContainer* MS_ABI impl__CreateContainer_COccManager__UEAAPEAVCOleControlContainer__PEAVCWnd___Z(
    void* pThis, CWnd* pWnd) {
    (void)pThis;
    return new COleControlContainer(pWnd);
}

extern "C" int MS_ABI impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
    void* pThis, CWnd* pWndParent, HWND hwAfter, int bDialogEx, DLGITEMTEMPLATE* pDlgItem,
    unsigned short nMsg, unsigned char* lpData, unsigned long cb, HWND* phWnd) {
    (void)pThis;

    if (!phWnd) return FALSE;
    *phWnd = nullptr;
    if (!pWndParent || !pDlgItem || (cb && !lpData)) return FALSE;

    DLGITEMTEMPLATE item;
    const DLGITEMTEMPLATE* pItem = pDlgItem;
    if (bDialogEx) {
        const DlgItemTemplateExLayout* pEx = reinterpret_cast<const DlgItemTemplateExLayout*>(pDlgItem);
        item.style = pEx->style;
        item.dwExtendedStyle = pEx->exStyle;
        item.x = pEx->x;
        item.y = pEx->y;
        item.cx = pEx->cx;
        item.cy = pEx->cy;
        item.id = static_cast<WORD>(pEx->id);
        pItem = &item;
    }
    const wchar_t* pszClassName = reinterpret_cast<const wchar_t*>(DlgItemClassName(pDlgItem, bDialogEx));

    // Convert dialog units to pixels.
    RECT rect;
    rect.left = pItem->x;
    rect.top = pItem->y;
    rect.right = pItem->x + pItem->cx;
    rect.bottom = pItem->y + pItem->cy;
    ::MapDialogRect(pWndParent ? pWndParent->m_hWnd : nullptr, &rect);

    std::unique_ptr<OLECHAR, decltype(&::SysFreeString)> key(nullptr, ::SysFreeString);
    if (cb >= sizeof(DWORD)) {
        const DWORD length = RdDW(lpData);
        lpData += sizeof(DWORD);
        cb -= sizeof(DWORD);
        if (length > cb / sizeof(OLECHAR)) return FALSE;
        if (length) {
            key.reset(::SysAllocStringLen(reinterpret_cast<const OLECHAR*>(lpData), length));
            if (!key) return FALSE;
            lpData += length * sizeof(OLECHAR);
            cb -= length * sizeof(OLECHAR);
        }
    }

    DialogBindings bindings;
    if (nMsg == kOccLoadFromStreamEx || nMsg == kOccLoadFromStorageEx) {
        if (cb < sizeof(DWORD)) return FALSE;
        const DWORD bytes = RdDW(lpData);
        if (bytes > cb || !bindings.Read(lpData, bytes)) return FALSE;
        lpData += bytes;
        cb -= bytes;
        nMsg -= 4;
    }

    CLSID clsid;
    HRESULT hr;
    if (pszClassName[0] == L'{') {
        hr = ::CLSIDFromString(const_cast<wchar_t*>(pszClassName), &clsid);
    } else {
        hr = ::CLSIDFromProgID(pszClassName, &clsid);
    }

    // 6. persistence stream over the remaining data
    CMemFile memFile(lpData, cb, 0);
    CFile* pFile = (nMsg == kOccInitNew) ? nullptr : &memFile;

    // 7. create the control
    COleControlSite* pSite = nullptr;
    if (SUCCEEDED(hr) && pWndParent && impl__InitControlContainer_CWnd__IEAAHH_Z(pWndParent, TRUE)) {
        COleControlContainer* pCtrlCont =
            impl__GetControlContainer_CWnd__QEAAPEAVCOleControlContainer__XZ(pWndParent);
        if (pCtrlCont &&
            impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
                pCtrlCont, nullptr, &clsid, nullptr, pItem->style, &rect, pItem->id, pFile,
                nMsg == kOccLoadFromStorage, key.get(), &pSite) && pSite) {
            bindings.Attach(pSite);
            impl__FreezeEvents_COleControlSite__QEAAXH_Z(pSite, TRUE);
            if (pSite->m_hWnd)
                ::SetWindowPos(pSite->m_hWnd, hwAfter, 0, 0, 0, 0,
                               SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            // retail's binding stores into site+0xe0/+0xe8/+0xf0/+0xf4/+0xf8
            // have no OpenMFC member to land in (see above).
        }
    }

    // 8. tear down
    *phWnd = pSite ? pSite->m_hWnd : nullptr;
    return pSite ? TRUE : FALSE;
}

extern "C" int MS_ABI impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEAXPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, CWnd* pWndParent, void* lpResource, void* pOccDialogInfo) {
    _AFX_OCC_DIALOG_INFO* pInfo = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    if (!pInfo || pInfo->m_pNewTemplate == nullptr) {
        return TRUE;
    }
    const HWND hwParent = pWndParent ? pWndParent->m_hWnd : nullptr;
    const int bDialogEx = IsDialogExTemplate(pInfo->m_pNewTemplate) ? TRUE : FALSE;

    int bSuccess = TRUE;
    if (lpResource) {
        DLGITEMTEMPLATE** ppOleDlgItems = pInfo->m_ppOleDlgItems;
        if (!ppOleDlgItems) return FALSE;
        int iItem = 0;
        HWND hwAfter = nullptr;
        unsigned char* lpnRes = static_cast<unsigned char*>(lpResource);
        while (RdW(lpnRes) != 0) {
            const WORD nMsg = RdW(lpnRes + 2);
            const DWORD dwLen = RdDW(lpnRes + 4);
            unsigned char* data = lpnRes + 8;
            if (static_cast<WORD>(nMsg - kOccLoadFromStream) <= 2 ||
                static_cast<WORD>(nMsg - kOccLoadFromStreamEx) <= 1) {
                DLGITEMTEMPLATE* pDlgItem;
                while ((pDlgItem = ppOleDlgItems[iItem++]) == nullptr) {
                    hwAfter = hwAfter ? ::GetWindow(hwAfter, GW_HWNDNEXT)
                                      : ::GetWindow(hwParent, GW_CHILD);
                }
                HWND hwNew = nullptr;
                if (pDlgItem == reinterpret_cast<DLGITEMTEMPLATE*>(-1)) {
                    bSuccess = FALSE;
                } else {
                    bSuccess = impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
                        pThis, pWndParent, hwAfter, bDialogEx, pDlgItem, nMsg, data, dwLen, &hwNew);
                    if (bSuccess && hwNew) {
                        if (bDialogEx) {
                            ::SetWindowContextHelpId(
                                hwNew, reinterpret_cast<const DlgItemTemplateExLayout*>(pDlgItem)->helpID);
                        }
                        if (::GetParent(hwNew) == hwParent) {
                            hwAfter = hwNew;
                        }
                    }
                }
            }
            lpnRes = data + dwLen;
            if (!bSuccess) {
                return FALSE;
            }
        }
    }

    if (pWndParent) {
        COleControlContainer* pCtrlCont =
            impl__GetControlContainer_CWnd__QEAAPEAVCOleControlContainer__XZ(pWndParent);
        if (pCtrlCont) {
            impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(pCtrlCont, FALSE);
        }
    }
    impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(pThis, pWndParent);
    return bSuccess;
}

extern "C" int MS_ABI impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEB_WPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, CWnd* pWndParent, const wchar_t* lpszResourceName, void* pOccDialogInfo) {
    void* lpResource = nullptr;
    if (lpszResourceName) {
        const wchar_t* lpszType = MAKEINTRESOURCEW(kRtDlgInit);
        HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(lpszResourceName, lpszType);
        HRSRC hRsrc = ::FindResourceW(hInst, lpszResourceName, lpszType);
        if (hRsrc) {
            HGLOBAL hGlobal = ::LoadResource(hInst, hRsrc);
            if (!hGlobal) {
                return FALSE;
            }
            lpResource = ::LockResource(hGlobal);
        }
    }

    auto* info = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    auto* manager = static_cast<COccManager*>(pThis);
    BOOL result = !lpResource || manager->CreateDlgControls(pWndParent, lpResource, info);
    if (pWndParent && pWndParent->m_pCtrlCont)
        pWndParent->m_pCtrlCont->FillListSitesOrWnds(info);
    return result;
}

// Symbol: ?CreateSite@COccManager@@UEAAPEAVCOleControlSite@@PEAVCOleControlContainer@@@Z
// COccManager::CreateSite(COleControlContainer*) -- vftable slot 4 of the
// mfc140u COccManager vftable (0x32af30) is 0x71e0, the DLL-wide folded body
// `xor eax,eax ; ret` (the ordinal join resolves this export to the same
// RVA): the legacy overload returns NULL and creates nothing.  Site creation
// happens in the CControlCreationInfo overload below, which calls this one
// first so that a client override can still supply the site.
extern "C" COleControlSite* MS_ABI impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer___Z(
    void* pThis, COleControlContainer* pCtrlCont) {
    (void)pThis;
    (void)pCtrlCont;
    return nullptr;
}

extern "C" COleControlSite* MS_ABI impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer__AEBVCControlCreationInfo___Z(
    void* pThis, COleControlContainer* pCtrlCont, const void* pCreationInfo) {
    if (!pThis || !pCtrlCont || !pCreationInfo) return nullptr;
    auto* manager = static_cast<COccManager*>(pThis);
    auto& info = *static_cast<const CControlCreationInfo*>(pCreationInfo);
    if (auto* site = manager->CreateSite(pCtrlCont)) {
        if (static_cast<const CreationInfoLayout*>(pCreationInfo)->m_hk == kCreationInfoNullHandle)
            return site;
        delete site;
        return nullptr;
    }
    return openmfc::detail::ControlSiteFactories().CreateSite(pCtrlCont, info);
}

// Symbol: ?GetDefBtnCode@COccManager@@SAKPEAVCWnd@@@Z
// COccManager::GetDefBtnCode(CWnd*) -- retail 0x241e80 (mfc140u):
//   if (!pWnd) return 0;
//   pSite = pWnd->m_pCtrlSite(+0xd0);
//   if (pSite) {
//       if (!(pSite->m_dwMiscStatus(+0xb0) & OLEMISC_ACTSLIKEBUTTON)) return 0;
//       return ((~pSite->m_dwStyle(+0xac) & 1) + 1) << 4;    // DLGC_DEFPUSHBUTTON / DLGC_UNDEFPUSHBUTTON
//   }
//   return ::SendMessage(pWnd->m_hWnd(+0x40), WM_GETDLGCODE, 0, 0) & (DLGC_DEFPUSHBUTTON | DLGC_UNDEFPUSHBUTTON);
// The site arm is COleControlSite::GetDefBtnCode (0x23ad40) inlined; it is
// called through its thunk here, whose body is that same computation
// (core/ole/COleControlSite.cpp:891).  The site link is SiteOfWnd (see it).
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(CWnd* pWnd) {
    if (!pWnd) {
        return 0;
    }
    if (COleControlSite* pSite = SiteOfWnd(pWnd)) {
        return impl__GetDefBtnCode_COleControlSite__QEAAKXZ(pSite);
    }
    return static_cast<unsigned long>(::SendMessage(pWnd->m_hWnd, WM_GETDLGCODE, 0, 0)) &
           (DLGC_DEFPUSHBUTTON | DLGC_UNDEFPUSHBUTTON);
}

extern "C" int MS_ABI impl__IsDialogMessageW_COccManager__UEAAHPEAVCWnd__PEAUtagMSG___Z(
    void* pThis, CWnd* pWndDlg, MSG* lpMsg) {
    if (!pWndDlg || !lpMsg || !pWndDlg->m_hWnd) return FALSE;
    auto* host = pWndDlg->m_pCtrlCont;
    if (!host) return ::IsDialogMessageW(pWndDlg->m_hWnd, lpMsg);
    auto* active = host->m_pSiteUIActive ? host->m_pSiteUIActive : host->m_pSiteFocus;
    if (active && active->m_pActiveObject && lpMsg->message >= WM_KEYFIRST &&
        lpMsg->message <= WM_KEYLAST) {
        auto* object = active->m_pActiveObject;
        object->AddRef();
        HRESULT hr = object->TranslateAccelerator(lpMsg);
        object->Release();
        if (hr == S_OK) return TRUE;
    }
    auto& order = host->m_listSitesOrWnds;
    auto focus = pWndDlg->FindSiteOrWndWithFocus();
    COleControlSiteOrWnd* current = nullptr;
    auto pos = order.GetHeadPosition();
    while (pos != nullptr) {
        const auto node = pos.pNode;
        auto* entry = static_cast<COleControlSiteOrWnd*>(order.GetNext(pos));
        if (node == focus) {
            current = entry;
            break;
        }
    }

    auto select = [host, lpMsg](COleControlSiteOrWnd* entry) {
        if (!entry) return FALSE;
        if (entry->m_pSite) {
            entry->m_pSite->SetFocus(lpMsg);
            return TRUE;
        }
        if (!entry->m_hWnd) return FALSE;
        if (host->m_pSiteUIActive && host->m_pSiteUIActive->m_pInPlaceObject)
            host->m_pSiteUIActive->m_pInPlaceObject->UIDeactivate();
        host->m_pSiteFocus = nullptr;
        ::SetFocus(entry->m_hWnd);
        if (::SendMessageW(entry->m_hWnd, WM_GETDLGCODE, 0, 0) & DLGC_HASSETSEL)
            ::SendMessageW(entry->m_hWnd, EM_SETSEL, 0, -1);
        return TRUE;
    };
    if (lpMsg->message == WM_KEYDOWN && current) {
        UINT code = current->m_hWnd ? static_cast<UINT>(::SendMessageW(current->m_hWnd,
            WM_GETDLGCODE, lpMsg->wParam, reinterpret_cast<LPARAM>(lpMsg))) : 0;
        if (!(code & DLGC_WANTALLKEYS)) {
            if (lpMsg->wParam == VK_TAB && !(code & DLGC_WANTTAB)) {
                if (select(pWndDlg->GetNextDlgTabItem(current, ::GetKeyState(VK_SHIFT) < 0))) return TRUE;
            } else if (lpMsg->wParam >= VK_LEFT && lpMsg->wParam <= VK_DOWN && !(code & DLGC_WANTARROWS)) {
                const bool back = lpMsg->wParam == VK_LEFT || lpMsg->wParam == VK_UP;
                auto* next = back ? pWndDlg->GetPrevDlgGroupItem(current)
                                  : pWndDlg->GetNextDlgGroupItem(current);
                if (select(next)) {
                    if (next->m_bAutoRadioButton && next->m_hWnd)
                        ::SendMessageW(next->m_hWnd, BM_CLICK, 0, 0);
                    return TRUE;
                }
            } else if (lpMsg->wParam == VK_RETURN && current->m_pSite &&
                       (current->m_pSite->m_dwMiscStatus & OLEMISC_ACTSLIKEBUTTON)) {
                current->m_pSite->InvokeHelper(DISPID_DOCLICK, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
                return TRUE;
            }
        }
    }
    if (lpMsg->message == WM_SYSCHAR || lpMsg->message == WM_CHAR) {
        auto it = order.GetHeadPosition();
        while (it != nullptr) {
            auto* entry = static_cast<COleControlSiteOrWnd*>(order.GetNext(it));
            auto* site = entry ? entry->m_pSite : nullptr;
            if (!site || !site->IsWindowEnabled() ||
                !impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(site, lpMsg)) continue;
            if (site->m_dwMiscStatus & OLEMISC_ACTSLIKELABEL)
                return select(pWndDlg->GetNextDlgTabItem(entry, FALSE));
            site->SetFocus(lpMsg);
            impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(site, lpMsg);
            return TRUE;
        }
    }
    return ::IsDialogMessageW(pWndDlg->m_hWnd, lpMsg);
}

// Symbol: ?IsLabelControl@COccManager@@SAHPEAUCOleControlSiteOrWnd@@@Z
extern "C" int MS_ABI impl__IsLabelControl_COccManager__SAHPEAUCOleControlSiteOrWnd___Z(
    COleControlSiteOrWnd* pSiteOrWnd) {
    if (!pSiteOrWnd) {
        return FALSE;
    }
    COleControlSite* pSite = pSiteOrWnd->m_pSite;
    HWND hWnd = pSiteOrWnd->GetSafeHwnd();
    if (hWnd) {
        if (!::IsWindowEnabled(hWnd)) {
            return FALSE;
        }
    } else if (pSite && (openmfc::detail::Virtual<32>(impl__GetStyle_COleControlSite__UEBAKXZ)(pSite) & WS_DISABLED)) {
        return FALSE;
    }
    if (!pSite) {
        return FALSE;
    }
    return (SiteMiscStatusOf(pSite) & OLEMISC_ACTSLIKELABEL) ? TRUE : FALSE;
}

// Symbol: ?IsLabelControl@COccManager@@SAHPEAVCWnd@@@Z
// COccManager::IsLabelControl(CWnd*) -- retail 0x241b60 (mfc140u):
//   if (!pWnd) AfxThrowInvalidArgException();                 // 0x227720
//   if (!pWnd->IsWindowEnabled()) return FALSE;               // 0x2a9b00
//   pSite = pWnd->m_pCtrlSite(+0xd0);
//   if (!pSite) return FALSE;
//   return (pSite->m_dwMiscStatus(+0xb0) & OLEMISC_ACTSLIKELABEL) != 0;
// Site link via SiteOfWnd, misc status via SiteMiscStatusOf (see both).
extern "C" int MS_ABI impl__IsLabelControl_COccManager__SAHPEAVCWnd___Z(CWnd* pWnd) {
    if (!pWnd) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    if (!impl__IsWindowEnabled_CWnd__QEBAHXZ(pWnd)) {
        return FALSE;
    }
    COleControlSite* pSite = SiteOfWnd(pWnd);
    if (!pSite) {
        return FALSE;
    }
    return (SiteMiscStatusOf(pSite) & OLEMISC_ACTSLIKELABEL) ? TRUE : FALSE;
}

// Symbol: ?IsMatchingMnemonic@COccManager@@SAHPEAUCOleControlSiteOrWnd@@PEAUtagMSG@@@Z
// COccManager::IsMatchingMnemonic(COleControlSiteOrWnd*, MSG*) -- retail
// 0x241ae0 (mfc140u):
//   if (!pSiteOrWnd) AfxThrowInvalidArgException();
//   pSite = pSiteOrWnd->m_pSite(+0x08);
//   return pSite && pSite->IsMatchingMnemonic(lpMsg) ? TRUE : FALSE;   // 0x23b250
// Written against OpenMFC's COleControlSiteOrWnd::m_pSite (see the layout
// note at IsLabelControl above).
extern "C" int MS_ABI impl__IsMatchingMnemonic_COccManager__SAHPEAUCOleControlSiteOrWnd__PEAUtagMSG___Z(
    COleControlSiteOrWnd* pSiteOrWnd, MSG* lpMsg) {
    if (!pSiteOrWnd) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    COleControlSite* pSite = pSiteOrWnd->m_pSite;
    if (!pSite) {
        return FALSE;
    }
    return impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(pSite, lpMsg) ? TRUE : FALSE;
}

// Symbol: ?IsMatchingMnemonic@COccManager@@SAHPEAVCWnd@@PEAUtagMSG@@@Z
// COccManager::IsMatchingMnemonic(CWnd*, MSG*) -- retail 0x241aa0 (mfc140u):
//   if (!pWnd) AfxThrowInvalidArgException();
//   pSite = pWnd->m_pCtrlSite(+0xd0);
//   return pSite && pSite->IsMatchingMnemonic(lpMsg) ? TRUE : FALSE;   // 0x23b250
// Site link via SiteOfWnd.
extern "C" int MS_ABI impl__IsMatchingMnemonic_COccManager__SAHPEAVCWnd__PEAUtagMSG___Z(CWnd* pWnd, MSG* lpMsg) {
    if (!pWnd) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    COleControlSite* pSite = SiteOfWnd(pWnd);
    if (!pSite) {
        return FALSE;
    }
    return impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(pSite, lpMsg) ? TRUE : FALSE;
}

extern "C" int MS_ABI impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, CCmdTarget* pCmdTarget, unsigned int idCtrl, void* pEvent, void* pHandlerInfo) {
    (void)pThis;
    return impl__OnEvent_CCmdTarget__QEAAHIPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
        pCmdTarget, idCtrl, pEvent, pHandlerInfo);
}

// Symbol: ?PostCreateDialog@COccManager@@UEAAXPEAU_AFX_OCC_DIALOG_INFO@@@Z
// COccManager::PostCreateDialog(_AFX_OCC_DIALOG_INFO*) -- retail 0x237600
// (mfc140u), three guarded releases with the pointer nulled after each:
//   if (m_pNewTemplate)  { ::GlobalFree(m_pNewTemplate);  m_pNewTemplate  = NULL; }   // KERNEL32 GlobalFree
//   if (m_ppOleDlgItems) { free(m_ppOleDlgItems);         m_ppOleDlgItems = NULL; }   // CRT free
//   if (m_pItemInfo)     { free(m_pItemInfo);             m_pItemInfo     = NULL; }   // CRT free
// These pair with PreCreateDialog's GlobalAlloc / calloc / operator new (this
// DLL's operator new export is std::malloc, detail/MemcoreSupport.cpp:5, so
// free is the matching release here as it is in retail).
extern "C" void MS_ABI impl__PostCreateDialog_COccManager__UEAAXPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, void* pOccDialogInfo) {
    (void)pThis;
    _AFX_OCC_DIALOG_INFO* pInfo = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    if (pInfo->m_pNewTemplate) {
        ::GlobalFree(static_cast<HGLOBAL>(static_cast<void*>(pInfo->m_pNewTemplate)));
        pInfo->m_pNewTemplate = nullptr;
    }
    if (pInfo->m_ppOleDlgItems) {
        std::free(pInfo->m_ppOleDlgItems);
        pInfo->m_ppOleDlgItems = nullptr;
    }
    if (pInfo->m_pItemInfo) {
        std::free(pInfo->m_pItemInfo);
        pInfo->m_pItemInfo = nullptr;
    }
}

// Symbol: ?PreCreateDialog@COccManager@@UEAAPEBUDLGTEMPLATE@@PEAU_AFX_OCC_DIALOG_INFO@@PEBU2@@Z
// COccManager::PreCreateDialog(_AFX_OCC_DIALOG_INFO*, const DLGTEMPLATE*) --
// retail 0x237490 (mfc140u):
//   if (!pOrigTemplate) AfxThrowInvalidArgException();
//   cItems = DlgTemplateItemCount(pOrigTemplate);            // WORD at +0x10 (EX) / +0x08
//   m_ppOleDlgItems = calloc(sizeof(void*), cItems + 1);     // CRT calloc
//   if (!m_ppOleDlgItems) return NULL;
//   m_pNewTemplate = this->SplitDialogTemplate(pOrigTemplate, m_ppOleDlgItems);   // slot 7 (0x38)
//   pItem = _AfxFindFirstDlgItem(pOrigTemplate); bDialogEx = signature == 0xFFFF;
//   m_pItemInfo = operator new(cItems * 8 /* SIZE_MAX on overflow */);            // 0x27f0
//   memset(m_pItemInfo, 0, cItems * 8);
//   m_cItems = cItems;
//   for (i = 0; i < cItems; i++) {
//       pNext = _AfxFindNextDlgItem(pItem, bDialogEx);
//       m_pItemInfo[i].nId = bDialogEx ? ((DLGITEMTEMPLATEEX*)pItem)->id (+0x14, DWORD)
//                                      : pItem->id (+0x10, WORD);
//       pwClass = class-name words (+0x18 / +0x12); style = +0x08 / +0x00;
//       m_pItemInfo[i].bAutoRadioButton =
//           pwClass[0] == 0xFFFF && pwClass[1] == 0x0080 /* button */ &&
//           (style & 0xF) == BS_AUTORADIOBUTTON;
//       pItem = pNext;
//   }
//   return m_pNewTemplate ? m_pNewTemplate : pOrigTemplate;
// Transcribed as is.  The item-info array comes from this DLL's exported
// operator new (std::malloc) so that PostCreateDialog's free matches it.
extern "C" const DLGTEMPLATE* MS_ABI impl__PreCreateDialog_COccManager__UEAAPEBUDLGTEMPLATE__PEAU_AFX_OCC_DIALOG_INFO__PEBU2__Z(
    void* pThis, void* pOccDialogInfo, const DLGTEMPLATE* pOrigTemplate) {
    if (!pOrigTemplate) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    _AFX_OCC_DIALOG_INFO* pInfo = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);

    const unsigned cItems = DlgTemplateItemCount(pOrigTemplate);
    pInfo->m_ppOleDlgItems =
        static_cast<DLGITEMTEMPLATE**>(std::calloc(sizeof(DLGITEMTEMPLATE*), static_cast<size_t>(cItems) + 1));
    if (!pInfo->m_ppOleDlgItems) {
        return nullptr;
    }

    pInfo->m_pNewTemplate = static_cast<COccManager*>(pThis)->SplitDialogTemplate(
        pOrigTemplate, pInfo->m_ppOleDlgItems);

    DLGITEMTEMPLATE* pItem = FindFirstDlgItem(pOrigTemplate);
    const int bDialogEx = IsDialogExTemplate(pOrigTemplate) ? TRUE : FALSE;

    const size_t cbInfo = static_cast<size_t>(cItems) * sizeof(_AFX_OCC_DIALOG_INFO::ItemInfo);
    _AFX_OCC_DIALOG_INFO::ItemInfo* pItemInfo =
        static_cast<_AFX_OCC_DIALOG_INFO::ItemInfo*>(impl___2_YAPEAX_K_Z(cbInfo));
    pInfo->m_pItemInfo = pItemInfo;
    std::memset(pItemInfo, 0, cbInfo);
    pInfo->m_cItems = cItems;

    for (unsigned i = 0; i < cItems; ++i) {
        DLGITEMTEMPLATE* pNext = FindNextDlgItem(pItem, bDialogEx);
        const WORD* pwClass = DlgItemClassName(pItem, bDialogEx);
        DWORD dwStyle;
        if (bDialogEx) {
            const DlgItemTemplateExLayout* pEx = reinterpret_cast<const DlgItemTemplateExLayout*>(pItem);
            pItemInfo[i].nId = pEx->id;
            dwStyle = pEx->style;
        } else {
            pItemInfo[i].nId = pItem->id;
            dwStyle = pItem->style;
        }
        pItemInfo[i].bAutoRadioButton =
            (pwClass[0] == 0xFFFF && pwClass[1] == 0x0080 && (dwStyle & 0xF) == BS_AUTORADIOBUTTON) ? TRUE : FALSE;
        pItem = pNext;
    }

    return pInfo->m_pNewTemplate ? pInfo->m_pNewTemplate : pOrigTemplate;
}

// Symbol: ?SetDefaultButton@COccManager@@SAXPEAVCWnd@@H@Z
// COccManager::SetDefaultButton(CWnd*, BOOL) -- retail 0x241e10 (mfc140u):
//   pSite = pWnd->m_pCtrlSite(+0xd0);
//   if (pSite) { pSite->SetDefaultButton(bDefault); return; }        // 0x23ad60
//   dwCode = ::SendMessage(pWnd->m_hWnd(+0x40), WM_GETDLGCODE, 0, 0);
//   if (dwCode & (bDefault ? DLGC_UNDEFPUSHBUTTON : DLGC_DEFPUSHBUTTON))
//       ::SendMessage(pWnd->m_hWnd, BM_SETSTYLE, bDefault ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON, TRUE);
// Retail dereferences pWnd unconditionally; a NULL pWnd returns here.  Site
// link via SiteOfWnd.
extern "C" void MS_ABI impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(CWnd* pWnd, int bDefault) {
    if (!pWnd) {
        return;
    }
    if (COleControlSite* pSite = SiteOfWnd(pWnd)) {
        impl__SetDefaultButton_COleControlSite__QEAAXH_Z(pSite, bDefault);
        return;
    }
    const LRESULT dwCode = ::SendMessage(pWnd->m_hWnd, WM_GETDLGCODE, 0, 0);
    if (dwCode & (bDefault ? DLGC_UNDEFPUSHBUTTON : DLGC_DEFPUSHBUTTON)) {
        ::SendMessage(pWnd->m_hWnd, BM_SETSTYLE, bDefault ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON, TRUE);
    }
}

// Symbol: ?SplitDialogTemplate@COccManager@@UEAAPEAUDLGTEMPLATE@@PEBU2@PEAPEAUDLGITEMTEMPLATE@@@Z
// COccManager::SplitDialogTemplate(const DLGTEMPLATE*, DLGITEMTEMPLATE**) --
// retail 0x237660 (mfc140u):
//   pFirstItem = _AfxFindFirstDlgItem(pTemplate);   // 0x2372a4 (throws on NULL)
//   if (!pTemplate) AfxThrowInvalidArgException();
//   cbHeader = (BYTE*)pFirstItem - (BYTE*)pTemplate; cbNewTemplate = cbHeader;
//   bDialogEx = signature == 0xFFFF; nItems = DlgTemplateItemCount(pTemplate);
//   // pass 1: is there an OLE control (class name starts with L'{'), and how
//   // big is a template holding only the other items?
//   bHasOleControls = FALSE;
//   for (pItem = pFirstItem, i = 0; i < nItems; i++, pItem = pNext) {
//       pNext = _AfxFindNextDlgItem(pItem, bDialogEx);                     // 0x237354
//       if (className(pItem)[0] == L'{') bHasOleControls = TRUE;
//       else cbNewTemplate += (BYTE*)pNext - (BYTE*)pItem;
//   }
//   if (!bHasOleControls) { ppOleDlgItems[0] = (DLGITEMTEMPLATE*)-1; return NULL; }
//   pNew = ::GlobalAlloc(GMEM_FIXED, cbNewTemplate); if (!pNew) AfxThrowMemoryException();   // 0x2276c0
//   memcpy_s(pNew, cbNewTemplate, pTemplate, cbHeader); pDst = pNew + cbHeader;
//   DlgTemplateItemCount(pNew) = 0;
//   // pass 2: copy the non-OLE items across, record the OLE items
//   for (pItem = pFirstItem, i = 0; i < nItems; i++, pItem = pNext) {
//       pNext = _AfxFindNextDlgItem(pItem, bDialogEx);
//       if (className(pItem)[0] == L'{') ppOleDlgItems[i] = pItem;
//       else { cb = pNext - pItem; memcpy_s(pDst, ..., pItem, cb); pDst += cb;
//              ++DlgTemplateItemCount(pNew); ppOleDlgItems[i] = NULL; }
//   }
//   ppOleDlgItems[nItems] = (DLGITEMTEMPLATE*)-1;
//   return pNew;
// (A template with zero items takes the no-OLE-controls exit: the pass-1 loop
// never runs, 0x1802376d6.)  The memcpy_s parameter checks retail inlines
// (dest NULL / source NULL / cbHeader > cbNewTemplate -> errno + invalid-
// parameter handler) cannot trigger on the sizes computed above and are
// plain memcpy here.
extern "C" DLGTEMPLATE* MS_ABI impl__SplitDialogTemplate_COccManager__UEAAPEAUDLGTEMPLATE__PEBU2_PEAPEAUDLGITEMTEMPLATE___Z(
    void* pThis, const DLGTEMPLATE* pTemplate, DLGITEMTEMPLATE** ppOleDlgItems) {
    (void)pThis;
    DLGITEMTEMPLATE* pFirstItem = FindFirstDlgItem(pTemplate);
    if (!pTemplate) {
        impl__AfxThrowInvalidArgException__YAXXZ();
    }
    const unsigned cbHeader = static_cast<unsigned>(
        reinterpret_cast<const BYTE*>(pFirstItem) - reinterpret_cast<const BYTE*>(pTemplate));
    unsigned cbNewTemplate = cbHeader;
    const int bDialogEx = IsDialogExTemplate(pTemplate) ? TRUE : FALSE;
    const int nItems = DlgTemplateItemCount(pTemplate);

    bool bHasOleControls = false;
    DLGITEMTEMPLATE* pItem = pFirstItem;
    for (int i = 0; i < nItems; ++i) {
        DLGITEMTEMPLATE* pNext = FindNextDlgItem(pItem, bDialogEx);
        if (DlgItemClassName(pItem, bDialogEx)[0] == L'{') {
            bHasOleControls = true;
        } else {
            cbNewTemplate += static_cast<unsigned>(
                reinterpret_cast<const BYTE*>(pNext) - reinterpret_cast<const BYTE*>(pItem));
        }
        pItem = pNext;
    }
    if (!bHasOleControls) {
        ppOleDlgItems[0] = reinterpret_cast<DLGITEMTEMPLATE*>(-1);
        return nullptr;
    }

    BYTE* pNew = static_cast<BYTE*>(::GlobalAlloc(GMEM_FIXED, cbNewTemplate));
    if (!pNew) {
        impl__AfxThrowMemoryException__YAXXZ();
    }
    DLGTEMPLATE* pNewTemplate = reinterpret_cast<DLGTEMPLATE*>(pNew);
    if (cbHeader) {
        std::memcpy(pNew, pTemplate, cbHeader);
    }
    BYTE* pDst = pNew + cbHeader;
    SetDlgTemplateItemCount(pNewTemplate, 0);

    pItem = pFirstItem;
    for (int i = 0; i < nItems; ++i) {
        DLGITEMTEMPLATE* pNext = FindNextDlgItem(pItem, bDialogEx);
        if (DlgItemClassName(pItem, bDialogEx)[0] == L'{') {
            ppOleDlgItems[i] = pItem;
        } else {
            const unsigned cbItem = static_cast<unsigned>(
                reinterpret_cast<const BYTE*>(pNext) - reinterpret_cast<const BYTE*>(pItem));
            if (cbItem) {
                std::memcpy(pDst, pItem, cbItem);
            }
            pDst += cbItem;
            SetDlgTemplateItemCount(pNewTemplate, static_cast<WORD>(DlgTemplateItemCount(pNewTemplate) + 1));
            ppOleDlgItems[i] = nullptr;
        }
        pItem = pNext;
    }
    ppOleDlgItems[nItems] = reinterpret_cast<DLGITEMTEMPLATE*>(-1);
    return pNewTemplate;
}

// Symbol: ?UIActivateControl@COccManager@@KAXPEAVCWnd@@@Z
// COccManager::UIActivateControl(CWnd* pWndNewFocus) -- retail 0x241c20 (mfc140u):
//   if (!pWndNewFocus) return;
//   pWnd = pWndNewFocus;
//   for (;;) {
//       if (pWnd->m_pCtrlCont(+0xc8)) return;         // reached a container window: nothing to activate
//       pSite = pWnd->m_pCtrlSite(+0xd0); if (pSite) break;
//       pWnd = CWnd::FromHandle(::GetParent(pWnd->m_hWnd(+0x40)));   // 0x28ad70
//       if (!pWnd) return;
//   }
//   pSite->SetFocus();                                 // site vftable slot 46 (0x170) = SetFocus()
//   if (CWnd::FromHandle(::GetFocus()) != pWndNewFocus && ::IsWindow(pWndNewFocus->m_hWnd))
//       pWndNewFocus->SetFocus();                      // 0x2a9b60
// The container test is CWnd::GetControlContainer (OpenMFC's stand-in for
// +0xc8), the site link is SiteOfWnd, and the site's SetFocus is called
// through its thunk (OpenMFC's site has no retail-layout vtable).
extern "C" void MS_ABI impl__UIActivateControl_COccManager__KAXPEAVCWnd___Z(CWnd* pWndNewFocus) {
    if (!pWndNewFocus) {
        return;
    }
    CWnd* pWnd = pWndNewFocus;
    COleControlSite* pSite;
    for (;;) {
        if (impl__GetControlContainer_CWnd__QEAAPEAVCOleControlContainer__XZ(pWnd)) {
            return;
        }
        pSite = SiteOfWnd(pWnd);
        if (pSite) {
            break;
        }
        pWnd = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pWnd->m_hWnd));
        if (!pWnd) {
            return;
        }
    }
    openmfc::detail::Virtual<46>(impl__SetFocus_COleControlSite__UEAAPEAVCWnd__XZ)(pSite);
    if (impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus()) != pWndNewFocus &&
        ::IsWindow(pWndNewFocus->m_hWnd)) {
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(pWndNewFocus);
    }
}

// Symbol: ?UIDeactivateIfNecessary@COccManager@@KAXPEAVCWnd@@0@Z
namespace openmfc { namespace detail { namespace olecore {
COleControlSite* GetOccContainerUIActiveSite(const COleControlContainer* pCont);
} } }
extern "C" void MS_ABI impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z(
    COleControlContainer* pThis, COleControlSite* pSite);
extern "C" void MS_ABI impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(
    CWnd* pWndOldFocus, CWnd* pWndNewFocus) {
    if (!pWndOldFocus || !::IsWindow(pWndOldFocus->m_hWnd) || pWndOldFocus == pWndNewFocus) {
        return;
    }
    CWnd* pWnd = pWndOldFocus;
    COleControlContainer* pCtrlCont;
    while ((pCtrlCont = impl__GetControlContainer_CWnd__QEAAPEAVCOleControlContainer__XZ(pWnd)) == nullptr) {
        pWnd = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pWnd->m_hWnd));
        if (!pWnd) {
            return;
        }
    }
    COleControlSite* pSiteUIActive = openmfc::detail::olecore::GetOccContainerUIActiveSite(pCtrlCont);
    CWnd* pWndUIActive = nullptr;
    if (pSiteUIActive && !pSiteUIActive->m_bIsWindowless) {
        pWndUIActive = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(pSiteUIActive->m_hWnd);
        if (!pWndUIActive) {
            return;
        }
    }
    if (pWndNewFocus && pWndUIActive &&
        (pWndNewFocus == pWndUIActive || ::IsChild(pWndUIActive->m_hWnd, pWndNewFocus->m_hWnd))) {
        return;
    }
    openmfc::detail::Virtual<26>(impl__OnUIActivate_COleControlContainer__UEAAXPEAVCOleControlSite___Z)(pCtrlCont, nullptr);
}

static_assert(sizeof(COccManager) == sizeof(void*));

BOOL COccManager::OnEvent(CCmdTarget* target, UINT id, AFX_EVENT* event, AFX_CMDHANDLERINFO* handler) {
    return impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
        this, target, id, event, handler);
}
COleControlContainer* COccManager::CreateContainer(CWnd* window) {
    return impl__CreateContainer_COccManager__UEAAPEAVCOleControlContainer__PEAVCWnd___Z(this, window);
}
COleControlSite* COccManager::CreateSite(COleControlContainer* parent) {
    return impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer___Z(this, parent);
}
COleControlSite* COccManager::CreateSite(COleControlContainer* parent, const CControlCreationInfo& info) {
    return impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer__AEBVCControlCreationInfo___Z(
        this, parent, &info);
}
const DLGTEMPLATE* COccManager::PreCreateDialog(_AFX_OCC_DIALOG_INFO* info, const DLGTEMPLATE* orig) {
    return impl__PreCreateDialog_COccManager__UEAAPEBUDLGTEMPLATE__PEAU_AFX_OCC_DIALOG_INFO__PEBU2__Z(
        this, info, orig);
}
void COccManager::PostCreateDialog(_AFX_OCC_DIALOG_INFO* info) {
    impl__PostCreateDialog_COccManager__UEAAXPEAU_AFX_OCC_DIALOG_INFO___Z(this, info);
}
DLGTEMPLATE* COccManager::SplitDialogTemplate(const DLGTEMPLATE* orig, DLGITEMTEMPLATE** controls) {
    return impl__SplitDialogTemplate_COccManager__UEAAPEAUDLGTEMPLATE__PEBU2_PEAPEAUDLGITEMTEMPLATE___Z(
        this, orig, controls);
}
BOOL COccManager::CreateDlgControls(CWnd* host, LPCWSTR name, _AFX_OCC_DIALOG_INFO* info) {
    return impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEB_WPEAU_AFX_OCC_DIALOG_INFO___Z(
        this, host, name, info);
}
BOOL COccManager::CreateDlgControls(CWnd* host, void* data, _AFX_OCC_DIALOG_INFO* info) {
    return impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEAXPEAU_AFX_OCC_DIALOG_INFO___Z(
        this, host, data, info);
}
BOOL COccManager::IsDialogMessageW(CWnd* parent, MSG* msg) {
    return impl__IsDialogMessageW_COccManager__UEAAHPEAVCWnd__PEAUtagMSG___Z(this, parent, msg);
}

COccManager* OpenMfcSetOccManager(COccManager* requested) {
    static COccManager defaultManager;
    auto* manager = requested ? requested : &defaultManager;
    impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager = manager;
    return manager;
}
