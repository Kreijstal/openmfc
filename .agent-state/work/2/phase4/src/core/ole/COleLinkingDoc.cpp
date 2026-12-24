// COleLinkingDoc: a document whose items can be the source of links. A registered
// document is found by its file moniker in the running object table, and its items
// by their names through IOleItemContainer.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/CCmdTargetVirtualsSupport.h"
#include "detail/OleStorage.h"

#include <string>
#include <utility>

// ---- exports of other files that are called here ----
extern "C" int MS_ABI impl__AfxOleGetUserCtrl__YAHXZ();
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int userControl);
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long sc);
extern "C" IUnknown* MS_ABI impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget* target, const void* iid);
extern "C" unsigned long MS_ABI impl__InternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* target);
extern "C" void MS_ABI impl__ExternalDisconnect_CCmdTarget__QEAAXXZ(CCmdTarget* target);
extern "C" void MS_ABI impl__SendInitialUpdate_CDocument__QEAAXXZ(CDocument* document);
extern "C" void MS_ABI impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(const COleClientItem* item, wchar_t* name);
extern "C" long MS_ABI impl__Process_COleException__SAJPEBVCException___Z(const CException* error);

// ---- defined further down ----
extern "C" void MS_ABI impl__LockExternal_COleLinkingDoc__IEAAXHH_Z(COleLinkingDoc* document, int lock, int removeRefs);
extern "C" void MS_ABI impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(COleLinkingDoc* document, int visible, int removeRefs);
extern "C" int MS_ABI impl__Register_COleLinkingDoc__QEAAHPEAVCOleObjectFactory__PEB_W_Z(
    COleLinkingDoc* document, COleObjectFactory* factory, const wchar_t* path);
extern "C" long MS_ABI impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(COleLinkingDoc* document, long sc);

using openmfc::detail::CmdTargetModuleScope;
using openmfc::detail::storage::Owner;

namespace {
constexpr UINT kFailedToRegister = 0xF185;   // AFX_IDP_FAILED_TO_NOTIFY
constexpr wchar_t kDelimiters[] = L"\\/:![";   // between the names of items in a display name

Owner<IRunningObjectTable> RunningObjects() {
    IRunningObjectTable* table = nullptr;
    ::GetRunningObjectTable(0, &table);
    return Owner<IRunningObjectTable>(table);
}

COleLinkingDoc* FileOwner(void* part) {
    return reinterpret_cast<COleLinkingDoc*>(static_cast<BYTE*>(part) - offsetof(COleLinkingDoc, m_xPersistFile));
}
COleLinkingDoc* ContainerOwner(void* part) {
    return reinterpret_cast<COleLinkingDoc*>(static_cast<BYTE*>(part) - offsetof(COleLinkingDoc, m_xOleItemContainer));
}

// Runs a call from another program in the state of the document's module. The
// document stays alive while it works.
class DocumentCall {
public:
    explicit DocumentCall(COleLinkingDoc* document) : state_(document->m_pModuleState), document_(document) {
        ::InterlockedIncrement(&document->m_dwRef);
    }
    ~DocumentCall() { impl__InternalRelease_CCmdTarget__QEAAKXZ(document_); }
    DocumentCall(const DocumentCall&) = delete;
    DocumentCall& operator=(const DocumentCall&) = delete;

private:
    CmdTargetModuleScope state_;
    COleLinkingDoc* document_;
};

HRESULT ProcessAndDelete(CException* error) {
    const HRESULT result = impl__Process_COleException__SAJPEBVCException___Z(error);
    if (error) error->Delete();
    return result;
}

// Loads or saves without message boxes. The error that the document would have
// shown becomes the result.
template<class Work>
HRESULT WithoutMessages(COleLinkingDoc* document, Work work) {
    ++document->m_bDeferErrors;
    BOOL done = FALSE;
    HRESULT result = S_OK;
    try {
        done = work();
    } catch (CException* error) {
        if (error) error->Delete();
        result = E_FAIL;
    }
    result = impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(document, result);
    return done ? S_OK : FAILED(result) ? result : E_FAIL;
}

template<class Call> HRESULT ItemCall(Call call) {
    try {
        return call();
    } catch (CException* error) {
        return ProcessAndDelete(error);
    }
}
} // namespace

//=============================================================================
// Construction
//=============================================================================
COleLinkingDoc::COleLinkingDoc() = default;

COleLinkingDoc::~COleLinkingDoc() {
    // Nothing may refer to the document any more, neither the running object table
    // nor another program.
    ::InterlockedIncrement(&m_dwRef);
    Revoke();
    if (std::exchange(m_bVisibleLock, FALSE)) impl__LockExternal_COleLinkingDoc__IEAAXHH_Z(this, FALSE, TRUE);
    impl__ExternalDisconnect_CCmdTarget__QEAAXXZ(this);
    if (m_pLastException) m_pLastException->Delete();
}

//=============================================================================
// The running object table
//=============================================================================
// Symbol: ?Register@COleLinkingDoc@@QEAAHPEAVCOleObjectFactory@@PEB_W@Z
extern "C" int MS_ABI impl__Register_COleLinkingDoc__QEAAHPEAVCOleObjectFactory__PEB_W_Z(
        COleLinkingDoc* pThis, COleObjectFactory* pFactory, const wchar_t* lpszPathName) {
    if (!pThis) return FALSE;
    pThis->Revoke();   // links by the old name would find the document for ever
    pThis->m_pFactory = pFactory;
    return !lpszPathName || pThis->Announce(lpszPathName);
}

// Fails if another document of that name is running.
BOOL COleLinkingDoc::Announce(const wchar_t* path) {
    const auto table = RunningObjects();
    if (!table || FAILED(::CreateFileMoniker(path, &m_lpMonikerROT))) return FALSE;
    m_strMoniker = path;
    IUnknown* identity = impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(this, &IID_IUnknown);
    // The registration alone does not keep the document open.
    if (table->IsRunning(m_lpMonikerROT) == S_OK || table->Register(0, identity, m_lpMonikerROT, &m_dwRegister) != S_OK) {
        Revoke();
        return FALSE;
    }
    return TRUE;
}

void COleLinkingDoc::Revoke() {
    if (const DWORD registration = std::exchange(m_dwRegister, 0UL))
        if (const auto table = RunningObjects()) table->Revoke(registration);
    if (IMoniker* moniker = std::exchange(m_lpMonikerROT, nullptr)) moniker->Release();
    m_strMoniker.Empty();
}

// The document has a server if a factory was connected with its template.
BOOL COleLinkingDoc::RegisterIfServerAttached(const wchar_t* lpszPathName, BOOL bMessage) {
    Revoke();
    auto* factory = m_pDocTemplate ? static_cast<COleObjectFactory*>(m_pDocTemplate->m_pAttachedFactory) : nullptr;
    if (!factory || impl__Register_COleLinkingDoc__QEAAHPEAVCOleObjectFactory__PEB_W_Z(this, factory, lpszPathName))
        return TRUE;
    if (bMessage) ReportSaveLoadException(lpszPathName, nullptr, FALSE, kFailedToRegister);
    return FALSE;
}

IMoniker* COleLinkingDoc::GetMoniker(OLEGETMONIKER nAssign) {
    if (m_strMoniker.IsEmpty()) return COleDocument::GetMoniker(nAssign);
    IMoniker* moniker = nullptr;
    ::CreateFileMoniker(m_strMoniker, &moniker);
    return moniker;
}

//=============================================================================
// Locks: a visible document stays open without a container
//=============================================================================
// Symbol: ?LockExternal@COleLinkingDoc@@IEAAXHH@Z
extern "C" void MS_ABI impl__LockExternal_COleLinkingDoc__IEAAXHH_Z(
        COleLinkingDoc* pThis, int bLock, int bRemoveRefs) {
    if (!pThis) return;
    ::CoLockObjectExternal(impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(pThis, &IID_IUnknown), bLock, bRemoveRefs);
    // An earlier end of all locks may have made the registration useless.
    if (bLock && !pThis->m_strPathName.IsEmpty()) pThis->RegisterIfServerAttached(pThis->m_strPathName, FALSE);
}

// Symbol: ?UpdateVisibleLock@COleLinkingDoc@@IEAAXHH@Z
extern "C" void MS_ABI impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(
        COleLinkingDoc* pThis, int bVisible, int bRemoveRefs) {
    if (!pThis || !bVisible == !pThis->m_bVisibleLock) return;
    pThis->m_bVisibleLock = bVisible;
    impl__LockExternal_COleLinkingDoc__IEAAXHH_Z(pThis, bVisible, bRemoveRefs);
}

// Symbol: ?OnShowViews@COleLinkingDoc@@MEAAXH@Z
extern "C" void MS_ABI impl__OnShowViews_COleLinkingDoc__MEAAXH_Z(COleLinkingDoc* pThis, int bVisible) {
    // The lock ends when the document closes, not when its windows disappear.
    if (bVisible) impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(pThis, TRUE, FALSE);
}

//=============================================================================
// Opening, saving and closing
//=============================================================================
// Symbol: ?OnNewDocument@COleLinkingDoc@@UEAAHXZ
extern "C" int MS_ABI impl__OnNewDocument_COleLinkingDoc__UEAAHXZ(COleLinkingDoc* pThis) {
    if (!pThis) return FALSE;
    pThis->RegisterIfServerAttached(nullptr, TRUE);
    if (!pThis->COleDocument::OnNewDocument()) return FALSE;
    impl__AfxOleSetUserCtrl__YAXH_Z(TRUE);
    return TRUE;
}

// Symbol: ?OnOpenDocument@COleLinkingDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnOpenDocument_COleLinkingDoc__UEAAHPEB_W_Z(
        COleLinkingDoc* pThis, const wchar_t* lpszPathName) {
    if (!pThis) return FALSE;
    // Another copy of a running document is opened all the same, without links to it.
    pThis->RegisterIfServerAttached(lpszPathName, FALSE);
    BOOL opened = FALSE;
    try {
        opened = pThis->COleDocument::OnOpenDocument(lpszPathName);
    } catch (...) {
        pThis->Revoke();
        throw;
    }
    if (opened) impl__AfxOleSetUserCtrl__YAXH_Z(TRUE);
    else pThis->Revoke();
    return opened;
}

// Symbol: ?OnSaveDocument@COleLinkingDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_COleLinkingDoc__UEAAHPEB_W_Z(
        COleLinkingDoc* pThis, const wchar_t* lpszPathName) {
    if (!pThis) return FALSE;
    const BOOL remember = pThis->m_bRemember;
    if (!pThis->COleDocument::OnSaveDocument(lpszPathName)) return FALSE;
    if (remember && lpszPathName && pThis->m_strMoniker != lpszPathName)
        pThis->RegisterIfServerAttached(lpszPathName, TRUE);
    return TRUE;
}

// Symbol: ?OnCloseDocument@COleLinkingDoc@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ(COleLinkingDoc* pThis) {
    if (!pThis) return;
    // The end of the locks must not delete the document yet.
    ::InterlockedIncrement(&pThis->m_dwRef);
    const BOOL autoDelete = std::exchange(pThis->m_bAutoDelete, FALSE);
    pThis->Revoke();
    impl__UpdateVisibleLock_COleLinkingDoc__IEAAXHH_Z(pThis, FALSE, TRUE);
    pThis->COleDocument::OnCloseDocument();
    ::InterlockedDecrement(&pThis->m_dwRef);
    pThis->m_bAutoDelete = autoDelete;
    if (autoDelete) delete pThis;
}

// Symbol: ?SaveToStorage@COleLinkingDoc@@MEAAXPEAVCObject@@@Z
extern "C" void MS_ABI impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z(
        COleLinkingDoc* pThis, CObject* pObject) {
    if (!pThis) return;
    // The class tells which program opens the file.
    if (pThis->m_pFactory && pThis->m_lpRootStg) {
        const HRESULT result = ::WriteClassStg(pThis->m_lpRootStg, pThis->m_pFactory->GetClassID());
        if (FAILED(result)) impl__AfxThrowOleException__YAXJ_Z(result);
    }
    pThis->COleDocument::SaveToStorage(pObject);
}

//=============================================================================
// Errors while another program waits
//=============================================================================
// Symbol: ?EndDeferErrors@COleLinkingDoc@@QEAAJJ@Z
extern "C" long MS_ABI impl__EndDeferErrors_COleLinkingDoc__QEAAJJ_Z(COleLinkingDoc* pThis, long sc) {
    if (!pThis) return sc;
    --pThis->m_bDeferErrors;
    CException* error = std::exchange(pThis->m_pLastException, nullptr);
    if (!error) return sc;
    const HRESULT result = ProcessAndDelete(error);
    return sc == S_OK ? result : sc;
}

// Symbol: ?ReportSaveLoadException@COleLinkingDoc@@UEAAXPEB_WPEAVCException@@HI@Z
extern "C" void MS_ABI impl__ReportSaveLoadException_COleLinkingDoc__UEAAXPEB_WPEAVCException__HI_Z(
        COleLinkingDoc* pThis, const wchar_t* lpszPathName, CException* e,
        int bSaving, unsigned int nIDPDefault) {
    if (!pThis) return;
    if (pThis->m_bDeferErrors <= 0) {
        pThis->COleDocument::ReportSaveLoadException(lpszPathName, e, bSaving, nIDPDefault);
        return;
    }
    if (!e) return;
    // The caller deletes the exception, so the code is kept in another one.
    auto* kept = new COleException;
    kept->m_sc = impl__Process_COleException__SAJPEBVCException___Z(e);
    if (CException* previous = std::exchange(pThis->m_pLastException, kept)) previous->Delete();
}

//=============================================================================
// IPersistFile
//=============================================================================
// Symbol: ?GetClassID@XPersistFile@COleLinkingDoc@@UEAAJPEAU_GUID@@@Z
extern "C" long MS_ABI impl__GetClassID_XPersistFile_COleLinkingDoc__UEAAJPEAU_GUID___Z(
        void* pThisItf, GUID* lpClassID) {
    if (!lpClassID) return E_POINTER;
    COleLinkingDoc* document = FileOwner(pThisItf);
    const CmdTargetModuleScope state(document->m_pModuleState);
    *lpClassID = document->m_pFactory ? document->m_pFactory->GetClassID() : CLSID_NULL;
    return document->m_pFactory ? S_OK : E_FAIL;
}

// Symbol: ?IsDirty@XPersistFile@COleLinkingDoc@@UEAAJXZ
extern "C" long MS_ABI impl__IsDirty_XPersistFile_COleLinkingDoc__UEAAJXZ(void* pThisItf) {
    COleLinkingDoc* document = FileOwner(pThisItf);
    const DocumentCall call(document);
    return document->IsModified() ? S_OK : S_FALSE;
}

// Symbol: ?Load@XPersistFile@COleLinkingDoc@@UEAAJPEB_WK@Z
extern "C" long MS_ABI impl__Load_XPersistFile_COleLinkingDoc__UEAAJPEB_WK_Z(
        void* pThisItf, const wchar_t* lpszFileName, unsigned long dwMode) {
    (void)dwMode;
    COleLinkingDoc* document = FileOwner(pThisItf);
    const DocumentCall call(document);
    // The user has not opened this document.
    const BOOL userControl = impl__AfxOleGetUserCtrl__YAHXZ();
    const CString path(lpszFileName);
    const HRESULT result = WithoutMessages(document, [&] {
        if (!document->OnOpenDocument(path)) return FALSE;
        impl__SendInitialUpdate_CDocument__QEAAXXZ(document);
        document->SetPathName(path, FALSE);
        return TRUE;
    });
    impl__AfxOleSetUserCtrl__YAXH_Z(userControl);
    return FAILED(result) ? E_FAIL : result;
}

// Symbol: ?Save@XPersistFile@COleLinkingDoc@@UEAAJPEB_WH@Z
extern "C" long MS_ABI impl__Save_XPersistFile_COleLinkingDoc__UEAAJPEB_WH_Z(
        void* pThisItf, const wchar_t* lpszFileName, int fRemember) {
    COleLinkingDoc* document = FileOwner(pThisItf);
    const DocumentCall call(document);
    return WithoutMessages(document, [&] {
        document->m_bRemember = fRemember;
        const BOOL saved = document->OnSaveDocument(lpszFileName);
        document->m_bRemember = TRUE;
        return saved;
    });
}

// Symbol: ?SaveCompleted@XPersistFile@COleLinkingDoc@@UEAAJPEB_W@Z
extern "C" long MS_ABI impl__SaveCompleted_XPersistFile_COleLinkingDoc__UEAAJPEB_W_Z(
        void* pThisItf, const wchar_t* lpszFileName) {
    COleLinkingDoc* document = FileOwner(pThisItf);
    const DocumentCall call(document);
    try {
        if (lpszFileName) document->SetPathName(lpszFileName, FALSE);
    } catch (CException* error) {
        return ProcessAndDelete(error);
    }
    return S_OK;
}

// Symbol: ?GetCurFile@XPersistFile@COleLinkingDoc@@UEAAJPEAPEA_W@Z
extern "C" long MS_ABI impl__GetCurFile_XPersistFile_COleLinkingDoc__UEAAJPEAPEA_W_Z(
        void* pThisItf, wchar_t** ppszFileName) {
    if (!ppszFileName) return E_POINTER;
    COleLinkingDoc* document = FileOwner(pThisItf);
    const DocumentCall call(document);
    const CString& name = document->m_strPathName.IsEmpty() ? document->m_strTitle : document->m_strPathName;
    const size_t size = (name.GetLength() + size_t{1}) * sizeof(wchar_t);
    *ppszFileName = static_cast<wchar_t*>(::CoTaskMemAlloc(size));
    if (!*ppszFileName) return E_OUTOFMEMORY;
    std::memcpy(*ppszFileName, name.GetString(), size);
    return S_OK;
}

//=============================================================================
// Items
//=============================================================================
// Symbol: ?GetContainer@COleLinkingDoc@@UEAAPEAUIOleItemContainer@@XZ
extern "C" IOleItemContainer* MS_ABI impl__GetContainer_COleLinkingDoc__UEAAPEAUIOleItemContainer__XZ(
        COleLinkingDoc* pThis) {
    if (!pThis) return nullptr;
    pThis->m_xOleItemContainer.AddRef();
    return &pThis->m_xOleItemContainer;
}
IOleItemContainer* COleLinkingDoc::GetContainer() {
    return impl__GetContainer_COleLinkingDoc__UEAAPEAUIOleItemContainer__XZ(this);
}

// Symbol: ?OnFindEmbeddedItem@COleLinkingDoc@@MEAAPEAVCOleClientItem@@PEB_W@Z
extern "C" COleClientItem* MS_ABI impl__OnFindEmbeddedItem_COleLinkingDoc__MEAAPEAVCOleClientItem__PEB_W_Z(
    COleLinkingDoc* document, const wchar_t* name) {
    if (!document || !name) return nullptr;
    POSITION position = document->GetStartPosition();
    while (COleClientItem* item = document->GetNextClientItem(position)) {
        wchar_t itemName[256];
        impl__GetItemName_COleClientItem__QEBAXPEA_W_Z(item, itemName);
        if (!std::wcscmp(itemName, name)) return item;
    }
    return nullptr;
}

// Symbol: ?OnGetLinkedItem@COleLinkingDoc@@MEAAPEAVCOleServerItem@@PEB_W@Z
extern "C" COleServerItem* MS_ABI impl__OnGetLinkedItem_COleLinkingDoc__MEAAPEAVCOleServerItem__PEB_W_Z(
        COleLinkingDoc* pThis, const wchar_t* lpszItemName) {
    (void)pThis; (void)lpszItemName;
    return nullptr;   // COleServerDoc has server items
}

//=============================================================================
// IOleItemContainer
//=============================================================================
// Symbol: ?EnumObjects@XOleItemContainer@COleLinkingDoc@@UEAAJKPEAPEAUIEnumUnknown@@@Z
extern "C" long MS_ABI impl__EnumObjects_XOleItemContainer_COleLinkingDoc__UEAAJKPEAPEAUIEnumUnknown___Z(
        void* pThisItf, unsigned long grfFlags, IEnumUnknown** ppenumUnknown) {
    (void)pThisItf; (void)grfFlags;
    if (!ppenumUnknown) return E_POINTER;
    *ppenumUnknown = nullptr;
    return E_NOTIMPL;
}

// Symbol: ?LockContainer@XOleItemContainer@COleLinkingDoc@@UEAAJH@Z
extern "C" long MS_ABI impl__LockContainer_XOleItemContainer_COleLinkingDoc__UEAAJH_Z(
        void* pThisItf, int fLock) {
    COleLinkingDoc* document = ContainerOwner(pThisItf);
    const DocumentCall call(document);
    return ItemCall([&] {
        impl__LockExternal_COleLinkingDoc__IEAAXHH_Z(document, fLock, TRUE);
        return S_OK;
    });
}

// Symbol: ?GetObjectW@XOleItemContainer@COleLinkingDoc@@UEAAJPEA_WKPEAUIBindCtx@@AEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__GetObjectW_XOleItemContainer_COleLinkingDoc__UEAAJPEA_WKPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(
        void* pThisItf, wchar_t* lpszItem, unsigned long dwSpeedNeeded, IBindCtx* pbc,
        const GUID& riid, void** ppvObject) {
    (void)pbc;
    if (!ppvObject) return E_POINTER;
    *ppvObject = nullptr;
    COleLinkingDoc* document = ContainerOwner(pThisItf);
    const DocumentCall call(document);
    return ItemCall([&]() -> HRESULT {
        if (COleClientItem* item = document->OnFindEmbeddedItem(lpszItem)) {
            if (!item->m_lpObject) return MK_E_NOOBJECT;
            // Only a caller with enough time gets an object that has to be started.
            if (!::OleIsRunning(item->m_lpObject)) {
                if (dwSpeedNeeded != BINDSPEED_INDEFINITE) return MK_E_EXCEEDEDDEADLINE;
                const HRESULT result = ::OleRun(item->m_lpObject);
                if (FAILED(result)) return result;
            }
            return item->m_lpObject->QueryInterface(riid, ppvObject);
        }
        COleServerItem* item = document->OnGetLinkedItem(lpszItem);
        return item ? static_cast<HRESULT>(impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(item, &riid, ppvObject))
                    : MK_E_NOOBJECT;
    });
}

// Symbol: ?IsRunning@XOleItemContainer@COleLinkingDoc@@UEAAJPEA_W@Z
extern "C" long MS_ABI impl__IsRunning_XOleItemContainer_COleLinkingDoc__UEAAJPEA_W_Z(
        void* pThisItf, wchar_t* lpszItem) {
    COleLinkingDoc* document = ContainerOwner(pThisItf);
    const DocumentCall call(document);
    return ItemCall([&]() -> HRESULT {
        if (COleClientItem* item = document->OnFindEmbeddedItem(lpszItem))
            return item->m_lpObject && ::OleIsRunning(item->m_lpObject) ? S_OK : S_FALSE;
        return document->OnGetLinkedItem(lpszItem) ? S_OK : MK_E_NOOBJECT;
    });
}

// Symbol: ?ParseDisplayName@XOleItemContainer@COleLinkingDoc@@UEAAJPEAUIBindCtx@@PEA_WPEAKPEAPEAUIMoniker@@@Z
extern "C" long MS_ABI impl__ParseDisplayName_XOleItemContainer_COleLinkingDoc__UEAAJPEAUIBindCtx__PEA_WPEAKPEAPEAUIMoniker___Z(
        void* pThisItf, IBindCtx* pbc, wchar_t* lpszDisplayName,
        unsigned long* pchEaten, IMoniker** ppmkOut) {
    if (!ppmkOut) return E_POINTER;
    *ppmkOut = nullptr;
    if (!pchEaten) return E_POINTER;
    *pchEaten = 0;
    if (!lpszDisplayName) return MK_E_NOOBJECT;
    const wchar_t* start = lpszDisplayName + std::wcsspn(lpszDisplayName, kDelimiters);
    std::wstring name(start, std::wcscspn(start, kDelimiters));
    *pchEaten = static_cast<ULONG>(start - lpszDisplayName + name.size());
    // The object has to exist, even if that means starting it.
    IUnknown* object = nullptr;
    const HRESULT result = impl__GetObjectW_XOleItemContainer_COleLinkingDoc__UEAAJPEA_WKPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(
        pThisItf, name.data(), BINDSPEED_INDEFINITE, pbc, IID_IUnknown, reinterpret_cast<void**>(&object));
    if (FAILED(result)) return result;
    object->Release();
    return ::CreateItemMoniker(OLESTDDELIM, name.c_str(), ppmkOut);
}

// Symbol: ?GetObjectStorage@XOleItemContainer@COleLinkingDoc@@UEAAJPEA_WPEAUIBindCtx@@AEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__GetObjectStorage_XOleItemContainer_COleLinkingDoc__UEAAJPEA_WPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(
        void* pThisItf, wchar_t* lpszItem, IBindCtx* pbc, const GUID& riid, void** ppvStorage) {
    (void)pbc;
    if (!ppvStorage) return E_POINTER;
    *ppvStorage = nullptr;
    if (riid != IID_IStorage) return E_UNEXPECTED;
    COleLinkingDoc* document = ContainerOwner(pThisItf);
    const DocumentCall call(document);
    return ItemCall([&]() -> HRESULT {
        COleClientItem* item = document->OnFindEmbeddedItem(lpszItem);
        if (!item || !item->m_lpStorage) return MK_E_NOSTORAGE;
        item->m_lpStorage->AddRef();
        *ppvStorage = item->m_lpStorage;
        return S_OK;
    });
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(FileOwner(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(FileOwner(this));
}
ULONG STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(FileOwner(this));
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::GetClassID(CLSID* id) {
    return impl__GetClassID_XPersistFile_COleLinkingDoc__UEAAJPEAU_GUID___Z(this, id);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::IsDirty() {
    return impl__IsDirty_XPersistFile_COleLinkingDoc__UEAAJXZ(this);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::Load(LPCOLESTR filename, DWORD mode) {
    return impl__Load_XPersistFile_COleLinkingDoc__UEAAJPEB_WK_Z(this, filename, mode);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::Save(LPCOLESTR filename, BOOL remember) {
    return impl__Save_XPersistFile_COleLinkingDoc__UEAAJPEB_WH_Z(this, filename, remember);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::SaveCompleted(LPCOLESTR filename) {
    return impl__SaveCompleted_XPersistFile_COleLinkingDoc__UEAAJPEB_W_Z(this, filename);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XPersistFile::GetCurFile(LPOLESTR* filename) {
    return impl__GetCurFile_XPersistFile_COleLinkingDoc__UEAAJPEAPEA_W_Z(this, filename);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::QueryInterface(REFIID iid, void** result) {
    return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(ContainerOwner(this), &iid, result);
}
ULONG STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::AddRef() {
    return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(ContainerOwner(this));
}
ULONG STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::Release() {
    return impl__ExternalRelease_CCmdTarget__QEAAKXZ(ContainerOwner(this));
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::GetObjectW(LPOLESTR name, DWORD speed, IBindCtx* context, REFIID iid, void** result) {
    return impl__GetObjectW_XOleItemContainer_COleLinkingDoc__UEAAJPEA_WKPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(this, name, speed, context, iid, result);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::EnumObjects(DWORD flags, IEnumUnknown** entries) {
    return impl__EnumObjects_XOleItemContainer_COleLinkingDoc__UEAAJKPEAPEAUIEnumUnknown___Z(this, flags, entries);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::LockContainer(BOOL lock) {
    return impl__LockContainer_XOleItemContainer_COleLinkingDoc__UEAAJH_Z(this, lock);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::IsRunning(LPOLESTR name) {
    return impl__IsRunning_XOleItemContainer_COleLinkingDoc__UEAAJPEA_W_Z(this, name);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::ParseDisplayName(IBindCtx* context, LPOLESTR name, ULONG* eaten, IMoniker** moniker) {
    return impl__ParseDisplayName_XOleItemContainer_COleLinkingDoc__UEAAJPEAUIBindCtx__PEA_WPEAKPEAPEAUIMoniker___Z(this, context, name, eaten, moniker);
}

HRESULT STDMETHODCALLTYPE COleLinkingDoc::XOleItemContainer::GetObjectStorage(LPOLESTR name, IBindCtx* context, REFIID iid, void** result) {
    return impl__GetObjectStorage_XOleItemContainer_COleLinkingDoc__UEAAJPEA_WPEAUIBindCtx__AEBU_GUID__PEAPEAX_Z(this, name, context, iid, result);
}

// Route internal virtual calls through the same implementations as SDK imports.
void COleLinkingDoc::OnCloseDocument() {
    impl__OnCloseDocument_COleLinkingDoc__UEAAXXZ(this);
}
void COleLinkingDoc::OnShowViews(BOOL visible) {
    impl__OnShowViews_COleLinkingDoc__MEAAXH_Z(this, visible);
}
BOOL COleLinkingDoc::OnNewDocument() {
    return impl__OnNewDocument_COleLinkingDoc__UEAAHXZ(this);
}
BOOL COleLinkingDoc::OnOpenDocument(LPCWSTR path) {
    return impl__OnOpenDocument_COleLinkingDoc__UEAAHPEB_W_Z(this, path);
}
BOOL COleLinkingDoc::OnSaveDocument(LPCWSTR path) {
    return impl__OnSaveDocument_COleLinkingDoc__UEAAHPEB_W_Z(this, path);
}
COleServerItem* COleLinkingDoc::OnGetLinkedItem(LPCWSTR name) {
    return impl__OnGetLinkedItem_COleLinkingDoc__MEAAPEAVCOleServerItem__PEB_W_Z(this, name);
}
COleClientItem* COleLinkingDoc::OnFindEmbeddedItem(LPCWSTR name) {
    return impl__OnFindEmbeddedItem_COleLinkingDoc__MEAAPEAVCOleClientItem__PEB_W_Z(this, name);
}
void COleLinkingDoc::SaveToStorage(CObject* object) {
    impl__SaveToStorage_COleLinkingDoc__MEAAXPEAVCObject___Z(this, object);
}
void COleLinkingDoc::ReportSaveLoadException(LPCWSTR path, CException* error, BOOL saving, UINT prompt) {
    impl__ReportSaveLoadException_COleLinkingDoc__UEAAXPEB_WPEAVCException__HI_Z(this, path, error, saving, prompt);
}
