// CPropertySet: the bytes of a serialized property set, reading them back,
// several sections, damaged data.
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <vector>

// The property set classes are exported but not declared in public headers.
#define IMPORTED __declspec(dllimport)
class IMPORTED CProperty {
public:
    CProperty();
    ~CProperty();
    BOOL Set(DWORD, void* const, DWORD);
    void* Get(DWORD*);

private:
    void* storage[8];
};
class IMPORTED CPropertySection {
public:
    CPropertySection();
    explicit CPropertySection(CLSID);
    ~CPropertySection();
    CLSID GetFormatID();
    DWORD GetSize();
    DWORD GetCount();
    BOOL SetName(DWORD, LPCTSTR);
    BOOL SetSectionName(LPCTSTR);
    LPCTSTR GetSectionName();

private:
    void* storage[64];
};
class IMPORTED CPropertySet {
public:
    CPropertySet();
    explicit CPropertySet(CLSID);
    ~CPropertySet();
    void AddProperty(CLSID, CProperty*);
    CPropertySection* AddSection(CLSID);
    void AddSection(CPropertySection*);
    void* Get(CLSID, DWORD);
    void* Get(CLSID, DWORD, DWORD*);
    WORD GetByteOrder();
    CLSID GetClassID();
    DWORD GetCount();
    WORD GetFormatVersion();
    CPtrList* GetList();
    DWORD GetOSVersion();
    CProperty* GetProperty(CLSID, DWORD);
    CPropertySection* GetSection(CLSID);
    BOOL ReadFromStream(IStream*);
    void Remove(CLSID);
    void Remove(CLSID, DWORD);
    void RemoveAll();
    BOOL Set(CLSID, DWORD, void*);
    BOOL Set(CLSID, DWORD, void*, DWORD);
    void SetClassID(CLSID);
    void SetFormatVersion(WORD);
    void SetOSVersion(DWORD);
    BOOL WriteToStream(IStream*);

private:
    void* storage[64];
};

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

using Bytes = std::vector<BYTE>;
const CLSID First = {0x11111111, 2, 3, {4, 5, 6, 7, 8, 9, 10, 11}};
const CLSID Second = {0x22222222, 2, 3, {4, 5, 6, 7, 8, 9, 10, 11}};
const CLSID Third = {0x33333333, 2, 3, {4, 5, 6, 7, 8, 9, 10, 11}};

CComPtr<IStream> Open(const Bytes& bytes) {
    CComPtr<IStream> stream;
    ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    stream->SetSize(ULARGE_INTEGER{});
    if (!bytes.empty()) stream->Write(bytes.data(), ULONG(bytes.size()), nullptr);
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    return stream;
}

Bytes Contents(IStream* stream) {
    STATSTG info = {};
    stream->Stat(&info, STATFLAG_NONAME);
    Bytes bytes(info.cbSize.LowPart);
    ULONG read = 0;
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    if (!bytes.empty()) stream->Read(bytes.data(), ULONG(bytes.size()), &read);
    return bytes;
}

Bytes Write(CPropertySet& set) {
    CComPtr<IStream> stream = Open({});
    CHECK(set.WriteToStream(stream));
    return Contents(stream);
}

void TestSections() {
    CPropertySet set;
    CHECK(set.GetByteOrder() == 0xFFFE && set.GetFormatVersion() == 0 && set.GetOSVersion() == 0);
    CHECK(set.GetClassID() == CLSID_NULL && set.GetCount() == 0 && set.GetList()->IsEmpty());
    set.SetClassID(Third);
    set.SetFormatVersion(7);
    set.SetOSVersion(9);
    CHECK(set.GetClassID() == Third && set.GetFormatVersion() == 7 && set.GetOSVersion() == 9);

    short value = 5;
    DWORD size = 77;
    CHECK(!set.Get(First, 1, &size) && size == 77 && !set.GetProperty(First, 1) && !set.GetSection(First));
    CHECK(!set.Set(First, 1, &value) && set.GetCount() == 0);           // needs a type first
    CHECK(set.Set(First, 1, &value, VT_I2) && set.GetCount() == 1);     // adds the section
    CHECK(set.Get(First, 1) && *static_cast<short*>(set.Get(First, 1)) == 5);
    value = 6;
    CHECK(set.Set(First, 1, &value) && *static_cast<short*>(set.Get(First, 1)) == 6);
    CHECK(!set.Set(First, 2, &value));

    CPropertySection* first = set.GetSection(First);
    CHECK(first && first->GetFormatID() == First && set.AddSection(First) == first && set.GetCount() == 1);
    // A section of the program is added even if the format is there already.
    set.AddSection(new CPropertySection(First));
    CHECK(set.GetCount() == 2 && set.GetSection(First) == first);
    CHECK(set.AddSection(Second) == set.GetSection(Second) && set.GetCount() == 3);

    auto* property = new CProperty;
    property->Set(4, &value, VT_I2);
    set.AddProperty(Second, property);
    CHECK(set.GetProperty(Second, 4) == property);
    set.Remove(Second, 5);
    set.Remove(Third, 4);
    CHECK(set.GetSection(Second)->GetCount() == 1);
    set.Remove(Second, 4);
    CHECK(set.GetSection(Second)->GetCount() == 0);

    set.Remove(First);
    CHECK(set.GetCount() == 2 && set.GetSection(First) && set.GetSection(First) != first);
    set.Remove(Third);
    CHECK(set.GetCount() == 2);
    set.RemoveAll();
    CHECK(set.GetCount() == 0 && set.GetClassID() == Third);
}

void TestBytes() {
    CPropertySet set(Third);
    set.SetFormatVersion(1);
    set.SetOSVersion(0x20006);
    const Bytes header = {
        0xFE, 0xFF, 1, 0, 6, 0, 2, 0,
        0x33, 0x33, 0x33, 0x33, 2, 0, 3, 0, 4, 5, 6, 7, 8, 9, 10, 11};
    Bytes expected = header;
    expected.insert(expected.end(), 4, 0);
    CHECK(Write(set) == expected);   // no sections

    long number = 0x01020304;
    CHECK(set.Set(First, 5, &number, VT_I4));
    set.GetSection(First)->SetSectionName(L"One");
    set.GetSection(First)->SetName(5, L"Age");
    set.AddSection(Second);
    expected = header;
    const Bytes rest = {
        2, 0, 0, 0,                                                            // sections
        0x11, 0x11, 0x11, 0x11, 2, 0, 3, 0, 4, 5, 6, 7, 8, 9, 10, 11, 68, 0, 0, 0,
        0x22, 0x22, 0x22, 0x22, 2, 0, 3, 0, 4, 5, 6, 7, 8, 9, 10, 11, 128, 0, 0, 0,
        60, 0, 0, 0, 2, 0, 0, 0,                                               // first section
        5, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0,
        3, 0, 0, 0, 4, 3, 2, 1,
        2, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 'O', 'n', 'e', 0,
        5, 0, 0, 0, 4, 0, 0, 0, 'a', 'g', 'e', 0,
        29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0,                      // second section
        1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0};
    expected.insert(expected.end(), rest.begin(), rest.end());
    const Bytes written = Write(set);
    CHECK(written == expected);

    CPropertySet copy;
    copy.AddSection(Third);
    CHECK(copy.ReadFromStream(Open(written)));
    CHECK(copy.GetCount() == 2 && copy.GetClassID() == Third && !copy.GetSection(Third));
    CHECK(copy.Get(First, 5) && *static_cast<long*>(copy.Get(First, 5)) == number);
    CHECK(!wcscmp(copy.GetSection(First)->GetSectionName(), L"One") && copy.GetSection(First)->GetSize() == 60);
    CHECK(copy.GetOSVersion() == 0x20006 && Write(copy) == written);

    // Positions of sections count from the start of the stream.
    CComPtr<IStream> stream = Open({1, 2, 3, 4});
    LARGE_INTEGER four;
    four.QuadPart = 4;
    stream->Seek(four, STREAM_SEEK_SET, nullptr);
    CHECK(set.WriteToStream(stream));
    const Bytes moved = Contents(stream);
    CHECK(moved.size() == written.size() + 4 && moved[4] == 0xFE && moved[4 + 44] == 72 && moved[4 + 64] == 132);
}

void TestDamage() {
    CPropertySet set(Third);
    short value = 3;
    set.Set(First, 5, &value, VT_I2);
    set.Set(Second, 6, &value, VT_I2);
    const Bytes written = Write(set);
    const auto read = [&](CPropertySet& target, std::size_t size) {
        return target.ReadFromStream(Open(Bytes(written.begin(), written.begin() + size)));
    };
    {
        CPropertySet target;
        target.AddSection(Third);
        CHECK(!read(target, 0) && target.GetCount() == 0);
    }
    {
        CPropertySet target;
        CHECK(!read(target, 20) && target.GetCount() == 0 && target.GetClassID().Data1 == Third.Data1);
    }
    {
        CPropertySet target;   // the table ends after the first section
        CHECK(!read(target, 50) && target.GetCount() == 1 && target.GetSection(First)->GetCount() == 0);
    }
    {
        CPropertySet target;   // a complete table is enough
        CHECK(read(target, 68) && target.GetCount() == 2 && !target.Get(First, 5));
    }
    {
        Bytes changed = written;
        changed[0] = 1;
        changed[2] = 9;
        CPropertySet target;   // neither the byte order nor the version matter
        CHECK(target.ReadFromStream(Open(changed)) && target.GetByteOrder() == 0xFF01 && target.GetFormatVersion() == 9);
        CHECK(target.Get(Second, 6) != nullptr);
    }
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && SUCCEEDED(::OleInitialize(nullptr)));
    TestSections();
    TestBytes();
    TestDamage();
    if (failures) std::printf("property set: %d failures\n", failures);
    else std::printf("property set: ok\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
