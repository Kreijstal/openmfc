// COleDocument: a document that contains OLE items. Its contents are either a flat
// file or a storage with a stream for the document and a storage for each item.

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OlePrintDevice.h"
#include "detail/OleStorage.h"
#include "detail/RegcoreSupport.h"

#include <mapi.h>
#include <string>
#include <utility>

// ---- exports of other files that are called here ----
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();
extern "C" int MS_ABI impl__AfxComparePath__YAHPEB_W0_Z(const wchar_t* first, const wchar_t* second);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT id, UINT type, UINT help);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long sc);
extern "C" void MS_ABI impl__AfxOleSetEditMenu__YAXPEAVCOleClientItem__PEAVCMenu__IIII_Z(
    void* item, void* menu, UINT position, UINT firstVerb, UINT lastVerb, UINT convert);
extern "C" AFX_MODULE_STATE* MS_ABI impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
extern "C" int MS_ABI impl__CanPaste_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__CanPasteLink_COleClientItem__SAHXZ();
extern "C" int MS_ABI impl__IsFrameWnd_CWnd__UEBAHXZ(const CWnd* window);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* window);
extern "C" ULONG MS_ABI impl__InternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* target);
extern "C" void* MS_ABI impl__GetRoutingView__CCmdTarget__KAPEAVCView__XZ();
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* target);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* target);
extern "C" int MS_ABI impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    CDocument* document, unsigned int id, int code, void* extra, AFX_CMDHANDLERINFO* info);
extern "C" int MS_ABI impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(
    COleClientItem* item, const tagDVTARGETDEVICE* device);
extern "C" void MS_ABI impl__OnIdle_CDocument__UEAAXXZ(CDocument* document);

using openmfc::detail::storage::Owner;
using openmfc::detail::storage::TargetDevice;

namespace {
constexpr wchar_t kContents[] = L"Contents";   // the stream for the document's own data
constexpr UINT kFailedToOpen = 0xF101;         // AFX_IDP_FAILED_TO_OPEN_DOC
constexpr UINT kFailedToSave = 0xF102;         // AFX_IDP_FAILED_TO_SAVE_DOC
constexpr UINT kFailedMapiLoad = 0xF190;       // AFX_IDP_FAILED_MAPI_LOAD
constexpr UINT kInvalidMapiDll = 0xF191;       // AFX_IDP_INVALID_MAPI_DLL
constexpr UINT kFailedMapiSend = 0xF192;       // AFX_IDP_FAILED_MAPI_SEND
constexpr UINT kEditConvert = 0xE202;          // ID_OLE_EDIT_CONVERT
constexpr UINT kVerbFirst = 0xE210;            // ID_OLE_VERB_FIRST
constexpr UINT kVerbLast = 0xE21F;             // ID_OLE_VERB_LAST

class WaitCursor {
public:
    explicit WaitCursor(CCmdTarget* target) : target_(target) { impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(target); }
    ~WaitCursor() { impl__EndWaitCursor_CCmdTarget__QEAAXXZ(target_); }
    WaitCursor(const WaitCursor&) = delete;
    WaitCursor& operator=(const WaitCursor&) = delete;

private:
    CCmdTarget* target_;
};

CView* RoutingView() { return static_cast<CView*>(impl__GetRoutingView__CCmdTarget__KAPEAVCView__XZ()); }

// The item that a command of the document's menu refers to.
COleClientItem* SelectedItem(COleDocument* document) { return document->GetPrimarySelectedItem(RoutingView()); }

void ReleaseRoot(COleDocument* document) {
    if (IStorage* root = std::exchange(document->m_lpRootStg, nullptr)) root->Release();
}

// ---- storages ----
Owner<IStorage> CreateRoot(const wchar_t* path) {
    IStorage* storage = nullptr;
    const HRESULT result = ::StgCreateDocfile(
        path, STGM_CREATE | STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_DENY_WRITE, 0, &storage);
    if (result != S_OK) impl__AfxThrowOleException__YAXJ_Z(result);
    return Owner<IStorage>(storage);
}

// A file that cannot be opened for writing can still be read.
Owner<IStorage> OpenRoot(const wchar_t* path) {
    IStorage* storage = nullptr;
    HRESULT result = ::StgOpenStorage(
        path, nullptr, STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_DENY_WRITE, nullptr, 0, &storage);
    if (result != S_OK) result = ::StgOpenStorage(path, nullptr, STGM_READ | STGM_TRANSACTED, nullptr, 0, &storage);
    if (result != S_OK) impl__AfxThrowOleException__YAXJ_Z(result);
    return Owner<IStorage>(storage);
}

// Creating a compound file destroys a file of that name at once. A copy of it is
// kept until the new contents are complete.
class ReplacedFile {
public:
    explicit ReplacedFile(const wchar_t* path) : path_(path) {
        const DWORD attributes = ::GetFileAttributesW(path);
        if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) return;
        const size_t name = path_.find_last_of(L"\\/:");
        wchar_t common[MAX_PATH], copy[MAX_PATH];
        if (!::GetTempFileNameW(name == std::wstring::npos ? L"." : path_.substr(0, name + 1).c_str(), L"mfc", 0, copy) &&
            (!::GetTempPathW(MAX_PATH, common) || !::GetTempFileNameW(common, L"mfc", 0, copy))) return;
        copy_ = copy;
        if (!::CopyFileW(path, copy, FALSE)) Discard();
    }
    ~ReplacedFile() { Discard(); }
    ReplacedFile(const ReplacedFile&) = delete;
    ReplacedFile& operator=(const ReplacedFile&) = delete;

    void Restore() {
        if (copy_.empty()) return;
        // If even this fails, the user can still find the copy.
        if (::CopyFileW(copy_.c_str(), path_.c_str(), FALSE)) Discard();
        else copy_.clear();
    }

private:
    void Discard() {
        if (copy_.empty()) return;
        ::SetFileAttributesW(copy_.c_str(), FILE_ATTRIBUTE_NORMAL);
        ::DeleteFileW(copy_.c_str());
        copy_.clear();
    }

    std::wstring path_, copy_;
};

// The new file of "Save As". It is the root storage of the document while the
// document writes to it. Without Complete everything is as it was before.
class SaveTarget {
public:
    SaveTarget(COleDocument* document, const wchar_t* path)
        : document_(document), replaced_(path), storage_(CreateRoot(path)),
          previous_(std::exchange(document->m_lpRootStg, storage_.get())) {}
    ~SaveTarget() {
        if (!document_) return;
        Return();
        replaced_.Restore();
    }
    SaveTarget(const SaveTarget&) = delete;
    SaveTarget& operator=(const SaveTarget&) = delete;

    void Complete(bool adopt) {
        if (adopt) {
            storage_.release();   // belongs to the document now
            if (previous_) previous_->Release();
        } else {
            Return();
        }
        document_ = nullptr;
    }

private:
    void Return() {
        document_->m_lpRootStg = previous_;
        storage_.reset();
    }

    COleDocument* document_;
    ReplacedFile replaced_;
    Owner<IStorage> storage_;
    IStorage* previous_;
};

[[noreturn]] void ThrowFileError(const CFileException& error) {
    // Without a storage there is no cause, but the user must not read "no error".
    AfxThrowFileException(error.m_cause ? error.m_cause : CFileException::genericException, error.m_lOsError, error.m_strFileName);
}

// Runs work with an archive on the stream. Whatever it throws, the stream loses
// the changes.
template<class Work>
void WithArchive(COleDocument* document, COleStreamFile& file, UINT mode, Work work) {
    CArchive archive(&file, mode | CArchive::bNoFlushOnDelete);
    archive.m_pDocument = document;
    archive.m_bForceFlat = FALSE;
    try {
        work(archive);
        archive.Close();
        file.Close();
    } catch (...) {
        file.Abort();
        archive.Abort();
        throw;
    }
}

void OpenContents(COleDocument* document, COleStreamFile& file) {
    CFileException error;
    constexpr DWORD mode = CFile::modeRead | CFile::shareExclusive;
    if (file.OpenStream(document->m_lpRootStg, kContents, mode, &error)) return;
    // A storage that is new to the document has no contents yet. After any other
    // error a new stream would replace contents that only could not be read.
    if (error.m_cause != CFileException::fileNotFound ||
        !file.CreateStream(document->m_lpRootStg, kContents, mode | CFile::modeCreate, &error)) ThrowFileError(error);
}

HRESULT CopyBytes(IStream* source, ILockBytes* target, ULONGLONG size) {
    std::vector<BYTE> buffer(0x10000);
    ULARGE_INTEGER position{};
    while (position.QuadPart < size) {
        const ULONG part = static_cast<ULONG>((std::min)(size - position.QuadPart, ULONGLONG{buffer.size()}));
        ULONG read = 0, written = 0;
        HRESULT result = source->Read(buffer.data(), part, &read);
        if (SUCCEEDED(result) && !read) result = E_FAIL;
        if (SUCCEEDED(result)) result = target->WriteAt(position, buffer.data(), read, &written);
        if (FAILED(result)) return result;
        position.QuadPart += read;
    }
    return S_OK;
}

// ---- items ----
enum : DWORD { kLinkItem = 1, kStaticItem = 3 };   // OT_LINK, OT_STATIC
DWORD ItemType(const COleClientItem* item) { return item->m_retailTail.m_nItemType; }
CView* ItemView(const COleClientItem* item) { return item->m_retailTail.m_pView; }

// ---- views and frames ----
CFrameWnd* FrameOf(const CWnd* window) { return window ? impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(window) : nullptr; }

bool HasVisibleFrame(COleDocument* document) {
    POSITION position = document->GetFirstViewPosition();
    while (position) {
        const CFrameWnd* frame = FrameOf(document->GetNextView(position));
        if (frame && ::IsWindowVisible(frame->m_hWnd)) return true;
    }
    return false;
}

// ---- mail ----
// The document as a file to be sent: the document's own file, or a temporary copy
// if there are changes that the file does not have.
class MailedFile {
public:
    explicit MailedFile(COleDocument* document) : path_(document->m_strPathName) {
        // Another program cannot open a file that is the document's root storage.
        if (!path_.empty() && !document->IsModified() && !document->m_lpRootStg) return;
        wchar_t folder[MAX_PATH], name[MAX_PATH];
        path_.clear();
        if (!::GetTempPathW(MAX_PATH, folder) || !::GetTempFileNameW(folder, L"afx", 0, name)) return;
        copy_ = name;
        const BOOL modified = document->IsModified();
        const BOOL saved = document->DoSave(name, FALSE);
        document->SetModifiedFlag(modified);
        if (saved) path_ = copy_;
    }
    ~MailedFile() { if (!copy_.empty()) ::DeleteFileW(copy_.c_str()); }
    MailedFile(const MailedFile&) = delete;
    MailedFile& operator=(const MailedFile&) = delete;

    const std::wstring& Path() const { return path_; }

private:
    std::wstring path_, copy_;
};

} // namespace

extern "C" void* MS_ABI impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
    const COleDocument* document, void** position, CRuntimeClass* kind);
extern "C" void MS_ABI impl__OnUpdateObjectVerbPopup_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument* document, CCmdUI* ui);
extern "C" void MS_ABI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(
    COleDocument* document, int success, IStorage* storage);

//=============================================================================
// Commands
//=============================================================================
// Symbol: ?OnUpdateEditChangeIcon@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditChangeIcon_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument* document, CCmdUI* ui) {
    if (document && ui) ui->Enable(SelectedItem(document) != nullptr);
}
// Symbol: ?OnUpdateEditLinksMenu@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditLinksMenu_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument* document, CCmdUI* ui) {
    if (!document || !ui) return;
    BOOL links = FALSE;
    POSITION position = document->GetStartPosition();
    while (COleClientItem* item = links ? nullptr : document->GetNextClientItem(position))
        links = ItemType(item) == kLinkItem;
    ui->Enable(links);
}
// Symbol: ?OnUpdateObjectVerbMenu@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateObjectVerbMenu_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument* document, CCmdUI* ui) {
    if (!document || !ui) return;
    // Only an item of a menu is replaced by the verbs, not a toolbar button.
    if (ui->m_pMenu && ui->m_pParentMenu) impl__OnUpdateObjectVerbPopup_COleDocument__IEAAXPEAVCCmdUI___Z(document, ui);
    else ui->ContinueRouting();
}
// Symbol: ?OnUpdateObjectVerbPopup@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateObjectVerbPopup_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument* document, CCmdUI* ui) {
    if (!document || !ui || !ui->m_pMenu) return;
    COleClientItem* item = SelectedItem(document);
    impl__AfxOleSetEditMenu__YAXPEAVCOleClientItem__PEAVCMenu__IIII_Z(
        item, ui->m_pMenu, ui->m_nIndex, kVerbFirst, kVerbLast, kEditConvert);
    if (!item || ItemType(item) == kStaticItem) ui->Enable(FALSE);
}
// Symbol: ?OnUpdatePasteLinkMenu@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePasteLinkMenu_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument*, CCmdUI* ui) {
    if (ui) ui->Enable(impl__CanPasteLink_COleClientItem__SAHXZ());
}
// Symbol: ?OnUpdatePasteMenu@COleDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePasteMenu_COleDocument__IEAAXPEAVCCmdUI___Z(COleDocument*, CCmdUI* ui) {
    if (ui) ui->Enable(impl__CanPaste_COleClientItem__SAHXZ());
}

//=============================================================================
// Items
//=============================================================================
// The application must not end while a container uses one of its documents.
COleDocument::COleDocument() { impl__AfxOleLockApp__YAXXZ(); }
COleDocument::~COleDocument() {
    // The rest of the items goes with the document. A server item without automatic
    // deletion belongs to the program.
    while (!m_docItemList.IsEmpty()) {
        auto* item = static_cast<CDocItem*>(m_docItemList.GetHead());
        if (item->m_pDocument == this && !item->IsKindOf(COleServerItem::GetThisClass())) {
            delete item;   // takes itself off the list
            continue;
        }
        m_docItemList.RemoveHead();
        if (item->m_pDocument == this) item->m_pDocument = nullptr;
    }
    ReleaseRoot(this);
    ::CoTaskMemFree(m_ptd);
    impl__AfxOleUnlockApp__YAXXZ();
}
POSITION COleDocument::GetStartPosition() const {
    return reinterpret_cast<POSITION>(m_docItemList.GetHeadPosition().pNode);
}
COleClientItem* COleDocument::GetNextClientItem(POSITION& pos) const {
    return static_cast<COleClientItem*>(static_cast<CDocItem*>(
        impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
            this, &pos, COleClientItem::GetThisClass())));
}
// Commands work on one item only.
COleClientItem* COleDocument::GetPrimarySelectedItem(CView* pView) {
    if (!pView) return nullptr;
    COleClientItem* selected = nullptr;
    POSITION pos = GetStartPosition();
    while (auto* item = GetNextClientItem(pos)) {
        if (!pView->IsSelected(item)) continue;
        if (selected) return nullptr;
        selected = item;
    }
    return selected;
}
int COleDocument::GetItemCount() const {
    return static_cast<int>(m_docItemList.GetCount());
}
void COleDocument::EnableCompoundFile(BOOL bEnable) {
    m_bCompoundFile = bEnable;
}
BOOL COleDocument::HasBlankItems() const {
    POSITION pos = GetStartPosition();
    while (pos) {
        const CDocItem* item = GetNextItem(pos);
        if (item && item->IsBlank()) return TRUE;
    }
    return FALSE;
}
BOOL COleDocument::IsInPlaceActive() const {
    POSITION pos = GetStartPosition();
    while (auto* item = GetNextClientItem(pos))
        if (item->IsInPlaceActive()) return TRUE;
    return FALSE;
}
void COleDocument::OnShowViews(BOOL) {}   // for programs that want to know
COleClientItem* COleDocument::FindClientItem(const wchar_t* lpszItemName) {
    POSITION pos = reinterpret_cast<POSITION>(GetStartPosition());
    if (!lpszItemName || !*lpszItemName) return GetNextClientItem(pos);
    size_t index = ParseLinkedItemIndex(lpszItemName);
    COleClientItem* first = nullptr;
    size_t count = 0;
    while (auto* item = GetNextClientItem(pos)) {
        if (!first) first = item;
        if (++count == index) return item;
        LPOLEOBJECT object = item->GetObject();
        if (object) {
            LPOLESTR userType = nullptr;
            if (SUCCEEDED(object->GetUserType(USERCLASSTYPE_FULL, &userType)) && userType) {
                bool match = wcscmp(userType, lpszItemName) == 0;
                CoTaskMemFree(userType);
                if (match) return item;
            }
        }
    }
    return count == 1 ? first : nullptr;
}
void COleDocument::OnEditChangeIcon(COleClientItem* pItem) {
    COleClientItem* target = pItem ? pItem : GetPrimarySelectedItem(nullptr);
    if (!target) return;

    COleChangeIconDialog dlg(target);
    if (dlg.DoModal() == IDOK && dlg.DoChangeIcon(target)) {
        target->SetDrawAspect(DVASPECT_ICON);
        SetModifiedFlag(TRUE);
    }
}
void COleDocument::OnEditConvert(COleClientItem* pItem) {
    COleClientItem* target = pItem ? pItem : GetPrimarySelectedItem(nullptr);
    if (!target) return;

    COleConvertDialog dlg(target);
    if (dlg.DoModal() == IDOK && dlg.DoConvert(target)) SetModifiedFlag(TRUE);
}
void COleDocument::OnEditLinks() {
    COleLinksDialog dlg(this);
    if (dlg.DoModal() == IDOK) {
        SetModifiedFlag(TRUE);
    }
}
LPOLEITEMCONTAINER COleDocument::GetItemContainer() {
    return new(std::nothrow) OleItemContainerAdapter(this);
}


// Symbol: ?AddItem@COleDocument@@UEAAXPEAVCDocItem@@@Z
extern "C" void MS_ABI impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z(COleDocument* pThis, CDocItem* pItem) {
    if (!pThis) return;
    if (!pItem) impl__AfxThrowInvalidArgException__YAXXZ();
    pThis->m_docItemList.AddTail(pItem);
    pItem->m_pDocument = pThis;
}

// Symbol: ?RemoveItem@COleDocument@@UEAAXPEAVCDocItem@@@Z
extern "C" void MS_ABI impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z(COleDocument* pThis, CDocItem* pItem) {
    if (!pThis) return;
    const auto pos = pThis->m_docItemList.Find(pItem);
    if (!pItem || !pos.pNode) impl__AfxThrowInvalidArgException__YAXXZ();
    pThis->m_docItemList.RemoveAt(pos);
    pItem->m_pDocument = nullptr;
}

// Symbol: ?GetNextItem@COleDocument@@UEBAPEAVCDocItem@@AEAPEAU__POSITION@@@Z
extern "C" void* MS_ABI impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z(const COleDocument* pThis, void** pPos) {
    if (!pThis || !pPos || !*pPos) return nullptr;
    CObList::POSITION pos;
    pos.pNode = static_cast<decltype(pos.pNode)>(*pPos);
    CObject* item = pThis->m_docItemList.GetNext(pos);
    *pPos = pos.pNode;
    return static_cast<CDocItem*>(item);
}

// Symbol: ?GetNextItemOfKind@COleDocument@@IEBAPEAVCDocItem@@AEAPEAU__POSITION@@PEAUCRuntimeClass@@@Z
extern "C" void* MS_ABI impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(const COleDocument* pThis, void** pPos, CRuntimeClass* pClass) {
    if (!pThis || !pPos) return nullptr;
    while (*pPos) {
        CDocItem* item = pThis->GetNextItem(*pPos);
        if (item && item->IsKindOf(pClass)) return item;
    }
    return nullptr;
}

// Symbol: ?GetNextServerItem@COleDocument@@QEBAPEAVCOleServerItem@@AEAPEAU__POSITION@@@Z
extern "C" void* MS_ABI impl__GetNextServerItem_COleDocument__QEBAPEAVCOleServerItem__AEAPEAU__POSITION___Z(const COleDocument* pThis, void** pPos) {
    return static_cast<COleServerItem*>(static_cast<CDocItem*>(
        impl__GetNextItemOfKind_COleDocument__IEBAPEAVCDocItem__AEAPEAU__POSITION__PEAUCRuntimeClass___Z(
            pThis, pPos, COleServerItem::GetThisClass())));
}

COleServerItem* COleDocument::GetNextServerItem(POSITION& pos) const {
    return static_cast<COleServerItem*>(impl__GetNextServerItem_COleDocument__QEBAPEAVCOleServerItem__AEAPEAU__POSITION___Z(
        this, reinterpret_cast<void**>(&pos)));
}

// Symbol: ?OnEditChangeIcon@COleDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditChangeIcon_COleDocument__IEAAXXZ(COleDocument* pThis) {
    if (pThis) pThis->OnEditChangeIcon(SelectedItem(pThis));
}

// Symbol: ?OnEditConvert@COleDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditConvert_COleDocument__IEAAXXZ(COleDocument* pThis) {
    if (pThis) pThis->OnEditConvert(SelectedItem(pThis));
}

// Symbol: ?ApplyPrintDevice@COleDocument@@QEAAHPEBUtagDVTARGETDEVICE@@@Z
extern "C" int MS_ABI impl__ApplyPrintDevice_COleDocument__QEAAHPEBUtagDVTARGETDEVICE___Z(COleDocument* pThis, const tagDVTARGETDEVICE* ptd) {
    if (!pThis) return FALSE;
    TargetDevice device;
    if (ptd) {
        device.reset(static_cast<DVTARGETDEVICE*>(::CoTaskMemAlloc(ptd->tdSize)));
        if (!device) return FALSE;
        std::memcpy(device.get(), ptd, ptd->tdSize);
    }
    const TargetDevice previous(std::exchange(pThis->m_ptd, device.release()));
    // An object that draws the same on every device may refuse; that is no error.
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position))
        if (item->m_lpObject) impl__SetPrintDevice_COleClientItem__QEAAHPEBUtagDVTARGETDEVICE___Z(item, pThis->m_ptd);
    return TRUE;
}

// Symbol: ?ApplyPrintDevice@COleDocument@@QEAAHPEBUtagPDW@@@Z
extern "C" int MS_ABI impl__ApplyPrintDevice_COleDocument__QEAAHPEBUtagPDW___Z(COleDocument* pThis, const tagPDW* ppd) {
    const TargetDevice device = openmfc::detail::storage::PrintTarget(ppd);
    return impl__ApplyPrintDevice_COleDocument__QEAAHPEBUtagDVTARGETDEVICE___Z(pThis, device.get());
}

// Symbol: ?CommitItems@COleDocument@@QEAAXHPEAUIStorage@@@Z
extern "C" void MS_ABI impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(COleDocument* pThis, int bSuccess, IStorage* pNewStorage) {
    if (!pThis) return;
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position)) {
        if (pNewStorage && item->m_lpNewStorage) {
            pNewStorage->AddRef();
            std::exchange(item->m_lpNewStorage, pNewStorage)->Release();
        }
        item->CommitItem(bSuccess);
    }
}

// Symbol: ?DeleteContents@COleDocument@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_COleDocument__UEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position)) {
        // An item without an object is still being created.
        if (!item->m_lpObject) continue;
        item->Release(OLECLOSE_NOSAVE);
        pThis->RemoveItem(item);
        impl__InternalRelease_CCmdTarget__QEAAKXZ(item);
    }
    pThis->CDocument::DeleteContents();
}
void COleDocument::DeleteContents() {
    impl__DeleteContents_COleDocument__UEAAXXZ(this);
}

// Symbol: ?DoSave@COleDocument@@UEAAHPEB_WH@Z
extern "C" int MS_ABI impl__DoSave_COleDocument__UEAAHPEB_WH_Z(COleDocument* pThis, const wchar_t* lpszPathName, int bReplace) {
    if (!pThis) return FALSE;
    // "Save Copy As" leaves the document at its own file.
    struct Remember {
        COleDocument* document;
        BOOL previous;
        ~Remember() { document->m_bRemember = previous; }
    } remember{pThis, std::exchange(pThis->m_bRemember, bReplace)};
    return pThis->CDocument::DoSave(lpszPathName, bReplace);
}

// Symbol: ?GetContainer@COleDocument@@UEAAPEAUIOleItemContainer@@XZ
extern "C" IOleItemContainer* MS_ABI impl__GetContainer_COleDocument__UEAAPEAUIOleItemContainer__XZ(COleDocument* pThis) {
    (void)pThis;
    return nullptr;   // COleLinkingDoc has one
}
IOleItemContainer* COleDocument::GetContainer() {
    return impl__GetContainer_COleDocument__UEAAPEAUIOleItemContainer__XZ(this);
}

// Symbol: ?GetFirstFrame@COleDocument@@QEAAPEAVCFrameWnd@@XZ
extern "C" void* MS_ABI impl__GetFirstFrame_COleDocument__QEAAPEAVCFrameWnd__XZ(COleDocument* pThis) {
    POSITION position = pThis ? pThis->GetFirstViewPosition() : nullptr;
    return position ? FrameOf(pThis->GetNextView(position)) : nullptr;
}

// Symbol: ?GetInPlaceActiveItem@COleDocument@@UEAAPEAVCOleClientItem@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z(COleDocument* pThis, CWnd* pWnd) {
    if (!pThis || !pWnd) return nullptr;
    // A frame window has at most one active item, whichever of its windows is given.
    const CWnd* frame = impl__IsFrameWnd_CWnd__UEBAHXZ(pWnd) ? pWnd : FrameOf(pWnd);
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position))
        if (item->IsInPlaceActive() && ItemView(item) && FrameOf(ItemView(item)) == frame) return item;
    return nullptr;
}

// Symbol: ?GetMoniker@COleDocument@@UEAAPEAUIMoniker@@W4tagOLEGETMONIKER@@@Z
extern "C" IMoniker* MS_ABI impl__GetMoniker_COleDocument__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(
    COleDocument* pThis, OLEGETMONIKER nAssign) {
    (void)nAssign;
    IMoniker* moniker = nullptr;
    if (pThis && !pThis->m_strPathName.IsEmpty()) ::CreateFileMoniker(pThis->m_strPathName, &moniker);
    return moniker;
}
IMoniker* COleDocument::GetMoniker(OLEGETMONIKER assign) {
    return impl__GetMoniker_COleDocument__UEAAPEAUIMoniker__W4tagOLEGETMONIKER___Z(this, assign);
}

// Symbol: ?LoadFromStorage@COleDocument@@MEAAXXZ
extern "C" void MS_ABI impl__LoadFromStorage_COleDocument__MEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    COleStreamFile file;
    OpenContents(pThis, file);
    if (!file.GetLength()) return file.Close();
    try {
        WithArchive(pThis, file, CArchive::load, [pThis](CArchive& archive) { pThis->Serialize(archive); });
    } catch (...) {
        pThis->DeleteContents();
        throw;
    }
}

// Symbol: ?OnCloseDocument@COleDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_COleDocument__UEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    const BOOL autoDelete = std::exchange(pThis->m_bAutoDelete, FALSE);
    pThis->CDocument::OnCloseDocument();
    ReleaseRoot(pThis);
    pThis->m_bAutoDelete = autoDelete;
    if (autoDelete) delete pThis;
}

// Symbol: ?OnCmdMsg@COleDocument@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(COleDocument* pThis, unsigned int nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (!pThis) return FALSE;
    if (nCode == CN_COMMAND && nID >= kVerbFirst && nID <= kVerbLast) {
        CView* view = RoutingView();
        if (COleClientItem* item = pThis->GetPrimarySelectedItem(view)) {
            if (pHandlerInfo) {
                pHandlerInfo->pTarget = pThis;
                return TRUE;
            }
            const WaitCursor wait(pThis);
            item->DoVerb(nID - kVerbFirst, view, nullptr);
            return TRUE;
        }
    }
    return impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(pThis, nID, nCode, pExtra, pHandlerInfo);
}

// Symbol: ?OnFileSendMail@COleDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSendMail_COleDocument__IEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    const WaitCursor wait(pThis);
    const struct Library {
        HMODULE module = ::LoadLibraryW(L"MAPI32.DLL");
        ~Library() { if (module) ::FreeLibrary(module); }
    } mapi;
    const auto fail = [](UINT message) { impl__AfxMessageBox__YAHIII_Z(message, MB_OK, message); };
    if (!mapi.module) return fail(kFailedMapiLoad);
    const auto send = reinterpret_cast<LPMAPISENDMAIL>(::GetProcAddress(mapi.module, "MAPISendMail"));
    if (!send) return fail(kInvalidMapiDll);
    const MailedFile file(pThis);
    if (file.Path().empty()) return;   // the save reported its error
    CStringA path(file.Path().c_str()), title(pThis->m_strTitle);
    MapiFileDesc attachment{};
    attachment.nPosition = ULONG_MAX;   // not at a place in the text
    attachment.lpszPathName = path.GetBuffer();
    attachment.lpszFileName = title.IsEmpty() ? nullptr : title.GetBuffer();
    MapiMessage message{};
    message.nFileCount = 1;
    message.lpFiles = &attachment;
    CWnd* parent = AfxGetMainWnd();
    const ULONG result = send(0, reinterpret_cast<ULONG_PTR>(parent ? parent->GetSafeHwnd() : nullptr), &message,
                              MAPI_LOGON_UI | MAPI_DIALOG, 0);
    if (result != SUCCESS_SUCCESS && result != MAPI_USER_ABORT && result != MAPI_E_LOGIN_FAILURE) fail(kFailedMapiSend);
}

// Symbol: ?OnIdle@COleDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnIdle_COleDocument__UEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    impl__OnIdle_CDocument__UEAAXXZ(pThis);
    const BOOL visible = HasVisibleFrame(pThis);
    if (visible == pThis->m_bLastVisible) return;
    pThis->OnShowViews(visible);
    pThis->m_bLastVisible = visible;
}

// Symbol: ?OnLoadDocumentFromStream@COleDocument@@MEAAJPEAUIStream@@K@Z
extern "C" long MS_ABI impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z(COleDocument* pThis, IStream* pStream, unsigned long grfMode) {
    (void)grfMode;
    if (!pThis || !pStream) return E_INVALIDARG;
    if (!pThis->m_bCompoundFile) {
        COleStreamFile file;
        file.Attach(pStream);
        CArchive archive(&file, CArchive::load | CArchive::bNoFlushOnDelete);
        archive.m_pDocument = pThis;   // the items need it
        pThis->Serialize(archive);
        archive.Close();
        file.Detach();
        return S_OK;
    }
    // A compound file needs random access, which the stream may not have.
    STATSTG status{};
    HRESULT result = pStream->Stat(&status, STATFLAG_NONAME);
    if (FAILED(result)) return result;
    if (!status.cbSize.QuadPart) return S_OK;
    ILockBytes* memory = nullptr;
    result = ::CreateILockBytesOnHGlobal(nullptr, TRUE, &memory);
    if (FAILED(result)) return result;
    const Owner<ILockBytes> bytes(memory);
    result = CopyBytes(pStream, bytes.get(), status.cbSize.QuadPart);
    if (FAILED(result)) return result;
    IStorage* storage = nullptr;
    result = ::StgOpenStorageOnILockBytes(
        bytes.get(), nullptr, STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE, nullptr, 0, &storage);
    if (FAILED(result)) return result;
    ReleaseRoot(pThis);
    pThis->m_lpRootStg = storage;
    try {
        pThis->LoadFromStorage();
    } catch (...) {
        ReleaseRoot(pThis);
        throw;
    }
    return S_OK;
}

// Symbol: ?OnNewDocument@COleDocument@@UEAAHXZ
extern "C" int MS_ABI impl__OnNewDocument_COleDocument__UEAAHXZ(COleDocument* pThis) {
    if (!pThis || !pThis->CDocument::OnNewDocument()) return FALSE;
    // The container of an embedded document gives it a storage.
    if (!pThis->m_bCompoundFile || pThis->m_bEmbedded) return TRUE;
    ReleaseRoot(pThis);
    return ::StgCreateDocfile(nullptr, STGM_DELETEONRELEASE | STGM_CREATE | STGM_READWRITE | STGM_TRANSACTED |
                              STGM_SHARE_EXCLUSIVE, 0, &pThis->m_lpRootStg) == S_OK;
}

// Symbol: ?OnOpenDocument@COleDocument@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnOpenDocument_COleDocument__UEAAHPEB_W_Z(COleDocument* pThis, const wchar_t* lpszPathName) {
    if (!pThis) return FALSE;
    if (!pThis->m_bCompoundFile && !pThis->m_lpRootStg) {
        if (!lpszPathName) impl__AfxThrowInvalidArgException__YAXXZ();
        return pThis->CDocument::OnOpenDocument(lpszPathName);
    }
    // Without a path the container has given the document its storage.
    if (lpszPathName) pThis->DeleteContents();
    pThis->SetModifiedFlag(TRUE);   // until everything is read
    try {
        if (lpszPathName) {
            ReleaseRoot(pThis);
            pThis->m_strPathName = pThis->m_strStorageName = lpszPathName;
        }
        if (!pThis->m_lpRootStg) pThis->m_lpRootStg = OpenRoot(lpszPathName).release();
        pThis->LoadFromStorage();
    } catch (CException* error) {
        pThis->DeleteContents();
        ReleaseRoot(pThis);
        if (!lpszPathName) throw;
        pThis->ReportSaveLoadException(lpszPathName, error, FALSE, kFailedToOpen);
        error->Delete();
        return FALSE;
    }
    pThis->SetModifiedFlag(FALSE);
    return TRUE;
}

namespace {
// Saves to the root storage. If anything fails, the items go on with the storages
// that they had.
template<class Finish>
void SaveItems(COleDocument* document, Finish finish) {
    try {
        document->SaveToStorage(nullptr);
        finish();
    } catch (CException*) {
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(document, FALSE, nullptr);
        throw;
    }
}

// Whether the root storage of the document is the file. The name of a document can
// be changed without a save; its storage is then still the old file, or no file.
bool IsRootOf(COleDocument* document, const wchar_t* path) {
    const auto same = [path](const wchar_t* name) { return impl__AfxComparePath__YAHPEB_W0_Z(name, path) != FALSE; };
    STATSTG status{};
    if (document->m_lpRootStg && SUCCEEDED(document->m_lpRootStg->Stat(&status, STATFLAG_DEFAULT))) {
        const bool found = status.pwcsName && same(status.pwcsName);
        ::CoTaskMemFree(status.pwcsName);
        if (status.grfMode & STGM_DELETEONRELEASE) return false;   // the storage of a new document
        if (found) return true;
    }
    return same(document->m_strPathName) && (document->m_strStorageName.IsEmpty() || same(document->m_strStorageName));
}

void SaveToFile(COleDocument* document, const wchar_t* path) {
    const bool sameFile = IsRootOf(document, path);
    const bool remember = document->m_bRemember != FALSE;
    document->m_bSameAsLoad = sameFile;
    std::unique_ptr<SaveTarget> target;
    if (!sameFile) target = std::make_unique<SaveTarget>(document, path);
    SaveItems(document, [&] {
        impl__CommitItems_COleDocument__QEAAXHPEAUIStorage___Z(document, remember && !sameFile, nullptr);
    });
    if (target) target->Complete(remember);
    if (!remember) return;
    document->m_strPathName = document->m_strStorageName = path;
    document->SetModifiedFlag(FALSE);
}
}

// Symbol: ?OnSaveDocument@COleDocument@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_COleDocument__UEAAHPEB_W_Z(COleDocument* pThis, const wchar_t* lpszPathName) {
    if (!pThis) return FALSE;
    if (!pThis->m_bCompoundFile && !pThis->m_lpRootStg) {
        if (!lpszPathName) impl__AfxThrowInvalidArgException__YAXXZ();
        return pThis->CDocument::OnSaveDocument(lpszPathName);
    }
    if (!lpszPathName) {
        // The container completes this with IPersistStorage::SaveCompleted.
        SaveItems(pThis, [] {});
        pThis->m_bSameAsLoad = pThis->m_bRemember = TRUE;
        return TRUE;
    }
    BOOL saved = FALSE;
    try {
        SaveToFile(pThis, lpszPathName);
        saved = TRUE;
    } catch (CException* error) {
        pThis->ReportSaveLoadException(lpszPathName, error, TRUE, kFailedToSave);
        error->Delete();
    }
    pThis->m_bSameAsLoad = pThis->m_bRemember = TRUE;
    return saved;
}

// Symbol: ?PreCloseFrame@COleDocument@@UEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z(COleDocument* pThis, CFrameWnd* pFrameWnd) {
    COleClientItem* item = pThis ? pThis->GetInPlaceActiveItem(pFrameWnd) : nullptr;
    if (!item) return;
    // The document was asked before whether to save.
    item->Deactivate();
    item->Close(OLECLOSE_NOSAVE);
}

// Symbol: ?SaveModified@COleDocument@@UEAAHXZ
extern "C" int MS_ABI impl__SaveModified_COleDocument__UEAAHXZ(COleDocument* pThis) {
    if (!pThis) return FALSE;
    pThis->UpdateModifiedFlag();
    return pThis->CDocument::SaveModified();
}

// Symbol: ?SaveToStorage@COleDocument@@MEAAXPEAVCObject@@@Z
extern "C" void MS_ABI impl__SaveToStorage_COleDocument__MEAAXPEAVCObject___Z(COleDocument* pThis, CObject* pObject) {
    if (!pThis) return;
    COleStreamFile file;
    CFileException error;
    if (!file.CreateStream(pThis->m_lpRootStg, kContents,
                           CFile::modeReadWrite | CFile::shareExclusive | CFile::modeCreate, &error)) ThrowFileError(error);
    CObject* contents = pObject ? pObject : pThis;
    WithArchive(pThis, file, CArchive::store, [contents](CArchive& archive) { contents->Serialize(archive); });
    const HRESULT result = pThis->m_lpRootStg->Commit(STGC_ONLYIFCURRENT);
    if (result != S_OK) impl__AfxThrowOleException__YAXJ_Z(result);
}

// Symbol: ?Serialize@COleDocument@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z(COleDocument* pThis, CArchive* ar) {
    if (!pThis || !ar) return;
    if (ar->IsLoading()) {
        // The items add themselves to the document of the archive.
        DWORD count;
        *ar >> count;
        while (count--) ar->ReadObject(CDocItem::GetThisClass());
        return;
    }
    DWORD count = 0;
    for (POSITION position = pThis->GetStartPosition(); position;)
        if (!pThis->GetNextItem(position)->IsBlank()) ++count;
    *ar << count;
    for (POSITION position = pThis->GetStartPosition(); position;) {
        CDocItem* item = pThis->GetNextItem(position);
        if (!item->IsBlank()) ar->WriteObject(item);
    }
}

// Symbol: ?SetPathName@COleDocument@@UEAAXPEB_WH@Z
extern "C" void MS_ABI impl__SetPathName_COleDocument__UEAAXPEB_WH_Z(COleDocument* pThis, const wchar_t* lpszPathName, int bAddToMRU) {
    if (!pThis) return;
    pThis->CDocument::SetPathName(lpszPathName, bAddToMRU);
    // The next save goes to another file if the storage does not have the new name.
    pThis->m_bSameAsLoad = lpszPathName && impl__AfxComparePath__YAHPEB_W0_Z(pThis->m_strStorageName, lpszPathName);
    // The servers show the name of the document in their windows.
    const auto* module = impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
    const wchar_t* host = module && module->m_lpszCurrentAppName ? module->m_lpszCurrentAppName : L"";
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position))
        if (item->m_lpObject) item->m_lpObject->SetHostNames(host, pThis->m_strTitle);
}

// Symbol: ?UpdateModifiedFlag@COleDocument@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateModifiedFlag_COleDocument__UEAAXXZ(COleDocument* pThis) {
    if (!pThis) return;
    POSITION position = pThis->GetStartPosition();
    while (COleClientItem* item = pThis->GetNextClientItem(position)) {
        if (!item->IsModified()) continue;
        pThis->SetModifiedFlag(TRUE);
        return;
    }
}

// Route internal virtual calls through the same implementations as SDK imports.
void COleDocument::Serialize(CArchive& ar) {
    impl__Serialize_COleDocument__UEAAXAEAVCArchive___Z(this, &ar);
}
BOOL COleDocument::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) {
    return impl__OnCmdMsg_COleDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(this, id, code, extra, info);
}
void COleDocument::SetPathName(LPCWSTR path, BOOL addToMRU) {
    impl__SetPathName_COleDocument__UEAAXPEB_WH_Z(this, path, addToMRU);
}
COleClientItem* COleDocument::GetInPlaceActiveItem(CWnd* window) {
    return static_cast<COleClientItem*>(impl__GetInPlaceActiveItem_COleDocument__UEAAPEAVCOleClientItem__PEAVCWnd___Z(this, window));
}
CDocItem* COleDocument::GetNextItem(POSITION& pos) const {
    return static_cast<CDocItem*>(impl__GetNextItem_COleDocument__UEBAPEAVCDocItem__AEAPEAU__POSITION___Z(this, reinterpret_cast<void**>(&pos)));
}
void COleDocument::AddItem(CDocItem* item) {
    impl__AddItem_COleDocument__UEAAXPEAVCDocItem___Z(this, item);
}
void COleDocument::RemoveItem(CDocItem* item) {
    impl__RemoveItem_COleDocument__UEAAXPEAVCDocItem___Z(this, item);
}
BOOL COleDocument::OnNewDocument() {
    return impl__OnNewDocument_COleDocument__UEAAHXZ(this);
}
void COleDocument::OnCloseDocument() {
    impl__OnCloseDocument_COleDocument__UEAAXXZ(this);
}
BOOL COleDocument::OnOpenDocument(LPCWSTR path) {
    return impl__OnOpenDocument_COleDocument__UEAAHPEB_W_Z(this, path);
}
BOOL COleDocument::OnSaveDocument(LPCWSTR path) {
    return impl__OnSaveDocument_COleDocument__UEAAHPEB_W_Z(this, path);
}
BOOL COleDocument::SaveModified() {
    return impl__SaveModified_COleDocument__UEAAHXZ(this);
}
BOOL COleDocument::DoSave(LPCWSTR path, BOOL replace) {
    return impl__DoSave_COleDocument__UEAAHPEB_WH_Z(this, path, replace);
}
void COleDocument::PreCloseFrame(CFrameWnd* frame) {
    impl__PreCloseFrame_COleDocument__UEAAXPEAVCFrameWnd___Z(this, frame);
}
void COleDocument::UpdateModifiedFlag() {
    impl__UpdateModifiedFlag_COleDocument__UEAAXXZ(this);
}
void COleDocument::LoadFromStorage() {
    impl__LoadFromStorage_COleDocument__MEAAXXZ(this);
}
void COleDocument::SaveToStorage(CObject* object) {
    impl__SaveToStorage_COleDocument__MEAAXPEAVCObject___Z(this, object);
}
void COleDocument::OnIdle() {
    impl__OnIdle_COleDocument__UEAAXXZ(this);
}
HRESULT COleDocument::OnLoadDocumentFromStream(IStream* stream, DWORD mode) {
    return impl__OnLoadDocumentFromStream_COleDocument__MEAAJPEAUIStream__K_Z(this, stream, mode);
}
