// COleClientItem — OpenMFC implementation.
// Sources: global_ole-1_impl.cpp, global_ole-2_impl.cpp, ole_olectors_exports.cpp, olecore.cpp
// Unless explicitly tagged (mfc140u), numeric retail RVA/VA citations below
// refer to mfc140.dll (ANSI twin). The bodies and member offsets transfer, but
// the addresses do not; do not treat an ANSI address as an mfc140u address.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleStorage.h"
#include "detail/OlePrintDevice.h"
#include <shlwapi.h>
#include "detail/OleClientCreation.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include <memory>
#include <new>
#include <utility>

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// (mangled: ?AfxMessageBox@@YAHIII@Z)
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT nIDPrompt, UINT nType,
                                                    UINT nIDHelp);

// ---- forward declarations for impl_ functions defined later in this file ----
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& /*ar*/);
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& /*ar*/);
extern "C" void MS_ABI impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(
        COleClientItem* item, CArchive& ar);

extern "C" int MS_ABI impl__FinishCreate_COleClientItem__MEAAHJ_Z(
        COleClientItem* pThis, long hr);
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem*);
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium);
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
        COleClientItem* pThis, COleDataSource* pDataSource);
extern "C" void MS_ABI impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
        tagPOINT* lpOffset, tagSIZE* lpSize);
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
        const COleClientItem* pThis, GUID* pClassID);
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(
        GUID& clsid);
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ();
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(
        COleClientItem* pThis, CRect& rClipRect);
extern "C" void MS_ABI impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        COleClientItem* pThis, OLE_NOTIFICATION nCode, unsigned long dwParam);
extern "C" CSplitterWnd* MS_ABI impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(
        const CWnd* pWnd, int bAnyState);
extern "C" int MS_ABI impl__DoScrollBy_CSplitterWnd__UEAAHPEAVCView__VCSize__H_Z(
        CSplitterWnd* pThis, CView* pView, long long sizeExtent, int bDoScroll);
extern "C" int MS_ABI impl__OnScrollBy_CView__UEAAHVCSize__H_Z(
        CView* pThis, long long sizeExtent, int bDoScroll);
extern "C" void MS_ABI impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(
        COleClientItem* pThis);
extern "C" void MS_ABI impl__OnDiscardUndoState_COleClientItem__MEAAXXZ(
        COleClientItem* pThis);
extern "C" int MS_ABI impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z(
        COleClientItem* pThis, const CRect* pRect);

namespace {
void EnsureItemNumber(COleClientItem* item) {
    auto* state = GetClientItemState(item, true);
    if (state && state->itemNumber == 0)
        state->itemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
}

void ReleaseFrameHook(COleFrameHook*& holder) {
    auto* hook = std::exchange(holder, nullptr);
    if (!hook) return;
    hook->m_pActiveItem = nullptr;
    hook->m_retailTail.m_xOleInPlaceFrame.SetActiveObject(nullptr, nullptr);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(hook);
}

void FormatClientItemName(wchar_t* buffer, unsigned int cchBuffer, DWORD itemNumber) {
    if (!buffer || cchBuffer == 0) return;

    static const wchar_t prefix[] = L"Embedding ";
    unsigned int written = 0;
    while (prefix[written] != L'\0' && written + 1 < cchBuffer) {
        buffer[written] = prefix[written];
        ++written;
    }

    wchar_t digits[10];
    unsigned int digitCount = 0;
    do {
        digits[digitCount++] = static_cast<wchar_t>(L'0' + itemNumber % 10);
        itemNumber /= 10;
    } while (itemNumber != 0 && digitCount < sizeof(digits) / sizeof(digits[0]));
    while (digitCount != 0 && written + 1 < cchBuffer) {
        buffer[written++] = digits[--digitCount];
    }
    buffer[written] = L'\0';
}
}

extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(COleClientItem*);
extern "C" void MS_ABI impl__GetItemStorage_COleClientItem__UEAAXXZ(COleClientItem*);
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
    COleClientItem*, POINT*, SIZE*, STGMEDIUM*);
extern "C" int MS_ABI impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(COleClientItem*, STGMEDIUM*);

namespace {
using namespace openmfc::detail::storage;

IOleClientSite* StorageSite(COleClientItem* item) {
    if (item->IsKindOf(CRichEditCntrItem::GetThisClass()))
        return static_cast<CRichEditCntrItem*>(item)->CRichEditCntrItem::GetClientSite();
    return &item->m_retailTail.m_xOleClientSite;
}

void CheckStorage(HRESULT result) {
    if (FAILED(result)) AfxThrowOleException(result);
}

void SetStorage(COleClientItem* item, IStorage* storage, ILockBytes* backing) {
    if (auto* previous = std::exchange(item->m_lpStorage, storage)) previous->Release();
    if (auto* bytes = std::exchange(item->m_lpLockBytes, backing)) bytes->Release();
}

HRESULT CreateSubstorage(COleClientItem* item, IStorage** storage) {
    auto* doc = item->GetDocument();
    if (!doc) return E_UNEXPECTED;
    if (!doc->m_lpRootStg) {
        HRESULT hr = ::StgCreateDocfile(nullptr, STGM_DELETEONRELEASE | STGM_CREATE | STGM_SHARE_EXCLUSIVE |
                                        STGM_READWRITE, 0, &doc->m_lpRootStg);
        if (FAILED(hr)) return hr;
    }
    WCHAR name[32];
    FormatClientItemName(name, _countof(name), item->m_dwItemNumber);
    return doc->m_lpRootStg->CreateStorage(name, STGM_TRANSACTED | STGM_CREATE | STGM_SHARE_EXCLUSIVE |
                                          STGM_READWRITE, 0, 0, storage);
}

// Save to the object's current storage or to a separate destination. During
// compound Save As the document calls SaveCompleted only after committing.
HRESULT SaveObject(COleClientItem* item, IStorage* dest, bool deferCompletion) {
    if (!dest) return STG_E_INVALIDPOINTER;
    auto persist = Query<IPersistStorage>(item->m_lpObject);
    const bool same = dest == item->m_lpStorage;
    HRESULT hr = S_OK;
    if (persist) {
        hr = ::OleSave(persist.get(), dest, same);
        if (FAILED(hr)) return hr;
    } else if (!same && item->m_lpStorage) {
        hr = item->m_lpStorage->CopyTo(0, nullptr, nullptr, dest);
        if (FAILED(hr)) return hr;
    } else if (!item->m_lpStorage) return E_NOINTERFACE;
    hr = dest->Commit(STGC_DEFAULT);
    if (persist) {
        if (SUCCEEDED(hr) && deferCompletion) item->m_bNeedCommit = TRUE;
        else {
            const HRESULT completed = persist->SaveCompleted(nullptr);
            if (SUCCEEDED(hr)) hr = completed;
        }
    }
    return hr;
}

HRESULT LoadObject(COleClientItem* item, IStorage* storage, ILockBytes* bytes) {
    IOleObject* object = nullptr;
    HRESULT result = ::OleLoad(storage, IID_IOleObject, StorageSite(item), reinterpret_cast<void**>(&object));
    if (FAILED(result)) return result;
    if (!object) return E_NOINTERFACE;
    item->COleClientItem::Release(OLECLOSE_NOSAVE);
    item->m_lpObject = object;
    storage->AddRef();
    if (bytes) bytes->AddRef();
    SetStorage(item, storage, bytes);
    return S_OK;
}

void WriteStorageBytes(CArchive& ar, ILockBytes* bytes) {
    STATSTG stat{};
    CheckStorage(bytes->Stat(&stat, STATFLAG_NONAME));
    if (stat.cbSize.HighPart) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    DWORD length = stat.cbSize.LowPart;
    ar.Write(&length, sizeof(length));
    BYTE chunk[16384];
    for (DWORD pos = 0; pos < length;) {
        const ULONG count = (std::min)(length - pos, static_cast<DWORD>(sizeof(chunk)));
        ULARGE_INTEGER offset{};
        offset.LowPart = pos;
        ULONG got = 0;
        CheckStorage(bytes->ReadAt(offset, chunk, count, &got));
        if (got != count) AfxThrowOleException(STG_E_READFAULT);
        ar.Write(chunk, got);
        pos += got;
    }
}

void ReadStorageBytes(CArchive& ar, ILockBytes* bytes) {
    DWORD length = 0;
    if (ar.Read(&length, sizeof(length)) != sizeof(length))
        AfxThrowArchiveException(CArchiveException::endOfFile, nullptr);
    BYTE chunk[16384];
    for (DWORD pos = 0; pos < length;) {
        const ULONG count = (std::min)(length - pos, static_cast<DWORD>(sizeof(chunk)));
        if (ar.Read(chunk, count) != count) AfxThrowArchiveException(CArchiveException::endOfFile, nullptr);
        ULARGE_INTEGER offset{};
        offset.LowPart = pos;
        ULONG written = 0;
        CheckStorage(bytes->WriteAt(offset, chunk, count, &written));
        if (written != count) AfxThrowOleException(STG_E_WRITEFAULT);
        pos += written;
    }
}

template<class Create>
BOOL CreateOleObject(COleClientItem* item, OLERENDER render, CLIPFORMAT cf, FORMATETC* supplied, Create create) {
    item->COleClientItem::Close(OLECLOSE_NOSAVE);
    EnsureItemNumber(item);
    impl__GetItemStorage_COleClientItem__UEAAXXZ(item);
    FORMATETC format{};
    if (!supplied && cf && render == OLERENDER_FORMAT) {
        format = MakeFormatEtc(cf, nullptr);
        supplied = &format;
    }
    auto* site = StorageSite(item);
    HRESULT result = create(supplied, site, item->m_lpStorage, reinterpret_cast<void**>(&item->m_lpObject));
    return impl__FinishCreate_COleClientItem__MEAAHJ_Z(item, result);
}

BOOL CreateFromSource(COleClientItem* item, COleDataObject* source, OLERENDER render,
                      CLIPFORMAT cf, FORMATETC* format, bool link, bool picture) {
    if (!item || !source) return FALSE;
    Owner<IDataObject> data(source->GetIDataObject(TRUE));
    if (!data) return FALSE;
    return CreateOleObject(item, render, cf, format,
        [&](FORMATETC* fmt, IOleClientSite* site, IStorage* storage, void** object) {
            if (link) return ::OleCreateLinkFromData(data.get(), IID_IOleObject, render, fmt, site, storage, object);
            if (picture) return ::OleCreateStaticFromData(data.get(), IID_IOleObject, render, fmt, site, storage, object);
            return ::OleCreateFromData(data.get(), IID_IOleObject, render, fmt, site, storage, object);
        });
}
}

// Symbol: ?CreateFromFile@COleClientItem@@QEAAHPEB_WAEBU_GUID@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, const GUID& clsid,
        OLERENDER render, unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    if (!pThis || !lpszFileName || !*lpszFileName) return FALSE;
    return CreateOleObject(pThis, render, cfFormat, lpFormatEtc,
        [&](FORMATETC* format, IOleClientSite* site, IStorage* storage, void** object) {
            return ::OleCreateFromFile(clsid, lpszFileName, IID_IOleObject, render, format, site, storage, object);
        });
}
// Symbol: ?CreateLinkFromFile@COleClientItem@@QEAAHPEB_WW4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    if (!pThis || !lpszFileName || !*lpszFileName) return FALSE;
    return CreateOleObject(pThis, render, cfFormat, lpFormatEtc,
        [&](FORMATETC* format, IOleClientSite* site, IStorage* storage, void** object) {
            return ::OleCreateLinkToFile(lpszFileName, IID_IOleObject, render, format, site, storage, object);
        });
}
// Symbol: ?CreateLinkFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateFromSource(pThis, pDataObject, render, cfFormat, lpFormatEtc, true, false);
}
// Symbol: ?CreateStaticFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateFromSource(pThis, pDataObject, render, cfFormat, lpFormatEtc, false, true);
}
// Symbol: ?CreateCloneFrom@COleClientItem@@QEAAHPEBV1@@Z
extern "C" int MS_ABI impl__CreateCloneFrom_COleClientItem__QEAAHPEBV1__Z(
        COleClientItem* pThis, const COleClientItem* pSrcItem) {
    if (!pThis || !pSrcItem || pSrcItem == pThis || !pSrcItem->m_lpObject) return FALSE;
    pThis->COleClientItem::Close(OLECLOSE_NOSAVE);
    EnsureItemNumber(pThis);
    impl__GetItemStorage_COleClientItem__UEAAXXZ(pThis);
    auto hr = SaveObject(const_cast<COleClientItem*>(pSrcItem), pThis->m_lpStorage, false);
    if (SUCCEEDED(hr)) {
        hr = ::OleLoad(pThis->m_lpStorage, IID_IOleObject, StorageSite(pThis),
                       reinterpret_cast<void**>(&pThis->m_lpObject));
    }
    pThis->m_nDrawAspect = pSrcItem->m_nDrawAspect;
    return impl__FinishCreate_COleClientItem__MEAAHJ_Z(pThis, hr);
}
// Symbol: ?FinishCreate@COleClientItem@@MEAAHJ@Z
extern "C" int MS_ABI impl__FinishCreate_COleClientItem__MEAAHJ_Z(
        COleClientItem* pThis, long hr) {
    if (!pThis) return FALSE;
    pThis->m_scLast = hr;
    if (FAILED(hr) || !pThis->m_lpObject) {
        pThis->COleClientItem::Release(OLECLOSE_NOSAVE);
        pThis->m_retailTail.m_nItemState = OLE_EMPTY;
        return FALSE;
    }
    if (!pThis->m_lpViewObject) {
        pThis->m_lpObject->QueryInterface(IID_PPV_ARGS(&pThis->m_lpViewObject));
    }
    if (pThis->m_lpViewObject)
        pThis->m_lpViewObject->SetAdvise(pThis->m_nDrawAspect, 0, &pThis->m_retailTail.m_xAdviseSink);
    if (!pThis->AuxiliaryState().link)
        pThis->m_lpObject->QueryInterface(IID_PPV_ARGS(&pThis->AuxiliaryState().link));
    impl__UpdateItemType_COleClientItem__QEAAXXZ(pThis);
    if (!pThis->m_dwConnection)
        pThis->m_lpObject->Advise(&pThis->m_retailTail.m_xAdviseSink, &pThis->m_dwConnection);
    ::OleSetContainedObject(pThis->m_lpObject, TRUE);
    pThis->m_retailTail.m_nItemState = OLE_LOADED;
    return TRUE;
}
// Symbol: ?Activate@COleClientItem@@QEAAXJPEAVCView@@PEAUtagMSG@@@Z
// Retail 3-argument activation.  Performs DoVerb on the object using the
// item position from OnGetItemPosition and the view's window as parent.
extern "C" void MS_ABI impl__Activate_COleClientItem__QEAAXJPEAVCView__PEAUtagMSG___Z(
        COleClientItem* pThis, long nVerb, CView* pView, tagMSG* lpMsg) {
    if (!pThis || !pThis->m_lpObject) return;
    pThis->DoVerb(nVerb, pView, lpMsg);
}
// Symbol: ?ActivateAs@COleClientItem@@UEAAHPEB_WAEBU_GUID@@1@Z
// TODO(clean-room): transcribed partially.  Retail re-registers the object's
// class in the registry (OleReg* / registry rewrites) and closes/recreates
// the object.  Conservative: fail.
extern "C" int MS_ABI impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z(
        COleClientItem* pThis, const wchar_t* lpszUserType,
        const GUID& clsidOld, const GUID& clsidNew) {
    (void)lpszUserType; (void)clsidOld; (void)clsidNew;
    if (!pThis) return FALSE;
    // TODO(clean-room): fully implement registry conversion.
    return FALSE;
}
// Symbol: ?DeactivateUI@COleClientItem@@QEAAXXZ
// TODO(clean-room): transcribed partially.  Retail deactivates the in-place
// UI frame/doc-frame without fully deactivating the object; OpenMFC keeps
// only the basic in-place object.
extern "C" void MS_ABI impl__DeactivateUI_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    if (pThis->AuxiliaryState().inPlaceObject) {
        pThis->AuxiliaryState().inPlaceObject->InPlaceDeactivate();
    }
    pThis->AuxiliaryState().inPlaceActive = FALSE;
}
// Symbol: ?CheckGeneral@COleClientItem@@MEAAXJ@Z
// Retail stores the OLE notification code as the item status and throws an
// OLE exception when the code is negative.
extern "C" void MS_ABI impl__CheckGeneral_COleClientItem__MEAAXJ_Z(
        COleClientItem* pThis, long nCode) {
    if (!pThis) return;
    pThis->m_scLast = nCode;
    if (nCode < 0) {
        AfxThrowOleException(nCode);
    }
}
// Symbol: ?CanPaste@COleClientItem@@SAHXZ
// Retail checks the MFC-registered clipboard formats.  We register the same
// well-known format names and ask the clipboard for each.
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ() {
    static const CLIPFORMAT cfEmbeddedObject =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Embedded Object");
    static const CLIPFORMAT cfLinkSource =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source");
    static const CLIPFORMAT cfObjectDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Object Descriptor");
    static const CLIPFORMAT cfLinkSourceDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source Descriptor");
    static const CLIPFORMAT cfFileName =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileName");
    static const CLIPFORMAT cfFileNameW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileNameW");
    static const CLIPFORMAT cfRichTextFormat =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Rich Text Format");
    static const CLIPFORMAT cfRichTextFormatW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Rich Text FormatW");

    return ::IsClipboardFormatAvailable(cfEmbeddedObject) ||
           ::IsClipboardFormatAvailable(cfLinkSource) ||
           ::IsClipboardFormatAvailable(cfObjectDescriptor) ||
           ::IsClipboardFormatAvailable(cfLinkSourceDescriptor) ||
           ::IsClipboardFormatAvailable(cfFileName) ||
           ::IsClipboardFormatAvailable(cfFileNameW) ||
           ::IsClipboardFormatAvailable(cfRichTextFormat) ||
           ::IsClipboardFormatAvailable(cfRichTextFormatW);
}
// Symbol: ?CanPasteLink@COleClientItem@@SAHXZ
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ() {
    static const CLIPFORMAT cfLinkSource =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source");
    static const CLIPFORMAT cfLinkSourceDescriptor =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"Link Source Descriptor");
    static const CLIPFORMAT cfFileName =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileName");
    static const CLIPFORMAT cfFileNameW =
        (CLIPFORMAT)::RegisterClipboardFormatW(L"FileNameW");

    return ::IsClipboardFormatAvailable(cfLinkSource) ||
           ::IsClipboardFormatAvailable(cfLinkSourceDescriptor) ||
           ::IsClipboardFormatAvailable(cfFileName) ||
           ::IsClipboardFormatAvailable(cfFileNameW);
}
// Symbol: ?CanCreateFromData@COleClientItem@@SAHPEBVCOleDataObject@@@Z
extern "C" int MS_ABI impl__CanCreateFromData_COleClientItem__SAHPEBVCOleDataObject___Z(
        const COleDataObject* pDataObject) {
    if (!pDataObject) return FALSE;
    if (pDataObject->m_bClipboard) return impl__CanPaste_COleClientItem__SAHXZ();
    auto* data = pDataObject->m_lpDataObject;
    if (!data) return FALSE;
    HRESULT hr = ::OleQueryCreateFromData(data);
    return hr == S_OK || hr == OLE_S_STATIC;
}
// Symbol: ?CanCreateLinkFromData@COleClientItem@@SAHPEBVCOleDataObject@@@Z
extern "C" int MS_ABI impl__CanCreateLinkFromData_COleClientItem__SAHPEBVCOleDataObject___Z(
        const COleDataObject* pDataObject) {
    if (!pDataObject) return FALSE;
    if (pDataObject->m_bClipboard) return impl__CanPasteLink_COleClientItem__SAHXZ();
    return pDataObject->m_lpDataObject && ::OleQueryLinkFromData(pDataObject->m_lpDataObject) == S_OK;
}
// Symbol: ?GetClipboardData@COleClientItem@@QEAAXPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
extern "C" void MS_ABI impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, COleDataSource* pDataSource, int bIncludeLink,
        tagPOINT* lpOffset, tagSIZE* lpSize) {
    if (!pThis || !pDataSource) return;
    STGMEDIUM medium{};
    auto cache = [&](LPCWSTR name) {
        if (medium.tymed == TYMED_NULL) return;
        try {
            auto format = static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name));
            pDataSource->CacheData(format, &medium, nullptr);
        } catch (...) {
            ::ReleaseStgMedium(&medium);
            throw;
        }
        medium = {};
    };
    impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(pThis, &medium);
    cache(L"Embedded Object");
    impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        pThis, lpOffset, lpSize, &medium);
    cache(L"Object Descriptor");
    impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(pThis, pDataSource);
    if (bIncludeLink &&
        impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(pThis, &medium)) {
        cache(L"Link Source");
        impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
            pThis, lpOffset, lpSize, &medium);
        cache(L"Link Source Descriptor");
    }
}
// Symbol: ?AddCachedData@COleClientItem@@IEAAXPEAVCOleDataSource@@@Z
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
        COleClientItem* item, COleDataSource* source) {
    if (!item || !source) return;
    auto cache = Query<IOleCache>(item->m_lpObject);
    auto data = Query<IDataObject>(item->m_lpObject);
    if (!cache || !data) return;
    IEnumSTATDATA* entries = nullptr;
    if (cache->EnumCache(&entries) != S_OK || !entries) return;
    Owner<IEnumSTATDATA> enumerator(entries);
    STATDATA entry{};
    while (enumerator->Next(1, &entry, nullptr) == S_OK) {
        Owner<IAdviseSink> sink(entry.pAdvSink);
        TargetDevice target(entry.formatetc.ptd);
        STGMEDIUM medium{};
        if (data->GetData(&entry.formatetc, &medium) != S_OK) continue;
        // A medium that belongs to the source object may become invalid
        // after the client item is destroyed. Only cache independent data.
        if (medium.pUnkForRelease) {
            ::ReleaseStgMedium(&medium);
            continue;
        }
        try {
            source->CacheData(entry.formatetc.cfFormat, &medium, &entry.formatetc);
            target.release();
        } catch (...) {
            ::ReleaseStgMedium(&medium);
            throw;
        }
    }
}
// Symbol: ?GetEmbeddedItemData@COleClientItem@@IEAAXPEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!lpMedium) return;
    *lpMedium = {};
    if (!pThis || (!pThis->m_lpObject && !pThis->m_lpStorage)) return;
    ILockBytes* bytes = nullptr;
    IStorage* target = nullptr;
    CheckStorage(CreateMemoryStorage(&bytes, &target));
    Owner<ILockBytes> backing(bytes);
    Owner<IStorage> storage(target);
    CheckStorage(SaveObject(pThis, storage.get(), false));
    lpMedium->tymed = TYMED_ISTORAGE;
    lpMedium->pstg = storage.release();
}
// Symbol: ?DoDragDrop@COleClientItem@@QEAAKPEBUtagRECT@@VCPoint@@HK0@Z
// Starts a drag/drop using this item's data source and returns its drop
// effect. Deviation: the by-value CPoint (an 8-byte MS_ABI register argument),
// key state, and final DWORD are ignored; only the effect and rectangle are
// forwarded to COleDataSource::DoDragDrop.
extern "C" unsigned long MS_ABI impl__DoDragDrop_COleClientItem__QEAAKPEBUtagRECT__VCPoint__HK0_Z(
        COleClientItem* pThis, const tagRECT* lpRect, long long pt,
        int dwKeyState, unsigned long dwEffect, unsigned long dwUnused) {
    (void)pt; (void)dwKeyState; (void)dwUnused;
    if (!pThis || !pThis->m_lpObject) return (unsigned long)DROPEFFECT_NONE;

    COleDataSource* pDataSource = new COleDataSource();
    if (!pDataSource) return (unsigned long)DROPEFFECT_NONE;
    impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, pDataSource, TRUE, nullptr, nullptr);
    DROPEFFECT dropEffect = pDataSource->DoDragDrop((DWORD)dwEffect, lpRect, nullptr);
    delete pDataSource;
    return (unsigned long)dropEffect;
}
// Symbol: ?GetClassID@COleClientItem@@QEBAXPEAU_GUID@@@Z
// Retail delegates to IOleObject::GetUserClassID and falls back to
// CLSID_NULL on failure (or when no object is present).
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
        const COleClientItem* pThis, GUID* pClassID) {
    if (!pClassID) return;
    memset(pClassID, 0, sizeof(GUID));
    if (!pThis || !pThis->m_lpObject) return;
    if (FAILED(pThis->m_lpObject->GetUserClassID(pClassID))) {
        memset(pClassID, 0, sizeof(GUID));
    }
}
// Symbol: ?GetCachedExtent@COleClientItem@@QEAAHPEAUtagSIZE@@W4tagDVASPECT@@@Z
// Retail uses IViewObject2::GetExtent on its cached view for the default
// aspect. The cached IViewObject2 pointer is represented in ClientItemState,
// but this approximation still calls IOleObject::GetExtent directly, which is
// not identical.
extern "C" int MS_ABI impl__GetCachedExtent_COleClientItem__QEAAHPEAUtagSIZE__W4tagDVASPECT___Z(
        COleClientItem* pThis, tagSIZE* lpSize, DVASPECT nDrawAspect) {
    if (!pThis || !lpSize) return FALSE;
    DVASPECT aspect = nDrawAspect;
    if (aspect == (DVASPECT)-1) {
        aspect = (DVASPECT)pThis->m_nDrawAspect;
    }
    if (!pThis->m_lpObject) return FALSE;

    SIZEL size = {0, 0};
    HRESULT hr = pThis->m_lpObject->GetExtent((DWORD)aspect, &size);
    if (FAILED(hr)) return FALSE;
    lpSize->cx = (LONG)size.cx;
    lpSize->cy = (LONG)size.cy;
    return TRUE;
}
// Symbol: ?GetClientSite@COleClientItem@@MEAAPEAUIOleClientSite@@XZ
extern "C" IOleClientSite* MS_ABI impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(
        COleClientItem* item) {
    return item ? &item->m_retailTail.m_xOleClientSite : nullptr;
}
IOleClientSite* COleClientItem::GetClientSite() {
    return impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(this);
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@QEBAPEAUHICON__@@XZ
// Delegates to the static registry lookup using this item's class id.
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__QEBAPEAUHICON____XZ(
        const COleClientItem* pThis) {
    if (!pThis) return nullptr;
    GUID clsid;
    memset(&clsid, 0, sizeof(clsid));
    impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(pThis, &clsid);
    return impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(clsid);
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@SAPEAUHICON__@@AEAU_GUID@@@Z
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(
        GUID& clsid) {
    WCHAR id[40], key[80];
    if (!::StringFromGUID2(clsid, id, _countof(id))) return nullptr;
    if (swprintf_s(key, L"CLSID\\%s\\DefaultIcon", id) < 0) return nullptr;
    WCHAR location[MAX_PATH]{};
    DWORD bytes = sizeof(location);
    if (::RegGetValueW(HKEY_CLASSES_ROOT, key, nullptr, RRF_RT_REG_SZ,
                       nullptr, location, &bytes) != ERROR_SUCCESS || !location[0])
        return nullptr;
    const int index = ::PathParseIconLocationW(location);
    HICON icon = nullptr;
    return ::ExtractIconExW(location, index, &icon, nullptr, 1) == 1 ? icon : nullptr;
}
// Symbol: ?GetInPlaceWindow@COleClientItem@@QEAAPEAVCWnd@@XZ
// Retail mfc140u 0x2492a0 returns the live server HWND while the item is UI active.
extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(
        COleClientItem* item) {
    auto* hook = item ? item->m_retailTail.m_pInPlaceFrame : nullptr;
    if (!hook || !hook->m_lpActiveObject) return nullptr;
    HWND window = item->m_retailTail.m_hWndServer;
    if (!::IsWindow(window) && hook->m_lpActiveObject->GetWindow(&window) != S_OK)
        return nullptr;
    return ::IsWindow(window) ? CWnd::FromHandle(window) : nullptr;
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_W@Z
// Retail reads the item number at +0x58 and sends it with "Embedding %lu" to
// the common formatter (entries RVA 0x244770 and 0x244790 (mfc140u)). The
// offset-colliding number is kept in ClientItemState; the no-length overload
// uses retail's fixed 0x15-character capacity. The local formatter emits the
// same text with bounded, null-terminated output.
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer) {
    if (!pThis || !lpszBuffer) return;
    const ClientItemState* state = FindClientItemState(pThis);
    FormatClientItemName(lpszBuffer, 0x15, state ? state->itemNumber : 0);
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_WI@Z
// The sized retail overload passes nMaxLen to the same formatter.
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer, unsigned int nMaxLen) {
    if (!pThis || !lpszBuffer || nMaxLen == 0) return;
    const ClientItemState* state = FindClientItemState(pThis);
    FormatClientItemName(lpszBuffer, nMaxLen, state ? state->itemNumber : 0);
}
// Symbol: ?CommitItem@COleClientItem@@UEAAXH@Z
extern "C" void MS_ABI impl__CommitItem_COleClientItem__UEAAXH_Z(
        COleClientItem* pThis, int bSuccess) {
    if (!pThis) return;
    Owner<IStorage> pending(std::exchange(pThis->m_lpNewStorage, nullptr));
    if (!pThis->m_bNeedCommit) return;
    pThis->m_bNeedCommit = FALSE;
    auto persist = Query<IPersistStorage>(pThis->m_lpObject);
    auto* doc = pThis->GetDocument();
    const bool replace = bSuccess && pending && (!doc || doc->m_bRemember);
    if (persist) CheckStorage(persist->SaveCompleted(replace ? pending.get() : nullptr));
    if (replace) SetStorage(pThis, pending.release(), nullptr);
    if (!bSuccess && pThis->m_lpStorage) pThis->m_lpStorage->Revert();
}
// Symbol: ?GetItemStorage@COleClientItem@@UEAAXXZ
extern "C" void MS_ABI impl__GetItemStorage_COleClientItem__UEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile)
        impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(pThis);
    else impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(pThis);
}
// Symbol: ?Delete@COleClientItem@@QEAAXH@Z
// Removes the item from its container document, releases the OLE object
// references and optionally destroys the item itself.
extern "C" void MS_ABI impl__Delete_COleClientItem__QEAAXH_Z(
        COleClientItem* pThis, int bAutoDelete) {
    if (!pThis) return;

    if (pThis->GetDocument()) {
        pThis->GetDocument()->RemoveItem(pThis);
    }
    pThis->m_pDocument = nullptr;

    if (pThis->AuxiliaryState().link) {
        pThis->AuxiliaryState().link->Release();
        pThis->AuxiliaryState().link = nullptr;
    }
    if (pThis->AuxiliaryState().inPlaceObject) {
        pThis->AuxiliaryState().inPlaceObject->Release();
        pThis->AuxiliaryState().inPlaceObject = nullptr;
    }
    if (pThis->m_lpObject) {
        pThis->m_lpObject->Release();
        pThis->m_lpObject = nullptr;
    }
    pThis->m_retailTail.m_nItemState = OLE_EMPTY;
    pThis->AuxiliaryState().inPlaceActive = FALSE;

    if (bAutoDelete) {
        delete pThis;
    }
}
// Symbol: ?FreezeLink@COleClientItem@@UEAAHXZ
// TODO(clean-room): transcribed partially.  Retail converts a linked item
// into a static (embedded) item by cloning the link data; OpenMFC defers.
extern "C" int MS_ABI impl__FreezeLink_COleClientItem__UEAAHXZ(
        COleClientItem* pThis) {
    if (!pThis) return FALSE;
    // TODO(clean-room): convert link -> static via OleCreateStaticFromData.
    return FALSE;
}
// COleClientItem::ReportError(int) const — retail (0x26c4c0). Maps the given
// HRESULT to a prompt resource and shows it with a message box; returns
// TRUE when a prompt was shown, FALSE otherwise.
//   E_NOTIMPL(0x80004001) / E_NOINTERFACE(0x80004002) / E_FAIL(0x80004005)
//     -> AFX_IDP_OLE_INIT_FAILED (0xF181)
//   OLE_E_STATIC(0x8004000B) -> AFX_IDP_OLE_CANT_INSERT (0xF180)
//   E_OUTOFMEMORY(0x8007000E) -> AFX_IDP_E_OUTOFMEMORY (0xF10A)
// The message box uses nType = MB_OK(0) and nIDHelp = -1, exactly as retail
// passes them (rdx=0, r8d=-1).
// Symbol: ?ReportError@COleClientItem@@UEBAHJ@Z
extern "C" int MS_ABI impl__ReportError_COleClientItem__UEBAHJ_Z(
    const COleClientItem* pThis, long nCode)
{
    (void)pThis;
    if (nCode == static_cast<long>(0x80004001) || nCode == static_cast<long>(0x80004002) ||
        nCode == static_cast<long>(0x80004005)) {
        impl__AfxMessageBox__YAHIII_Z(0xF181, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    if (nCode == static_cast<long>(0x8004000B) /* OLE_E_STATIC */) {
        impl__AfxMessageBox__YAHIII_Z(0xF180, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    if (nCode == static_cast<long>(0x8007000E) /* E_OUTOFMEMORY */) {
        impl__AfxMessageBox__YAHIII_Z(0xF10A, 0 /* MB_OK */, static_cast<UINT>(-1));
        return TRUE;
    }
    return FALSE;
}
// COleClientItem::Run() — retail (0x24af10):
//     if (m_lpObject) {
//         if (!OleIsRunning(m_lpObject)) {
//             hr = OleRun(m_lpObject);
//             OnRun(hr);                 // virtual, vtable slot 0x1A0
//         }
//     }
// The OnRun notification virtual is not declared in OpenMFC's header, so the
// notification step is skipped (TODO below).
// Symbol: ?Run@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__Run_COleClientItem__QEAAXXZ(COleClientItem* pThis)
{
    if (!pThis || !pThis->m_lpObject) return;
    if (!OleIsRunning(pThis->m_lpObject)) {
        HRESULT hr = OleRun(pThis->m_lpObject);
        // TODO(clean-room): transcribed partially. Retail dispatches the
        // virtual OnRun(HRESULT) (COleClientItem vtable slot 0x1A0) so derived
        // classes can react to the run result; OnRun is not modeled in the
        // OpenMFC header.
        (void)hr;
    }
}
// COleClientItem::SetDrawAspect(DVASPECT) — retail (0x246c20):
//     if (nDrawAspect == DVASPECT_ICON) {
//         // ensure the icon metafile is cached: render via IOleItemContainer
//         // (helpers 0x246760 / 0x246850) and release a temporary
//         // TYMED_MFPICT medium (ReleaseStgMedium).
//     }
//     m_nDrawAspect = nDrawAspect;
//     GetDocument()->SetModifiedFlag();
// Symbol: ?SetDrawAspect@COleClientItem@@UEAAXW4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z(
    COleClientItem* pThis, int nDrawAspect)
{
    if (!pThis) return;
    if (nDrawAspect == 4 /* DVASPECT_ICON */) {
        // TODO(clean-room): retail renders/caches an icon metafile through its
        // IOleItemContainer path (helpers 0x246760/0x246850). This local probe
        // only checks whether icon data is available; GetIconicMetafile
        // returns an owned HGLOBAL copy, so release it and do not imply that an
        // absent icon is created or cached here.
        HGLOBAL hIcon = pThis->GetIconicMetafile();
        if (hIcon) GlobalFree(hIcon);
    }
    pThis->m_nDrawAspect = nDrawAspect;
    if (pThis->GetDocument()) {
        pThis->GetDocument()->SetModifiedFlag(TRUE);
    }
}
// COleClientItem::SetItemRects(const RECT*, const RECT*) — retail (0x249140):
//     if (m_lpObject) {
//         pIPO = QueryInterface(m_lpObject, IID_IOleInPlaceObject);
//         if (pIPO) {
//             if (lpPosRect) rcPos = *lpPosRect; else OnGetItemPosition(rcPos);
//             if (lpClipRect) rcClip = *lpClipRect; else <OnGetClipRect virtual, slot 0x120>;
//             hr = pIPO->SetObjectRects(&rcPos, &rcClip);
//             m_nStatus = hr;
//             pIPO->Release();
//             return SUCCEEDED(hr);
//         }
//     }
//     return FALSE;
// The retail OnGetClipRect virtual obtains the active view's client rectangle.
// The tail overlay now models m_pView, so the local fallback below dispatches
// through that implementation rather than reusing the position rectangle.
// Symbol: ?SetItemRects@COleClientItem@@QEAAHPEBUtagRECT@@0@Z
extern "C" int MS_ABI impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(
    COleClientItem* pThis, const RECT* lpPosRect, const RECT* lpClipRect)
{
    if (!pThis || !pThis->m_lpObject) return FALSE;
    IOleInPlaceObject* pInPlace = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(
            IID_IOleInPlaceObject, reinterpret_cast<void**>(&pInPlace))) ||
        !pInPlace) {
        return FALSE;
    }
    CRect rcPos;
    if (lpPosRect) {
        rcPos = *lpPosRect;
    } else {
        pThis->OnGetItemPosition(rcPos);
    }
    CRect rcClip;
    if (lpClipRect) {
        rcClip = *lpClipRect;
    } else {
        impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(pThis, rcClip);
    }
    HRESULT hr = pInPlace->SetObjectRects(rcPos, rcClip);
    pThis->m_scLast = hr;
    pInPlace->Release();
    return SUCCEEDED(hr);
}
// COleClientItem::SetLinkUpdateOptions(OLEUPDATE) — retail (0x24b240):
//     pLink = QueryInterface(m_lpObject, IID_IOleLink);
//     if (pLink) {
//         hr = pLink->SetUpdateOptions(nUpdateOptions);
//         pLink->Release();
//         OnRun(hr);                   // virtual, vtable slot 0x1A0
//     }
// The OnRun notification virtual is not declared in OpenMFC's header.
// Symbol: ?SetLinkUpdateOptions@COleClientItem@@QEAAXW4tagOLEUPDATE@@@Z
extern "C" void MS_ABI impl__SetLinkUpdateOptions_COleClientItem__QEAAXW4tagOLEUPDATE___Z(
    COleClientItem* pThis, int nUpdateOptions)
{
    if (!pThis || !pThis->m_lpObject) return;
    IOleLink* pLink = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(
            IID_IOleLink, reinterpret_cast<void**>(&pLink))) || !pLink) {
        return;
    }
    HRESULT hr = pLink->SetUpdateOptions(
        static_cast<OLEUPDATE>(nUpdateOptions));
    pLink->Release();
    // TODO(clean-room): transcribed partially. Retail then dispatches the
    // virtual OnRun(HRESULT) (vtable slot 0x1A0); OnRun is not modeled in the
    // OpenMFC header.
    (void)hr;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagDVTARGETDEVICE@@@Z
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(
    COleClientItem* item, const DVTARGETDEVICE* target) {
    if (!item || !item->m_lpObject || (target && target->tdSize < offsetof(DVTARGETDEVICE, tdData)))
        return FALSE;
    auto cache = Query<IOleCache>(item->m_lpObject);
    if (!cache) return FALSE;

    TargetDevice previous;
    DWORD oldConnection = 0;
    IEnumSTATDATA* entries = nullptr;
    if (SUCCEEDED(cache->EnumCache(&entries)) && entries) {
        Owner<IEnumSTATDATA> enumerator(entries);
        STATDATA entry{};
        while (enumerator->Next(1, &entry, nullptr) == S_OK) {
            if (entry.pAdvSink) entry.pAdvSink->Release();
            if (entry.formatetc.ptd) {
                previous.reset(entry.formatetc.ptd);
                oldConnection = entry.dwConnection;
                break;
            }
        }
    }
    if (target) {
        if (previous && previous->tdSize == target->tdSize &&
            !std::memcmp(previous.get(), target, target->tdSize)) return TRUE;
        // Set up the replacement before dropping the old printer cache.
        FORMATETC format{CF_METAFILEPICT, const_cast<DVTARGETDEVICE*>(target),
                         DVASPECT_CONTENT, -1, TYMED_MFPICT};
        DWORD connection = 0;
        if (cache->Cache(&format, ADVFCACHE_ONSAVE, &connection) != S_OK) return FALSE;
    }
    if (previous) cache->Uncache(oldConnection);
    return TRUE;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagPDW@@@Z
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagPDW___Z(
    COleClientItem* item, const PRINTDLGW* dialog) {
    auto target = PrintTarget(dialog);
    return impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(item, target.get());
}
// Symbol: ?UpdateItemType@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(
    COleClientItem* pThis)
{
    if (!pThis) return;
    if (!pThis->m_lpObject) {
        pThis->m_retailTail.m_nItemType = 0;
        return;
    }
    DWORD status = 0;
    if (Query<IOleLink>(pThis->m_lpObject)) pThis->m_retailTail.m_nItemType = 1;
    else if (SUCCEEDED(pThis->m_lpObject->GetMiscStatus(DVASPECT_CONTENT, &status)) && !(status & OLEMISC_STATIC))
        pThis->m_retailTail.m_nItemType = 2;
    else pThis->m_retailTail.m_nItemType = 3;
}
// COleClientItem::WriteItem(CArchive&) — retail (0x2460a0) dispatches on the
// container document's compound-file flag:
//     if (GetDocument()->m_bCompoundFile) WriteItemCompound(ar);
//     else                               WriteItemFlat(ar);
// Symbol: ?WriteItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile) {
        impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    } else {
        impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    }
}
// Symbol: ?WriteItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (ar.m_bForceFlat) {
        impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
        return;
    }
    auto* doc = pThis->GetDocument();
    if (!doc) AfxThrowOleException(E_UNEXPECTED);
    IStorage* dest = pThis->m_lpStorage;
    if (!doc->m_bSameAsLoad || !dest) {
        if (pThis->m_lpNewStorage) pThis->m_lpNewStorage->Release();
        pThis->m_lpNewStorage = nullptr;
        CheckStorage(CreateSubstorage(pThis, &pThis->m_lpNewStorage));
        dest = pThis->m_lpNewStorage;
    }
    CheckStorage(SaveObject(pThis, dest, true));
}
// Symbol: ?WriteItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (pThis->m_lpStorage && pThis->m_lpLockBytes) {
        CheckStorage(SaveObject(pThis, pThis->m_lpStorage, false));
        WriteStorageBytes(ar, pThis->m_lpLockBytes);
        return;
    }
    IStorage* target = nullptr;
    ILockBytes* backing = nullptr;
    CheckStorage(CreateMemoryStorage(&backing, &target));
    Owner<ILockBytes> bytes(backing);
    Owner<IStorage> storage(target);
    CheckStorage(SaveObject(pThis, storage.get(), false));
    WriteStorageBytes(ar, bytes.get());
}
// Symbol: ??0COleClientItem@@QEAA@PEAVCOleDocument@@@Z
// COleClientItem::COleClientItem(COleDocument* pContainerDoc)
extern "C" void* MS_ABI impl___0COleClientItem__QEAA_PEAVCOleDocument___Z(
    void* storage, COleDocument* document) {
    return new (storage) COleClientItem(document);
}
COleClientItem::Auxiliary& COleClientItem::AuxiliaryState() const {
    return GetClientItemState(const_cast<COleClientItem*>(this), true)->interfaces;
}
COleClientItem::COleClientItem(COleDocument* pContainerDoc) {
    m_pDocument = pContainerDoc;
    GetClientItemState(this, true);
    if (pContainerDoc) AddDocumentItem(pContainerDoc, this);
}
COleClientItem::~COleClientItem() {
    if (GetDocument()) RemoveDocumentItem(GetDocument(), this);
    Close(OLECLOSE_NOSAVE);
    RemoveClientItemState(this);
}
BOOL COleClientItem::CreateFromClipboard(OLERENDER render, CLIPFORMAT cfFormat, FORMATETC* lpFormatEtc) {
    IDataObject* dataObject = nullptr;
    HRESULT hr = OleGetClipboard(&dataObject);
    if (FAILED(hr) || !dataObject) return FALSE;
    COleDataObject wrapper;
    wrapper.Attach(dataObject, TRUE);
    return CreateFromData(&wrapper, render, cfFormat, lpFormatEtc);
}
BOOL COleClientItem::CreateNewItem(REFCLSID clsid, OLERENDER render, CLIPFORMAT cf, FORMATETC* format) {
    return CreateOleObject(this, render, cf, format,
        [&](FORMATETC* fmt, IOleClientSite* site, IStorage* storage, void** object) {
            return ::OleCreate(clsid, IID_IOleObject, render, fmt, site, storage, object);
        });
}
BOOL COleClientItem::CreateStaticFromClipboard(OLERENDER render, CLIPFORMAT cf, FORMATETC* format) {
    COleDataObject source;
    return source.AttachClipboard() && CreateFromSource(this, &source, render, cf, format, false, true);
}
BOOL COleClientItem::CreateFromData(COleDataObject* source, OLERENDER render, CLIPFORMAT cf, FORMATETC* format) {
    return CreateFromSource(this, source, render, cf, format, false, false);
}
BOOL COleClientItem::CreateLinkFromClipboard(OLERENDER render, CLIPFORMAT cf, FORMATETC* format) {
    COleDataObject source;
    return source.AttachClipboard() && CreateFromSource(this, &source, render, cf, format, true, false);
}
void COleClientItem::Activate(LONG nVerb, CView* pView, HWND hwndParent, LPCRECT lpRect, LPCRECT lpClipRect, BOOL bSplit) {
    (void)lpClipRect; (void)bSplit;
    if (!m_lpObject) return;
    HWND parent = hwndParent;
    if (!parent && pView) parent = pView->GetSafeHwnd();
    const HRESULT hr = InvokeOleVerb(nVerb, pView, nullptr, parent, lpRect);
    if (SUCCEEDED(hr)) {
        ClientItemState* state = GetClientItemState(this, true);
        if (state) state->activeVerb = nVerb;
        if (AuxiliaryState().inPlaceObject) {
            AuxiliaryState().inPlaceObject->Release();
            AuxiliaryState().inPlaceObject = nullptr;
        }
        if (SUCCEEDED(m_lpObject->QueryInterface(IID_IOleInPlaceObject, reinterpret_cast<void**>(&AuxiliaryState().inPlaceObject)))) {
            AuxiliaryState().inPlaceActive = TRUE;
        }
        m_retailTail.m_nItemState = OLE_RUNNING;
    }
}
void COleClientItem::Deactivate() {
    if (AuxiliaryState().inPlaceObject) {
        AuxiliaryState().inPlaceObject->InPlaceDeactivate();
    }
    AuxiliaryState().inPlaceActive = FALSE;
}
int COleClientItem::DoVerb(LONG nVerb, CView* pView, MSG* lpMsg) {
    if (!m_lpObject) return -1;
    HWND parent = pView ? pView->GetSafeHwnd() : nullptr;
    const HRESULT hr = InvokeOleVerb(nVerb, pView, lpMsg, parent, nullptr);
    if (FAILED(hr)) return static_cast<int>(hr);
    ClientItemState* state = GetClientItemState(this, true);
    if (state) state->activeVerb = nVerb;
    if (AuxiliaryState().inPlaceObject) {
        AuxiliaryState().inPlaceObject->Release();
        AuxiliaryState().inPlaceObject = nullptr;
    }
    if (SUCCEEDED(m_lpObject->QueryInterface(IID_IOleInPlaceObject, reinterpret_cast<void**>(&AuxiliaryState().inPlaceObject)))) {
        AuxiliaryState().inPlaceActive = TRUE;
    }
    m_retailTail.m_nItemState = OLE_RUNNING;
    return 0;
}
HRESULT COleClientItem::InvokeOleVerb(LONG verb, CView* view, MSG* message, HWND parent, LPCRECT position) {
    auto& tail = m_retailTail;
    auto* previousView = std::exchange(tail.m_pView, view);
    const auto previousStatus = m_retailTail.m_nItemState;
    const auto wasInPlaceActive = AuxiliaryState().inPlaceActive;
    const bool hadFrame = tail.m_pInPlaceFrame != nullptr;
    const bool hadDocumentFrame = tail.m_pInPlaceDoc != nullptr;
    CRect bounds(0, 0, 0, 0);
    if (!position) {
        OnGetItemPosition(bounds);
        position = bounds;
    }
    const HRESULT result = m_lpObject->DoVerb(verb, message, COleClientItem::GetClientSite(), 0, parent, position);
    if (FAILED(result)) {
        tail.m_pView = previousView;
        if (!hadFrame) ReleaseFrameHook(tail.m_pInPlaceFrame);
        if (!hadDocumentFrame) ReleaseFrameHook(tail.m_pInPlaceDoc);
        m_retailTail.m_nItemState = previousStatus;
        AuxiliaryState().inPlaceActive = wasInPlaceActive;
    }
    return result;
}
BOOL COleClientItem::IsInPlaceActive() const {
    return AuxiliaryState().inPlaceActive;
}
OLE_STATUS COleClientItem::GetItemState() const {
    return m_retailTail.m_nItemState;
}
void COleClientItem::SetItemState(OLE_STATUS nNewState) {
    m_retailTail.m_nItemState = nNewState;
}
void COleClientItem::Close(OLE_CLOSE dwCloseOption) {
    COleClientItem::Release(static_cast<OLECLOSE>(dwCloseOption));
    m_retailTail.m_nItemState = OLE_EMPTY;
}
void COleClientItem::Release(OLECLOSE dwCloseOption) {
    if (m_lpViewObject) m_lpViewObject->SetAdvise(m_nDrawAspect, 0, nullptr);
    if (m_lpObject) {
        if (m_dwConnection) m_lpObject->Unadvise(std::exchange(m_dwConnection, 0UL));
        m_lpObject->Close(dwCloseOption);
        m_lpObject->Release();
        m_lpObject = nullptr;
    }
    if (AuxiliaryState().link) {
        AuxiliaryState().link->Release();
        AuxiliaryState().link = nullptr;
    }
    if (AuxiliaryState().inPlaceObject) {
        AuxiliaryState().inPlaceObject->Release();
        AuxiliaryState().inPlaceObject = nullptr;
    }
    if (auto* pending = std::exchange(m_lpNewStorage, nullptr)) pending->Release();
    m_bNeedCommit = FALSE;
    if (auto* view = std::exchange(m_lpViewObject, nullptr)) view->Release();
    if (auto* storage = std::exchange(m_lpStorage, nullptr)) storage->Release();
    if (auto* bytes = std::exchange(m_lpLockBytes, nullptr)) bytes->Release();
    ReleaseFrameHook(m_retailTail.m_pInPlaceFrame);
    ReleaseFrameHook(m_retailTail.m_pInPlaceDoc);
    m_retailTail.m_pView = nullptr;
    AuxiliaryState().inPlaceActive = FALSE;
}
BOOL COleClientItem::Draw(CDC* pDC, LPCRECT lpBounds, DVASPECT nDrawAspect) {
    if (!m_lpObject || !pDC || !pDC->GetSafeHdc() || !lpBounds) return FALSE;
    return SUCCEEDED(OleDraw(m_lpObject, nDrawAspect, pDC->GetSafeHdc(), lpBounds));
}
BOOL COleClientItem::GetExtent(LPSIZE lpSize, DVASPECT nDrawAspect) {
    if (!m_lpObject || !lpSize) return FALSE;
    SIZEL sizel = {};
    HRESULT hr = m_lpObject->GetExtent(nDrawAspect, &sizel);
    if (FAILED(hr)) return FALSE;
    lpSize->cx = sizel.cx;
    lpSize->cy = sizel.cy;
    return TRUE;
}
BOOL COleClientItem::SetExtent(const CSize& size, DVASPECT nDrawAspect) {
    if (!m_lpObject) return FALSE;
    SIZEL sizel = { size.cx, size.cy };
    return SUCCEEDED(m_lpObject->SetExtent(nDrawAspect, &sizel));
}
void COleClientItem::GetClassID(CLSID* pClassID) {
    if (!pClassID) return;
    *pClassID = CLSID_NULL;
    if (m_lpObject) m_lpObject->GetUserClassID(pClassID);
}
void COleClientItem::CopyToClipboard(BOOL bIncludeLink) {
    (void)bIncludeLink;
    if (!m_lpObject) return;
    IDataObject* dataObject = nullptr;
    if (SUCCEEDED(m_lpObject->QueryInterface(IID_IDataObject, reinterpret_cast<void**>(&dataObject)))) {
        OleSetClipboard(dataObject);
        dataObject->Release();
    }
}
void COleClientItem::OnChange(OLE_NOTIFICATION nCode, DWORD dwParam) {
    (void)dwParam;
    if (nCode == OLE_CHANGED) {
        SetModifiedFlag(TRUE);
        if (GetDocument()) {
            GetDocument()->SetModifiedFlag(TRUE);
            GetDocument()->UpdateAllViews(nullptr, 0, nullptr);
        }
    }
}
void COleClientItem::OnActivate() {
    AuxiliaryState().inPlaceActive = TRUE;
    if (m_retailTail.m_nItemState == OLE_EMPTY && m_lpObject) {
        m_retailTail.m_nItemState = OLE_LOADED;
    }
    if (m_retailTail.m_nItemState == OLE_LOADED || m_retailTail.m_nItemState == OLE_OPEN) {
        m_retailTail.m_nItemState = OLE_RUNNING;
    }
    if (AuxiliaryState().site) {
        AuxiliaryState().site->Activate(TRUE);
    }
}
void COleClientItem::OnDeactivate() {
    AuxiliaryState().inPlaceActive = FALSE;
    if (m_retailTail.m_nItemState == OLE_RUNNING) {
        m_retailTail.m_nItemState = OLE_OPEN;
    }
    if (AuxiliaryState().site) {
        AuxiliaryState().site->Activate(FALSE);
    }
}
void COleClientItem::OnGetItemPosition(CRect& rPosition) {
    if (AuxiliaryState().site) {
        CWnd* siteWindow = AuxiliaryState().site->GetWindow();
        HWND hwnd = siteWindow ? siteWindow->GetSafeHwnd() : nullptr;
        if (hwnd) {
            RECT rc = {};
            if (::GetWindowRect(hwnd, &rc)) {
                HWND parent = ::GetParent(hwnd);
                if (parent) {
                    ::ScreenToClient(parent, reinterpret_cast<LPPOINT>(&rc.left));
                    ::ScreenToClient(parent, reinterpret_cast<LPPOINT>(&rc.right));
                }
                rPosition = rc;
                return;
            }
        }
    }

    if (AuxiliaryState().inPlaceObject) {
        HWND hwnd = nullptr;
        if (SUCCEEDED(AuxiliaryState().inPlaceObject->GetWindow(&hwnd)) && hwnd) {
            RECT rc = {};
            if (::GetWindowRect(hwnd, &rc)) {
                HWND parent = ::GetParent(hwnd);
                if (parent) {
                    ::ScreenToClient(parent, reinterpret_cast<LPPOINT>(&rc.left));
                    ::ScreenToClient(parent, reinterpret_cast<LPPOINT>(&rc.right));
                }
                rPosition = rc;
                return;
            }
        }
    }

    if (GetDocument()) {
        POSITION pos = GetDocument()->GetFirstViewPosition();
        if (pos) {
            CWnd* pView = static_cast<CWnd*>(GetDocument()->GetNextView(pos));
            if (pView && pView->GetSafeHwnd()) {
                RECT rc = {};
                if (::GetClientRect(pView->GetSafeHwnd(), &rc)) {
                    rPosition = rc;
                    return;
                }
            }
        }
    }

    rPosition = CRect(0, 0, 100, 100);
}
BOOL COleClientItem::OnChangeItemPosition(const CRect& rectPos) {
    if (!AuxiliaryState().inPlaceObject) return FALSE;
    RECT rect = { rectPos.left, rectPos.top, rectPos.right, rectPos.bottom };
    return SUCCEEDED(AuxiliaryState().inPlaceObject->SetObjectRects(&rect, &rect));
}
void COleClientItem::OnDiscardUndoState() {
    SetModifiedFlag(FALSE);
    if (m_retailTail.m_nItemState == OLE_CHANGED) {
        m_retailTail.m_nItemState = OLE_OPEN;
    }
    ClientItemState* state = FindClientItemState(this);
    if (state) {
        if (state->iconicMetafile) {
            GlobalFree(state->iconicMetafile);
            state->iconicMetafile = nullptr;
        }
        if (state->contentMetafile) {
            GlobalFree(state->contentMetafile);
            state->contentMetafile = nullptr;
        }
    }
}
void COleClientItem::SetControlSite(COleControlSite* pSite) {
    AuxiliaryState().site = pSite;
}
COleControlSite* COleClientItem::GetControlSite() const {
    return AuxiliaryState().site;
}
void COleClientItem::Serialize(CArchive& ar) {
    CDocItem::Serialize(ar);
    constexpr DWORD version = 0x100;
    DWORD aspects = DVASPECT_CONTENT;
    if (ar.IsStoring()) {
        if (m_lpViewObject) {
            IAdviseSink* sink = nullptr;
            m_lpViewObject->GetAdvise(&aspects, nullptr, &sink);
            if (sink) sink->Release();
        }
        ar << version << m_dwItemNumber << aspects << WORD(0) << static_cast<DWORD>(m_nDrawAspect);
        impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z(this, ar);
        return;
    }

    DWORD schema, itemNumber, drawAspect;
    WORD reserved;
    ar >> schema;
    if (schema != version) AfxThrowArchiveException(CArchiveException::badSchema);
    ar >> itemNumber >> aspects >> reserved >> drawAspect;
    m_dwItemNumber = itemNumber;
    m_nDrawAspect = static_cast<int>(drawAspect);
    impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(this, ar);
    if (!impl__FinishCreate_COleClientItem__MEAAHJ_Z(this, S_OK))
        AfxThrowOleException(FAILED(m_scLast) ? m_scLast : E_FAIL);
    if (m_lpViewObject && aspects)
        m_lpViewObject->SetAdvise(aspects, 0, &m_retailTail.m_xAdviseSink);
}
void COleClientItem::AssertValid() const {
    ClientItemState* state = FindClientItemState(this);
    if (!state) {
        state = GetClientItemState(const_cast<COleClientItem*>(this), true);
    }

    if (m_retailTail.m_nItemState != OLE_EMPTY && !m_lpObject && !AuxiliaryState().link) {
        const_cast<COleClientItem*>(this)->m_retailTail.m_nItemState = OLE_EMPTY;
    }
}
void COleClientItem::OnShowItem() {
    if (m_retailTail.m_nItemState == OLE_EMPTY) {
        m_retailTail.m_nItemState = OLE_LOADED;
    }
    AuxiliaryState().inPlaceActive = TRUE;
}
void COleClientItem::OnOpen() {
    if (m_retailTail.m_nItemState < OLE_OPEN) {
        m_retailTail.m_nItemState = OLE_OPEN;
    }
    AuxiliaryState().inPlaceActive = TRUE;
}
void COleClientItem::OnClose() {
    if (m_retailTail.m_nItemState == OLE_OPEN || m_retailTail.m_nItemState == OLE_RUNNING) {
        m_retailTail.m_nItemState = OLE_LOADED;
    }
    AuxiliaryState().inPlaceActive = FALSE;
}
BOOL COleClientItem::OnShowControlBars(CFrameWnd* pFrameWnd, BOOL bShow) {
    if (!pFrameWnd) return FALSE;
    constexpr int hiddenForInPlace = 0x04;
    BOOL changed = FALSE;
    auto* node = openmfc::detail::frame::ControlBars(pFrameWnd).m_pNodeHead;
    while (node) {
        auto* bar = static_cast<CControlBar*>(node->data);
        node = node->pNext;
        if (!bar || !(bar->GetBarStyle() & CBRS_HIDE_INPLACE)) continue;
        if (bShow) {
            if (!(bar->m_nStateFlags & hiddenForInPlace)) continue;
            bar->m_nStateFlags &= ~hiddenForInPlace;
        } else {
            if (!bar->IsVisible()) continue;
            bar->m_nStateFlags |= hiddenForInPlace;
        }
        pFrameWnd->ShowControlBar(bar, bShow, TRUE);
        changed = TRUE;
    }
    return changed;
}
HGLOBAL COleClientItem::GetIconicMetafile() {
    ClientItemState* state = FindClientItemState(this);
    if (state && state->iconicMetafile) return DuplicateGlobalMemory(state->iconicMetafile);
    if (!m_lpObject) return nullptr;
    FORMATETC fmt = {};
    fmt.cfFormat = CF_METAFILEPICT;
    fmt.dwAspect = DVASPECT_ICON;
    fmt.lindex = -1;
    fmt.tymed = TYMED_MFPICT;
    STGMEDIUM medium = {};
    IDataObject* data = nullptr;
    if (FAILED(m_lpObject->QueryInterface(IID_IDataObject, reinterpret_cast<void**>(&data))) || !data) return nullptr;
    HRESULT hr = data->GetData(&fmt, &medium);
    data->Release();
    if (FAILED(hr) || medium.tymed != TYMED_MFPICT) {
        ReleaseStgMedium(&medium);
        return nullptr;
    }
    HGLOBAL copy = DuplicateGlobalMemory(medium.hMetaFilePict);
    ReleaseStgMedium(&medium);
    return copy;
}
BOOL COleClientItem::SetIconicMetafile(HGLOBAL hMetaPict) {
    ClientItemState* state = GetClientItemState(this, true);
    if (!state) return FALSE;
    HGLOBAL copy = hMetaPict ? DuplicateGlobalMemory(hMetaPict) : nullptr;
    if (hMetaPict && !copy) return FALSE;
    if (state->iconicMetafile) GlobalFree(state->iconicMetafile);
    state->iconicMetafile = copy;
    m_nDrawAspect = hMetaPict ? DVASPECT_ICON : DVASPECT_CONTENT;
    SetModifiedFlag(TRUE);
    return TRUE;
}
HGLOBAL COleClientItem::GetMetaFile() {
    ClientItemState* state = FindClientItemState(this);
    if (state && state->contentMetafile) return DuplicateGlobalMemory(state->contentMetafile);
    if (!m_lpObject) return nullptr;
    IDataObject* data = nullptr;
    if (FAILED(m_lpObject->QueryInterface(IID_IDataObject, reinterpret_cast<void**>(&data))) || !data) return nullptr;
    FORMATETC fmt = {};
    fmt.cfFormat = CF_METAFILEPICT;
    fmt.dwAspect = DVASPECT_CONTENT;
    fmt.lindex = -1;
    fmt.tymed = TYMED_MFPICT;
    STGMEDIUM medium = {};
    HRESULT hr = data->GetData(&fmt, &medium);
    data->Release();
    if (FAILED(hr) || medium.tymed != TYMED_MFPICT) {
        ReleaseStgMedium(&medium);
        return nullptr;
    }
    HGLOBAL copy = DuplicateGlobalMemory(medium.hMetaFilePict);
    ReleaseStgMedium(&medium);
    return copy;
}
void COleClientItem::SetHostNames(const wchar_t* lpszHost, const wchar_t* lpszHostObj) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) {
        state->hostName = lpszHost ? lpszHost : L"";
        state->hostObjectName = lpszHostObj ? lpszHostObj : L"";
    }

    if (m_lpObject) {
        m_lpObject->SetHostNames(lpszHost ? lpszHost : L"",
                                 lpszHostObj ? lpszHostObj : L"");
    }
}
BOOL COleClientItem::ConvertTo(REFCLSID clsidNew) {
    if (!m_lpObject) return FALSE;
    CLSID clsidOld = CLSID_NULL;
    if (FAILED(m_lpObject->GetUserClassID(&clsidOld))) return FALSE;
    return SUCCEEDED(CoTreatAsClass(clsidOld, clsidNew));
}
BOOL COleClientItem::ActivateAs(REFCLSID clsidNew, REFCLSID clsidOld) {
    return SUCCEEDED(CoTreatAsClass(clsidOld, clsidNew));
}
BOOL COleClientItem::Reload() {
    IPersistStorage* persist = nullptr;
    if (!m_lpObject || FAILED(m_lpObject->QueryInterface(IID_IPersistStorage, reinterpret_cast<void**>(&persist)))) {
        return FALSE;
    }
    HRESULT hr = persist->HandsOffStorage();
    persist->Release();
    return SUCCEEDED(hr);
}
BOOL COleClientItem::UpdateLink() {
    return AuxiliaryState().link && SUCCEEDED(AuxiliaryState().link->Update(nullptr));
}
BOOL COleClientItem::IsLinkUpToDate() const {
    if (!m_lpObject) return TRUE;
    return m_lpObject->IsUpToDate() == S_OK;
}
BOOL COleClientItem::CanActivate() { return m_lpObject != nullptr; }
BOOL COleClientItem::IsOpen() const { return m_retailTail.m_nItemState == OLE_OPEN; }
BOOL COleClientItem::IsRunning() const { return m_retailTail.m_nItemState == OLE_RUNNING; }
HRESULT COleClientItem::EnumVerbs(IEnumOLEVERB** ppEnumOleVerb) {
    if (!ppEnumOleVerb) return E_POINTER;
    *ppEnumOleVerb = nullptr;
    if (!m_lpObject) return OLE_E_NOTRUNNING;
    CLSID clsid = CLSID_NULL;
    HRESULT hr = m_lpObject->GetUserClassID(&clsid);
    if (FAILED(hr)) return hr;
    return OleRegEnumVerbs(clsid, ppEnumOleVerb);
}
LONG COleClientItem::GetActiveVerb() const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), false);
    return state ? state->activeVerb : OLEIVERB_PRIMARY;
}
void COleClientItem::SetActiveVerb(LONG nVerb) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) state->activeVerb = nVerb;
}
BOOL COleClientItem::IsModified() const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), false);
    return state ? state->modified : FALSE;
}
void COleClientItem::SetModifiedFlag(BOOL bModified) {
    ClientItemState* state = GetClientItemState(this, true);
    if (state) state->modified = bModified;
}
void COleClientItem::AttachDataObject(COleDataObject& dataObject) const {
    ClientItemState* state = GetClientItemState(const_cast<COleClientItem*>(this), true);
    if (!state) return;

    if (state->attachedDataObject) {
        state->attachedDataObject->Release();
        state->attachedDataObject = nullptr;
    }

    state->attachedDataObject = dataObject.GetIDataObject(TRUE);
}
// ---- Wave 3 sibling thunks ----
// AfxThrowMemoryException() exists in this DLL only as its impl__ thunk, so it
// is called through that (see the briefing's rule on impl__-only entry points).
extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();

// ---- forward declarations for Wave 3 impl_ functions defined later below ----
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar);

//=============================================================================
// Wave 3 — COleClientItem, decoded from the retail mfc140 exports.
//
// Retail COleClientItem member offsets, read out of the disassembly cited at
// each function below and cross-checked between them.  COleClientItem derives
// CDocItem : CCmdTarget : CObject; CCmdTarget keeps m_dwRef at +0x08 and
// m_pModuleState at +0x38 (the value every nested-interface METHOD_PROLOGUE
// loads), and CDocItem adds m_pDocument at +0x40:
//
//   +0x40  m_pDocument      COleDocument*   GetNewItemNumber       0x242d0a
//   +0x48  m_lpObject       IOleObject*     GetUserType            0x249385
//   +0x50  m_lpViewObject   IViewObject2*   Release                0x242b10
//   +0x58  item number      DWORD           GetItemStorageCompound 0x244118
//   +0x5c  m_nDrawAspect    DVASPECT        GetObjectDescriptorData 0x24589b
//   +0x60  m_scLast         SCODE           CheckGeneral           0x248904
//   +0x68  m_lpStorage      IStorage*       GetItemStorageFlat     0x243cf8
//   +0x70  m_lpLockBytes    ILockBytes*     GetItemStorageFlat     0x243cda
//   +0x78  advise cookie    DWORD           Release                0x242b96
//   +0x90  item state       int             OnActivateUI           0x246c30
//   +0x98  m_pView          CView*          OnScrollBy             0x246ea0
//   +0xa0  saved view style DWORD           OnActivateUI           0x246c6e
//   +0xa8  in-place frame   COleFrameHook*  OnSetMenu              0x2473c6
//   +0xb0  in-place docframe COleFrameHook* OnSetMenu              0x2473bb
//   +0xd8  XOleClientSite sub-object  (OnShowWindow 0x245e7c: lea -0xd8(%rcx))
//   +0xe0  XAdviseSink    sub-object  (OnSave       0x246046: lea -0xe0(%rcx))
//   +0xe8  XOleIPSite     sub-object  (OnUIActivate 0x248216: lea -0xe8(%rcx))
//
// OpenMFC's COleClientItem (include/openmfc/afxole.h) declares its public
// members in a different order and at different offsets from retail. The
// retail-only item number, storage pointers, view/frame state, and interface
// part offsets are recorded in RetailCOleClientItemLayout and the public tail
// overlay; fields that cannot safely overlay the compact public members are
// represented in the pThis-keyed ClientItemState. The archive's internal
// storage/buffer state and the nested COM interface maps are still unavailable,
// so methods depending on those facilities remain documented stubs.
//
// The COleClientItem primary vftable is at .rdata rva 0x329c48.  It was located
// by searching the image for the address of OnActivateUI (0x246bc0), which the
// disassembly of XOleIPSite::OnUIActivate shows sits at vftable byte 0x138.
// Slots referenced below.  The names marked (map) are the RVA symbol map's own
// names for those addresses; the ones marked (call site) have no RVA of their
// own — the linker folded their bodies — and are identified by the caller that
// uses that slot, named in brackets:
//   0x0e8 OnChange             0x244b40  (map)
//   0x0f0 OnGetItemPosition    0x002820  (call site: XOleIPSite::
//                                         GetWindowContext fills lprcPosRect)
//   0x100 OnDiscardUndoState   0x002820  (call site: XOleIPSite::
//                                         DiscardUndoState)
//   0x108 OnDeactivateAndUndo  0x2472b0  (map)
//   0x110 OnDeactivateUI       0x246f10  (map)
//   0x120 OnGetClipRect        0x244b70  (call site: XOleIPSite::
//                                         GetWindowContext fills lprcClipRect)
//   0x128 CanActivate          0x246a40  (map)
//   0x130 OnActivate           0x246b60  (map)
//   0x138 OnActivateUI         0x246bc0  (map)
//   0x140 OnDeactivate         0x2471d0  (map)
//   0x148 OnGetWindowContext   0x246dd0  (map)
//   0x150 OnChangeItemPosition 0x2472c0  (map)
//   0x158 OnInsertMenus        0x247360  (map)
//   0x160 OnSetMenu            0x2473b0  (map)
//   0x168 OnRemoveMenus        0x247470  (map)
//   0x170 OnUpdateFrameTitle   0x007260  (call site: COleFrameHook::
//                                         OnUpdateFrameTitle, 0x246790)
//   0x190 GetClientSite        0x248790  (map)
//   0x1a0 CheckGeneral         0x248900  (map)
//   0x1a8 OnDataChange         0x002820  (call site: XAdviseSink::OnDataChange)
//   0x1b8 ReadItem             0x244680  (map)
// 0x002820 is a one-instruction body (`ret`) and 0x007260 a two-instruction one
// (`xor %eax,%eax; ret`); both are identical-code-folded, and the RVA map names
// them after whichever symbol won the fold (CRichEditDoc::UpdateModifiedFlag
// and COleControl::XOleObject::Update), so those names carry no meaning here.
//
// GUIDs referenced by address in the disassembly, read out of .rdata:
//   0x2d79d8 IID_IPersistStorage   0x2d7a08 IID_IDataObject
//   0x2d7aa8 IID_IOleCache         0x2d7b08 IID_IOleLink
//   0x2d7b58 IID_IOleInPlaceObject
//
// Retail's OLE_NOTIFICATION codes, as passed to OnChange by the functions
// below, are OLE_CHANGED=0, OLE_SAVED=1, OLE_CLOSED=2, OLE_RENAMED=3,
// OLE_CHANGED_STATE=4.  OpenMFC's afxole.h defines OLE_CHANGED as 5 and has no
// macro at all for the other four, so the numeric codes are written out
// literally below rather than through those macros.
//
// Retail routes the HRESULT of most of these calls through the protected
// virtual CheckGeneral (vftable byte 0x1a0, 0x248900), whose whole body is
//     m_scLast = 0; if (sc) { m_scLast = sc; if (sc < 0) AfxThrowOleException(sc); }
// OpenMFC's CheckGeneral thunk (above in this file) instead writes the SCODE
// into m_nStatus, which is the item state, not m_scLast — calling it would
// corrupt the item state, so the throw-on-failure half is reproduced inline
// where retail calls it, and that deviation is noted at each site.
//=============================================================================

static_assert(offsetof(COleClientItem, m_lpObject) == 0x48);
static_assert(offsetof(COleClientItem, m_lpViewObject) == 0x50);
static_assert(offsetof(COleClientItem, m_dwItemNumber) == 0x58);
static_assert(offsetof(COleClientItem, m_nDrawAspect) == 0x5c);
static_assert(offsetof(COleClientItem, m_scLast) == 0x60);
static_assert(offsetof(COleClientItem, m_lpStorage) == 0x68);
static_assert(offsetof(COleClientItem, m_lpLockBytes) == 0x70);
static_assert(offsetof(COleClientItem, m_dwConnection) == 0x78);
static_assert(offsetof(COleClientItem, m_lpNewStorage) == 0x88);
static_assert(sizeof(COleClientItem) == 0xf0, "COleClientItem size remains 0xf0");
#ifndef __GNUC__
#define ASSERT_CLIENTITEM_TAIL(member, offset) \
    static_assert(offsetof(COleClientItem, m_retailTail) + \
                      offsetof(COleClientItem::RetailTailStorage, member) == (offset), \
                  "COleClientItem::RetailTailStorage::" #member)
static_assert(offsetof(COleClientItem, m_retailTail) == 0x90);
ASSERT_CLIENTITEM_TAIL(m_nItemState, 0x90);
ASSERT_CLIENTITEM_TAIL(m_nItemType, 0x94);
ASSERT_CLIENTITEM_TAIL(m_pView, 0x98);
ASSERT_CLIENTITEM_TAIL(m_dwContainerStyle, 0xa0);
ASSERT_CLIENTITEM_TAIL(m_reserved_a4, 0xa4);
ASSERT_CLIENTITEM_TAIL(m_pInPlaceFrame, 0xa8);
ASSERT_CLIENTITEM_TAIL(m_pInPlaceDoc, 0xb0);
ASSERT_CLIENTITEM_TAIL(m_hWndServer, 0xb8);
ASSERT_CLIENTITEM_TAIL(m_dwFrameMenuBarVisibility, 0xc0);
ASSERT_CLIENTITEM_TAIL(m_reserved_c4, 0xc4);
ASSERT_CLIENTITEM_TAIL(m_ClassesAllowedInStorage, 0xc8);
ASSERT_CLIENTITEM_TAIL(m_nClassesAllowedInStorage, 0xd0);
ASSERT_CLIENTITEM_TAIL(m_reserved_d4, 0xd4);
ASSERT_CLIENTITEM_TAIL(m_xOleClientSite, 0xd8);
ASSERT_CLIENTITEM_TAIL(m_xAdviseSink, 0xe0);
ASSERT_CLIENTITEM_TAIL(m_xOleIPSite, 0xe8);
#undef ASSERT_CLIENTITEM_TAIL
#endif

static_assert(sizeof(COleDocument) == 0x1e8);
static_assert(offsetof(COleDocument, m_docItemList) == 0x180);
static_assert(offsetof(COleDocument, m_dwNextItemNumber) == 0x1b8);
static_assert(offsetof(COleDocument, m_bCompoundFile) == 0x1c0);
static_assert(offsetof(COleDocument, m_lpRootStg) == 0x1c8);
static_assert(offsetof(COleDocument, m_bRemember) == 0x1d4);
static_assert(offsetof(COleDocument, m_strStorageName) == 0x1d8);
static_assert(offsetof(COleDocument, m_ptd) == 0x1e0);

// Symbol: ?GetItemStorageCompound@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    IStorage* storage = nullptr;
    CheckStorage(CreateSubstorage(pThis, &storage));
    SetStorage(pThis, storage, nullptr);
}

// Symbol: ?GetItemStorageFlat@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    ILockBytes* bytes = nullptr;
    IStorage* storage = nullptr;
    CheckStorage(CreateMemoryStorage(&bytes, &storage));
    SetStorage(pThis, storage, bytes);
}

// Symbol: ?GetLinkSourceData@COleClientItem@@IEAAHPEAUtagSTGMEDIUM@@@Z
// Retail entry: RVA 0x2471f0 (mfc140u). Retail obtains an IOleLink source
// moniker, or asks GetClientSite()->GetMoniker when the object is not linked;
// it serializes the moniker and object's CLSID into an IStream and returns it
// in a TYMED_ISTREAM medium. The non-link case depends on the implementation
// of GetMoniker on the client site.
extern "C" int MS_ABI impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!pThis || !lpMedium) return FALSE;

    LPMONIKER pmk = nullptr;
    IOleLink* pLink = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&pLink));
    }
    if (pLink) {
        HRESULT hrMk = pLink->GetSourceMoniker(&pmk);
        pLink->Release();
        if (FAILED(hrMk)) return FALSE;
    } else {
        IOleClientSite* pSite =
            impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(pThis);
        if (!pSite) return FALSE;
        if (FAILED(pSite->GetMoniker(OLEGETMONIKER_TEMPFORUSER,
                                     OLEWHICHMK_OBJFULL, &pmk))) {
            return FALSE;
        }
    }
    if (!pmk) return FALSE;

    LPSTREAM pStream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &pStream)) || !pStream) {
        pmk->Release();
        impl__AfxThrowMemoryException__YAXXZ();
        return FALSE;
    }
    HRESULT hr = OleSaveToStream(pmk, pStream);
    pmk->Release();
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    CLSID clsid = CLSID_NULL;
    hr = pThis->m_lpObject ? pThis->m_lpObject->GetUserClassID(&clsid) : E_UNEXPECTED;
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    hr = WriteClassStm(pStream, clsid);
    if (FAILED(hr)) {
        pStream->Release();
        AfxThrowOleException(hr);
        return FALSE;
    }
    lpMedium->tymed = TYMED_ISTREAM;
    lpMedium->pstm = pStream;
    lpMedium->pUnkForRelease = nullptr;
    return TRUE;
}

// Symbol: ?GetLinkUpdateOptions@COleClientItem@@QEAA?AW4tagOLEUPDATE@@XZ
// COleClientItem::GetLinkUpdateOptions() — transcribed from retail 0x249690:
//     DWORD dwUpdateOpt;                       // uninitialised stack slot
//     IOleLink* pLink = QI(m_lpObject, IID_IOleLink);       // 0x2496a9
//     HRESULT hr = pLink->GetUpdateOptions(&dwUpdateOpt);   // vtbl 0x20
//     pLink->Release();                                     // vtbl 0x10
//     CheckGeneral(hr);                                     // vftable 0x1a0
//     return dwUpdateOpt;                                   // 0x2496f1
// The generated signature for this thunk was wrong (eight parameters from a
// bad demangle); the real one is (this) returning the OLEUPDATE enum in eax.
// Two deviations, both because retail cannot be reproduced safely here:
//  * retail never null-checks the QueryInterface result and faults when the
//    object is not a link; this returns the default instead;
//  * retail's CheckGeneral throws on a negative SCODE — reproduced inline,
//    because OpenMFC's CheckGeneral would also overwrite m_nStatus (see the
//    block comment above).
extern "C" int MS_ABI impl__GetLinkUpdateOptions_COleClientItem__QEAA_AW4tagOLEUPDATE__XZ(
        COleClientItem* pThis) {
    DWORD dwUpdateOpt = OLEUPDATE_ALWAYS;
    if (!pThis) return static_cast<int>(dwUpdateOpt);

    IOleLink* pLink = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleLink, reinterpret_cast<void**>(&pLink));
    }
    if (!pLink) return static_cast<int>(dwUpdateOpt);

    HRESULT hr = pLink->GetUpdateOptions(&dwUpdateOpt);
    pLink->Release();
    if (FAILED(hr)) AfxThrowOleException(hr);
    return static_cast<int>(dwUpdateOpt);
}

// Symbol: ?GetNewItemNumber@COleClientItem@@QEAAKXZ
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem* item) {
    if (!item || !item->GetDocument()) return 0;
    auto* document = item->GetDocument();
    for (;;) {
        const DWORD number = document->m_dwNextItemNumber++;
        if (!number) continue;
        POSITION pos = reinterpret_cast<POSITION>(document->GetStartPosition());
        bool used = false;
        while (auto* other = document->GetNextClientItem(pos)) {
            if (other->m_dwItemNumber == number) { used = true; break; }
        }
        if (!used) return number;
    }
}

// Symbol: ?GetObjectDescriptorData@COleClientItem@@IEAAXPEAUtagPOINT@@PEAUtagSIZE@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, POINT* lpOffset, SIZE* lpSize, STGMEDIUM* lpMedium) {
    if (!lpMedium) return;
    *lpMedium = {};
    if (!pThis || !pThis->m_lpObject) return;
    auto* doc = pThis->GetDocument();
    CheckStorage(ObjectDescriptor(pThis->m_lpObject, doc ? doc->m_strPathName.GetString() : nullptr,
                                  pThis->m_nDrawAspect, lpOffset, lpSize, lpMedium));
}

// Symbol: ?GetPrintDeviceInfo@COleClientItem@@IEAAHPEAPEAUIOleCache@@PEAPEAUtagDVTARGETDEVICE@@PEAK@Z
// COleClientItem::GetPrintDeviceInfo(IOleCache**, DVTARGETDEVICE**, DWORD*) —
// transcribed from retail 0x245100:
//     *ppOleCache = NULL; *pptd = NULL;                      // 0x24510a
//     IOleCache* pCache = QI(m_lpObject, IID_IOleCache);     // 0x245122
//     if (pCache == NULL) return FALSE;                      // 0x2451b8
//     IEnumSTATDATA* pEnum;
//     if (FAILED(pCache->EnumCache(&pEnum)) || pEnum == NULL) // vtbl 0x28
//         { pCache->Release(); return FALSE; }
//     STATDATA sd;
//     while (pEnum->Next(1, &sd, NULL) == S_OK) {             // vtbl 0x18
//         if (sd.formatetc.ptd != NULL) {                     // 0x245164
//             if (pdwConnection) *pdwConnection = sd.dwConnection; // 0x2451c9
//             *pptd = sd.formatetc.ptd;                       // 0x2451d7
//             pEnum->Release();
//             *ppOleCache = pCache;   // kept alive, handed to the caller
//             return TRUE;                                    // 0x2451e7
//         }
//     }
//     pEnum->Release(); pCache->Release(); return FALSE;      // 0x245193
// i.e. it finds the first cache entry that carries a target device and hands
// the caller that DVTARGETDEVICE, its advise connection, and a still-referenced
// IOleCache.  Deviations: retail leaks the IAdviseSink that IEnumSTATDATA::Next
// AddRefs into every STATDATA it returns; this body releases those references,
// changing sink lifetime/refcount behavior (which a sink can observe). Also,
// `pThis`, `m_lpObject`, `ppOleCache` and `pptd`
// are null-checked here, where retail dereferences all four unchecked.
extern "C" int MS_ABI impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(
        COleClientItem* pThis, IOleCache** ppOleCache, DVTARGETDEVICE** pptd,
        unsigned long* pdwConnection) {
    if (!ppOleCache || !pptd) return FALSE;
    *ppOleCache = nullptr;
    *pptd = nullptr;
    if (!pThis || !pThis->m_lpObject) return FALSE;

    IOleCache* pCache = nullptr;
    if (FAILED(pThis->m_lpObject->QueryInterface(IID_IOleCache,
                                                 reinterpret_cast<void**>(&pCache))) ||
        !pCache) {
        return FALSE;
    }

    IEnumSTATDATA* pEnum = nullptr;
    if (FAILED(pCache->EnumCache(&pEnum)) || !pEnum) {
        pCache->Release();
        return FALSE;
    }

    STATDATA sd;
    memset(&sd, 0, sizeof(sd));
    while (pEnum->Next(1, &sd, nullptr) == S_OK) {
        if (sd.formatetc.ptd != nullptr) {
            if (pdwConnection) *pdwConnection = sd.dwConnection;
            *pptd = sd.formatetc.ptd;
            if (sd.pAdvSink) sd.pAdvSink->Release();
            pEnum->Release();
            *ppOleCache = pCache;
            return TRUE;
        }
        if (sd.pAdvSink) sd.pAdvSink->Release();
        memset(&sd, 0, sizeof(sd));
    }
    pEnum->Release();
    pCache->Release();
    return FALSE;
}

// Symbol: ?GetUserType@COleClientItem@@QEAAXW4tagUSERCLASSTYPE@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
// COleClientItem::GetUserType(USERCLASSTYPE, CString&).  This wide-string
// overload has no RVA in the map (the retail DLL on this host is the ANSI
// mfc140.dll), but its ANSI twin
// ?GetUserType@COleClientItem@@QEAAXW4tagUSERCLASSTYPE@@AEAV?$CStringT@D...@Z
// is at 0x249370 and is the same code:
//     LPOLESTR pszUserType;   // stack slot, NOT pre-initialised by retail
//     HRESULT hr = m_lpObject->GetUserType(nUserClassType, &pszUserType);
//                                                          // vtbl 0x80
//     CheckGeneral(hr);                                    // vftable 0x1a0
//     rString = pszUserType;                               // 0x2493be
//     CoTaskMemFree(pszUserType);                          // 0x2493c8
// The generated signature was wrong (eight parameters from a bad demangle);
// the real one is (this, USERCLASSTYPE, CString&).
// Deviations:
//  * CheckGeneral (0x248900) throws when the SCODE is negative, so retail's
//    assignment and free are reached only when hr >= 0; that throw is
//    reproduced inline here for the reason given in the block comment above,
//    but this frees the string first, where retail (which never gets there)
//    would leak it;
//  * retail assigns and frees whatever the callee left in the uninitialised
//    slot even for a non-negative-but-non-S_OK hr; here the pointer starts
//    NULL and both steps are skipped while it is still NULL;
//  * the m_lpObject null guard is added — retail dereferences it unchecked.
extern "C" void MS_ABI impl__GetUserType_COleClientItem__QEAAXW4tagUSERCLASSTYPE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        COleClientItem* pThis, int nUserClassType, CString& rString) {
    if (!pThis || !pThis->m_lpObject) return;

    LPOLESTR pszUserType = nullptr;
    HRESULT hr = pThis->m_lpObject->GetUserType(static_cast<DWORD>(nUserClassType),
                                                &pszUserType);
    if (FAILED(hr)) {
        if (pszUserType) CoTaskMemFree(pszUserType);
        AfxThrowOleException(hr);
        return;
    }
    if (pszUserType) {
        rString = pszUserType;
        CoTaskMemFree(pszUserType);
    }
}

// Symbol: ?OnActivateUI@COleClientItem@@UEAAXXZ
// Retail entry: RVA 0x248760 (mfc140u). It asks virtual OnGetWindowContext
// for the frame windows, updates the main-frame menu state when available,
// changes the private item state to 4 with an OnChange notification, saves
// and modifies the active view's style, obtains the OLE object's in-place
// window, and updates the in-place frame hooks. Item state, view, saved style,
// server window and hook state are now modeled, but this remains a stub pending
// faithful virtual and interface dispatch.
// STUB: frame/view virtual dispatch (OnGetWindowContext, CFrameWnd slots) has no retail-compatible vtable in OpenMFC.
extern "C" void MS_ABI impl__OnActivateUI_COleClientItem__UEAAXXZ(
        COleClientItem* pThis) {
    (void)pThis;
}

// Symbol: ?OnDataChange@COleClientItem@@MEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
// COleClientItem::OnDataChange(LPFORMATETC, LPSTGMEDIUM) — this symbol has no
// RVA of its own; slot 0x1a8 of the COleClientItem vftable (.rdata 0x329c48)
// points at 0x002820, whose whole body is `ret`.  The base implementation
// therefore does nothing with either argument, and derived classes override it;
// XAdviseSink::OnDataChange (0x245f70, below) is what calls it.  Transcribed
// exactly.  The generated signature was missing the `this` parameter.
extern "C" void MS_ABI impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpMedium) {
    (void)pThis; (void)lpFormatEtc; (void)lpMedium;
}

// Symbol: ?OnDeactivateAndUndo@COleClientItem@@MEAAXXZ
// COleClientItem::OnDeactivateAndUndo() — retail 0x2472b0 is a single
// instruction, `jmp 0x180247520`, and 0x247520 is
// ?DeactivateUI@COleClientItem@@QEAAXXZ.  So the whole body is a tail call to
// DeactivateUI().  Transcribed exactly, through OpenMFC's DeactivateUI thunk.
// (For reference, retail DeactivateUI is:
//      IOleInPlaceObject* p = QI(m_lpObject, IID_IOleInPlaceObject);
//      if (p) { m_scLast = p->UIDeactivate(); p->Release();
//               if (m_scLast >= 0) { if (state == 4) state = 3; return; } }
//      Close(OLECLOSE_SAVEIFDIRTY);
//  OpenMFC's DeactivateUI thunk is its own partial transcription of that.)
extern "C" void MS_ABI impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    impl__DeactivateUI_COleClientItem__QEAAXXZ(pThis);
}

// Symbol: ?OnDeactivateUI@COleClientItem@@UEAAXH@Z
// COleClientItem::OnDeactivateUI(BOOL bUndoable) — retail 0x246f10:
//     if ([this+0x90] != 3) { OnChange(4 /*OLE_CHANGED_STATE*/, 3);
//                             [this+0x90] = 3; }              // 0x246f22
//     if (m_pView != NULL && m_pDocument->vftable[0xe0]() != NULL)
//         m_pView->ModifyStyle(WS_CLIPCHILDREN,
//                              [this+0xa0] & WS_CLIPCHILDREN, 0); // 0x246f82
//         // i.e. restores the clip-children bit saved by OnActivateUI
//     CFrameWnd *pMain = NULL, *pDocFrame = NULL;
//     if (OnGetWindowContext(&pMain, &pDocFrame, NULL)) {        // vftable 0x148
//         if (pMain->vftable[0x320]() == 1) {                    // 0x246fc0
//             pMain->vftable[0x318]([this+0xc0]);                // restore
//             pMain->[frame+0x1d0] |= 2; ...                     // 0x246ff1
//         }
//         if (pDocFrame) { pDocFrame->[frame+0x1d0] |= 2; ... }  // 0x247031
//     }
//     bUndoable is not read anywhere in the body.
// Left as generated: item state, saved style, m_pView and frame-hook pointers
// now have retail-tail storage, but the frame/view virtual dispatch is not
// compatible here; OpenMFC's OLE_* macros also use different state numbering.
// STUB: frame virtual dispatch (slots 0x318/0x320) has no retail-compatible vtable; OLE state numbering differs.
extern "C" void MS_ABI impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(
        COleClientItem* pThis, int bUndoable) {
    (void)pThis; (void)bUndoable;
}

// Symbol: ?OnGetClipboardData@COleClientItem@@UEAAPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
// COleClientItem::OnGetClipboardData(BOOL, LPPOINT, LPSIZE) — transcribed from
// retail 0x248960:
//     void* p = ??2@YAPEAX_K@Z(0x60);          // operator new, 0x002840
//     COleDataSource* pDataSource =
//         p ? ??0COleDataSource@@QEAA@XZ(p) : NULL;  // ctor at 0x252050
//     GetClipboardData(pDataSource, bIncludeLink, lpOffset, lpSize); // 0x248b10
//         // ?GetClipboardData@COleClientItem@@QEAAXPEAVCOleDataSource@@H
//         //  PEAUtagPOINT@@PEAUtagSIZE@@@Z, confirmed by RVA lookup
//     return pDataSource;                               // 0x2489b7
// The GetClipboardData call site is followed by a `nop` (0x2489b6), i.e. it
// sits inside a try region; the handler funclet was not decoded, so nothing is
// claimed about it here.  Deviations: retail tolerates a failed allocation and
// calls GetClipboardData with NULL, whereas OpenMFC's operator new throws
// instead of returning NULL.
extern "C" COleDataSource* MS_ABI impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, int bIncludeLink, POINT* lpOffset, SIZE* lpSize) {
    if (!pThis) return nullptr;
    COleDataSource* pDataSource = new COleDataSource();
    impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, pDataSource, bIncludeLink, lpOffset, lpSize);
    return pDataSource;
}

// Symbol: ?OnGetClipRect@COleClientItem@@MEAAXAEAVCRect@@@Z
// COleClientItem::OnGetClipRect(CRect&).  This symbol has no RVA in the map,
// but slot 0x120 of the COleClientItem vftable (.rdata 0x329c48) points at
// 0x244b70, and XOleIPSite::GetWindowContext (0x248341) calls exactly that
// slot to fill the caller's clip rectangle.  The body at 0x244b70 is three
// instructions:
//     mov 0x98(%rcx),%rcx      ; m_pView
//     mov 0x40(%rcx),%rcx      ; m_pView->m_hWnd
//     jmp *GetClientRect       ; GetClientRect(hWnd, &rClipRect)
// (the RVA map names 0x244b70 after COleDocObjectItem::OnGetItemPosition,
// which the linker folded with it; the name carries no meaning here.)
// Deviation: the retail m_pView pointer is now represented at +0x98 and is
// tried first. If it is unset, this implementation falls back to the item's
// control-site window and then its in-place object's window; with neither
// available it empties the rectangle instead of making retail's unchecked
// GetClientRect call.
extern "C" void MS_ABI impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(
        COleClientItem* pThis, CRect& rClipRect) {
    rClipRect.SetRectEmpty();
    if (!pThis) return;

    const auto* retail = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(pThis);
    HWND hWnd = retail->m_pView ? retail->m_pView->GetSafeHwnd() : nullptr;
    if (!hWnd && pThis->AuxiliaryState().site) {
        CWnd* pSiteWnd = pThis->AuxiliaryState().site->GetWindow();
        if (pSiteWnd) hWnd = pSiteWnd->GetSafeHwnd();
    }
    if (!hWnd && pThis->AuxiliaryState().inPlaceObject) {
        if (FAILED(pThis->AuxiliaryState().inPlaceObject->GetWindow(&hWnd))) hWnd = nullptr;
    }
    if (hWnd) ::GetClientRect(hWnd, static_cast<RECT*>(rClipRect));
}
void COleClientItem::OnGetClipRect(CRect& clip) {
    impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(this, clip);
}

// Symbol: ?OnGetWindowContext@COleClientItem@@MEAAHPEAPEAVCFrameWnd@@0PEAUtagOIFI@@@Z
extern "C" BOOL MS_ABI impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
    COleClientItem* item, CFrameWnd** mainFrame, CFrameWnd** docFrame, OLEINPLACEFRAMEINFO* info) {
    if (!mainFrame || !docFrame) return FALSE;
    CWnd* view = item ? item->m_retailTail.m_pView : nullptr;
    *mainFrame = view ? view->GetTopLevelFrame() : nullptr;
    *docFrame = nullptr;
    if (!*mainFrame) return FALSE;

    auto* parent = view->GetParentFrame();
    if (parent != *mainFrame) *docFrame = parent;
    if (info) {
        info->hwndFrame = (*mainFrame)->GetSafeHwnd();
        info->fMDIApp = *docFrame != nullptr;
        info->haccel = nullptr;
        info->cAccelEntries = 0;
    }
    return TRUE;
}
BOOL COleClientItem::OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, OLEINPLACEFRAMEINFO* info) {
    return impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
        this, frame, document, info);
}

// Symbol: ?OnInsertMenus@COleClientItem@@UEAAXPEAVCMenu@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" void MS_ABI impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z(
    COleClientItem* item, CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (item) item->COleClientItem::OnInsertMenus(shared, widths);
}

void COleClientItem::OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (!widths) return;
    widths->width[0] = widths->width[2] = widths->width[4] = 0;
    if (!shared || !shared->m_hMenu) return;
    COleClientItem::OnRemoveMenus(shared);
    auto source = GetOleMenuResource(GetDocument(), false);
    if (!source) return;
    auto& menu = GetClientItemState(this, true)->mergedMenus[shared->m_hMenu];
    menu.source = std::move(source);
    impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(
        shared->m_hMenu, menu.source.get(), widths->width, 0, FALSE);
}

// Symbol: ?OnRemoveMenus@COleClientItem@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z(
    COleClientItem* item, CMenu* shared) {
    if (item) item->COleClientItem::OnRemoveMenus(shared);
}

void COleClientItem::OnRemoveMenus(CMenu* shared) {
    auto* state = GetClientItemState(this, false);
    if (!shared || !state) return;
    auto merge = state->mergedMenus.extract(shared->m_hMenu);
    if (merge.empty()) return;

    auto& menu = merge.mapped();
    if (menu.help) {
        for (int i = ::GetMenuItemCount(shared->m_hMenu) - 1; i >= 0; --i) {
            if (::GetSubMenu(shared->m_hMenu, i) == menu.help.get())
                ::RemoveMenu(shared->m_hMenu, i, MF_BYPOSITION);
        }
        menu.help.reset();
    }
    if (menu.source)
        impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(shared->m_hMenu, menu.source.get(), nullptr);
}

// Symbol: ?OnScrollBy@COleClientItem@@MEAAHVCSize@@@Z
// COleClientItem::OnScrollBy(CSize) — retail 0x246e90:
//     CSplitterWnd* pSplitter = CView::GetParentSplitter(m_pView, FALSE);
//                                                              // 0x246ea9
//     if (pSplitter != NULL)
//         return pSplitter->vftable[0x370](m_pView, sizeExtent, TRUE);
//                                                              // 0x246ec2
//     return m_pView->vftable[0x2e8](sizeExtent, TRUE);        // 0x246eeb
// i.e. it scrolls through the splitter when the view is in one and otherwise
// asks the view itself, in both cases with bDoScroll = TRUE. m_pView is now
// available in the checked retail tail overlay; the calls below use the local
// splitter/view thunks rather than retail's incompatible vtable byte offsets.
extern "C" int MS_ABI impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(
        COleClientItem* pThis, long long sizeExtent) {
    if (!pThis) return FALSE;
    const auto* retail = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(pThis);
    CView* pView = retail->m_pView;
    if (!pView) return FALSE;

    CSplitterWnd* pSplitter =
        impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(pView, FALSE);
    if (pSplitter) {
        return impl__DoScrollBy_CSplitterWnd__UEAAHPEAVCView__VCSize__H_Z(
            pSplitter, pView, sizeExtent, TRUE);
    }
    return impl__OnScrollBy_CView__UEAAHVCSize__H_Z(pView, sizeExtent, TRUE);
}

// Symbol: ?OnSetMenu@COleClientItem@@UEAAXPEAVCMenu@@PEAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z(
    COleClientItem* item, CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    if (item) item->COleClientItem::OnSetMenu(shared, descriptor, activeWindow);
}

void COleClientItem::OnSetMenu(CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    auto* hook = m_retailTail.m_pInPlaceFrame;
    if (!hook || !hook->m_pFrameWnd || !hook->m_pFrameWnd->m_hWnd) return;
    auto* frame = hook->m_pFrameWnd;
    auto* document = m_retailTail.m_pInPlaceDoc;
    auto& menus = hook->m_retailTail;
    const HMENU menu = shared ? shared->m_hMenu : nullptr;
    if (menu) {
        if (document && document->m_pFrameWnd != frame->GetActiveFrame()) return;
        m_retailTail.m_hWndServer = activeWindow;
        if (!std::exchange(menus.m_bSharedMenuInstalled, TRUE))
            menus.m_hOriginalMenu = ::GetMenu(frame->m_hWnd);
        frame->OnUpdateFrameMenu(menu);
    } else if (std::exchange(menus.m_bSharedMenuInstalled, FALSE)) {
        m_retailTail.m_hWndServer = nullptr;
        const HMENU original = std::exchange(menus.m_hOriginalMenu, nullptr);
        if (original) frame->OnUpdateFrameMenu(original);
        else {
            ::SetMenu(frame->m_hWnd, nullptr);
            ::DrawMenuBar(frame->m_hWnd);
        }
    }

    ::OleSetMenuDescriptor(descriptor, frame->m_hWnd, activeWindow, nullptr, nullptr);
    if (document && document->m_pFrameWnd && document->m_pFrameWnd->m_hWnd)
        ::OleSetMenuDescriptor(descriptor, document->m_pFrameWnd->m_hWnd, activeWindow, nullptr, nullptr);
}

// Symbol: ?OnUpdateFrameTitle@COleClientItem@@UEAAHXZ
// No separate RVA for this symbol is resolved in either export map. In the
// ANSI twin, the COleClientItem vftable slot 0x170 at RVA 0x329c48 (mfc140)
// points to the folded body at RVA 0x007260 (mfc140), `xor %eax,%eax; ret`;
// COleFrameHook::OnUpdateFrameTitle (entry RVA 0x246790 (mfc140)) confirms the
// slot. The base implementation is an unconditional FALSE. This exact
// constant-return body is retained as a stub under the campaign metric; no
// mfc140u address is inferred from the ANSI addresses.
extern "C" int MS_ABI impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ(
        COleClientItem* pThis) {
    (void)pThis;
    return FALSE;   // retail: xor %eax,%eax; ret
}

// Symbol: ?ReactivateAndUndo@COleClientItem@@QEAAHXZ
// Retail entry: RVA 0x247690 (mfc140.dll, ANSI twin; the --u symbol lookup did
// not resolve). Retail queries m_lpObject for IOleInPlaceObject, calls
// ReactivateAndUndo and releases it; a nonnegative HRESULT returns TRUE,
// otherwise the item closes with OLECLOSE_SAVEIFDIRTY and returns FALSE. The
// local body follows that behavior with null guards, but cannot store retail's
// m_scLast at item+0x60 because that field is absent from the OpenMFC class.
extern "C" int MS_ABI impl__ReactivateAndUndo_COleClientItem__QEAAHXZ(
        COleClientItem* pThis) {
    if (!pThis) return FALSE;

    IOleInPlaceObject* pInPlace = nullptr;
    if (pThis->m_lpObject) {
        pThis->m_lpObject->QueryInterface(IID_IOleInPlaceObject,
                                          reinterpret_cast<void**>(&pInPlace));
    }
    if (pInPlace) {
        HRESULT hr = pInPlace->ReactivateAndUndo();
        pInPlace->Release();
        if (SUCCEEDED(hr)) return TRUE;
    }
    pThis->Close(OLECLOSE_SAVEIFDIRTY);
    return FALSE;
}

// Symbol: ?ReadItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
// COleClientItem::ReadItem(CArchive&) — transcribed from retail 0x244680, a
// four-instruction dispatcher:
//     if (m_pDocument->[doc+0x1c0] != 0)  // the document's compound-file
//                                         // flag: the branch picks the
//                                         // compound reader over the flat one
//         ReadItemCompound(ar);            // jmp 0x2441e0
//     else
//         ReadItemFlat(ar);                // jmp 0x243d50
extern "C" void MS_ABI impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile) {
        impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    } else {
        impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    }
}

// Symbol: ?ReadItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    auto* doc = pThis->GetDocument();
    if (ar.m_bForceFlat) {
        impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
        pThis->m_dwItemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(pThis);
        IStorage* dest = nullptr;
        CheckStorage(CreateSubstorage(pThis, &dest));
        Owner<IStorage> child(dest);
        CheckStorage(SaveObject(pThis, dest, false));
        CheckStorage(LoadObject(pThis, dest, nullptr));
        return;
    }
    if (!doc || !doc->m_lpRootStg) AfxThrowOleException(STG_E_INVALIDPOINTER);
    WCHAR name[32];
    FormatClientItemName(name, _countof(name), pThis->m_dwItemNumber);
    IStorage* storage = nullptr;
    CheckStorage(doc->m_lpRootStg->OpenStorage(name, nullptr, STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE |
                                              STGM_READWRITE, nullptr, 0, &storage));
    Owner<IStorage> child(storage);
    CheckStorage(LoadObject(pThis, storage, nullptr));
}

// Symbol: ?ReadItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    ILockBytes* backing = nullptr;
    CheckStorage(::CreateILockBytesOnHGlobal(nullptr, TRUE, &backing));
    Owner<ILockBytes> bytes(backing);
    ReadStorageBytes(ar, backing);
    IStorage* storage = nullptr;
    CheckStorage(::StgOpenStorageOnILockBytes(backing, nullptr, STGM_READWRITE | STGM_SHARE_EXCLUSIVE,
                                             nullptr, 0, &storage));
    Owner<IStorage> root(storage);
    CheckStorage(LoadObject(pThis, storage, backing));
}

// Symbol: ?Release@COleClientItem@@UEAAXW4tagOLECLOSE@@@Z
// Retail entry: RVA 0x242b00 (mfc140.dll, ANSI twin; the --u symbol lookup did
// not resolve). It clears m_scLast, tears down IViewObject advise state,
// unadvises and closes/releases m_lpObject, releases m_lpStorage and
// m_lpLockBytes, and releases its in-place frame hooks. OpenMFC also releases
// its cached link and in-place object.
extern "C" void MS_ABI impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z(
        COleClientItem* pThis, unsigned long dwCloseOption) {
    if (pThis) pThis->COleClientItem::Release(static_cast<OLECLOSE>(dwCloseOption));
}

//=============================================================================
// COleClientItem nested COM interface implementations — XOleClientSite,
// XAdviseSink, XOleIPSite.
//
// Retail disassemblies in this section show the nested interface subobjects at
// item+0xd8 (XOleClientSite), item+0xe0 (XAdviseSink), and item+0xe8
// (XOleIPSite); these offsets are from mfc140.dll (ANSI twin) where noted, not
// Unicode-image addresses. Many methods recover the owner by subtracting that
// subobject offset and establish module state; some methods (for example
// GetContainer and ContextSensitiveHelp) have no such prologue.
//
// The legacy vftable addresses 0x329b80 and 0x329e20 and associated body RVAs
// discussed below belong to mfc140.dll (ANSI twin), not mfc140u.dll.
//=============================================================================

// Symbol: ?CanInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x249d20 (mfc140u). After the module-state prologue it
// dispatches CanActivate through vtable byte offset 0x128, returning S_OK when
// true and S_FALSE otherwise.
extern "C" long MS_ABI impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    return item->CanActivate() ? S_OK : S_FALSE;
}

// Symbol: ?ContextSensitiveHelp@XOleIPSite@COleClientItem@@UEAAJH@Z
// COleClientItem::XOleIPSite::ContextSensitiveHelp(BOOL) — retail mfc140u 0x249cf0.
// This one has no module-state prologue; the whole body is:
//     COleFrameHook* pFrame = pThis->[item+0xa8];   // mov -0x40(%rcx),%rcx
//     if (pFrame == NULL) return E_UNEXPECTED;      // 0x8000ffff
//     return (pFrame + 0x80)->vftable[0x20](fEnterMode);
//         // a tail jump into the frame hook's own embedded interface,
//         // IOleWindow::ContextSensitiveHelp at slot 4
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* part, BOOL entering) {
    if (!part) return E_UNEXPECTED;
    auto* item = reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    auto* hook = item->m_retailTail.m_pInPlaceFrame;
    return hook ? hook->m_retailTail.m_xOleInPlaceFrame.ContextSensitiveHelp(entering)
                : E_UNEXPECTED;
}

// Symbol: ?DeactivateAndUndo@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x24a210 (mfc140u). It dispatches the item's
// OnDeactivateAndUndo virtual at vtable byte offset 0x108, then returns S_OK.
// The +0xe8 owner offset is represented; the local OnDeactivateAndUndo thunk
// is called, omitting retail's unavailable module-state prologue.
extern "C" long MS_ABI impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(item);
    return S_OK;
}

// Symbol: ?DiscardUndoState@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x24a1b0 (mfc140u). It dispatches OnDiscardUndoState at
// vtable byte offset 0x100 and then returns S_OK. The +0xe8 owner offset is
// represented and the local callback thunk is used; retail module-state setup
// is omitted and this raw part has no installed interface vtable.
extern "C" long MS_ABI impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDiscardUndoState_COleClientItem__MEAAXXZ(item);
    return S_OK;
}

// Symbol: ?GetContainer@XOleClientSite@COleClientItem@@UEAAJPEAPEAUIOleContainer@@@Z
// The document's GetContainer returns an owned reference for the caller.
extern "C" long MS_ABI impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(
    void* part, IOleContainer** container) {
    if (!container) return E_POINTER;
    *container = nullptr;
    if (!part) return E_UNEXPECTED;
    const auto* item = reinterpret_cast<const COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    auto* document = static_cast<COleDocument*>(item->m_pDocument);
    if (!document) return E_UNEXPECTED;
    *container = document->GetContainer();
    return *container ? S_OK : E_NOINTERFACE;
}

// Symbol: ?GetMoniker@XOleClientSite@COleClientItem@@UEAAJKKPEAPEAUIMoniker@@@Z
// Retail composes the document moniker with an item moniker for its full name.
extern "C" long MS_ABI impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(
    void* part, DWORD assign, DWORD which, IMoniker** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    if (!part) return E_FAIL;
    auto* item = reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    auto* document = static_cast<COleDocument*>(item->m_pDocument);
    if (!document) return E_FAIL;
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    const auto release = [](IMoniker* moniker) { moniker->Release(); };
    using Moniker = std::unique_ptr<IMoniker, decltype(release)>;

    if (which == OLEWHICHMK_CONTAINER) {
        *result = document->GetMoniker(static_cast<OLEGETMONIKER>(assign));
    } else if (which == OLEWHICHMK_OBJFULL) {
        auto* site = static_cast<IOleClientSite*>(part);
        IMoniker* name = nullptr;
        site->GetMoniker(assign, OLEWHICHMK_CONTAINER, &name);
        Moniker container(name, release);
        name = nullptr;
        site->GetMoniker(assign, OLEWHICHMK_OBJREL, &name);
        Moniker relative(name, release);
        if (container && relative) ::CreateGenericComposite(container.get(), relative.get(), result);
    } else if (which == OLEWHICHMK_OBJREL && document->IsKindOf(RUNTIME_CLASS(COleLinkingDoc))) {
        auto* container = document->GetMoniker(static_cast<OLEGETMONIKER>(assign));
        if (!container) return E_FAIL;
        container->Release();

        auto* itemState = GetClientItemState(item, true);
        if (assign == OLEGETMONIKER_UNASSIGN) {
            itemState->monikerAssigned = 0;
            return E_FAIL;
        }
        if (assign != OLEGETMONIKER_TEMPFORUSER && assign != OLEGETMONIKER_FORCEASSIGN &&
            (assign != OLEGETMONIKER_ONLYIFTHERE || !itemState->monikerAssigned)) return E_FAIL;

        if (item->GetObject()) EnsureItemNumber(item);
        wchar_t name[21];
        impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(item, name);
        if (SUCCEEDED(::CreateItemMoniker(L"\\", name, result)) && *result &&
            assign != OLEGETMONIKER_TEMPFORUSER && !itemState->monikerAssigned && item->GetObject()) {
            itemState->monikerAssigned = 1;
            item->GetObject()->SetMoniker(OLEWHICHMK_OBJREL, *result);
            if (item->m_pDocument) item->m_pDocument->SetModifiedFlag(TRUE);
        }
    }
    return *result ? S_OK : E_FAIL;
}

// Symbol: ?GetWindow@XOleIPSite@COleClientItem@@UEAAJPEAPEAUHWND__@@@Z
// COleClientItem::XOleIPSite::GetWindow(HWND*) — retail entry RVA 0x248100
// (mfc140.dll, ANSI twin). With no module-state prologue, it checks phwnd,
// reads m_pView from outer item+0x98, writes that view's HWND (or NULL), and
// returns S_OK for a non-null HWND or E_FAIL otherwise. Both offsets are
// pinned in RetailCOleClientItemLayout; the local tail view pointer is used.
extern "C" long MS_ABI impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(
        void* pThisItf, HWND* phwnd) {
    if (!phwnd) return E_POINTER;
    *phwnd = nullptr;
    if (!pThisItf) return E_FAIL;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    const auto* item = reinterpret_cast<const openmfc::detail::olecore::RetailCOleClientItemLayout*>(
        part - offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    CView* pView = item->m_pView;
    *phwnd = pView ? pView->GetSafeHwnd() : nullptr;
    return *phwnd ? S_OK : E_FAIL;
}

// Symbol: ?GetWindowContext@XOleIPSite@COleClientItem@@UEAAJPEAPEAUIOleInPlaceFrame@@PEAPEAUIOleInPlaceUIWindow@@PEAUtagRECT@@2PEAUtagOIFI@@@Z
extern "C" HRESULT MS_ABI impl__GetWindowContext_XOleIPSite_COleClientItem__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
    void* part, IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document,
    RECT* position, RECT* clip, OLEINPLACEFRAMEINFO* info) {
    if (!part) return E_UNEXPECTED;
    auto* site = static_cast<COleClientItem::XOleIPSite*>(part);
    return site->COleClientItem::XOleIPSite::GetWindowContext(frame, document, position, clip, info);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindowContext(
    IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document, RECT* position,
    RECT* clip, OLEINPLACEFRAMEINFO* info) {
    if (frame) *frame = nullptr;
    if (document) *document = nullptr;
    if (!frame || !document || !position || !clip || !info) return E_POINTER;
    auto* item = reinterpret_cast<COleClientItem*>(reinterpret_cast<BYTE*>(this) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));

    try {
        openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
        CRect bounds(0, 0, 0, 0);
        item->OnGetItemPosition(bounds);
        *position = *static_cast<RECT*>(bounds);
        item->OnGetClipRect(bounds);
        *clip = *static_cast<RECT*>(bounds);

        CFrameWnd* mainFrame = nullptr;
        CFrameWnd* docFrame = nullptr;
        if (!item->OnGetWindowContext(&mainFrame, &docFrame, info) || !mainFrame)
            return E_UNEXPECTED;

        auto& mainHook = item->m_retailTail.m_pInPlaceFrame;
        auto& docHook = item->m_retailTail.m_pInPlaceDoc;
        if (!mainHook) mainHook = new COleFrameHook(mainFrame, item);
        if (docFrame && !docHook) docHook = new COleFrameHook(docFrame, item);
        mainHook->m_retailTail.m_hAccelTable = info->haccel;

        auto& framePart = mainHook->m_retailTail.m_xOleInPlaceFrame;
        framePart.AddRef();
        *frame = &framePart;
        if (docFrame) {
            auto& docPart = docHook->m_retailTail.m_xOleInPlaceFrame;
            docPart.AddRef();
            *document = &docPart;
        }
        return S_OK;
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

// Symbol: ?OnClose@XAdviseSink@COleClientItem@@UEAAXXZ
// Retail entry: RVA 0x247c30 (mfc140u). After the module-state prologue it
// dispatches OnChange(2, 0). The +0xe0 part offset is represented, but its
// vtable is not installed and retail module state has no compatible backing.
extern "C" void MS_ABI impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(
        void* pThisItf) {
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(2), 0);
}

// Symbol: ?OnDataChange@XAdviseSink@COleClientItem@@UEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
// COleClientItem::XAdviseSink::OnDataChange(FORMATETC*, STGMEDIUM*) — retail
// 0x245f70, after the module-state prologue, is one call:
//     pThis->OnDataChange(lpFormatEtc, lpStgMedium);   // vftable 0x1a8
// For the base class that virtual is 0x002820 (`ret`), so nothing happens; a
// derived override is lost because this raw interface part is not installed as
// a usable callback, and its module-state prologue cannot be reproduced.
// STUB: retail dispatches the item virtual OnDataChange (slot 0x1a8), which OpenMFC does not declare virtual, so client overrides are unreachable.
extern "C" void MS_ABI impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        void* pThisItf, FORMATETC* lpFormatEtc, STGMEDIUM* lpMedium) {
    (void)pThisItf; (void)lpFormatEtc; (void)lpMedium;
}

// Symbol: ?OnInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x2481b0 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnActivate at vtable byte offset 0x130 and then returns S_OK.
extern "C" long MS_ABI impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    item->OnActivate();
    return S_OK;
}

// Symbol: ?OnInPlaceDeactivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x248590 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnDeactivate at vtable byte offset 0x140 and then returns S_OK.
extern "C" long MS_ABI impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    openmfc::detail::CmdTargetModuleScope state(item->m_pModuleState);
    item->OnDeactivate();
    ReleaseFrameHook(item->m_retailTail.m_pInPlaceFrame);
    ReleaseFrameHook(item->m_retailTail.m_pInPlaceDoc);
    item->m_retailTail.m_pView = nullptr;
    return S_OK;
}

// Symbol: ?OnPosRectChange@XOleIPSite@COleClientItem@@UEAAJPEBUtagRECT@@@Z
// COleClientItem::XOleIPSite::OnPosRectChange(LPCRECT) — retail 0x2486b0,
// after the module-state prologue:
//     CRect rect(0,0,0,0); CopyRect(&rect, lprcPosRect);       // 0x2486fa
//     pThis->OnChangeItemPosition(rect);   // vftable byte 0x150 (0x2472c0)
//     return S_OK;                         // xor %eax,%eax at 0x248718
// (the BOOL the virtual returns is discarded.) The wrapper calls the local
// OnChangeItemPosition thunk and returns S_OK; it omits retail module-state
// setup, and the raw interface part is not installed.
extern "C" long MS_ABI impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(
        void* pThisItf, const RECT* lprcPosRect) {
    if (!pThisItf) return E_UNEXPECTED;
    if (!lprcPosRect) return E_POINTER;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    CRect rect = *lprcPosRect;
    impl__OnChangeItemPosition_COleClientItem__MEAAHAEBVCRect___Z(item, &rect);
    return S_OK;
}

// Symbol: ?OnRename@XAdviseSink@COleClientItem@@UEAAXPEAUIMoniker@@@Z
// COleClientItem::XAdviseSink::OnRename(IMoniker*).  This symbol has no RVA in
// the map, but slot 5 of the XAdviseSink vftable (.rdata 0x329b80, the table
// whose slot 3 is XAdviseSink::OnDataChange at 0x245f70) holds 0x002820, whose
// entire body is `ret`.  Unlike its four siblings on the same interface it does
// not even take the module state — it is an empty function that ignores the
// moniker.  Transcribed exactly.  (0x002820 is an identical-code-folded body
// the RVA map names after CRichEditDoc::UpdateModifiedFlag; the name carries no
// meaning here.)
extern "C" void MS_ABI impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(
        void* pThisItf, IMoniker* pmk) {
    (void)pThisItf; (void)pmk;
}

// Symbol: ?OnSave@XAdviseSink@COleClientItem@@UEAAXXZ
// Retail entry: RVA 0x246040 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnChange(1, 0). The +0xe0 owner offset is represented, but the
// interface part and retail module-state backing are not installed.
extern "C" void MS_ABI impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(
        void* pThisItf) {
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(1), 0);
}

// Symbol: ?OnShowWindow@XOleClientSite@COleClientItem@@UEAAJH@Z
// Retail entry: RVA 0x245e70 (mfc140.dll, ANSI twin; --u lookup unresolved).
// Unless item state at +0x90 is 3 or 4, it sets state to 2 when fShow is true
// or 1 otherwise, sends OnChange(4, newState) when the value changes, and
// returns S_OK. The tail overlay now models both the part offset and state.
// Deviation: the local CObject-derived base has no retail module-state field,
// so this performs the callback without retail's module-state prologue.
extern "C" long MS_ABI impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fShow) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<openmfc::detail::olecore::RetailCOleClientItemLayout*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    const int oldState = item->m_nItemState;
    if (oldState == 3 || oldState == 4) return S_OK;

    const int newState = fShow ? 2 : 1;
    if (newState != oldState) {
        impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
            reinterpret_cast<COleClientItem*>(item),
            static_cast<OLE_NOTIFICATION>(4), static_cast<unsigned long>(newState));
        item->m_nItemState = newState;
    }
    return S_OK;
}

// Symbol: ?OnUIActivate@XOleIPSite@COleClientItem@@UEAAJXZ
// Retail entry: RVA 0x248210 (mfc140.dll, ANSI twin; --u lookup unresolved).
// It dispatches OnActivateUI at vtable byte offset 0x138 and then returns S_OK.
// The owner offset is represented, but the nested interface part and retail
// module-state backing are not installed.
extern "C" long MS_ABI impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnActivateUI_COleClientItem__UEAAXXZ(item);
    return S_OK;
}

// Symbol: ?OnUIDeactivate@XOleIPSite@COleClientItem@@UEAAJH@Z
// COleClientItem::XOleIPSite::OnUIDeactivate(BOOL fUndoable) — retail
// 0x248520, after the module-state prologue:
//     pThis->OnDeactivateUI(fUndoable);   // vftable byte 0x110 (0x246f10)
//     return S_OK;                        // xor %eax,%eax at 0x24855f
// The wrapper dispatches OnDeactivateUI through the local thunk and returns
// S_OK. Retail module-state setup is omitted, and the raw interface part is not
// installed.
extern "C" long MS_ABI impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fUndoable) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(item, fUndoable);
    return S_OK;
}

// Symbol: ?OnViewChange@XAdviseSink@COleClientItem@@UEAAXKJ@Z
// COleClientItem::XAdviseSink::OnViewChange(DWORD aspect, LONG lindex) —
// retail 0x245fe0, after the module-state prologue, is one call:
//     pThis->OnChange(OLE_CHANGED /*0*/, aspect);  // vftable 0x0e8,
//                                                  // edx=0, r8d=aspect
// lindex is not read. The wrapper dispatches OnChange(0, aspect) through its
// local thunk; retail module-state setup is omitted and the raw part is not
// installed as a usable interface.
extern "C" void MS_ABI impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(
        void* pThisItf, unsigned long aspect, long lindex) {
    (void)lindex;
    if (!pThisItf) return;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xAdviseSinkVftable));
    impl__OnChange_COleClientItem__UEAAXW4OLE_NOTIFICATION__K_Z(
        item, static_cast<OLE_NOTIFICATION>(0), aspect);
}

// Symbol: ?RequestNewObjectLayout@XOleClientSite@COleClientItem@@UEAAJXZ
// The symbol has no separate RVA in either export map. In mfc140.dll (ANSI
// twin), XOleClientSite vftable slot 8 points to RVA 0x00f540 (mfc140), whose
// body unconditionally returns E_NOTIMPL and touches no item state. No owner
// recovery is needed for this behavior. The exact bare constant return remains
// a stub under the campaign metric; the ANSI address is not an mfc140u address.
extern "C" long MS_ABI impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;   // retail: mov $0x80004001,%eax; ret
}

// Symbol: ?SaveObject@XOleClientSite@COleClientItem@@UEAAJXZ
// Retail mfc140.dll (ANSI twin) entry RVA 0x245a90 obtains IPersistStorage,
// checks IsDirty, calls ole32!OleSave(persist, item storage, TRUE) when dirty,
// then SaveCompleted(NULL) on success and notifies the document. The storage
// pointer is backed by ClientItemState. Deviation: the document's retail virtual
// notification and module-state prologue are unavailable here. The --u lookup
// did not resolve this symbol; the OleSave IAT slot was verified with iat.py.
extern "C" long MS_ABI impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* pThis = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    if (!pThis->m_lpObject) return E_UNEXPECTED;

    IPersistStorage* pPersist = nullptr;
    HRESULT hr = pThis->m_lpObject->QueryInterface(
        IID_IPersistStorage, reinterpret_cast<void**>(&pPersist));
    if (FAILED(hr) || !pPersist) return FAILED(hr) ? hr : E_NOINTERFACE;

    hr = S_OK;
    if (pPersist->IsDirty() == S_OK) {
        ClientItemState* state = GetClientItemState(pThis, false);
        hr = ::OleSave(pPersist, state ? state->storage : nullptr, TRUE);
        if (SUCCEEDED(hr)) hr = pPersist->SaveCompleted(nullptr);
    }
    pPersist->Release();
    return hr;
}

// Symbol: ?Scroll@XOleIPSite@COleClientItem@@UEAAJUtagSIZE@@@Z
// Retail mfc140.dll (ANSI twin) entry RVA 0x2484a0 recovers the item from its
// +0xe8 part, calls OnScrollBy(CSize), and returns TRUE iff that callback
// returns FALSE. m_pView and the local OnScrollBy thunk are now modeled. The
// local callback omits the retail module-state prologue; the raw interface slot
// is not installed. The --u lookup did not resolve this symbol.
extern "C" long MS_ABI impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(
        void* pThisItf, long long sizeExtent) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleIPSiteVftable));
    const int bScrolled = impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(item, sizeExtent);
    return bScrolled ? 0 : 1;
}

// Symbol: ?ShowObject@XOleClientSite@COleClientItem@@UEAAJXZ
// Retail mfc140.dll RVA 0x245e20 dispatches OnShowItem from the +0xd8 part.
extern "C" long MS_ABI impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    if (!pThisItf) return E_UNEXPECTED;
    const auto* part = static_cast<const unsigned char*>(pThisItf);
    auto* item = reinterpret_cast<COleClientItem*>(
        const_cast<unsigned char*>(part) -
        offsetof(openmfc::detail::olecore::RetailCOleClientItemLayout, m_xOleClientSiteVftable));
    openmfc::detail::CmdTargetModuleScope module(item->m_pModuleState);
    item->OnShowItem();
    return S_OK;
}

namespace {
template<size_t Offset>
COleClientItem* ClientItemFromPart(void* part) {
    return reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) - Offset);
}

using ClientItemLayout = openmfc::detail::olecore::RetailCOleClientItemLayout;
constexpr size_t clientSiteOffset = offsetof(ClientItemLayout, m_xOleClientSiteVftable);
constexpr size_t adviseSinkOffset = offsetof(ClientItemLayout, m_xAdviseSinkVftable);
constexpr size_t inPlaceSiteOffset = offsetof(ClientItemLayout, m_xOleIPSiteVftable);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<clientSiteOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleClientSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<clientSiteOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleClientSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<clientSiteOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XAdviseSink::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<adviseSinkOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XAdviseSink::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<adviseSinkOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XAdviseSink::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<adviseSinkOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
        ClientItemFromPart<inPlaceSiteOffset>(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleIPSite::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ClientItemFromPart<inPlaceSiteOffset>(this));
}
ULONG STDMETHODCALLTYPE COleClientItem::XOleIPSite::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ClientItemFromPart<inPlaceSiteOffset>(this));
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetContainer(IOleContainer** container) {
    return impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(this, container);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, moniker);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::OnShowWindow(BOOL show) {
    return impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(this, show);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::RequestNewObjectLayout() {
    return impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::SaveObject() {
    return impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::ShowObject() {
    return impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnClose() {
    impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnDataChange(FORMATETC* format, STGMEDIUM* medium) {
    impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnRename(IMoniker* moniker) {
    impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(this, moniker);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnSave() {
    impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnViewChange(DWORD aspect, LONG index) {
    impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(this, aspect, index);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::CanInPlaceActivate() {
    return impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::ContextSensitiveHelp(BOOL entering) {
    return impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(this, entering);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DeactivateAndUndo() {
    return impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DiscardUndoState() {
    return impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindow(HWND* window) {
    return impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(this, window);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceActivate() {
    return impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceDeactivate() {
    return impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnPosRectChange(LPCRECT position) {
    return impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(this, position);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIActivate() {
    return impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIDeactivate(BOOL undoable) {
    return impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(this, undoable);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::Scroll(SIZE extent) {
    long long packedExtent;
    std::memcpy(&packedExtent, &extent, sizeof(extent));
    return impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(this, packedExtent);
}
