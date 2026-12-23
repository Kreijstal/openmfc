// The application object of the feature pack, the recovery of documents after a
// restart, and jump lists. Runs against either library.
#include <afxwin.h>
#include <afxadv.h>
#include <afxcontrolbars.h>
#include <afxdatarecovery.h>
#include <afxmousemanager.h>
#include <afxwinappex.h>
#include <propkey.h>
#include <shlobj.h>
#include <shobjidl.h>

#include <cstdio>
#include <cwchar>
#include <string>
#include <utility>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

// What happened since the last look, separated by spaces.
std::wstring events;

void Log(const std::wstring& text) {
    if (!events.empty()) events += L' ';
    events += text;
}

bool Happened(const wchar_t* expected) {
    if (events != expected) std::printf("expected: %ls\nfound:    %ls\n", expected, events.c_str());
    return std::exchange(events, std::wstring()) == expected;
}

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

const wchar_t registryKey[] = L"OpenMFC recovery test";
CString folder;

void Touch(const CString& name) {
    CFile(folder + name, CFile::modeCreate | CFile::modeWrite).Write("old", 3);
}
bool Exists(const CString& name) { return ::GetFileAttributes(folder + name) != INVALID_FILE_ATTRIBUTES; }

// Files are logged without their folder.
std::wstring Short(LPCTSTR path) {
    const std::wstring text = path ? path : L"-";
    return text.compare(0, folder.GetLength(), folder) == 0 ? L"@" + text.substr(folder.GetLength()) : text;
}

class Document : public CDocument {
public:
    ~Document() override { if (logged) Log(L"~" + name); }
    void SetTitle(LPCTSTR title) override {
        if (logged) Log(name + L".title=" + title);
        CDocument::SetTitle(title);
    }
    void SetModifiedFlag(BOOL modified) override {
        if (logged) Log(name + (modified ? L".modified" : L".unmodified"));
        CDocument::SetModifiedFlag(modified);
    }
    BOOL DoSave(LPCTSTR path, BOOL replace) override {
        Log(name + L".save:" + Short(path) + (replace ? L"!" : L""));
        return fail ? FALSE : CDocument::DoSave(path, replace);
    }
    void Serialize(CArchive& archive) override {
        if (archive.IsStoring()) archive.Write("data", 4);
    }
    using CDocument::m_bModified;

    std::wstring name = L"new";
    bool logged = false, fail = false;
};

class Template : public CMultiDocTemplate {
public:
    Template(LPCTSTR name, LPCTSTR filter)
        : CMultiDocTemplate(0, RUNTIME_CLASS(CDocument), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(CView)), name(name), filter(filter) {}
    void LoadTemplate() override {}
    BOOL GetDocString(CString& text, DocStringIndex index) const override {
        text = index == filterExt ? filter : L"";
        return TRUE;
    }
    CDocument* OpenDocumentFile(LPCTSTR path, BOOL recent, BOOL visible) override {
        CHECK(!path && !recent && visible);
        return Add();
    }
    Document* Add() {
        auto* document = new Document;
        document->name = name + std::to_wstring(++count);
        AddDocument(document);
        return document;
    }
    void Clear() {
        count = 0;
        for (POSITION position = GetFirstDocPosition(); position;) {
            auto* document = static_cast<Document*>(GetNextDoc(position));
            document->logged = false;
            delete document;
        }
    }

    std::wstring name;
    LPCTSTR filter;
    int count = 0;
};

class App : public CWinAppEx {
public:
    using CWinApp::m_dwRestartManagerSupportFlags;
    using CWinApp::m_pDataRecoveryHandler;
    using CWinApp::SetRegistryKey;
    using CWinAppEx::m_bTearOffManagerAutoCreated;

    CDocument* OpenDocumentFile(LPCTSTR path, BOOL recent) override {
        Log(std::wstring(recent ? L"open:" : L"load:") + Short(path));
        if (!opens) return nullptr;
        Document* document = types[0]->Add();
        document->SetPathName(path, FALSE);
        document->logged = true;
        return document;
    }
    Template* types[2]{};
    bool opens = true;
} app;

class Handler : public CDataRecoveryHandler {
public:
    explicit Handler(DWORD flags = AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS) : CDataRecoveryHandler(flags, 100000) {}
    CString GenerateAutosaveFileName(const CString& name) const override {
        Log(L"generate:" + Short(name));
        CString path;
        path.Format(L"%sauto%d", folder.GetString(), ++generated);
        return path;
    }
    CString GetDocumentListName(CDocument* document) const override {
        const CString name = CDataRecoveryHandler::GetDocumentListName(document);
        Log(L"name:" + Short(name));
        return name;
    }
    BOOL RemoveDocumentInfo(CDocument* document) override {
        Log(L"remove");
        return CDataRecoveryHandler::RemoveDocumentInfo(document);
    }
    BOOL DeleteAutosavedFile(const CString& path) override {
        Log(L"delete:" + Short(path));
        return CDataRecoveryHandler::DeleteAutosavedFile(path);
    }
    void QueryRestoreAutosavedDocuments() override {
        Log(L"ask");
        CHECK(m_bRestoringPreviousOpenDocs && m_mapDocNameToRestoreBool.IsEmpty());
        CString name, path;
        for (POSITION position = m_mapDocNameToAutosaveName.GetStartPosition(); position;) {
            m_mapDocNameToAutosaveName.GetNextAssoc(position, name, path);
            m_mapDocNameToRestoreBool[name] = !refuse;
        }
    }
    void SetSaveDocumentInfoOnIdle(BOOL save) override {
        ++idle;
        CDataRecoveryHandler::SetSaveDocumentInfoOnIdle(save);
    }
    CString Autosave(LPCTSTR name) const {
        CString path = L"missing";
        m_mapDocNameToAutosaveName.Lookup(name, path);
        return path;
    }
    using CDataRecoveryHandler::m_bRestoringPreviousOpenDocs;
    using CDataRecoveryHandler::m_lstAutosavesToDelete;
    using CDataRecoveryHandler::m_mapDocNameToAutosaveName;
    using CDataRecoveryHandler::m_mapDocNameToDocumentPtr;
    using CDataRecoveryHandler::m_mapDocumentPtrToDocName;
    using CDataRecoveryHandler::m_nTimerID;

    bool refuse = false;
    mutable int generated = 0;
    int idle = 0;
};

void CheckNames() {
    Handler handler;
    handler.SetAutosavePath(L"C:\\saves");
    const CString name = handler.CDataRecoveryHandler::GenerateAutosaveFileName(L"C:\\some.where\\text.a.b");
    CHECK(name.GetLength() == 9 + 32 + 9 && name.Left(9) == L"C:\\saves\\" && name.Right(9) == L".text.a.b");
    CHECK(handler.CDataRecoveryHandler::GenerateAutosaveFileName(L"x").GetLength() == 9 + 32 + 2);
    CHECK(handler.GetRecoveredDocumentTitle(L"a [Recovered]") == L"a [Recovered] [Recovered]");

    Document document;
    document.SetTitle(L"T.one");
    CHECK(handler.CDataRecoveryHandler::GetDocumentListName(&document) == L"T.one");
    app.types[1]->AddDocument(&document);
    CHECK(handler.CDataRecoveryHandler::GetDocumentListName(&document) == L"T.one.two");
    app.types[1]->filter = L".x;.y";
    CHECK(handler.CDataRecoveryHandler::GetDocumentListName(&document) == L"T.one.x");
    app.types[1]->filter = L".two";
    document.SetPathName(folder + L"file", FALSE);
    CHECK(handler.CDataRecoveryHandler::GetDocumentListName(&document) == folder + L"file");
    CHECK(handler.GetNormalDocumentTitle(&document).IsEmpty());
    app.types[1]->RemoveDocument(&document);
    events.clear();
}

void CheckTimer() {
    Handler handler(AFX_RESTART_MANAGER_AUTOSAVE_AT_INTERVAL);
    CHECK(handler.Initialize() && handler.m_nTimerID && !handler.GetAutosavePath().IsEmpty());
    app.m_pDataRecoveryHandler = &handler;
    handler.SetAutosaveInterval(10);
    CHECK(handler.GetAutosaveInterval() == 10);
    MSG message;
    while (!handler.idle && ::GetMessage(&message, nullptr, 0, 0)) ::DispatchMessage(&message);
    CHECK(handler.GetSaveDocumentInfoOnIdle());
    app.m_pDataRecoveryHandler = nullptr;

    Handler restart(AFX_RESTART_MANAGER_AUTOSAVE_AT_RESTART), none(AFX_RESTART_MANAGER_SUPPORT_RESTART);
    CHECK(restart.Initialize() && !restart.m_nTimerID && restart.GetAutosavePath() == handler.GetAutosavePath());
    CHECK(none.Initialize() && !none.m_nTimerID && none.GetAutosavePath().IsEmpty());
}

void CheckDocumentList() {
    Handler handler;
    Document* document = app.types[0]->Add();
    document->SetTitle(L"T");
    document->logged = true;
    CHECK(handler.CreateDocumentInfo(document) && Happened(L"name:T.one") && handler.Autosave(L"T.one").IsEmpty());
    document->SetModifiedFlag(TRUE);
    CHECK(handler.AutosaveDocumentInfo(document));
    CHECK(Happened(L"one1.modified generate:T.one one1.save:@auto1 one1.unmodified delete: one1.modified"));
    CHECK(Exists(L"auto1") && handler.Autosave(L"T.one") == folder + L"auto1" && document->GetPathName().IsEmpty());
    CHECK(handler.AutosaveAllDocumentInfo());
    CHECK(Happened(L"generate:T.one one1.save:@auto2 one1.unmodified delete:@auto1 one1.unmodified"));
    CHECK(!Exists(L"auto1") && Exists(L"auto2") && !document->m_bModified);
    CHECK(handler.AutosaveAllDocumentInfo() && Happened(L"delete:@auto2") && handler.Autosave(L"T.one").IsEmpty());
    document->SetModifiedFlag(TRUE);
    document->fail = true;
    CHECK(handler.AutosaveDocumentInfo(document) && Happened(L"one1.modified generate:T.one one1.save:@auto3") && document->m_bModified);

    handler.m_mapDocNameToAutosaveName[L"T.one"] = folder + L"gone";
    document->SetTitle(L"U");
    CHECK(handler.UpdateDocumentInfo(document) && Happened(L"one1.title=U remove delete:@gone name:U.one"));
    CHECK(handler.Autosave(L"T.one") == L"missing" && handler.Autosave(L"U.one").IsEmpty() && handler.m_lstAutosavesToDelete.GetCount() == 1);
    handler.m_bRestoringPreviousOpenDocs = TRUE;
    CHECK(handler.CreateDocumentInfo(document) && events.empty());
    handler.m_bRestoringPreviousOpenDocs = FALSE;
    CHECK(handler.CreateDocumentInfo(document) && Happened(L"delete: name:U.one"));
    CHECK(handler.RemoveDocumentInfo(document) && handler.RemoveDocumentInfo(document) && Happened(L"remove delete: remove"));
    CHECK(handler.m_mapDocNameToAutosaveName.IsEmpty() && handler.m_mapDocumentPtrToDocName.IsEmpty());
    CHECK(!handler.AutosaveDocumentInfo(nullptr));

    // Many documents, so that the maps grow, and entries by the program and by the library.
    CString name;
    for (int i = 0; i < 40; ++i) {
        name.Format(L"%d", i);
        document->SetTitle(name);
        if (i % 2) handler.m_mapDocNameToAutosaveName[name + L".one"] = L"";
        else handler.UpdateDocumentInfo(document);
    }
    CHECK(handler.m_mapDocNameToAutosaveName.GetCount() == 21 && handler.Autosave(L"38.one").IsEmpty());
    events.clear();

    Handler closed(AFX_RESTART_MANAGER_SUPPORT_RESTART);
    CHECK(closed.CreateDocumentInfo(document) && closed.UpdateDocumentInfo(document) && closed.AutosaveAllDocumentInfo());
    CHECK(!closed.AutosaveDocumentInfo(document) && closed.m_mapDocumentPtrToDocName.IsEmpty() && events.empty());

    // Files that are in use are deleted at the end.
    Touch(L"busy");
    {
        Handler last;
        CFile file(folder + L"busy", CFile::modeRead | CFile::shareExclusive);
        CHECK(last.DeleteAutosavedFile(folder + L"busy") && last.DeleteAutosavedFile(L"") && last.m_lstAutosavesToDelete.GetCount() == 1);
        file.Close();
        CHECK(last.DeleteAllAutosavedFiles() && Exists(L"busy"));
    }
    CHECK(!Exists(L"busy"));
    app.types[0]->Clear();
    events.clear();
}

void CheckRegistry() {
    Handler handler, other;
    handler.SetRestartIdentifier(L"identifier");
    other.SetRestartIdentifier(L"identifier");
    CHECK(handler.SaveOpenDocumentList() && !other.ReadOpenDocumentList());
    handler.m_mapDocNameToAutosaveName[L"a"] = L"b";
    handler.m_mapDocNameToAutosaveName[L"C:\\d\\e.f"] = L"";
    CHECK(handler.SaveOpenDocumentList() && other.ReadOpenDocumentList() && !handler.ReadOpenDocumentList());
    CHECK(other.m_mapDocNameToAutosaveName.GetCount() == 2 && other.Autosave(L"a") == L"b" && other.Autosave(L"C:\\d\\e.f").IsEmpty());
}

void CheckRestart() {
    Handler handler;
    const CString file = folder + L"file.ottx", kept = folder + L"kept.ottx";
    for (const auto* name : {L"file.ottx", L"kept.ottx", L"s1", L"s2", L"s3"}) Touch(name);
    auto fill = [&] {
        handler.m_mapDocNameToAutosaveName.RemoveAll();
        handler.m_mapDocNameToAutosaveName[file] = folder + L"s1";
    };
    fill();
    CHECK(handler.ReopenPreviousDocuments() && Happened(L"open:@file.ottx"));
    CHECK(handler.RestoreAutosavedDocuments());
    CHECK(Happened(L"ask load:@s1 one2.title=file.ottx name:@file.ottx ~one1 one2.modified one2.title=file.ottx [Recovered]"));
    CHECK(handler.m_mapDocNameToDocumentPtr.IsEmpty() && !handler.m_bRestoringPreviousOpenDocs && Exists(L"s1"));
    POSITION position = app.types[0]->GetFirstDocPosition();
    CDocument* document = app.types[0]->GetNextDoc(position);
    CHECK(!position && document->GetPathName() == file && document->GetTitle() == L"file.ottx [Recovered]");
    CHECK(handler.GetNormalDocumentTitle(document) == L"file.ottx");
    CHECK(handler.UpdateDocumentInfo(document) && !Exists(L"s1") && handler.GetNormalDocumentTitle(document).IsEmpty());
    app.types[0]->Clear();
    events.clear();

    // New documents have a title only, and its extension tells the type.
    handler.m_mapDocNameToAutosaveName.RemoveAll();
    handler.m_mapDocNameToAutosaveName[L"New.1.TWO"] = folder + L"s2";
    CHECK(handler.ReopenPreviousDocuments() && events.empty());
    position = app.types[1]->GetFirstDocPosition();
    CHECK(position && app.types[1]->GetNextDoc(position)->GetTitle() == L"New.1" && app.types[1]->count == 1);
    CHECK(handler.RestoreAutosavedDocuments() && !app.types[1]->GetFirstDocPosition());
    CHECK(Happened(L"ask load:@s2 one1.title=New.1 name:New.1.one one1.modified one1.title=New.1 [Recovered]"));
    app.types[0]->Clear();

    // The user refuses.
    handler.m_mapDocNameToAutosaveName.RemoveAll();
    handler.m_mapDocNameToAutosaveName[kept] = folder + L"s3";
    handler.refuse = true;
    CHECK(handler.ReopenPreviousDocuments() && handler.RestoreAutosavedDocuments() && Happened(L"open:@kept.ottx ask delete:@s3"));
    CHECK(!Exists(L"s3") && handler.Autosave(kept).IsEmpty());
    CHECK(handler.RestoreAutosavedDocuments() && events.empty());
    app.types[0]->Clear();

    // Nothing opens.
    app.opens = false;
    CHECK(!handler.ReopenPreviousDocuments() && Happened(L"open:@kept.ottx") && handler.m_mapDocNameToDocumentPtr.GetCount() == 1);
    app.opens = true;
    handler.m_mapDocNameToAutosaveName.RemoveAll();
    CHECK(!handler.ReopenPreviousDocuments() && handler.m_mapDocNameToDocumentPtr.IsEmpty());
    Handler closed(AFX_RESTART_MANAGER_RESTORE_AUTOSAVED_FILES);
    closed.m_mapDocNameToAutosaveName[file] = folder + L"s2";
    CHECK(!closed.ReopenPreviousDocuments() && closed.RestoreAutosavedDocuments() && events.empty());
}

// Replacements for the objects of the shell. They live as long as the program.
template<class... Interfaces>
class Shell : public Interfaces... {
public:
    STDMETHODIMP QueryInterface(REFIID id, void** object) override {
        *object = nullptr;
        ((!*object && (id == __uuidof(Interfaces) || id == IID_IUnknown) ? void(*object = static_cast<Interfaces*>(this)) : void()), ...);
        return *object ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
};

class Collection : public Shell<IObjectCollection, IObjectArray> {
public:
    STDMETHODIMP GetCount(UINT* count) override { *count = static_cast<UINT>(items.size()); return S_OK; }
    STDMETHODIMP GetAt(UINT index, REFIID id, void** object) override {
        *object = nullptr;
        return index < items.size() ? items[index]->QueryInterface(id, object) : E_INVALIDARG;
    }
    STDMETHODIMP AddObject(IUnknown* object) override { items.push_back(object); return S_OK; }
    STDMETHODIMP AddFromArray(IObjectArray* source) override {
        for (auto* item : static_cast<Collection*>(static_cast<IObjectCollection*>(source))->items) items.push_back(item);
        return S_OK;
    }
    STDMETHODIMP RemoveObjectAt(UINT) override { return E_NOTIMPL; }
    STDMETHODIMP Clear() override { return E_NOTIMPL; }
    std::vector<IUnknown*> items;
};

std::wstring SizeOf(IObjectArray* array) {
    UINT count = 0;
    array->GetCount(&count);
    return std::to_wstring(count);
}

class Item : public Shell<IShellItem> {
public:
    STDMETHODIMP BindToHandler(IBindCtx*, REFGUID, REFIID, void**) override { return E_NOTIMPL; }
    STDMETHODIMP GetParent(IShellItem**) override { return E_NOTIMPL; }
    STDMETHODIMP GetDisplayName(SIGDN, LPWSTR*) override { return E_NOTIMPL; }
    STDMETHODIMP GetAttributes(SFGAOF, SFGAOF*) override { return E_NOTIMPL; }
    STDMETHODIMP Compare(IShellItem* other, SICHINTF, int* order) override {
        *order = other == this ? 0 : 1;
        return *order ? S_FALSE : S_OK;
    }
};

class Link : public Shell<IShellLinkW, IPropertyStore> {
public:
    STDMETHODIMP GetPath(LPWSTR, int, WIN32_FIND_DATAW*, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetIDList(PIDLIST_ABSOLUTE*) override { return E_NOTIMPL; }
    STDMETHODIMP SetIDList(PCIDLIST_ABSOLUTE) override { return E_NOTIMPL; }
    STDMETHODIMP GetDescription(LPWSTR, int) override { return E_NOTIMPL; }
    STDMETHODIMP SetDescription(LPCWSTR) override { return E_NOTIMPL; }
    STDMETHODIMP GetWorkingDirectory(LPWSTR, int) override { return E_NOTIMPL; }
    STDMETHODIMP SetWorkingDirectory(LPCWSTR) override { return E_NOTIMPL; }
    STDMETHODIMP GetArguments(LPWSTR, int) override { return E_NOTIMPL; }
    STDMETHODIMP SetArguments(LPCWSTR text) override { Log(std::wstring(L"arguments:") + (text ? text : L"-")); return S_OK; }
    STDMETHODIMP GetHotkey(WORD*) override { return E_NOTIMPL; }
    STDMETHODIMP SetHotkey(WORD) override { return E_NOTIMPL; }
    STDMETHODIMP GetShowCmd(int*) override { return E_NOTIMPL; }
    STDMETHODIMP SetShowCmd(int) override { return E_NOTIMPL; }
    STDMETHODIMP GetIconLocation(LPWSTR, int, int*) override { return E_NOTIMPL; }
    STDMETHODIMP SetIconLocation(LPCWSTR text, int icon) override { Log(std::wstring(L"icon:") + (text ? text : L"-") + L"," + std::to_wstring(icon)); return S_OK; }
    STDMETHODIMP SetRelativePath(LPCWSTR, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP Resolve(HWND, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP SetPath(LPCWSTR text) override { Log(std::wstring(L"path:") + text); return S_OK; }
    STDMETHODIMP GetCount(DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP GetAt(DWORD, PROPERTYKEY*) override { return E_NOTIMPL; }
    STDMETHODIMP GetValue(REFPROPERTYKEY, PROPVARIANT*) override { return E_NOTIMPL; }
    STDMETHODIMP SetValue(REFPROPERTYKEY key, REFPROPVARIANT value) override {
        if (key.pid == 2) Log(std::wstring(L"title:") + value.pwszVal);
        else Log(key.pid == 6 && value.vt == VT_BOOL && value.boolVal ? L"separator" : L"?");
        return S_OK;
    }
    STDMETHODIMP Commit() override { return S_OK; }
};

class List : public Shell<ICustomDestinationList> {
public:
    STDMETHODIMP SetAppID(LPCWSTR id) override { Log(std::wstring(L"id:") + id); return S_OK; }
    STDMETHODIMP BeginList(UINT* slots, REFIID id, void** object) override {
        Log(L"begin");
        *slots = 7;
        if (fails) return E_FAIL;
        auto* array = new Collection;
        array->items = removed;
        return array->QueryInterface(id, object);
    }
    STDMETHODIMP AppendCategory(LPCWSTR name, IObjectArray* array) override { Log(std::wstring(name) + L":" + SizeOf(array)); return S_OK; }
    STDMETHODIMP AppendKnownCategory(KNOWNDESTCATEGORY category) override { Log(L"known:" + std::to_wstring(category)); return S_OK; }
    STDMETHODIMP AddUserTasks(IObjectArray* array) override { Log(L"tasks:" + SizeOf(array)); return S_OK; }
    STDMETHODIMP CommitList() override { Log(L"commit"); return S_OK; }
    STDMETHODIMP GetRemovedDestinations(REFIID, void**) override { return E_NOTIMPL; }
    STDMETHODIMP DeleteList(LPCWSTR) override { return E_NOTIMPL; }
    STDMETHODIMP AbortList() override { Log(L"abort"); return S_OK; }
    static inline bool fails = false;
    static inline std::vector<IUnknown*> removed;
};

int created = 0;

template<class Type>
class Factory : public Shell<IClassFactory> {
public:
    STDMETHODIMP CreateInstance(IUnknown*, REFIID id, void** object) override { ++created; return (new Type)->QueryInterface(id, object); }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
    explicit Factory(REFCLSID type) {
        DWORD cookie;
        const HRESULT result = ::CoRegisterClassObject(type, this, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie);
        CHECK(SUCCEEDED(result));
    }
};

void CheckJumpList() {
    static Factory<List> lists(CLSID_DestinationList);
    static Factory<Collection> collections(CLSID_EnumerableObjectCollection);
    static Factory<Link> links(CLSID_ShellLink);
    IUnknown* object = nullptr;
    if (FAILED(::CoCreateInstance(CLSID_DestinationList, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&object))) || !created) {
        std::puts("The shell objects cannot be replaced here, so jump lists are not checked.");
        return;
    }

    static Item first, second;
    static Link link;
    IShellItem* const item = &first;
    IShellLinkW* const shellLink = &link;
    {
        CJumpList list;
        CHECK(list.GetMaxSlots() == 0 && !list.GetDestinationList());
        // Before the list begins, these fail.
        CHECK(!list.AddDestination(L"A", item) && !list.AddTask(shellLink) && events.empty());
        CHECK(list.InitializeList() && list.InitializeList() && list.GetMaxSlots() == 7 && Happened(L"begin"));
        CHECK(list.AddDestination(L"A", item) && list.AddDestination(L"A", shellLink) && list.AddDestination(L"A", static_cast<IShellItem*>(&second)));
        CHECK(!list.AddDestination(nullptr, item) && !list.AddDestination(L"B", static_cast<IShellItem*>(nullptr)));
        CHECK(!list.AddTasks(nullptr) && !list.AddTask(static_cast<IShellLinkW*>(nullptr)) && events.empty());
        CHECK(list.AddKnownCategory(KDC_RECENT) && Happened(L"known:2"));
        CHECK(list.AddTask(L"p", L"a", L"t", L"i", 3) && Happened(L"path:p arguments:a icon:i,3 title:t"));
        CHECK(list.AddTask(L"p", nullptr, L"t", nullptr, 0) && Happened(L"path:p arguments:- icon:-,0 title:t"));
        CHECK(!list.AddTask(L"p", L"a", nullptr, nullptr, 0) && !list.AddTask(nullptr, L"a", L"t", nullptr, 0) && events.empty());
        CHECK(list.AddTaskSeparator() && Happened(L"separator"));
        CHECK(list.AddTask(shellLink) && list.CommitList() && Happened(L"A:3 tasks:4 commit"));
        CHECK(!list.GetDestinationList() && list.GetMaxSlots() == 7);
        CHECK(list.CommitList() && Happened(L"begin commit"));
    }
    CHECK(events.empty());
    {
        CJumpList list;
        list.SetAppID(L"program");
        CHECK(list.InitializeList() && list.AddDestination(L"A", item) && list.AddTaskSeparator());
        list.ClearAllDestinations();
        list.AbortList();
        CHECK(Happened(L"id:program begin separator abort") && list.AddDestination(L"B", item));
    }
    CHECK(Happened(L"id:program begin B:1 commit"));
    {
        CJumpList list(FALSE);
        List::fails = true;
        CHECK(!list.InitializeList() && !list.AddKnownCategory(KDC_FREQUENT) && !list.CommitList() && Happened(L"begin begin begin"));
        List::fails = false;
        CHECK(list.AddKnownCategory(KDC_FREQUENT) && Happened(L"begin known:1"));
    }
    CHECK(events.empty());
    {
        List::removed = {item};
        CJumpList list;
        CHECK(list.InitializeList() && list.AddDestination(L"A", item) && list.AddDestination(L"B", static_cast<IShellItem*>(&second)));
        events.clear();
        CHECK(list.CommitList() && events.find(L"A:0") != std::wstring::npos && events.find(L"B:1") != std::wstring::npos);
        events.clear();
        List::removed.clear();
    }
}

class Frame : public CFrameWnd {
public:
    BOOL OnCommand(WPARAM wp, LPARAM) override {
        command = static_cast<UINT>(wp);
        return TRUE;
    }
    void PostNcDestroy() override {}  // an object on the stack
    UINT command = 0;
};

class Control : public CWnd {
public:
    void WinHelpInternal(DWORD_PTR data, UINT command) override {
        help = data;
        kind = command;
    }
    DWORD_PTR help = 0;
    UINT kind = 0;
};

void CheckApplication() {
    app.SetRegistryKey(registryKey);
    app.SetRegistryBase(L"State");
    BYTE data[] = {1, 2, 3}, *read = nullptr;
    UINT size = 0;
    CHECK(app.WriteBinary(L"b", data, 3) && app.GetBinary(L"b", &read, &size) && size == 3 && read[2] == 3);
    delete[] read;
    CHECK(app.WriteBinary(L"b", data, 0) && !app.GetBinary(L"b", &read, &size) && !size && !read);
    CHECK(Throws<CInvalidArgException>([&] { app.GetBinary(L"b", &read, nullptr); }));

    Frame outer, inner, main;
    const CRect rect(0, 0, 200, 200);
    LPCTSTR type = AfxRegisterWndClass(0);
    CHECK(outer.CreateEx(0, type, L"", WS_OVERLAPPEDWINDOW, rect, nullptr, 0) && main.CreateEx(0, type, L"", WS_OVERLAPPEDWINDOW, rect, nullptr, 0));
    CHECK(inner.CreateEx(0, type, L"", WS_CHILD, rect, &outer, 1));
    Control control;
    CHECK(control.CreateEx(0, type, L"", WS_CHILD, rect, &inner, 2));
    app.m_pMainWnd = &main;
    CHECK(!app.OnViewDoubleClick(&control, 5) && app.InitMouseManager() && !app.OnViewDoubleClick(&control, 5));
    CHECK(app.GetMouseManager()->AddView(5, L"five") && !app.OnViewDoubleClick(&control, 5));
    app.GetMouseManager()->SetCommandForDblClk(5, 300);
    CHECK(app.OnViewDoubleClick(&control, 5) && outer.command == 300 && !inner.command && !main.command);
    CHECK(app.OnViewDoubleClick(nullptr, 5) && main.command == 300 && !app.OnViewDoubleClick(&control, 6));

    const DWORD ids[] = {1, 2, 0, 0};
    app.OnAppContextHelp(&control, ids);
    app.OnAppContextHelp(nullptr, ids);
    CHECK(control.help == reinterpret_cast<DWORD_PTR>(ids) && control.kind == HELP_CONTEXTMENU);
    app.m_pMainWnd = nullptr;
    outer.DestroyWindow();
    main.DestroyWindow();

    CHECK(app.EnableTearOffMenus(L"TearOff", 500, 510) && app.m_bTearOffManagerAutoCreated && !app.EnableTearOffMenus(L"Other", 20, 30));
    CHECK(app.WriteInt(L"n", 4) && app.GetInt(L"n") == 4 && !std::wcscmp(app.GetRegistryBase(), L"State"));
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", SW_SHOWNORMAL) && AfxOleInit() && SUCCEEDED(::OleInitialize(nullptr)));
    PWSTR known = nullptr;
    CHECK(SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &known)));
    ::CoTaskMemFree(known);
    folder.Format(L"%s\\OpenMFC recovery test %u\\", CString(_wgetenv(L"TEMP")).GetString(), ::GetCurrentProcessId());
    CHECK(::CreateDirectory(folder, nullptr));
    CheckApplication();

    app.types[0] = new Template(L"one", L".one");
    app.types[1] = new Template(L"two", L".two");
    for (auto* type : app.types) app.AddDocTemplate(type);
    auto* main = new CFrameWnd;
    CHECK(main->CreateEx(0, AfxRegisterWndClass(0), L"", WS_OVERLAPPEDWINDOW, CRect(0, 0, 200, 200), nullptr, 0));
    app.m_pMainWnd = main;
    CheckNames();
    CheckTimer();
    CheckDocumentList();
    CheckRegistry();
    CheckRestart();
    app.m_pMainWnd = nullptr;
    main->DestroyWindow();
    CheckJumpList();

    ::RegDeleteTree(HKEY_CURRENT_USER, CString(L"Software\\") + registryKey);
    for (const auto* name : {L"file.ottx", L"kept.ottx", L"s1", L"s2", L"s3", L"auto1", L"auto2", L"auto3"}) ::DeleteFile(folder + name);
    ::RemoveDirectory(folder);
    std::puts("application and document recovery: all checks passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
