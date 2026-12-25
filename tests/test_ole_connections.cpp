// Connection points of an object, files that a moniker names, and the default
// values and blobs of control properties.
#include <afxwin.h>
#include <afxole.h>
#include <afxdisp.h>
#include <afxctl.h>
#include <urlmon.h>
#include <cstdio>
#include <cstring>
#include <cwchar>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

static const IID IID_Event = {0x5d1f3c20, 0x9b1e, 0x4c5d, {1, 2, 3, 4, 5, 6, 7, 8}};

struct Sink : IUnknown {
    explicit Sink(bool knows = true) : known(knows) {}
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = known && iid == IID_Event ? this : nullptr;
        if (!*result) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    bool known;
    ULONG references = 1;
};

static int advised, limit = -1;

class Source : public CCmdTarget {
public:
    Source() { EnableConnections(); }
    BEGIN_CONNECTION_PART(Source, Event)
        CONNECTION_IID(IID_Event)
        void OnAdvise(BOOL add) override { advised += add ? 1 : -1; }
        int GetMaxConnections() override { return limit; }
    END_CONNECTION_PART(Event)
    int Fire() {
        int sinks = 0;
        for (POSITION position = m_xEvent.GetStartPosition(); position;) {
            if (m_xEvent.GetNextConnection(position)) ++sinks;
        }
        return sinks;
    }
    DECLARE_CONNECTION_MAP()
    DECLARE_INTERFACE_MAP()
};
BEGIN_CONNECTION_MAP(Source, CCmdTarget)
    CONNECTION_PART(Source, IID_Event, Event)
END_CONNECTION_MAP()
BEGIN_INTERFACE_MAP(Source, CCmdTarget)
    INTERFACE_PART(Source, IID_IConnectionPointContainer, ConnPtContainer)
END_INTERFACE_MAP()

static void TestConnections() {
    Source* source = new Source;
    IConnectionPointContainer* container = nullptr;
    CHECK(source->ExternalQueryInterface(&IID_IConnectionPointContainer, reinterpret_cast<void**>(&container)) == S_OK);
    IConnectionPoint* point = nullptr;
    CHECK(container && container->FindConnectionPoint(IID_Event, &point) == S_OK && point);
    if (!point) return;
    IID iid;
    CHECK(point->GetConnectionInterface(&iid) == S_OK && iid == IID_Event);
    IConnectionPointContainer* same = nullptr;
    CHECK(point->GetConnectionPointContainer(&same) == S_OK && same == container);
    if (same) same->Release();
    IUnknown* other = nullptr;
    CHECK(point->QueryInterface(IID_IDispatch, reinterpret_cast<void**>(&other)) == E_NOINTERFACE);

    Sink first, second, third, stranger(false);
    DWORD one = 0, two = 0, three = 0, none = 77;
    CHECK(point->Advise(nullptr, &none) == E_POINTER);
    CHECK(point->Advise(&stranger, &none) == E_NOINTERFACE && none == 77 && stranger.references == 1);
    CHECK(source->Fire() == 0);
    CHECK(point->Advise(&first, &one) == S_OK && one && first.references == 2 && advised == 1);
    CHECK(source->Fire() == 1);
    CHECK(point->Advise(&second, &two) == S_OK && two != one);
    CHECK(point->Advise(&third, &three) == S_OK && three != one && three != two);
    CHECK(source->Fire() == 3 && source->m_xEvent.GetConnectionCount() == 3 && advised == 3);

    // The cookies of the other sinks stay valid, and a gap is used again.
    CHECK(point->Unadvise(two) == S_OK && second.references == 1 && advised == 2);
    CHECK(point->Unadvise(two) == CONNECT_E_NOCONNECTION && point->Unadvise(0) == CONNECT_E_NOCONNECTION);
    CHECK(source->Fire() == 2);

    IEnumConnections* connections = nullptr;
    CHECK(point->EnumConnections(&connections) == S_OK && connections);
    if (connections) {
        CONNECTDATA data[3] = {};
        ULONG count = 0;
        CHECK(connections->Next(3, data, &count) == S_FALSE && count == 2);
        CHECK(data[0].pUnk == &first && data[0].dwCookie == one && data[1].pUnk == &third && data[1].dwCookie == three);
        for (ULONG i = 0; i < count; ++i) data[i].pUnk->Release();
        CHECK(connections->Reset() == S_OK && connections->Skip(1) == S_OK);
        CHECK(connections->Next(1, data, nullptr) == S_OK && data[0].pUnk == &third);
        data[0].pUnk->Release();
        connections->Release();
    }
    limit = 2;
    CHECK(point->Advise(&second, &two) == CONNECT_E_ADVISELIMIT && second.references == 1);
    limit = -1;
    CHECK(point->Advise(&second, &two) == S_OK && second.references == 2);
    CHECK(source->m_xEvent.GetConnections()->GetSize() == 3);
    CHECK(point->Unadvise(one) == S_OK && first.references == 1);

    point->Release();
    container->Release();
    source->ExternalRelease();
    CHECK(first.references == 1 && second.references == 1 && third.references == 1);
}

// A stream that can be neither flushed nor changed, as many of the network.
struct Stream : IStream {
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = iid == IID_IUnknown || iid == IID_ISequentialStream || iid == IID_IStream ? this : nullptr;
        if (!*result) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP Read(void* buffer, ULONG size, ULONG* read) override {
        const ULONG left = static_cast<ULONG>(sizeof(text) - 1 - position), count = size < left ? size : left;
        std::memcpy(buffer, text + position, count);
        position += count;
        if (read) *read = count;
        return S_OK;
    }
    STDMETHODIMP Write(const void*, ULONG, ULONG*) override { return STG_E_ACCESSDENIED; }
    STDMETHODIMP Seek(LARGE_INTEGER, DWORD, ULARGE_INTEGER*) override { return E_NOTIMPL; }
    STDMETHODIMP SetSize(ULARGE_INTEGER) override { return E_NOTIMPL; }
    STDMETHODIMP CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*) override { return E_NOTIMPL; }
    STDMETHODIMP Commit(DWORD) override { ++commits; return E_NOTIMPL; }
    STDMETHODIMP Revert() override { return E_NOTIMPL; }
    STDMETHODIMP LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP Stat(STATSTG*, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP Clone(IStream**) override { return E_NOTIMPL; }
    static constexpr char text[] = "read only";
    ULONG references = 1, position = 0;
    int commits = 0;
};
constexpr char Stream::text[];

struct Host : IBindHost {
    Host(IMoniker* what, IStream* data) : moniker(what), stream(data) {}
    STDMETHODIMP QueryInterface(REFIID, void** result) override { *result = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP CreateMoniker(LPOLESTR name, IBindCtx*, IMoniker** result, DWORD) override {
        *result = nullptr;
        if (wcscmp(name, L"known:name") != 0) return MK_E_SYNTAX;
        *result = moniker;
        moniker->AddRef();
        return S_OK;
    }
    STDMETHODIMP MonikerBindToStorage(IMoniker* asked, IBindCtx*, IBindStatusCallback*, REFIID iid, void** result) override {
        *result = nullptr;
        if (asked != moniker) return E_UNEXPECTED;
        return FAILED(error) ? error : stream ? stream->QueryInterface(iid, result) : S_OK;
    }
    STDMETHODIMP MonikerBindToObject(IMoniker*, IBindCtx*, IBindStatusCallback*, REFIID, void** result) override {
        *result = nullptr;
        return E_NOTIMPL;
    }
    ULONG references = 1;
    HRESULT error = S_OK;
    IMoniker* moniker;
    IStream* stream;
};

struct File : CMonikerFile {
    using CMonikerFile::Open;
    BOOL OpenWith(LPCWSTR url, IBindHost* host, CFileException* error) { return Open(url, host, nullptr, nullptr, error); }
};

static void TestMonikerFile() {
    wchar_t folder[MAX_PATH], path[MAX_PATH];
    ::GetTempPathW(MAX_PATH, folder);
    ::GetTempFileNameW(folder, L"mon", 0, path);
    { CFile data(path, CFile::modeCreate | CFile::modeWrite); data.Write("hello world", 11); }

    char buffer[32] = {};
    {
        CMonikerFile file;
        CHECK(!file.GetMoniker() && !file.GetStream());
        CHECK(file.Open(path) && file.GetMoniker() && file.GetStream());
        CHECK(file.GetLength() == 11 && file.Read(buffer, 5) == 5 && std::memcmp(buffer, "hello", 5) == 0);
        CHECK(file.Seek(6, CFile::begin) == 6 && file.Read(buffer, 5) == 5 && std::memcmp(buffer, "world", 5) == 0);
        CHECK(file.Detach() && !file.GetMoniker() && !file.GetStream());
        CHECK(file.Detach());
        file.Close();
    }
    ::DeleteFileW(path);
    CFileException error;
    {
        CMonikerFile file;
        CHECK(!file.Open(path, &error) && error.m_cause == CFileException::genericException && error.m_lOsError < 0);
        CHECK(!file.GetStream());
        CHECK(!file.Open(L"", &error) && error.m_cause == CFileException::badPath);
        CHECK(!file.Open(static_cast<IMoniker*>(nullptr), &error) && error.m_lOsError == E_POINTER);
        bool thrown = false;
        try { file.Flush(); } catch (CInvalidArgException* e) { thrown = true; e->Delete(); }
        CHECK(thrown);
    }

    IMoniker* moniker = nullptr;
    CHECK(SUCCEEDED(::CreateItemMoniker(L"!", L"keep", &moniker)));
    if (!moniker) return;
    Stream stream;
    Host host(moniker, &stream);
    {
        File file;
        CHECK(file.OpenWith(L"known:name", &host, &error) && file.GetMoniker() == moniker && file.GetStream() == &stream);
        CHECK(file.Read(buffer, 9) == 9 && std::memcmp(buffer, "read only", 9) == 0);
        file.Flush();                           // the refusal of the stream does not matter
        CHECK(stream.commits == 1);
        bool thrown = false;
        try { file.Write("x", 1); } catch (CFileException* e) { thrown = e->m_cause == CFileException::accessDenied; e->Delete(); }
        CHECK(thrown);
        CHECK(!file.OpenWith(L"other:name", &host, &error) && error.m_lOsError == MK_E_SYNTAX);
        CHECK(!file.GetStream() && stream.references == 1);
        host.error = STG_E_FILENOTFOUND;
        CHECK(!file.OpenWith(L"known:name", &host, &error));
        CHECK(error.m_cause == CFileException::fileNotFound && error.m_lOsError == ERROR_FILE_NOT_FOUND);
        host.error = S_OK;
        host.stream = nullptr;
        CHECK(!file.OpenWith(L"known:name", &host, &error) && error.m_lOsError == E_UNEXPECTED && !file.GetMoniker());
        host.stream = &stream;
        CHECK(file.OpenWith(L"known:name", &host, nullptr) && stream.references == 2);
    }
    CHECK(stream.references == 1 && host.references == 1);
    CHECK(moniker->Release() == 0);
}

// Both classes are exported, but the public headers do not declare them.
#define IMPORTED __declspec(dllimport)
class __declspec(novtable) CResetPropExchange : public CPropExchange {
public:
    IMPORTED CResetPropExchange();
    IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override;
    IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override;
    IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override;
    IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override;
};
class __declspec(novtable) CBlobProperty : public IPersistStream {
public:
    IMPORTED explicit CBlobProperty(HGLOBAL blob);
    IMPORTED HGLOBAL GetBlob();
    IMPORTED STDMETHODIMP QueryInterface(REFIID iid, void** result) override;
    IMPORTED STDMETHODIMP_(ULONG) AddRef() override;
    IMPORTED STDMETHODIMP_(ULONG) Release() override;
    IMPORTED STDMETHODIMP GetClassID(CLSID* type) override;
    IMPORTED STDMETHODIMP IsDirty() override;
    IMPORTED STDMETHODIMP Load(IStream* stream) override;
    IMPORTED STDMETHODIMP Save(IStream* stream, BOOL clear) override;
    IMPORTED STDMETHODIMP GetSizeMax(ULARGE_INTEGER* size) override;
    BYTE m_room[64];                // its members are not known here
};

static HGLOBAL NewBlob(const char* text) {
    const DWORD count = static_cast<DWORD>(std::strlen(text));
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(count) + count);
    BYTE* bytes = static_cast<BYTE*>(::GlobalLock(blob));
    std::memcpy(bytes, &count, sizeof(count));
    std::memcpy(bytes + sizeof(count), text, count);
    ::GlobalUnlock(blob);
    return blob;
}

static bool IsBlob(HGLOBAL blob, const char* text) {
    const size_t count = std::strlen(text);
    if (!blob || ::GlobalSize(blob) < sizeof(DWORD) + count) return false;
    const BYTE* bytes = static_cast<const BYTE*>(::GlobalLock(blob));
    DWORD stored;
    std::memcpy(&stored, bytes, sizeof(stored));
    const bool equal = stored == count && std::memcmp(bytes + sizeof(stored), text, count) == 0;
    ::GlobalUnlock(blob);
    return equal;
}

static void TestDefaults() {
    CResetPropExchange exchange;
    CPropExchange* properties = &exchange;
    CHECK(properties->IsLoading());
    long number = 1;
    BOOL flag = FALSE;
    CString text(L"old");
    CHECK(PX_Long(properties, L"Number", number, 42) && number == 42);
    CHECK(PX_Bool(properties, L"Flag", flag, TRUE) && flag == TRUE);
    CHECK(PX_String(properties, L"Text", text, L"new") && text == L"new");
    CHECK(!PX_Long(properties, L"Number", number) && number == 42);       // no default

    HGLOBAL standard = NewBlob("standard"), blob = NewBlob("x");
    CHECK(PX_Blob(properties, L"Blob", blob, standard) && blob != standard && IsBlob(blob, "standard"));
    CHECK(PX_Blob(properties, L"Blob", blob) && !blob);

    CFontHolder font(nullptr);
    FONTDESC description = {sizeof(description), const_cast<LPOLESTR>(L"Arial")};
    description.cySize.int64 = 140000;
    description.sWeight = FW_BOLD;
    CHECK(PX_Font(properties, L"Font", font, &description) && font.m_pFont);
    short weight = 0;
    CHECK(font.m_pFont && font.m_pFont->get_Weight(&weight) == S_OK && weight == FW_BOLD);
    font.ReleaseFont();

    IStream* stream = nullptr;
    ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    CBlobProperty* saved = new CBlobProperty(standard);
    IPersistStream* persist = saved;
    ULARGE_INTEGER size;
    CHECK(persist->GetSizeMax(&size) == S_OK && size.QuadPart == 12 && persist->Save(stream, TRUE) == S_OK);
    CHECK(persist->Release() == 0);
    stream->Seek({}, STREAM_SEEK_SET, nullptr);
    CBlobProperty* loaded = new CBlobProperty(nullptr);
    persist = loaded;
    CHECK(!loaded->GetBlob() && persist->Load(stream) == S_OK && IsBlob(loaded->GetBlob(), "standard"));
    CHECK(FAILED(persist->Load(stream)) && IsBlob(loaded->GetBlob(), "standard"));      // nothing left to read
    ::GlobalFree(loaded->GetBlob());
    persist->Release();
    stream->Release();
    ::GlobalFree(standard);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) || !AfxOleInit()) {
        std::printf("no start\n");
        return 1;
    }
    TestConnections();
    TestMonikerFile();
    TestDefaults();
    std::printf(failures ? "%d failures\n" : "ole connections: passed\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
