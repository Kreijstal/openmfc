// COleClientItem: an object of an OLE server in a container document. It creates,
// loads and saves the object, draws it and is the site that the server activates
// it in.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/OleClientCreation.h"
#include "detail/OlePrintDevice.h"
#include "detail/OleStorage.h"
#include "detail/RegcoreSupport.h"
#include "detail/VirtualCall.h"

#include <shlwapi.h>
#include <algorithm>
#include <memory>
#include <new>
#include <utility>

// ---- exports of other files that are called here ----
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT id, UINT type, UINT help);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" BOOL MS_ABI impl__AfxIsDescendant__YAHPEAUHWND____0_Z(HWND parent, HWND child);
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException* error);
extern "C" CSplitterWnd* MS_ABI impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(
    const CWnd* window, int anyState);

// ---- defined further down ----
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem* item);
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(COleClientItem* item);
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(const COleClientItem* item, GUID* clsid);
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(GUID& clsid);
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(
    const COleClientItem* item, wchar_t* buffer, unsigned int size);
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(
    COleClientItem* item, const RECT* position, const RECT* clip);
extern "C" int MS_ABI impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(
    COleClientItem* item, IOleCache** cache, DVTARGETDEVICE** device, unsigned long* connection);
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
    COleClientItem* item, STGMEDIUM* medium);
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
    COleClientItem* item, POINT* offset, SIZE* size, STGMEDIUM* medium);
extern "C" int MS_ABI impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(
    COleClientItem* item, STGMEDIUM* medium);
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
    COleClientItem* item, COleDataSource* source);
extern "C" void MS_ABI impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
    COleClientItem* item, COleDataSource* source, int includeLink, tagPOINT* offset, tagSIZE* size);
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(COleClientItem* item);
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(COleClientItem* item);
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive);
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive);
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive);
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(COleClientItem* item, CArchive& archive);

using namespace openmfc::detail::storage;
using openmfc::detail::CmdTargetModuleScope;

namespace {
constexpr UINT kIdFailedMemory = 0xF10A;        // AFX_IDP_FAILED_MEMORY_ALLOC
constexpr UINT kIdStaticObject = 0xF180;        // AFX_IDP_STATIC_OBJECT
constexpr UINT kIdFailedToConnect = 0xF181;     // AFX_IDP_FAILED_TO_CONNECT
constexpr UINT kIdFailedToLaunch = 0xF186;      // AFX_IDP_FAILED_TO_LAUNCH
constexpr DWORD kMenuBarKeepVisible = 1;        // AFX_MBV_KEEPVISIBLE
constexpr int kTempHide = 4;                    // CControlBar::tempHide
constexpr DWORD kSerializeVersion = 0x100;
constexpr UINT kItemNameLength = 32;            // "Embedding " and a number

enum ItemType : DWORD { otUnknown, otLink, otEmbedded, otStatic };   // OLE_OBJTYPE

// The members of the item that only matter while the object is active in place.
using InPlaceState = COleClientItem::RetailTailStorage;
InPlaceState& InPlace(COleClientItem* item) { return item->m_retailTail; }

void CheckOle(HRESULT result) {
    if (FAILED(result)) AfxThrowOleException(result);
}

CLIPFORMAT Format(const wchar_t* name) { return static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name)); }

// ---- storages ----
void ReleaseStorage(COleClientItem* item) {
    if (auto* storage = std::exchange(item->m_lpStorage, nullptr)) storage->Release();
    if (auto* bytes = std::exchange(item->m_lpLockBytes, nullptr)) bytes->Release();
}

void SetStorage(COleClientItem* item, Owner<IStorage> storage, Owner<ILockBytes> bytes) {
    ReleaseStorage(item);
    item->m_lpStorage = storage.release();
    item->m_lpLockBytes = bytes.release();
}

struct MemoryStorage {
    Owner<ILockBytes> bytes;
    Owner<IStorage> storage;

    MemoryStorage() {
        ILockBytes* newBytes = nullptr;
        IStorage* newStorage = nullptr;
        CheckOle(CreateMemoryStorage(&newBytes, &newStorage));
        bytes.reset(newBytes);
        storage.reset(newStorage);
    }
};

// The storage of an item in a compound file is a part of the document's storage.
Owner<IStorage> CreateItemStorage(COleClientItem* item) {
    COleDocument* document = item->GetDocument();
    if (!document) AfxThrowOleException(E_UNEXPECTED);
    if (!document->m_lpRootStg)
        CheckOle(::StgCreateDocfile(nullptr, STGM_DELETEONRELEASE | STGM_CREATE | STGM_READWRITE | STGM_TRANSACTED |
                                    STGM_SHARE_EXCLUSIVE, 0, &document->m_lpRootStg));
    WCHAR name[kItemNameLength];
    impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(item, name, kItemNameLength);
    IStorage* storage = nullptr;
    CheckOle(document->m_lpRootStg->CreateStorage(
        name, STGM_CREATE | STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE, 0, 0, &storage));
    return Owner<IStorage>(storage);
}

bool IsPartOfDocument(COleClientItem* item) {
    const COleDocument* document = item->GetDocument();
    return document && document->m_bCompoundFile && document->m_lpRootStg;
}
void DestroyItemStorage(COleClientItem* item) {
    if (!IsPartOfDocument(item)) return;
    WCHAR name[kItemNameLength];
    impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(item, name, kItemNameLength);
    item->GetDocument()->m_lpRootStg->DestroyElement(name);
}

bool IsDirty(IPersistStorage* object) { return object && object->IsDirty() == S_OK; }

// Saves the object to another storage; it goes on with its own one.
void SaveCopy(const COleClientItem* item, IStorage* target) {
    const auto object = Query<IPersistStorage>(item->m_lpObject);
    if (!object) {
        if (!item->m_lpStorage) AfxThrowOleException(E_NOINTERFACE);
        CheckOle(item->m_lpStorage->CopyTo(0, nullptr, nullptr, target));
        return CheckOle(target->Commit(STGC_DEFAULT));
    }
    const HRESULT result = ::OleSave(object.get(), target, FALSE);
    object->SaveCompleted(nullptr);
    CheckOle(result);
}

void WriteBytes(CArchive& archive, ILockBytes* bytes) {
    STATSTG status{};
    CheckOle(bytes->Stat(&status, STATFLAG_NONAME));
    if (status.cbSize.HighPart) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    const DWORD length = status.cbSize.LowPart;
    archive << length;
    BYTE buffer[0x4000];
    ULARGE_INTEGER position{};
    while (position.LowPart < length) {
        ULONG read = 0;
        const DWORD part = (std::min)(length - position.LowPart, static_cast<DWORD>(sizeof(buffer)));
        CheckOle(bytes->ReadAt(position, buffer, part, &read));
        if (!read) AfxThrowOleException(STG_E_READFAULT);
        archive.Write(buffer, read);
        position.LowPart += read;
    }
}

void ReadBytes(CArchive& archive, ILockBytes* bytes) {
    DWORD length = 0;
    archive >> length;
    BYTE buffer[0x4000];
    ULARGE_INTEGER position{};
    while (position.LowPart < length) {
        const UINT part = (std::min)(length - position.LowPart, static_cast<DWORD>(sizeof(buffer)));
        if (archive.Read(buffer, part) != part) AfxThrowArchiveException(CArchiveException::endOfFile, nullptr);
        ULONG written = 0;
        CheckOle(bytes->WriteAt(position, buffer, part, &written));
        if (written != part) AfxThrowOleException(STG_E_WRITEFAULT);
        position.LowPart += part;
    }
}

// Loads the object from the item's storage.
HRESULT LoadObject(COleClientItem* item) {
    if (!item->m_lpStorage) return E_INVALIDARG;
    IOleClientSite* site = item->GetClientSite();
    IOleObject* object = nullptr;
    HRESULT result = ::OleLoad(item->m_lpStorage, IID_IOleObject, site, reinterpret_cast<void**>(&object));
    if (SUCCEEDED(result) && !object) result = E_NOINTERFACE;
    if (SUCCEEDED(result)) item->m_lpObject = object;
    return result;
}

// ---- the object ----
// An object with its storage. An operation that replaces both keeps the old ones
// here until the new ones work.
class HeldObject {
public:
    explicit HeldObject(COleClientItem* item) : item_(item) { Exchange(); }
    ~HeldObject() {
        if (!item_) return;
        Exchange();   // the operation failed
        if (view_) view_->Release();
        if (object_) object_->Release();
        if (storage_) storage_->Release();
        if (bytes_) bytes_->Release();
    }
    HeldObject(const HeldObject&) = delete;
    HeldObject& operator=(const HeldObject&) = delete;

    // The item goes on with its new object.
    void ReleaseOld() {
        Exchange();
        item_->Release();
        Exchange();
        item_ = nullptr;
    }

private:
    void Exchange() {
        std::swap(object_, item_->m_lpObject);
        std::swap(view_, item_->m_lpViewObject);
        std::swap(connection_, item_->m_dwConnection);
        std::swap(storage_, item_->m_lpStorage);
        std::swap(bytes_, item_->m_lpLockBytes);
    }

    COleClientItem* item_;
    IOleObject* object_ = nullptr;
    IViewObject2* view_ = nullptr;
    DWORD connection_ = 0;
    IStorage* storage_ = nullptr;
    ILockBytes* bytes_ = nullptr;
};

// The object no longer notifies the item.
void Disconnect(COleClientItem* item) {
    if (auto* view = std::exchange(item->m_lpViewObject, nullptr)) {
        DWORD aspects = 0;
        IAdviseSink* sink = nullptr;
        view->GetAdvise(&aspects, nullptr, &sink);
        if (sink) sink->Release();
        view->SetAdvise(aspects, 0, nullptr);
        view->Release();
    }
    if (const DWORD connection = std::exchange(item->m_dwConnection, 0UL))
        if (item->m_lpObject) item->m_lpObject->Unadvise(connection);
}

void Unlock(COleClientItem* item) {
    if (item->m_bLocked && item->m_lpObject) ::OleLockRunning(item->m_lpObject, FALSE, TRUE);
    item->m_bLocked = FALSE;
}

void ReleaseObject(COleClientItem* item) {
    if (auto* object = std::exchange(item->m_lpObject, nullptr)) object->Release();
}

// Every way to create an object: a number, a storage and then one function of OLE.
template<class Create>
BOOL CreateObject(COleClientItem* item, OLERENDER render, CLIPFORMAT format, FORMATETC* given, Create create) {
    if (!item) return FALSE;
    if (item->m_lpObject) item->COleClientItem::Release();
    item->m_dwItemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
    item->GetItemStorage();
    FORMATETC simple{format, nullptr, DVASPECT_CONTENT, -1, static_cast<DWORD>(-1)};
    FORMATETC* const used = given ? given : format ? &simple : nullptr;
    HRESULT result = E_INVALIDARG;   // rendering of one format needs a format
    IOleClientSite* site = item->GetClientSite();
    if (used || render != OLERENDER_FORMAT)
        result = create(used, site, item->m_lpStorage, reinterpret_cast<void**>(&item->m_lpObject));
    return item->FinishCreate(result);
}

using CreateFromDataFunction = decltype(&::OleCreateFromData);
BOOL CreateObject(COleClientItem* item, COleDataObject* source, OLERENDER render, CLIPFORMAT format,
                  FORMATETC* given, CreateFromDataFunction create) {
    if (!source) return FALSE;
    const Owner<IDataObject> data(source->GetIDataObject(TRUE));
    if (!data) return FALSE;
    return CreateObject(item, render, format, given,
        [&](FORMATETC* used, IOleClientSite* site, IStorage* storage, void** object) {
            return create(data.get(), IID_IOleObject, render, used, site, storage, object);
        });
}

BOOL CreateFromClipboard(COleClientItem* item, OLERENDER render, CLIPFORMAT format, FORMATETC* given,
                         CreateFromDataFunction create) {
    COleDataObject source;
    return source.AttachClipboard() && CreateObject(item, &source, render, format, given, create);
}

// ---- windows ----
// The view that shows the item when nobody named one: the view with the focus or
// else the document's first one.
CView* FindView(COleClientItem* item) {
    COleDocument* document = item->GetDocument();
    CView* first = nullptr;
    POSITION position = document ? document->GetFirstViewPosition() : nullptr;
    const HWND focus = ::GetFocus();
    while (position) {
        CView* view = static_cast<CView*>(document->GetNextView(position));
        if (!view) continue;
        if (!first) first = view;
        if (focus && view->m_hWnd && (focus == view->m_hWnd || ::IsChild(view->m_hWnd, focus))) return view;
    }
    return first;
}

COleFrameHook* NotifyHook(const CFrameWnd* frame) {
    COleFrameHook* hook = nullptr;
    std::memcpy(&hook, frame->m_retailMiddle.m_pNotifyHook, sizeof(hook));
    return hook;
}
void SetNotifyHook(CFrameWnd* frame, COleFrameHook* hook) {
    std::memcpy(frame->m_retailMiddle.m_pNotifyHook, &hook, sizeof(hook));
}

void ConnectHook(COleFrameHook* hook) {
    if (hook && hook->GetFrameWnd()) SetNotifyHook(hook->GetFrameWnd(), hook);
}
void DisconnectHook(COleFrameHook* hook) {
    if (hook && hook->GetFrameWnd() && NotifyHook(hook->GetFrameWnd()) == hook) SetNotifyHook(hook->GetFrameWnd(), nullptr);
}
// The server may still hold the frame's interface.
void ReleaseHook(COleFrameHook*& member) {
    COleFrameHook* hook = std::exchange(member, nullptr);
    if (!hook) return;
    DisconnectHook(hook);
    hook->m_pActiveItem = nullptr;
    impl__InternalRelease_CCmdTarget__QEAAKXZ(hook);
}

void ChangeState(COleClientItem* item, int state) {
    if (InPlace(item).m_nItemState == state) return;
    item->OnChange(OLE_CHANGED_STATE, state);
    InPlace(item).m_nItemState = state;
}

// While the user interface is active the view does not paint over the object.
void ClipView(COleClientItem* item, bool clip) {
    auto& state = InPlace(item);
    if (!state.m_pView) return;
    if (clip) state.m_dwContainerStyle = state.m_pView->GetStyle();
    if (!(state.m_dwContainerStyle & WS_CLIPCHILDREN))
        CWnd::ModifyStyle(state.m_pView->m_hWnd, clip ? 0 : WS_CLIPCHILDREN, clip ? WS_CLIPCHILDREN : 0, 0);
}

// A server that failed has not told the item that the object is not active any more.
void FinishDeactivation(COleClientItem* item) {
    if (InPlace(item).m_nItemState == OLE_ACTIVE_UI) item->OnDeactivateUI(FALSE);
    if (InPlace(item).m_nItemState == OLE_ACTIVE) item->OnDeactivate();
}

// ---- menus ----
HMENU ContainerMenu(COleClientItem* item) {
    COleDocument* document = item->GetDocument();
    CDocTemplate* source = document ? document->GetDocTemplate() : nullptr;
    return source ? source->m_hMenuInPlace : nullptr;
}

// ---- interface parts ----
template<class Part> COleClientItem* OwnerOf(void* part);
template<> COleClientItem* OwnerOf<COleClientItem::XOleClientSite>(void* part) {
    return reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) - offsetof(COleClientItem, m_retailTail.m_xOleClientSite));
}
template<> COleClientItem* OwnerOf<COleClientItem::XAdviseSink>(void* part) {
    return reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) - offsetof(COleClientItem, m_retailTail.m_xAdviseSink));
}
template<> COleClientItem* OwnerOf<COleClientItem::XOleIPSite>(void* part) {
    return reinterpret_cast<COleClientItem*>(static_cast<BYTE*>(part) - offsetof(COleClientItem, m_retailTail.m_xOleIPSite));
}

// Runs a call of the server in the state of the item's module. No exception may
// get into the server; the item's functions don't say more than that they failed.
template<class Part, class Action>
HRESULT ServerCall(void* part, Action action) {
    if (!part) return E_UNEXPECTED;
    COleClientItem* item = OwnerOf<Part>(part);
    CmdTargetModuleScope state(item->m_pModuleState);
    try {
        return action(item);
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    }
}
template<class Action> HRESULT SiteCall(void* part, Action action) {
    return ServerCall<COleClientItem::XOleClientSite>(part, action);
}
template<class Action> void SinkCall(void* part, Action action) {
    ServerCall<COleClientItem::XAdviseSink>(part, [&](COleClientItem* item) { action(item); return S_OK; });
}
template<class Action> HRESULT InPlaceCall(void* part, Action action) {
    return ServerCall<COleClientItem::XOleIPSite>(part, action);
}

CSize UnpackSize(long long value) { return CSize(static_cast<int>(value), static_cast<int>(value >> 32)); }
long long PackSize(SIZE size) {
    long long value;
    static_assert(sizeof(value) == sizeof(size));
    std::memcpy(&value, &size, sizeof(value));
    return value;
}
} // namespace

//=============================================================================
// Construction
//=============================================================================
// Symbol: ??0COleClientItem@@QEAA@PEAVCOleDocument@@@Z
// COleClientItem::COleClientItem(COleDocument* pContainerDoc)
extern "C" void* MS_ABI impl___0COleClientItem__QEAA_PEAVCOleDocument___Z(
    void* storage, COleDocument* document) {
    return new (storage) COleClientItem(document);
}
// The application must not end while a server uses one of its items.
COleClientItem::COleClientItem(COleDocument* document) {
    if (document) document->AddItem(this);
    impl__AfxOleLockApp__YAXXZ();
}
COleClientItem::~COleClientItem() {
    // A server that keeps its object must not call an item that is gone.
    IOleObject* const object = m_lpObject;
    if (object) object->AddRef();
    COleClientItem::Release(OLECLOSE_NOSAVE);
    if (object) {
        if (m_dwRef > 1) object->SetClientSite(nullptr);
        object->Release();
    }
    if (COleDocument* document = GetDocument()) document->RemoveItem(this);
    RemoveClientItemState(this);
    impl__AfxOleUnlockApp__YAXXZ();
}
// COleDocObjectItem keeps more about itself there.
COleClientItem::Auxiliary& COleClientItem::AuxiliaryState() const {
    return GetClientItemState(const_cast<COleClientItem*>(this), true)->interfaces;
}

//=============================================================================
// Creation
//=============================================================================
// Symbol: ?CreateFromFile@COleClientItem@@QEAAHPEB_WAEBU_GUID@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateFromFile_COleClientItem__QEAAHPEB_WAEBU_GUID__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, const GUID& clsid,
        OLERENDER render, unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateObject(pThis, render, cfFormat, lpFormatEtc,
        [&](FORMATETC* format, IOleClientSite* site, IStorage* storage, void** object) {
            if (!lpszFileName) return E_INVALIDARG;
            return ::OleCreateFromFile(clsid, lpszFileName, IID_IOleObject, render, format, site, storage, object);
        });
}
// Symbol: ?CreateLinkFromFile@COleClientItem@@QEAAHPEB_WW4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateLinkFromFile_COleClientItem__QEAAHPEB_WW4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, const wchar_t* lpszFileName, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateObject(pThis, render, cfFormat, lpFormatEtc,
        [&](FORMATETC* format, IOleClientSite* site, IStorage* storage, void** object) {
            if (!lpszFileName) return E_INVALIDARG;
            return ::OleCreateLinkToFile(lpszFileName, IID_IOleObject, render, format, site, storage, object);
        });
}
// Symbol: ?CreateLinkFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateLinkFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateObject(pThis, pDataObject, render, cfFormat, lpFormatEtc, &::OleCreateLinkFromData);
}
// Symbol: ?CreateStaticFromData@COleClientItem@@QEAAHPEAVCOleDataObject@@W4tagOLERENDER@@GPEAUtagFORMATETC@@@Z
extern "C" int MS_ABI impl__CreateStaticFromData_COleClientItem__QEAAHPEAVCOleDataObject__W4tagOLERENDER__GPEAUtagFORMATETC___Z(
        COleClientItem* pThis, COleDataObject* pDataObject, OLERENDER render,
        unsigned short cfFormat, FORMATETC* lpFormatEtc) {
    return CreateObject(pThis, pDataObject, render, cfFormat, lpFormatEtc, &::OleCreateStaticFromData);
}
BOOL COleClientItem::CreateNewItem(REFCLSID clsid, OLERENDER render, CLIPFORMAT format, FORMATETC* given) {
    return CreateObject(this, render, format, given,
        [&](FORMATETC* used, IOleClientSite* site, IStorage* storage, void** object) {
            return ::OleCreate(clsid, IID_IOleObject, render, used, site, storage, object);
        });
}
BOOL COleClientItem::CreateFromData(COleDataObject* source, OLERENDER render, CLIPFORMAT format, FORMATETC* given) {
    return CreateObject(this, source, render, format, given, &::OleCreateFromData);
}
BOOL COleClientItem::CreateFromClipboard(OLERENDER render, CLIPFORMAT format, FORMATETC* given) {
    return ::CreateFromClipboard(this, render, format, given, &::OleCreateFromData);
}
BOOL COleClientItem::CreateLinkFromClipboard(OLERENDER render, CLIPFORMAT format, FORMATETC* given) {
    return ::CreateFromClipboard(this, render, format, given, &::OleCreateLinkFromData);
}
BOOL COleClientItem::CreateStaticFromClipboard(OLERENDER render, CLIPFORMAT format, FORMATETC* given) {
    return ::CreateFromClipboard(this, render, format, given, &::OleCreateStaticFromData);
}
// Symbol: ?CreateCloneFrom@COleClientItem@@QEAAHPEBV1@@Z
extern "C" int MS_ABI impl__CreateCloneFrom_COleClientItem__QEAAHPEBV1__Z(
        COleClientItem* pThis, const COleClientItem* pSrcItem) {
    if (!pThis || !pSrcItem || pSrcItem == pThis || !pSrcItem->m_lpObject) return FALSE;
    if (pThis->m_lpObject) pThis->COleClientItem::Release();
    pThis->m_dwItemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(pThis);
    pThis->GetItemStorage();
    try {
        SaveCopy(pSrcItem, pThis->m_lpStorage);
    } catch (CException* error) {
        pThis->m_scLast = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
        return FALSE;
    }
    pThis->m_nDrawAspect = pSrcItem->m_nDrawAspect;
    return pThis->FinishCreate(LoadObject(pThis));
}
// Symbol: ?FinishCreate@COleClientItem@@MEAAHJ@Z
extern "C" int MS_ABI impl__FinishCreate_COleClientItem__MEAAHJ_Z(
        COleClientItem* pThis, long hr) {
    if (!pThis) return FALSE;
    try {
        pThis->CheckGeneral(hr);
        if (!pThis->m_lpObject) pThis->CheckGeneral(E_NOINTERFACE);
        impl__UpdateItemType_COleClientItem__QEAAXXZ(pThis);
        if (!pThis->m_lpViewObject) pThis->m_lpViewObject = Query<IViewObject2>(pThis->m_lpObject).release();
        if (!pThis->m_lpViewObject) pThis->CheckGeneral(E_NOINTERFACE);
        // A picture never changes and has no server that wants to know its container.
        if (InPlace(pThis).m_nItemType != otStatic) {
            IAdviseSink* const sink = &InPlace(pThis).m_xAdviseSink;
            pThis->CheckGeneral(pThis->m_lpObject->Advise(sink, &pThis->m_dwConnection));
            pThis->m_lpViewObject->SetAdvise(DVASPECT_CONTENT, 0, sink);
            const auto* module = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
            const wchar_t* host = module && module->m_lpszCurrentAppName ? module->m_lpszCurrentAppName : L"";
            const COleDocument* document = pThis->GetDocument();
            const CString title = document ? document->m_strTitle : CString();
            pThis->m_lpObject->SetHostNames(host, title);
        }
        ::OleSetContainedObject(pThis->m_lpObject, TRUE);
        InPlace(pThis).m_nItemState = OLE_LOADED;
        return TRUE;
    } catch (CException* error) {
        pThis->Release();
        error->Delete();
        return FALSE;
    }
}
BOOL COleClientItem::FinishCreate(SCODE result) {
    return impl__FinishCreate_COleClientItem__MEAAHJ_Z(this, result);
}
// Symbol: ?GetNewItemNumber@COleClientItem@@QEAAKXZ
extern "C" DWORD MS_ABI impl__GetNewItemNumber_COleClientItem__QEAAKXZ(COleClientItem* item) {
    COleDocument* document = item ? item->GetDocument() : nullptr;
    if (!document) return 0;
    const auto used = [document](DWORD number) {
        POSITION position = document->GetStartPosition();
        while (const COleClientItem* other = document->GetNextClientItem(position))
            if (other->m_dwItemNumber == number) return true;
        return false;
    };
    DWORD number;
    do number = document->m_dwNextItemNumber++;
    while (!number || used(number));
    return number;
}
// Symbol: ?UpdateItemType@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__UpdateItemType_COleClientItem__QEAAXXZ(
    COleClientItem* pThis)
{
    if (!pThis || !pThis->m_lpObject) return;
    DWORD status = 0;
    if (Query<IOleLink>(pThis->m_lpObject)) InPlace(pThis).m_nItemType = otLink;
    else if (SUCCEEDED(pThis->m_lpObject->GetMiscStatus(DVASPECT_CONTENT, &status)) && !(status & OLEMISC_STATIC))
        InPlace(pThis).m_nItemType = otEmbedded;
    else InPlace(pThis).m_nItemType = otStatic;   // a picture has no class that could say something about it
}

//=============================================================================
// Data transfer
//=============================================================================
// Symbol: ?CanPaste@COleClientItem@@SAHXZ
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ() {
    const auto available = [](UINT format) { return ::IsClipboardFormatAvailable(format) != FALSE; };
    for (const UINT picture : {CF_METAFILEPICT, CF_DIB, CF_BITMAP})
        if (available(picture)) return TRUE;
    for (const wchar_t* object : {L"Embedded Object", L"Embed Source", L"FileName", L"FileNameW"})
        if (available(Format(object))) return TRUE;
    return available(Format(L"Native")) && available(Format(L"OwnerLink"));   // OLE 1
}
// Symbol: ?CanPasteLink@COleClientItem@@SAHXZ
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ() {
    for (const wchar_t* source : {L"Link Source", L"FileName", L"FileNameW", L"ObjectLink"})
        if (::IsClipboardFormatAvailable(Format(source))) return TRUE;
    return FALSE;
}
// Symbol: ?CanCreateFromData@COleClientItem@@SAHPEBVCOleDataObject@@@Z
extern "C" int MS_ABI impl__CanCreateFromData_COleClientItem__SAHPEBVCOleDataObject___Z(
        const COleDataObject* pDataObject) {
    if (!pDataObject) return FALSE;
    if (pDataObject->m_bClipboard) return impl__CanPaste_COleClientItem__SAHXZ();
    if (!pDataObject->m_lpDataObject) return FALSE;
    const HRESULT result = ::OleQueryCreateFromData(pDataObject->m_lpDataObject);
    return result == S_OK || result == OLE_S_STATIC;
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
    const auto cache = [&](LPCWSTR name) {
        try {
            pDataSource->CacheData(Format(name), &medium, nullptr);
        } catch (...) {
            ::ReleaseStgMedium(&medium);
            throw;
        }
        medium = {};
    };
    impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(pThis, &medium);
    if (medium.tymed == TYMED_NULL) return;   // there is no object
    cache(L"Embedded Object");
    impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        pThis, lpOffset, lpSize, &medium);
    cache(L"Object Descriptor");
    impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(pThis, pDataSource);
    if (!bIncludeLink || !impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(pThis, &medium)) return;
    cache(L"Link Source");
    impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        pThis, lpOffset, lpSize, &medium);
    cache(L"Link Source Descriptor");
}
// Symbol: ?AddCachedData@COleClientItem@@IEAAXPEAVCOleDataSource@@@Z
extern "C" void MS_ABI impl__AddCachedData_COleClientItem__IEAAXPEAVCOleDataSource___Z(
        COleClientItem* item, COleDataSource* source) {
    if (!item || !source) return;
    const auto cache = Query<IOleCache>(item->m_lpObject);
    const auto data = Query<IDataObject>(item->m_lpObject);
    IEnumSTATDATA* entries = nullptr;
    if (!cache || !data || cache->EnumCache(&entries) != S_OK || !entries) return;
    const Owner<IEnumSTATDATA> enumerator(entries);
    STATDATA entry{};
    while (enumerator->Next(1, &entry, nullptr) == S_OK) {
        const Owner<IAdviseSink> sink(entry.pAdvSink);
        TargetDevice device(entry.formatetc.ptd);
        STGMEDIUM medium{};
        if (data->GetData(&entry.formatetc, &medium) != S_OK) continue;
        // Data that belongs to the object may go away together with the item.
        if (medium.pUnkForRelease) {
            ::ReleaseStgMedium(&medium);
            continue;
        }
        try {
            source->CacheData(entry.formatetc.cfFormat, &medium, &entry.formatetc);
        } catch (...) {
            ::ReleaseStgMedium(&medium);
            throw;
        }
        device.release();   // belongs to the data source now
    }
}
// Symbol: ?GetEmbeddedItemData@COleClientItem@@IEAAXPEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetEmbeddedItemData_COleClientItem__IEAAXPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!lpMedium) return;
    *lpMedium = {};
    if (!pThis || !pThis->m_lpObject) return;
    MemoryStorage copy;
    SaveCopy(pThis, copy.storage.get());
    lpMedium->tymed = TYMED_ISTORAGE;
    lpMedium->pstg = copy.storage.release();
}
// Symbol: ?GetObjectDescriptorData@COleClientItem@@IEAAXPEAUtagPOINT@@PEAUtagSIZE@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__GetObjectDescriptorData_COleClientItem__IEAAXPEAUtagPOINT__PEAUtagSIZE__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, POINT* lpOffset, SIZE* lpSize, STGMEDIUM* lpMedium) {
    if (!lpMedium) return;
    *lpMedium = {};
    if (!pThis || !pThis->m_lpObject) return;
    IOleObject* const object = pThis->m_lpObject;
    const COleDocument* document = pThis->GetDocument();
    const auto link = Query<IOleLink>(object);
    LPOLESTR source = nullptr;
    if (!link) {
        CheckOle(ObjectDescriptor(object, document ? document->m_strPathName.GetString() : nullptr,
                                  pThis->m_nDrawAspect, lpOffset, lpSize, lpMedium));
        return;
    }
    // A link names its own source, and its type says that it is a link.
    link->GetSourceDisplayName(&source);
    const std::unique_ptr<OLECHAR, decltype(&::CoTaskMemFree)> sourceName(source, ::CoTaskMemFree);
    CLSID clsid = CLSID_NULL;
    object->GetUserClassID(&clsid);
    DWORD status = 0;
    object->GetMiscStatus(pThis->m_nDrawAspect, &status);
    LPOLESTR type = nullptr;
    if (FAILED(object->GetUserType(USERCLASSTYPE_FULL, &type))) type = nullptr;
    const std::unique_ptr<OLECHAR, decltype(&::CoTaskMemFree)> typeName(type, ::CoTaskMemFree);
    const CString linked = CString(L"Linked ") + (type ? type : L"");
    CheckOle(MakeDescriptor(clsid, pThis->m_nDrawAspect, status, linked, source, lpOffset, lpSize, lpMedium));
}
// Symbol: ?GetLinkSourceData@COleClientItem@@IEAAHPEAUtagSTGMEDIUM@@@Z
extern "C" int MS_ABI impl__GetLinkSourceData_COleClientItem__IEAAHPEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, STGMEDIUM* lpMedium) {
    if (!pThis || !pThis->m_lpObject || !lpMedium) return FALSE;
    // The source of a link, or this item as a source for others.
    IMoniker* source = nullptr;
    if (const auto link = Query<IOleLink>(pThis->m_lpObject)) link->GetSourceMoniker(&source);
    else if (IOleClientSite* site = pThis->GetClientSite())
        site->GetMoniker(OLEGETMONIKER_TEMPFORUSER, OLEWHICHMK_OBJFULL, &source);
    const Owner<IMoniker> moniker(source);
    if (!moniker) return FALSE;

    IStream* memory = nullptr;
    if (FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, &memory))) AfxThrowMemoryException();
    Owner<IStream> stream(memory);
    CLSID clsid = CLSID_NULL;
    pThis->m_lpObject->GetUserClassID(&clsid);
    CheckOle(::OleSaveToStream(moniker.get(), stream.get()));
    CheckOle(::WriteClassStm(stream.get(), clsid));
    *lpMedium = {};
    lpMedium->tymed = TYMED_ISTREAM;
    lpMedium->pstm = stream.release();
    return TRUE;
}
// Symbol: ?OnGetClipboardData@COleClientItem@@UEAAPEAVCOleDataSource@@HPEAUtagPOINT@@PEAUtagSIZE@@@Z
extern "C" COleDataSource* MS_ABI impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        COleClientItem* pThis, int bIncludeLink, POINT* lpOffset, SIZE* lpSize) {
    if (!pThis) return nullptr;
    auto source = std::make_unique<COleDataSource>();
    impl__GetClipboardData_COleClientItem__QEAAXPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        pThis, source.get(), bIncludeLink, lpOffset, lpSize);
    return source.release();
}
COleDataSource* COleClientItem::OnGetClipboardData(BOOL includeLink, POINT* offset, SIZE* size) {
    return impl__OnGetClipboardData_COleClientItem__UEAAPEAVCOleDataSource__HPEAUtagPOINT__PEAUtagSIZE___Z(
        this, includeLink, offset, size);
}
void COleClientItem::CopyToClipboard(BOOL includeLink) {
    // The clipboard keeps the data source.
    if (COleDataSource* source = OnGetClipboardData(includeLink, nullptr, nullptr)) source->SetClipboard();
}
// Symbol: ?DoDragDrop@COleClientItem@@QEAAKPEBUtagRECT@@VCPoint@@HK0@Z
extern "C" unsigned long MS_ABI impl__DoDragDrop_COleClientItem__QEAAKPEBUtagRECT__VCPoint__HK0_Z(
        COleClientItem* pThis, const tagRECT* lpItemRect, long long ptOffset,
        int bIncludeLink, unsigned long dwEffects, const tagRECT* lpRectStartDrag) {
    if (!pThis || !lpItemRect) return DROPEFFECT_NONE;
    POINT offset{static_cast<int>(ptOffset), static_cast<int>(ptOffset >> 32)};
    SIZE size{lpItemRect->right - lpItemRect->left, lpItemRect->bottom - lpItemRect->top};
    COleDataSource* source = pThis->OnGetClipboardData(bIncludeLink, &offset, &size);
    if (!source) return DROPEFFECT_NONE;
    // The target may still hold the data after the drop.
    const std::unique_ptr<COleDataSource, decltype(&impl__InternalRelease_CCmdTarget__QEAAKXZ)> owner(
        source, impl__InternalRelease_CCmdTarget__QEAAKXZ);
    return source->DoDragDrop(dwEffects, lpRectStartDrag, nullptr);
}
void COleClientItem::AttachDataObject(COleDataObject& dataObject) const {
    if (auto data = Query<IDataObject>(m_lpObject)) dataObject.Attach(data.release(), TRUE);
    else dataObject.Release();
}

//=============================================================================
// Properties of the object
//=============================================================================
// Symbol: ?GetClassID@COleClientItem@@QEBAXPEAU_GUID@@@Z
extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
        const COleClientItem* pThis, GUID* pClassID) {
    if (!pClassID) return;
    if (!pThis || !pThis->m_lpObject || FAILED(pThis->m_lpObject->GetUserClassID(pClassID))) *pClassID = CLSID_NULL;
}
void COleClientItem::GetClassID(CLSID* clsid) { impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(this, clsid); }

// Symbol: ?GetUserType@COleClientItem@@QEAAXW4tagUSERCLASSTYPE@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetUserType_COleClientItem__QEAAXW4tagUSERCLASSTYPE__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        COleClientItem* pThis, int nUserClassType, CString& rString) {
    if (!pThis || !pThis->m_lpObject) return;
    LPOLESTR type = nullptr;
    const HRESULT result = pThis->m_lpObject->GetUserType(static_cast<DWORD>(nUserClassType), &type);
    const std::unique_ptr<OLECHAR, decltype(&::CoTaskMemFree)> text(SUCCEEDED(result) ? type : nullptr, ::CoTaskMemFree);
    pThis->CheckGeneral(result);
    rString = text ? text.get() : L"";
}
BOOL COleClientItem::GetExtent(LPSIZE size, DVASPECT aspect) {
    if (!m_lpObject || !size) return FALSE;
    if (aspect == static_cast<DVASPECT>(-1)) aspect = static_cast<DVASPECT>(m_nDrawAspect);
    SIZEL extent{};
    m_scLast = m_lpObject->GetExtent(aspect, &extent);
    if (m_scLast != S_OK) return FALSE;
    *size = extent;
    return TRUE;
}
// Symbol: ?GetCachedExtent@COleClientItem@@QEAAHPEAUtagSIZE@@W4tagDVASPECT@@@Z
extern "C" int MS_ABI impl__GetCachedExtent_COleClientItem__QEAAHPEAUtagSIZE__W4tagDVASPECT___Z(
        COleClientItem* pThis, tagSIZE* lpSize, DVASPECT nDrawAspect) {
    if (!pThis || !pThis->m_lpViewObject || !lpSize) return FALSE;
    if (nDrawAspect == static_cast<DVASPECT>(-1)) nDrawAspect = static_cast<DVASPECT>(pThis->m_nDrawAspect);
    SIZEL extent{};
    pThis->m_scLast = pThis->m_lpViewObject->GetExtent(nDrawAspect, -1, nullptr, &extent);
    if (pThis->m_scLast != S_OK) return FALSE;
    *lpSize = extent;
    return TRUE;
}
BOOL COleClientItem::SetExtent(const CSize& size, DVASPECT aspect) {
    if (!m_lpObject) return FALSE;
    SIZEL extent{size.cx, size.cy};
    CheckGeneral(m_lpObject->SetExtent(aspect, &extent));
    return TRUE;
}
void COleClientItem::SetHostNames(const wchar_t* host, const wchar_t* object) {
    if (m_lpObject) CheckGeneral(m_lpObject->SetHostNames(host ? host : L"", object ? object : L""));
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_W@Z
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer) {
    // The header promises callers that this is enough for each number.
    impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(pThis, lpszBuffer, _countof(L"Embedding 4294967295"));
}
// Symbol: ?GetItemName@COleClientItem@@QEBAXPEA_WI@Z
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(
        const COleClientItem* pThis, wchar_t* lpszBuffer, unsigned int nMaxLen) {
    if (pThis && lpszBuffer && nMaxLen)
        ::_snwprintf_s(lpszBuffer, nMaxLen, _TRUNCATE, L"Embedding %lu", pThis->m_dwItemNumber);
}
void COleClientItem::AssertValid() const { CDocItem::AssertValid(); }
BOOL COleClientItem::IsModified() const {
    // An object that cannot tell counts as changed.
    const auto object = Query<IPersistStorage>(m_lpObject);
    return m_lpObject && (!object || object->IsDirty() != S_FALSE);
}
OLE_STATUS COleClientItem::GetItemState() const { return m_retailTail.m_nItemState; }
BOOL COleClientItem::IsInPlaceActive() const {
    return m_retailTail.m_nItemState == OLE_ACTIVE || m_retailTail.m_nItemState == OLE_ACTIVE_UI;
}
BOOL COleClientItem::IsOpen() const { return m_retailTail.m_nItemState == OLE_OPEN; }
BOOL COleClientItem::IsRunning() const { return m_lpObject && ::OleIsRunning(m_lpObject); }

// Symbol: ?CheckGeneral@COleClientItem@@MEAAXJ@Z
extern "C" void MS_ABI impl__CheckGeneral_COleClientItem__MEAAXJ_Z(
        COleClientItem* pThis, long nCode) {
    if (pThis) pThis->m_scLast = nCode;
    CheckOle(nCode);
}
void COleClientItem::CheckGeneral(SCODE result) {
    impl__CheckGeneral_COleClientItem__MEAAXJ_Z(this, result);
}
// Symbol: ?ReportError@COleClientItem@@UEBAHJ@Z
extern "C" int MS_ABI impl__ReportError_COleClientItem__UEBAHJ_Z(
    const COleClientItem* pThis, long nCode)
{
    (void)pThis;
    UINT message;
    switch (nCode) {
    case OLE_E_STATIC: message = kIdStaticObject; break;
    case E_NOTIMPL:
    case E_NOINTERFACE:
    case E_FAIL: message = kIdFailedToConnect; break;
    case E_OUTOFMEMORY: message = kIdFailedMemory; break;
    default: return FALSE;   // the caller has a more general message
    }
    impl__AfxMessageBox__YAHIII_Z(message, MB_OK, static_cast<UINT>(-1));
    return TRUE;
}
BOOL COleClientItem::ReportError(SCODE error) const {
    return impl__ReportError_COleClientItem__UEBAHJ_Z(this, error);
}

// ---- drawing ----
BOOL COleClientItem::Draw(CDC* dc, LPCRECT bounds, DVASPECT aspect) {
    if (!m_lpViewObject || !dc || !bounds) return FALSE;
    if (aspect == static_cast<DVASPECT>(-1)) aspect = static_cast<DVASPECT>(m_nDrawAspect);
    const RECTL area{bounds->left, bounds->top, bounds->right, bounds->bottom};
    // An object that plays its picture into a metafile needs the window of the
    // metafile, and only the attribute device context knows it.
    POINT origin{};
    SIZE extent{};
    ::GetWindowOrgEx(dc->m_hAttribDC, &origin);
    ::GetWindowExtEx(dc->m_hAttribDC, &extent);
    const RECTL window{origin.x, origin.y, extent.cx, extent.cy};
    const HRESULT result = m_lpViewObject->Draw(aspect, -1, nullptr, nullptr, nullptr, dc->m_hDC, &area, &window, nullptr, 0);
    if (result == OLE_E_BLANK) return FALSE;
    CheckGeneral(result);
    return TRUE;
}
// Symbol: ?SetDrawAspect@COleClientItem@@UEAAXW4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z(
    COleClientItem* pThis, int nDrawAspect) {
    if (!pThis) return;
    if (nDrawAspect == DVASPECT_ICON) {
        // Have the icon in the cache before somebody wants to draw it.
        pThis->SetIconicMetafile(nullptr);
        STGMEDIUM icon{};
        icon.tymed = TYMED_MFPICT;
        icon.hMetaFilePict = pThis->GetIconicMetafile();
        if (icon.hMetaFilePict) ::ReleaseStgMedium(&icon);
    }
    pThis->m_nDrawAspect = nDrawAspect;
    if (COleDocument* document = pThis->GetDocument()) document->SetModifiedFlag(TRUE);
}
void COleClientItem::SetDrawAspect(DVASPECT aspect) {
    impl__SetDrawAspect_COleClientItem__UEAAXW4tagDVASPECT___Z(this, aspect);
}
HGLOBAL COleClientItem::GetIconicMetafile() {
    if (!m_lpObject) return nullptr;
    FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_ICON, -1, TYMED_MFPICT};
    STGMEDIUM medium{};
    const auto data = Query<IDataObject>(m_lpObject);
    if (data && data->GetData(&format, &medium) == S_OK) {
        if (!medium.pUnkForRelease) return medium.hMetaFilePict;
        const HGLOBAL copy = ::OleDuplicateData(medium.hMetaFilePict, CF_METAFILEPICT, 0);
        ::ReleaseStgMedium(&medium);
        return copy;
    }
    // Otherwise the icon of the class. A link shows the name of its source.
    CLSID clsid = CLSID_NULL;
    if (FAILED(m_lpObject->GetUserClassID(&clsid))) return nullptr;
    LPOLESTR name = nullptr;
    if (const auto link = Query<IOleLink>(m_lpObject)) link->GetSourceDisplayName(&name);
    const std::unique_ptr<OLECHAR, decltype(&::CoTaskMemFree)> source(name, ::CoTaskMemFree);
    const HGLOBAL icon = ::OleGetIconOfClass(clsid, name ? ::PathFindFileNameW(name) : nullptr, !name);
    if (icon) SetIconicMetafile(icon);
    return icon;
}
BOOL COleClientItem::SetIconicMetafile(HGLOBAL picture) {
    const auto cache = Query<IOleCache>(m_lpObject);
    if (!cache) return FALSE;
    FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_ICON, -1, TYMED_MFPICT};
    DWORD connection = 0;
    if (FAILED(cache->Cache(&format, ADVF_NODATA | ADVF_PRIMEFIRST | ADVF_ONLYONCE, &connection))) return FALSE;
    if (!picture) return TRUE;
    STGMEDIUM medium{};
    medium.tymed = TYMED_MFPICT;
    medium.hMetaFilePict = picture;
    return SUCCEEDED(cache->SetData(&format, &medium, FALSE));
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@QEBAPEAUHICON__@@XZ
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__QEBAPEAUHICON____XZ(
        const COleClientItem* pThis) {
    CLSID clsid;
    impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(pThis, &clsid);
    return impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(clsid);
}
// Symbol: ?GetIconFromRegistry@COleClientItem@@SAPEAUHICON__@@AEAU_GUID@@@Z
extern "C" HICON MS_ABI impl__GetIconFromRegistry_COleClientItem__SAPEAUHICON____AEAU_GUID___Z(
        GUID& clsid) {
    WCHAR id[40], key[80], location[MAX_PATH]{};
    if (!::StringFromGUID2(clsid, id, _countof(id))) return nullptr;
    swprintf_s(key, L"CLSID\\%s\\DefaultIcon", id);
    DWORD size = sizeof(location);
    if (::RegGetValueW(HKEY_CLASSES_ROOT, key, nullptr, RRF_RT_REG_SZ, nullptr, location, &size) != ERROR_SUCCESS)
        return nullptr;
    const int index = ::PathParseIconLocationW(location);
    HICON icon = nullptr;
    return ::ExtractIconExW(location, index, &icon, nullptr, 1) == 1 ? icon : nullptr;
}

// ---- the picture for a printer ----
// Symbol: ?GetPrintDeviceInfo@COleClientItem@@IEAAHPEAPEAUIOleCache@@PEAPEAUtagDVTARGETDEVICE@@PEAK@Z
extern "C" int MS_ABI impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(
        COleClientItem* pThis, IOleCache** ppOleCache, DVTARGETDEVICE** pptd,
        unsigned long* pdwConnection) {
    if (ppOleCache) *ppOleCache = nullptr;
    if (pptd) *pptd = nullptr;
    if (!pThis || !ppOleCache || !pptd || !pdwConnection) return FALSE;
    auto cache = Query<IOleCache>(pThis->m_lpObject);
    IEnumSTATDATA* entries = nullptr;
    if (!cache || cache->EnumCache(&entries) != S_OK || !entries) return FALSE;
    const Owner<IEnumSTATDATA> enumerator(entries);
    STATDATA entry{};
    while (enumerator->Next(1, &entry, nullptr) == S_OK) {
        if (entry.pAdvSink) entry.pAdvSink->Release();
        if (!entry.formatetc.ptd) continue;
        *ppOleCache = cache.release();
        *pptd = entry.formatetc.ptd;
        *pdwConnection = entry.dwConnection;
        return TRUE;
    }
    return FALSE;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagDVTARGETDEVICE@@@Z
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(
    COleClientItem* item, const DVTARGETDEVICE* target) {
    if (!item) return FALSE;
    IOleCache* found = nullptr;
    DVTARGETDEVICE* device = nullptr;
    DWORD connection = 0;
    impl__GetPrintDeviceInfo_COleClientItem__IEAAHPEAPEAUIOleCache__PEAPEAUtagDVTARGETDEVICE__PEAK_Z(
        item, &found, &device, &connection);
    const TargetDevice previous(device);
    Owner<IOleCache> cache(found);
    if (!cache) cache = Query<IOleCache>(item->m_lpObject);
    if (!cache) return FALSE;
    if (target) {
        if (previous && previous->tdSize == target->tdSize && !std::memcmp(previous.get(), target, target->tdSize))
            return TRUE;
        // The old picture stays if there is no new one.
        FORMATETC format{CF_METAFILEPICT, const_cast<DVTARGETDEVICE*>(target), DVASPECT_CONTENT, -1, TYMED_MFPICT};
        DWORD ignored = 0;
        if (cache->Cache(&format, ADVFCACHE_ONSAVE, &ignored) != S_OK) return FALSE;
    }
    if (previous) cache->Uncache(connection);
    return TRUE;
}
// Symbol: ?SetPrintDevice@COleClientItem@@QEAAHPEBUtagPDW@@@Z
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagPDW___Z(
    COleClientItem* item, const PRINTDLGW* dialog) {
    const TargetDevice device = PrintTarget(dialog);
    return impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(item, device.get());
}

//=============================================================================
// Links
//=============================================================================
// Symbol: ?GetLinkUpdateOptions@COleClientItem@@QEAA?AW4tagOLEUPDATE@@XZ
extern "C" int MS_ABI impl__GetLinkUpdateOptions_COleClientItem__QEAA_AW4tagOLEUPDATE__XZ(
        COleClientItem* pThis) {
    DWORD options = OLEUPDATE_ALWAYS;
    if (const auto link = Query<IOleLink>(pThis ? pThis->m_lpObject : nullptr))
        pThis->CheckGeneral(link->GetUpdateOptions(&options));
    return static_cast<int>(options);
}
// Symbol: ?SetLinkUpdateOptions@COleClientItem@@QEAAXW4tagOLEUPDATE@@@Z
extern "C" void MS_ABI impl__SetLinkUpdateOptions_COleClientItem__QEAAXW4tagOLEUPDATE___Z(
    COleClientItem* pThis, int nUpdateOptions)
{
    if (const auto link = Query<IOleLink>(pThis ? pThis->m_lpObject : nullptr))
        pThis->CheckGeneral(link->SetUpdateOptions(static_cast<DWORD>(nUpdateOptions)));
}
BOOL COleClientItem::UpdateLink() {
    if (!m_lpObject) return FALSE;
    m_scLast = S_OK;
    if (m_lpObject->IsUpToDate() != S_OK) {
        m_scLast = m_lpObject->Update();
        if (COleDocument* document = GetDocument()) document->SetModifiedFlag(TRUE);
    }
    return m_scLast == S_OK;
}
BOOL COleClientItem::IsLinkUpToDate() const { return !m_lpObject || m_lpObject->IsUpToDate() == S_OK; }

// Symbol: ?FreezeLink@COleClientItem@@UEAAHXZ
extern "C" int MS_ABI impl__FreezeLink_COleClientItem__UEAAHXZ(COleClientItem* item) {
    if (!item || !item->m_lpObject) return FALSE;
    item->Close();
    const auto data = Query<IDataObject>(item->m_lpObject);
    if (!data) return FALSE;

    // The item becomes a picture of the object. If there is no picture the live
    // object stays.
    HeldObject old(item);
    const DWORD oldNumber = item->m_dwItemNumber;
    item->m_dwItemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(item);
    item->GetItemStorage();
    IOleClientSite* site = item->GetClientSite();
    const HRESULT result = ::OleCreateStaticFromData(data.get(), IID_IOleObject, OLERENDER_DRAW, nullptr, site,
                                                     item->m_lpStorage, reinterpret_cast<void**>(&item->m_lpObject));
    const BOOL frozen = item->FinishCreate(result);
    if (frozen) old.ReleaseOld();
    // In a compound file one of the two storages has no owner now.
    if (IsPartOfDocument(item)) {
        const DWORD newNumber = std::exchange(item->m_dwItemNumber, frozen ? oldNumber : item->m_dwItemNumber);
        DestroyItemStorage(item);
        item->m_dwItemNumber = frozen ? newNumber : oldNumber;
    }
    if (!frozen) return FALSE;
    item->OnChange(OLE_CHANGED_STATE, item->GetItemState());
    if (COleDocument* document = item->GetDocument()) document->SetModifiedFlag(TRUE);
    return TRUE;
}
BOOL COleClientItem::FreezeLink() { return impl__FreezeLink_COleClientItem__UEAAHXZ(this); }

//=============================================================================
// Conversion
//=============================================================================
BOOL COleClientItem::Reload() {
    if (!m_lpObject) return FALSE;
    Close();
    Disconnect(this);
    ReleaseObject(this);
    return FinishCreate(LoadObject(this));
}
BOOL COleClientItem::ConvertTo(REFCLSID clsidNew) {
    if (!m_lpObject || !m_lpStorage) return FALSE;
    Close();
    CLSID oldClass = CLSID_NULL;
    m_scLast = ::ReadClassStg(m_lpStorage, &oldClass);
    if (FAILED(m_scLast)) return FALSE;

    using Text = std::unique_ptr<OLECHAR, decltype(&::CoTaskMemFree)>;
    CLIPFORMAT format = 0;
    LPOLESTR oldName = nullptr, newName = nullptr;
    if (FAILED(::ReadFmtUserTypeStg(m_lpStorage, &format, &oldName))) oldName = nullptr;
    if (FAILED(::OleRegGetUserType(clsidNew, USERCLASSTYPE_FULL, &newName))) newName = nullptr;
    const Text oldType(oldName, ::CoTaskMemFree), newType(newName, ::CoTaskMemFree);
    const bool converting = ::GetConvertStg(m_lpStorage) == S_OK;
    WCHAR none[] = L"";

    HRESULT result = ::WriteClassStg(m_lpStorage, clsidNew);
    if (SUCCEEDED(result)) result = ::WriteFmtUserTypeStg(m_lpStorage, format, newName ? newName : none);
    if (SUCCEEDED(result)) result = ::SetConvertStg(m_lpStorage, TRUE);
    IOleObject* const oldObject = std::exchange(m_lpObject, nullptr);
    if (SUCCEEDED(result)) result = LoadObject(this);
    if (FAILED(result)) {
        // The item goes on with the old class.
        ::WriteClassStg(m_lpStorage, oldClass);
        ::WriteFmtUserTypeStg(m_lpStorage, format, oldName ? oldName : none);
        ::SetConvertStg(m_lpStorage, converting);
        m_lpObject = oldObject;
        m_scLast = result;
        return FALSE;
    }
    IOleObject* const newObject = std::exchange(m_lpObject, oldObject);
    Disconnect(this);
    m_lpObject = newObject;
    const BOOL finished = FinishCreate(result);
    if (oldObject) oldObject->Release();
    return finished;
}
// Symbol: ?ActivateAs@COleClientItem@@UEAAHPEB_WAEBU_GUID@@1@Z
extern "C" int MS_ABI impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z(
    COleClientItem* item, LPCWSTR userType, REFCLSID oldClass, REFCLSID newClass) {
    if (!item) return FALSE;
    item->m_scLast = ::CoTreatAsClass(oldClass, newClass);
    if (FAILED(item->m_scLast) && userType) {
        // The old class is not registered here. It needs at least a name.
        WCHAR key[60] = L"CLSID\\";
        ::StringFromGUID2(oldClass, key + wcslen(key), 40);
        ::RegSetValueW(HKEY_CLASSES_ROOT, key, REG_SZ, userType, 0);
        item->m_scLast = ::CoTreatAsClass(oldClass, newClass);
    }
    if (FAILED(item->m_scLast)) return FALSE;
    // The objects that are loaded still have the old server.
    if (COleDocument* document = item->GetDocument()) {
        POSITION position = document->GetStartPosition();
        while (COleClientItem* other = document->GetNextClientItem(position)) other->Reload();
    }
    return TRUE;
}
BOOL COleClientItem::ActivateAs(LPCWSTR type, REFCLSID oldClass, REFCLSID newClass) {
    return impl__ActivateAs_COleClientItem__UEAAHPEB_WAEBU_GUID__1_Z(this, type, oldClass, newClass);
}

//=============================================================================
// Running and closing
//=============================================================================
// Symbol: ?Run@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__Run_COleClientItem__QEAAXXZ(COleClientItem* pThis)
{
    if (pThis && pThis->m_lpObject && !::OleIsRunning(pThis->m_lpObject))
        pThis->CheckGeneral(::OleRun(pThis->m_lpObject));
}
// Symbol: ?Activate@COleClientItem@@QEAAXJPEAVCView@@PEAUtagMSG@@@Z
extern "C" void MS_ABI impl__Activate_COleClientItem__QEAAXJPEAVCView__PEAUtagMSG___Z(
        COleClientItem* pThis, long nVerb, CView* pView, tagMSG* lpMsg) {
    if (pThis) pThis->Activate(nVerb, pView, lpMsg);
}
void COleClientItem::Activate(LONG verb, CView* view, MSG* message) {
    if (!m_lpObject) return;
    // The server asks for windows while it runs the verb. An active object stays
    // in the view that it is active in.
    if (!IsInPlaceActive()) m_retailTail.m_pView = view;
    CRect position(0, 0, 0, 0);
    if (view) OnGetItemPosition(position);
    IOleClientSite* site = GetClientSite();
    const HRESULT result = m_lpObject->DoVerb(verb, message, site, -1, view ? view->m_hWnd : nullptr,
                                              position.IsRectEmpty() ? nullptr : static_cast<LPCRECT>(position));
    m_bLinkUnavail = FAILED(result);
    if (!IsInPlaceActive()) m_retailTail.m_pView = nullptr;
    CheckGeneral(result);
}
BOOL COleClientItem::DoVerb(LONG verb, CView* view, MSG* message) {
    if (!m_lpObject) return FALSE;
    try {
        Activate(verb, view, message);
        return TRUE;
    } catch (CException* error) {
        const SCODE result = impl__Process_COleException__SAJPEBVCException___Z(error);
        error->Delete();
        if (!ReportError(result)) impl__AfxMessageBox__YAHIII_Z(kIdFailedToLaunch, MB_OK, static_cast<UINT>(-1));
        return FALSE;
    }
}
void COleClientItem::Close(OLE_CLOSE option) {
    if (!m_lpObject || m_bClosing) return;
    // A container may delete the item when it hears that the object is closed.
    ::InterlockedIncrement(&m_dwRef);
    const std::unique_ptr<CCmdTarget, decltype(&impl__InternalRelease_CCmdTarget__QEAAKXZ)> keep(
        this, impl__InternalRelease_CCmdTarget__QEAAKXZ);
    m_bClosing = TRUE;
    m_scLast = m_lpObject->Close(option);
    Unlock(this);
    FinishDeactivation(this);
    if (m_retailTail.m_nItemState != OLE_EMPTY) ChangeState(this, OLE_LOADED);
    m_bClosing = FALSE;
}
// Symbol: ?Release@COleClientItem@@UEAAXW4tagOLECLOSE@@@Z
extern "C" void MS_ABI impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z(
        COleClientItem* pThis, unsigned long dwCloseOption) {
    if (!pThis) return;
    pThis->m_scLast = S_OK;
    Disconnect(pThis);
    if (pThis->m_lpObject) {
        const BOOL closing = std::exchange(pThis->m_bClosing, static_cast<BYTE>(TRUE));
        pThis->m_lpObject->Close(dwCloseOption);
        pThis->m_bClosing = static_cast<BYTE>(closing);
        Unlock(pThis);
        FinishDeactivation(pThis);
        ReleaseObject(pThis);
    }
    if (auto* pending = std::exchange(pThis->m_lpNewStorage, nullptr)) pending->Release();
    pThis->m_bNeedCommit = FALSE;
    ReleaseStorage(pThis);
    ReleaseHook(InPlace(pThis).m_pInPlaceFrame);
    ReleaseHook(InPlace(pThis).m_pInPlaceDoc);
    pThis->m_bMoniker = FALSE;   // the next object does not know it
}
void COleClientItem::Release(OLECLOSE option) {
    impl__Release_COleClientItem__UEAAXW4tagOLECLOSE___Z(this, option);
}
// Symbol: ?Delete@COleClientItem@@QEAAXH@Z
extern "C" void MS_ABI impl__Delete_COleClientItem__QEAAXH_Z(
        COleClientItem* pThis, int bAutoDelete) {
    if (!pThis) return;
    pThis->Release();
    DestroyItemStorage(pThis);
    if (!bAutoDelete) return;
    if (COleDocument* document = pThis->GetDocument()) document->RemoveItem(pThis);
    impl__InternalRelease_CCmdTarget__QEAAKXZ(pThis);
}

//=============================================================================
// Activation in place
//=============================================================================
void COleClientItem::Deactivate() {
    if (!m_lpObject) return;
    const auto object = Query<IOleInPlaceObject>(m_lpObject);
    if (!object) return Close();
    m_scLast = object->InPlaceDeactivate();
    if (FAILED(m_scLast)) return Close();
    FinishDeactivation(this);
    m_retailTail.m_nItemState = OLE_LOADED;
    m_retailTail.m_pView = nullptr;
}
// Symbol: ?DeactivateUI@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__DeactivateUI_COleClientItem__QEAAXXZ(COleClientItem* item) {
    if (!item || !item->m_lpObject) return;
    const auto object = Query<IOleInPlaceObject>(item->m_lpObject);
    if (!object) return item->Close();
    item->m_scLast = object->UIDeactivate();
    if (FAILED(item->m_scLast)) return item->Close();
    if (InPlace(item).m_nItemState == OLE_ACTIVE_UI) item->OnDeactivateUI(FALSE);
}
// Symbol: ?ReactivateAndUndo@COleClientItem@@QEAAHXZ
extern "C" int MS_ABI impl__ReactivateAndUndo_COleClientItem__QEAAHXZ(
        COleClientItem* pThis) {
    if (!pThis || !pThis->m_lpObject) return FALSE;
    if (const auto object = Query<IOleInPlaceObject>(pThis->m_lpObject)) {
        pThis->m_scLast = object->ReactivateAndUndo();
        if (SUCCEEDED(pThis->m_scLast)) return TRUE;
    }
    pThis->Close();
    return FALSE;
}
// Symbol: ?SetItemRects@COleClientItem@@QEAAHPEBUtagRECT@@0@Z
extern "C" int MS_ABI impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(
    COleClientItem* pThis, const RECT* lpPosRect, const RECT* lpClipRect)
{
    const auto object = Query<IOleInPlaceObject>(pThis ? pThis->m_lpObject : nullptr);
    if (!object) return FALSE;
    CRect position(0, 0, 0, 0), clip(0, 0, 0, 0);
    if (!lpPosRect) {
        pThis->OnGetItemPosition(position);
        lpPosRect = position;
    }
    if (!lpClipRect) {
        pThis->OnGetClipRect(clip);
        lpClipRect = clip;
    }
    pThis->m_scLast = object->SetObjectRects(lpPosRect, lpClipRect);
    return SUCCEEDED(pThis->m_scLast);
}
// Symbol: ?GetInPlaceWindow@COleClientItem@@QEAAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetInPlaceWindow_COleClientItem__QEAAPEAVCWnd__XZ(
        COleClientItem* item) {
    if (!item || !InPlace(item).m_hWndServer) return nullptr;
    if (::IsWindow(InPlace(item).m_hWndServer)) return CWnd::FromHandle(InPlace(item).m_hWndServer);
    // The server ended without a word.
    item->Close();
    InPlace(item).m_hWndServer = nullptr;
    return nullptr;
}

// ---- what a container can override ----
void COleClientItem::OnChange(OLE_NOTIFICATION code, DWORD) {
    if (code != OLE_CHANGED && code != OLE_SAVED) return;
    if (COleDocument* document = GetDocument()) document->SetModifiedFlag(TRUE);
}
void COleClientItem::OnDataChange(FORMATETC*, STGMEDIUM*) {}
// Symbol: ?OnDataChange@COleClientItem@@MEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__OnDataChange_COleClientItem__MEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        COleClientItem* pThis, FORMATETC* lpFormatEtc, STGMEDIUM* lpMedium) {
    if (pThis) pThis->COleClientItem::OnDataChange(lpFormatEtc, lpMedium);
}
void COleClientItem::OnGetItemPosition(CRect&) {}   // only the container knows it
// Symbol: ?OnGetClipRect@COleClientItem@@MEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(
        COleClientItem* pThis, CRect& rClipRect) {
    if (pThis && InPlace(pThis).m_pView) ::GetClientRect(InPlace(pThis).m_pView->m_hWnd, rClipRect);
}
void COleClientItem::OnGetClipRect(CRect& clip) {
    impl__OnGetClipRect_COleClientItem__MEAAXAEAVCRect___Z(this, clip);
}
BOOL COleClientItem::CanActivate() {
    // An icon is opened in a window of its own.
    if (m_nDrawAspect == DVASPECT_ICON) return FALSE;
    // Somebody else may activate the object, for example through a link to it.
    if (!m_retailTail.m_pView) m_retailTail.m_pView = FindView(this);
    return m_retailTail.m_pView != nullptr;
}
void COleClientItem::OnShowItem() {
    CView* view = m_retailTail.m_pView ? m_retailTail.m_pView : FindView(this);
    if (!view) return;
    CFrameWnd* parent = view->GetParentFrame();
    CFrameWnd* top = view->GetTopLevelFrame();
    if (parent) {
        parent->ActivateFrame();
        parent->OnUpdateFrameTitle(TRUE);
    }
    if (top && top != parent) {
        top->ActivateFrame();
        top->OnUpdateFrameTitle(TRUE);
    }
}
// Symbol: ?OnGetWindowContext@COleClientItem@@MEAAHPEAPEAVCFrameWnd@@0PEAUtagOIFI@@@Z
extern "C" BOOL MS_ABI impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
    COleClientItem* item, CFrameWnd** mainFrame, CFrameWnd** docFrame, OLEINPLACEFRAMEINFO* info) {
    if (!mainFrame || !docFrame) return FALSE;
    *mainFrame = *docFrame = nullptr;
    const CView* view = item ? InPlace(item).m_pView : nullptr;
    if (!view) return FALSE;
    *mainFrame = view->GetTopLevelFrame();
    if (!*mainFrame) return FALSE;
    // The window of a document inside the main window, as in an MDI application.
    CFrameWnd* parent = view->GetParentFrame();
    if (parent != *mainFrame) *docFrame = parent;
    if (info) {
        info->fMDIApp = *docFrame != nullptr;
        info->hwndFrame = (*mainFrame)->m_hWnd;
        info->haccel = nullptr;
        info->cAccelEntries = 0;
        // The accelerators of the container work while the object is active.
        const COleDocument* document = item->GetDocument();
        CDocTemplate* source = document ? document->GetDocTemplate() : nullptr;
        if (source && source->m_hAccelInPlace) {
            info->haccel = source->m_hAccelInPlace;
            info->cAccelEntries = ::CopyAcceleratorTableW(info->haccel, nullptr, 0);
        }
    }
    return TRUE;
}
BOOL COleClientItem::OnGetWindowContext(CFrameWnd** frame, CFrameWnd** document, OLEINPLACEFRAMEINFO* info) {
    return impl__OnGetWindowContext_COleClientItem__MEAAHPEAPEAVCFrameWnd__0PEAUtagOIFI___Z(
        this, frame, document, info);
}
BOOL COleClientItem::OnChangeItemPosition(const CRect& position) {
    return IsInPlaceActive() && impl__SetItemRects_COleClientItem__QEAAHPEBUtagRECT__0_Z(this, position, nullptr);
}
// Symbol: ?OnScrollBy@COleClientItem@@MEAAHVCSize@@@Z
extern "C" int MS_ABI impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(
        COleClientItem* pThis, long long sizeExtent) {
    CView* view = pThis ? InPlace(pThis).m_pView : nullptr;
    if (!view) impl__AfxThrowInvalidArgException__YAXXZ();
    const CSize extent = UnpackSize(sizeExtent);
    // A splitter keeps the views beside this one in line with it.
    if (CSplitterWnd* splitter = impl__GetParentSplitter_CView__SAPEAVCSplitterWnd__PEBVCWnd__H_Z(view, FALSE))
        return splitter->DoScrollBy(view, extent, TRUE);
    return view->OnScrollBy(extent, TRUE);
}
BOOL COleClientItem::OnScrollBy(CSize extent) {
    return impl__OnScrollBy_COleClientItem__MEAAHVCSize___Z(this, PackSize(extent));
}
void COleClientItem::OnDiscardUndoState() {}   // for containers with undo
// Symbol: ?OnDeactivateAndUndo@COleClientItem@@MEAAXXZ
extern "C" void MS_ABI impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(COleClientItem* item) {
    impl__DeactivateUI_COleClientItem__QEAAXXZ(item);
}
void COleClientItem::OnDeactivateAndUndo() { impl__OnDeactivateAndUndo_COleClientItem__MEAAXXZ(this); }

void COleClientItem::OnActivate() {
    // The server must not end while its window is in the container.
    if (m_lpObject && !m_bLocked) {
        ::OleLockRunning(m_lpObject, TRUE, FALSE);
        m_bLocked = TRUE;
    }
    ChangeState(this, OLE_ACTIVE);
}
void COleClientItem::OnDeactivate() {
    if (m_retailTail.m_nItemState == OLE_ACTIVE_UI) ClipView(this, false);
    ChangeState(this, OLE_LOADED);
    m_retailTail.m_pView = nullptr;
    m_retailTail.m_hWndServer = nullptr;
    ReleaseHook(m_retailTail.m_pInPlaceFrame);
    ReleaseHook(m_retailTail.m_pInPlaceDoc);
}
// Symbol: ?OnActivateUI@COleClientItem@@UEAAXXZ
extern "C" void MS_ABI impl__OnActivateUI_COleClientItem__UEAAXXZ(COleClientItem* item) {
    if (!item) return;
    auto& state = InPlace(item);
    const bool wasActive = state.m_nItemState == OLE_ACTIVE_UI;
    CFrameWnd* mainFrame = nullptr;
    CFrameWnd* docFrame = nullptr;
    if (item->OnGetWindowContext(&mainFrame, &docFrame, nullptr) && mainFrame) {
        // The menus of the object belong to a menu bar that can be seen.
        const DWORD visibility = mainFrame->GetMenuBarVisibility();
        if (!wasActive) state.m_dwFrameMenuBarVisibility = visibility;
        mainFrame->SetMenuBarVisibility(kMenuBarKeepVisible);
    }
    ChangeState(item, OLE_ACTIVE_UI);
    if (!wasActive) ClipView(item, true);
    HWND window = nullptr;
    if (const auto object = Query<IOleWindow>(item->m_lpObject))
        if (FAILED(object->GetWindow(&window))) window = nullptr;
    state.m_hWndServer = window;
    ConnectHook(state.m_pInPlaceFrame);
    ConnectHook(state.m_pInPlaceDoc);
}
void COleClientItem::OnActivateUI() { impl__OnActivateUI_COleClientItem__UEAAXXZ(this); }

// Symbol: ?OnDeactivateUI@COleClientItem@@UEAAXH@Z
extern "C" void MS_ABI impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(COleClientItem* item, BOOL) {
    if (!item) return;
    auto& state = InPlace(item);
    const bool wasActive = state.m_nItemState == OLE_ACTIVE_UI;
    ChangeState(item, OLE_ACTIVE);
    if (wasActive) ClipView(item, false);
    DisconnectHook(state.m_pInPlaceFrame);
    DisconnectHook(state.m_pInPlaceDoc);
    state.m_hWndServer = nullptr;

    CFrameWnd* mainFrame = nullptr;
    CFrameWnd* docFrame = nullptr;
    if (!item->OnGetWindowContext(&mainFrame, &docFrame, nullptr) || !mainFrame) return;
    if (wasActive && mainFrame->GetMenuBarVisibility() == kMenuBarKeepVisible)
        mainFrame->SetMenuBarVisibility(state.m_dwFrameMenuBarVisibility);
    // The object gives back its borders, and the bars and the menu of the
    // container return.
    mainFrame->NegotiateBorderSpace(CFrameWnd::borderSet, nullptr);
    if (docFrame) docFrame->NegotiateBorderSpace(CFrameWnd::borderSet, nullptr);
    item->OnShowControlBars(mainFrame, TRUE);
    mainFrame->DelayUpdateFrameMenu(nullptr);
    if (docFrame) item->OnShowControlBars(docFrame, TRUE);
    // The focus was in the window of the object, which is about to go away.
    if (mainFrame->m_hWnd && impl__AfxIsDescendant__YAHPEAUHWND____0_Z(mainFrame->m_hWnd, ::GetFocus()))
        ::SetFocus(mainFrame->m_hWnd);
}
void COleClientItem::OnDeactivateUI(BOOL undoable) {
    impl__OnDeactivateUI_COleClientItem__UEAAXH_Z(this, undoable);
}

// The bars of the container that hide while an object is active in place.
BOOL COleClientItem::OnShowControlBars(CFrameWnd* frame, BOOL show) {
    if (!frame) return FALSE;
    BOOL changed = FALSE;
    const auto* node = openmfc::detail::frame::ControlBars(frame).m_pNodeHead;
    while (node) {
        auto* bar = static_cast<CControlBar*>(node->data);
        node = node->pNext;
        if (!bar || !(bar->GetBarStyle() & CBRS_HIDE_INPLACE)) continue;
        if (show) {
            if (!(bar->m_nStateFlags & kTempHide)) continue;
            bar->m_nStateFlags &= ~kTempHide;
        } else {
            if (!bar->IsVisible()) continue;
            bar->m_nStateFlags |= kTempHide;
        }
        frame->ShowControlBar(bar, show, TRUE);
        changed = TRUE;
    }
    return changed;
}
// Symbol: ?OnUpdateFrameTitle@COleClientItem@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ(
        COleClientItem* pThis) {
    (void)pThis;
    return FALSE;   // the frame has its usual title
}
BOOL COleClientItem::OnUpdateFrameTitle() { return impl__OnUpdateFrameTitle_COleClientItem__UEAAHXZ(this); }

// ---- menus ----
// Symbol: ?OnInsertMenus@COleClientItem@@UEAAXPEAVCMenu@@PEAUtagOleMenuGroupWidths@@@Z
extern "C" void MS_ABI impl__OnInsertMenus_COleClientItem__UEAAXPEAVCMenu__PEAUtagOleMenuGroupWidths___Z(
    COleClientItem* item, CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (item) item->COleClientItem::OnInsertMenus(shared, widths);
}
void COleClientItem::OnInsertMenus(CMenu* shared, OLEMENUGROUPWIDTHS* widths) {
    if (!widths) return;
    // The container fills the groups for files, containers and windows.
    widths->width[0] = widths->width[2] = widths->width[4] = 0;
    const HMENU menu = ContainerMenu(this);
    if (shared && shared->m_hMenu && menu)
        impl__AfxMergeMenus__YAPEAUHMENU____PEAU1_0PEAJHH_Z(shared->m_hMenu, menu, widths->width, 0, FALSE);
}
// Symbol: ?OnRemoveMenus@COleClientItem@@UEAAXPEAVCMenu@@@Z
extern "C" void MS_ABI impl__OnRemoveMenus_COleClientItem__UEAAXPEAVCMenu___Z(
    COleClientItem* item, CMenu* shared) {
    if (item) item->COleClientItem::OnRemoveMenus(shared);
}
void COleClientItem::OnRemoveMenus(CMenu* shared) {
    if (!shared || !shared->m_hMenu) return;
    if (ClientItemState* state = FindClientItemState(this)) {
        // The Help menu that COleDocObjectItem shares with its server.
        const auto merged = state->mergedMenus.extract(shared->m_hMenu);
        const HMENU help = merged ? merged.mapped().help.get() : nullptr;
        for (int i = ::GetMenuItemCount(shared->m_hMenu) - 1; help && i >= 0; --i)
            if (::GetSubMenu(shared->m_hMenu, i) == help) ::RemoveMenu(shared->m_hMenu, i, MF_BYPOSITION);
    }
    const HMENU menu = ContainerMenu(this);
    if (menu)
        impl__AfxUnmergeMenus__YAXPEAUHMENU____00_Z(shared->m_hMenu, menu, nullptr);
}
// Symbol: ?OnSetMenu@COleClientItem@@UEAAXPEAVCMenu@@PEAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__OnSetMenu_COleClientItem__UEAAXPEAVCMenu__PEAXPEAUHWND_____Z(
    COleClientItem* item, CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    if (item) item->COleClientItem::OnSetMenu(shared, descriptor, activeWindow);
}
void COleClientItem::OnSetMenu(CMenu* shared, HOLEMENU descriptor, HWND activeWindow) {
    CFrameWnd* frame = m_retailTail.m_pInPlaceFrame ? m_retailTail.m_pInPlaceFrame->GetFrameWnd() : nullptr;
    if (!frame) return;
    // Another document may have been activated in the meantime.
    CFrameWnd* document = m_retailTail.m_pInPlaceDoc ? m_retailTail.m_pInPlaceDoc->GetFrameWnd() : nullptr;
    if (document && document != frame->GetActiveFrame()) return;
    frame->DelayUpdateFrameMenu(shared ? shared->m_hMenu : nullptr);
    ::OleSetMenuDescriptor(descriptor, frame->m_hWnd, activeWindow, nullptr, nullptr);
    if (document) ::OleSetMenuDescriptor(descriptor, document->m_hWnd, activeWindow, nullptr, nullptr);
}

//=============================================================================
// Loading and saving
//=============================================================================
void COleClientItem::Serialize(CArchive& archive) {
    CDocItem::Serialize(archive);
    if (archive.IsStoring()) {
        DWORD aspects = DVASPECT_CONTENT;
        if (m_lpViewObject) {
            IAdviseSink* sink = nullptr;
            m_lpViewObject->GetAdvise(&aspects, nullptr, &sink);
            if (sink) sink->Release();
        }
        archive << kSerializeVersion << m_dwItemNumber << aspects << static_cast<WORD>(FALSE)
                << static_cast<DWORD>(m_nDrawAspect);
        return WriteItem(archive);
    }
    DWORD version, aspects, drawAspect;
    WORD hasMoniker;   // always 0 in files of this version
    archive >> version;
    if (version != kSerializeVersion) AfxThrowArchiveException(CArchiveException::generic);
    archive >> m_dwItemNumber >> aspects >> hasMoniker >> drawAspect;
    m_nDrawAspect = static_cast<int>(drawAspect);
    ReadItem(archive);
    // New items must not get a number that this file uses.
    if (COleDocument* document = GetDocument())
        document->m_dwNextItemNumber = (std::max)(document->m_dwNextItemNumber, m_dwItemNumber + 1);
    if (!FinishCreate(S_OK)) AfxThrowArchiveException(CArchiveException::generic);
}
// Symbol: ?GetItemStorage@COleClientItem@@UEAAXXZ
extern "C" void MS_ABI impl__GetItemStorage_COleClientItem__UEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile)
        impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(pThis);
    else impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(pThis);
}
void COleClientItem::GetItemStorage() { impl__GetItemStorage_COleClientItem__UEAAXXZ(this); }
// Symbol: ?GetItemStorageCompound@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__GetItemStorageCompound_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (pThis) SetStorage(pThis, CreateItemStorage(pThis), nullptr);
}
// Symbol: ?GetItemStorageFlat@COleClientItem@@QEAAXXZ
extern "C" void MS_ABI impl__GetItemStorageFlat_COleClientItem__QEAAXXZ(
        COleClientItem* pThis) {
    if (!pThis) return;
    MemoryStorage memory;
    SetStorage(pThis, std::move(memory.storage), std::move(memory.bytes));
}
// Symbol: ?ReadItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile)
        impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    else impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
}
void COleClientItem::ReadItem(CArchive& archive) {
    impl__ReadItem_COleClientItem__UEAAXAEAVCArchive___Z(this, archive);
}
// Symbol: ?ReadItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__ReadItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    COleDocument* document = pThis->GetDocument();
    if (ar.m_bForceFlat) {
        // Data of the clipboard has the storage in the archive. The number in it is
        // one of another document.
        impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
        pThis->m_dwItemNumber = impl__GetNewItemNumber_COleClientItem__QEAAKXZ(pThis);
        Owner<IStorage> storage = CreateItemStorage(pThis);
        SaveCopy(pThis, storage.get());
        ReleaseObject(pThis);
        SetStorage(pThis, std::move(storage), nullptr);
        pThis->CheckGeneral(LoadObject(pThis));
        return;
    }
    if (!document || !document->m_lpRootStg) AfxThrowOleException(STG_E_INVALIDPOINTER);
    WCHAR name[kItemNameLength];
    impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(pThis, name, kItemNameLength);
    // A document that is open for reading only has items that can only be read.
    IStorage* storage = nullptr;
    HRESULT result = document->m_lpRootStg->OpenStorage(
        name, nullptr, STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE, nullptr, 0, &storage);
    if (FAILED(result))
        result = document->m_lpRootStg->OpenStorage(
            name, nullptr, STGM_READ | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE, nullptr, 0, &storage);
    CheckOle(result);
    ReleaseObject(pThis);
    SetStorage(pThis, Owner<IStorage>(storage), nullptr);
    pThis->CheckGeneral(LoadObject(pThis));
}
// Symbol: ?ReadItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__ReadItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
        COleClientItem* pThis, CArchive& ar) {
    if (!pThis) return;
    ILockBytes* memory = nullptr;
    CheckOle(::CreateILockBytesOnHGlobal(nullptr, TRUE, &memory));
    Owner<ILockBytes> bytes(memory);
    ReadBytes(ar, memory);
    IStorage* storage = nullptr;
    CheckOle(::StgOpenStorageOnILockBytes(memory, nullptr, STGM_READWRITE | STGM_SHARE_EXCLUSIVE, nullptr, 0, &storage));
    ReleaseObject(pThis);
    SetStorage(pThis, Owner<IStorage>(storage), std::move(bytes));
    pThis->CheckGeneral(LoadObject(pThis));
}
// Symbol: ?WriteItem@COleClientItem@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (pThis->GetDocument() && pThis->GetDocument()->m_bCompoundFile)
        impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    else impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
}
void COleClientItem::WriteItem(CArchive& archive) {
    impl__WriteItem_COleClientItem__UEAAXAEAVCArchive___Z(this, archive);
}
// Symbol: ?WriteItemCompound@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItemCompound_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (ar.m_bForceFlat) return impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(pThis, ar);
    COleDocument* document = pThis->GetDocument();
    if (!document || !pThis->m_lpStorage) AfxThrowOleException(E_UNEXPECTED);
    const auto object = Query<IPersistStorage>(pThis->m_lpObject);
    // The document completes the save with CommitItem when its file is complete.
    pThis->m_bNeedCommit = TRUE;
    if (document->m_bSameAsLoad) {
        if (IsDirty(object.get())) CheckOle(object->Save(pThis->m_lpStorage, TRUE));
        // Others may have written to the storage, for example the class of the object.
        CheckOle(pThis->m_lpStorage->Commit(STGC_DEFAULT));
        return;
    }
    if (auto* pending = std::exchange(pThis->m_lpNewStorage, nullptr)) pending->Release();
    pThis->m_lpNewStorage = CreateItemStorage(pThis).release();
    if (object) {
        // The class of the storage, not that of the server that shows the object
        // because the class is emulated.
        CLSID clsid = CLSID_NULL;
        if (FAILED(::ReadClassStg(pThis->m_lpStorage, &clsid)) || clsid == CLSID_NULL) object->GetClassID(&clsid);
        CheckOle(::WriteClassStg(pThis->m_lpNewStorage, clsid));
        CheckOle(object->Save(pThis->m_lpNewStorage, FALSE));
    } else {
        CheckOle(pThis->m_lpStorage->CopyTo(0, nullptr, nullptr, pThis->m_lpNewStorage));
    }
    CheckOle(pThis->m_lpNewStorage->Commit(STGC_DEFAULT));
}
// Symbol: ?WriteItemFlat@COleClientItem@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteItemFlat_COleClientItem__QEAAXAEAVCArchive___Z(
    COleClientItem* pThis, CArchive& ar)
{
    if (!pThis) return;
    if (!pThis->m_lpLockBytes) {
        MemoryStorage copy;
        SaveCopy(pThis, copy.storage.get());
        return WriteBytes(ar, copy.bytes.get());
    }
    const auto object = Query<IPersistStorage>(pThis->m_lpObject);
    if (IsDirty(object.get())) {
        const HRESULT result = ::OleSave(object.get(), pThis->m_lpStorage, TRUE);
        object->SaveCompleted(nullptr);
        CheckOle(result);
    }
    CheckOle(pThis->m_lpStorage->Commit(STGC_DEFAULT));
    WriteBytes(ar, pThis->m_lpLockBytes);
}
// Symbol: ?CommitItem@COleClientItem@@UEAAXH@Z
extern "C" void MS_ABI impl__CommitItem_COleClientItem__UEAAXH_Z(
        COleClientItem* pThis, int bSuccess) {
    if (!pThis) return;
    Owner<IStorage> saved(std::exchange(pThis->m_lpNewStorage, nullptr));
    if (!pThis->m_bNeedCommit) return;
    pThis->m_bNeedCommit = FALSE;
    if (!bSuccess) saved.reset();
    if (const auto object = Query<IPersistStorage>(pThis->m_lpObject)) CheckOle(object->SaveCompleted(saved.get()));
    if (saved) SetStorage(pThis, std::move(saved), nullptr);
}
void COleClientItem::CommitItem(BOOL success) { impl__CommitItem_COleClientItem__UEAAXH_Z(this, success); }

//=============================================================================
// IOleClientSite
//=============================================================================
// Symbol: ?GetClientSite@COleClientItem@@MEAAPEAUIOleClientSite@@XZ
extern "C" IOleClientSite* MS_ABI impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(
        COleClientItem* item) {
    return item ? &InPlace(item).m_xOleClientSite : nullptr;
}
IOleClientSite* COleClientItem::GetClientSite() {
    return impl__GetClientSite_COleClientItem__MEAAPEAUIOleClientSite__XZ(this);
}
// Symbol: ?SaveObject@XOleClientSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return SiteCall(pThisItf, [](COleClientItem* item) -> HRESULT {
        const auto object = Query<IPersistStorage>(item->m_lpObject);
        if (!object || !item->m_lpStorage) return E_FAIL;
        if (!IsDirty(object.get())) return S_OK;
        HRESULT result = ::OleSave(object.get(), item->m_lpStorage, TRUE);
        if (SUCCEEDED(result)) result = object->SaveCompleted(nullptr);
        if (COleDocument* document = item->GetDocument()) document->SetModifiedFlag(TRUE);
        return result;
    });
}
// Symbol: ?GetMoniker@XOleClientSite@COleClientItem@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(
    void* part, DWORD assign, DWORD which, IMoniker** result) {
    if (!result) return E_POINTER;
    *result = nullptr;
    return SiteCall(part, [=](COleClientItem* item) -> HRESULT {
        COleDocument* document = item->GetDocument();
        if (!document) return E_FAIL;
        const Owner<IMoniker> container(document->GetMoniker(static_cast<OLEGETMONIKER>(assign)));
        const auto itemMoniker = [&]() -> Owner<IMoniker> {
            if (assign == OLEGETMONIKER_UNASSIGN) {
                item->m_bMoniker = FALSE;
                return nullptr;
            }
            if (assign == OLEGETMONIKER_ONLYIFTHERE && !item->m_bMoniker) return nullptr;
            // Only a document that others can find its items in gives them names.
            if (!container || !document->GetContainer()) return nullptr;
            WCHAR name[kItemNameLength];
            impl__GetItemName_COleClientItem__QEBAXPEA_WI_Z(item, name, kItemNameLength);
            IMoniker* moniker = nullptr;
            if (FAILED(::CreateItemMoniker(L"\\", name, &moniker))) return nullptr;
            Owner<IMoniker> created(moniker);
            if (assign == OLEGETMONIKER_FORCEASSIGN && !item->m_bMoniker) {
                item->m_bMoniker = TRUE;
                if (item->m_lpObject) item->m_lpObject->SetMoniker(OLEWHICHMK_OBJREL, moniker);
            }
            return created;
        };
        switch (which) {
        case OLEWHICHMK_CONTAINER:
            if (container) (*result = container.get())->AddRef();
            break;
        case OLEWHICHMK_OBJREL:
            *result = itemMoniker().release();
            break;
        case OLEWHICHMK_OBJFULL:
            if (const auto moniker = itemMoniker()) ::CreateGenericComposite(container.get(), moniker.get(), result);
            break;
        }
        return *result ? S_OK : E_FAIL;
    });
}
// Symbol: ?GetContainer@XOleClientSite@COleClientItem@@UEAAJPEAPEAUIOleContainer@@@Z
extern "C" long MS_ABI impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(
    void* part, IOleContainer** container) {
    if (!container) return E_POINTER;
    *container = nullptr;
    return SiteCall(part, [=](COleClientItem* item) -> HRESULT {
        COleDocument* document = item->GetDocument();
        *container = document ? document->GetContainer() : nullptr;   // comes with a reference
        return *container ? S_OK : E_NOINTERFACE;
    });
}
// Symbol: ?ShowObject@XOleClientSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    SiteCall(pThisItf, [](COleClientItem* item) { item->OnShowItem(); return S_OK; });
    return S_OK;
}
// Symbol: ?OnShowWindow@XOleClientSite@COleClientItem@@UEAAJH@Z
extern "C" long MS_ABI impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fShow) {
    SiteCall(pThisItf, [fShow](COleClientItem* item) {
        // This is about the server's own window, not one in the container.
        if (!item->IsInPlaceActive()) ChangeState(item, fShow ? OLE_OPEN : OLE_LOADED);
        return S_OK;
    });
    return S_OK;
}
// Symbol: ?RequestNewObjectLayout@XOleClientSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    (void)pThisItf;
    return E_NOTIMPL;
}

//=============================================================================
// IAdviseSink
//=============================================================================
// Symbol: ?OnDataChange@XAdviseSink@COleClientItem@@UEAAXPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" void MS_ABI impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
        void* self, FORMATETC* format, STGMEDIUM* medium) {
    SinkCall(self, [=](COleClientItem* item) { item->OnDataChange(format, medium); });
}
// Symbol: ?OnViewChange@XAdviseSink@COleClientItem@@UEAAXKJ@Z
extern "C" void MS_ABI impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(
        void* self, DWORD aspect, LONG) {
    SinkCall(self, [=](COleClientItem* item) { item->OnChange(OLE_CHANGED, aspect); });
}
// Symbol: ?OnRename@XAdviseSink@COleClientItem@@UEAAXPEAUIMoniker@@@Z
extern "C" void MS_ABI impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(
        void* pThisItf, IMoniker* pmk) {
    (void)pThisItf; (void)pmk;   // only a link has to know, and the link itself does
}
// Symbol: ?OnSave@XAdviseSink@COleClientItem@@UEAAXXZ
extern "C" void MS_ABI impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(
        void* self) {
    SinkCall(self, [](COleClientItem* item) { item->OnChange(OLE_SAVED, 0); });
}
// Symbol: ?OnClose@XAdviseSink@COleClientItem@@UEAAXXZ
extern "C" void MS_ABI impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(
        void* self) {
    SinkCall(self, [](COleClientItem* item) { item->OnChange(OLE_CLOSED, 0); });
}

//=============================================================================
// IOleInPlaceSite
//=============================================================================
// Symbol: ?GetWindow@XOleIPSite@COleClientItem@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(
        void* pThisItf, HWND* phwnd) {
    if (!phwnd) return E_POINTER;
    *phwnd = nullptr;
    return InPlaceCall(pThisItf, [phwnd](COleClientItem* item) {
        if (const CView* view = InPlace(item).m_pView) *phwnd = view->m_hWnd;
        return *phwnd ? S_OK : E_FAIL;
    });
}
// Symbol: ?ContextSensitiveHelp@XOleIPSite@COleClientItem@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* part, BOOL entering) {
    return InPlaceCall(part, [entering](COleClientItem* item) -> HRESULT {
        COleFrameHook* hook = InPlace(item).m_pInPlaceFrame;
        return hook ? hook->m_retailTail.m_xOleInPlaceFrame.ContextSensitiveHelp(entering) : E_UNEXPECTED;
    });
}
// Symbol: ?CanInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { return item->CanActivate() ? S_OK : S_FALSE; });
}
// Symbol: ?OnInPlaceActivate@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { item->OnActivate(); return S_OK; });
}
// Symbol: ?OnUIActivate@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { item->OnActivateUI(); return S_OK; });
}
// Symbol: ?GetWindowContext@XOleIPSite@COleClientItem@@UEAAJPEAPEAUIOleInPlaceFrame@@PEAPEAUIOleInPlaceUIWindow@@PEAUtagRECT@@2PEAUtagOIFI@@@Z
extern "C" HRESULT MS_ABI impl__GetWindowContext_XOleIPSite_COleClientItem__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
    void* part, IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document,
    RECT* position, RECT* clip, OLEINPLACEFRAMEINFO* info) {
    if (frame) *frame = nullptr;
    if (document) *document = nullptr;
    if (!frame || !document || !position || !clip || !info) return E_POINTER;
    return InPlaceCall(part, [=](COleClientItem* item) -> HRESULT {
        CRect area(0, 0, 0, 0);
        item->OnGetItemPosition(area);
        *position = *static_cast<LPCRECT>(area);
        item->OnGetClipRect(area);
        *clip = *static_cast<LPCRECT>(area);
        CFrameWnd* mainFrame = nullptr;
        CFrameWnd* docFrame = nullptr;
        if (!item->OnGetWindowContext(&mainFrame, &docFrame, info) || !mainFrame) return E_UNEXPECTED;

        // The hooks stay with the item until the object is deactivated.
        auto& mainHook = InPlace(item).m_pInPlaceFrame;
        auto& docHook = InPlace(item).m_pInPlaceDoc;
        if (!mainHook) {
            mainHook = new COleFrameHook(mainFrame, item);
            ConnectHook(mainHook);
        }
        if (docFrame && !docHook) {
            docHook = new COleFrameHook(docFrame, item);
            ConnectHook(docHook);
        }
        mainHook->m_retailTail.m_hAccelTable = info->haccel;
        (*frame = &mainHook->m_retailTail.m_xOleInPlaceFrame)->AddRef();
        if (docHook) (*document = &docHook->m_retailTail.m_xOleInPlaceFrame)->AddRef();
        return S_OK;
    });
}
// Symbol: ?Scroll@XOleIPSite@COleClientItem@@UEAAJUtagSIZE@@@Z
extern "C" long MS_ABI impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(
        void* pThisItf, long long sizeExtent) {
    return InPlaceCall(pThisItf, [sizeExtent](COleClientItem* item) {
        return item->OnScrollBy(UnpackSize(sizeExtent)) ? S_OK : S_FALSE;
    });
}
// Symbol: ?OnUIDeactivate@XOleIPSite@COleClientItem@@UEAAJH@Z
extern "C" long MS_ABI impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(
        void* pThisItf, int fUndoable) {
    return InPlaceCall(pThisItf, [fUndoable](COleClientItem* item) { item->OnDeactivateUI(fUndoable); return S_OK; });
}
// Symbol: ?OnInPlaceDeactivate@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { item->OnDeactivate(); return S_OK; });
}
// Symbol: ?DiscardUndoState@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { item->OnDiscardUndoState(); return S_OK; });
}
// Symbol: ?DeactivateAndUndo@XOleIPSite@COleClientItem@@UEAAJXZ
extern "C" long MS_ABI impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(
        void* pThisItf) {
    return InPlaceCall(pThisItf, [](COleClientItem* item) { item->OnDeactivateAndUndo(); return S_OK; });
}
// Symbol: ?OnPosRectChange@XOleIPSite@COleClientItem@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(
        void* pThisItf, const RECT* lprcPosRect) {
    if (!lprcPosRect) return E_POINTER;
    return InPlaceCall(pThisItf, [lprcPosRect](COleClientItem* item) {
        item->OnChangeItemPosition(CRect(*lprcPosRect));
        return S_OK;
    });
}

//=============================================================================
// The interface tables
//=============================================================================
#define OPENMFC_ITEM_PART(Part)                                                                  \
    HRESULT STDMETHODCALLTYPE COleClientItem::Part::QueryInterface(REFIID iid, void** result) {  \
        return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(OwnerOf<Part>(this), &iid, result); \
    }                                                                                            \
    ULONG STDMETHODCALLTYPE COleClientItem::Part::AddRef() {                                     \
        return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(OwnerOf<Part>(this));                    \
    }                                                                                            \
    ULONG STDMETHODCALLTYPE COleClientItem::Part::Release() {                                    \
        return impl__ExternalRelease_CCmdTarget__QEAAKXZ(OwnerOf<Part>(this));                   \
    }
OPENMFC_ITEM_PART(XOleClientSite)
OPENMFC_ITEM_PART(XAdviseSink)
OPENMFC_ITEM_PART(XOleIPSite)
#undef OPENMFC_ITEM_PART

HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::SaveObject() {
    return impl__SaveObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleClientSite_COleClientItem__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, moniker);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::GetContainer(IOleContainer** container) {
    return impl__GetContainer_XOleClientSite_COleClientItem__UEAAJPEAPEAUIOleContainer___Z(this, container);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::ShowObject() {
    return impl__ShowObject_XOleClientSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::OnShowWindow(BOOL show) {
    return impl__OnShowWindow_XOleClientSite_COleClientItem__UEAAJH_Z(this, show);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleClientSite::RequestNewObjectLayout() {
    return impl__RequestNewObjectLayout_XOleClientSite_COleClientItem__UEAAJXZ(this);
}

void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnDataChange(FORMATETC* format, STGMEDIUM* medium) {
    impl__OnDataChange_XAdviseSink_COleClientItem__UEAAXPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium);
}
void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnViewChange(DWORD aspect, LONG index) {
    impl__OnViewChange_XAdviseSink_COleClientItem__UEAAXKJ_Z(this, aspect, index);
}
void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnRename(IMoniker* moniker) {
    impl__OnRename_XAdviseSink_COleClientItem__UEAAXPEAUIMoniker___Z(this, moniker);
}
void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnSave() {
    impl__OnSave_XAdviseSink_COleClientItem__UEAAXXZ(this);
}
void STDMETHODCALLTYPE COleClientItem::XAdviseSink::OnClose() {
    impl__OnClose_XAdviseSink_COleClientItem__UEAAXXZ(this);
}

HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindow(HWND* window) {
    return impl__GetWindow_XOleIPSite_COleClientItem__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::ContextSensitiveHelp(BOOL entering) {
    return impl__ContextSensitiveHelp_XOleIPSite_COleClientItem__UEAAJH_Z(this, entering);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::CanInPlaceActivate() {
    return impl__CanInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceActivate() {
    return impl__OnInPlaceActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIActivate() {
    return impl__OnUIActivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::GetWindowContext(
    IOleInPlaceFrame** frame, IOleInPlaceUIWindow** document, RECT* position,
    RECT* clip, OLEINPLACEFRAMEINFO* info) {
    return impl__GetWindowContext_XOleIPSite_COleClientItem__UEAAJPEAPEAUIOleInPlaceFrame__PEAPEAUIOleInPlaceUIWindow__PEAUtagRECT__2PEAUtagOIFI___Z(
        this, frame, document, position, clip, info);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::Scroll(SIZE extent) {
    return impl__Scroll_XOleIPSite_COleClientItem__UEAAJUtagSIZE___Z(this, PackSize(extent));
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnUIDeactivate(BOOL undoable) {
    return impl__OnUIDeactivate_XOleIPSite_COleClientItem__UEAAJH_Z(this, undoable);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnInPlaceDeactivate() {
    return impl__OnInPlaceDeactivate_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DiscardUndoState() {
    return impl__DiscardUndoState_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::DeactivateAndUndo() {
    return impl__DeactivateAndUndo_XOleIPSite_COleClientItem__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleClientItem::XOleIPSite::OnPosRectChange(LPCRECT position) {
    return impl__OnPosRectChange_XOleIPSite_COleClientItem__UEAAJPEBUtagRECT___Z(this, position);
}
