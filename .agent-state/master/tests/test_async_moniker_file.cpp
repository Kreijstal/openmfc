// CAsyncMonikerFile with a bind host and a stream of the test: which events
// arrive, what the file knows during them, how it ends, and what happens when
// it is closed or deleted in the middle. At the end a local file is loaded.
#include <afxwin.h>
#include <afxole.h>
#include <afxctl.h>
#include <urlmon.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

std::string calls;
void Log(const char* format, ...) {
    char text[100];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    if (!calls.empty()) calls += ' ';
    calls += text;
}
#define CHECK_LOG(expected) do { std::string log_; log_.swap(calls); if (log_ != (expected)) { \
    ++failures; std::printf("FAIL line %d: '%s'\n", __LINE__, log_.c_str()); } } while (0)

template<class Interface> struct Object : Interface {
    LONG references = 1;
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != __uuidof(Interface)) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
};

struct Stream final : Object<IStream> {
    std::string data;
    std::size_t position = 0;
    HRESULT atEnd = E_PENDING;
    STDMETHODIMP Read(void* buffer, ULONG size, ULONG* read) override {
        const std::size_t count = size < data.size() - position ? size : data.size() - position;
        std::memcpy(buffer, data.data() + position, count);
        position += count;
        if (read) *read = static_cast<ULONG>(count);
        return count == size ? S_OK : atEnd;
    }
    STDMETHODIMP Write(const void*, ULONG, ULONG*) override { return E_NOTIMPL; }
    STDMETHODIMP Seek(LARGE_INTEGER, DWORD, ULARGE_INTEGER*) override { return E_NOTIMPL; }
    STDMETHODIMP SetSize(ULARGE_INTEGER) override { return E_NOTIMPL; }
    STDMETHODIMP CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*) override { return E_NOTIMPL; }
    STDMETHODIMP Commit(DWORD) override { return S_OK; }
    STDMETHODIMP Revert() override { return S_OK; }
    STDMETHODIMP LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP Stat(STATSTG* status, DWORD) override { std::memset(status, 0, sizeof(*status)); return S_OK; }
    STDMETHODIMP Clone(IStream**) override { return E_NOTIMPL; }
};

struct Binding final : Object<IBinding> {
    IBindStatusCallback* callback = nullptr;   // hears of the abort
    STDMETHODIMP Abort() override {
        Log("Abort");
        if (IBindStatusCallback* target = callback) {
            callback = nullptr;
            target->OnStopBinding(E_ABORT, nullptr);
        }
        return S_OK;
    }
    STDMETHODIMP Suspend() override { return E_NOTIMPL; }
    STDMETHODIMP Resume() override { return E_NOTIMPL; }
    STDMETHODIMP SetPriority(LONG) override { return E_NOTIMPL; }
    STDMETHODIMP GetPriority(LONG*) override { return E_NOTIMPL; }
    STDMETHODIMP GetBindResult(CLSID*, DWORD*, LPOLESTR*, DWORD*) override { return E_NOTIMPL; }
};

// Binds nothing itself: the test sends the events to the callback.
struct Host final : Object<IBindHost> {
    IBindStatusCallback* callback = nullptr;
    IStream* stream = nullptr;
    HRESULT result = MK_S_ASYNCHRONOUS;
    ~Host() { DropCallback(); }
    void DropCallback() { if (callback) callback->Release(); callback = nullptr; }
    STDMETHODIMP CreateMoniker(LPOLESTR, IBindCtx*, IMoniker** moniker, DWORD) override {
        return ::CreateURLMoniker(nullptr, L"file:///c:/openmfc-test", moniker);
    }
    STDMETHODIMP MonikerBindToStorage(IMoniker*, IBindCtx*, IBindStatusCallback* target, REFIID iid, void** object) override {
        CHECK(iid == IID_IStream);
        DropCallback();
        callback = target;
        if (callback) callback->AddRef();
        *object = nullptr;
        if (stream && SUCCEEDED(result)) {
            stream->AddRef();
            *object = stream;
        }
        return result;
    }
    STDMETHODIMP MonikerBindToObject(IMoniker*, IBindCtx*, IBindStatusCallback*, REFIID, void**) override { return E_NOTIMPL; }
};

FORMATETC format = {CF_TEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_ISTREAM};
HRESULT Send(IBindStatusCallback* callback, DWORD flags, DWORD size, IStream* stream) {
    STGMEDIUM medium = {};
    medium.tymed = TYMED_ISTREAM;
    medium.pstm = stream;
    return callback->OnDataAvailable(flags, size, &format, &medium);
}

struct File final : CAsyncMonikerFile {
    std::string data;
    int fail = 0;             // 1: a file error, 2: no memory
    const char* closeIn = "";
    bool remove = false;      // instead of closing

    void Event(const char* name) {
        Log("%s", name);
        if (fail == 1) AfxThrowFileException(CFileException::accessDenied);
        if (fail == 2) AfxThrowMemoryException();
        if (std::strcmp(name, closeIn)) return;
        if (remove) delete this;
        else Close();
    }
    void OnStartBinding() override { CHECK(GetBinding()); Event("Start"); }
    void OnProgress(ULONG progress, ULONG maximum, ULONG status, LPCTSTR text) override {
        CHECK(progress == 1 && maximum == 2 && status == 3 && text && !wcscmp(text, L"text"));
        Event("Progress");
    }
    void OnLowResource() override { Event("Low"); }
    void OnDataAvailable(DWORD size, DWORD flags) override {
        CHECK(GetFormatEtc() == &format);
        Log("Data%lu,%lu", size, flags);
        char buffer[4];
        for (UINT count; (count = Read(buffer, sizeof(buffer))) != 0;) data.append(buffer, count);
    }
    void OnStopBinding(HRESULT result, LPCTSTR error) override {
        CHECK(m_bStopBindingReceived);
        Log("Stop%08lx%s", static_cast<ULONG>(result), error ? "text" : "");
        CAsyncMonikerFile::OnStopBinding(result, error);
        if (!std::strcmp(closeIn, "Stop")) Close();
    }
};

void TestEvents() {
    Host host;
    Stream stream;
    Binding binding;
    CFileException error;
    File file;
    CHECK(!file.GetBinding() && !file.GetFormatEtc() && !file.GetStream());
    file.Close();
    CHECK(file.Open(L"test:address", &host, &error) && error.m_cause == CFileException::none);
    CHECK(file.GetMoniker() && !file.GetStream() && host.callback);
    IBindStatusCallback* callback = host.callback;
    if (!callback) return;

    BINDINFO info = {};
    DWORD flags = 0;
    LONG priority = 7;
    CHECK(callback->GetBindInfo(&flags, &info) == E_INVALIDARG);
    info.cbSize = sizeof(info);
    CHECK(callback->GetBindInfo(&flags, &info) == S_OK && flags == (BINDF_ASYNCHRONOUS | BINDF_ASYNCSTORAGE));
    CHECK(callback->GetPriority(&priority) == S_OK && priority == THREAD_PRIORITY_NORMAL);
    CHECK(callback->GetPriority(nullptr) == E_POINTER && callback->OnStartBinding(0, nullptr) == E_POINTER);
    CHECK(callback->OnStartBinding(0, &binding) == S_OK && file.GetBinding() == &binding && binding.references == 2);
    CHECK(callback->OnProgress(1, 2, 3, L"text") == S_OK && callback->OnLowResource(0) == S_OK);
    CHECK(FAILED(callback->OnObjectAvailable(IID_IUnknown, &binding)));
    CHECK_LOG("Start Progress Low");

    // The data comes in pieces; its end is not an error before the last one.
    stream.data = "first part";
    CHECK(Send(callback, BSCF_FIRSTDATANOTIFICATION, 10, &stream) == S_OK && file.data == "first part");
    CHECK(file.GetStream() == &stream && !file.GetFormatEtc());
    stream.data += ", second part";
    CHECK(Send(callback, BSCF_LASTDATANOTIFICATION, 23, &stream) == S_OK && file.data == "first part, second part");
    CHECK_LOG("Data10,1 Data23,4");
    stream.atEnd = E_FAIL;
    char byte;
    try {
        file.Read(&byte, 1);
        CHECK(!"an error of the stream");
    } catch (CFileException* problem) {
        CHECK(problem->m_cause == CFileException::genericException);
        problem->Delete();
    }

    CHECK(callback->OnStopBinding(S_OK, L"ready") == S_OK);
    CHECK_LOG("Stop00000000text");
    CHECK(callback->OnProgress(1, 2, 3, L"text") == E_FAIL && file.GetStream() == &stream);
    file.Close();
    CHECK_LOG("");   // nothing to abort any more
    CHECK(!file.GetStream() && !file.GetMoniker() && !file.GetBinding());
    CHECK(stream.references == 1 && binding.references == 1);
    calls.clear();
}

void TestErrors() {
    // Exceptions in an event do not get to the server.
    for (int fail = 1; fail <= 2; ++fail) {
        Host host;
        Binding binding;
        File file;
        CHECK(file.Open(L"test:address", &host));
        file.fail = fail;
        const HRESULT expected = fail == 1 ? E_UNEXPECTED : E_OUTOFMEMORY;
        CHECK(host.callback && host.callback->OnStartBinding(0, &binding) == expected);
        CHECK(host.callback && host.callback->OnLowResource(0) == expected);
    }
    // A bind host that fails, and an error object that still has an error.
    Host host;
    File file;
    CFileException error;
    host.result = STG_E_FILENOTFOUND;
    CHECK(!file.Open(L"test:address", &host, &error) && error.m_cause == CFileException::fileNotFound);
    host.result = MK_S_ASYNCHRONOUS;
    CHECK(!file.Open(L"test:address", &host, &error));
    CHECK(file.Open(L"test:address", &host, nullptr));
    // The stream may also be there at once.
    Stream stream;
    stream.data = "now";
    host.stream = &stream;
    host.result = S_OK;
    char buffer[3];
    CHECK(file.Open(L"test:address", &host) && file.Read(buffer, 3) == 3 && !std::memcmp(buffer, "now", 3));
    file.Close();
    CHECK(stream.references == 1);
    calls.clear();
}

void TestEnd() {
    // Closing stops the transfer, and the file still hears that.
    for (const bool answer : {false, true}) {
        Host host;
        Binding binding;
        File file;
        CHECK(file.Open(L"test:address", &host) && host.callback && host.callback->OnStartBinding(0, &binding) == S_OK);
        if (answer) binding.callback = host.callback;
        file.Close();
        CHECK_LOG(answer ? "Start Abort Stop80004004" : "Start Abort");
        CHECK(binding.references == 1 && host.callback && host.callback->OnLowResource(0) == E_FAIL);
    }
    // Closed or deleted during an event.
    for (const bool remove : {false, true}) for (const char* event : {"Start", "Progress", "Low"}) {
        Host host;
        Binding binding;
        auto* file = new File;
        CHECK(file->Open(L"test:address", &host));
        file->closeIn = event;
        file->remove = remove;
        host.callback->OnStartBinding(0, &binding);
        host.callback->OnProgress(1, 2, 3, L"text");
        host.callback->OnLowResource(0);
        CHECK(host.callback->OnLowResource(0) == E_FAIL && binding.references == 1);
        if (!remove) {
            CHECK(!file->GetBinding() && !file->GetMoniker());
            delete file;
        }
        calls.clear();
    }
    Host host;
    File file;
    file.closeIn = "Stop";
    CHECK(file.Open(L"test:address", &host) && host.callback->OnStopBinding(S_OK, nullptr) == S_OK && !file.GetMoniker());
    calls.clear();
}

struct Path final : CDataPathProperty {
    std::string data;
    bool stopped = false;
    void OnDataAvailable(DWORD, DWORD) override {
        char buffer[1000];
        for (UINT count; (count = Read(buffer, sizeof(buffer))) != 0;) data.append(buffer, count);
    }
    void OnStopBinding(HRESULT result, LPCTSTR error) override {
        stopped = true;
        CDataPathProperty::OnStopBinding(result, error);
    }
};

void TestLocalFile() {
    wchar_t folder[MAX_PATH], name[MAX_PATH];
    ::GetTempPathW(MAX_PATH, folder);
    CHECK(::GetTempFileNameW(folder, L"omf", 0, name));
    std::string content;
    for (int i = 0; i < 200000; ++i) content += static_cast<char>('a' + i % 23);
    try {
        CFile file(name, CFile::modeCreate | CFile::modeWrite);
        file.Write(content.data(), static_cast<UINT>(content.size()));
    } catch (CException* error) {
        CHECK(!"the file can be written");
        error->Delete();
    }
    Path path;
    CHECK(path.Open(CString(L"file:///") + name));
    for (int i = 0; i < 200 && !path.stopped; ++i) {
        for (MSG message; ::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE);) ::DispatchMessage(&message);
        ::Sleep(5);
    }
    CHECK(path.stopped && path.data == content);
    path.Close();
    ::DeleteFileW(name);
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    TestEvents();
    TestErrors();
    TestEnd();
    TestLocalFile();
    std::printf(failures ? "asynchronous files: %d failures\n" : "asynchronous files: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
