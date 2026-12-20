// OLE server items expose a per-item IOleObject and IDataObject. Delayed
// rendering goes through a separate COleDataSource embedded in each item.
#define OPENMFC_APPCORE_IMPL
#include "detail/OlecoreSupport.h"
#include "detail/OleStorage.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxmfc.h"
#include <utility>

using namespace openmfc::detail::olecore;
using namespace openmfc::detail::storage;

extern "C" long AFXAPI impl__Process_COleException__SAJPEBVCException___Z(const CException*);
extern "C" void AFXAPI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(COleDocument*, BOOL, IStorage*);
extern "C" void AFXAPI impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z(COleLinkingDoc*, CObject*);
extern "C" BOOL AFXAPI impl__Attach_CDC__QEAAHPEAUHDC_____Z(CDC*, HDC);
extern "C" HDC AFXAPI impl__Detach_CDC__QEAAPEAUHDC____XZ(CDC*);
extern "C" void AFXAPI impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(CMetaFileDC*, HDC);

static_assert(sizeof(COleServerItem) == 0xe0);
static_assert(offsetof(COleServerItem, m_sizeExtent) == 0x48);
static_assert(offsetof(COleServerItem, m_bAutoDelete) == 0x54);
static_assert(offsetof(COleServerItem, m_strItemName) == 0x58);
static_assert(offsetof(COleServerItem, m_lpOleAdviseHolder) == 0x60);
static_assert(offsetof(COleServerItem, m_lpDataAdviseHolder) == 0x68);
static_assert(offsetof(COleServerItem, m_dataSource) == 0x70);
static_assert(offsetof(COleServerItem, m_xOleObject) == 0xd0);
static_assert(offsetof(COleServerItem, m_xDataObject) == 0xd8);

namespace {
COleServerItem* Item(COleServerItem::CItemDataSource* part) {
    return reinterpret_cast<COleServerItem*>(reinterpret_cast<BYTE*>(part) - offsetof(COleServerItem, m_dataSource));
}
COleServerItem* Item(COleServerItem::XOleObject* part) {
    return reinterpret_cast<COleServerItem*>(reinterpret_cast<BYTE*>(part) - offsetof(COleServerItem, m_xOleObject));
}
COleServerItem* Item(COleServerItem::XDataObject* part) {
    return reinterpret_cast<COleServerItem*>(reinterpret_cast<BYTE*>(part) - offsetof(COleServerItem, m_xDataObject));
}

template<class Action>
HRESULT OleCall(Action action) {
    try {
        return action();
    } catch (CException* error) {
        const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
        if (error) error->Delete();
        return result;
    } catch (...) {
        return E_UNEXPECTED;
    }
}

void Require(HRESULT result) {
    if (FAILED(result)) AfxThrowOleException(result);
}

struct SourceRelease {
    void operator()(COleDataSource* source) const { impl__InternalRelease_CCmdTarget__QEAAKXZ(source); }
};
using SourceOwner = std::unique_ptr<COleDataSource, SourceRelease>;

struct ClipboardMedium : STGMEDIUM {
    ClipboardMedium() : STGMEDIUM{} {}
    ~ClipboardMedium() { if (tymed != TYMED_NULL) ::ReleaseStgMedium(this); }
    void Cache(COleDataSource* source, LPCWSTR name) {
        if (tymed == TYMED_NULL) return;
        source->CacheData(static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(name)), this);
        static_cast<STGMEDIUM&>(*this) = {};
    }
};
}

COleServerItem::COleServerItem(COleServerDoc* document, BOOL autoDelete)
    : m_bAutoDelete(autoDelete) {
    m_dwRef = 0;
    FORMATETC format{CF_METAFILEPICT, nullptr, DVASPECT_CONTENT, -1, TYMED_MFPICT};
    m_dataSource.DelayRenderData(CF_METAFILEPICT, &format);
    if (document) AddServerDocItem(document, this);
}

COleServerItem::~COleServerItem() {
    m_bAutoDelete = FALSE;
    if (m_lpOleAdviseHolder) std::exchange(m_lpOleAdviseHolder, nullptr)->Release();
    if (m_lpDataAdviseHolder) std::exchange(m_lpDataAdviseHolder, nullptr)->Release();
    auto* document = GetDocument();
    if (document) {
        if (m_bNeedUnlock) ::CoLockObjectExternal(&document->m_retailTail.m_xOleObject, FALSE, TRUE);
        RemoveServerDocItem(document, this);
    }
}

const AFX_INTERFACEMAP* COleServerItem::GetInterfaceMap() const {
    return &openmfc::detail::interfacemaps::g_imap_COleServerItem;
}

void COleServerItem::OnFinalRelease() {
    if (m_bNeedUnlock && GetDocument()) {
        m_bNeedUnlock = FALSE;
        ::CoLockObjectExternal(&GetDocument()->m_retailTail.m_xOleObject, FALSE, TRUE);
    }
    if (m_bAutoDelete) delete this;
}

BOOL COleServerItem::IsBlank() const { return TRUE; }
BOOL COleServerItem::IsConnected() const {
    auto* doc = GetDocument();
    return m_dwRef || (doc && doc->m_retailTail.m_pEmbeddedItem == this && doc->m_retailTail.m_clientSite);
}
void COleServerItem::Serialize(CArchive& ar) { CDocItem::Serialize(ar); }

IDataObject* COleServerItem::GetDataObject() {
    return static_cast<IDataObject*>(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(this, &IID_IDataObject));
}
IOleObject* COleServerItem::GetOleObject() {
    return static_cast<IOleObject*>(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(this, &IID_IOleObject));
}
IMoniker* COleServerItem::GetMoniker(OLEGETMONIKER assign) {
    IMoniker* moniker = nullptr;
    if (auto* object = GetOleObject()) object->GetMoniker(assign, OLEWHICHMK_OBJFULL, &moniker);
    return moniker;
}

void COleServerItem::NotifyClient(OLE_NOTIFICATION code, DWORD_PTR param) {
    switch (code) {
    case OLE_CHANGED:
        if (m_lpDataAdviseHolder) m_lpDataAdviseHolder->SendOnDataChange(GetDataObject(), 0, 0);
        break;
    case OLE_SAVED:
        if (m_lpOleAdviseHolder) m_lpOleAdviseHolder->SendOnSave();
        break;
    case OLE_CLOSED:
        if (m_lpOleAdviseHolder) m_lpOleAdviseHolder->SendOnClose();
        break;
    case OLE_RENAMED:
        if (m_lpOleAdviseHolder) m_lpOleAdviseHolder->SendOnRename(reinterpret_cast<IMoniker*>(param));
        break;
    default:
        break;
    }
}

void COleServerItem::OnUpdate(COleServerItem*, LPARAM, CObject*, DVASPECT aspect) {
    NotifyChanged(aspect);
}

BOOL COleServerItem::OnDrawEx(CDC* dc, DVASPECT aspect, CSize& size) {
    return aspect == DVASPECT_CONTENT && OnDraw(dc, size);
}

BOOL COleServerItem::OnGetExtent(DVASPECT, CSize& size) {
    // MFC leaves the natural size to the server's renderer.
    size = CSize(0, 0);
    return FALSE;
}
BOOL COleServerItem::OnSetExtent(DVASPECT aspect, const CSize& size) {
    if (aspect != DVASPECT_CONTENT) return FALSE;
    m_sizeExtent = size;
    return TRUE;
}

void COleServerItem::OnDoVerb(LONG verb) {
    switch (verb) {
    case OLEIVERB_PRIMARY:
    case OLEIVERB_SHOW: OnShow(); break;
    case 1:
    case OLEIVERB_OPEN: OnOpen(); break;
    case 2:
    case OLEIVERB_HIDE: OnHide(); break;
    default:
        if (verb < 0) AfxThrowOleException(E_NOTIMPL);
        OnShow();
        AfxThrowOleException(OLEOBJ_S_INVALIDVERB);
    }
}

void COleServerItem::OnShow() {
    if (GetDocument() && !GetDocument()->ActivateInPlace()) OnOpen();
}
void COleServerItem::OnOpen() {
    if (GetDocument()) GetDocument()->OnShowDocument(TRUE);
}
void COleServerItem::OnHide() {
    if (GetDocument()) GetDocument()->OnShowDocument(FALSE);
}

BOOL COleServerItem::OnQueryUpdateItems() {
    auto* doc = GetDocument();
    if (!doc) return FALSE;
    POSITION pos = reinterpret_cast<POSITION>(doc->GetStartPosition());
    while (auto* item = doc->GetNextClientItem(pos))
        if (!item->IsLinkUpToDate()) return TRUE;
    return FALSE;
}
void COleServerItem::OnUpdateItems() {
    auto* doc = GetDocument();
    if (!doc) return;
    POSITION pos = reinterpret_cast<POSITION>(doc->GetStartPosition());
    while (auto* item = doc->GetNextClientItem(pos))
        if (item->m_lpObject && !item->UpdateLink()) AfxThrowOleException(item->m_scLast);
}

// These optional server features are supplied by subclasses. The base item
// advertises only the metafile format registered during construction.
BOOL COleServerItem::OnSetColorScheme(const LOGPALETTE*) { return FALSE; }
BOOL COleServerItem::OnInitFromData(COleDataObject*, BOOL) { return FALSE; }
BOOL COleServerItem::OnRenderGlobalData(FORMATETC*, HGLOBAL*) { return FALSE; }
BOOL COleServerItem::OnRenderFileData(FORMATETC*, CFile*) { return FALSE; }
BOOL COleServerItem::OnSetData(FORMATETC*, STGMEDIUM*, BOOL) { return FALSE; }
BOOL COleServerItem::OnRenderData(FORMATETC* format, STGMEDIUM* medium) {
    return format && format->lindex == -1 && format->cfFormat == CF_METAFILEPICT &&
           GetMetafileData(format, medium);
}

BOOL COleServerItem::CItemDataSource::OnRenderGlobalData(FORMATETC* fmt, HGLOBAL* value) {
    return Item(this)->OnRenderGlobalData(fmt, value);
}
BOOL COleServerItem::CItemDataSource::OnRenderFileData(FORMATETC* fmt, CFile* file) {
    return Item(this)->OnRenderFileData(fmt, file);
}
BOOL COleServerItem::CItemDataSource::OnRenderData(FORMATETC* fmt, STGMEDIUM* medium) {
    return Item(this)->OnRenderData(fmt, medium) || COleDataSource::OnRenderData(fmt, medium);
}
BOOL COleServerItem::CItemDataSource::OnSetData(FORMATETC* fmt, STGMEDIUM* medium, BOOL release) {
    return Item(this)->OnSetData(fmt, medium, release);
}

namespace {
HDC CreateTargetDC(const DVTARGETDEVICE* target) {
    if (!target) return ::CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
    if (target->tdSize < offsetof(DVTARGETDEVICE, tdData)) return nullptr;
    auto* bytes = reinterpret_cast<const BYTE*>(target);
    auto name = [&](WORD offset) -> LPCWSTR {
        if (!offset || offset >= target->tdSize) return nullptr;
        auto* str = reinterpret_cast<LPCWSTR>(bytes + offset);
        return std::wmemchr(str, 0, (target->tdSize - offset) / sizeof(WCHAR)) ? str : nullptr;
    };
    const DEVMODEW* mode = nullptr;
    if (target->tdExtDevmodeOffset) {
        const auto offset = target->tdExtDevmodeOffset;
        if (offset + sizeof(DEVMODEW) > target->tdSize) return nullptr;
        mode = reinterpret_cast<const DEVMODEW*>(bytes + offset);
        if (offset + mode->dmSize + mode->dmDriverExtra > target->tdSize) return nullptr;
    }
    return ::CreateDCW(name(target->tdDriverNameOffset), name(target->tdDeviceNameOffset),
                       name(target->tdPortNameOffset), mode);
}

struct Recording {
    CMetaFileDC dc;
    HDC attributes = nullptr;
    HMETAFILE Finish() {
        if (!dc.m_hDC) return nullptr;
        impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(&dc, nullptr);
        return ::CloseMetaFile(impl__Detach_CDC__QEAAPEAUHDC____XZ(&dc));
    }
    ~Recording() {
        if (auto handle = Finish()) ::DeleteMetaFile(handle);
        if (attributes) ::DeleteDC(attributes);
    }
};
}

BOOL COleServerItem::GetMetafileData(FORMATETC* format, STGMEDIUM* medium) {
    if (!format || !medium || !(format->tymed & TYMED_MFPICT) || medium->hGlobal) return FALSE;
    Recording recording;
    recording.attributes = CreateTargetDC(format->ptd);
    if (!recording.attributes) return FALSE;
    HDC handle = ::CreateMetaFileW(nullptr);
    if (!handle) return FALSE;
    if (!impl__Attach_CDC__QEAAHPEAUHDC_____Z(&recording.dc, handle)) {
        ::DeleteMetaFile(::CloseMetaFile(handle));
        return FALSE;
    }
    impl__SetAttribDC_CMetaFileDC__UEAAXPEAUHDC_____Z(&recording.dc, recording.attributes);
    const auto aspect = static_cast<DVASPECT>(format->dwAspect);
    CSize size(0, 0);
    if (!OnDrawEx(&recording.dc, aspect, size)) return FALSE;
    if (!size.cx && !size.cy) OnGetExtent(aspect, size);
    HMETAFILE image = recording.Finish();
    if (!image) return FALSE;
    HGLOBAL memory = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_SHARE, sizeof(METAFILEPICT));
    auto* picture = memory ? static_cast<METAFILEPICT*>(::GlobalLock(memory)) : nullptr;
    if (!picture) {
        if (memory) ::GlobalFree(memory);
        ::DeleteMetaFile(image);
        return FALSE;
    }
    *picture = {MM_ANISOTROPIC, size.cx, size.cy < 0 ? -size.cy : size.cy, image};
    ::GlobalUnlock(memory);
    medium->tymed = TYMED_MFPICT;
    medium->hMetaFilePict = memory;
    medium->pUnkForRelease = nullptr;
    return TRUE;
}

void COleServerItem::OnSaveEmbedding(IStorage* storage) {
    auto* doc = GetDocument();
    if (!doc || !storage) AfxThrowInvalidArgException();
    struct RestoreRoot {
        COleDocument* doc;
        IStorage* root;
        ~RestoreRoot() { doc->m_lpRootStg = root; }
    } restore{doc, std::exchange(doc->m_lpRootStg, storage)};
    impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z(doc, this);
}

void COleServerItem::GetEmbedSourceData(STGMEDIUM* medium) {
    auto* doc = GetDocument();
    if (!doc || !medium) AfxThrowInvalidArgException();
    *medium = {};
    ILockBytes* backing = nullptr;
    IStorage* storage = nullptr;
    Require(CreateMemoryStorage(&backing, &storage));
    Owner<ILockBytes> bytes(backing);
    Owner<IStorage> destination(storage);
    struct RestoreFlags {
        COleDocument* doc;
        BOOL same, remember;
        ~RestoreFlags() {
            doc->m_bSameAsLoad = same;
            doc->m_bRemember = remember;
        }
    } restore{doc, doc->m_bSameAsLoad, doc->m_bRemember};
    doc->m_bSameAsLoad = doc->m_bRemember = FALSE;
    try {
        OnSaveEmbedding(storage);
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(doc, TRUE, nullptr);
    } catch (...) {
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(doc, FALSE, nullptr);
        throw;
    }
    medium->tymed = TYMED_ISTORAGE;
    medium->pstg = destination.release();
}

BOOL COleServerItem::GetLinkSourceData(STGMEDIUM* medium) {
    if (!medium) return FALSE;
    *medium = {};
    Owner<IMoniker> moniker(GetMoniker(OLEGETMONIKER_TEMPFORUSER));
    if (!moniker) return FALSE;
    IStream* raw = nullptr;
    Require(::CreateStreamOnHGlobal(nullptr, TRUE, &raw));
    Owner<IStream> stream(raw);
    Require(::OleSaveToStream(moniker.get(), raw));
    CLSID clsid = CLSID_NULL;
    if (auto* object = GetOleObject()) object->GetUserClassID(&clsid);
    Require(::WriteClassStm(raw, clsid));
    medium->tymed = TYMED_ISTREAM;
    medium->pstm = stream.release();
    return TRUE;
}

void COleServerItem::GetObjectDescriptorData(POINT* offset, SIZE* size, STGMEDIUM* medium) {
    auto* doc = GetDocument();
    Require(ObjectDescriptor(GetOleObject(), doc ? doc->m_strPathName.GetString() : nullptr,
                             DVASPECT_CONTENT, offset, size, medium));
}

void COleServerItem::AddOtherClipboardData(COleDataSource* source) {
    auto* data = GetDataObject();
    IEnumFORMATETC* raw = nullptr;
    if (!source || !data || data->EnumFormatEtc(DATADIR_GET, &raw) != S_OK || !raw) return;
    Owner<IEnumFORMATETC> formats(raw);
    FORMATETC fmt{};
    while (formats->Next(1, &fmt, nullptr) == S_OK) {
        std::unique_ptr<DVTARGETDEVICE, decltype(&::CoTaskMemFree)> device(fmt.ptd, ::CoTaskMemFree);
        ClipboardMedium value;
        if (data->GetData(&fmt, &value) != S_OK || value.pUnkForRelease) continue;
        source->CacheData(fmt.cfFormat, &value, &fmt);
        device.release();
        value.tymed = TYMED_NULL;
    }
}

void COleServerItem::GetClipboardData(COleDataSource* source, BOOL includeLink, POINT* offset, SIZE* size) {
    if (!source) AfxThrowInvalidArgException();
    ClipboardMedium value;
    GetEmbedSourceData(&value);
    value.Cache(source, L"Embed Source");
    GetObjectDescriptorData(offset, size, &value);
    value.Cache(source, L"Object Descriptor");
    AddOtherClipboardData(source);
    if (includeLink && GetLinkSourceData(&value)) {
        value.Cache(source, L"Link Source");
        GetObjectDescriptorData(offset, size, &value);
        value.Cache(source, L"Link Source Descriptor");
    }
}

COleDataSource* COleServerItem::OnGetClipboardData(BOOL includeLink, POINT* offset, SIZE* size) {
    SourceOwner source(new COleDataSource);
    GetClipboardData(source.get(), includeLink, offset, size);
    return source.release();
}
void COleServerItem::CopyToClipboard(BOOL includeLink) {
    SourceOwner source(OnGetClipboardData(includeLink, nullptr, nullptr));
    if (source) {
        source->SetClipboard();
        source.release(); // SetClipboard consumes the initial reference.
    }
}
DROPEFFECT COleServerItem::DoDragDrop(LPCRECT bounds, CPoint offset, BOOL includeLink,
                                       DWORD effects, LPCRECT start) {
    if (!bounds) return DROPEFFECT_NONE;
    SIZE size{bounds->right - bounds->left, bounds->bottom - bounds->top};
    POINT point{offset.x, offset.y};
    SourceOwner source(OnGetClipboardData(includeLink, &point, &size));
    if (!source) return DROPEFFECT_NONE;
    FORMATETC link{static_cast<CLIPFORMAT>(::RegisterClipboardFormatW(L"Link Source")),
                   nullptr, DVASPECT_CONTENT, -1, TYMED_ISTREAM};
    if (auto* data = source->GetInterface(FALSE); data && data->QueryGetData(&link) == S_OK)
        effects |= DROPEFFECT_LINK;
    RECT rect = *bounds;
    ::OffsetRect(&rect, -bounds->left, -bounds->top);
    return source->DoDragDrop(effects, start ? start : &rect);
}

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::QueryInterface(REFIID iid, void** out) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Item(this), &iid, out);
}
ULONG STDMETHODCALLTYPE COleServerItem::XOleObject::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Item(this));
}
ULONG STDMETHODCALLTYPE COleServerItem::XOleObject::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Item(this));
}

// Client-site management belongs to the document object. The item's
// IOleObject exposes presentation, link and notification operations.
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::SetClientSite(IOleClientSite*) { return E_NOTIMPL; }
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetClientSite(IOleClientSite** site) {
    if (site) *site = nullptr;
    return E_NOTIMPL;
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::SetHostNames(LPCOLESTR, LPCOLESTR) { return E_NOTIMPL; }
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::Close(DWORD) { return E_NOTIMPL; }
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::SetMoniker(DWORD, IMoniker*) { return E_NOTIMPL; }
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::InitFromData(IDataObject*, BOOL, DWORD) { return E_NOTIMPL; }
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::SetExtent(DWORD, SIZEL*) { return E_FAIL; }

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetMoniker(DWORD assign, DWORD which, IMoniker** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    auto* item = Item(this);
    auto* doc = item->GetDocument();
    if (!doc) return E_FAIL;
    if (which == OLEWHICHMK_CONTAINER) {
        *out = doc->GetMoniker(static_cast<OLEGETMONIKER>(assign));
        return *out ? S_OK : E_FAIL;
    }
    if (which == OLEWHICHMK_OBJREL) {
        if (item->m_strItemName.IsEmpty()) return E_FAIL;
        Owner<IMoniker> root(doc->GetMoniker(static_cast<OLEGETMONIKER>(assign)));
        if (!root || assign == OLEGETMONIKER_UNASSIGN) return E_FAIL;
        return ::CreateItemMoniker(L"\\", item->m_strItemName.GetString(), out);
    }
    if (which != OLEWHICHMK_OBJFULL) return E_INVALIDARG;
    IMoniker* container = nullptr;
    HRESULT result = GetMoniker(assign, OLEWHICHMK_CONTAINER, &container);
    Owner<IMoniker> root(container);
    if (FAILED(result)) return result;
    IMoniker* relative = nullptr;
    result = GetMoniker(assign, OLEWHICHMK_OBJREL, &relative);
    Owner<IMoniker> child(relative);
    if (FAILED(result) || !child) {
        *out = root.release();
        return S_OK;
    }
    return ::CreateGenericComposite(container, relative, out);
}

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetClipboardData(DWORD, IDataObject** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    return OleCall([&]() -> HRESULT {
        SourceOwner source(Item(this)->OnGetClipboardData(TRUE, nullptr, nullptr));
        if (!source) return E_OUTOFMEMORY;
        *out = source->GetInterface(TRUE);
        return *out ? S_OK : E_NOINTERFACE;
    });
}

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::DoVerb(LONG verb, MSG*, IOleClientSite*, LONG, HWND, LPCRECT) {
    return OleCall([&] { Item(this)->OnDoVerb(verb); return S_OK; });
}

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::EnumVerbs(IEnumOLEVERB** verbs) {
    if (!verbs) return E_POINTER;
    *verbs = nullptr;
    CLSID clsid{};
    GetUserClassID(&clsid);
    return ::OleRegEnumVerbs(clsid, verbs);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetUserClassID(CLSID* id) {
    if (!id) return E_POINTER;
    *id = CLSID_NULL;
    auto* doc = Item(this)->GetDocument();
    return doc ? doc->m_xPersistFile.GetClassID(id) : E_FAIL;
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetUserType(DWORD type, LPOLESTR* out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    CLSID clsid{};
    GetUserClassID(&clsid);
    return ::OleRegGetUserType(clsid, type, out);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetMiscStatus(DWORD aspect, DWORD* status) {
    if (!status) return E_POINTER;
    *status = 0;
    CLSID clsid{};
    GetUserClassID(&clsid);
    return ::OleRegGetMiscStatus(clsid, aspect, status);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::Update() {
    return OleCall([&] { Item(this)->OnUpdateItems(); return S_OK; });
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::IsUpToDate() {
    return OleCall([&] { return Item(this)->OnQueryUpdateItems() ? S_FALSE : S_OK; });
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::GetExtent(DWORD aspect, SIZEL* size) {
    if (!size) return E_POINTER;
    return OleCall([&]() -> HRESULT {
        CSize extent(0, 0);
        const BOOL ok = Item(this)->OnGetExtent(static_cast<DVASPECT>(aspect), extent);
        *size = {extent.cx, extent.cy};
        return ok ? S_OK : E_INVALIDARG;
    });
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::SetColorScheme(LOGPALETTE* palette) {
    return OleCall([&] { return Item(this)->OnSetColorScheme(palette) ? S_OK : E_NOTIMPL; });
}

HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::Advise(IAdviseSink* sink, DWORD* cookie) {
    if (!cookie) return E_POINTER;
    *cookie = 0;
    auto& holder = Item(this)->m_lpOleAdviseHolder;
    if (!holder) {
        const HRESULT result = ::CreateOleAdviseHolder(&holder);
        if (FAILED(result)) return result;
    }
    return holder->Advise(sink, cookie);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::Unadvise(DWORD cookie) {
    auto* holder = Item(this)->m_lpOleAdviseHolder;
    return holder ? holder->Unadvise(cookie) : E_FAIL;
}
HRESULT STDMETHODCALLTYPE COleServerItem::XOleObject::EnumAdvise(IEnumSTATDATA** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    auto* holder = Item(this)->m_lpOleAdviseHolder;
    return holder ? holder->EnumAdvise(out) : E_FAIL;
}

HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::QueryInterface(REFIID iid, void** out) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Item(this), &iid, out);
}
ULONG STDMETHODCALLTYPE COleServerItem::XDataObject::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Item(this));
}
ULONG STDMETHODCALLTYPE COleServerItem::XDataObject::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Item(this));
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::GetData(FORMATETC* fmt, STGMEDIUM* medium) {
    return Item(this)->m_dataSource.m_xDataObject.GetData(fmt, medium);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::GetDataHere(FORMATETC* fmt, STGMEDIUM* medium) {
    return Item(this)->m_dataSource.m_xDataObject.GetDataHere(fmt, medium);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::QueryGetData(FORMATETC* fmt) {
    return Item(this)->m_dataSource.m_xDataObject.QueryGetData(fmt);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::SetData(FORMATETC* fmt, STGMEDIUM* medium, BOOL release) {
    return Item(this)->m_dataSource.m_xDataObject.SetData(fmt, medium, release);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::EnumFormatEtc(DWORD direction, IEnumFORMATETC** out) {
    return Item(this)->m_dataSource.m_xDataObject.EnumFormatEtc(direction, out);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::GetCanonicalFormatEtc(FORMATETC*, FORMATETC* out) {
    if (out) out->ptd = nullptr;
    return DATA_S_SAMEFORMATETC;
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::DAdvise(FORMATETC* fmt, DWORD flags, IAdviseSink* sink, DWORD* cookie) {
    if (!fmt) return E_INVALIDARG;
    if (!cookie) return E_POINTER;
    *cookie = 0;
    auto& holder = Item(this)->m_lpDataAdviseHolder;
    if (!holder) {
        const HRESULT result = ::CreateDataAdviseHolder(&holder);
        if (FAILED(result)) return result;
    }
    return holder->Advise(this, fmt, flags, sink, cookie);
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::DUnadvise(DWORD cookie) {
    auto* holder = Item(this)->m_lpDataAdviseHolder;
    return holder ? holder->Unadvise(cookie) : E_FAIL;
}
HRESULT STDMETHODCALLTYPE COleServerItem::XDataObject::EnumDAdvise(IEnumSTATDATA** out) {
    if (!out) return E_POINTER;
    *out = nullptr;
    auto* holder = Item(this)->m_lpDataAdviseHolder;
    return holder ? holder->EnumAdvise(out) : E_FAIL;
}
