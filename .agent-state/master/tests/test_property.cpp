// The values of OLE property sets: their form in memory and in a stream, and
// damaged streams.
#include <afxwin.h>
#include <atlbase.h>
#include <cstdio>
#include <cstring>
#include <vector>

// The class is exported but not declared in the public headers.
class __declspec(dllimport) CProperty {
public:
    CProperty();
    CProperty(DWORD, const LPVOID, DWORD);
    ~CProperty();
    BOOL Set(DWORD, const LPVOID, DWORD);
    BOOL Set(const LPVOID, DWORD);
    BOOL Set(const LPVOID);
    LPVOID Get(DWORD*);
    LPVOID Get();
    DWORD GetType();
    void SetType(DWORD);
    DWORD GetID();
    void SetID(DWORD);
    LPVOID GetRawValue();
    BOOL WriteToStream(IStream*);
    BOOL ReadFromStream(IStream*);

private:
    void* storage[8];
};

int g_checks = 0, g_failures = 0;
void Check(bool ok, const char* text, int line) {
    ++g_checks;
    if (ok) return;
    ++g_failures;
    printf("FAILED line %d: %s\n", line, text);
}
#define CHECK(expression) Check(!!(expression), #expression, __LINE__)

CWinApp g_app;
using Bytes = std::vector<BYTE>;

CComPtr<IStream> Open(const Bytes& bytes) {
    CComPtr<IStream> stream;
    CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    if (!bytes.empty()) stream->Write(bytes.data(), ULONG(bytes.size()), nullptr);
    ULARGE_INTEGER size;
    size.QuadPart = bytes.size();
    stream->SetSize(size);
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    return stream;
}
Bytes Written(CProperty& property) {
    CComPtr<IStream> stream = Open({});
    CHECK(property.WriteToStream(stream));
    STATSTG status{};
    stream->Stat(&status, STATFLAG_NONAME);
    Bytes bytes(size_t(status.cbSize.QuadPart));
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    if (!bytes.empty()) stream->Read(bytes.data(), ULONG(bytes.size()), nullptr);
    return bytes;
}
bool Holds(CProperty& property, const void* expected, DWORD size) {
    DWORD got = ~size;
    const void* value = property.Get(&got);
    return value && got == size && !std::memcmp(value, expected, size) && value == property.Get();
}

void TestValues() {
    CProperty property;
    DWORD size = 1;
    CHECK(property.GetID() == 0 && property.GetType() == VT_EMPTY && !property.Get(&size) && size == 0);
    long number = 0x01020304;
    CHECK(property.Set(9, &number, VT_I4) && property.GetID() == 9 && property.GetType() == VT_I4);
    CHECK(Holds(property, &number, sizeof number));
    CHECK(Written(property) == Bytes({3, 0, 0, 0, 4, 3, 2, 1}));
    short small_ = 0x0506;
    CHECK(property.Set(&small_, VT_I2) && property.GetID() == 9 && Holds(property, &small_, sizeof small_));
    CHECK(Written(property) == Bytes({2, 0, 0, 0, 6, 5, 0, 0}));   // filled up to four bytes
    CHECK(property.Set(nullptr) && !property.GetRawValue() && property.GetType() == VT_I2);
    CHECK(!property.Set(&number, VT_NULL) && !property.GetRawValue());
}

void TestStrings() {
    char narrow[] = "abc";
    wchar_t wide[] = L"abc";
    CProperty ansi(1, narrow, VT_LPSTR), text(2, wide, VT_LPWSTR), basic(3, wide, VT_BSTR);
    CHECK(Holds(ansi, "abc", 4) && Holds(text, L"abc", 8));
    CHECK(Written(ansi) == Bytes({30, 0, 0, 0, 4, 0, 0, 0, 'a', 'b', 'c', 0}));
    CHECK(Written(text) == Bytes({31, 0, 0, 0, 4, 0, 0, 0, 'a', 0, 'b', 0, 'c', 0, 0, 0}));
    CHECK(Written(basic) == Bytes({8, 0, 0, 0, 4, 0, 0, 0, 'a', 'b', 'c', 0}));
    CProperty copy;
    CHECK(copy.ReadFromStream(Open(Written(basic))) && copy.GetType() == VT_BSTR);
    CHECK(!std::memcmp(copy.GetRawValue(), basic.GetRawValue(), 4 + 8));
    CHECK(copy.ReadFromStream(Open(Written(text))) && Holds(copy, L"abc", 8));
}

void TestCounted() {
    const struct { DWORD count; BYTE data[8]; } blob = {5, {1, 2, 3, 4, 5}};
    CProperty property(1, const_cast<void*>(static_cast<const void*>(&blob)), VT_BLOB);
    CHECK(Written(property) == Bytes({65, 0, 0, 0, 5, 0, 0, 0, 1, 2, 3, 4, 5, 0, 0, 0}));
    CProperty copy;
    CHECK(copy.ReadFromStream(Open(Written(property))) && !std::memcmp(copy.GetRawValue(), &blob, 9));
    struct { DWORD count; short data[3]; } numbers = {3, {1, 2, 3}};
    CProperty vector(2, &numbers, VT_VECTOR | VT_I2);
    CHECK(Holds(vector, &numbers, 10) && Written(vector) == Bytes({2, 16, 0, 0, 3, 0, 0, 0, 1, 0, 2, 0, 3, 0, 0, 0}));
    CHECK(copy.ReadFromStream(Open(Written(vector))) && Holds(copy, &numbers, 10));
}

void TestDamage() {
    long number = 5;
    for (const Bytes& bytes : {Bytes{}, Bytes{3, 0}, Bytes{3, 0, 0, 0}, Bytes{3, 0, 0, 0, 1, 2}, Bytes{1, 0, 0, 0, 5, 6, 7, 8},
                               Bytes{65, 0, 0, 0, 9, 0, 0, 0, 1, 2}, Bytes{31, 0, 0, 0, 9, 0, 0, 0, 'a', 0},
                               Bytes{2, 16, 0, 0, 9, 0, 0, 0, 1, 0}}) {
        CProperty property(1, &number, VT_I4);
        CHECK(!property.ReadFromStream(Open(bytes)));
    }
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 2;
    ::OleInitialize(nullptr);
    TestValues();
    TestStrings();
    TestCounted();
    TestDamage();
    if (!g_failures) printf("Property values: %d checks passed\n", g_checks);
    else printf("Property values: %d of %d checks FAILED\n", g_failures, g_checks);
    ::TerminateProcess(::GetCurrentProcess(), g_failures ? 1 : 0);
}
