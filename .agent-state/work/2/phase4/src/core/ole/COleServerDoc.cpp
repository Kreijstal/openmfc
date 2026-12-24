// COleServerDoc: the document of an OLE server. It exports the interfaces of an
// embedded object to a container, forwards what belongs to the item to
// COleServerItem and manages activation in place.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "openmfc/afxdocob.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/COleCntrFrameWndSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/OleStorage.h"
#include "detail/MfccoreSupport.h"
#include "detail/RegcoreSupport.h"
#include "detail/FrameLifetimeSupport.h"
#include "detail/VirtualCall.h"

#include <ole2.h>
#include <algorithm>
#include <memory>
#include <new>
#include <utility>
#include <vector>

// ---- exports of other files that are called here ----
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT id, UINT type, UINT help);
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* text, UINT type, UINT help);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long sc);
extern "C" int MS_ABI impl__AfxOleGetUserCtrl__YAHXZ();
extern "C" CWinThread* MS_ABI impl__AfxGetThread__YAPEAVCWinThread__XZ();
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" CWnd* MS_ABI impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND window);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* window);
extern "C" void MS_ABI impl__RepositionBars_CWnd__QEAAXIIIIPEAUtagRECT__PEBU2_H_Z(
    CWnd* window, UINT first, UINT last, UINT leftOver, UINT flags, RECT* result, const RECT* client, int stretch);
extern "C" int MS_ABI impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(CFrameWnd* frame);
extern "C" void MS_ABI impl__HideApplication_CWinApp__QEAAXXZ(CWinApp* app);
extern "C" int MS_ABI impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(CDocument* document, CFrameWnd* frame);
extern "C" void MS_ABI impl__SendInitialUpdate_CDocument__QEAAXXZ(CDocument* document);
extern "C" void* MS_ABI impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(COleDocument* document);
extern "C" void MS_ABI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(
    COleDocument* document, int success, IStorage* storage);
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(const COleClientItem* item, wchar_t* name);
extern "C" void MS_ABI impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(
    COleLinkingDoc* document, int visible, int removeRefs);
extern "C" int MS_ABI impl__Register_COleLinkingDoc__QEAAHPEAVCOleObjectFactory__PEB_W_Z(
    COleLinkingDoc* document, COleObjectFactory* factory, const wchar_t* path);
extern "C" long MS_ABI impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(COleLinkingDoc* document, long sc);
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException* error);

// ---- defined further down ----
extern "C" int MS_ABI impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(COleServerDoc* document);

namespace openmfc::detail::olecore {
// The data of COleServerDoc as the public header declares it. Programs reach
// these members through derived classes, so each one has its public meaning.
// (This library's own header still has other names for the same storage.)
struct ServerDocMembers {
    IOleClientSite* m_lpClientSite;
    CString m_strHostObj;
    BOOL m_bCntrVisible;
    BOOL m_bClosing;
    COleServerItem* m_pEmbeddedItem;
    COleIPFrameWnd* m_pInPlaceFrame;
    CWnd* m_pOrigParent;
    DWORD m_dwOrigStyle;
    DWORD m_dwOrigStyleEx;
    CDocObjectServer* m_pDocObjectServer;
};
static_assert(sizeof(ServerDocMembers) ==
              offsetof(COleServerDoc, m_retailTail) - offsetof(COleServerDoc, m_bEmbedded) +
              offsetof(COleServerDoc::RetailTailStorage, m_xPersistStorageVftable));

// The same for COleIPFrameWnd. The document fills these members in when it
// activates the item, and the frame uses them for its menus and its layout.
struct InPlaceFrameMembers {
    BOOL m_bUIActive;
    OLEINPLACEFRAMEINFO m_frameInfo;
    IOleInPlaceFrame* m_lpFrame;
    IOleInPlaceUIWindow* m_lpDocFrame;
    COleCntrFrameWnd* m_pMainFrame;
    COleCntrFrameWnd* m_pDocFrame;
    HMENU m_hSharedMenu;
    OLEMENUGROUPWIDTHS m_menuWidths;
    HOLEMENU m_hOleMenu;
    RECT m_rectPos;
    RECT m_rectClip;
    BOOL m_bInsideRecalc;
    BOOL m_bPreviewMode;
    HMENU m_hMenuHelpPopup;
    HMENU m_reserved;
};
static_assert(sizeof(CFrameWnd) + sizeof(InPlaceFrameMembers) == sizeof(COleIPFrameWnd));

// COleLinkingDoc keeps this in m_linkingState (COleLinkingDoc.cpp).
struct LinkingState {
    COleObjectFactory* factory;
    DWORD registration;
    BOOL visibleLock;
    int deferErrors;
};

struct ServerDocAccess {
    static ServerDocMembers& Members(COleServerDoc* document) {
        return *reinterpret_cast<ServerDocMembers*>(&document->m_bEmbedded);
    }
    static LinkingState& Linking(COleServerDoc* document) {
        return *reinterpret_cast<LinkingState*>(document->m_linkingState);
    }
    static HRESULT ActivateView(COleServerDoc* document, IOleInPlaceSite* site) {
        return document->ActivateInPlace(site, true);
    }
};
}

using namespace openmfc::detail::olecore;
using openmfc::detail::CmdTargetModuleScope;
using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

namespace {
constexpr UINT kIdUntitled = 0xF003;             // AFX_IDS_UNTITLED
constexpr UINT kIdTitleEmbedding = 0xE003;       // AFX_IDS_APP_TITLE_EMBEDDING
constexpr UINT kIdTitleInPlace = 0xE005;         // AFX_IDS_OBJ_TITLE_INPLACE
constexpr UINT kIdUpdateMenu = 0xF089;           // AFX_IDS_UPDATE_MENU
constexpr UINT kIdExitMenu = 0xF08C;             // AFX_IDS_EXIT_MENU
constexpr UINT kIdAskToUpdate = 0xF187;          // AFX_IDP_ASK_TO_UPDATE
constexpr UINT kIdFailedToUpdate = 0xF188;       // AFX_IDP_FAILED_TO_UPDATE
constexpr UINT kIdContextHelp = 0xE145;          // ID_CONTEXT_HELP
constexpr int kTempHide = 4;                     // CControlBar::tempHide
constexpr int kFileNewName = 2;                  // CDocTemplate::fileNewName

ServerDocMembers& Members(COleServerDoc* document) { return ServerDocAccess::Members(document); }
const ServerDocMembers& Members(const COleServerDoc* document) {
    return ServerDocAccess::Members(const_cast<COleServerDoc*>(document));
}
InPlaceFrameMembers& Members(COleIPFrameWnd* frame) {
    return *reinterpret_cast<InPlaceFrameMembers*>(reinterpret_cast<BYTE*>(frame) + sizeof(CFrameWnd));
}

// ---- interface parts ----
struct XPersistStorage final : IPersistStorage {
    STDMETHOD(QueryInterface)(REFIID iid, void** result) override;
    STDMETHOD_(ULONG, AddRef)() override;
    STDMETHOD_(ULONG, Release)() override;
    STDMETHOD(GetClassID)(CLSID* clsid) override;
    STDMETHOD(IsDirty)() override;
    STDMETHOD(InitNew)(IStorage* storage) override;
    STDMETHOD(Load)(IStorage* storage) override;
    STDMETHOD(Save)(IStorage* storage, BOOL sameAsLoad) override;
    STDMETHOD(SaveCompleted)(IStorage* storage) override;
    STDMETHOD(HandsOffStorage)() override;
};
struct XDataObject final : IDataObject {
    STDMETHOD(QueryInterface)(REFIID iid, void** result) override;
    STDMETHOD_(ULONG, AddRef)() override;
    STDMETHOD_(ULONG, Release)() override;
    STDMETHOD(GetData)(FORMATETC* format, STGMEDIUM* medium) override;
    STDMETHOD(GetDataHere)(FORMATETC* format, STGMEDIUM* medium) override;
    STDMETHOD(QueryGetData)(FORMATETC* format) override;
    STDMETHOD(GetCanonicalFormatEtc)(FORMATETC* format, FORMATETC* result) override;
    STDMETHOD(SetData)(FORMATETC* format, STGMEDIUM* medium, BOOL release) override;
    STDMETHOD(EnumFormatEtc)(DWORD direction, IEnumFORMATETC** result) override;
    STDMETHOD(DAdvise)(FORMATETC* format, DWORD flags, IAdviseSink* sink, DWORD* connection) override;
    STDMETHOD(DUnadvise)(DWORD connection) override;
    STDMETHOD(EnumDAdvise)(IEnumSTATDATA** result) override;
};
static_assert(sizeof(XPersistStorage) == sizeof(COleServerDoc::RetailTailStorage::m_xPersistStorageVftable));
static_assert(sizeof(XDataObject) == sizeof(COleServerDoc::RetailTailStorage::m_xDataObjectVftable));

using Tail = COleServerDoc::RetailTailStorage;
XPersistStorage* PersistStoragePart(COleServerDoc* document) {
    return reinterpret_cast<XPersistStorage*>(&document->m_retailTail.m_xPersistStorageVftable);
}
XDataObject* DataObjectPart(COleServerDoc* document) {
    return reinterpret_cast<XDataObject*>(&document->m_retailTail.m_xDataObjectVftable);
}

COleServerDoc* OwnerOf(void* part, size_t partOffset) {
    return reinterpret_cast<COleServerDoc*>(
        static_cast<BYTE*>(part) - offsetof(COleServerDoc, m_retailTail) - partOffset);
}
COleServerDoc* StorageOwner(void* part) { return OwnerOf(part, offsetof(Tail, m_xPersistStorageVftable)); }
COleServerDoc* ObjectOwner(void* part) { return OwnerOf(part, offsetof(Tail, m_xOleObject)); }
COleServerDoc* DataOwner(void* part) { return OwnerOf(part, offsetof(Tail, m_xDataObjectVftable)); }
COleServerDoc* InPlaceOwner(void* part) { return OwnerOf(part, offsetof(Tail, m_xOleInPlaceObject)); }
COleServerDoc* ActiveOwner(void* part) { return OwnerOf(part, offsetof(Tail, m_xOleInPlaceActiveObject)); }

HRESULT ProcessAndDelete(CException* error) {
    const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
    if (error) error->Delete();
    return result;
}

// Runs a call from the container in the state of the document's module. The
// document stays alive while it works, whatever the container releases.
class ServerCall {
public:
    explicit ServerCall(COleServerDoc* document) : state_(document->m_pModuleState), document_(document) {
        ::InterlockedIncrement(&document->m_dwRef);
    }
    ~ServerCall() { impl__InternalRelease_CCmdTarget__QEAAKXZ(document_); }
    ServerCall(const ServerCall&) = delete;
    ServerCall& operator=(const ServerCall&) = delete;

private:
    CmdTargetModuleScope state_;
    COleServerDoc* document_;
};

template<class Action>
HRESULT WithErrorCode(COleServerDoc* document, Action action) {
    ServerCall call(document);
    try {
        action();
        return S_OK;
    } catch (CException* error) {
        return ProcessAndDelete(error);
    }
}
// The in-place interfaces don't tell the container what went wrong.
template<class Action>
HRESULT WithoutErrorCode(COleServerDoc* document, Action action) {
    ServerCall call(document);
    try {
        return action();
    } catch (CException* error) {
        if (error) error->Delete();
        return E_UNEXPECTED;
    }
}

template<class Interface, class Call>
HRESULT ForwardToItem(COleServerDoc* document, Interface* (COleServerItem::*part)(), Call call) {
    ServerCall scope(document);
    COleServerItem* item = document->GetEmbeddedItem();
    Interface* target = item ? (item->*part)() : nullptr;
    return target ? call(target) : E_FAIL;
}
template<class Call> HRESULT ItemObject(void* part, Call call) {
    return ForwardToItem(ObjectOwner(part), &COleServerItem::GetOleObject, call);
}
template<class Call> HRESULT ItemData(void* part, Call call) {
    return ForwardToItem(DataOwner(part), &COleServerItem::GetDataObject, call);
}

// For the calls that an embedded item answers in another way than a linked one.
template<class Call> HRESULT ItemCall(void* part, Call call) {
    COleServerDoc* document = ObjectOwner(part);
    ServerCall scope(document);
    COleServerItem* item = document->GetEmbeddedItem();
    if (!item) return E_FAIL;
    try {
        return call(item);
    } catch (CException* error) {
        return ProcessAndDelete(error);
    }
}

CLSID RegisteredClass(COleServerDoc* document) {
    CLSID clsid = CLSID_NULL;
    document->m_xPersistFile.GetClassID(&clsid);
    return clsid;
}

// ---- views and frames ----
CView* FirstView(COleServerDoc* document) {
    return document->m_viewList.IsEmpty() ? nullptr : static_cast<CView*>(document->m_viewList.GetHead());
}
CFrameWnd* FirstFrame(COleServerDoc* document) {
    return static_cast<CFrameWnd*>(impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(document));
}
bool HasVisibleFrame(COleServerDoc* document) {
    CFrameWnd* frame = FirstFrame(document);
    return frame && ::IsWindowVisible(frame->m_hWnd);
}

// ---- the container's windows during activation in place ----
CDockingManager* InPlaceDockManager(CFrameWnd* frame) {
    return frame && frame->IsKindOf(COleCntrFrameWndEx::GetThisClass())
        ? &static_cast<COleCntrFrameWndEx*>(frame)->m_dockManager : nullptr;
}

bool HasInPlaceBars(COleCntrFrameWnd* frame) {
    CDockingManager* manager = InPlaceDockManager(frame);
    return !openmfc::detail::frame::ControlBars(frame).IsEmpty() ||
           (manager && !EnsureDockingState(manager).panes.empty());
}

// Lays the server's bars out at the edges of a border area and returns what
// they leave. Without move it only computes.
RECT LayoutInPlaceBars(COleCntrFrameWnd* frame, const RECT& available, bool move) {
    RECT remaining = available;
    enum : UINT { reposDefault = 0, reposQuery = 1 };
    impl__RepositionBars_CWnd__QEAAXIIIIPEAUtagRECT__PEBU2_H_Z(
        frame, 0, 0xFFFF, 0, reposQuery, &remaining, &available, TRUE);
    if (move)
        impl__RepositionBars_CWnd__QEAAXIIIIPEAUtagRECT__PEBU2_H_Z(
            frame, 0, 0xFFFF, 0, reposDefault, nullptr, &available, TRUE);
    if (CDockingManager* manager = InPlaceDockManager(frame))
        remaining = openmfc::detail::mfccore::LayoutInPlacePanes(manager, remaining, move);
    return remaining;
}

// The frame object that stands for a window of the container, so that the
// server's bars have a frame to be docked in. The window stays the container's.
COleCntrFrameWnd* CreateContainerBarFrame(COleIPFrameWnd* frame, IOleWindow* window) {
    HWND handle = nullptr;
    if (!window || FAILED(window->GetWindow(&handle)) || !handle) handle = nullptr;
    if (!window) return nullptr;
    const bool featurePack = frame->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
                             frame->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ());
    std::unique_ptr<COleCntrFrameWnd> bars(featurePack ? new COleCntrFrameWndEx(frame) : new COleCntrFrameWnd(frame));
    // A container in this module may have its own object for the window; that
    // one stays in the map.
    if (handle && CWnd::FromHandlePermanent(handle)) bars->m_hWnd = handle;
    else if (handle) bars->Attach(handle);
    return bars.release();
}
void DestroyContainerBarFrame(COleCntrFrameWnd* frame) {
    if (!frame) return;
    frame->DestroyControlBars();
    if (frame->m_hWnd && static_cast<CWnd*>(CWnd::FromHandlePermanent(frame->m_hWnd)) == frame) frame->Detach();
    delete frame;
}

// Gives back what the frame got from the container for one activation. A frame
// that is destroyed without the document has to do this itself.
void ReleaseContainerWindows(COleIPFrameWnd* frame) {
    auto& members = Members(frame);
    DestroyContainerBarFrame(std::exchange(members.m_pMainFrame, nullptr));
    DestroyContainerBarFrame(std::exchange(members.m_pDocFrame, nullptr));
    if (auto* window = std::exchange(members.m_lpDocFrame, nullptr)) window->Release();
    if (auto* window = std::exchange(members.m_lpFrame, nullptr)) window->Release();
}

// The frame may drop its pointer together with the menu, but not the reference.
BOOL BuildSharedMenu(COleIPFrameWnd* frame) {
    IOleInPlaceFrame* const container = Members(frame).m_lpFrame;
    const BOOL built = (frame->*static_cast<BOOL (COleIPFrameWnd::*)()>(&COleIPFrameWnd::BuildSharedMenu))();
    Members(frame).m_lpFrame = container;
    return built;
}
void DestroySharedMenu(COleIPFrameWnd* frame) {
    IOleInPlaceFrame* const container = Members(frame).m_lpFrame;
    frame->DestroySharedMenu();
    Members(frame).m_lpFrame = container;
}
void InstallSharedMenu(COleIPFrameWnd* frame) {
    auto& members = Members(frame);
    if (members.m_lpFrame) members.m_lpFrame->SetMenu(members.m_hSharedMenu, members.m_hOleMenu, frame->m_hWnd);
}

void SetActiveFrame(COleIPFrameWnd* frame, BOOL active) {
    CWinThread* thread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    if (!thread) return;
    if (active) thread->m_pActiveWnd = frame;
    else if (thread->m_pActiveWnd == frame) thread->m_pActiveWnd = nullptr;
}
bool IsActiveFrame(COleIPFrameWnd* frame) {
    CWinThread* thread = impl__AfxGetThread__YAPEAVCWinThread__XZ();
    return thread && thread->m_pActiveWnd == frame;
}

void ReleaseClientSite(COleServerDoc* document) {
    if (auto* site = std::exchange(Members(document).m_lpClientSite, nullptr)) site->Release();
}

void ReplaceRootStorage(COleServerDoc* document, IStorage* storage) {
    if (storage) storage->AddRef();
    if (auto* previous = std::exchange(document->m_lpRootStg, storage)) previous->Release();
}

// Client items that hold a running object, with that object's storage.
template<class Action>
void ForEachStoredItem(COleServerDoc* document, Action action) {
    POSITION position = document->GetStartPosition();
    while (COleClientItem* item = document->GetNextClientItem(position))
        if (auto object = Query<IPersistStorage>(item->m_lpObject)) action(item, object.get());
}

// After HandsOffStorage each embedded object needs a storage again: its own one
// in the new storage if the document is a compound file.
void ReopenItem(COleServerDoc* document, COleClientItem* item, IPersistStorage* object, IStorage* storage) {
    IStorage* opened = nullptr;
    if (storage && document->m_bCompoundFile) {
        wchar_t name[64] = L"";
        impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(item, name);
        storage->OpenStorage(name, nullptr, STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE,
                             nullptr, 0, &opened);
    }
    if (!opened && storage) (opened = storage)->AddRef();
    object->SaveCompleted(opened);
    if (!opened) return;
    if (auto* previous = std::exchange(item->m_lpStorage, opened)) previous->Release();
}

bool FormatText(CString& text, UINT id, const wchar_t* first, const wchar_t* second = nullptr) {
    CString format;
    if (!format.LoadString(id)) return false;
    const wchar_t* const arguments[] = {first, second};
    AfxFormatStrings(text, format, arguments, second ? 2 : 1);
    return true;
}
} // namespace

//=============================================================================
// Construction
//=============================================================================
COleServerDoc::COleServerDoc() : COleLinkingDoc(), m_bEmbedded(FALSE) {
    ::new (static_cast<void*>(&Members(this))) ServerDocMembers{};
    ::new (static_cast<void*>(PersistStoragePart(this))) XPersistStorage;
    ::new (static_cast<void*>(DataObjectPart(this))) XDataObject;
}

COleServerDoc::~COleServerDoc() {
    auto& members = Members(this);
    // The item is not told to go away; it only loses the document's reference.
    if (auto* item = std::exchange(members.m_pEmbeddedItem, nullptr)) impl__InternalRelease_CCmdTarget__QEAAKXZ(item);
    if (auto* server = std::exchange(members.m_pDocObjectServer, nullptr)) delete server;
    ReleaseClientSite(this);
    members.m_strHostObj.~CString();
    RemoveServerDocState(this);
}

// An attached document object supplies the interfaces of an active document. The
// document's own parts for storage and data are not in its interface map.
// Symbol: ?GetInterfaceHook@COleServerDoc@@MEAAPEAUIUnknown@@PEBX@Z
extern "C" IUnknown* MS_ABI impl__GetInterfaceHook_COleServerDoc__MEAAPEAUIUnknown__PEBX_Z(
    COleServerDoc* document, const void* iid)
{
    if (!document || !iid) return nullptr;
    const IID& wanted = *static_cast<const IID*>(iid);
    if (auto* server = Members(document).m_pDocObjectServer) {
        // The identity and the lifetime stay with the document.
        if (wanted != IID_IUnknown)
            if (IUnknown* part = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(server, iid)) return part;
    }
    if (wanted == IID_IUnknown || wanted == IID_IPersistStorage) return PersistStoragePart(document);
    if (wanted == IID_IDataObject) return DataObjectPart(document);
    return nullptr;
}
IUnknown* COleServerDoc::GetInterfaceHook(const void* iid) {
    return impl__GetInterfaceHook_COleServerDoc__MEAAPEAUIUnknown__PEBX_Z(this, iid);
}

//=============================================================================
// Items
//=============================================================================
COleServerItem* COleServerDoc::GetEmbeddedItem() {
    auto& item = Members(this).m_pEmbeddedItem;
    if (!item && (item = OnGetEmbeddedItem())) ::InterlockedIncrement(&item->m_dwRef);
    return item;
}

COleServerItem* COleServerDoc::OnGetEmbeddedItem() {
    POSITION position = GetStartPosition();
    return GetNextServerItem(position);
}

COleServerItem* COleServerDoc::GetLinkedServerItem(const wchar_t* name) { return OnGetLinkedItem(name); }

// Symbol: ?OnGetLinkedItem@COleServerDoc@@UEAAPEAVCOleServerItem@@PEB_W@Z
extern "C" COleServerItem* MS_ABI impl__OnGetLinkedItem_COleServerDoc__UEAAPEAVCOleServerItem__PEB_W_Z(
    COleServerDoc* document, const wchar_t* name)
{
    if (!document || !name) return nullptr;
    POSITION position = document->GetStartPosition();
    while (COleServerItem* item = document->GetNextServerItem(position))
        if (item->m_strItemName == name) return item;
    return nullptr;
}
COleServerItem* COleServerDoc::OnGetLinkedItem(LPCWSTR name) {
    return impl__OnGetLinkedItem_COleServerDoc__UEAAPEAVCOleServerItem__PEB_W_Z(this, name);
}

// Symbol: ?NotifyAllItems@COleServerDoc@@IEAAXW4OLE_NOTIFICATION@@_K@Z
extern "C" void MS_ABI impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(
    COleServerDoc* document, int code, unsigned long long param)
{
    if (!document) return;
    POSITION position = document->GetStartPosition();
    while (COleServerItem* item = document->GetNextServerItem(position))
        item->NotifyClient(static_cast<OLE_NOTIFICATION>(code), static_cast<DWORD_PTR>(param));
}
void COleServerDoc::NotifyChanged() {
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(this, OLE_CHANGED, DVASPECT_CONTENT);
}
void COleServerDoc::NotifyClosed() {
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(this, OLE_CLOSED, 0);
}
void COleServerDoc::NotifySaved() {
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(this, OLE_SAVED, 0);
}

// Only a document of a registered server has a name that links depend on.
void COleServerDoc::NotifyRename(const wchar_t* name) {
    COleObjectFactory* factory = ServerDocAccess::Linking(this).factory;
    if (!factory) return;
    Revoke();
    if (name) impl__Register_COleLinkingDoc__QEAAHPEAVCOleObjectFactory__PEB_W_Z(this, factory, name);
    Owner<IMoniker> moniker(GetMoniker(OLEGETMONIKER_ONLYIFTHERE));
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(
        this, OLE_RENAMED, reinterpret_cast<DWORD_PTR>(moniker.get()));
}

// Symbol: ?UpdateAllItems@COleServerDoc@@QEAAXPEAVCOleServerItem@@_JPEAVCObject@@W4tagDVASPECT@@@Z
extern "C" void MS_ABI impl__UpdateAllItems_COleServerDoc__QEAAXPEAVCOleServerItem___JPEAVCObject__W4tagDVASPECT___Z(
    COleServerDoc* document, COleServerItem* sender, __int64 hint, CObject* object, int aspect)
{
    if (!document) return;
    POSITION position = document->GetStartPosition();
    while (COleServerItem* item = document->GetNextServerItem(position))
        if (item != sender) item->OnUpdate(sender, static_cast<LPARAM>(hint), object, static_cast<DVASPECT>(aspect));
}

// Server items that delete themselves belong to the contents of the document.
// Symbol: ?DeleteContents@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_COleServerDoc__UEAAXXZ(COleServerDoc* document)
{
    if (!document) return;
    document->COleDocument::DeleteContents();
    POSITION position = document->GetStartPosition();
    while (COleServerItem* item = document->GetNextServerItem(position))
        if (item->m_bAutoDelete) delete item;
    position = document->GetStartPosition();
    while (COleServerItem* item = document->GetNextServerItem(position))
        if (!item->m_dwRef) item->OnFinalRelease();
}
void COleServerDoc::DeleteContents() {
    impl__DeleteContents_COleServerDoc__UEAAXXZ(this);
}

// The container names an embedded document; only a document without a client site
// has a moniker of its own.
// Symbol: ?GetMoniker@COleServerDoc@@UEAAPEAUIMoniker@@W4tagOLEGETMONIKER@@@Z
extern "C" LPMONIKER MS_ABI impl__GetMoniker_COleServerDoc__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(
    COleServerDoc* document, int assign)
{
    if (!document) return nullptr;
    auto* site = Members(document).m_lpClientSite;
    if (!site) return document->COleLinkingDoc::GetMoniker(static_cast<OLEGETMONIKER>(assign));
    IMoniker* moniker = nullptr;
    site->GetMoniker(assign, OLEWHICHMK_OBJFULL, &moniker);
    return moniker;
}
IMoniker* COleServerDoc::GetMoniker(OLEGETMONIKER assign) {
    return impl__GetMoniker_COleServerDoc__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(this, assign);
}

//=============================================================================
// Resources and texts
//=============================================================================
// CDocTemplate::SetServerInfo loaded a menu and accelerators for each role of the
// document. A stand-alone document leaves the choice to the frame.
// Symbol: ?GetDefaultAccelerator@COleServerDoc@@MEAAPEAUHACCEL__@@XZ
extern "C" HACCEL MS_ABI impl__GetDefaultAccelerator_COleServerDoc__MEAAPEAUHACCEL____XZ(COleServerDoc* document)
{
    if (!document || !document->m_pDocTemplate) return nullptr;
    const auto& members = Members(document);
    if (members.m_pInPlaceFrame) return document->m_pDocTemplate->m_hAccelInPlaceServer;
    return members.m_lpClientSite ? document->m_pDocTemplate->m_hAccelEmbedding : nullptr;
}
HACCEL COleServerDoc::GetDefaultAccelerator() {
    return impl__GetDefaultAccelerator_COleServerDoc__MEAAPEAUHACCEL____XZ(this);
}
// Symbol: ?GetDefaultMenu@COleServerDoc@@MEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__GetDefaultMenu_COleServerDoc__MEAAPEAUHMENU____XZ(COleServerDoc* document)
{
    if (!document || !document->m_pDocTemplate) return nullptr;
    const auto& members = Members(document);
    if (members.m_pInPlaceFrame) return document->m_pDocTemplate->m_hMenuInPlaceServer;
    return members.m_lpClientSite ? document->m_pDocTemplate->m_hMenuEmbedding : nullptr;
}
HMENU COleServerDoc::GetDefaultMenu() {
    return impl__GetDefaultMenu_COleServerDoc__MEAAPEAUHMENU____XZ(this);
}

// Symbol: ?GetFileTypeString@COleServerDoc@@MEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI
impl__GetFileTypeString_COleServerDoc__MEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COleServerDoc* document, CString& type)
{
    CDocTemplate* source = document ? document->m_pDocTemplate : nullptr;
    return source && source->GetDocString(type, kFileNewName) && !type.IsEmpty();
}
BOOL COleServerDoc::GetFileTypeString(CString& type) {
    return impl__GetFileTypeString_COleServerDoc__MEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, type);
}

void COleServerDoc::OnSetHostNames(const wchar_t*, const wchar_t* object) {
    auto& members = Members(this);
    if (!members.m_lpClientSite) return;
    if (object) members.m_strHostObj = object;
    else members.m_strHostObj.LoadString(kIdUntitled);
    CString type, title;
    if (GetFileTypeString(type) && FormatText(title, kIdTitleEmbedding, type, members.m_strHostObj)) SetTitle(title);
}

// Symbol: ?UpdateUsingHostObj@COleServerDoc@@IEAAXIPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__UpdateUsingHostObj_COleServerDoc__IEAAXIPEAVCCmdUI___Z(
    COleServerDoc* document, unsigned int id, CCmdUI* ui)
{
    if (!document || !ui || !Members(document).m_lpClientSite) return;
    CString text;
    if (FormatText(text, id, Members(document).m_strHostObj)) ui->SetText(text);
}
// Symbol: ?OnUpdateFileExit@COleServerDoc@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateFileExit_COleServerDoc__IEAAXPEAVCCmdUI___Z(COleServerDoc* document, CCmdUI* ui) {
    impl__UpdateUsingHostObj_COleServerDoc__IEAAXIPEAVCCmdUI___Z(document, kIdExitMenu, ui);
}
// Symbol: ?OnUpdateFileUpdate@COleServerDoc@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateFileUpdate_COleServerDoc__IEAAXPEAVCCmdUI___Z(COleServerDoc* document, CCmdUI* ui) {
    impl__UpdateUsingHostObj_COleServerDoc__IEAAXIPEAVCCmdUI___Z(document, kIdUpdateMenu, ui);
}

//=============================================================================
// Document objects
//=============================================================================
// Symbol: ?ActivateDocObject@COleServerDoc@@QEAAXXZ
extern "C" void MS_ABI impl__ActivateDocObject_COleServerDoc__QEAAXXZ(COleServerDoc* document)
{
    if (!document) return;
    if (auto* server = Members(document).m_pDocObjectServer) server->ActivateDocObject();
}
// A server of active documents overrides this and creates its CDocObjectServer.
// Symbol: ?GetDocObjectServer@COleServerDoc@@MEAAPEAVCDocObjectServer@@PEAUIOleDocumentSite@@@Z
extern "C" CDocObjectServer* MS_ABI impl__GetDocObjectServer_COleServerDoc__MEAAPEAVCDocObjectServer__PEAUIOleDocumentSite___Z(
    COleServerDoc*, IOleDocumentSite*) {
    return nullptr;
}
CDocObjectServer* COleServerDoc::GetDocObjectServer(IOleDocumentSite* site) {
    return impl__GetDocObjectServer_COleServerDoc__MEAAPEAVCDocObjectServer__PEAUIOleDocumentSite___Z(this, site);
}
// Symbol: ?OnExecOleCmd@COleServerDoc@@MEAAJPEBU_GUID@@KKPEAUtagVARIANT@@1@Z
extern "C" long MS_ABI impl__OnExecOleCmd_COleServerDoc__MEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(
    COleServerDoc*, const GUID*, unsigned long, unsigned long, void*, void*)
{
    return E_NOTIMPL;
}
HRESULT COleServerDoc::OnExecOleCmd(const GUID* group, DWORD command, DWORD options, VARIANT* in, VARIANT* out) {
    return impl__OnExecOleCmd_COleServerDoc__MEAAJPEBU_GUID__KKPEAUtagVARIANT__1_Z(this, group, command, options, in, out);
}

//=============================================================================
// Activation in place
//=============================================================================
// Symbol: ?ActivateInPlace@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__ActivateInPlace_COleServerDoc__QEAAHXZ(COleServerDoc* document) {
    return document && document->ActivateInPlace();
}

namespace {
bool InPlaceTitle(COleServerDoc* document, CString& title) {
    CString type;
    if (!document->GetFileTypeString(type)) return false;
    const auto* module = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
    const wchar_t* application = module ? module->m_lpszCurrentAppName : nullptr;
    FormatText(title, kIdTitleInPlace, application ? application : L"", type);
    return true;
}

// Bars for the container's windows. The frame may refuse to be active without them.
BOOL CreateContainerBars(COleIPFrameWnd* frame) {
    auto& members = Members(frame);
    members.m_pMainFrame = CreateContainerBarFrame(frame, members.m_lpFrame);
    members.m_pDocFrame = CreateContainerBarFrame(frame, members.m_lpDocFrame);
    openmfc::detail::colecntrframewnd::InPlaceBarCreation creation(members.m_pMainFrame, members.m_pDocFrame);
    return frame->OnCreateControlBars(static_cast<CFrameWnd*>(members.m_pMainFrame),
                                      static_cast<CFrameWnd*>(members.m_pDocFrame));
}

// Tells the container about the active object, negotiates the space for bars and
// installs the merged menu.
void ShowInContainer(COleServerDoc* document, COleIPFrameWnd* frame, const CString& title) {
    auto& members = Members(frame);
    IOleInPlaceActiveObject* active = &document->m_retailTail.m_xOleInPlaceActiveObject;
    const auto current = [&] { return Members(document).m_pInPlaceFrame == frame; };
    if (members.m_lpFrame) members.m_lpFrame->SetActiveObject(active, title);
    if (current() && members.m_lpDocFrame) members.m_lpDocFrame->SetActiveObject(active, title);
    if (current()) document->OnShowControlBars(members.m_pMainFrame, TRUE);
    if (current() && members.m_pDocFrame) document->OnShowControlBars(members.m_pDocFrame, TRUE);
    if (current()) document->OnResizeBorder(nullptr, members.m_lpFrame, TRUE);
    if (current() && members.m_lpDocFrame) document->OnResizeBorder(nullptr, members.m_lpDocFrame, FALSE);
    if (current()) InstallSharedMenu(frame);
}

// Undoes the steps of an activation that did not succeed.
void CancelActivation(COleServerDoc* document, IOleInPlaceSite* site, bool uiActive) {
    if (uiActive) site->OnUIDeactivate(FALSE);
    if (COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame) {
        document->DestroyInPlaceFrame(frame);
        Members(document).m_pInPlaceFrame = nullptr;
    }
    site->OnInPlaceDeactivate();
}
}

BOOL COleServerDoc::ActivateInPlace() {
    auto& members = Members(this);
    if (!members.m_lpClientSite) return FALSE;
    if (members.m_pInPlaceFrame) {
        if (Members(members.m_pInPlaceFrame).m_bUIActive) {
            members.m_lpClientSite->ShowObject();
            return TRUE;
        }
        OnDeactivate();
    }
    CFrameWnd* open = FirstFrame(this);
    if (!open) AfxThrowInvalidArgException();
    // An item that is open in its own window is not edited in place as well.
    if (::IsWindowVisible(open->m_hWnd)) return FALSE;
    CString title;
    if (!InPlaceTitle(this, title)) return FALSE;

    const auto site = Query<IOleInPlaceSite>(members.m_lpClientSite);
    if (!site || site->CanInPlaceActivate() != S_OK || site->OnInPlaceActivate() != S_OK) return FALSE;
    bool uiActive = false;
    try {
        HWND parent = nullptr;
        site->GetWindow(&parent);
        COleIPFrameWnd* frame = members.m_pInPlaceFrame =
            CreateInPlaceFrame(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(parent));
        bool ready = frame && (uiActive = site->OnUIActivate() == S_OK);
        RECT position{}, clip{};
        if (ready) {
            auto& inPlace = Members(frame);
            inPlace.m_frameInfo.cb = sizeof(inPlace.m_frameInfo);
            ready = site->GetWindowContext(&inPlace.m_lpFrame, &inPlace.m_lpDocFrame, &position, &clip,
                                           &inPlace.m_frameInfo) == S_OK && inPlace.m_lpFrame;
        }
        if (!ready || !BuildSharedMenu(frame) || !CreateContainerBars(frame)) {
            CancelActivation(this, site.get(), uiActive);
            return FALSE;
        }
        OnSetItemRects(&position, &clip);
        ShowInContainer(this, frame, title);
        if (members.m_pInPlaceFrame != frame) return FALSE;
        if (members.m_lpClientSite) members.m_lpClientSite->ShowObject();
        if (members.m_pInPlaceFrame != frame) return FALSE;
        Members(frame).m_bUIActive = TRUE;
        frame->ShowWindow(SW_SHOW);
        frame->SetFocus();
        impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(this, TRUE, FALSE);
    } catch (...) {
        CancelActivation(this, site.get(), uiActive);
        throw;
    }
    OnFrameWindowActivate(TRUE);
    return members.m_pInPlaceFrame != nullptr;
}

// The view of a document object is activated by its document site, which decided
// already that it may be active and gives the rectangles later.
HRESULT COleServerDoc::ActivateInPlace(IOleInPlaceSite* site, bool docObject) {
    if (!docObject) return ActivateInPlace() ? S_OK : E_FAIL;
    auto& members = Members(this);
    if (!members.m_lpClientSite) return S_OK;
    if (!site) return E_UNEXPECTED;
    CString title;
    if (!InPlaceTitle(this, title)) return E_FAIL;
    HRESULT result = site->OnInPlaceActivate();
    if (result != S_OK) return FAILED(result) ? result : E_FAIL;
    HWND parent = nullptr;
    site->GetWindow(&parent);

    if (!members.m_pInPlaceFrame) {
        bool uiActive = false;
        try {
            COleIPFrameWnd* frame = members.m_pInPlaceFrame =
                CreateInPlaceFrame(impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(parent));
            result = frame ? S_OK : E_FAIL;
            if (result == S_OK) {
                auto& inPlace = Members(frame);
                RECT position{}, clip{};
                inPlace.m_frameInfo.cb = sizeof(inPlace.m_frameInfo);
                result = site->GetWindowContext(&inPlace.m_lpFrame, &inPlace.m_lpDocFrame, &position, &clip,
                                                &inPlace.m_frameInfo);
                if (result == S_OK && !inPlace.m_lpFrame) result = E_FAIL;
            }
            if (result == S_OK) uiActive = (result = site->OnUIActivate()) == S_OK;
            if (result == S_OK && (!BuildSharedMenu(frame) || !CreateContainerBars(frame))) result = E_FAIL;
        } catch (...) {
            CancelActivation(this, site, uiActive);
            throw;
        }
        if (result != S_OK) {
            CancelActivation(this, site, uiActive);
            return FAILED(result) ? result : E_FAIL;
        }
    }
    COleIPFrameWnd* frame = members.m_pInPlaceFrame;
    ShowInContainer(this, frame, title);
    if (members.m_pInPlaceFrame != frame) return E_FAIL;
    Members(frame).m_bUIActive = TRUE;
    frame->ShowWindow(SW_SHOW);
    frame->SetFocus();
    OnFrameWindowActivate(TRUE);
    return S_OK;
}

// Moves an existing view to another parent and makes it the active view there. The
// view is not notified: it does not lose or gain activation.
// Symbol: ?ConnectView@COleServerDoc@@IEAAXPEAVCWnd@@PEAVCView@@@Z
extern "C" void MS_ABI impl__ConnectView_COleServerDoc__IEAAXPEAVCWnd__PEAVCView___Z(
    COleServerDoc*, CWnd* parent, CView* view)
{
    if (!parent || !view) AfxThrowInvalidArgException();
    view->SetParent(parent);
    CFrameWnd* frame = view->GetParentFrame();
    if (!frame) AfxThrowInvalidArgException();
    frame->SetActiveView(view, FALSE);
    frame->RecalcLayout(TRUE);
}

// Symbol: ?CreateInPlaceFrame@COleServerDoc@@MEAAPEAVCOleIPFrameWnd@@PEAVCWnd@@@Z
extern "C" COleIPFrameWnd* MS_ABI
impl__CreateInPlaceFrame_COleServerDoc__MEAAPEAVCOleIPFrameWnd__PEAVCWnd___Z(
    COleServerDoc* document, CWnd* parent) {
    return document ? document->COleServerDoc::CreateInPlaceFrame(parent) : nullptr;
}

// The first view of the document moves into the frame until the deactivation; a
// document without views gets a new one.
COleIPFrameWnd* COleServerDoc::CreateInPlaceFrame(CWnd* parent) {
    if (!m_pDocTemplate) return nullptr;
    auto& members = Members(this);
    CView* view = FirstView(this);
    if (view) {
        members.m_dwOrigStyle = static_cast<DWORD>(::GetWindowLongW(view->m_hWnd, GWL_STYLE));
        members.m_dwOrigStyleEx = static_cast<DWORD>(::GetWindowLongW(view->m_hWnd, GWL_EXSTYLE));
    }
    CFrameWnd* created = m_pDocTemplate->CreateOleFrame(parent, this, view == nullptr);
    if (!created) return nullptr;
    if (!created->IsKindOf(COleIPFrameWnd::GetThisClass())) {
        created->DestroyWindow();
        return nullptr;
    }
    if (view) {
        members.m_pOrigParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(view->m_hWnd));
        CWnd::ModifyStyleEx(view->m_hWnd, WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
        impl__ConnectView_COleServerDoc__IEAAXPEAVCWnd__PEAVCView___Z(this, created, view);
    }
    return static_cast<COleIPFrameWnd*>(created);
}

// Symbol: ?DestroyInPlaceFrame@COleServerDoc@@MEAAXPEAVCOleIPFrameWnd@@@Z
extern "C" void MS_ABI impl__DestroyInPlaceFrame_COleServerDoc__MEAAXPEAVCOleIPFrameWnd___Z(
    COleServerDoc* document, COleIPFrameWnd* frame) {
    if (document) document->COleServerDoc::DestroyInPlaceFrame(frame);
}

void COleServerDoc::DestroyInPlaceFrame(COleIPFrameWnd* frame) {
    if (!frame) return;
    auto& members = Members(this);
    CWnd* parent = std::exchange(members.m_pOrigParent, nullptr);
    CView* view = parent ? FirstView(this) : nullptr;
    if (view) {
        ::SetWindowLongW(view->m_hWnd, GWL_STYLE, static_cast<LONG>(members.m_dwOrigStyle));
        ::SetWindowLongW(view->m_hWnd, GWL_EXSTYLE, static_cast<LONG>(members.m_dwOrigStyleEx));
        ::SetWindowPos(view->m_hWnd, nullptr, 0, 0, 0, 0,
                       SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        impl__ConnectView_COleServerDoc__IEAAXPEAVCWnd__PEAVCView___Z(this, parent, view);
    }
    frame->SetActiveView(nullptr, TRUE);
    ReleaseContainerWindows(frame);
    frame->DestroyWindow();
}

// Symbol: ?OnDeactivate@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__OnDeactivate_COleServerDoc__UEAAXXZ(COleServerDoc* document) {
    if (document) document->COleServerDoc::OnDeactivate();
}

void COleServerDoc::OnDeactivate() {
    auto& members = Members(this);
    COleIPFrameWnd* frame = members.m_pInPlaceFrame;
    if (!frame) return;
    if (Members(frame).m_bUIActive) OnDeactivateUI(FALSE);
    if (members.m_pInPlaceFrame != frame) return;
    DestroySharedMenu(frame);
    SetActiveFrame(frame, FALSE);
    DestroyInPlaceFrame(frame);
    members.m_pInPlaceFrame = nullptr;
    if (const auto site = Query<IOleInPlaceSite>(members.m_lpClientSite)) site->OnInPlaceDeactivate();
}

// Symbol: ?OnDeactivateUI@COleServerDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__OnDeactivateUI_COleServerDoc__UEAAXH_Z(COleServerDoc* document, BOOL undoable) {
    if (document) document->COleServerDoc::OnDeactivateUI(undoable);
}

void COleServerDoc::OnDeactivateUI(BOOL undoable) {
    auto& members = Members(this);
    COleIPFrameWnd* frame = members.m_pInPlaceFrame;
    if (!frame || !Members(frame).m_bUIActive) return;
    auto& inPlace = Members(frame);
    if (inPlace.m_lpFrame) inPlace.m_lpFrame->SetActiveObject(nullptr, nullptr);
    if (inPlace.m_lpDocFrame) inPlace.m_lpDocFrame->SetActiveObject(nullptr, nullptr);
    if (inPlace.m_pMainFrame) OnShowControlBars(inPlace.m_pMainFrame, FALSE);
    if (inPlace.m_pDocFrame) OnShowControlBars(inPlace.m_pDocFrame, FALSE);
    inPlace.m_bUIActive = FALSE;
    // The view of a document object stays visible in its container.
    if (!members.m_pDocObjectServer) frame->ShowWindow(SW_HIDE);
    SetActiveFrame(frame, FALSE);
    if (const auto site = Query<IOleInPlaceSite>(members.m_lpClientSite)) site->OnUIDeactivate(undoable);
}

// Symbol: ?OnFrameWindowActivate@COleServerDoc@@MEAAXH@Z
extern "C" void MS_ABI impl__OnFrameWindowActivate_COleServerDoc__MEAAXH_Z(COleServerDoc* document, int active)
{
    COleIPFrameWnd* frame = document ? Members(document).m_pInPlaceFrame : nullptr;
    if (!frame || (!active && !IsActiveFrame(frame))) return;
    CView* view = frame->GetActiveView();
    SetActiveFrame(frame, active);
    frame->SendMessage(WM_ACTIVATEAPP, active, 0);
    if (Members(document).m_pInPlaceFrame != frame) return;
    frame->SendMessage(WM_ACTIVATE, active ? WA_ACTIVE : WA_INACTIVE, 0);
    if (Members(document).m_pInPlaceFrame != frame) return;
    if (!active && view) view->OnActivateView(FALSE, view, view);
}
void COleServerDoc::OnFrameWindowActivate(BOOL active) {
    impl__OnFrameWindowActivate_COleServerDoc__MEAAXH_Z(this, active);
}

// Symbol: ?OnDocWindowActivate@COleServerDoc@@UEAAXH@Z
extern "C" void MS_ABI impl__OnDocWindowActivate_COleServerDoc__UEAAXH_Z(COleServerDoc* document, int active) {
    if (document) document->COleServerDoc::OnDocWindowActivate(active);
}

// An MDI container shows the bars and the menu of the active object only while its
// document window is active.
void COleServerDoc::OnDocWindowActivate(BOOL active) {
    COleIPFrameWnd* frame = Members(this).m_pInPlaceFrame;
    if (!frame) return;
    auto& inPlace = Members(frame);
    SetActiveFrame(frame, active);
    if (inPlace.m_pDocFrame) OnShowControlBars(inPlace.m_pDocFrame, active);
    if (inPlace.m_pMainFrame) OnShowControlBars(inPlace.m_pMainFrame, active);
    if (inPlace.m_lpDocFrame) OnResizeBorder(nullptr, inPlace.m_lpDocFrame, FALSE);
    if (inPlace.m_lpFrame) OnResizeBorder(nullptr, inPlace.m_lpFrame, TRUE);
    if (Members(this).m_pInPlaceFrame != frame) return;
    if (active) InstallSharedMenu(frame);
    else if (CView* view = frame->GetActiveView()) view->OnActivateView(FALSE, view, view);
    if (Members(this).m_pInPlaceFrame == frame)
        frame->SendMessage(WM_ACTIVATE, active ? WA_ACTIVE : WA_INACTIVE, 0);
}

// Symbol: ?OnShowControlBars@COleServerDoc@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnShowControlBars_COleServerDoc__UEAAXPEAVCFrameWnd__H_Z(
    COleServerDoc* document, CFrameWnd* frame, BOOL show) {
    if (document) document->COleServerDoc::OnShowControlBars(frame, show);
}

// Bars that the user closed stay closed: only those that were hidden here come back.
void COleServerDoc::OnShowControlBars(CFrameWnd* frame, BOOL show) {
    if (!frame) return;
    std::vector<CControlBar*> bars;
    for (auto* node = openmfc::detail::frame::ControlBars(frame).m_pNodeHead; node; node = node->pNext)
        bars.push_back(static_cast<CControlBar*>(node->data));
    for (CControlBar* bar : bars) {
        if (show ? (bar->m_nStateFlags & kTempHide) != 0 : bar->IsVisible() != FALSE) {
            if (show) bar->m_nStateFlags &= ~kTempHide;
            else bar->m_nStateFlags |= kTempHide;
            bar->DelayShow(show);
        }
    }
    if (CDockingManager* manager = InPlaceDockManager(frame)) manager->ShowPanes(show);
}

// Symbol: ?OnResizeBorder@COleServerDoc@@UEAAXPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" void MS_ABI impl__OnResizeBorder_COleServerDoc__UEAAXPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    COleServerDoc* document, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
    if (document) document->COleServerDoc::OnResizeBorder(border, window, main);
}

// Negotiates the space that the server's bars need at the border of one of the
// container's windows. If the container has no room, the bars are hidden.
void COleServerDoc::OnResizeBorder(LPCRECT border, IOleInPlaceUIWindow* window, BOOL main) {
    if (!window) AfxThrowInvalidArgException();
    COleIPFrameWnd* frame = Members(this).m_pInPlaceFrame;
    if (!frame) return;
    COleCntrFrameWnd* bars = main ? Members(frame).m_pMainFrame : Members(frame).m_pDocFrame;
    if (!bars) return;
    RECT available{};
    if (border) available = *border;
    else if (window->GetBorder(&available) != S_OK) {
        window->SetBorderSpace(nullptr);
        return;
    }
    if (IsActiveFrame(frame)) OnShowControlBars(bars, TRUE);
    BORDERWIDTHS widths{};
    if (HasInPlaceBars(bars)) {
        const RECT remaining = LayoutInPlaceBars(bars, available, false);
        widths = {remaining.left - available.left, remaining.top - available.top,
                  available.right - remaining.right, available.bottom - remaining.bottom};
        if (window->RequestBorderSpace(&widths) == S_OK) {
            window->SetBorderSpace(&widths);
            LayoutInPlaceBars(bars, available, true);
            return;
        }
        widths = {};
    }
    OnShowControlBars(bars, FALSE);
    window->SetBorderSpace(&widths);
}

// A bar of the server changed: the border has to be negotiated again.
void COleServerDoc::RecalcContainerControlBars(CFrameWnd* frame) {
    COleIPFrameWnd* inPlaceFrame = Members(this).m_pInPlaceFrame;
    if (!inPlaceFrame || !frame) return;
    auto& inPlace = Members(inPlaceFrame);
    const bool main = frame == inPlace.m_pMainFrame;
    IOleInPlaceUIWindow* window = main ? inPlace.m_lpFrame
        : frame == inPlace.m_pDocFrame ? inPlace.m_lpDocFrame : nullptr;
    if (!window || frame->m_retailTail.m_bInRecalcLayout) return;
    frame->m_retailTail.m_bInRecalcLayout = TRUE;
    try {
        OnResizeBorder(nullptr, window, main);
    } catch (...) {
        frame->m_retailTail.m_bInRecalcLayout = FALSE;
        throw;
    }
    if (Members(this).m_pInPlaceFrame == inPlaceFrame) frame->m_retailTail.m_bInRecalcLayout = FALSE;
}

// Symbol: ?OnReactivateAndUndo@COleServerDoc@@MEAAHXZ
extern "C" int MS_ABI impl__OnReactivateAndUndo_COleServerDoc__MEAAHXZ(COleServerDoc*) { return FALSE; }
BOOL COleServerDoc::OnReactivateAndUndo() {
    return impl__OnReactivateAndUndo_COleServerDoc__MEAAHXZ(this);
}

namespace {
template<class Call> BOOL AskInPlaceSite(COleServerDoc* document, Call call) {
    if (!document) return FALSE;
    const auto site = Query<IOleInPlaceSite>(Members(document).m_lpClientSite);
    return site && call(site.get()) == S_OK;
}
}
// Symbol: ?DeactivateAndUndo@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__DeactivateAndUndo_COleServerDoc__QEAAHXZ(COleServerDoc* document)
{
    return AskInPlaceSite(document, [](IOleInPlaceSite* site) { return site->DeactivateAndUndo(); });
}
// Symbol: ?DiscardUndoState@COleServerDoc@@QEAAHXZ
extern "C" int MS_ABI impl__DiscardUndoState_COleServerDoc__QEAAHXZ(COleServerDoc* document)
{
    return AskInPlaceSite(document, [](IOleInPlaceSite* site) { return site->DiscardUndoState(); });
}
// Symbol: ?RequestPositionChange@COleServerDoc@@QEAAXPEBUtagRECT@@@Z
extern "C" void MS_ABI impl__RequestPositionChange_COleServerDoc__QEAAXPEBUtagRECT___Z(
    COleServerDoc* document, const RECT* position)
{
    AskInPlaceSite(document, [position](IOleInPlaceSite* site) { return site->OnPosRectChange(position); });
}
// Symbol: ?ScrollContainerBy@COleServerDoc@@QEAAHVCSize@@@Z
extern "C" int MS_ABI impl__ScrollContainerBy_COleServerDoc__QEAAHVCSize___Z(COleServerDoc* document, SIZE distance)
{
    return AskInPlaceSite(document, [distance](IOleInPlaceSite* site) { return site->Scroll(distance); });
}

// Symbol: ?OnSetItemRects@COleServerDoc@@MEAAXPEBUtagRECT@@0@Z
extern "C" void MS_ABI impl__OnSetItemRects_COleServerDoc__MEAAXPEBUtagRECT__0_Z(
    COleServerDoc* document, LPCRECT position, LPCRECT clip) {
    if (document) document->COleServerDoc::OnSetItemRects(position, clip);
}
void COleServerDoc::OnSetItemRects(LPCRECT position, LPCRECT clip) {
    if (COleIPFrameWnd* frame = Members(this).m_pInPlaceFrame) frame->RepositionFrame(position, clip);
}

// Symbol: ?GetItemClipRect@COleServerDoc@@QEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemClipRect_COleServerDoc__QEBAXPEAUtagRECT___Z(
    const COleServerDoc* document, RECT* clip)
{
    if (!document || !clip) return;
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    *clip = frame ? Members(frame).m_rectClip : RECT{};
}
// Symbol: ?GetItemPosition@COleServerDoc@@QEBAXPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__GetItemPosition_COleServerDoc__QEBAXPEAUtagRECT___Z(
    const COleServerDoc* document, RECT* position)
{
    if (!document || !position) return;
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    *position = frame ? Members(frame).m_rectPos : RECT{};
}

// The factor compares the pixels that the container gives to the item with the
// pixels of its natural extent.
// Symbol: ?GetZoomFactor@COleServerDoc@@QEBAHPEAUtagSIZE@@0PEBUtagRECT@@@Z
extern "C" int MS_ABI impl__GetZoomFactor_COleServerDoc__QEBAHPEAUtagSIZE__0PEBUtagRECT___Z(
    const COleServerDoc* document, tagSIZE* numerator, tagSIZE* denominator, const RECT* position)
{
    SIZE given{1, 1}, natural{1, 1};
    COleIPFrameWnd* frame = document ? Members(document).m_pInPlaceFrame : nullptr;
    if (frame) {
        const RECT& bounds = position ? *position : Members(frame).m_rectPos;
        given = {bounds.right - bounds.left, bounds.bottom - bounds.top};
        CSize extent(0, 0);
        COleServerItem* item = const_cast<COleServerDoc*>(document)->GetEmbeddedItem();
        // An item may need to be asked twice, because the first call computes its size.
        for (int attempt = 0; item && attempt < 2; ++attempt)
            if (item->OnGetExtent(DVASPECT_CONTENT, extent) && extent.cx && extent.cy) break;
        constexpr int himetricPerInch = 2540;
        HDC screen = ::GetDC(nullptr);
        natural = {::MulDiv(extent.cx, ::GetDeviceCaps(screen, LOGPIXELSX), himetricPerInch),
                   ::MulDiv(extent.cy, ::GetDeviceCaps(screen, LOGPIXELSY), himetricPerInch)};
        ::ReleaseDC(nullptr, screen);
        if (!natural.cx || !natural.cy) natural = given;
    }
    if (numerator) *numerator = given;
    if (denominator) *denominator = natural;
    return given.cx != natural.cx || given.cy != natural.cy;
}

//=============================================================================
// Showing and hiding the document in its own window
//=============================================================================
namespace {
void ShowDocumentWindow(COleServerDoc* document) {
    CFrameWnd* frame = FirstFrame(document);
    CWnd* window = frame ? frame : impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
    // The container scrolls the object into view before a window opens for it.
    auto* site = Members(document).m_lpClientSite;
    if (site && !(window && ::IsWindowVisible(window->m_hWnd))) site->ShowObject();
    if (frame) {
        frame->ActivateFrame(-1);
        CFrameWnd* top = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(frame);
        if (top) top->ActivateFrame(-1);
        else top = frame;
        top->OnUpdateFrameMenu(nullptr);
        ::SetForegroundWindow(top->m_hWnd);
        return;
    }
    // A document without a frame shows the window of the application.
    if (!window || !window->m_hWnd) return;
    if (!::IsWindowVisible(window->m_hWnd)) ::ShowWindow(window->m_hWnd, SW_SHOWNORMAL);
    ::SetForegroundWindow(window->m_hWnd);
}

// An application that runs only for its containers disappears with the document,
// unless it is an MDI frame that still shows another one.
void HideIdleApplication() {
    if (impl__AfxOleGetUserCtrl__YAHXZ()) return;
    CWinApp* app = impl__AfxGetApp__YAPEAVCWinApp__XZ();
    CWnd* main = impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
    if (!app || !main || !main->m_hWnd) return;
    if (main->IsKindOf(CMDIFrameWnd::GetThisClass())) {
        CWnd* child = static_cast<CMDIFrameWnd*>(main)->MDIGetActive(nullptr);
        if (child && (::GetWindowLongW(child->m_hWnd, GWL_STYLE) & WS_VISIBLE)) return;
    }
    impl__HideApplication_CWinApp__QEAAXXZ(app);
}

// One frame is kept, hidden, for the next time; the others are closed.
void HideDocumentWindows(COleServerDoc* document) {
    std::vector<HWND> frames;
    for (auto position = document->m_viewList.GetHeadPosition(); position.pNode;) {
        CFrameWnd* frame = static_cast<CView*>(document->m_viewList.GetNext(position))->GetParentFrame();
        if (frame && std::find(frames.begin(), frames.end(), frame->m_hWnd) == frames.end())
            frames.push_back(frame->m_hWnd);
    }
    bool first = true;
    for (HWND window : frames) {
        auto* frame = static_cast<CFrameWnd*>(static_cast<CWnd*>(CWnd::FromHandlePermanent(window)));
        if (!frame) continue;
        document->PreCloseFrame(frame);
        if (std::exchange(first, false)) frame->ActivateFrame(SW_HIDE);
        else frame->DestroyWindow();
    }
    HideIdleApplication();
}

void SetContainerVisible(COleServerDoc* document, BOOL visible) {
    auto& members = Members(document);
    if (!members.m_lpClientSite || (!visible && !members.m_bCntrVisible)) return;
    members.m_bCntrVisible = visible;
    members.m_lpClientSite->OnShowWindow(visible);
}
}

// Symbol: ?OnShowDocument@COleServerDoc@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShowDocument_COleServerDoc__MEAAXH_Z(COleServerDoc* document, int show)
{
    if (!document) return;
    auto& members = Members(document);
    if (show) {
        if (members.m_pInPlaceFrame) document->OnDeactivate();
        ShowDocumentWindow(document);
        SetContainerVisible(document, TRUE);
        impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(document, TRUE, FALSE);
        return;
    }
    if (COleIPFrameWnd* frame = members.m_pInPlaceFrame) {
        if (Members(frame).m_bUIActive) document->OnDeactivateUI(FALSE);
        if (members.m_pInPlaceFrame == frame) frame->ActivateFrame(SW_HIDE);
        return;
    }
    HideDocumentWindows(document);
    SetContainerVisible(document, FALSE);
}
void COleServerDoc::OnShowDocument(BOOL show) {
    impl__OnShowDocument_COleServerDoc__MEAAXH_Z(this, show);
}

//=============================================================================
// Closing
//=============================================================================
// While the last frame closes, requests to close that come back from the container,
// for instance from its save prompt, are ignored.
// Symbol: ?CanCloseFrame@COleServerDoc@@UEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__CanCloseFrame_COleServerDoc__UEAAHPEAVCFrameWnd___Z(
    COleServerDoc* document, CFrameWnd* frame)
{
    if (!document) return FALSE;
    Members(document).m_bClosing = TRUE;
    const BOOL close = impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(document, frame);
    if (!close) Members(document).m_bClosing = FALSE;
    return close;
}
BOOL COleServerDoc::CanCloseFrame(CFrameWnd* frame) {
    return impl__CanCloseFrame_COleServerDoc__UEAAHPEAVCFrameWnd___Z(this, frame);
}

// Symbol: ?OnClose@COleServerDoc@@MEAAXW4tagOLECLOSE@@@Z
extern "C" void MS_ABI impl__OnClose_COleServerDoc__MEAAXW4tagOLECLOSE___Z(
    COleServerDoc* document, unsigned long option)
{
    if (!document || Members(document).m_bClosing) return;
    if (document->IsModified()) {
        // The user saw the changes in a window, so they are never thrown away.
        if (option == OLECLOSE_SAVEIFDIRTY || HasVisibleFrame(document)) {
            try {
                document->SaveEmbedding();
            } catch (CException* error) {
                if (error) error->Delete();   // the document closes all the same
            }
        } else if (option == OLECLOSE_PROMPTSAVE) {
            impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(document);
        }
    }
    if (Members(document).m_pInPlaceFrame) document->OnDeactivate();
    // The container still holds the object; its last reference deletes the document.
    const BOOL autoDelete = std::exchange(document->m_bAutoDelete, FALSE);
    document->OnCloseDocument();
    document->m_bAutoDelete = autoDelete;
}
void COleServerDoc::OnClose(OLECLOSE closeOption) {
    impl__OnClose_COleServerDoc__MEAAXW4tagOLECLOSE___Z(this, closeOption);
}

// Symbol: ?OnCloseDocument@COleServerDoc@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_COleServerDoc__UEAAXXZ(COleServerDoc* document)
{
    if (!document) return;
    auto& members = Members(document);
    if (COleIPFrameWnd* frame = members.m_pInPlaceFrame) {
        // An active item has to be deactivated first. Without views the frame is
        // being destroyed together with the container's window.
        if (FirstView(document)) return;
        ReleaseContainerWindows(frame);
        SetActiveFrame(frame, FALSE);
        members.m_pInPlaceFrame = nullptr;
        members.m_pOrigParent = nullptr;
    }
    // The container may release the object while it is told that the document closes.
    ::InterlockedIncrement(&document->m_dwRef);
    const BOOL autoDelete = std::exchange(document->m_bAutoDelete, FALSE);
    SetContainerVisible(document, FALSE);
    document->NotifyClosed();
    impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(document, FALSE, TRUE);
    document->COleLinkingDoc::OnCloseDocument();
    ReleaseClientSite(document);
    ::InterlockedDecrement(&document->m_dwRef);
    document->m_bAutoDelete = autoDelete;
    if (autoDelete) delete document;
}
void COleServerDoc::OnCloseDocument() {
    impl__OnCloseDocument_COleServerDoc__UEAAXXZ(this);
}

//=============================================================================
// Saving
//=============================================================================
void COleServerDoc::SaveEmbedding() {
    auto* site = Members(this).m_lpClientSite;
    if (!site) return;
    const HRESULT result = site->SaveObject();
    if (result != S_OK) impl__AfxThrowOleException__YAXJ_Z(result);
}

// Symbol: ?OnUpdateDocument@COleServerDoc@@UEAAHXZ
extern "C" int MS_ABI impl__OnUpdateDocument_COleServerDoc__UEAAHXZ(COleServerDoc* document)
{
    if (!document) return FALSE;
    if (!document->IsModified()) return TRUE;
    try {
        document->SaveEmbedding();
    } catch (CException* error) {
        if (error) error->Delete();
        impl__AfxMessageBox__YAHIII_Z(kIdFailedToUpdate, MB_OK, kIdFailedToUpdate);
        return FALSE;
    }
    return TRUE;
}
BOOL COleServerDoc::OnUpdateDocument() {
    return impl__OnUpdateDocument_COleServerDoc__UEAAHXZ(this);
}
// Symbol: ?OnFileUpdate@COleServerDoc@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileUpdate_COleServerDoc__IEAAXXZ(COleServerDoc* document)
{
    if (document) document->OnUpdateDocument();
}

// The document of a container is written back without asking.
// Symbol: ?SaveModified@COleServerDoc@@MEAAHXZ
extern "C" int MS_ABI impl__SaveModified_COleServerDoc__MEAAHXZ(COleServerDoc* document)
{
    if (!document) return FALSE;
    if (!Members(document).m_lpClientSite) return document->COleLinkingDoc::SaveModified();
    document->OnUpdateDocument();   // reports its errors itself
    return TRUE;
}
BOOL COleServerDoc::SaveModified() {
    return impl__SaveModified_COleServerDoc__MEAAHXZ(this);
}

// Symbol: ?SaveModifiedPrompt@COleServerDoc@@IEAAHXZ
extern "C" int MS_ABI impl__SaveModifiedPrompt_COleServerDoc__IEAAHXZ(COleServerDoc* document)
{
    if (!document) return FALSE;
    if (!Members(document).m_lpClientSite) return document->SaveModified();
    if (!document->IsModified()) return TRUE;
    CString question;
    FormatText(question, kIdAskToUpdate, document->m_strTitle);
    switch (impl__AfxMessageBox__YAHPEB_WII_Z(question, MB_YESNOCANCEL, kIdAskToUpdate)) {
    case IDCANCEL: return FALSE;
    case IDYES: document->OnUpdateDocument(); break;
    }
    return TRUE;
}

// Symbol: ?OnSaveDocument@COleServerDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_COleServerDoc__UEAAHPEB_W_Z(
    COleServerDoc* document, const wchar_t* path)
{
    if (!document) return FALSE;
    const BOOL remember = document->m_bRemember;
    if (!document->COleLinkingDoc::OnSaveDocument(path)) return FALSE;
    if (remember) document->NotifySaved();   // a copy doesn't change what links see
    return TRUE;
}
BOOL COleServerDoc::OnSaveDocument(LPCWSTR path) {
    return impl__OnSaveDocument_COleServerDoc__UEAAHPEB_W_Z(this, path);
}

// Asks for a file and saves to it without adopting it: the document keeps its
// storage and its name.
// Symbol: ?OnFileSaveCopyAs@COleServerDoc@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSaveCopyAs_COleServerDoc__IEAAXXZ(COleServerDoc* document)
{
    if (!document) return;
    IStorage* storage = std::exchange(document->m_lpRootStg, nullptr);
    try {
        document->m_bRemember = FALSE;
        document->DoSave(nullptr, FALSE);
    } catch (CException* error) {
        if (error) error->Delete();   // the save reported it
    }
    document->m_lpRootStg = storage;
    document->m_bRemember = TRUE;
}

namespace {
// A server must not show message boxes while its container works: the errors of
// loading and saving come back as an exception.
template<class Work> void WithoutMessages(COleServerDoc* document, Work work) {
    ++ServerDocAccess::Linking(document).deferErrors;
    BOOL done = FALSE;
    try {
        done = work();
    } catch (...) {
        impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(document, S_OK);
        throw;
    }
    const SCODE sc = impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(document, E_OUTOFMEMORY);
    if (done) return;
    if (sc == E_OUTOFMEMORY) AfxThrowMemoryException();
    impl__AfxThrowOleException__YAXJ_Z(sc);
}
void PrepareEmbedding(COleServerDoc* document, IStorage* storage) {
    document->DeleteContents();
    if (!storage) AfxThrowInvalidArgException();
    document->CDocument::m_bEmbedded = TRUE;
    ReplaceRootStorage(document, storage);
}
}

// Symbol: ?OnNewEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnNewEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* document, IStorage* storage)
{
    if (!document) return;
    PrepareEmbedding(document, storage);
    WithoutMessages(document, [document] { return document->OnNewDocument(); });
    // A new object has to be saved once, even when the user changes nothing.
    document->SetModifiedFlag(TRUE);
    impl__SendInitialUpdate_CDocument__QEAAXXZ(document);
}
void COleServerDoc::OnNewEmbedding(IStorage* storage) {
    impl__OnNewEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(this, storage);
}

// Symbol: ?OnOpenEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnOpenEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* document, IStorage* storage)
{
    if (!document) return;
    PrepareEmbedding(document, storage);
    WithoutMessages(document, [document] { return document->OnOpenDocument(nullptr); });
    document->SetModifiedFlag(FALSE);
    impl__SendInitialUpdate_CDocument__QEAAXXZ(document);
}
void COleServerDoc::OnOpenEmbedding(IStorage* storage) {
    impl__OnOpenEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(this, storage);
}

// IPersistStorage::Save made the storage the document's root already.
// Symbol: ?OnSaveEmbedding@COleServerDoc@@MEAAXPEAUIStorage@@@Z
extern "C" void MS_ABI impl__OnSaveEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(
    COleServerDoc* document, IStorage*)
{
    if (document) WithoutMessages(document, [document] { return document->OnSaveDocument(nullptr); });
}
void COleServerDoc::OnSaveEmbedding(IStorage* storage) {
    impl__OnSaveEmbedding_COleServerDoc__MEAAXPEAUIStorage___Z(this, storage);
}

//=============================================================================
// IPersistStorage
//=============================================================================
// Symbol: ?GetClassID@XPersistStorage@COleServerDoc@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistStorage_COleServerDoc__UEAAJPEAU_GUID___Z(void* part, GUID* clsid) {
    return clsid ? StorageOwner(part)->m_xPersistFile.GetClassID(clsid) : E_POINTER;
}

// Symbol: ?IsDirty@XPersistStorage@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistStorage_COleServerDoc__UEAAJXZ(void* part)
{
    COleServerDoc* document = StorageOwner(part);
    BOOL modified = FALSE;
    const HRESULT result = WithErrorCode(document, [&] { modified = document->IsModified(); });
    return FAILED(result) || modified ? result : S_FALSE;
}

// Symbol: ?InitNew@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__InitNew_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(void* part, void* storage)
{
    COleServerDoc* document = StorageOwner(part);
    return WithErrorCode(document, [&] { document->OnNewEmbedding(static_cast<IStorage*>(storage)); });
}

// Symbol: ?Load@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__Load_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(void* part, void* storage)
{
    COleServerDoc* document = StorageOwner(part);
    return WithErrorCode(document, [&] { document->OnOpenEmbedding(static_cast<IStorage*>(storage)); });
}

// Symbol: ?Save@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@H@Z
extern "C" long MS_ABI impl__Save_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage__H_Z(
    void* part, void* target, int sameAsLoad)
{
    COleServerDoc* document = StorageOwner(part);
    auto* storage = static_cast<IStorage*>(target);
    return WithErrorCode(document, [&] {
        if (sameAsLoad && !document->IsModified()) return;
        if (!sameAsLoad && !storage) AfxThrowInvalidArgException();
        struct Restore {
            COleServerDoc* document;
            IStorage* root;
            ~Restore() {
                document->m_lpRootStg = root;
                document->m_bRemember = TRUE;
            }
        } restore{document, document->m_lpRootStg};
        if (!sameAsLoad) document->m_lpRootStg = storage;
        document->m_bSameAsLoad = sameAsLoad;
        document->m_bRemember = FALSE;
        document->OnSaveEmbedding(storage);
        document->m_bSameAsLoad = TRUE;
        if (!sameAsLoad) return;
        document->SetModifiedFlag(FALSE);
        document->NotifySaved();
    });
}

// Symbol: ?SaveCompleted@XPersistStorage@COleServerDoc@@UEAAJPEAUIStorage@@@Z
extern "C" long MS_ABI impl__SaveCompleted_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(
    void* part, void* target)
{
    COleServerDoc* document = StorageOwner(part);
    auto* storage = static_cast<IStorage*>(target);
    return WithErrorCode(document, [&] {
        // The items keep the storages of the last save only if the document moves there.
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(document, storage != nullptr, storage);
        if (!document->m_lpRootStg)
            ForEachStoredItem(document, [&](COleClientItem* item, IPersistStorage* object) {
                ReopenItem(document, item, object, storage);
            });
        if (!storage) return;
        ReplaceRootStorage(document, storage);
        document->NotifySaved();
    });
}

// Symbol: ?HandsOffStorage@XPersistStorage@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__HandsOffStorage_XPersistStorage_COleServerDoc__UEAAJXZ(void* part)
{
    COleServerDoc* document = StorageOwner(part);
    ServerCall call(document);
    ForEachStoredItem(document, [](COleClientItem*, IPersistStorage* object) { object->HandsOffStorage(); });
    ReplaceRootStorage(document, nullptr);
    return S_OK;
}

//=============================================================================
// IOleObject
//=============================================================================
// Symbol: ?SetClientSite@XOleObject@COleServerDoc@@UEAAJPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__SetClientSite_XOleObject_COleServerDoc__UEAAJPEAUIOleClientSite___Z(
    void* part, IOleClientSite* site) {
    return static_cast<COleServerDoc::XOleObject*>(part)->COleServerDoc::XOleObject::SetClientSite(site);
}

// A site for active documents turns the object into one. The document object gets
// the reference to that site.
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetClientSite(IOleClientSite* site) {
    COleServerDoc* document = ObjectOwner(this);
    auto& members = Members(document);
    if (auto documentSite = Query<IOleDocumentSite>(site)) {
        if (members.m_pDocObjectServer) members.m_pDocObjectServer->SetDocSite(documentSite.release());
        else members.m_pDocObjectServer = document->GetDocObjectServer(documentSite.release());
    } else if (members.m_pDocObjectServer) {
        members.m_pDocObjectServer->ReleaseDocSite();
        if (!site) delete std::exchange(members.m_pDocObjectServer, nullptr);
    }
    if (site) site->AddRef();
    ReleaseClientSite(document);
    members.m_lpClientSite = site;
    return S_OK;
}

// Symbol: ?GetClientSite@XOleObject@COleServerDoc@@UEAAJPEAPEAUIOleClientSite@@@Z
extern "C" long MS_ABI impl__GetClientSite_XOleObject_COleServerDoc__UEAAJPEAPEAUIOleClientSite___Z(
    void* part, IOleClientSite** result)
{
    if (!result) return E_POINTER;
    *result = Members(ObjectOwner(part)).m_lpClientSite;
    if (!*result) return E_FAIL;
    (*result)->AddRef();
    return S_OK;
}

// Symbol: ?SetHostNames@XOleObject@COleServerDoc@@UEAAJPEB_W0@Z
extern "C" long MS_ABI impl__SetHostNames_XOleObject_COleServerDoc__UEAAJPEB_W0_Z(
    void* part, const wchar_t* application, const wchar_t* object)
{
    COleServerDoc* document = ObjectOwner(part);
    WithErrorCode(document, [&] { document->OnSetHostNames(application, object); });
    return S_OK;   // the names are only for the user interface
}

// Symbol: ?Close@XOleObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__Close_XOleObject_COleServerDoc__UEAAJK_Z(void* part, unsigned long option) {
    return static_cast<COleServerDoc::XOleObject*>(part)->COleServerDoc::XOleObject::Close(option);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Close(DWORD option) {
    COleServerDoc* document = ObjectOwner(this);
    return WithErrorCode(document, [&] { document->OnClose(static_cast<OLECLOSE>(option)); });
}

// The new name comes from the site, not from the argument.
// Symbol: ?SetMoniker@XOleObject@COleServerDoc@@UEAAJKPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__SetMoniker_XOleObject_COleServerDoc__UEAAJKPEAUIMoniker___Z(
    void* part, unsigned long, void*)
{
    COleServerDoc* document = ObjectOwner(part);
    ServerCall call(document);
    auto* site = Members(document).m_lpClientSite;
    if (!site) return E_FAIL;
    IMoniker* moniker = nullptr;
    site->GetMoniker(OLEGETMONIKER_ONLYIFTHERE, OLEWHICHMK_OBJFULL, &moniker);
    Owner<IMoniker> release(moniker);
    impl__NotifyAllItems_COleServerDoc__IEAAXW4OLE_NOTIFICATION___K_Z(
        document, OLE_RENAMED, reinterpret_cast<DWORD_PTR>(moniker));
    return S_OK;
}

// Symbol: ?GetMoniker@XOleObject@COleServerDoc@@UEAAJKKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__GetMoniker_XOleObject_COleServerDoc__UEAAJKKPEAPEAUIMoniker___Z(
    void* part, unsigned long assign, unsigned long, void** result)
{
    if (!result) return E_POINTER;
    *result = nullptr;
    COleServerDoc* document = ObjectOwner(part);
    const HRESULT status = WithErrorCode(document, [&] {
        *result = document->GetMoniker(static_cast<OLEGETMONIKER>(assign));
    });
    return FAILED(status) || *result ? status : E_FAIL;
}

// Symbol: ?InitFromData@XOleObject@COleServerDoc@@UEAAJPEAUIDataObject@@HK@Z
extern "C" long MS_ABI impl__InitFromData_XOleObject_COleServerDoc__UEAAJPEAUIDataObject__HK_Z(
    void* part, void* data, int creation, unsigned long)
{
    return ItemCall(part, [&](COleServerItem* item) -> HRESULT {
        COleDataObject source;   // empty if the container has no data for the item
        if (data) source.Attach(static_cast<IDataObject*>(data), FALSE);
        return item->OnInitFromData(&source, creation) ? S_OK : S_FALSE;
    });
}

// Symbol: ?GetClipboardData@XOleObject@COleServerDoc@@UEAAJKPEAPEAUIDataObject@@@Z
extern "C" long MS_ABI impl__GetClipboardData_XOleObject_COleServerDoc__UEAAJKPEAPEAUIDataObject___Z(
    void* part, unsigned long reserved, void** result)
{
    if (!result) return E_POINTER;
    return ItemObject(part, [&](IOleObject* item) {
        return item->GetClipboardData(reserved, reinterpret_cast<IDataObject**>(result));
    });
}

// Symbol: ?DoVerb@XOleObject@COleServerDoc@@UEAAJJPEAUtagMSG@@PEAUIOleClientSite@@JPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__DoVerb_XOleObject_COleServerDoc__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(
    void* part, LONG verb, MSG* message, IOleClientSite* site, LONG index, HWND parent, LPCRECT position)
{
    return ItemObject(part, [&](IOleObject* item) {
        return item->DoVerb(verb, message, site, index, parent, position);
    });
}

// Symbol: ?EnumVerbs@XOleObject@COleServerDoc@@UEAAJPEAPEAUIEnumOLEVERB@@@Z
extern "C" long MS_ABI impl__EnumVerbs_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumOLEVERB___Z(void* part, void** result)
{
    if (!result) return E_POINTER;
    *result = nullptr;
    return ::OleRegEnumVerbs(RegisteredClass(ObjectOwner(part)), reinterpret_cast<IEnumOLEVERB**>(result));
}

// Symbol: ?Update@XOleObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__Update_XOleObject_COleServerDoc__UEAAJXZ(void* part)
{
    return ItemObject(part, [](IOleObject* item) { return item->Update(); });
}

// Symbol: ?IsUpToDate@XOleObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__IsUpToDate_XOleObject_COleServerDoc__UEAAJXZ(void* part)
{
    return ItemObject(part, [](IOleObject* item) { return item->IsUpToDate(); });
}

// Symbol: ?GetUserClassID@XOleObject@COleServerDoc@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetUserClassID_XOleObject_COleServerDoc__UEAAJPEAU_GUID___Z(void* part, GUID* clsid)
{
    return clsid ? ObjectOwner(part)->m_xPersistFile.GetClassID(clsid) : E_POINTER;
}

// Symbol: ?GetUserType@XOleObject@COleServerDoc@@UEAAJKPEAPEA_W@Z
extern "C" long MS_ABI impl__GetUserType_XOleObject_COleServerDoc__UEAAJKPEAPEA_W_Z(
    void* part, unsigned long form, wchar_t** type)
{
    if (!type) return E_POINTER;
    *type = nullptr;
    return ::OleRegGetUserType(RegisteredClass(ObjectOwner(part)), form, type);
}

// Symbol: ?SetExtent@XOleObject@COleServerDoc@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__SetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(
    void* part, unsigned long aspect, SIZE* size)
{
    if (!size) return E_INVALIDARG;
    return ItemCall(part, [&](COleServerItem* item) -> HRESULT {
        return item->OnSetExtent(static_cast<DVASPECT>(aspect), CSize(*size)) ? S_OK : E_FAIL;
    });
}

// Symbol: ?GetExtent@XOleObject@COleServerDoc@@UEAAJKPEAUtagSIZE@@@Z
extern "C" long MS_ABI impl__GetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(
    void* part, unsigned long aspect, SIZE* size)
{
    if (!size) return E_POINTER;
    return ItemObject(part, [&](IOleObject* item) { return item->GetExtent(aspect, size); });
}

// Symbol: ?Advise@XOleObject@COleServerDoc@@UEAAJPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__Advise_XOleObject_COleServerDoc__UEAAJPEAUIAdviseSink__PEAK_Z(
    void* part, void* sink, unsigned long* connection)
{
    if (!connection) return E_POINTER;
    return ItemObject(part, [&](IOleObject* item) {
        return item->Advise(static_cast<IAdviseSink*>(sink), connection);
    });
}

// Symbol: ?Unadvise@XOleObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__Unadvise_XOleObject_COleServerDoc__UEAAJK_Z(void* part, unsigned long connection)
{
    return ItemObject(part, [&](IOleObject* item) { return item->Unadvise(connection); });
}

// Symbol: ?EnumAdvise@XOleObject@COleServerDoc@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumAdvise_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(void* part, void** result)
{
    if (!result) return E_POINTER;
    return ItemObject(part, [&](IOleObject* item) {
        return item->EnumAdvise(reinterpret_cast<IEnumSTATDATA**>(result));
    });
}

// Symbol: ?GetMiscStatus@XOleObject@COleServerDoc@@UEAAJKPEAK@Z
extern "C" long MS_ABI impl__GetMiscStatus_XOleObject_COleServerDoc__UEAAJKPEAK_Z(
    void* part, unsigned long aspect, unsigned long* status)
{
    if (!status) return E_POINTER;
    *status = 0;
    return ::OleRegGetMiscStatus(RegisteredClass(ObjectOwner(part)), aspect, status);
}

// Symbol: ?SetColorScheme@XOleObject@COleServerDoc@@UEAAJPEAUtagLOGPALETTE@@@Z
extern "C" long MS_ABI impl__SetColorScheme_XOleObject_COleServerDoc__UEAAJPEAUtagLOGPALETTE___Z(
    void* part, void* palette)
{
    return ItemObject(part, [&](IOleObject* item) {
        return item->SetColorScheme(static_cast<LOGPALETTE*>(palette));
    });
}

//=============================================================================
// IDataObject: the data of the embedded item
//=============================================================================
// Symbol: ?GetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    void* part, void* format, void* medium)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->GetData(static_cast<FORMATETC*>(format), static_cast<STGMEDIUM*>(medium));
    });
}

// Symbol: ?GetDataHere@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@@Z
extern "C" long MS_ABI impl__GetDataHere_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(
    void* part, void* format, void* medium)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->GetDataHere(static_cast<FORMATETC*>(format), static_cast<STGMEDIUM*>(medium));
    });
}

// Symbol: ?QueryGetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@@Z
extern "C" long MS_ABI impl__QueryGetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC___Z(void* part, void* format)
{
    return ItemData(part, [&](IDataObject* item) { return item->QueryGetData(static_cast<FORMATETC*>(format)); });
}

// Symbol: ?GetCanonicalFormatEtc@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@0@Z
extern "C" long MS_ABI impl__GetCanonicalFormatEtc_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__0_Z(
    void*, void*, void*)
{
    return DATA_S_SAMEFORMATETC;
}

// Symbol: ?SetData@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@PEAUtagSTGMEDIUM@@H@Z
extern "C" long MS_ABI impl__SetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(
    void* part, void* format, void* medium, int release)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->SetData(static_cast<FORMATETC*>(format), static_cast<STGMEDIUM*>(medium), release);
    });
}

// Symbol: ?EnumFormatEtc@XDataObject@COleServerDoc@@UEAAJKPEAPEAUIEnumFORMATETC@@@Z
extern "C" long MS_ABI impl__EnumFormatEtc_XDataObject_COleServerDoc__UEAAJKPEAPEAUIEnumFORMATETC___Z(
    void* part, unsigned long direction, void** result)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->EnumFormatEtc(direction, reinterpret_cast<IEnumFORMATETC**>(result));
    });
}

// Symbol: ?DAdvise@XDataObject@COleServerDoc@@UEAAJPEAUtagFORMATETC@@KPEAUIAdviseSink@@PEAK@Z
extern "C" long MS_ABI impl__DAdvise_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(
    void* part, void* format, unsigned long flags, void* sink, unsigned long* connection)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->DAdvise(static_cast<FORMATETC*>(format), flags, static_cast<IAdviseSink*>(sink), connection);
    });
}

// Symbol: ?DUnadvise@XDataObject@COleServerDoc@@UEAAJK@Z
extern "C" long MS_ABI impl__DUnadvise_XDataObject_COleServerDoc__UEAAJK_Z(void* part, unsigned long connection)
{
    return ItemData(part, [&](IDataObject* item) { return item->DUnadvise(connection); });
}

// Symbol: ?EnumDAdvise@XDataObject@COleServerDoc@@UEAAJPEAPEAUIEnumSTATDATA@@@Z
extern "C" long MS_ABI impl__EnumDAdvise_XDataObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(void* part, void** result)
{
    return ItemData(part, [&](IDataObject* item) {
        return item->EnumDAdvise(reinterpret_cast<IEnumSTATDATA**>(result));
    });
}

//=============================================================================
// IOleInPlaceObject and IOleInPlaceActiveObject
//=============================================================================
namespace {
HRESULT InPlaceWindow(COleServerDoc* document, HWND* window) {
    if (!window) return E_POINTER;
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    *window = frame ? frame->m_hWnd : nullptr;
    return *window ? S_OK : E_FAIL;
}

// The command is posted, because the container is in the middle of a call.
HRESULT InPlaceHelpMode(COleServerDoc* document, BOOL enter) {
    ServerCall call(document);
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    if (!frame) return E_UNEXPECTED;
    if (enter) {
        if (frame->m_retailMiddle.m_bHelpMode) return S_OK;
        if (!impl__CanEnterHelpMode_CFrameWnd__QEAAHXZ(frame)) return E_UNEXPECTED;
        ::PostMessageW(frame->m_hWnd, WM_COMMAND, kIdContextHelp, 0);
    } else {
        frame->ExitHelpMode();
    }
    return S_OK;
}
}

// Symbol: ?GetWindow@XOleInPlaceObject@COleServerDoc@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(void* part, HWND* window) {
    return InPlaceWindow(InPlaceOwner(part), window);
}
// Symbol: ?GetWindow@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(void* part, HWND* window) {
    return InPlaceWindow(ActiveOwner(part), window);
}
// Symbol: ?ContextSensitiveHelp@XOleInPlaceObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceObject_COleServerDoc__UEAAJH_Z(void* part, int enter) {
    return InPlaceHelpMode(InPlaceOwner(part), enter);
}
// Symbol: ?ContextSensitiveHelp@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* part, int enter) {
    return InPlaceHelpMode(ActiveOwner(part), enter);
}

// Symbol: ?InPlaceDeactivate@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__InPlaceDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(void* part)
{
    COleServerDoc* document = InPlaceOwner(part);
    return WithoutErrorCode(document, [&] {
        if (Members(document).m_pInPlaceFrame) document->OnDeactivate();
        return S_OK;
    });
}

// Symbol: ?UIDeactivate@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__UIDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(void* part)
{
    COleServerDoc* document = InPlaceOwner(part);
    return WithoutErrorCode(document, [&] {
        COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
        if (frame && Members(frame).m_bUIActive) document->OnDeactivateUI(FALSE);
        return S_OK;
    });
}

// Symbol: ?SetObjectRects@XOleInPlaceObject@COleServerDoc@@UEAAJPEBUtagRECT@@0@Z
extern "C" long MS_ABI impl__SetObjectRects_XOleInPlaceObject_COleServerDoc__UEAAJPEBUtagRECT__0_Z(
    void* part, const RECT* position, const RECT* clip)
{
    COleServerDoc* document = InPlaceOwner(part);
    return WithoutErrorCode(document, [&] {
        document->OnSetItemRects(position, clip);
        return S_OK;
    });
}

// Symbol: ?ReactivateAndUndo@XOleInPlaceObject@COleServerDoc@@UEAAJXZ
extern "C" long MS_ABI impl__ReactivateAndUndo_XOleInPlaceObject_COleServerDoc__UEAAJXZ(void* part)
{
    COleServerDoc* document = InPlaceOwner(part);
    return WithoutErrorCode(document, [&]() -> HRESULT {
        return document->OnReactivateAndUndo() ? S_OK : INPLACE_E_NOTUNDOABLE;
    });
}

// Symbol: ?TranslateAcceleratorW@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAUtagMSG___Z(
    void* part, void* message)
{
    COleServerDoc* document = ActiveOwner(part);
    ServerCall call(document);
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    return frame && message && frame->PreTranslateMessage(static_cast<MSG*>(message)) ? S_OK : S_FALSE;
}

// Symbol: ?OnFrameWindowActivate@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* part, int active)
{
    COleServerDoc* document = ActiveOwner(part);
    return WithoutErrorCode(document, [&] {
        document->OnFrameWindowActivate(active);
        return S_OK;
    });
}

// Symbol: ?OnDocWindowActivate@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* part, int active)
{
    COleServerDoc* document = ActiveOwner(part);
    return WithoutErrorCode(document, [&] {
        document->OnDocWindowActivate(active);
        return S_OK;
    });
}

// Symbol: ?ResizeBorder@XOleInPlaceActiveObject@COleServerDoc@@UEAAJPEBUtagRECT@@PEAUIOleInPlaceUIWindow@@H@Z
extern "C" long MS_ABI impl__ResizeBorder_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
    void* part, LPCRECT border, IOleInPlaceUIWindow* window, BOOL main)
{
    COleServerDoc* document = ActiveOwner(part);
    return WithoutErrorCode(document, [&] {
        document->OnResizeBorder(border, window, main);
        return S_OK;
    });
}

// Symbol: ?EnableModeless@XOleInPlaceActiveObject@COleServerDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__EnableModeless_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(void* part, int enable)
{
    COleServerDoc* document = ActiveOwner(part);
    ServerCall call(document);
    COleIPFrameWnd* frame = Members(document).m_pInPlaceFrame;
    if (!frame) return E_UNEXPECTED;
    // The container's calls don't have to be balanced.
    const bool modal = frame->m_retailTail.m_cModalStack != 0;
    if (enable && modal) frame->EndModalState();
    else if (!enable && !modal) frame->BeginModalState();
    return S_OK;
}

//=============================================================================
// The interface parts that programs and containers call
//=============================================================================
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(ObjectOwner(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleObject::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ObjectOwner(this));
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleObject::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ObjectOwner(this));
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetClientSite(IOleClientSite** site) {
    return impl__GetClientSite_XOleObject_COleServerDoc__UEAAJPEAPEAUIOleClientSite___Z(this, site);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetHostNames(LPCOLESTR app, LPCOLESTR object) {
    return impl__SetHostNames_XOleObject_COleServerDoc__UEAAJPEB_W0_Z(this, app, object);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetMoniker(DWORD which, IMoniker* moniker) {
    return impl__SetMoniker_XOleObject_COleServerDoc__UEAAJKPEAUIMoniker___Z(this, which, moniker);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) {
    return impl__GetMoniker_XOleObject_COleServerDoc__UEAAJKKPEAPEAUIMoniker___Z(this, assign, which, reinterpret_cast<void**>(moniker));
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::InitFromData(IDataObject* data, BOOL creation, DWORD reserved) {
    return impl__InitFromData_XOleObject_COleServerDoc__UEAAJPEAUIDataObject__HK_Z(this, data, creation, reserved);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetClipboardData(DWORD reserved, IDataObject** data) {
    return impl__GetClipboardData_XOleObject_COleServerDoc__UEAAJKPEAPEAUIDataObject___Z(this, reserved, reinterpret_cast<void**>(data));
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::DoVerb(LONG verb, MSG* message, IOleClientSite* site, LONG index, HWND parent, LPCRECT position) {
    return impl__DoVerb_XOleObject_COleServerDoc__UEAAJJPEAUtagMSG__PEAUIOleClientSite__JPEAUHWND____PEBUtagRECT___Z(this, verb, message, site, index, parent, position);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::EnumVerbs(IEnumOLEVERB** verbs) {
    return impl__EnumVerbs_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumOLEVERB___Z(this, reinterpret_cast<void**>(verbs));
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Update() {
    return impl__Update_XOleObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::IsUpToDate() {
    return impl__IsUpToDate_XOleObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetUserClassID(CLSID* clsid) {
    return impl__GetUserClassID_XOleObject_COleServerDoc__UEAAJPEAU_GUID___Z(this, clsid);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetUserType(DWORD form, LPOLESTR* name) {
    return impl__GetUserType_XOleObject_COleServerDoc__UEAAJKPEAPEA_W_Z(this, form, name);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetExtent(DWORD aspect, SIZEL* size) {
    return impl__SetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetExtent(DWORD aspect, SIZEL* size) {
    return impl__GetExtent_XOleObject_COleServerDoc__UEAAJKPEAUtagSIZE___Z(this, aspect, size);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Advise(IAdviseSink* sink, DWORD* connection) {
    return impl__Advise_XOleObject_COleServerDoc__UEAAJPEAUIAdviseSink__PEAK_Z(this, sink, connection);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::Unadvise(DWORD connection) {
    return impl__Unadvise_XOleObject_COleServerDoc__UEAAJK_Z(this, connection);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::EnumAdvise(IEnumSTATDATA** advise) {
    return impl__EnumAdvise_XOleObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(this, reinterpret_cast<void**>(advise));
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::GetMiscStatus(DWORD aspect, DWORD* status) {
    return impl__GetMiscStatus_XOleObject_COleServerDoc__UEAAJKPEAK_Z(this, aspect, status);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleObject::SetColorScheme(LOGPALETTE* palette) {
    return impl__SetColorScheme_XOleObject_COleServerDoc__UEAAJPEAUtagLOGPALETTE___Z(this, palette);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::QueryInterface(REFIID iid, void** result) {
    return InPlaceOwner(this)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::AddRef() {
    return InPlaceOwner(this)->m_retailTail.m_xOleObject.AddRef();
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::Release() {
    return InPlaceOwner(this)->m_retailTail.m_xOleObject.Release();
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::GetWindow(HWND* window) {
    return impl__GetWindow_XOleInPlaceObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::ContextSensitiveHelp(BOOL enter) {
    return impl__ContextSensitiveHelp_XOleInPlaceObject_COleServerDoc__UEAAJH_Z(this, enter);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::InPlaceDeactivate() {
    return impl__InPlaceDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::UIDeactivate() {
    return impl__UIDeactivate_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::SetObjectRects(LPCRECT position, LPCRECT clip) {
    return impl__SetObjectRects_XOleInPlaceObject_COleServerDoc__UEAAJPEBUtagRECT__0_Z(this, position, clip);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceObject::ReactivateAndUndo() {
    return impl__ReactivateAndUndo_XOleInPlaceObject_COleServerDoc__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::QueryInterface(REFIID iid, void** result) {
    return ActiveOwner(this)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::AddRef() {
    return ActiveOwner(this)->m_retailTail.m_xOleObject.AddRef();
}
ULONG STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::Release() {
    return ActiveOwner(this)->m_retailTail.m_xOleObject.Release();
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::GetWindow(HWND* window) {
    return impl__GetWindow_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::ContextSensitiveHelp(BOOL enter) {
    return impl__ContextSensitiveHelp_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, enter);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::TranslateAccelerator(LPMSG message) {
    return impl__TranslateAcceleratorW_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEAUtagMSG___Z(this, message);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::OnFrameWindowActivate(BOOL active) {
    return impl__OnFrameWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, active);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::OnDocWindowActivate(BOOL active) {
    return impl__OnDocWindowActivate_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, active);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::ResizeBorder(
    LPCRECT border, IOleInPlaceUIWindow* window, BOOL frame) {
    return impl__ResizeBorder_XOleInPlaceActiveObject_COleServerDoc__UEAAJPEBUtagRECT__PEAUIOleInPlaceUIWindow__H_Z(
        this, border, window, frame);
}
HRESULT STDMETHODCALLTYPE COleServerDoc::XOleInPlaceActiveObject::EnableModeless(BOOL enable) {
    return impl__EnableModeless_XOleInPlaceActiveObject_COleServerDoc__UEAAJH_Z(this, enable);
}

namespace {
STDMETHODIMP XPersistStorage::QueryInterface(REFIID iid, void** result) {
    return StorageOwner(this)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
STDMETHODIMP_(ULONG) XPersistStorage::AddRef() { return StorageOwner(this)->m_retailTail.m_xOleObject.AddRef(); }
STDMETHODIMP_(ULONG) XPersistStorage::Release() { return StorageOwner(this)->m_retailTail.m_xOleObject.Release(); }
STDMETHODIMP XPersistStorage::GetClassID(CLSID* clsid) {
    return impl__GetClassID_XPersistStorage_COleServerDoc__UEAAJPEAU_GUID___Z(this, clsid);
}
STDMETHODIMP XPersistStorage::IsDirty() { return impl__IsDirty_XPersistStorage_COleServerDoc__UEAAJXZ(this); }
STDMETHODIMP XPersistStorage::InitNew(IStorage* storage) {
    return impl__InitNew_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(this, storage);
}
STDMETHODIMP XPersistStorage::Load(IStorage* storage) {
    return impl__Load_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(this, storage);
}
STDMETHODIMP XPersistStorage::Save(IStorage* storage, BOOL sameAsLoad) {
    return impl__Save_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage__H_Z(this, storage, sameAsLoad);
}
STDMETHODIMP XPersistStorage::SaveCompleted(IStorage* storage) {
    return impl__SaveCompleted_XPersistStorage_COleServerDoc__UEAAJPEAUIStorage___Z(this, storage);
}
STDMETHODIMP XPersistStorage::HandsOffStorage() {
    return impl__HandsOffStorage_XPersistStorage_COleServerDoc__UEAAJXZ(this);
}

STDMETHODIMP XDataObject::QueryInterface(REFIID iid, void** result) {
    return DataOwner(this)->m_retailTail.m_xOleObject.QueryInterface(iid, result);
}
STDMETHODIMP_(ULONG) XDataObject::AddRef() { return DataOwner(this)->m_retailTail.m_xOleObject.AddRef(); }
STDMETHODIMP_(ULONG) XDataObject::Release() { return DataOwner(this)->m_retailTail.m_xOleObject.Release(); }
STDMETHODIMP XDataObject::GetData(FORMATETC* format, STGMEDIUM* medium) {
    return impl__GetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium);
}
STDMETHODIMP XDataObject::GetDataHere(FORMATETC* format, STGMEDIUM* medium) {
    return impl__GetDataHere_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM___Z(this, format, medium);
}
STDMETHODIMP XDataObject::QueryGetData(FORMATETC* format) {
    return impl__QueryGetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC___Z(this, format);
}
STDMETHODIMP XDataObject::GetCanonicalFormatEtc(FORMATETC* format, FORMATETC* result) {
    return impl__GetCanonicalFormatEtc_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__0_Z(this, format, result);
}
STDMETHODIMP XDataObject::SetData(FORMATETC* format, STGMEDIUM* medium, BOOL release) {
    return impl__SetData_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__PEAUtagSTGMEDIUM__H_Z(this, format, medium, release);
}
STDMETHODIMP XDataObject::EnumFormatEtc(DWORD direction, IEnumFORMATETC** result) {
    return impl__EnumFormatEtc_XDataObject_COleServerDoc__UEAAJKPEAPEAUIEnumFORMATETC___Z(this, direction, reinterpret_cast<void**>(result));
}
STDMETHODIMP XDataObject::DAdvise(FORMATETC* format, DWORD flags, IAdviseSink* sink, DWORD* connection) {
    return impl__DAdvise_XDataObject_COleServerDoc__UEAAJPEAUtagFORMATETC__KPEAUIAdviseSink__PEAK_Z(this, format, flags, sink, connection);
}
STDMETHODIMP XDataObject::DUnadvise(DWORD connection) {
    return impl__DUnadvise_XDataObject_COleServerDoc__UEAAJK_Z(this, connection);
}
STDMETHODIMP XDataObject::EnumDAdvise(IEnumSTATDATA** result) {
    return impl__EnumDAdvise_XDataObject_COleServerDoc__UEAAJPEAPEAUIEnumSTATDATA___Z(this, reinterpret_cast<void**>(result));
}
}
