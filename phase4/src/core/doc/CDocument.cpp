// CDocument — OpenMFC implementation.
// Sources: docview.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DocviewSupport.h"
#include "detail/CMirrorFileSupport.h"
#include "detail/InterfaceMapsSupport.h"
#include <shobjidl.h>
#include <propsys.h>
#include <utility>
#include "detail/MessageMapEntries.h"

extern "C" ULONG MS_ABI impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(
    CCmdTarget* target, const void* id, void** out);
extern "C" ULONG MS_ABI impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget* target);
extern "C" ULONG MS_ABI impl__ExternalRelease_CCmdTarget__QEAAKXZ(CCmdTarget* target);
namespace { extern const AFX_INTERFACEMAP documentMap; }

//=============================================================================
// Sibling entry points the nested-interface bodies at the end of this file
// call.  Each exists only as an extern "C" impl__ thunk; the C++ method would
// compile and then fail at link.
//=============================================================================
// core/doc/Thunks.cpp -- the exported non-virtual ?UpdateAllViews@CDocument@@QEAAXPEAVCView@@_JPEAVCObject@@@Z
extern "C" void MS_ABI impl__UpdateAllViews_CDocument__QEAAXPEAVCView___JPEAVCObject___Z(
    CDocument* pThis, CView* pSender, __int64 lHint, CObject* pHint);
// core/window/CWnd.cpp
extern "C" int MS_ABI impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(
    CWnd* pThis, const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd* pThis, int nCmdShow);
// core/window/Thunks.cpp
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
// featurepack/CMFC_misc_stubs.cpp
extern "C" void MS_ABI impl__AfxOleLockApp__YAXXZ();
extern "C" void MS_ABI impl__AfxOleUnlockApp__YAXXZ();

namespace openmfc::detail {

// ATL::IDocument is a reference-counted adapter with its own virtual table.
// The document owns one reference. External clients may keep it longer.
class DocumentAdapter {
public:
    explicit DocumentAdapter(CDocument* owner) : document(owner) {}
    virtual ~DocumentAdapter() = default;
    virtual LONG AddRef() { return ::InterlockedIncrement(&references); }
    virtual LONG Release() {
        LONG count = ::InterlockedDecrement(&references);
        if (!count) delete this;
        return count;
    }
    virtual HRESULT LoadFromStream(IStream* stream, DWORD mode) {
        return document ? document->LoadDocumentFromStream(stream, mode) : E_UNEXPECTED;
    }
    virtual void InitializeSearchContent() { if (document) document->InitializeSearchContent(); }
    virtual void BeginReadChunks() { if (document) document->BeginReadChunks(); }
    virtual BOOL GetThumbnail(UINT size, HBITMAP* bitmap, int* alpha) {
        return document && document->GetThumbnail(size, bitmap, alpha);
    }
    virtual void ClearChunkList() { if (document) document->ClearChunkList(); }
    virtual BOOL SetChunkValue(void* value) { return document && document->SetChunkValue(value); }
    virtual BOOL ReadNextChunkValue(void** chunk) { return document && document->ReadNextChunkValue(chunk); }
    virtual void RemoveChunk(REFGUID set, DWORD id) { if (document) document->RemoveChunk(set, id); }
    virtual void* FindChunk(REFGUID set, DWORD id) {
        return document ? document->FindChunk(set, id) : nullptr;
    }
    virtual void* GetContainer() const { return document; }
    volatile LONG references = 1;
    CDocument* document;
};
}

namespace {
// These four entries in ATL::IFilterChunkValue are used by CDocument.
// The virtual destructor takes the MSVC scalar-deleting destructor flag.
struct FilterChunk {
    template<typename Result, typename... Args>
    Result Call(size_t index, Args... args) {
        using Method = Result (MS_ABI*)(FilterChunk*, Args...);
        auto* methods = *reinterpret_cast<Method**>(this);
        return methods[index](this, args...);
    }
    void Destroy() { Call<void>(0, 1U); }
    BOOL Valid() { return Call<BOOL>(2); }
    REFGUID Set() { return Call<REFGUID>(8); }
    DWORD Id() { return Call<DWORD>(9); }
};

CPtrList::POSITION ChunkPosition(void* raw) {
    CPtrList::POSITION pos;
    pos.pNode = static_cast<decltype(pos.pNode)>(raw);
    return pos;
}
}

namespace {

//-----------------------------------------------------------------------------
static_assert(sizeof(CDocument) == 0x180);
static_assert(offsetof(CDocument, m_pDocTemplate) == 0x50);
static_assert(offsetof(CDocument, m_viewList) == 0x58);
static_assert(offsetof(CDocument, m_bModified) == 0x90);
static_assert(offsetof(CDocument, m_bAutoDelete) == 0x120);
static_assert(offsetof(CDocument, m_lfRichPreviewFont) == 0x140);
static_assert(offsetof(CDocument, m_previewInterfaces) == 0x150);
static_assert(offsetof(CDocument, m_pPreviewHandlerSite) == 0x178);

const ptrdiff_t kXInitializeWithStreamOffset = 0x150;
const ptrdiff_t kXPreviewHandlerOffset       = 0x158;
const ptrdiff_t kXPreviewHandlerVisualsOffset = 0x160;
const ptrdiff_t kXObjectWithSiteOffset       = 0x168;
const ptrdiff_t kXOleWindowOffset            = 0x170;

CDocument* DocFromPart(void* pThisItf, ptrdiff_t partOffset) {
    return reinterpret_cast<CDocument*>(reinterpret_cast<char*>(pThisItf) - partOffset);
}

// IID_IPreviewHandlerFrame {fec87aaf-35f9-447a-adb7-20234491401a}: the 16 bytes
// XObjectWithSite::SetSite passes to QueryInterface (.rdata RVA 0x34ca50
// (mfc140u)).  Spelled out locally rather than pulled from libuuid.
const IID kIID_IPreviewHandlerFrame =
    { 0xfec87aaf, 0x35f9, 0x447a, { 0xad, 0xb7, 0x20, 0x23, 0x44, 0x91, 0x40, 0x1a } };

} // namespace

extern "C" int MS_ABI impl__DoPromptFileName_CWinApp__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(
    CWinApp*, CString*, unsigned int, unsigned long, int, CDocTemplate*);

extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*, UINT, UINT);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget*);

namespace {
constexpr UINT kSaveFile = 0xf001, kUntitled = 0xf003, kSaveFileCopy = 0xf004;
constexpr UINT kIncorrectFileName = 0xf100, kFailedToOpen = 0xf101, kFailedToSave = 0xf102, kAskToSave = 0xf103;
constexpr int kFilterExtension = 4;   // CDocTemplate::DocStringIndex
constexpr int kAfterNewDocument = 0, kAfterSaveDocument = 2;   // CDocument::DocumentEvent

class WaitCursor {
public:
    WaitCursor() { if (auto* app = AfxGetApp()) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(app); }
    ~WaitCursor() { if (auto* app = AfxGetApp()) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(app); }
};

// The name of a file as Windows shows it, with or without the extension.
CString DisplayName(const wchar_t* path) {
    wchar_t title[MAX_PATH]{};
    if (::GetFileTitleW(path, title, MAX_PATH) == 0) return title;
    const wchar_t* slash = std::wcsrchr(path, L'\\');
    return slash ? slash + 1 : path;
}
}

// Default Constructor
// Symbol: ??0CDocument@@QEAA@XZ
// The last block initialises the S_CDocumentRetailTail overlay with exactly the
// values the retail constructor (RVA 0x21a9c0 (mfc140u)) stores at those
// offsets: 8-byte zero at +0x94 (m_bFinalRelease, m_bOLELocked), zero
// m_hWndHost/m_pStream/m_pPreviewFrame/m_spUnkSite/m_grfMode,
// ::SetRectEmpty(&m_rectHost), 8-byte zero at +0x128 (m_bGetThumbnailMode,
// m_bPreviewHandlerMode), zero +0x124 (high half of the `movq $1,0x120`) and
// +0x130, m_clrRichPreviewBackColor = 0x00ffffff with the text colour zeroed by
// the same 8-byte store, CFont m_hObject = NULL and m_pPreviewHandlerSite = NULL.
// Only the fields assigned below are written.  unused_bModified (+0x90) and
// unused_bAutoDelete (+0x120), which retail also stores (0 and 1), plus pad13c,
// the notModelled_* ranges and _document_padding below +0x90, are left as they
// were.
extern "C" void MS_ABI impl___0CDocument__QEAA_XZ(CDocument* pThis) {
    if (pThis) new (pThis) CDocument();
}
// Destructor
// Symbol: ??1CDocument@@UEAA@XZ
extern "C" void MS_ABI impl___1CDocument__UEAA_XZ(CDocument* pThis) {
    if (pThis) pThis->CDocument::~CDocument();
}
// Symbol: ?OnNewDocument@CDocument@@UEAAHXZ
extern "C" int MS_ABI impl__OnNewDocument_CDocument__UEAAHXZ(CDocument* pThis) {
    if (!pThis) return FALSE;
    pThis->DeleteContents();
    pThis->m_strPathName.Empty();
    pThis->SetModifiedFlag(FALSE);
    pThis->OnDocumentEvent(kAfterNewDocument);
    return TRUE;
}
// Symbol: ?OnOpenDocument@CDocument@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszPathName)
{
    if (!pThis) return FALSE;
    CFileException openError;
    CFile* file = pThis->GetFile(lpszPathName, CFile::modeRead | CFile::shareDenyWrite, &openError);
    if (!file) {
        pThis->ReportSaveLoadException(lpszPathName, &openError, FALSE, kFailedToOpen);
        return FALSE;
    }
    pThis->DeleteContents();
    pThis->SetModifiedFlag(TRUE);   // until everything is read
    try {
        const WaitCursor wait;
        if (file->GetLength() != 0) {
            CArchive archive(file, CArchive::load | CArchive::bNoFlushOnDelete);
            archive.m_pDocument = pThis;
            archive.m_bForceFlat = FALSE;
            pThis->Serialize(archive);
            archive.Close();
        }
        pThis->ReleaseFile(file, FALSE);
    } catch (CException* error) {
        pThis->ReleaseFile(file, TRUE);
        pThis->DeleteContents();
        pThis->ReportSaveLoadException(lpszPathName, error, FALSE, kFailedToOpen);
        error->Delete();
        return FALSE;
    }
    pThis->SetModifiedFlag(FALSE);
    return TRUE;
}
// Symbol: ?OnSaveDocument@CDocument@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszPathName)
{
    if (!pThis) return FALSE;
    CFileException openError;
    CFile* file = pThis->GetFile(lpszPathName, CFile::modeCreate | CFile::modeReadWrite | CFile::shareExclusive, &openError);
    if (!file) {
        pThis->ReportSaveLoadException(lpszPathName, &openError, TRUE, kIncorrectFileName);
        return FALSE;
    }
    try {
        const WaitCursor wait;
        CArchive archive(file, CArchive::store | CArchive::bNoFlushOnDelete);
        archive.m_pDocument = pThis;
        archive.m_bForceFlat = FALSE;
        pThis->Serialize(archive);
        archive.Close();
        pThis->ReleaseFile(file, FALSE);
    } catch (CException* error) {
        pThis->ReleaseFile(file, TRUE);
        pThis->ReportSaveLoadException(lpszPathName, error, TRUE, kFailedToSave);
        error->Delete();
        return FALSE;
    }
    pThis->SetModifiedFlag(FALSE);
    return TRUE;
}
// OnCloseDocument
// Symbol: ?OnCloseDocument@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnCloseDocument_CDocument__UEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    // Closing the last view would delete the document too early.
    const BOOL autoDelete = std::exchange(pThis->m_bAutoDelete, FALSE);
    while (!pThis->m_viewList.IsEmpty()) {
        auto* view = static_cast<CView*>(pThis->m_viewList.GetHead());
        const auto count = pThis->m_viewList.GetCount();
        if (auto* frame = view->GetParentFrame()) {
            pThis->PreCloseFrame(frame);
            frame->DestroyWindow();
        } else if (view->m_hWnd) {
            view->DestroyWindow();
        }
        if (pThis->m_viewList.GetCount() == count && pThis->m_viewList.GetHead() == view) {
            pThis->m_viewList.RemoveHead();   // the view had no window
            view->m_pDocument = nullptr;
        }
    }
    pThis->m_bAutoDelete = autoDelete;
    pThis->DeleteContents();
    if (autoDelete) delete pThis;
}
// DeleteContents
// Symbol: ?DeleteContents@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CDocument__UEAAXXZ(CDocument* pThis) {
    if (pThis) pThis->ClearChunkList();
}
// Symbol: ?SetTitle@CDocument@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetTitle_CDocument__UEAAXPEB_W_Z(
    CDocument* pThis, const wchar_t* lpszTitle)
{
    if (!pThis) return;
    pThis->m_strTitle = lpszTitle ? lpszTitle : L"";
    pThis->UpdateFrameCounts();   // shows the title in the frames
}
// Symbol: ?SetPathName@CDocument@@UEAAXPEB_WH@Z
extern "C" void MS_ABI impl__SetPathName_CDocument__UEAAXPEB_WH_Z(
    CDocument* pThis, const wchar_t* lpszPathName, int bAddToMRU)
{
    if (!pThis) return;
    if (!lpszPathName || !*lpszPathName) {
        pThis->m_strPathName.Empty();
        return;
    }
    const DWORD length = ::GetFullPathNameW(lpszPathName, 0, nullptr, nullptr);
    std::wstring full(length, L'\0');
    full.resize(length ? ::GetFullPathNameW(lpszPathName, length, full.data(), nullptr) : 0);
    pThis->m_strPathName = full.empty() ? lpszPathName : full.c_str();
    pThis->SetTitle(DisplayName(pThis->m_strPathName));
    if (bAddToMRU) {
        if (auto* app = AfxGetApp()) app->AddToRecentFileList(pThis->m_strPathName);
    }
}
// Symbol: ?SaveModified@CDocument@@UEAAHXZ
extern "C" int MS_ABI impl__SaveModified_CDocument__UEAAHXZ(CDocument* pThis) {
    if (!pThis || !pThis->IsModified()) return TRUE;
    CString name = pThis->m_strPathName.IsEmpty() ? pThis->m_strTitle : DisplayName(pThis->m_strPathName);
    if (name.IsEmpty()) name.LoadString(kUntitled);
    CString question;
    question.FormatMessage(kAskToSave, static_cast<const wchar_t*>(name));
    switch (impl__AfxMessageBox__YAHPEB_WII_Z(question, MB_YESNOCANCEL, kAskToSave)) {
    case IDYES: return pThis->DoFileSave();
    case IDNO: return TRUE;
    default: return FALSE;
    }
}
// Symbol: ?DoSave@CDocument@@UEAAHPEB_WH@Z
extern "C" int MS_ABI impl__DoSave_CDocument__UEAAHPEB_WH_Z(
    CDocument* pThis, const wchar_t* lpszPathName, int bReplace)
{
    if (!pThis) return FALSE;
    CString name = lpszPathName;
    if (name.IsEmpty()) {
        auto* type = pThis->m_pDocTemplate;
        name = pThis->m_strPathName;
        if (name.IsEmpty() && bReplace) {
            name = pThis->m_strTitle;
            const int illegal = name.FindOneOf(L":/\\");
            if (illegal != -1) name = name.Left(illegal);
            CString extension;
            if (type && type->GetDocString(extension, kFilterExtension)) {
                const int more = extension.Find(L';');
                name += more == -1 ? extension : extension.Left(more);
            }
        }
        auto* app = AfxGetApp();
        if (!app || !impl__DoPromptFileName_CWinApp__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(
                app, &name, bReplace ? kSaveFile : kSaveFileCopy, OFN_HIDEREADONLY | OFN_PATHMUSTEXIST, FALSE, type)) return FALSE;
    }
    const WaitCursor wait;
    const bool existed = ::GetFileAttributesW(name) != INVALID_FILE_ATTRIBUTES;
    if (!pThis->OnSaveDocument(name)) {
        // Remove what a failed "Save As" has left. A file from before stays.
        if (!lpszPathName && !existed) ::DeleteFileW(name);
        return FALSE;
    }
    if (bReplace) {
        pThis->SetPathName(name);
        pThis->OnDocumentEvent(kAfterSaveDocument);
    }
    return TRUE;
}
// Symbol: ?DoFileSave@CDocument@@UEAAHXZ
extern "C" int MS_ABI impl__DoFileSave_CDocument__UEAAHXZ(CDocument* pThis) {
    if (!pThis) return FALSE;
    // A file that is gone or cannot be written needs another name.
    const DWORD attributes = ::GetFileAttributesW(pThis->m_strPathName);
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_READONLY)) return pThis->DoSave(nullptr);
    return pThis->DoSave(pThis->m_strPathName);
}
// Symbol: ?GetRuntimeClass@CDocument@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDocument__UEBAPEAUCRuntimeClass__XZ(const CDocument*) { return &CDocument::classCDocument; }
// Symbol: ?GetThisClass@CDocument@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDocument__SAPEAUCRuntimeClass__XZ() { return &CDocument::classCDocument; }
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CCmdTarget__KAPEBUAFX_MSGMAP__XZ();
namespace {
const AFX_MSGMAP messageMapCDocument = {
    impl__GetThisMessageMap_CCmdTarget__KAPEBUAFX_MSGMAP__XZ, openmfc::message_maps::Entries(openmfc::message_maps::CDocument)
};
}
// Symbol: ?GetMessageMap@CDocument@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CDocument__MEBAPEBUAFX_MSGMAP__XZ(const CDocument*) { return &messageMapCDocument; }
// Symbol: ?GetThisMessageMap@CDocument@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CDocument__KAPEBUAFX_MSGMAP__XZ() { return &messageMapCDocument; }
// Symbol: ?GetInterfaceMap@CDocument@@MEBAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetInterfaceMap_CDocument__MEBAPEBUAFX_INTERFACEMAP__XZ(const CDocument*) { return &documentMap; }
// Symbol: ?GetThisInterfaceMap@CDocument@@KAPEBUAFX_INTERFACEMAP@@XZ
extern "C" const AFX_INTERFACEMAP* MS_ABI impl__GetThisInterfaceMap_CDocument__KAPEBUAFX_INTERFACEMAP__XZ() { return &documentMap; }
// Symbol: ?GetFile@CDocument@@UEAAPEAVCFile@@PEB_WIPEAVCFileException@@@Z
extern "C" CFile* MS_ABI impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z(CDocument*, const wchar_t* path, unsigned int openFlags, CFileException* exception) {
    std::unique_ptr<CMirrorFile> file(new CMirrorFile);
    return path && *path && file->Open(path, openFlags, exception) ? file.release() : nullptr;
}
// Symbol: ?ReleaseFile@CDocument@@UEAAXPEAVCFile@@H@Z
extern "C" void MS_ABI impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z(CDocument*, CFile* file, int abort) {
    if (!file) return;
    if (abort) file->Abort();
    else file->Close();
    delete file;
}
// Symbol: ?ClearPathName@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__ClearPathName_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis) pThis->m_strPathName.Empty(); }
// Symbol: ?CanCloseFrame@CDocument@@UEAAHPEAVCFrameWnd@@@Z
extern "C" int MS_ABI impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(CDocument* pThis, CFrameWnd* frame) {
    if (!pThis) return TRUE;
    // The document stays open while another frame window shows it.
    for (auto position = pThis->GetFirstViewPosition(); position;) {
        auto* view = pThis->GetNextView(position);
        auto* other = view ? view->GetParentFrame() : nullptr;
        if (other && other != frame) return TRUE;
    }
    return pThis->SaveModified();
}
// Symbol: ?PreCloseFrame@CDocument@@UEAAXPEAVCFrameWnd@@@Z
extern "C" void MS_ABI impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z(CDocument*, CFrameWnd*) {}
// Symbol: ?DisconnectViews@CDocument@@QEAAXXZ
extern "C" void MS_ABI impl__DisconnectViews_CDocument__QEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    while (!pThis->m_viewList.IsEmpty())
        static_cast<CView*>(pThis->m_viewList.RemoveHead())->m_pDocument = nullptr;
}
// Symbol: ?SendInitialUpdate@CDocument@@QEAAXXZ
extern "C" void MS_ABI impl__SendInitialUpdate_CDocument__QEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    for (auto pos = pThis->m_viewList.GetHeadPosition(); pos.pNode;)
        static_cast<CView*>(pThis->m_viewList.GetNext(pos))->OnInitialUpdate();
}
// Symbol: ?UpdateFrameCounts@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__UpdateFrameCounts_CDocument__UEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    std::vector<CFrameWnd*> frames;
    for (auto pos = pThis->m_viewList.GetHeadPosition(); pos.pNode;) {
        auto* view = static_cast<CView*>(pThis->m_viewList.GetNext(pos));
        auto* frame = view ? view->GetParentFrame() : nullptr;
        if (!frame || !::IsWindowVisible(frame->m_hWnd) ||
            std::find(frames.begin(), frames.end(), frame) != frames.end()) continue;
        frames.push_back(frame);
    }
    int number = 0;
    for (auto* frame : frames) {
        frame->m_retailPrefix.m_nWindow = frames.size() > 1 ? ++number : 0;
        frame->OnUpdateFrameTitle(TRUE);
    }
}
// Symbol: ?OnChangedViewList@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnChangedViewList_CDocument__UEAAXXZ(CDocument* pThis) {
    if (!pThis) return;
    if (pThis->m_viewList.IsEmpty() && pThis->m_bAutoDelete) pThis->OnCloseDocument();
    else pThis->UpdateFrameCounts();
}
// Symbol: ?OnCmdMsg@CDocument@@UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO@@@Z
extern "C" int MS_ABI impl__OnCmdMsg_CDocument__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(CDocument* pThis, unsigned int id, int code, void* extra, AFX_CMDHANDLERINFO* info) { return pThis ? pThis->CCmdTarget::OnCmdMsg(id, code, extra, info) : FALSE; }
// Symbol: ?OnFileSave@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSave_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis) pThis->DoFileSave(); }
// Symbol: ?OnFileSaveAs@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSaveAs_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis) pThis->DoSave(pThis->GetPathName(), TRUE); }
// Symbol: ?OnFileClose@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileClose_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis && pThis->SaveModified()) pThis->OnCloseDocument(); }
// Symbol: ?ReportSaveLoadException@CDocument@@UEAAXPEB_WPEAVCException@@HI@Z
extern "C" void MS_ABI impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z(
    CDocument*, const wchar_t* path, CException* error, int, unsigned int prompt) {
    if (error && error->IsKindOf(RUNTIME_CLASS(CUserException))) return;   // the user already knows
    if (error && error->IsKindOf(RUNTIME_CLASS(CFileException))) {
        auto* file = static_cast<CFileException*>(error);
        if (file->m_strFileName.IsEmpty()) file->m_strFileName = path;
        wchar_t message[512]{};
        UINT help = 0;
        if (file->GetErrorMessage(message, 512, &help) && *message) {
            impl__AfxMessageBox__YAHPEB_WII_Z(message, MB_ICONEXCLAMATION, help);
            return;
        }
    }
    impl__AfxMessageBox__YAHIII_Z(prompt, MB_ICONEXCLAMATION, prompt);
}
// Chunk/read-preview state.
// Symbol: ?ClearChunkList@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__ClearChunkList_CDocument__UEAAXXZ(CDocument* doc) {
    if (!doc) return;
    doc->m_posReadChunk = nullptr;
    while (!doc->m_lstChunks.IsEmpty()) {
        auto* chunk = static_cast<FilterChunk*>(doc->m_lstChunks.RemoveHead());
        if (chunk) chunk->Destroy();
    }
}
// Symbol: ?BeginReadChunks@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__BeginReadChunks_CDocument__UEAAXXZ(CDocument* doc) {
    if (doc) doc->m_posReadChunk = doc->m_lstChunks.GetHeadPosition().pNode;
}
// Symbol: ?SetChunkValue@CDocument@@UEAAHPEAUIFilterChunkValue@ATL@@@Z
extern "C" int MS_ABI impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z(CDocument* doc, void* value) {
    auto* chunk = static_cast<FilterChunk*>(value);
    if (!doc || !chunk || !chunk->Valid()) return FALSE;
    if (!doc->FindChunk(chunk->Set(), chunk->Id())) doc->m_lstChunks.AddTail(value);
    return TRUE;
}
// Symbol: ?ReadNextChunkValue@CDocument@@UEAAHPEAPEAUIFilterChunkValue@ATL@@@Z
extern "C" int MS_ABI impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z(CDocument* doc, void** out) {
    if (!doc || !out || !doc->m_posReadChunk) return FALSE;
    auto pos = ChunkPosition(doc->m_posReadChunk);
    *out = doc->m_lstChunks.GetNext(pos);
    doc->m_posReadChunk = pos.pNode;
    return TRUE;
}
// Symbol: ?FindChunk@CDocument@@UEAAPEAU__POSITION@@AEBU_GUID@@K@Z
extern "C" void* MS_ABI impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z(
    CDocument* doc, const GUID* propertySet, DWORD id) {
    if (!doc || !propertySet) return nullptr;
    for (auto pos = doc->m_lstChunks.GetHeadPosition(); pos.pNode;) {
        const auto current = pos;
        auto* chunk = static_cast<FilterChunk*>(doc->m_lstChunks.GetNext(pos));
        if (chunk && IsEqualGUID(chunk->Set(), *propertySet) && chunk->Id() == id) return current.pNode;
    }
    return nullptr;
}
// Symbol: ?RemoveChunk@CDocument@@UEAAXAEBU_GUID@@K@Z
extern "C" void MS_ABI impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z(
    CDocument* doc, const GUID* propertySet, DWORD id) {
    if (!doc || !propertySet) return;
    auto pos = ChunkPosition(doc->FindChunk(*propertySet, id));
    if (!pos.pNode) return;
    auto next = pos;
    auto* chunk = static_cast<FilterChunk*>(doc->m_lstChunks.GetNext(next));
    if (pos.pNode == doc->m_posReadChunk) doc->m_posReadChunk = next.pNode;
    doc->m_lstChunks.RemoveAt(pos);
    if (chunk) chunk->Destroy();
}
// Symbol: ?LoadDocumentFromStream@CDocument@@UEAAJPEAUIStream@@K@Z
extern "C" long MS_ABI impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(CDocument* pThis, void* stream, DWORD mode) {
    return pThis ? pThis->OnLoadDocumentFromStream(static_cast<IStream*>(stream), mode) : E_POINTER;
}
static HRESULT LoadDocumentData(CDocument* pThis, void* stream) {
    if (!pThis || !stream) return E_POINTER;
    IStream* pStream = static_cast<IStream*>(stream);
    CMemFile memFile;
    BYTE buffer[4096];
    for (;;) {
        ULONG read = 0;
        HRESULT hr = pStream->Read(buffer, sizeof(buffer), &read);
        if (FAILED(hr)) return hr;
        if (read == 0) break;
        memFile.Write(buffer, read);
    }
    memFile.Seek(0, CFile::begin);
    CArchive archive(&memFile, CArchive::load);
    pThis->DeleteContents();
    pThis->Serialize(archive);
    archive.Close();
    pThis->SetModifiedFlag(FALSE);
    return S_OK;
}
// Symbol: ?OnLoadDocumentFromStream@CDocument@@UEAAJPEAUIStream@@K@Z
extern "C" long MS_ABI impl__OnLoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(CDocument* pThis, void* stream, unsigned long mode) { return LoadDocumentData(pThis, stream); }
// Symbol: ?GetThumbnail@CDocument@@UEAAHIPEAPEAUHBITMAP__@@PEAW4WTS_ALPHATYPE@@@Z
extern "C" void MS_ABI impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z(CDocument*, CDC* dc, RECT* rect);
// Symbol: ?OnDrawThumbnail@CDocument@@UEAAXAEAVCDC@@PEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z(CDocument*, CDC* dc, RECT* rect) { if (dc && rect && dc->m_hDC) ::DrawTextW(dc->m_hDC, L"OpenMFC", -1, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
// Symbol: ?OnPreviewHandlerQueryFocus@CDocument@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z(CDocument* pThis, HWND* hwnd) { if (hwnd) *hwnd = pThis && !pThis->m_viewList.IsEmpty() ? static_cast<CView*>(pThis->m_viewList.GetHead())->GetSafeHwnd() : nullptr; return S_OK; }
// Symbol: ?OnPreviewHandlerTranslateAccelerator@CDocument@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z(CDocument* pThis, MSG* pMsg) {
    if (!pThis || !pMsg) {
        return S_FALSE;
    }

    void* pos = pThis->GetFirstViewPosition();
    while (pos) {
        CView* pView = pThis->GetNextView(pos);
        if (pView && pView->m_hWnd && ::IsWindow(pView->m_hWnd) && ::IsDialogMessageW(pView->m_hWnd, pMsg)) {
            return S_OK;
        }
    }

    return S_FALSE;
}
// Symbol: ?IsSearchAndOrganizeHandler@CDocument@@QEBAHXZ
extern "C" int MS_ABI impl__IsSearchAndOrganizeHandler_CDocument__QEBAHXZ(const CDocument* pThis) { return pThis && (pThis->m_bPreviewHandlerMode || pThis->m_bSearchMode || pThis->m_bGetThumbnailMode); }
// Symbol: ?GetDefaultMenu@CDocument@@UEAAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ(CDocument*) { return nullptr; }
// Symbol: ?GetDefaultAccelerator@CDocument@@UEAAPEAUHACCEL__@@XZ
extern "C" HACCEL MS_ABI impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ(CDocument*) { return nullptr; }
// Symbol: ?OnCreatePreviewFrame@CDocument@@UEAAHXZ
extern "C" int MS_ABI impl__OnCreatePreviewFrame_CDocument__UEAAHXZ(CDocument* pThis) {
    if (!pThis) {
        return FALSE;
    }
    return !pThis->m_viewList.IsEmpty();
}
// Symbol: ?OnDocumentEvent@CDocument@@UEAAXW4DocumentEvent@1@@Z
extern "C" void MS_ABI impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z(CDocument* pThis, int eventId) { if (pThis) pThis->UpdateAllViews(nullptr, static_cast<LPARAM>(eventId), nullptr); }
// Symbol: ?OnFinalRelease@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnFinalRelease_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis && pThis->m_bAutoDelete) delete pThis; }
// Symbol: ?OnIdle@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnIdle_CDocument__UEAAXXZ(CDocument* pThis) { if (pThis) pThis->UpdateAllViews(nullptr, 0, nullptr); }
// Symbol: ?OnRichPreviewUnload@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnRichPreviewUnload_CDocument__UEAAXXZ(CDocument* doc) {
    if (!doc) return;
    doc->SetModifiedFlag(FALSE);
    doc->OnUnloadHandler();
    doc->DeleteContents();
    if (auto* site = std::exchange(doc->m_pPreviewHandlerSite, nullptr)) site->Release();
    if (auto* frame = std::exchange(doc->m_pPreviewFrame, nullptr))
        if (IsWindow(frame->m_hWnd)) ::DestroyWindow(frame->m_hWnd);
    if (auto* stream = std::exchange(doc->m_pStream, nullptr)) stream->Release();
    doc->m_hWndHost = nullptr;
    doc->m_rectHost = CRect(0, 0, 0, 0);
    doc->m_grfMode = 0;
}
// Symbol: ?OnUnloadHandler@CDocument@@UEAAXXZ
extern "C" void MS_ABI impl__OnUnloadHandler_CDocument__UEAAXXZ(CDocument*) {}
// Symbol: ?OnFileSendMail@CDocument@@IEAAXXZ
extern "C" void MS_ABI impl__OnFileSendMail_CDocument__IEAAXXZ(CDocument* pThis) { if (pThis && pThis->GetPathName()[0]) ::ShellExecuteW(nullptr, L"open", pThis->GetPathName(), nullptr, nullptr, SW_SHOWNORMAL); }
// Symbol: ?OnUpdateFileSendMail@CDocument@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateFileSendMail_CDocument__IEAAXPEAVCCmdUI___Z(CDocument* pThis, CCmdUI* ui) { if (ui) impl__Enable_CCmdUI__UEAAXH_Z(ui, pThis && pThis->GetPathName()[0]); }

openmfc::detail::DocumentAdapter* CDocument::GetAdapter() {
    if (!m_pDocumentAdapter) m_pDocumentAdapter = new openmfc::detail::DocumentAdapter(this);
    m_pDocumentAdapter->AddRef();
    return m_pDocumentAdapter;
}
void CDocument::ClearPathName() {
    impl__ClearPathName_CDocument__UEAAXXZ(this);
}
void CDocument::OnChangedViewList() {
    impl__OnChangedViewList_CDocument__UEAAXXZ(this);
}
void CDocument::ReportSaveLoadException(LPCWSTR path, CException* error, BOOL saving, UINT prompt) {
    impl__ReportSaveLoadException_CDocument__UEAAXPEB_WPEAVCException__HI_Z(this, path, error, saving, prompt);
}
CFile* CDocument::GetFile(LPCWSTR path, UINT flags, CFileException* error) {
    return impl__GetFile_CDocument__UEAAPEAVCFile__PEB_WIPEAVCFileException___Z(this, path, flags, error);
}
void CDocument::ReleaseFile(CFile* file, BOOL abort) {
    impl__ReleaseFile_CDocument__UEAAXPEAVCFile__H_Z(this, file, abort);
}
void CDocument::OnRichPreviewUnload() {
    impl__OnRichPreviewUnload_CDocument__UEAAXXZ(this);
}
HRESULT CDocument::LoadDocumentFromStream(IStream* stream, DWORD mode) {
    return impl__LoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(this, stream, mode);
}
BOOL CDocument::GetThumbnail(UINT size, HBITMAP* bitmap, int* alphaType) {
    return impl__GetThumbnail_CDocument__UEAAHIPEAPEAUHBITMAP____PEAW4WTS_ALPHATYPE___Z(this, size, bitmap, alphaType);
}
void CDocument::ClearChunkList() {
    impl__ClearChunkList_CDocument__UEAAXXZ(this);
}
BOOL CDocument::SetChunkValue(void* value) {
    return impl__SetChunkValue_CDocument__UEAAHPEAUIFilterChunkValue_ATL___Z(this, value);
}
void CDocument::BeginReadChunks() {
    impl__BeginReadChunks_CDocument__UEAAXXZ(this);
}
BOOL CDocument::ReadNextChunkValue(void** value) {
    return impl__ReadNextChunkValue_CDocument__UEAAHPEAPEAUIFilterChunkValue_ATL___Z(this, value);
}
void CDocument::RemoveChunk(REFGUID set, DWORD id) {
    impl__RemoveChunk_CDocument__UEAAXAEBU_GUID__K_Z(this, &set, id);
}
void* CDocument::FindChunk(REFGUID set, DWORD id) {
    return impl__FindChunk_CDocument__UEAAPEAU__POSITION__AEBU_GUID__K_Z(this, &set, id);
}
void CDocument::OnDocumentEvent(int eventId) {
    impl__OnDocumentEvent_CDocument__UEAAXW4DocumentEvent_1__Z(this, eventId);
}
BOOL CDocument::CanCloseFrame(CFrameWnd* frame) {
    return impl__CanCloseFrame_CDocument__UEAAHPEAVCFrameWnd___Z(this, frame);
}
void CDocument::PreCloseFrame(CFrameWnd* frame) {
    impl__PreCloseFrame_CDocument__UEAAXPEAVCFrameWnd___Z(this, frame);
}
void CDocument::UpdateFrameCounts() {
    impl__UpdateFrameCounts_CDocument__UEAAXXZ(this);
}
HMENU CDocument::GetDefaultMenu() {
    return impl__GetDefaultMenu_CDocument__UEAAPEAUHMENU____XZ(this);
}
HACCEL CDocument::GetDefaultAccelerator() {
    return impl__GetDefaultAccelerator_CDocument__UEAAPEAUHACCEL____XZ(this);
}
void CDocument::OnIdle() {
    impl__OnIdle_CDocument__UEAAXXZ(this);
}
HRESULT CDocument::OnLoadDocumentFromStream(IStream* stream, DWORD mode) {
    return impl__OnLoadDocumentFromStream_CDocument__UEAAJPEAUIStream__K_Z(this, stream, mode);
}
HRESULT CDocument::OnPreviewHandlerQueryFocus(HWND* window) {
    return impl__OnPreviewHandlerQueryFocus_CDocument__UEAAJPEAPEAUHWND_____Z(this, window);
}
HRESULT CDocument::OnPreviewHandlerTranslateAccelerator(MSG* message) {
    return impl__OnPreviewHandlerTranslateAccelerator_CDocument__UEAAJPEAUtagMSG___Z(this, message);
}
BOOL CDocument::OnCreatePreviewFrame() {
    return impl__OnCreatePreviewFrame_CDocument__UEAAHXZ(this);
}
void CDocument::OnUnloadHandler() {
    impl__OnUnloadHandler_CDocument__UEAAXXZ(this);
}
void CDocument::OnDrawThumbnail(CDC& dc, LPRECT rect) {
    impl__OnDrawThumbnail_CDocument__UEAAXAEAVCDC__PEAUtagRECT___Z(this, &dc, rect);
}
CDocument::~CDocument() {
    if (m_pDocTemplate) m_pDocTemplate->CDocTemplate::RemoveDocument(this);
    impl__DisconnectViews_CDocument__QEAAXXZ(this);
    if (m_pStream) m_pStream->Release();
    if (m_spUnkSite) m_spUnkSite->Release();
    if (m_pPreviewHandlerSite) m_pPreviewHandlerSite->Release();
    if (m_bOLELocked) impl__AfxOleUnlockApp__YAXXZ();
    CDocument::ClearChunkList();
    if (m_pDocumentAdapter) {
        m_pDocumentAdapter->document = nullptr;
        m_pDocumentAdapter->Release();
    }
}
int CDocument::OnNewDocument() { return impl__OnNewDocument_CDocument__UEAAHXZ(this); }
int CDocument::OnOpenDocument(const wchar_t* lpszPathName) { return impl__OnOpenDocument_CDocument__UEAAHPEB_W_Z(this, lpszPathName); }
int CDocument::OnSaveDocument(const wchar_t* lpszPathName) { return impl__OnSaveDocument_CDocument__UEAAHPEB_W_Z(this, lpszPathName); }
void CDocument::OnCloseDocument() { impl__OnCloseDocument_CDocument__UEAAXXZ(this); }
void CDocument::DeleteContents() { impl__DeleteContents_CDocument__UEAAXXZ(this); }
void CDocument::SetModifiedFlag(int bModified) { impl__SetModifiedFlag_CDocument__UEAAXH_Z(this, bModified); }
BOOL CDocument::IsModified() { return m_bModified; }
int CDocument::IsModified() const { return impl__IsModified_CDocument__UEBAHXZ(this); }
void CDocument::SetTitle(const wchar_t* lpszTitle) { impl__SetTitle_CDocument__UEAAXPEB_W_Z(this, lpszTitle); }
const wchar_t* CDocument::GetTitle() const { return impl__GetTitle_CDocument__UEBAPEB_WXZ(this); }
void CDocument::SetPathName(const wchar_t* lpszPathName, int bAddToMRU) { impl__SetPathName_CDocument__UEAAXPEB_WH_Z(this, lpszPathName, bAddToMRU); }
const wchar_t* CDocument::GetPathName() const { return impl__GetPathName_CDocument__UEBAPEB_WXZ(this); }
void CDocument::AddView(CView* pView) { impl__AddView_CDocument__UEAAXPEAVCView___Z(this, pView); }
void CDocument::RemoveView(CView* pView) { impl__RemoveView_CDocument__UEAAXPEAVCView___Z(this, pView); }
void* CDocument::GetFirstViewPosition() const { return impl__GetFirstViewPosition_CDocument__UEBAPEAXXZ(this); }
CView* CDocument::GetNextView(void*& pos) const { return impl__GetNextView_CDocument__UEBAPEAVCView__AEAPEAX_Z(this, pos); }
void CDocument::UpdateAllViews(CView* pSender, unsigned long lHint, CObject* pHint) { impl__UpdateAllViews_CDocument__UEAAXPEAVCView__KPEAVCObject___Z(this, pSender, lHint, pHint); }
int CDocument::SaveModified() { return impl__SaveModified_CDocument__UEAAHXZ(this); }
int CDocument::DoSave(const wchar_t* lpszPathName, int bReplace) { return impl__DoSave_CDocument__UEAAHPEB_WH_Z(this, lpszPathName, bReplace); }
int CDocument::DoFileSave() { return impl__DoFileSave_CDocument__UEAAHXZ(this); }
void CDocument::Serialize(CArchive& ar) { impl__Serialize_CDocument__UEAAXAEAVCArchive___Z(this, &ar); }

// The document's five preview interfaces use fixed offsets in the x64 ABI.
// Symbol: ?ContextSensitiveHelp@XOleWindow@CDocument@@UEAAJH@Z
extern "C" long MS_ABI impl__ContextSensitiveHelp_XOleWindow_CDocument__UEAAJH_Z(void* pThisItf, int fEnterMode) {
    (void)pThisItf; (void)fEnterMode;
    return E_NOTIMPL;
}

// Symbol: ?DoPreview@XPreviewHandler@CDocument@@UEAAJXZ
extern "C" long MS_ABI impl__DoPreview_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    CDocument* pThis = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    auto* t = pThis;
    if (t->m_pStream == nullptr) return E_FAIL;
    t->m_bEmbedded = TRUE;
    pThis->OnNewDocument();
    if (!pThis->OnCreatePreviewFrame()) return E_FAIL;

    const long hr = pThis->LoadDocumentFromStream(t->m_pStream, t->m_grfMode);
    t->m_pStream->Release();
    t->m_pStream = nullptr;
    if (hr != S_OK) return hr;

    if (t->m_pPreviewFrame != nullptr) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(t->m_pPreviewFrame, nullptr,
            t->m_rectHost.left, t->m_rectHost.top,
            t->m_rectHost.right - t->m_rectHost.left, t->m_rectHost.bottom - t->m_rectHost.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
        impl__ShowWindow_CWnd__QEAAHH_Z(t->m_pPreviewFrame, SW_SHOW);
    }
    impl__SendInitialUpdate_CDocument__QEAAXXZ(pThis);
    return S_OK;
}

// Symbol: ?GetSite@XObjectWithSite@CDocument@@UEAAJAEBU_GUID@@PEAPEAX@Z
extern "C" long MS_ABI impl__GetSite_XObjectWithSite_CDocument__UEAAJAEBU_GUID__PEAPEAX_Z(
        void* pThisItf, const GUID* riid, void** ppvSite) {
    if (ppvSite == nullptr) return E_POINTER;
    auto* t = DocFromPart(pThisItf, kXObjectWithSiteOffset);
    if (t->m_spUnkSite != nullptr) return t->m_spUnkSite->QueryInterface(*riid, ppvSite);
    *ppvSite = nullptr;
    return E_FAIL;
}

// Symbol: ?GetWindow@XOleWindow@CDocument@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__GetWindow_XOleWindow_CDocument__UEAAJPEAPEAUHWND_____Z(void* pThisItf, HWND* phwnd) {
    if (phwnd == nullptr) return E_INVALIDARG;
    *phwnd = DocFromPart(pThisItf, kXOleWindowOffset)->m_hWndHost;
    return S_OK;
}

// Symbol: ?Initialize@XInitializeWithStream@CDocument@@UEAAJPEAUIStream@@K@Z
extern "C" long MS_ABI impl__Initialize_XInitializeWithStream_CDocument__UEAAJPEAUIStream__K_Z(
        void* pThisItf, IStream* pStream, unsigned long grfMode) {
    if (pStream == nullptr) return E_INVALIDARG;
    CDocument* pThis = DocFromPart(pThisItf, kXInitializeWithStreamOffset);
    auto* t = pThis;
    t->m_bPreviewHandlerMode = TRUE;
    pThis->m_bAutoDelete = FALSE;
    pStream->AddRef();
    if (t->m_pStream) t->m_pStream->Release();
    t->m_pStream = pStream;
    t->m_grfMode = grfMode;
    if (!t->m_bOLELocked) {
        impl__AfxOleLockApp__YAXXZ();
        t->m_bOLELocked = TRUE;
    }
    return S_OK;
}

// Symbol: ?QueryFocus@XPreviewHandler@CDocument@@UEAAJPEAPEAUHWND__@@@Z
extern "C" long MS_ABI impl__QueryFocus_XPreviewHandler_CDocument__UEAAJPEAPEAUHWND_____Z(void* pThisItf, HWND* phwnd) {
    return DocFromPart(pThisItf, kXPreviewHandlerOffset)->OnPreviewHandlerQueryFocus(phwnd);
}

// Symbol: ?SetBackgroundColor@XPreviewHandlerVisuals@CDocument@@UEAAJK@Z
extern "C" long MS_ABI impl__SetBackgroundColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(void* pThisItf, unsigned long color) {
    auto* document = DocFromPart(pThisItf, kXPreviewHandlerVisualsOffset);
    document->m_clrRichPreviewBackColor = color;
    document->OnRichPreviewBackColorChanged();
    return S_OK;
}

// Symbol: ?SetFocus@XPreviewHandler@CDocument@@UEAAJXZ
extern "C" long MS_ABI impl__SetFocus_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    auto* t = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    if (t->m_pPreviewFrame != nullptr && ::IsWindow(t->m_pPreviewFrame->m_hWnd))
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(t->m_pPreviewFrame);
    return S_OK;
}

// Symbol: ?SetFont@XPreviewHandlerVisuals@CDocument@@UEAAJPEBUtagLOGFONTW@@@Z
extern "C" long MS_ABI impl__SetFont_XPreviewHandlerVisuals_CDocument__UEAAJPEBUtagLOGFONTW___Z(void* pThisItf, const LOGFONTW* plf) {
    if (plf == nullptr) return E_POINTER;
    auto* t = DocFromPart(pThisItf, kXPreviewHandlerVisualsOffset);
    HFONT font = ::CreateFontIndirectW(plf);
    if (!font) return E_FAIL;
    t->OnBeforeRichPreviewFontChanged();
    if (t->m_lfRichPreviewFont.GetSafeHandle()) t->m_lfRichPreviewFont.DeleteObject();
    t->m_lfRichPreviewFont.Attach(font);
    t->OnRichPreviewFontChanged();
    return S_OK;
}

// Symbol: ?SetRect@XPreviewHandler@CDocument@@UEAAJPEBUtagRECT@@@Z
extern "C" long MS_ABI impl__SetRect_XPreviewHandler_CDocument__UEAAJPEBUtagRECT___Z(void* pThisItf, const RECT* prc) {
    if (prc == nullptr) return E_INVALIDARG;
    CDocument* pThis = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    auto* t = pThis;
    t->m_rectHost = CRect(prc->left, prc->top, prc->right, prc->bottom);
    if (t->m_pPreviewFrame != nullptr) {
        impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(t->m_pPreviewFrame, nullptr, 0, 0,
            t->m_rectHost.right - t->m_rectHost.left, t->m_rectHost.bottom - t->m_rectHost.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
        impl__UpdateAllViews_CDocument__QEAAXPEAVCView___JPEAVCObject___Z(pThis, nullptr, 0, nullptr);
    }
    return S_OK;
}

// Symbol: ?SetSite@XObjectWithSite@CDocument@@UEAAJPEAUIUnknown@@@Z
extern "C" long MS_ABI impl__SetSite_XObjectWithSite_CDocument__UEAAJPEAUIUnknown___Z(void* pThisItf, IUnknown* punkSite) {
    auto* t = DocFromPart(pThisItf, kXObjectWithSiteOffset);
    if (t->m_spUnkSite != punkSite) {
        if (punkSite != nullptr) punkSite->AddRef();
        IUnknown* pOld = t->m_spUnkSite;
        t->m_spUnkSite = punkSite;
        if (pOld != nullptr) pOld->Release();
    }
    if (t->m_pPreviewHandlerSite != nullptr) {
        t->m_pPreviewHandlerSite->Release();
        t->m_pPreviewHandlerSite = nullptr;
    }
    if (t->m_spUnkSite != nullptr)
        t->m_spUnkSite->QueryInterface(kIID_IPreviewHandlerFrame, reinterpret_cast<void**>(&t->m_pPreviewHandlerSite));
    t->OnRichPreviewSiteChanged();
    return S_OK;
}

// Symbol: ?SetTextColor@XPreviewHandlerVisuals@CDocument@@UEAAJK@Z
extern "C" long MS_ABI impl__SetTextColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(void* pThisItf, unsigned long color) {
    auto* document = DocFromPart(pThisItf, kXPreviewHandlerVisualsOffset);
    document->m_clrRichPreviewTextColor = color;
    document->OnRichPreviewTextColorChanged();
    return S_OK;
}

// Symbol: ?SetWindow@XPreviewHandler@CDocument@@UEAAJPEAUHWND__@@PEBUtagRECT@@@Z
extern "C" long MS_ABI impl__SetWindow_XPreviewHandler_CDocument__UEAAJPEAUHWND____PEBUtagRECT___Z(
        void* pThisItf, HWND hwnd, const RECT* prc) {
    auto* t = DocFromPart(pThisItf, kXPreviewHandlerOffset);
    t->m_hWndHost = hwnd;
    if (prc != nullptr) t->m_rectHost = CRect(prc->left, prc->top, prc->right, prc->bottom);
    return S_OK;
}

// Symbol: ?TranslateAcceleratorW@XPreviewHandler@CDocument@@UEAAJPEAUtagMSG@@@Z
extern "C" long MS_ABI impl__TranslateAcceleratorW_XPreviewHandler_CDocument__UEAAJPEAUtagMSG___Z(void* pThisItf, MSG* pmsg) {
    return DocFromPart(pThisItf, kXPreviewHandlerOffset)->OnPreviewHandlerTranslateAccelerator(pmsg);
}

// Symbol: ?Unload@XPreviewHandler@CDocument@@UEAAJXZ
extern "C" long MS_ABI impl__Unload_XPreviewHandler_CDocument__UEAAJXZ(void* pThisItf) {
    DocFromPart(pThisItf, kXPreviewHandlerOffset)->OnRichPreviewUnload();
    return S_OK;
}

namespace {
const AFX_INTERFACEMAP_ENTRY documentParts[] = {
    { &IID_IInitializeWithStream, kXInitializeWithStreamOffset },
    { &IID_IPreviewHandler, kXPreviewHandlerOffset },
    { &IID_IPreviewHandlerVisuals, kXPreviewHandlerVisualsOffset },
    { &IID_IObjectWithSite, kXObjectWithSiteOffset },
    { &IID_IOleWindow, kXOleWindowOffset },
    { nullptr, static_cast<size_t>(-1) }
};
const AFX_INTERFACEMAP documentMap = { impl__GetThisInterfaceMap_CCmdTarget__KAPEBUAFX_INTERFACEMAP__XZ, documentParts };

template<class Interface, ptrdiff_t Offset>
struct PreviewPart : Interface {
    CDocument* Document() { return DocFromPart(this, Offset); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        return impl__ExternalQueryInterface_CCmdTarget__QEAAKPEBXPEAPEAX_Z(Document(), &id, out);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return impl__ExternalAddRef_CCmdTarget__QEAAKXZ(Document()); }
    ULONG STDMETHODCALLTYPE Release() override { return impl__ExternalRelease_CCmdTarget__QEAAKXZ(Document()); }
};

struct InitializeStream final : PreviewPart<IInitializeWithStream, kXInitializeWithStreamOffset> {
    HRESULT STDMETHODCALLTYPE Initialize(IStream* stream, DWORD mode) override {
        return impl__Initialize_XInitializeWithStream_CDocument__UEAAJPEAUIStream__K_Z(this, stream, mode);
    }
};

struct PreviewHandler final : PreviewPart<IPreviewHandler, kXPreviewHandlerOffset> {
    HRESULT STDMETHODCALLTYPE SetWindow(HWND host, const RECT* rect) override {
        return impl__SetWindow_XPreviewHandler_CDocument__UEAAJPEAUHWND____PEBUtagRECT___Z(this, host, rect);
    }
    HRESULT STDMETHODCALLTYPE SetRect(const RECT* rect) override {
        return impl__SetRect_XPreviewHandler_CDocument__UEAAJPEBUtagRECT___Z(this, rect);
    }
    HRESULT STDMETHODCALLTYPE DoPreview() override { return impl__DoPreview_XPreviewHandler_CDocument__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE Unload() override { return impl__Unload_XPreviewHandler_CDocument__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE SetFocus() override { return impl__SetFocus_XPreviewHandler_CDocument__UEAAJXZ(this); }
    HRESULT STDMETHODCALLTYPE QueryFocus(HWND* window) override {
        return impl__QueryFocus_XPreviewHandler_CDocument__UEAAJPEAPEAUHWND_____Z(this, window);
    }
    HRESULT STDMETHODCALLTYPE TranslateAccelerator(MSG* message) override {
        return impl__TranslateAcceleratorW_XPreviewHandler_CDocument__UEAAJPEAUtagMSG___Z(this, message);
    }
};

struct PreviewVisuals final : PreviewPart<IPreviewHandlerVisuals, kXPreviewHandlerVisualsOffset> {
    HRESULT STDMETHODCALLTYPE SetBackgroundColor(COLORREF color) override {
        return impl__SetBackgroundColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(this, color);
    }
    HRESULT STDMETHODCALLTYPE SetFont(const LOGFONTW* font) override {
        return impl__SetFont_XPreviewHandlerVisuals_CDocument__UEAAJPEBUtagLOGFONTW___Z(this, font);
    }
    HRESULT STDMETHODCALLTYPE SetTextColor(COLORREF color) override {
        return impl__SetTextColor_XPreviewHandlerVisuals_CDocument__UEAAJK_Z(this, color);
    }
};

struct PreviewSite final : PreviewPart<IObjectWithSite, kXObjectWithSiteOffset> {
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override {
        return impl__SetSite_XObjectWithSite_CDocument__UEAAJPEAUIUnknown___Z(this, site);
    }
    HRESULT STDMETHODCALLTYPE GetSite(REFIID id, void** out) override {
        return impl__GetSite_XObjectWithSite_CDocument__UEAAJAEBU_GUID__PEAPEAX_Z(this, &id, out);
    }
};

struct PreviewWindow final : PreviewPart<IOleWindow, kXOleWindowOffset> {
    HRESULT STDMETHODCALLTYPE GetWindow(HWND* window) override {
        return impl__GetWindow_XOleWindow_CDocument__UEAAJPEAPEAUHWND_____Z(this, window);
    }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL enter) override {
        return impl__ContextSensitiveHelp_XOleWindow_CDocument__UEAAJH_Z(this, enter);
    }
};
static_assert(sizeof(InitializeStream) == 8 && sizeof(PreviewHandler) == 8 && sizeof(PreviewVisuals) == 8);
static_assert(sizeof(PreviewSite) == 8 && sizeof(PreviewWindow) == 8);
}

CDocument::CDocument() {
    new (&m_previewInterfaces[0]) InitializeStream;
    new (&m_previewInterfaces[1]) PreviewHandler;
    new (&m_previewInterfaces[2]) PreviewVisuals;
    new (&m_previewInterfaces[3]) PreviewSite;
    new (&m_previewInterfaces[4]) PreviewWindow;
}

const AFX_INTERFACEMAP* CDocument::GetInterfaceMap() const { return &documentMap; }
