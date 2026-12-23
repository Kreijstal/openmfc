// COleUILinkInfo is embedded in the OLE dialogs. Its stack lifetime and
// one-based link identifiers follow the SDK's IOleUILinkInfo implementation.
#include "detail/OlecoreSupport.h"
#include "detail/OleStorage.h"
#include "detail/ClassTables.h"

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
extern "C" void MS_ABI impl__SetLinkUpdateOptions_COleClientItem__QEAAXW4tagOLEUPDATE___Z(
    COleClientItem* pThis, int nUpdateOptions);
extern "C" int MS_ABI impl__GetLinkUpdateOptions_COleClientItem__QEAA_AW4tagOLEUPDATE__XZ(
    COleClientItem* pThis);
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(unsigned int nID, wchar_t* lpszBuf, unsigned int nMaxBuf);

// Forward declarations of this file's thunks, so the vtable can point at them.
extern "C" long MS_ABI impl__QueryInterface_COleUILinkInfo__UEAAJAEBU_GUID__PEAPEAX_Z(
    void* pThis, const GUID* riid, void** ppvObject);
extern "C" unsigned long MS_ABI impl__AddRef_COleUILinkInfo__UEAAKXZ(void* pThis);
extern "C" unsigned long MS_ABI impl__Release_COleUILinkInfo__UEAAKXZ(void* pThis);
extern "C" unsigned long MS_ABI impl__GetNextLink_COleUILinkInfo__UEAAKK_Z(
    void* pThis, unsigned long dwLink);
extern "C" long MS_ABI impl__SetLinkUpdateOptions_COleUILinkInfo__UEAAJKK_Z(
    void* pThis, unsigned long dwLink, unsigned long dwUpdateOpt);
extern "C" long MS_ABI impl__GetLinkUpdateOptions_COleUILinkInfo__UEAAJKPEAK_Z(
    void* pThis, unsigned long dwLink, unsigned long* lpdwUpdateOpt);
extern "C" long MS_ABI impl__SetLinkSource_COleUILinkInfo__UEAAJKPEA_WKPEAKH_Z(
    void* pThis, unsigned long dwLink, wchar_t* lpszDisplayName, unsigned long lenFileName,
    unsigned long* pchEaten, int fValidateSource);
extern "C" long MS_ABI impl__GetLinkSource_COleUILinkInfo__UEAAJKPEAPEA_WPEAK00PEAH2_Z(
    void* pThis, unsigned long dwLink, wchar_t** lplpszDisplayName, unsigned long* lplenFileName,
    wchar_t** lplpszFullLinkType, wchar_t** lplpszShortLinkType, int* lpfSourceAvailable,
    int* lpfIsSelected);
extern "C" long MS_ABI impl__OpenLinkSource_COleUILinkInfo__UEAAJK_Z(
    void* pThis, unsigned long dwLink);
extern "C" long MS_ABI impl__UpdateLink_COleUILinkInfo__UEAAJKHH_Z(
    void* pThis, unsigned long dwLink, int fErrorMessage, int fReserved);
extern "C" long MS_ABI impl__CancelLink_COleUILinkInfo__UEAAJK_Z(
    void* pThis, unsigned long dwLink);
extern "C" long MS_ABI impl__GetLastUpdate_COleUILinkInfo__UEAAJKPEAU_FILETIME___Z(
    void* pThis, unsigned long dwLink, FILETIME* lpLastUpdate);
extern "C" COleClientItem* MS_ABI impl__GetLinkItem_COleUILinkInfo__AEAAPEAVCOleClientItem__K_Z(
    void* pThis, unsigned long dwLink);

namespace {

// Layout shared by the standalone constructors and OLE dialogs.
struct S_COleUILinkInfo {
    const void* const* vptr;        // +0x00
    COleDocument* m_pDocument;      // +0x08
    COleClientItem* m_pSelectedItem;// +0x10
    void* m_pos;                    // +0x18  POSITION
    COleClientItem* m_pItem;        // +0x20
    int m_bUpdateLinks;             // +0x28  BOOL
    int m_bUpdateEmbeddings;        // +0x2c  BOOL
};
static_assert(offsetof(S_COleUILinkInfo, vptr) == 0x00, "COleUILinkInfo vptr");
static_assert(offsetof(S_COleUILinkInfo, m_pDocument) == 0x08, "m_pDocument (ctor 0x24c310: mov %rdx,0x8(%rcx))");
static_assert(offsetof(S_COleUILinkInfo, m_pSelectedItem) == 0x10, "m_pSelectedItem (ctor: mov %rax,0x10(%rcx))");
static_assert(offsetof(S_COleUILinkInfo, m_pos) == 0x18, "m_pos (ctor: mov %rax,0x18(%rcx))");
static_assert(offsetof(S_COleUILinkInfo, m_pItem) == 0x20, "m_pItem (ctor 0x24c340: mov %rdx,0x20(%rcx))");
static_assert(offsetof(S_COleUILinkInfo, m_bUpdateLinks) == 0x28, "m_bUpdateLinks (GetNextLink: cmpl $0,0x28)");
static_assert(offsetof(S_COleUILinkInfo, m_bUpdateEmbeddings) == 0x2c, "m_bUpdateEmbeddings (GetNextLink: cmpl $0,0x2c)");
static_assert(sizeof(S_COleUILinkInfo) == 0x30, "sizeof(COleUILinkInfo)");

inline S_COleUILinkInfo* Self(void* pThis) { return static_cast<S_COleUILinkInfo*>(pThis); }

constexpr DWORD kOT_LINK = 1;
constexpr DWORD kOT_EMBEDDED = 2;

template<class Action>
HRESULT LinkOperation(Action action) {
    try {
        return action();
    } catch (CException* error) {
        const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
        if (error) error->Delete();
        return result;
    }
}

COleClientItem* LinkItem(void* self, DWORD link) {
    return impl__GetLinkItem_COleUILinkInfo__AEAAPEAVCOleClientItem__K_Z(self, link);
}

// AfxAllocTaskOleString (internal, RVA 0x1e77b4, mfc140u): NULL for a NULL
// source; otherwise CoTaskMemAlloc((wcslen+1)*sizeof(WCHAR)) and copy, NULL
// on overflow or allocation failure.
LPOLESTR AllocTaskOleString(const wchar_t* src) {
    if (src == nullptr) return nullptr;
    const size_t cch = wcslen(src) + 1;
    LPOLESTR dst = static_cast<LPOLESTR>(CoTaskMemAlloc(cch * sizeof(wchar_t)));
    if (dst != nullptr) memcpy(dst, src, cch * sizeof(wchar_t));
    return dst;
}

// In unvalidated mode the dialog splits common compound-name delimiters
// itself. With validation enabled, each moniker parses its remaining suffix.
bool ItemDelimiter(WCHAR ch) {
    return ch == L'!' || ch == L'/' || ch == L':' || ch == L'[' || ch == L'\\';
}

HRESULT AppendItems(Owner<IMoniker>& source, IBindCtx* context, LPWSTR suffix, ULONG& eaten) {
    while (*suffix) {
        ULONG count = 0;
        IMoniker* next = nullptr;
        HRESULT result;
        if (context) {
            result = source->ParseDisplayName(context, nullptr, suffix, &count, &next);
        } else {
            while (ItemDelimiter(suffix[count])) ++count;
            WCHAR name[MAX_PATH];
            size_t length = 0;
            while (suffix[count] && !ItemDelimiter(suffix[count]) && count < MAX_PATH - 1)
                name[length++] = suffix[count++];
            name[length] = 0;
            result = ::CreateItemMoniker(L"\\", name, &next);
        }
        Owner<IMoniker> part(next);
        if (result != S_OK) return result;
        if (!count || count > wcslen(suffix)) return MK_E_SYNTAX;
        eaten += count;
        suffix += count;
        if (part) {
            IMoniker* composite = nullptr;
            result = ::CreateGenericComposite(source.get(), part.get(), &composite);
            if (FAILED(result)) return result;
            if (!composite) return MK_E_SYNTAX;
            source.reset(composite);
        }
    }
    return S_OK;
}

HRESULT SetSource(COleClientItem* item, LPWSTR name, ULONG length, ULONG& eaten, BOOL validate) {
    // MFC passes the complete text (truncated to fit MAX_PATH) to the
    // file moniker. The filename length identifies where item parsing starts.
    WCHAR file[MAX_PATH];
    const auto size = wcslen(name);
    if (length > size) return E_INVALIDARG;
    const auto copied = size < MAX_PATH ? size : MAX_PATH - 1;
    memcpy(file, name, copied * sizeof(WCHAR));
    file[copied] = 0;
    IMoniker* fileMoniker = nullptr;
    HRESULT result = ::CreateFileMoniker(file, &fileMoniker);
    Owner<IMoniker> source(fileMoniker);
    if (FAILED(result) || !source) return FAILED(result) ? result : MK_E_SYNTAX;
    IBindCtx* raw = nullptr;
    if (validate) {
        result = ::CreateBindCtx(0, &raw);
        if (FAILED(result)) return result;
    }
    Owner<IBindCtx> context(raw);
    eaten = length;
    result = AppendItems(source, context.get(), name + length, eaten);
    if (result != S_OK) return result;
    CLSID clsid = CLSID_NULL;
    Owner<IOleObject> bound;
    if (validate) {
        IOleObject* object = nullptr;
        result = source->BindToObject(context.get(), nullptr, IID_PPV_ARGS(&object));
        bound.reset(object);
        item->m_bLinkUnavail = FAILED(result);
        if (FAILED(result)) return result;
        if (!bound) return E_UNEXPECTED;
        bound->GetUserClassID(&clsid);
    }
    auto link = Query<IOleLink>(item->m_lpObject);
    result = link ? link->SetSourceMoniker(source.get(), clsid) : E_NOINTERFACE;
    if (bound) bound->Update();
    return result;
}

const void* const kCOleUILinkInfoVtbl[12] = {
    (const void*)&impl__QueryInterface_COleUILinkInfo__UEAAJAEBU_GUID__PEAPEAX_Z,        //  0
    (const void*)&impl__AddRef_COleUILinkInfo__UEAAKXZ,                                  //  1
    (const void*)&impl__Release_COleUILinkInfo__UEAAKXZ,                                 //  2
    (const void*)&impl__GetNextLink_COleUILinkInfo__UEAAKK_Z,                            //  3
    (const void*)&impl__SetLinkUpdateOptions_COleUILinkInfo__UEAAJKK_Z,                  //  4
    (const void*)&impl__GetLinkUpdateOptions_COleUILinkInfo__UEAAJKPEAK_Z,               //  5
    (const void*)&impl__SetLinkSource_COleUILinkInfo__UEAAJKPEA_WKPEAKH_Z,               //  6
    (const void*)&impl__GetLinkSource_COleUILinkInfo__UEAAJKPEAPEA_WPEAK00PEAH2_Z,       //  7
    (const void*)&impl__OpenLinkSource_COleUILinkInfo__UEAAJK_Z,                         //  8
    (const void*)&impl__UpdateLink_COleUILinkInfo__UEAAJKHH_Z,                           //  9
    (const void*)&impl__CancelLink_COleUILinkInfo__UEAAJK_Z,                             // 10
    (const void*)&impl__GetLastUpdate_COleUILinkInfo__UEAAJKPEAU_FILETIME___Z,           // 11
};

} // namespace

// Symbol: ??0COleUILinkInfo@@QEAA@PEAVCOleClientItem@@@Z
extern "C" void* MS_ABI impl___0COleUILinkInfo__QEAA_PEAVCOleClientItem___Z(void* pThis, void* pItem) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::COleUILinkInfo);
    S_COleUILinkInfo* self = Self(pThis);
    self->vptr = kCOleUILinkInfoVtbl;
    self->m_pItem = static_cast<COleClientItem*>(pItem);
    self->m_pDocument = nullptr;
    self->m_pSelectedItem = nullptr;
    self->m_pos = nullptr;
    self->m_bUpdateLinks = FALSE;
    self->m_bUpdateEmbeddings = FALSE;
    return pThis;
}
// Symbol: ??0COleUILinkInfo@@QEAA@PEAVCOleDocument@@@Z
extern "C" void* MS_ABI impl___0COleUILinkInfo__QEAA_PEAVCOleDocument___Z(void* pThis, void* pDocument) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::COleUILinkInfo);
    S_COleUILinkInfo* self = Self(pThis);
    self->vptr = kCOleUILinkInfoVtbl;
    self->m_pDocument = static_cast<COleDocument*>(pDocument);
    self->m_pItem = nullptr;
    self->m_pSelectedItem = nullptr;
    self->m_pos = nullptr;
    self->m_bUpdateLinks = FALSE;
    self->m_bUpdateEmbeddings = FALSE;
    return pThis;
}
// Symbol: ?UpdateLink@COleUILinkInfo@@UEAAJKHH@Z
extern "C" long MS_ABI impl__UpdateLink_COleUILinkInfo__UEAAJKHH_Z(
    void* pThis, unsigned long dwLink, int fErrorMessage, int fReserved) {
    (void)fErrorMessage;
    (void)fReserved;
    COleClientItem* item = nullptr;
    const HRESULT result = LinkOperation([&]() -> HRESULT {
        item = LinkItem(pThis, dwLink);
        if (!item) return E_UNEXPECTED;
        return item->UpdateLink() ? S_OK : item->m_scLast;
    });
    if (item) {
        item->m_bLinkUnavail = result != S_OK;
        if (result != S_OK) item->ReportError(result);
    }
    return result;
}

// Symbol: ?AddRef@COleUILinkInfo@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__AddRef_COleUILinkInfo__UEAAKXZ(void* pThis) {
    (void)pThis;
    return 0;
}

// Symbol: ?CancelLink@COleUILinkInfo@@UEAAJK@Z
extern "C" long MS_ABI impl__CancelLink_COleUILinkInfo__UEAAJK_Z(void* pThis, unsigned long dwLink) {
    auto* item = LinkItem(pThis, dwLink);
    if (!item) return E_INVALIDARG;
    const HRESULT result = LinkOperation([&]() { return item->FreezeLink() ? S_OK : E_FAIL; });
    if (result != S_OK) item->ReportError(result);
    return S_OK;
}

// COleUILinkInfo::GetLastUpdate(DWORD, FILETIME*) -- RVA 0x24ce80 (mfc140u):
//     GetLinkItem(dwLink);        // call 0x24c430, result discarded
//     return S_OK;                // *lpLastUpdate is never written
// Symbol: ?GetLastUpdate@COleUILinkInfo@@UEAAJKPEAU_FILETIME@@@Z
extern "C" long MS_ABI impl__GetLastUpdate_COleUILinkInfo__UEAAJKPEAU_FILETIME___Z(
    void* pThis, unsigned long dwLink, FILETIME* lpLastUpdate) {
    (void)lpLastUpdate;
    (void)impl__GetLinkItem_COleUILinkInfo__AEAAPEAVCOleClientItem__K_Z(pThis, dwLink);
    return S_OK;
}

// Symbol: ?GetLinkItem@COleUILinkInfo@@AEAAPEAVCOleClientItem@@K@Z
extern "C" COleClientItem* MS_ABI impl__GetLinkItem_COleUILinkInfo__AEAAPEAVCOleClientItem__K_Z(
    void* pThis, unsigned long dwLink) {
    if (!pThis) return nullptr;
    auto* self = Self(pThis);
    if (!self->m_pDocument) return self->m_pItem;
    POSITION pos = reinterpret_cast<POSITION>(self->m_pDocument->GetStartPosition());
    COleClientItem* item = nullptr;
    while (dwLink--) {
        if (!pos) return nullptr;
        item = self->m_pDocument->GetNextClientItem(pos);
    }
    return item;
}

// Symbol: ?GetLinkSource@COleUILinkInfo@@UEAAJKPEAPEA_WPEAK00PEAH2@Z
extern "C" long MS_ABI impl__GetLinkSource_COleUILinkInfo__UEAAJKPEAPEA_WPEAK00PEAH2_Z(
    void* pThis, unsigned long dwLink, wchar_t** lplpszDisplayName, unsigned long* lplenFileName,
    wchar_t** lplpszFullLinkType, wchar_t** lplpszShortLinkType, int* lpfSourceAvailable,
    int* lpfIsSelected) {
    COleClientItem* pItem = impl__GetLinkItem_COleUILinkInfo__AEAAPEAVCOleClientItem__K_Z(pThis, dwLink);
    if (pItem == nullptr)
        return E_UNEXPECTED;   // retail: ENSURE -> CInvalidArgException -> Process (see above)

    if (!lplpszDisplayName) return E_POINTER;
    *lplpszDisplayName = nullptr;
    if (lplpszFullLinkType) *lplpszFullLinkType = nullptr;
    if (lplpszShortLinkType) *lplpszShortLinkType = nullptr;
    if (lplenFileName) *lplenFileName = 0;
    if (lpfSourceAvailable) *lpfSourceAvailable = !pItem->m_bLinkUnavail;

    IOleObject* lpObject = pItem->m_lpObject;
    IOleLink* lpOleLink = nullptr;
    if (lpObject == nullptr ||
        lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&lpOleLink)) != S_OK)
        lpOleLink = nullptr;
    if (lpOleLink == nullptr)
        return E_UNEXPECTED;   // OpenMFC guard; retail dereferences NULL

    IMoniker* lpMoniker = nullptr;
    if (lpOleLink->GetSourceMoniker(&lpMoniker) == S_OK && lpMoniker != nullptr) {
        if (lplenFileName) {
            IMoniker* lpFirst = nullptr;
            DWORD dwMksys = 0;
            if (lpMoniker->IsSystemMoniker(&dwMksys) == S_OK && dwMksys == MKSYS_GENERICCOMPOSITE) {
                IEnumMoniker* lpEnum = nullptr;
                if (lpMoniker->Enum(TRUE, &lpEnum) == S_OK) {
                    lpFirst = nullptr;
                    lpEnum->Next(1, &lpFirst, nullptr);
                    if (lpEnum) lpEnum->Release();
                }
            } else {
                lpMoniker->AddRef();
                lpFirst = lpMoniker;
            }
            unsigned long n = 0;
            if (lpFirst != nullptr) {
                if (lpFirst->IsSystemMoniker(&dwMksys) == S_OK && dwMksys == MKSYS_FILEMONIKER) {
                    IBindCtx* lpbc = nullptr;
                    if (CreateBindCtx(0, &lpbc) == S_OK) {
                        LPOLESTR name = nullptr;
                        if (lpFirst->GetDisplayName(lpbc, nullptr, &name) == S_OK && name) {
                            n = static_cast<unsigned long>(wcslen(name));
                            CoTaskMemFree(name);
                        }
                        if (lpbc) lpbc->Release();
                    }
                }
                lpFirst->Release();
            }
            *lplenFileName = n;
        }
        lpMoniker->Release();
    }

    if (lplpszFullLinkType) {
        LPOLESTR type = nullptr;
        lpObject->GetUserType(USERCLASSTYPE_FULL, &type);
        *lplpszFullLinkType = type;
        if (type == nullptr) {
            wchar_t sz[0x100]{};
            impl__AfxLoadString__YAHIPEA_WI_Z(0xf095, sz, 0x100);
            *lplpszFullLinkType = AllocTaskOleString(sz);
        }
    }
    if (lplpszShortLinkType) {
        LPOLESTR type = nullptr;
        lpObject->GetUserType(USERCLASSTYPE_SHORT, &type);
        *lplpszShortLinkType = type;
        if (type == nullptr) {
            wchar_t sz[0x100]{};
            impl__AfxLoadString__YAHIPEA_WI_Z(0xf095, sz, 0x100);
            *lplpszShortLinkType = AllocTaskOleString(sz);
        }
    }

    LPOLESTR display = nullptr;
    const HRESULT sc = lpOleLink->GetSourceDisplayName(&display);
    *lplpszDisplayName = display;
    lpOleLink->Release();
    if (sc != S_OK)
        return sc;
    if (lpfIsSelected)
        *lpfIsSelected = (Self(pThis)->m_pSelectedItem == pItem) ? TRUE : FALSE;
    return S_OK;
}

// Symbol: ?GetLinkUpdateOptions@COleUILinkInfo@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetLinkUpdateOptions_COleUILinkInfo__UEAAJKPEAK_Z(
    void* pThis, unsigned long dwLink, unsigned long* lpdwUpdateOpt) {
    if (!lpdwUpdateOpt) return E_POINTER;
    return LinkOperation([&]() -> HRESULT {
        auto* item = LinkItem(pThis, dwLink);
        if (!item) return E_UNEXPECTED;
        *lpdwUpdateOpt = item->m_retailTail.m_nItemType == kOT_LINK
            ? impl__GetLinkUpdateOptions_COleClientItem__QEAA_AW4tagOLEUPDATE__XZ(item) : OLEUPDATE_ALWAYS;
        return S_OK;
    });
}

// Symbol: ?GetNextLink@COleUILinkInfo@@UEAAKK@Z
extern "C" unsigned long MS_ABI impl__GetNextLink_COleUILinkInfo__UEAAKK_Z(void* pThis, unsigned long dwLink) {
    auto* self = Self(pThis);
    if (!self || !self->m_pDocument) return 0;
    POSITION pos = reinterpret_cast<POSITION>(self->m_pDocument->GetStartPosition());
    DWORD index = 0;
    while (pos) {
        auto* item = self->m_pDocument->GetNextClientItem(pos);
        if (!item) break;
        if (++index <= dwLink) continue;
        const DWORD type = item->m_retailTail.m_nItemType;
        if ((self->m_bUpdateLinks && type == kOT_LINK) ||
            (self->m_bUpdateEmbeddings && type == kOT_EMBEDDED)) return index;
    }
    return 0;
}

// Symbol: ?OpenLinkSource@COleUILinkInfo@@UEAAJK@Z
extern "C" long MS_ABI impl__OpenLinkSource_COleUILinkInfo__UEAAJK_Z(void* pThis, unsigned long dwLink) {
    return LinkOperation([&]() -> HRESULT {
        auto* item = LinkItem(pThis, dwLink);
        if (!item) return E_UNEXPECTED;
        item->DoVerb(OLEIVERB_SHOW, nullptr, nullptr);
        return S_OK;
    });
}

// Symbol: ?QueryInterface@COleUILinkInfo@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__QueryInterface_COleUILinkInfo__UEAAJAEBU_GUID__PEAPEAX_Z(
    void* pThis, const GUID* riid, void** ppvObject) {
    (void)pThis;
    (void)riid;
    (void)ppvObject;
    return E_NOTIMPL;
}

// COleUILinkInfo::Release -- vftable slot 2 is RVA 0x71e0 (mfc140u), the same
// folded `xor %eax,%eax; ret` as AddRef.
// Symbol: ?Release@COleUILinkInfo@@UEAAKXZ
extern "C" unsigned long MS_ABI impl__Release_COleUILinkInfo__UEAAKXZ(void* pThis) {
    (void)pThis;
    return 0;
}

// Symbol: ?SetLinkSource@COleUILinkInfo@@UEAAJKPEA_WKPEAKH@Z
extern "C" long MS_ABI impl__SetLinkSource_COleUILinkInfo__UEAAJKPEA_WKPEAKH_Z(
    void* pThis, unsigned long dwLink, wchar_t* lpszDisplayName, unsigned long lenFileName,
    unsigned long* pchEaten, int fValidateSource) {
    if (lenFileName >= MAX_PATH) return E_INVALIDARG;
    if (!lpszDisplayName || !pchEaten) return E_POINTER;
    return LinkOperation([&]() -> HRESULT {
        auto* item = LinkItem(pThis, dwLink);
        if (!item) return E_UNEXPECTED;
        return SetSource(item, lpszDisplayName, lenFileName, *pchEaten, fValidateSource);
    });
}

// Symbol: ?SetLinkUpdateOptions@COleUILinkInfo@@UEAAJKK@Z
extern "C" long MS_ABI impl__SetLinkUpdateOptions_COleUILinkInfo__UEAAJKK_Z(
    void* pThis, unsigned long dwLink, unsigned long dwUpdateOpt) {
    return LinkOperation([&]() -> HRESULT {
        auto* item = LinkItem(pThis, dwLink);
        if (!item) return E_UNEXPECTED;
        impl__SetLinkUpdateOptions_COleClientItem__QEAAXW4tagOLEUPDATE___Z(item, static_cast<int>(dwUpdateOpt));
        return S_OK;
    });
}
