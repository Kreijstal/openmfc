#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "detail/CPlexSupport.h"
#include "detail/RecoveryHandler.h"
#include "detail/DocumentRecovery.h"

#include <cstdlib>
#include <cwchar>
#include <new>
#include <shlobj.h>
#include <utility>
#include <vector>

extern "C" unsigned int MS_ABI impl____HashKey_PEB_W__YAIPEB_W_Z(const wchar_t* key);
extern "C" CPlex* MS_ABI impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(CPlex** blocks, size_t count, size_t size);
extern "C" void MS_ABI impl__FreeDataChain_CPlex__QEAAXXZ(CPlex* blocks);
extern "C" HKEY MS_ABI impl__GetAppRegistryKey_CWinApp__QEAAPEAUHKEY____PEAVCAtlTransactionManager_ATL___Z(CWinApp* app, void* transaction);
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(const CWinApp* app);
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(const CWinApp* app, void** position);
extern "C" int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* text, UINT type, UINT help);
extern "C" void MS_ABI impl__AfxAutosaveTimerProc__YAXPEAUHWND____I_KK_Z(HWND window, UINT message, UINT_PTR id, DWORD time);

namespace {
// Bits of m_dwRestartManagerSupportFlags, AFX_RESTART_MANAGER_... in the public headers.
constexpr DWORD AutosaveAtRestart = 0x04;
constexpr DWORD AutosaveAtInterval = 0x08;
constexpr DWORD ReopenPreviousFiles = 0x10;
constexpr DWORD RestoreAutosavedFiles = 0x20;

// AFX_IDS_AUTOSAVE_... in the public headers.
enum : UINT {
    IdsDocumentsFound = 0xF2E4,
    IdsDocumentsAreNewer,
    IdsAskRecover,
    IdsRecoverNote,
    IdsRecover,
    IdsDoNotRecover,
    IdsRecoveredTitle,
};

CString Text(UINT id) {
    CString text;
    text.LoadStringW(id);
    return text;
}

UINT HashOf(const wchar_t* key) { return impl____HashKey_PEB_W__YAIPEB_W_Z(key); }

// HashKey of the public headers for pointers: one step of a multiplicative
// generator modulo 2^31 - 1, computed without overflow.
UINT HashOf(const CDocument* key) {
    constexpr long Modulus = 2147483647, Factor = 16807, Quotient = Modulus / Factor, Rest = Modulus % Factor;
    const auto parts = std::ldiv(static_cast<long>(reinterpret_cast<INT_PTR>(key)), Quotient);
    const long hash = Factor * parts.rem - Rest * parts.quot;
    return static_cast<UINT>(hash < 0 ? hash + Modulus : hash);
}

// CMap of the public headers. Programs reach the maps of the handler from derived
// classes, and the inline code there relies on these members and on CPlex blocks.
template<class Key, class Argument, class Value>
class DocumentMap : public CObject {
public:
    ~DocumentMap() override { RemoveAll(); }

    BOOL IsEmpty() const { return m_nCount == 0; }

    const Value* Find(Argument key) const {
        Entry* const* link = m_pHashTable ? Link(key) : nullptr;
        return link && *link ? &(*link)->value : nullptr;
    }

    // The value of the key, or an empty one.
    Value Get(Argument key) const {
        const Value* value = Find(key);
        return value ? *value : Value{};
    }

    void Set(Argument key, const Value& value) {
        if (!m_pHashTable) m_pHashTable = new Entry*[m_nHashTableSize]{};
        if (Entry* entry = *Link(key)) {
            entry->value = value;
            return;
        }
        if (!m_pFreeList) Grow();
        Entry* entry = m_pFreeList;
        m_pFreeList = entry->next;
        const UINT hash = HashOf(key);
        Entry*& bucket = m_pHashTable[hash % m_nHashTableSize];
        bucket = ::new (entry) Entry{Key(key), value, bucket, hash};
        ++m_nCount;
    }

    void Remove(Argument key) {
        Entry** link = m_pHashTable ? Link(key) : nullptr;
        if (!link || !*link) return;
        Entry* entry = *link;
        *link = entry->next;
        entry->~Entry();
        entry->next = m_pFreeList;
        m_pFreeList = entry;
        if (--m_nCount == 0) RemoveAll();
    }

    void RemoveAll() {
        for (UINT i = 0; m_pHashTable && i < m_nHashTableSize; ++i)
            for (Entry* entry = m_pHashTable[i]; entry;) std::exchange(entry, entry->next)->~Entry();
        delete[] std::exchange(m_pHashTable, nullptr);
        if (CPlex* blocks = std::exchange(m_pBlocks, nullptr)) impl__FreeDataChain_CPlex__QEAAXXZ(blocks);
        m_pFreeList = nullptr;
        m_nCount = 0;
    }

    // A copy, so that a loop over it can change the map or call the program.
    std::vector<std::pair<Key, Value>> Entries() const {
        std::vector<std::pair<Key, Value>> entries;
        for (UINT i = 0; m_pHashTable && i < m_nHashTableSize; ++i)
            for (const Entry* entry = m_pHashTable[i]; entry; entry = entry->next) entries.emplace_back(entry->key, entry->value);
        return entries;
    }

private:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
        UINT hash;
    };

    // The pointer that refers to the entry, or the null pointer at the end of its bucket.
    Entry** Link(Argument key) const {
        const UINT hash = HashOf(key);
        Entry** link = &m_pHashTable[hash % m_nHashTableSize];
        while (*link && ((*link)->hash != hash || (*link)->key != key)) link = &(*link)->next;
        return link;
    }

    void Grow() {
        CPlex* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(&m_pBlocks, m_nBlockSize, sizeof(Entry));
        auto* entries = static_cast<Entry*>(block->data());
        for (INT_PTR i = m_nBlockSize; i--; m_pFreeList = &entries[i]) entries[i].next = m_pFreeList;
    }

    Entry** m_pHashTable = nullptr;
    UINT m_nHashTableSize = 17;
    INT_PTR m_nCount = 0;
    Entry* m_pFreeList = nullptr;
    CPlex* m_pBlocks = nullptr;
    INT_PTR m_nBlockSize = 10;
};

template<class Value>
using NameMap = DocumentMap<CString, const wchar_t*, Value>;
template<class Value>
using PointerMap = DocumentMap<CDocument*, CDocument*, Value>;

bool FileExists(const CString& path) {
    return ::GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

// New documents are listed with their title, the others with their path.
bool IsPath(const CString& name) {
    return std::wcspbrk(name, L"\\/:") != nullptr;
}

CString Extension(const CString& name) {
    const int period = name.ReverseFind(L'.');
    return period < 0 ? CString() : name.Mid(period);
}

CString WithoutExtension(const CString& name) {
    const int period = name.ReverseFind(L'.');
    return period <= 0 ? name : name.Left(period);
}

template<class Visitor>
void ForEachTemplate(Visitor visit) {
    const CWinApp* app = AfxGetApp();
    void* position = app ? impl__GetFirstDocTemplatePosition_CWinApp__QEBAPEAU__POSITION__XZ(app) : nullptr;
    while (position)
        if (auto* entry = impl__GetNextDocTemplate_CWinApp__QEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(app, &position)) visit(entry);
}

CString FilterExtension(const CDocTemplate* type) {
    CString extension;
    type->GetDocString(extension, 4 /* CDocTemplate::filterExt */);
    return extension;
}

// A new document with the title and of the type that the name in the list tells.
CDocument* CreateUntitled(const CString& name) {
    const CString extension = Extension(name);
    CDocTemplate* first = nullptr;
    CDocTemplate* match = nullptr;
    ForEachTemplate([&](CDocTemplate* type) {
        if (!first) first = type;
        if (!match && !extension.IsEmpty() && FilterExtension(type).CompareNoCase(extension) == 0) match = type;
    });
    if (!match) match = first;
    CDocument* document = match ? match->OpenDocumentFile(nullptr, FALSE, TRUE) : nullptr;
    if (document) document->SetTitle(WithoutExtension(name));
    return document;
}

// Hides the changes of the main window while a document replaces another one.
class RedrawLock {
public:
    RedrawLock() : m_window(AfxGetMainWnd()) {
        if (m_window) ::SendMessageW(m_window->GetSafeHwnd(), WM_SETREDRAW, FALSE, 0);
    }
    ~RedrawLock() {
        if (!m_window) return;
        ::SendMessageW(m_window->GetSafeHwnd(), WM_SETREDRAW, TRUE, 0);
        ::RedrawWindow(m_window->GetSafeHwnd(), nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
    RedrawLock(const RedrawLock&) = delete;
    RedrawLock& operator=(const RedrawLock&) = delete;

private:
    CWnd* m_window;
};

// The key of the application, which holds a key with the list of each instance.
class AppKey {
public:
    AppKey() {
        if (auto* app = AfxGetApp())
            m_key = impl__GetAppRegistryKey_CWinApp__QEAAPEAUHKEY____PEAVCAtlTransactionManager_ATL___Z(app, nullptr);
    }
    ~AppKey() {
        if (m_key) ::RegCloseKey(m_key);
    }
    AppKey(const AppKey&) = delete;
    AppKey& operator=(const AppKey&) = delete;
    operator HKEY() const { return m_key; }

private:
    HKEY m_key = nullptr;
};
}

// The virtual functions are in the order of the public header.
class CDataRecoveryHandler : public CObject {
public:
    CDataRecoveryHandler(DWORD flags, int interval) : m_dwRestartManagerSupportFlags(flags), m_nAutosaveInterval(interval) {}
    ~CDataRecoveryHandler() override;

    virtual BOOL Initialize();
    virtual int GetAutosaveInterval() const { return m_nAutosaveInterval; }
    virtual void SetAutosaveInterval(int interval);
    virtual CString GetAutosavePath() const { return m_strAutosavePath; }
    virtual void SetAutosavePath(const CString& path) { m_strAutosavePath = path; }
    virtual CString GetRestartIdentifier() const { return m_strRestartIdentifier; }
    virtual void SetRestartIdentifier(const CString& identifier) { m_strRestartIdentifier = identifier; }
    virtual BOOL GetSaveDocumentInfoOnIdle() const { return m_bSaveDocumentInfoOnIdle; }
    virtual void SetSaveDocumentInfoOnIdle(BOOL save) { m_bSaveDocumentInfoOnIdle = save; }
    virtual BOOL GetShutdownByRestartManager() const { return m_bShutdownByRestartManager; }
    virtual void SetShutdownByRestartManager(BOOL shutdown) { m_bShutdownByRestartManager = shutdown; }
    virtual BOOL SaveOpenDocumentList();
    virtual BOOL ReadOpenDocumentList();
    virtual BOOL AutosaveDocumentInfo(CDocument* document, BOOL modifiedAfterwards = TRUE);
    virtual BOOL AutosaveAllDocumentInfo();
    virtual BOOL CreateDocumentInfo(CDocument* document);
    virtual BOOL UpdateDocumentInfo(CDocument* document);
    virtual BOOL RemoveDocumentInfo(CDocument* document);
    virtual BOOL DeleteAutosavedFile(const CString& path);
    virtual BOOL DeleteAllAutosavedFiles();
    virtual BOOL ReopenPreviousDocuments();
    virtual void QueryRestoreAutosavedDocuments();
    virtual BOOL RestoreAutosavedDocuments();
    virtual CString GetDocumentListName(CDocument* document) const;
    virtual CString GenerateAutosaveFileName(const CString& documentName) const;
    virtual CString GetRecoveredDocumentTitle(const CString& title) const;
    virtual CString GetNormalDocumentTitle(CDocument* document) const;

private:
    bool Supports(DWORD flags) const { return (m_dwRestartManagerSupportFlags & flags) != 0; }
    void StartTimer();
    void Enter(CDocument* document);
    void Forget(CDocument* document);
    void Restore(const CString& name, const CString& autosave);

    NameMap<CString> m_mapDocNameToAutosaveName;
    NameMap<CDocument*> m_mapDocNameToDocumentPtr;
    NameMap<bool> m_mapDocNameToRestoreBool;
    PointerMap<CString> m_mapDocumentPtrToDocName;
    PointerMap<CString> m_mapDocumentPtrToDocTitle;
    CStringList m_lstAutosavesToDelete;
    CString m_strAutosavePath;
    CString m_strRestartIdentifier;
    DWORD m_dwRestartManagerSupportFlags;
    int m_nAutosaveInterval;
    BOOL m_bSaveDocumentInfoOnIdle = FALSE;
    BOOL m_bShutdownByRestartManager = FALSE;
    BOOL m_bRestoringPreviousOpenDocs = FALSE;
    UINT_PTR m_nTimerID = 0;
};
static_assert(sizeof(CDataRecoveryHandler) == 392);

CDataRecoveryHandler::~CDataRecoveryHandler() {
    if (m_nTimerID) ::KillTimer(nullptr, m_nTimerID);
    while (!m_lstAutosavesToDelete.IsEmpty()) ::DeleteFileW(m_lstAutosavesToDelete.RemoveHead());
}

BOOL CDataRecoveryHandler::Initialize() {
    if (!Supports(AutosaveAtRestart | AutosaveAtInterval)) return TRUE;
    PWSTR folder = nullptr;
    const HRESULT result = ::SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &folder);
    const CString path(SUCCEEDED(result) ? folder : L"");
    ::CoTaskMemFree(folder);
    if (FAILED(result)) return FALSE;
    SetAutosavePath(path);
    if (Supports(AutosaveAtInterval)) StartTimer();
    return TRUE;
}

// Starts the timer, or changes the interval of the running one.
void CDataRecoveryHandler::StartTimer() {
    m_nTimerID = ::SetTimer(nullptr, m_nTimerID, GetAutosaveInterval(), &impl__AfxAutosaveTimerProc__YAXPEAUHWND____I_KK_Z);
}

void CDataRecoveryHandler::SetAutosaveInterval(int interval) {
    m_nAutosaveInterval = interval;
    StartTimer();
}

BOOL CDataRecoveryHandler::SaveOpenDocumentList() {
    if (m_mapDocNameToAutosaveName.IsEmpty()) return TRUE;
    const AppKey app;
    HKEY list = nullptr;
    const CString identifier = GetRestartIdentifier();
    if (!app || ::RegCreateKeyExW(app, identifier, 0, nullptr, 0, KEY_READ | KEY_WRITE, nullptr, &list, nullptr) != ERROR_SUCCESS)
        return FALSE;
    for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries()) {
        const auto* data = reinterpret_cast<const BYTE*>(autosave.GetString());
        ::RegSetValueExW(list, name, 0, REG_SZ, data, (autosave.GetLength() + 1) * sizeof(wchar_t));
    }
    ::RegCloseKey(list);
    return TRUE;
}

// The list is removed from the registry, because only one instance may reopen it.
BOOL CDataRecoveryHandler::ReadOpenDocumentList() {
    const AppKey app;
    HKEY list = nullptr;
    if (!app || ::RegOpenKeyExW(app, GetRestartIdentifier(), 0, KEY_READ | KEY_WRITE, &list) != ERROR_SUCCESS) return FALSE;
    BOOL found = FALSE;
    for (DWORD index = 0;; ++index) {
        wchar_t name[MAX_PATH];
        DWORD length = MAX_PATH;
        if (::RegEnumValueW(list, index, name, &length, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
        wchar_t autosave[MAX_PATH];
        DWORD bytes = sizeof(autosave);
        constexpr DWORD Strings = RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND;
        if (::RegGetValueW(list, nullptr, name, Strings, nullptr, autosave, &bytes) != ERROR_SUCCESS) continue;
        m_mapDocNameToAutosaveName.Set(name, autosave);
        found = TRUE;
    }
    ::RegCloseKey(list);
    ::RegDeleteKeyW(app, GetRestartIdentifier());
    return found;
}

// Saves a modified document beside its own file. The document counts as modified
// afterwards, unless the program is about to end.
BOOL CDataRecoveryHandler::AutosaveDocumentInfo(CDocument* document, BOOL modifiedAfterwards) {
    if (!document || !Supports(AutosaveAtRestart | AutosaveAtInterval)) return FALSE;
    const CString* known = m_mapDocumentPtrToDocName.Find(document);
    const CString name = known ? *known : GetDocumentListName(document);
    if (!known) m_mapDocumentPtrToDocName.Set(document, name);
    const bool listed = m_mapDocNameToAutosaveName.Find(name) != nullptr;
    if (!listed) m_mapDocNameToAutosaveName.Set(name, CString());

    if (document->IsModified()) {
        const CString path = GenerateAutosaveFileName(name);
        if (document->DoSave(path, FALSE)) {
            const CString previous = m_mapDocNameToAutosaveName.Get(name);
            if (previous != path) DeleteAutosavedFile(previous);
            m_mapDocNameToAutosaveName.Set(name, path);
            document->SetModifiedFlag(modifiedAfterwards);
        }
    } else if (listed) {
        DeleteAutosavedFile(m_mapDocNameToAutosaveName.Get(name));
        m_mapDocNameToAutosaveName.Set(name, CString());
    }
    return TRUE;
}

BOOL CDataRecoveryHandler::AutosaveAllDocumentInfo() {
    if (!Supports(AutosaveAtRestart | AutosaveAtInterval)) return TRUE;
    BOOL saved = TRUE;
    ForEachTemplate([&](CDocTemplate* type) {
        for (void* position = type->GetFirstDocPosition(); position;)
            if (!AutosaveDocumentInfo(type->GetNextDoc(position), FALSE)) saved = FALSE;
    });
    return saved;
}

void CDataRecoveryHandler::Enter(CDocument* document) {
    const CString name = GetDocumentListName(document);
    m_mapDocNameToAutosaveName.Set(name, CString());
    m_mapDocumentPtrToDocName.Set(document, name);
}

void CDataRecoveryHandler::Forget(CDocument* document) {
    if (const CString* known = m_mapDocumentPtrToDocName.Find(document)) {
        const CString name = *known;
        DeleteAutosavedFile(m_mapDocNameToAutosaveName.Get(name));
        m_mapDocNameToAutosaveName.Remove(name);
        m_mapDocNameToDocumentPtr.Remove(name);
        m_mapDocumentPtrToDocName.Remove(document);
    }
    m_mapDocumentPtrToDocTitle.Remove(document);
}

BOOL CDataRecoveryHandler::CreateDocumentInfo(CDocument* document) {
    if (!document || !Supports(ReopenPreviousFiles) || m_bRestoringPreviousOpenDocs) return TRUE;
    Forget(document);
    Enter(document);
    return TRUE;
}

BOOL CDataRecoveryHandler::UpdateDocumentInfo(CDocument* document) {
    if (!document || !Supports(ReopenPreviousFiles)) return TRUE;
    RemoveDocumentInfo(document);
    Enter(document);
    return TRUE;
}

BOOL CDataRecoveryHandler::RemoveDocumentInfo(CDocument* document) {
    if (Supports(ReopenPreviousFiles)) Forget(document);
    return TRUE;
}

BOOL CDataRecoveryHandler::DeleteAutosavedFile(const CString& path) {
    if (!path.IsEmpty() && !::DeleteFileW(path)) m_lstAutosavesToDelete.AddTail(path);
    return TRUE;
}

BOOL CDataRecoveryHandler::DeleteAllAutosavedFiles() {
    for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries()) {
        if (autosave.IsEmpty()) continue;
        DeleteAutosavedFile(autosave);
        m_mapDocNameToAutosaveName.Set(name, CString());
    }
    return TRUE;
}

BOOL CDataRecoveryHandler::ReopenPreviousDocuments() {
    m_mapDocNameToDocumentPtr.RemoveAll();
    CWinApp* app = AfxGetApp();
    if (!app || !Supports(ReopenPreviousFiles)) return FALSE;
    BOOL reopened = FALSE;
    m_bRestoringPreviousOpenDocs = TRUE;
    for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries()) {
        CDocument* document = IsPath(name) ? app->OpenDocumentFile(name, TRUE) : CreateUntitled(name);
        m_mapDocNameToDocumentPtr.Set(name, document);
        if (document) reopened = TRUE;
    }
    m_bRestoringPreviousOpenDocs = FALSE;
    return reopened;
}

void CDataRecoveryHandler::QueryRestoreAutosavedDocuments() {
    const CString found = Text(IdsDocumentsFound) + L"\r\n" + Text(IdsDocumentsAreNewer);
    const CString question = Text(IdsAskRecover);
    const CString note = Text(IdsRecoverNote);
    bool restore;
    if (CTaskDialog::IsSupported()) {
        const CWinApp* app = AfxGetApp();
        CTaskDialog dialog(question, found, CString(app ? app->m_pszAppName : L""), IdsRecover, IdsDoNotRecover, 0, TDF_USE_COMMAND_LINKS, note);
        restore = dialog.DoModal() == IdsRecover;
    } else {
        const wchar_t gap[] = L"\r\n\r\n";
        const CString text = found + gap + question + gap + note;
        restore = impl__AfxMessageBox__YAHPEB_WII_Z(text, MB_YESNO, 0) == IDYES;
    }
    for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries())
        if (!autosave.IsEmpty()) m_mapDocNameToRestoreBool.Set(name, restore);
}

// Opens the autosaved file in the place of the document with this name.
void CDataRecoveryHandler::Restore(const CString& name, const CString& autosave) {
    CWinApp* app = AfxGetApp();
    CDocument* document;
    CString title;
    {
        const RedrawLock lock;
        document = app ? app->OpenDocumentFile(autosave, FALSE) : nullptr;
        if (!document) return;
        if (IsPath(name)) {
            document->SetPathName(name, FALSE);
        } else {
            document->ClearPathName();
            document->SetTitle(WithoutExtension(name));
        }
        title = document->GetTitle();
        m_mapDocumentPtrToDocName.Set(document, GetDocumentListName(document));
        m_mapDocumentPtrToDocTitle.Set(document, title);
        CDocument* previous = m_mapDocNameToDocumentPtr.Get(name);
        if (previous && previous != document) previous->OnCloseDocument();
        document->SetModifiedFlag(TRUE);
    }
    document->SetTitle(GetRecoveredDocumentTitle(title));
}

BOOL CDataRecoveryHandler::RestoreAutosavedDocuments() {
    if (Supports(ReopenPreviousFiles) && Supports(RestoreAutosavedFiles)) {
        m_bRestoringPreviousOpenDocs = TRUE;
        bool any = false;
        for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries())
            any = any || (!autosave.IsEmpty() && FileExists(autosave));
        m_mapDocNameToRestoreBool.RemoveAll();
        if (any) QueryRestoreAutosavedDocuments();
        for (const auto& [name, autosave] : m_mapDocNameToAutosaveName.Entries()) {
            if (autosave.IsEmpty() || !FileExists(autosave)) continue;
            // An override of the question may leave out documents. They are restored.
            const bool* restore = m_mapDocNameToRestoreBool.Find(name);
            if (!restore || *restore) {
                Restore(name, autosave);
            } else {
                DeleteAutosavedFile(autosave);
                m_mapDocNameToAutosaveName.Set(name, CString());
            }
        }
        m_bRestoringPreviousOpenDocs = FALSE;
    }
    m_mapDocNameToDocumentPtr.RemoveAll();
    m_mapDocNameToRestoreBool.RemoveAll();
    return TRUE;
}

// The path, or the title with the extension of its type. A type can have several
// extensions (".one;.two"), and the first one counts.
CString CDataRecoveryHandler::GetDocumentListName(CDocument* document) const {
    if (!document) return CString();
    CString name = document->GetPathName();
    if (!name.IsEmpty()) return name;
    name = document->GetTitle();
    if (const auto* type = document->GetDocTemplate()) {
        const CString extensions = FilterExtension(type);
        const int end = extensions.Find(L';');
        name += end < 0 ? extensions : extensions.Left(end);
    }
    return name;
}

// The name of the document after a new GUID keeps the files apart and the type known.
CString CDataRecoveryHandler::GenerateAutosaveFileName(const CString& documentName) const {
    GUID guid{};
    ::CoCreateGuid(&guid);
    CString path;
    path.Format(L"%s\\%08lX%04X%04x%02X%02X%02X%02X%02X%02X%02X%02X.%s", GetAutosavePath().GetString(), guid.Data1, guid.Data2,
                guid.Data3, guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3], guid.Data4[4], guid.Data4[5],
                guid.Data4[6], guid.Data4[7], documentName.Mid(documentName.ReverseFind(L'\\') + 1).GetString());
    return path;
}

CString CDataRecoveryHandler::GetRecoveredDocumentTitle(const CString& title) const {
    CString recovered;
    recovered.Format(Text(IdsRecoveredTitle), title.GetString());
    return recovered;
}

CString CDataRecoveryHandler::GetNormalDocumentTitle(CDocument* document) const {
    return m_mapDocumentPtrToDocTitle.Get(document);
}

// Symbol: ??0CDataRecoveryHandler@@QEAA@KH@Z
extern "C" void* MS_ABI impl___0CDataRecoveryHandler__QEAA_KH_Z(CDataRecoveryHandler* pThis, DWORD dwRestartManagerSupportFlags, int nAutosaveInterval) {
    return new (pThis) CDataRecoveryHandler(dwRestartManagerSupportFlags, nAutosaveInterval);
}

// Symbol: ??1CDataRecoveryHandler@@UEAA@XZ
extern "C" void MS_ABI impl___1CDataRecoveryHandler__UEAA_XZ(CDataRecoveryHandler* pThis) {
    pThis->CDataRecoveryHandler::~CDataRecoveryHandler();
}

// Symbol: ?Initialize@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__Initialize_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::Initialize();
}

// Symbol: ?SetAutosaveInterval@CDataRecoveryHandler@@UEAAXH@Z
extern "C" void MS_ABI impl__SetAutosaveInterval_CDataRecoveryHandler__UEAAXH_Z(CDataRecoveryHandler* pThis, int nAutosaveInterval) {
    pThis->CDataRecoveryHandler::SetAutosaveInterval(nAutosaveInterval);
}

// Symbol: ?SaveOpenDocumentList@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__SaveOpenDocumentList_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::SaveOpenDocumentList();
}

// Symbol: ?ReadOpenDocumentList@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__ReadOpenDocumentList_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::ReadOpenDocumentList();
}

// Symbol: ?AutosaveDocumentInfo@CDataRecoveryHandler@@UEAAHPEAVCDocument@@H@Z
extern "C" int MS_ABI impl__AutosaveDocumentInfo_CDataRecoveryHandler__UEAAHPEAVCDocument__H_Z(CDataRecoveryHandler* pThis, CDocument* pDocument, int bResetModifiedFlag) {
    return pThis->CDataRecoveryHandler::AutosaveDocumentInfo(pDocument, bResetModifiedFlag);
}

// Symbol: ?AutosaveAllDocumentInfo@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__AutosaveAllDocumentInfo_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::AutosaveAllDocumentInfo();
}

// Symbol: ?CreateDocumentInfo@CDataRecoveryHandler@@UEAAHPEAVCDocument@@@Z
extern "C" int MS_ABI impl__CreateDocumentInfo_CDataRecoveryHandler__UEAAHPEAVCDocument___Z(CDataRecoveryHandler* pThis, CDocument* pDocument) {
    return pThis->CDataRecoveryHandler::CreateDocumentInfo(pDocument);
}

// Symbol: ?UpdateDocumentInfo@CDataRecoveryHandler@@UEAAHPEAVCDocument@@@Z
extern "C" int MS_ABI impl__UpdateDocumentInfo_CDataRecoveryHandler__UEAAHPEAVCDocument___Z(CDataRecoveryHandler* pThis, CDocument* pDocument) {
    return pThis->CDataRecoveryHandler::UpdateDocumentInfo(pDocument);
}

// Symbol: ?RemoveDocumentInfo@CDataRecoveryHandler@@UEAAHPEAVCDocument@@@Z
extern "C" int MS_ABI impl__RemoveDocumentInfo_CDataRecoveryHandler__UEAAHPEAVCDocument___Z(CDataRecoveryHandler* pThis, CDocument* pDocument) {
    return pThis->CDataRecoveryHandler::RemoveDocumentInfo(pDocument);
}

// Symbol: ?DeleteAutosavedFile@CDataRecoveryHandler@@UEAAHAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__DeleteAutosavedFile_CDataRecoveryHandler__UEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CDataRecoveryHandler* pThis, const CString* strAutosavedFile) {
    return pThis->CDataRecoveryHandler::DeleteAutosavedFile(*strAutosavedFile);
}

// Symbol: ?DeleteAllAutosavedFiles@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__DeleteAllAutosavedFiles_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::DeleteAllAutosavedFiles();
}

// Symbol: ?ReopenPreviousDocuments@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__ReopenPreviousDocuments_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::ReopenPreviousDocuments();
}

// Symbol: ?QueryRestoreAutosavedDocuments@CDataRecoveryHandler@@UEAAXXZ
extern "C" void MS_ABI impl__QueryRestoreAutosavedDocuments_CDataRecoveryHandler__UEAAXXZ(CDataRecoveryHandler* pThis) {
    pThis->CDataRecoveryHandler::QueryRestoreAutosavedDocuments();
}

// Symbol: ?RestoreAutosavedDocuments@CDataRecoveryHandler@@UEAAHXZ
extern "C" int MS_ABI impl__RestoreAutosavedDocuments_CDataRecoveryHandler__UEAAHXZ(CDataRecoveryHandler* pThis) {
    return pThis->CDataRecoveryHandler::RestoreAutosavedDocuments();
}

// Symbol: ?GetDocumentListName@CDataRecoveryHandler@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCDocument@@@Z
extern "C" CString* MS_ABI impl__GetDocumentListName_CDataRecoveryHandler__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCDocument___Z(const CDataRecoveryHandler* pThis, CString* pRet, CDocument* pDocument) {
    return new (pRet) CString(pThis->CDataRecoveryHandler::GetDocumentListName(pDocument));
}

// Symbol: ?GenerateAutosaveFileName@CDataRecoveryHandler@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBV23@@Z
extern "C" CString* MS_ABI impl__GenerateAutosaveFileName_CDataRecoveryHandler__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBV23__Z(const CDataRecoveryHandler* pThis, CString* pRet, const CString* strDocumentName) {
    return new (pRet) CString(pThis->CDataRecoveryHandler::GenerateAutosaveFileName(*strDocumentName));
}

// Symbol: ?GetRecoveredDocumentTitle@CDataRecoveryHandler@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBV23@@Z
extern "C" CString* MS_ABI impl__GetRecoveredDocumentTitle_CDataRecoveryHandler__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEBV23__Z(const CDataRecoveryHandler* pThis, CString* pRet, const CString* strDocumentTitle) {
    return new (pRet) CString(pThis->CDataRecoveryHandler::GetRecoveredDocumentTitle(*strDocumentTitle));
}

// Symbol: ?GetNormalDocumentTitle@CDataRecoveryHandler@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCDocument@@@Z
extern "C" CString* MS_ABI impl__GetNormalDocumentTitle_CDataRecoveryHandler__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCDocument___Z(const CDataRecoveryHandler* pThis, CString* pRet, CDocument* pDocument) {
    return new (pRet) CString(pThis->CDataRecoveryHandler::GetNormalDocumentTitle(pDocument));
}

namespace openmfc::detail::recovery {
CDataRecoveryHandler* Create(DWORD flags, int interval) {
    auto* handler = new CDataRecoveryHandler(flags, interval);
    handler->Initialize();
    return handler;
}
void SetRestartIdentifier(CDataRecoveryHandler* handler, const CString& identifier) {
    handler->SetRestartIdentifier(identifier);
}
void SetSaveOnIdle(CDataRecoveryHandler* handler, BOOL value) {
    handler->SetSaveDocumentInfoOnIdle(value);
}
void SetShutdownByRestartManager(CDataRecoveryHandler* handler, BOOL value) {
    handler->SetShutdownByRestartManager(value);
}
BOOL SaveDocuments(CDataRecoveryHandler* handler) {
    return handler->SaveOpenDocumentList();
}
BOOL Restart(CDataRecoveryHandler* handler) {
    if (!handler->ReadOpenDocumentList()) return FALSE;
    const BOOL reopened = handler->ReopenPreviousDocuments();
    handler->RestoreAutosavedDocuments();
    return reopened;
}

namespace {
CDataRecoveryHandler* Handler() {
    CWinApp* app = AfxGetApp();
    return app ? Current(app) : nullptr;
}
}
void DocumentOpened(CDocument* document) {
    if (auto* handler = Handler()) handler->CreateDocumentInfo(document);
}
void DocumentSaved(CDocument* document) {
    if (auto* handler = Handler()) handler->UpdateDocumentInfo(document);
}
void DocumentClosed(CDocument* document) {
    // The next start opens the documents again that the restart manager has closed.
    auto* handler = Handler();
    if (handler && !handler->GetShutdownByRestartManager()) handler->RemoveDocumentInfo(document);
}
void DocumentIdle(CDocument* document) {
    auto* handler = Handler();
    if (!handler || !handler->GetSaveDocumentInfoOnIdle()) return;
    handler->AutosaveDocumentInfo(document, TRUE);
}
bool IsShutdown() {
    auto* handler = Handler();
    return handler && handler->GetShutdownByRestartManager();
}
}
