// Properties of a control in a section of an OLE property set: the bytes that
// are written, reading them back, names, defaults, conversions and objects.
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <cstring>
#include <vector>

#include <cstdio>
#include <cstring>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code != 0xc0000005 && code != 0xe06d7363 && code != 0xc0000374 && code != 0xc0000409 && code != 0xc00000fd) return 0;
    void* frames[40]; const int count = ::RtlCaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG exception %lx at %p kind %llx address %llx\n", code, info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { std::setvbuf(stdout, nullptr, _IONBF, 0); ::AddVectoredExceptionHandler(1, Report); } }; static Install install;
}


// The property set classes are exported but not declared in public headers.
#define IMPORTED __declspec(dllimport)
class CProperty;
class IMPORTED CPropertySection {
public:
    CPropertySection();
    explicit CPropertySection(CLSID);
    ~CPropertySection();
    CLSID GetFormatID();
    BOOL Set(DWORD, void*, DWORD);
    BOOL Set(DWORD, void*);
    void* Get(DWORD);
    void Remove(DWORD);
    void RemoveAll();
    CProperty* GetProperty(DWORD);
    DWORD GetSize();
    DWORD GetCount();
    BOOL WriteToStream(IStream*);
    BOOL ReadFromStream(IStream*, LARGE_INTEGER);
    BOOL GetID(LPCTSTR, DWORD*);
    BOOL SetName(DWORD, LPCTSTR);
    BOOL SetSectionName(LPCTSTR);
    LPCTSTR GetSectionName();

private:
    void* storage[64];
};

class CPropsetPropExchange : public CPropExchange {
public:
    IMPORTED CPropsetPropExchange(CPropertySection&, IStorage*, BOOL loading);
    IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override;
    IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override;
    IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override;
    IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override;

private:
    void* storage[32];
};

namespace {
CWinApp app;
int failures = 0;
#define CHECK_(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

using Bytes = std::vector<BYTE>;

CComPtr<IStream> Open(const Bytes& bytes) {
    CComPtr<IStream> stream;
    ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    ULARGE_INTEGER size;
    size.QuadPart = bytes.size();
    stream->SetSize(size);
    if (!bytes.empty()) stream->Write(bytes.data(), ULONG(bytes.size()), nullptr);
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    return stream;
}

Bytes Write(CPropertySection& section) {
    CComPtr<IStream> stream = Open({});
    CHECK(section.WriteToStream(stream));
    Bytes bytes(section.GetSize());
    ULONG read = 0;
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    stream->Read(bytes.data(), ULONG(bytes.size()), &read);
    CHECK(read == bytes.size());
    return bytes;
}

BOOL Read(CPropertySection& section, const Bytes& bytes) {
    return section.ReadFromStream(Open(bytes), LARGE_INTEGER{});
}

DWORD Number(CPropertySection& section, LPCTSTR name) {
    DWORD id = 0;
    return section.GetID(name, &id) ? id : 0;
}

void TestBytes() {
    CPropertySection section(CLSID_StdFont);
    CHECK(section.GetFormatID() == CLSID_StdFont);
    long number = 0x01020304;
    CHECK(section.Set(5, &number, VT_I4) && section.SetName(5, L"Age") && section.SetSectionName(L"Main"));
    const Bytes expected = {
        61, 0, 0, 0, 2, 0, 0, 0,                      // size, number of properties
        5, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0,
        3, 0, 0, 0, 4, 3, 2, 1,                       // VT_I4
        2, 0, 0, 0,                                   // dictionary
        0, 0, 0, 0, 5, 0, 0, 0, 'M', 'a', 'i', 'n', 0,
        5, 0, 0, 0, 4, 0, 0, 0, 'a', 'g', 'e', 0};
    const Bytes written = Write(section);
    CHECK(written == expected);
    CHECK(section.GetCount() == 2);  // the dictionary stays in the list

    CPropertySection copy;
    CHECK(Read(copy, written));
    CHECK(copy.GetCount() == 1 && Number(copy, L"AGE") == 5 && !std::wcscmp(copy.GetSectionName(), L"Main"));
    CHECK(copy.Get(5) && *static_cast<long*>(copy.Get(5)) == number);

    // Damaged data: what was read stays.
    Bytes cut(written.begin(), written.begin() + 16);
    CHECK(!Read(copy, cut) && copy.GetCount() == 1);
    CHECK(!Read(copy, {1, 2}) && copy.GetCount() == 0);
}

void TestNames() {
    CPropertySection section;
    DWORD id = 77;
    CHECK(section.SetName(3, L"One") && !section.SetName(4, L"oNE") && section.SetName(3, L"Two"));
    CHECK(Number(section, L"ONE") == 3 && Number(section, L"two") == 3 && !section.GetID(L"three", &id) && id == 77);
    short value = 9;
    CHECK(!section.Set(3, &value) && section.Set(3, &value, VT_I2) && section.Set(3, &value));
    CHECK(section.GetProperty(3) && !section.GetProperty(4));
    section.Remove(4);
    section.Remove(3);
    CHECK(!section.GetProperty(3) && Number(section, L"one") == 3);
    section.RemoveAll();
    CHECK(Number(section, L"one") == 3);
}

HGLOBAL MakeBlob(DWORD count) {
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD) + count);
    BYTE* bytes = static_cast<BYTE*>(::GlobalLock(blob));
    std::memcpy(bytes, &count, sizeof(count));
    for (DWORD i = 0; i < count; ++i) bytes[sizeof(count) + i] = BYTE(i + 1);
    ::GlobalUnlock(blob);
    return blob;
}

BOOL IsBlob(HGLOBAL blob, DWORD count) {
    const BYTE* bytes = blob ? static_cast<BYTE*>(::GlobalLock(blob)) : nullptr;
    if (!bytes) return FALSE;
    DWORD stored;
    std::memcpy(&stored, bytes, sizeof(stored));
    BOOL result = stored == count;
    for (DWORD i = 0; result && i < count; ++i) result = bytes[sizeof(count) + i] == i + 1;
    ::GlobalUnlock(blob);
    return result;
}

void TestExchange() {
    CPropertySection section;
    {
        CPropsetPropExchange save(section, nullptr, FALSE);
        CHECK(!save.IsLoading() && !save.IsAsynchronous() && save.GetVersion() == 0);
        long number = 300;
        double real = 2.5;
        BOOL flag = 7;
        CString text = L"wide text";
        HGLOBAL blob = MakeBlob(5), none = nullptr;
        CHECK(PX_Long(&save, L"number", number) && PX_Double(&save, L"real", real) && PX_Bool(&save, L"flag", flag));
        CHECK(Number(section, L"number") == 256 && Number(section, L"flag") == 258);
        CHECK(PX_Long(&save, L"default", number, 300) && !Number(section, L"default"));
        CHECK(!PX_Long(&save, L"number", number));                        // the name is taken, a number is used up
        CHECK(PX_Blob(&save, L"blob", blob, blob) && Number(section, L"blob") == 260);
        CHECK(PX_Blob(&save, L"none", none));
        CHECK(PX_String(&save, L"literal", text, L"other"));
        CHECK(PX_String(&save, L"same", text, L"wide text") && !Number(section, L"same"));
        ::GlobalFree(blob);
        CHECK(!std::strcmp(static_cast<char*>(section.Get(Number(section, L"literal"))), "w"));
    }

    CPropertySection copy;
    CHECK(Read(copy, Write(section)));
    CPropsetPropExchange load(copy, nullptr, TRUE);
    CHECK(load.IsLoading());
    long number = 0;
    short narrow = 0;
    double real = 0;
    BOOL flag = 9;
    CString text = L"old";
    CY money = {};
    CHECK(PX_Long(&load, L"NUMBER", number) && number == 300);
    CHECK(PX_Short(&load, L"number", narrow) && narrow == 300);
    CHECK(PX_Double(&load, L"number", real) && real == 300);
    CHECK(PX_Bool(&load, L"flag", flag) && flag == TRUE);
    CHECK(PX_Short(&load, L"real", narrow) && narrow == 2);               // to the even number
    CHECK(PX_Currency(&load, L"real", money) && money.int64 == 25000);
    CHECK(PX_String(&load, L"literal", text) && text == L"w");
    CHECK(PX_String(&load, L"real", text) && text.IsEmpty());
    number = 5;
    CHECK(!PX_Long(&load, L"blob", number, 8) && number == 5);            // no default for a wrong type
    CHECK(!PX_Long(&load, L"missing", number) && number == 5);
    CHECK(PX_Long(&load, L"missing", number, 8) && number == 8);
    text = L"old";
    CHECK(!PX_String(&load, L"missing", text) && text == L"old");
    CHECK(PX_String(&load, L"missing", text, L"literal") && text == L"literal");
    CHECK(PX_String(&load, L"missing", text, CString(L"string")) && text == L"string");

    HGLOBAL blob = nullptr, preset = MakeBlob(2);
    CHECK(PX_Blob(&load, L"blob", blob) && IsBlob(blob, 5));
    CHECK(PX_Blob(&load, L"missing", blob, preset) && IsBlob(blob, 2) && blob != preset);
    CHECK(PX_Blob(&load, L"none", blob, preset) && !blob);
    CHECK(PX_Blob(&load, L"missing", blob) && !blob);
    ::GlobalFree(preset);
}

void TestConversions() {
    CPropertySection section;
    section.SetName(256, L"p");
    CPropsetPropExchange load(section, nullptr, TRUE);
    short narrow = 1;
    long number = 1;
    BOOL flag = 9;
    double real = 40000;
    section.Set(256, &real, VT_R8);
    CHECK(!PX_Short(&load, L"p", narrow, 3) && narrow == 1 && PX_Long(&load, L"p", number) && number == 40000);
    section.Set(256, const_cast<char*>("0"), VT_LPSTR);
    CHECK(PX_Bool(&load, L"p", flag) && !flag && !PX_Long(&load, L"p", number));
    section.Set(256, const_cast<char*>("text"), VT_LPSTR);
    flag = 9;
    CHECK(!PX_Bool(&load, L"p", flag) && flag == 9);
    section.Set(256, const_cast<wchar_t*>(L"wide"), VT_LPWSTR);
    CString text;
    CHECK(PX_String(&load, L"p", text) && text == L"wide");
}

// An object that saves one number, optionally as a property set.
const CLSID kClass = {0x5B2C7A10, 0x1111, 0x4222, {1, 2, 3, 4, 5, 6, 7, 8}};
int alive = 0;
struct Object final : IPersistStream, IDataObject {
    LONG refs = 1;
    bool describes;
    long value;
    Object(bool set, long number) : describes(set), value(number) { ++alive; }
    ~Object() { --alive; }
    IUnknown* Unknown() { return static_cast<IPersistStream*>(this); }

    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        *out = nullptr;
        if (id == IID_IUnknown || id == IID_IPersistStream) *out = static_cast<IPersistStream*>(this);
        if (describes && id == IID_IDataObject) *out = static_cast<IDataObject*>(this);
        if (!*out) return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG left = --refs;
        if (!left) delete this;
        return left;
    }
    STDMETHODIMP GetClassID(CLSID* id) override { *id = kClass; return S_OK; }
    STDMETHODIMP IsDirty() override { return S_FALSE; }
    STDMETHODIMP Load(IStream* stream) override { return stream->Read(&value, sizeof(value), nullptr); }
    STDMETHODIMP Save(IStream* stream, BOOL) override { return stream->Write(&value, sizeof(value), nullptr); }
    STDMETHODIMP GetSizeMax(ULARGE_INTEGER* size) override { size->QuadPart = sizeof(value); return S_OK; }

    // Only the header of a property set; the value takes the place of the system version.
    STDMETHODIMP GetData(FORMATETC* format, STGMEDIUM* medium) override {
        CHECK(format->tymed == TYMED_ISTREAM && format->dwAspect == DVASPECT_CONTENT && format->lindex == -1);
        Bytes header(28);
        header[0] = 0xFE;
        header[1] = 0xFF;
        std::memcpy(&header[4], &value, sizeof(value));
        std::memcpy(&header[8], &kClass, sizeof(kClass));
        *medium = {TYMED_ISTREAM};
        medium->pstm = Open(header).Detach();
        return S_OK;
    }
    STDMETHODIMP SetData(FORMATETC*, STGMEDIUM* medium, BOOL release) override {
        CHECK(medium->tymed == TYMED_ISTREAM && !release);
        DWORD start[2] = {};
        const HRESULT result = medium->pstm->Read(start, sizeof(start), nullptr);
        CHECK(start[0] == 0xFFFE);
        value = long(start[1]);
        return result;
    }
    STDMETHODIMP GetDataHere(FORMATETC*, STGMEDIUM*) override { return E_NOTIMPL; }
    STDMETHODIMP QueryGetData(FORMATETC*) override { return E_NOTIMPL; }
    STDMETHODIMP GetCanonicalFormatEtc(FORMATETC*, FORMATETC*) override { return E_NOTIMPL; }
    STDMETHODIMP EnumFormatEtc(DWORD, IEnumFORMATETC**) override { return E_NOTIMPL; }
    STDMETHODIMP DAdvise(FORMATETC*, DWORD, IAdviseSink*, DWORD*) override { return E_NOTIMPL; }
    STDMETHODIMP DUnadvise(DWORD) override { return E_NOTIMPL; }
    STDMETHODIMP EnumDAdvise(IEnumSTATDATA**) override { return E_NOTIMPL; }
};

struct Factory final : IClassFactory {
    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        *out = id == IID_IUnknown || id == IID_IClassFactory ? this : nullptr;
        return *out ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP CreateInstance(IUnknown*, REFIID id, void** out) override {
        Object* object = new Object(true, -1);
        const HRESULT result = object->QueryInterface(id, out);
        object->Release();
        return result;
    }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
} factory;

long ValueOf(IUnknown* object) { return static_cast<Object*>(static_cast<IPersistStream*>(object))->value; }

void TestObjects() {
    DWORD cookie = 0;
    CHECK(SUCCEEDED(::CoRegisterClassObject(kClass, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie)));
    {
        CComPtr<IUnknown> plain, set, none;
        plain.Attach((new Object(false, 41))->Unknown());
        set.Attach((new Object(true, 42))->Unknown());
        CPropertySection section;
        CPropsetPropExchange save(section, nullptr, FALSE);
        CHECK(PX_IUnknown(&save, L"plain", plain.p, IID_IUnknown) && PX_IUnknown(&save, L"set", set.p, IID_IUnknown));
        CHECK(PX_IUnknown(&save, L"none", none.p, IID_IUnknown) && !Number(section, L"none"));
        CHECK(PX_IUnknown(&save, L"same", set.p, IID_IUnknown, set) && !Number(section, L"same"));

        CPropertySection copy;
        CHECK(Read(copy, Write(section)));
        CPropsetPropExchange load(copy, nullptr, TRUE);
        CComPtr<IUnknown> object;
        CHECK(PX_IUnknown(&load, L"plain", object.p, IID_IUnknown) && object && ValueOf(object) == 41);
        // Delivered, although the result is FALSE.
        CHECK(!PX_IUnknown(&load, L"set", object.p, IID_IUnknown) && object && ValueOf(object) == 42);
        CHECK(PX_IUnknown(&load, L"missing", object.p, IID_IUnknown, plain) && object == plain);
        CHECK(!PX_IUnknown(&load, L"missing", object.p, IID_IUnknown) && !object);
    }
    CHECK(alive == 0);
    ::CoRevokeClassObject(cookie);
}

void TestFonts() {
    CPropertySection section;
    FONTDESC description = {sizeof(description), const_cast<LPOLESTR>(L"Arial")};
    description.cySize.int64 = 100000;
    description.sWeight = FW_BOLD;
    description.fItalic = TRUE;
    CFontHolder font(nullptr), empty(nullptr);
    font.InitializeFont(&description);
    CPropsetPropExchange save(section, nullptr, FALSE);
    CHECK(PX_Font(&save, L"empty", empty) && !Number(section, L"empty"));
    CHECK(PX_Font(&save, L"font", font) && Number(section, L"font") == 256);

    CPropertySection copy;
    CHECK(Read(copy, Write(section)));
    CPropsetPropExchange load(copy, nullptr, TRUE);
    CFontHolder loaded(nullptr);
    BOOL italic = FALSE;
    CHECK(PX_Font(&load, L"font", loaded) && loaded.m_pFont);
    { auto bytes = Write(section); std::printf("SEE section"); for (size_t i = 0; i < bytes.size(); ++i) std::printf("%s%02x", i % 32 ? " " : "\nSEE ", (unsigned char)bytes[i]); std::puts("");
      BSTR s = 0; CY c{}; BOOL b = 9, i = 9; SHORT w = 0; loaded.m_pFont->get_Name(&s); loaded.m_pFont->get_Size(&c); loaded.m_pFont->get_Bold(&b); loaded.m_pFont->get_Italic(&i); loaded.m_pFont->get_Weight(&w); std::printf("SEE loaded '%ls' size %lld bold %d weight %d italic %d\n", s, (long long)c.int64, b, w, i);
      IDataObject* d = nullptr; std::printf("SEE data object %08lx\n", font.m_pFont->QueryInterface(IID_IDataObject, (void**)&d)); }
    description.fItalic = FALSE;
    CHECK(!PX_Font(&load, L"missing", loaded, &description) && loaded.m_pFont);
    CHECK(loaded.m_pFont && SUCCEEDED(loaded.m_pFont->get_Italic(&italic)) && !italic);
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0);
    AfxOleInit();
    ::OleInitialize(nullptr);
    TestBytes();
    TestNames();
    TestExchange();
    TestConversions();
    TestObjects();
    TestFonts();
    if (failures) std::printf("%d failures\n", failures);
    else std::puts("property set exchange: ok");
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
