// Documents with OLE items: saving, copying and loading compound files, storages of
// a container that fail, and documents that other programs find by a moniker.
#include <afxwin.h>
#include <afxole.h>
#include <atlbase.h>
#include <cstdio>
#include <functional>
#include <initializer_list>
#include <string>
#include <vector>

int g_checks = 0, g_failures = 0;
void Check(bool ok, const char* text, int line) {
    ++g_checks;
    if (ok) return;
    ++g_failures;
    printf("FAILED line %d: %s\n", line, text);
}
#define CHECK(expression) Check(!!(expression), #expression, __LINE__)

const CLSID kObjectClass = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x3a, 0x11}};
const CLSID kDocumentClass = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x3a, 0x12}};

int g_answer = IDNO, g_asked = 0;
struct TestApp : CWinApp {
    int DoMessageBox(LPCTSTR, UINT, UINT) override { ++g_asked; return g_answer; }
    void AddToRecentFileList(LPCTSTR) override {}
} g_app;

// An object with one number. A program would get it from a server.
struct Object : IOleObject, IPersistStorage, IViewObject2 {
    LONG refs = 1;
    int value = 0;
    bool dirty = false;
    int completed = 0;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid == IID_IUnknown || iid == IID_IOleObject) *object = static_cast<IOleObject*>(this);
        else if (iid == IID_IPersist || iid == IID_IPersistStorage) *object = static_cast<IPersistStorage*>(this);
        else if (iid == IID_IViewObject || iid == IID_IViewObject2) *object = static_cast<IViewObject2*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override {
        const ULONG left = --refs;
        if (!left) delete this;
        return left;
    }
    STDMETHODIMP GetClassID(CLSID* id) override { *id = kObjectClass; return S_OK; }
    STDMETHODIMP IsDirty() override { return dirty ? S_OK : S_FALSE; }
    STDMETHODIMP InitNew(IStorage*) override { return S_OK; }
    STDMETHODIMP Load(IStorage* storage) override {
        CComPtr<IStream> stream;
        const HRESULT result = storage->OpenStream(L"Number", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream);
        return FAILED(result) ? result : stream->Read(&value, sizeof value, nullptr);
    }
    STDMETHODIMP Save(IStorage* storage, BOOL) override {
        CComPtr<IStream> stream;
        const HRESULT result = storage->CreateStream(L"Number", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream);
        return FAILED(result) ? result : stream->Write(&value, sizeof value, nullptr);
    }
    STDMETHODIMP SaveCompleted(IStorage*) override { ++completed; return S_OK; }
    STDMETHODIMP HandsOffStorage() override { return S_OK; }
    STDMETHODIMP SetClientSite(IOleClientSite*) override { return S_OK; }
    STDMETHODIMP GetClientSite(IOleClientSite** site) override { *site = nullptr; return S_OK; }
    STDMETHODIMP SetHostNames(LPCOLESTR, LPCOLESTR) override { return S_OK; }
    STDMETHODIMP Close(DWORD) override { return S_OK; }
    STDMETHODIMP SetMoniker(DWORD, IMoniker*) override { return S_OK; }
    STDMETHODIMP GetMoniker(DWORD, DWORD, IMoniker** moniker) override { *moniker = nullptr; return E_NOTIMPL; }
    STDMETHODIMP InitFromData(IDataObject*, BOOL, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetClipboardData(DWORD, IDataObject** data) override { *data = nullptr; return E_NOTIMPL; }
    STDMETHODIMP DoVerb(LONG, LPMSG, IOleClientSite*, LONG, HWND, LPCRECT) override { return S_OK; }
    STDMETHODIMP EnumVerbs(IEnumOLEVERB** verbs) override { *verbs = nullptr; return E_NOTIMPL; }
    STDMETHODIMP Update() override { return S_OK; }
    STDMETHODIMP IsUpToDate() override { return S_OK; }
    STDMETHODIMP GetUserClassID(CLSID* id) override { return GetClassID(id); }
    STDMETHODIMP GetUserType(DWORD, LPOLESTR* type) override { *type = nullptr; return E_NOTIMPL; }
    STDMETHODIMP SetExtent(DWORD, SIZEL*) override { return S_OK; }
    STDMETHODIMP GetExtent(DWORD, SIZEL*) override { return E_NOTIMPL; }
    STDMETHODIMP Advise(IAdviseSink*, DWORD* connection) override { *connection = 1; return S_OK; }
    STDMETHODIMP Unadvise(DWORD) override { return S_OK; }
    STDMETHODIMP EnumAdvise(IEnumSTATDATA** advises) override { *advises = nullptr; return E_NOTIMPL; }
    STDMETHODIMP GetMiscStatus(DWORD, DWORD* status) override { *status = 0; return S_OK; }
    STDMETHODIMP SetColorScheme(LOGPALETTE*) override { return S_OK; }
    STDMETHODIMP Draw(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, HDC, LPCRECTL, LPCRECTL, BOOL(STDMETHODCALLTYPE*)(ULONG_PTR),
                      ULONG_PTR) override { return S_OK; }
    STDMETHODIMP GetColorSet(DWORD, LONG, void*, DVTARGETDEVICE*, HDC, LOGPALETTE** colors) override { *colors = nullptr; return S_FALSE; }
    STDMETHODIMP Freeze(DWORD, LONG, void*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP Unfreeze(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP SetAdvise(DWORD, DWORD, IAdviseSink*) override { return S_OK; }
    STDMETHODIMP GetAdvise(DWORD* aspects, DWORD* flags, IAdviseSink** sink) override {
        if (aspects) *aspects = DVASPECT_CONTENT;
        if (flags) *flags = 0;
        if (sink) *sink = nullptr;
        return S_OK;
    }
    STDMETHODIMP GetExtent(DWORD, LONG, DVTARGETDEVICE*, SIZEL* size) override { *size = {100, 100}; return S_OK; }
};

enum Failure { kNone, kUser, kDiskFull };
int g_failure = kNone;

template<class Base> struct TestDocument : Base {
    using Base::m_bCompoundFile;
    using Base::m_bEmbedded;
    using Base::m_bModified;
    using Base::m_lpRootStg;
    using Base::m_strPathName;
    int value = 0, cleared = 0, reported = 0;
    TestDocument() { this->m_bAutoDelete = FALSE; }
    void DeleteContents() override { ++cleared; value = 0; Base::DeleteContents(); }
    void ReportSaveLoadException(LPCTSTR path, CException* error, BOOL saving, UINT prompt) override {
        ++reported;
        Base::ReportSaveLoadException(path, error, saving, prompt);
    }
    void Serialize(CArchive& archive) override {
        CHECK(archive.m_pDocument == this);
        if (archive.IsStoring()) archive << value;
        else archive >> value;
        if (g_failure == kUser) AfxThrowUserException();
        if (g_failure == kDiskFull) AfxThrowFileException(CFileException::diskFull);
        Base::Serialize(archive);
    }
    void SetRoot(IStorage* storage) {
        if (storage) storage->AddRef();
        if (m_lpRootStg) m_lpRootStg->Release();
        m_lpRootStg = storage;
    }
    int Count() { return static_cast<int>(this->m_docItemList.GetCount()); }
};
using Document = TestDocument<COleDocument>;

class Item : public COleClientItem {
    DECLARE_SERIAL(Item)
public:
    static int commits, failedCommits;
    explicit Item(COleDocument* document = nullptr) : COleClientItem(document) {}
    void Create(int value) {
        m_dwItemNumber = GetNewItemNumber();
        GetItemStorage();
        auto* object = new Object;
        object->value = value;
        m_lpObject = object;
        CHECK(FinishCreate(S_OK));
    }
    Object* Get() { return static_cast<Object*>(m_lpObject); }
    // The class of the object is not registered, so the item loads it itself.
    void ReadItem(CArchive&) override {
        auto* document = static_cast<Document*>(GetDocument());
        wchar_t name[256];
        GetItemName(name);
        CHECK(document->m_lpRootStg->OpenStorage(name, nullptr, STGM_TRANSACTED | STGM_READWRITE | STGM_SHARE_EXCLUSIVE,
                                                 nullptr, 0, &m_lpStorage) == S_OK);
        auto* object = new Object;
        m_lpObject = object;
        CHECK(m_lpStorage && object->Load(m_lpStorage) == S_OK);
    }
    void CommitItem(BOOL success) override {
        ++(success ? commits : failedCommits);
        COleClientItem::CommitItem(success);
    }
};
int Item::commits = 0, Item::failedCommits = 0;
IMPLEMENT_SERIAL(Item, COleClientItem, 1)

class Note : public CDocItem {
    DECLARE_SERIAL(Note)
public:
    int value = 0;
    void Serialize(CArchive& archive) override {
        CDocItem::Serialize(archive);
        if (archive.IsStoring()) archive << value;
        else archive >> value;
    }
};
IMPLEMENT_SERIAL(Note, CDocItem, 1)

CString g_folder;
CString PathOf(LPCTSTR name) { return g_folder + name; }

CComPtr<IStorage> NewStorage() {
    CComPtr<ILockBytes> bytes;
    CComPtr<IStorage> storage;
    CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes);
    StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &storage);
    return storage;
}
int NumberIn(IStorage* storage, LPCWSTR name) {
    CComPtr<IStream> stream;
    int value = -1;
    if (storage->OpenStream(name, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK)
        stream->Read(&value, sizeof value, nullptr);
    return value;
}
// The number of the document or of an item in a file that no document has open.
int Stored(const CString& path, LPCWSTR item = nullptr) {
    CComPtr<IStorage> file, child;
    if (StgOpenStorage(path, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0, &file) != S_OK) return -2;
    if (!item) return NumberIn(file, L"Contents");
    if (file->OpenStorage(item, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0, &child) != S_OK) return -3;
    return NumberIn(child, L"Number");
}
CString Thrown(const std::function<void()>& action, int* cause = nullptr) {
    try {
        action();
    } catch (CException* error) {
        const CString name(error->GetRuntimeClass()->m_lpszClassName);
        if (cause && error->IsKindOf(RUNTIME_CLASS(CFileException))) *cause = static_cast<CFileException*>(error)->m_cause;
        error->Delete();
        return name;
    }
    return L"nothing";
}

void TestFiles() {
    const CString first = PathOf(L"first.dat"), second = PathOf(L"second.dat"), copy = PathOf(L"copy.dat");
    {
        Document document;
        document.EnableCompoundFile();
        CHECK(!document.m_lpRootStg && document.OnNewDocument() && document.m_lpRootStg);
        auto* one = new Item(&document);
        one->Create(101);
        auto* two = new Item(&document);
        two->Create(102);
        CHECK(document.Count() == 2 && one->m_dwItemNumber != two->m_dwItemNumber && !document.HasBlankItems());

        document.value = 1;
        document.SetModifiedFlag();
        Item::commits = Item::failedCommits = 0;
        CHECK(document.OnSaveDocument(first) && !document.IsModified() && document.m_strPathName == first);
        CHECK(Item::commits == 2 && Item::failedCommits == 0);

        document.value = 2;
        one->Get()->value = 201;
        one->Get()->dirty = true;
        CHECK(document.OnSaveDocument(first));   // again to the same file
        one->Get()->dirty = false;

        // Under another name the first file stays as it was.
        document.value = 3;
        two->Get()->value = 302;
        two->Get()->dirty = true;
        CHECK(document.DoSave(second, TRUE) && document.m_strPathName == second);
        CHECK(Stored(first) == 2 && Stored(first, L"Embedding 1") == 201 && Stored(first, L"Embedding 2") == 102);
        two->Get()->dirty = false;

        // A copy leaves the document at its file, with its changes.
        document.value = 4;
        document.SetModifiedFlag();
        CHECK(document.DoSave(copy, FALSE) && document.IsModified() && document.m_strPathName == second);
        CHECK(Stored(copy) == 4 && Stored(copy, L"Embedding 2") == 302);

        // An item that is gone is not in the file any more.
        one->Delete();
        CHECK(document.Count() == 1 && document.OnSaveDocument(second));
        document.OnCloseDocument();
        CHECK(!document.m_lpRootStg && document.Count() == 0);
    }
    CHECK(Stored(second) == 4 && Stored(second, L"Embedding 1") == -3 && Stored(second, L"Embedding 2") == 302);

    Document document;
    document.EnableCompoundFile();
    CHECK(document.OnOpenDocument(first) && document.value == 2 && document.Count() == 2 && !document.IsModified());
    POSITION position = document.GetStartPosition();
    auto* one = static_cast<Item*>(document.GetNextClientItem(position));
    auto* two = static_cast<Item*>(document.GetNextClientItem(position));
    CHECK(one && one->Get()->value == 201 && two && two->Get()->value == 102 && !position);
    CHECK(one && one->GetDocument() == &document);
    document.OnCloseDocument();
}

void TestFailedFiles() {
    const CString path = PathOf(L"kept.dat"), other = PathOf(L"other.dat");
    Document document;
    document.EnableCompoundFile();
    document.OnNewDocument();
    auto* item = new Item(&document);
    item->Create(7);
    document.value = 1;
    CHECK(document.OnSaveDocument(path));

    for (const int failure : {kUser, kDiskFull}) {
        g_failure = failure;
        g_asked = document.reported = 0;
        document.value = 2;
        document.SetModifiedFlag();
        // The document goes on with its old file; the user hears about it once, or not
        // at all after canceling.
        for (const CString& target : {path, other}) {
            CHECK(!document.OnSaveDocument(target) && document.IsModified());
            CHECK(document.m_lpRootStg && document.m_strPathName == path && document.Count() == 1);
        }
        CHECK(document.reported == 2 && g_asked == (failure == kUser ? 0 : 2));
        g_failure = kNone;
    }
    CHECK(document.OnSaveDocument(path) && !document.IsModified());
    document.OnCloseDocument();
    CHECK(Stored(path) == 2 && Stored(path, L"Embedding 1") == 7);

    // What was read before an error does not stay, and the file is free again.
    g_failure = kUser;
    document.cleared = 0;
    CHECK(!document.OnOpenDocument(path) && document.cleared >= 2 && !document.m_lpRootStg && document.value == 0);
    CHECK(document.IsModified());
    g_failure = kNone;
    CHECK(Stored(path) == 2);
    // The document that could not be read must not replace the file.
    CHECK(!document.OnSaveDocument(path) && Stored(path) == 2);
    CHECK(document.OnOpenDocument(path) && document.value == 2 && document.Count() == 1);
    CHECK(!document.OnOpenDocument(PathOf(L"missing.dat")) && document.Count() == 0 && !document.m_lpRootStg);
    document.OnCloseDocument();
}

// A storage of a container that runs out of space or cannot be written.
struct FailingStorage : IStorage {
    CComPtr<IStorage> storage = NewStorage();
    LONG refs = 1;
    HRESULT create = S_OK, commit = S_OK;
    int commits = 0;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = iid == IID_IUnknown || iid == IID_IStorage ? this : nullptr;
        if (*object) AddRef();
        return *object ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { return --refs; }
    STDMETHODIMP CreateStream(LPCOLESTR name, DWORD mode, DWORD, DWORD, IStream** stream) override {
        *stream = nullptr;
        return FAILED(create) ? create : storage->CreateStream(name, mode, 0, 0, stream);
    }
    STDMETHODIMP OpenStream(LPCOLESTR name, void*, DWORD mode, DWORD, IStream** stream) override {
        return storage->OpenStream(name, nullptr, mode, 0, stream);
    }
    STDMETHODIMP CreateStorage(LPCOLESTR name, DWORD mode, DWORD, DWORD, IStorage** child) override {
        return storage->CreateStorage(name, mode, 0, 0, child);
    }
    STDMETHODIMP OpenStorage(LPCOLESTR name, IStorage*, DWORD mode, SNB, DWORD, IStorage** child) override {
        return storage->OpenStorage(name, nullptr, mode, nullptr, 0, child);
    }
    STDMETHODIMP CopyTo(DWORD count, const IID* ids, SNB names, IStorage* target) override {
        return storage->CopyTo(count, ids, names, target);
    }
    STDMETHODIMP MoveElementTo(LPCOLESTR, IStorage*, LPCOLESTR, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP Commit(DWORD flags) override { ++commits; return FAILED(commit) ? commit : storage->Commit(flags); }
    STDMETHODIMP Revert() override { return storage->Revert(); }
    STDMETHODIMP EnumElements(DWORD, void*, DWORD, IEnumSTATSTG** elements) override {
        return storage->EnumElements(0, nullptr, 0, elements);
    }
    STDMETHODIMP DestroyElement(LPCOLESTR name) override { return storage->DestroyElement(name); }
    STDMETHODIMP RenameElement(LPCOLESTR from, LPCOLESTR to) override { return storage->RenameElement(from, to); }
    STDMETHODIMP SetElementTimes(LPCOLESTR, const FILETIME*, const FILETIME*, const FILETIME*) override { return S_OK; }
    STDMETHODIMP SetClass(REFCLSID id) override { return storage->SetClass(id); }
    STDMETHODIMP SetStateBits(DWORD bits, DWORD mask) override { return storage->SetStateBits(bits, mask); }
    STDMETHODIMP Stat(STATSTG* status, DWORD flags) override { return storage->Stat(status, flags); }
};

void TestEmbedded() {
    FailingStorage storage;
    Document document;
    document.m_bEmbedded = TRUE;
    document.SetRoot(&storage);
    CHECK(document.OnNewDocument() && document.m_lpRootStg == &storage);
    auto* item = new Item(&document);
    document.EnableCompoundFile();
    item->Create(5);
    document.value = 11;
    CHECK(document.OnSaveDocument(nullptr) && NumberIn(storage.storage, L"Contents") == 11 && storage.commits == 1);

    // The container gets the error as an exception, and no message appears.
    g_asked = document.reported = 0;
    int cause = 0;
    document.SetModifiedFlag();
    storage.create = STG_E_ACCESSDENIED;
    CHECK(Thrown([&document] { document.OnSaveDocument(nullptr); }, &cause) == L"CFileException");
    CHECK(cause == CFileException::accessDenied && storage.commits == 1);
    storage.create = S_OK;
    storage.commit = STG_E_MEDIUMFULL;
    Item::failedCommits = 0;
    CHECK(Thrown([&document] { document.OnSaveDocument(nullptr); }) == L"COleException" && Item::failedCommits == 1);
    storage.commit = S_OK;
    CHECK(g_asked == 0 && document.reported == 0 && document.IsModified() && document.m_lpRootStg == &storage);
    CHECK(document.Count() == 1 && item->Get() && item->Get()->value == 5);
    document.value = 12;
    CHECK(document.OnSaveDocument(nullptr) && NumberIn(storage.storage, L"Contents") == 12);
    document.CommitItems(FALSE);

    // A name makes it a document of its own.
    CHECK(document.m_bEmbedded);
    CHECK(document.DoSave(PathOf(L"named.dat"), TRUE) && !document.m_bEmbedded && document.m_lpRootStg != &storage);
    document.OnCloseDocument();
    CHECK(storage.refs == 1 && NumberIn(storage.storage, L"Contents") == 12 && Stored(PathOf(L"named.dat")) == 12);

    // Too little data, no data and a missing stream.
    CComPtr<IStorage> damaged = NewStorage();
    Document reader;
    reader.m_bEmbedded = TRUE;
    reader.SetRoot(damaged);
    CHECK(reader.OnOpenDocument(nullptr) && !reader.IsModified());
    CComPtr<IStream> stream;
    CHECK(damaged->CreateStream(L"Contents", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream) == S_OK);
    stream.Release();
    CHECK(reader.OnOpenDocument(nullptr));
    CHECK(damaged->CreateStream(L"Contents", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &stream) == S_OK);
    stream->Write("abcdef", 6, nullptr);
    stream.Release();
    reader.cleared = 0;
    CHECK(Thrown([&reader] { reader.OnOpenDocument(nullptr); }) == L"CArchiveException");
    CHECK(reader.cleared >= 1 && !reader.m_lpRootStg);
}

void TestItems() {
    Document document;
    auto* note = new Note;
    note->value = 31;
    document.AddItem(note);
    auto* item = new Item(&document);
    CHECK(document.Count() == 2 && note->GetDocument() == &document);
    POSITION position = document.GetStartPosition();
    CHECK(document.GetNextClientItem(position) == item && !position);

    // Only the items with an object belong to the contents.
    document.DeleteContents();
    CHECK(document.Count() == 2);

    // The container asks its objects whether they have changed.
    item->Create(1);
    document.SetModifiedFlag(FALSE);
    g_asked = 0;
    CHECK(document.SaveModified() && g_asked == 0);
    item->Get()->dirty = true;
    g_answer = IDCANCEL;
    CHECK(!document.SaveModified() && g_asked == 1 && document.IsModified());
    g_answer = IDNO;

    // Items are saved in a flat file, too, and belong to the document that reads them.
    CMemFile file;
    item->Delete();
    {
        CArchive archive(&file, CArchive::store);
        archive.m_pDocument = &document;
        document.COleDocument::Serialize(archive);
    }
    file.SeekToBegin();
    Document copy;
    {
        CArchive archive(&file, CArchive::load);
        archive.m_pDocument = &copy;
        copy.COleDocument::Serialize(archive);
    }
    position = copy.GetStartPosition();
    CDocItem* read = position ? copy.GetNextItem(position) : nullptr;
    CHECK(read && read->IsKindOf(RUNTIME_CLASS(Note)) && static_cast<Note*>(read)->value == 31);
    CHECK(read && read->GetDocument() == &copy && copy.Count() == 1);

    document.RemoveItem(note);
    CHECK(document.Count() == 0 && !note->GetDocument());
    CHECK(Thrown([&document, note] { document.RemoveItem(note); }) == L"CInvalidArgException");
    delete note;
}

struct LinkedDocument : TestDocument<COleLinkingDoc> {
    DECLARE_DYNCREATE(LinkedDocument)
    using COleLinkingDoc::m_strMoniker;
    using COleLinkingDoc::m_bDeferErrors;
};
IMPLEMENT_DYNCREATE(LinkedDocument, COleLinkingDoc)

struct LinkedTemplate : CMultiDocTemplate {
    explicit LinkedTemplate(COleObjectFactory* factory)
        : CMultiDocTemplate(0, RUNTIME_CLASS(LinkedDocument), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView)) {
        m_pAttachedFactory = factory;
    }
    void LoadTemplate() override {}
};

bool IsRunning(const CString& path) {
    CComPtr<IRunningObjectTable> table;
    CComPtr<IMoniker> moniker;
    return GetRunningObjectTable(0, &table) == S_OK && CreateFileMoniker(path, &moniker) == S_OK &&
           table->IsRunning(moniker) == S_OK;
}

void TestLinks() {
    COleObjectFactory factory(kDocumentClass, RUNTIME_CLASS(LinkedDocument), FALSE, L"Test.LinkedDocument");
    LinkedTemplate documentTemplate(&factory);
    auto* document = static_cast<LinkedDocument*>(documentTemplate.CreateNewDocument());
    document->m_bAutoDelete = FALSE;
    document->EnableCompoundFile();
    const CString path = PathOf(L"linked.dat"), other = PathOf(L"linked2.dat");
    CHECK(document->OnNewDocument() && document->m_pFactory == &factory && document->m_strMoniker.IsEmpty());
    document->value = 41;
    CHECK(document->DoSave(path, TRUE) && IsRunning(path) && document->m_strMoniker == path);
    auto* item = new Item(document);
    item->Create(1);

    IPersistFile& file = document->m_xPersistFile;
    CLSID id{};
    CHECK(file.GetClassID(&id) == S_OK && id == kDocumentClass);
    LPOLESTR name = nullptr;
    CHECK(file.GetCurFile(&name) == S_OK && path == name);
    CoTaskMemFree(name);
    document->SetModifiedFlag();
    CHECK(file.IsDirty() == S_OK);
    // A copy for another program: the document keeps its name and its changes.
    document->value = 42;
    CHECK(file.Save(other, FALSE) == S_OK && Stored(other) == 42 && document->m_strPathName == path);
    CHECK(file.IsDirty() == S_OK && IsRunning(path) && !IsRunning(other));
    CHECK(file.Save(path, TRUE) == S_OK && file.IsDirty() == S_FALSE);

    // Errors go to the other program, not to the user.
    g_asked = 0;
    g_failure = kDiskFull;
    CHECK(FAILED(file.Save(PathOf(L"linked3.dat"), FALSE)));
    g_failure = kNone;
    CHECK(g_asked == 0 && document->m_bDeferErrors == 0);

    IOleItemContainer& container = document->m_xOleItemContainer;
    wchar_t known[] = L"Embedding 1", unknown[] = L"Embedding 9", display[] = L"!Embedding 1";
    CComPtr<IUnknown> object;
    CHECK(container.GetObject(known, BINDSPEED_INDEFINITE, nullptr, IID_IOleObject, reinterpret_cast<void**>(&object)) == S_OK);
    CHECK(object == static_cast<IUnknown*>(static_cast<IOleObject*>(item->Get())));
    object.Release();
    CHECK(container.GetObject(unknown, BINDSPEED_INDEFINITE, nullptr, IID_IUnknown, reinterpret_cast<void**>(&object)) == MK_E_NOOBJECT);
    CComPtr<IStorage> storage;
    CHECK(container.GetObjectStorage(known, nullptr, IID_IStorage, reinterpret_cast<void**>(&storage)) == S_OK);
    CHECK(storage == item->m_lpStorage);
    storage.Release();
    CHECK(container.GetObjectStorage(unknown, nullptr, IID_IStorage, reinterpret_cast<void**>(&storage)) == MK_E_NOSTORAGE);
    ULONG eaten = 0;
    CComPtr<IMoniker> moniker;
    CHECK(container.ParseDisplayName(nullptr, display, &eaten, &moniker) == S_OK && eaten == 12 && moniker);

    // The other program opens another file with the same document.
    item->Delete();
    CHECK(file.Load(other, STGM_READ) == S_OK && document->value == 42 && document->m_strPathName == other);
    CHECK(IsRunning(other) && !IsRunning(path) && document->m_strMoniker == other);
    document->OnCloseDocument();
    CHECK(!IsRunning(other) && document->m_strMoniker.IsEmpty() && document->m_dwRef == 1);
    delete document;
    CHECK(StgIsStorageFile(path) == S_OK);
    CComPtr<IStorage> saved;
    CLSID savedClass{};
    CHECK(StgOpenStorage(path, nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0, &saved) == S_OK);
    CHECK(saved && ReadClassStg(saved, &savedClass) == S_OK && savedClass == kDocumentClass);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    ::OleInitialize(nullptr);
    wchar_t folder[MAX_PATH], unique[MAX_PATH];
    if (!::GetTempPath(MAX_PATH, folder) || !::GetTempFileName(folder, L"old", 0, unique)) return 2;
    ::DeleteFile(unique);
    ::CreateDirectory(unique, nullptr);
    g_folder = CString(unique) + L"\\";

    for (const auto test : {TestFiles, TestFailedFiles, TestEmbedded, TestItems, TestLinks}) {
        try {
            test();
        } catch (CException* error) {
            printf("unexpected %s\n", CStringA(error->GetRuntimeClass()->m_lpszClassName).GetString());
            ++g_failures;
            error->Delete();
        }
    }

    CFileFind find;
    for (BOOL more = find.FindFile(g_folder + L"*"); more;) {
        more = find.FindNextFile();
        if (!find.IsDirectory()) ::DeleteFile(find.GetFilePath());
    }
    find.Close();
    ::RemoveDirectory(g_folder.Left(g_folder.GetLength() - 1));
    if (!g_failures) printf("OLE documents: %d checks passed\n", g_checks);
    else printf("OLE documents: %d of %d checks FAILED\n", g_failures, g_checks);
    ::TerminateProcess(::GetCurrentProcess(), g_failures ? 1 : 0);
}
