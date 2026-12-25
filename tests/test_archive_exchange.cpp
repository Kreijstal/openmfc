// CPropExchange with an archive: the exact bytes of each type of property,
// reading them back, damaged data, objects, and IPersistStreamInit and
// IPersistStorage of a control.
#include <afxctl.h>
#include <afxole.h>
#include <atlbase.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <vector>

// The class is exported but not declared in public headers.
#define IMPORTED __declspec(dllimport)
class CArchivePropExchange : public CPropExchange {
public:
    IMPORTED CArchivePropExchange(CArchive&);
    IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override;
    IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override;
    IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override;
    IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override;

private:
    void* storage[8];
};

namespace {
CWinApp app;
int checks = 0, failures = 0;
#define CHECK(test) do { ++checks; if (!(test)) { ++failures; std::printf("FAILED line %d: %s\n", __LINE__, #test); } } while (0)

using Bytes = std::vector<BYTE>;
using Exchange = std::function<void(CPropExchange*)>;
constexpr int kNone = -1;

// Runs an exchange and returns the cause of its archive exception.
int Run(CArchive& archive, const Exchange& exchange) {
    try {
        CArchivePropExchange properties(archive);
        exchange(&properties);
        archive.Close();
        return kNone;
    } catch (CArchiveException* error) {
        const int cause = error->m_cause;
        error->Delete();
        archive.Abort();
        return cause;
    }
}

Bytes Save(const Exchange& exchange, int expected = kNone) {
    CMemFile file;
    CArchive archive(&file, CArchive::store);
    CHECK(Run(archive, exchange) == expected);
    Bytes bytes(static_cast<size_t>(file.GetLength()));
    file.SeekToBegin();
    if (!bytes.empty()) file.Read(bytes.data(), static_cast<UINT>(bytes.size()));
    return bytes;
}
int Load(const Bytes& bytes, const Exchange& exchange) {
    CMemFile file;
    if (!bytes.empty()) file.Write(bytes.data(), static_cast<UINT>(bytes.size()));
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    return Run(archive, exchange);
}
Bytes First(const Bytes& bytes, size_t count) { return Bytes(bytes.begin(), bytes.begin() + (count < bytes.size() ? count : bytes.size())); }

void TestValues() {
    const Bytes version = Save([](CPropExchange* px) {
        CHECK(!px->IsLoading() && !px->IsAsynchronous() && px->GetVersion() == 0);
        DWORD loaded = 0x10001;
        CHECK(px->ExchangeVersion(loaded, 0x20002, FALSE) && px->GetVersion() == 0x10001);
        CHECK(px->ExchangeVersion(loaded, 0x20002, TRUE) && px->GetVersion() == 0x20002);
    });
    CHECK(version == Bytes({1, 0, 1, 0, 2, 0, 2, 0}));
    CHECK(Load(version, [](CPropExchange* px) {
        DWORD loaded = 0;
        CHECK(px->IsLoading() && px->ExchangeVersion(loaded, 5, TRUE) && loaded == 0x10001 && px->GetVersion() == 0x10001);
    }) == kNone);

    short number = -2;
    long wide = 0x01020304;
    BOOL flag = TRUE;
    float single = 1.5f;
    double real = -2.25;
    CY money;
    money.int64 = 0x0102030405060708;
    CString text(L"a\u00e4"), empty;
    OLE_COLOR color = 0x80000005;
    BYTE byte = 0x7F;
    // The default of a property does not matter: there are no names to find it.
    const Exchange all = [&](CPropExchange* px) {
        CHECK(PX_Short(px, L"Number", number, -2));
        CHECK(PX_Long(px, L"Wide", wide));
        CHECK(PX_Bool(px, L"Flag", flag, TRUE));
        CHECK(PX_Float(px, L"Single", single));
        CHECK(PX_Double(px, L"Real", real));
        CHECK(PX_Currency(px, L"Money", money));
        CHECK(PX_String(px, L"Text", text, L"x"));
        CHECK(PX_String(px, L"Empty", empty));
        CHECK(PX_Color(px, L"Color", color, 0x80000005));
        CHECK(px->ExchangeProp(L"Byte", VT_UI1, &byte, nullptr));
        // Accepted, but nothing is stored.
        CHECK(px->ExchangeProp(L"Date", VT_DATE, &real, nullptr) && px->ExchangeProp(L"Other", VT_UI4, &wide, nullptr));
    };
    const Bytes expected = {0xFE, 0xFF, 4, 3, 2, 1, 1, 0, 0, 0xC0, 0x3F, 0, 0, 0, 0, 0, 0, 2, 0xC0, 8, 7, 6, 5, 4, 3, 2, 1,
                            0xFF, 0xFE, 0xFF, 2, 'a', 0, 0xE4, 0, 0xFF, 0xFE, 0xFF, 0, 5, 0, 0, 0x80, 0x7F};
    const Bytes saved = Save(all);
    CHECK(saved == expected);

    number = 0; wide = 0; flag = FALSE; single = 0; real = 0; money.int64 = 0; color = 0; byte = 0;
    text = L"old";
    empty = L"old";
    CHECK(Load(saved, all) == kNone);
    CHECK(number == -2 && wide == 0x01020304 && flag == 1 && single == 1.5f && real == -2.25);
    CHECK(money.int64 == 0x0102030405060708 && text == L"a\u00e4" && empty.IsEmpty() && color == 0x80000005 && byte == 0x7F);

    // Data that ends too early is an error.
    const Exchange silent = [&](CPropExchange* px) {
        PX_Short(px, L"Number", number, 9);
        PX_Long(px, L"Wide", wide, 9);
        PX_Bool(px, L"Flag", flag, TRUE);
        PX_Float(px, L"Single", single, 9);
        PX_Double(px, L"Real", real, 9);
        PX_Currency(px, L"Money", money, money);
        PX_String(px, L"Text", text, L"x");
    };
    for (size_t size = 0; size < 34; ++size) CHECK(Load(First(saved, size), silent) == CArchiveException::endOfFile);
    number = 1;
    text = L"old";
    CHECK(Load(First(saved, 33), silent) == CArchiveException::endOfFile && number == -2 && text == L"old");
}

HGLOBAL MakeBlob(DWORD count, SIZE_T size) {
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, size);
    BYTE* bytes = static_cast<BYTE*>(::GlobalLock(blob));
    for (SIZE_T i = 0; i < size; ++i) bytes[i] = static_cast<BYTE>(i);
    std::memcpy(bytes, &count, sizeof(count));
    ::GlobalUnlock(blob);
    return blob;
}

void TestBlobs() {
    HGLOBAL blob = MakeBlob(3, 20), preset = MakeBlob(3, 20), none = nullptr;
    const Bytes saved = Save([&](CPropExchange* px) { CHECK(PX_Blob(px, L"Blob", blob, preset) && PX_Blob(px, L"None", none, preset)); });
    CHECK(saved == Bytes({3, 0, 0, 0, 4, 5, 6, 0, 0, 0, 0}));
    CHECK(Load(saved, [&](CPropExchange* px) { CHECK(PX_Blob(px, L"Blob", blob) && PX_Blob(px, L"None", none, preset)); }) == kNone);
    const BYTE* bytes = static_cast<BYTE*>(::GlobalLock(blob));
    CHECK(bytes && ::GlobalSize(blob) >= 7 && !std::memcmp(bytes, saved.data(), 7));
    ::GlobalUnlock(blob);
    CHECK(none != nullptr);   // also an empty blob has memory
    ::GlobalFree(blob);
    ::GlobalFree(preset);
    ::GlobalFree(none);
}

// An object with a class factory in this program.
const CLSID kObjectClass = {0x4f4bfe2c, 0x91a5, 0x44c9, {0x8d, 0x0c, 0x2f, 0x26, 0x3a, 0x9d, 0x55, 0x10}};
struct Object : IPersistStreamInit {
    ULONG refs = 1;
    bool legacy = true;   // answers for IPersistStream as well
    HRESULT result = S_OK;
    char data[4] = {'d', 'a', 't', 'a'};
    STDMETHODIMP QueryInterface(REFIID iid, void** object) override {
        *object = nullptr;
        if (iid != IID_IUnknown && iid != IID_IPersistStreamInit && !(legacy && iid == IID_IPersistStream)) return E_NOINTERFACE;
        *object = this;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override { return --refs; }
    STDMETHODIMP GetClassID(CLSID* type) override { *type = kObjectClass; return S_OK; }
    STDMETHODIMP IsDirty() override { return S_FALSE; }
    STDMETHODIMP Load(IStream* stream) override { stream->Read(data, sizeof(data), nullptr); return result; }
    STDMETHODIMP Save(IStream* stream, BOOL) override { stream->Write(data, sizeof(data), nullptr); return result; }
    STDMETHODIMP GetSizeMax(ULARGE_INTEGER*) override { return E_NOTIMPL; }
    STDMETHODIMP InitNew() override { return S_OK; }
};
struct Factory : IClassFactory {
    Object* object = nullptr;
    STDMETHODIMP QueryInterface(REFIID iid, void** result) override {
        *result = iid == IID_IUnknown || iid == IID_IClassFactory ? this : nullptr;
        return *result ? S_OK : E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP CreateInstance(IUnknown*, REFIID iid, void** result) override { return object->QueryInterface(iid, result); }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
};

void TestObjects() {
    Object object, other;
    IUnknown* value = &object;
    IUnknown* none = nullptr;
    const auto exchange = [](IUnknown*& target, IUnknown* preset) -> Exchange {
        return [&target, preset](CPropExchange* px) { px->ExchangePersistentProp(L"Object", &target, IID_IUnknown, preset); };
    };
    CHECK(Save(exchange(none, nullptr)) == Bytes({0xFF}) && Save(exchange(value, &object)) == Bytes({0xFF}));
    Bytes expected(21);
    std::memcpy(&expected[1], &kObjectClass, sizeof(CLSID));
    std::memcpy(&expected[17], "data", 4);
    for (bool legacy : {true, false}) {
        object.legacy = legacy;
        CHECK(Save(exchange(value, nullptr)) == expected && Save(exchange(value, &other)) == expected);
    }
    object.result = E_FAIL;
    Save(exchange(value, nullptr), CArchiveException::genericException);
    CHECK(object.refs == 1 && other.refs == 1);

    // Loading
    Object created;
    std::memset(created.data, 0, sizeof(created.data));
    Factory factory;
    factory.object = &created;
    DWORD registration = 0;
    CHECK(::CoRegisterClassObject(kObjectClass, &factory, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &registration) == S_OK);
    other.AddRef();
    value = &other;
    CHECK(Load(expected, exchange(value, nullptr)) == kNone && value == &created && other.refs == 1);
    CHECK(created.refs == 2 && !std::memcmp(created.data, "data", 4));
    CHECK(Load({0xFF}, exchange(value, &object)) == kNone && value == &object && created.refs == 1 && object.refs == 2);
    CHECK(Load(Bytes(17), exchange(value, &object)) == kNone && !value && object.refs == 1);   // no object
    created.result = E_FAIL;
    CHECK(Load(expected, exchange(value, nullptr)) == CArchiveException::genericException && !value && created.refs == 1);
    CHECK(Load(First(expected, 9), exchange(value, nullptr)) == CArchiveException::endOfFile);
    CHECK(Load({}, exchange(value, nullptr)) == CArchiveException::endOfFile);
    ::CoRevokeClassObject(registration);
    expected[1] ^= 0xFF;
    CHECK(Load(expected, exchange(value, nullptr)) == CArchiveException::genericException);

    CPictureHolder picture;
    CHECK(Save([&](CPropExchange* px) { CHECK(PX_Picture(px, L"Picture", picture)); }) == Bytes({0xFF}));
    picture.CreateEmpty();
    const Bytes saved = Save([&](CPropExchange* px) { CHECK(PX_Picture(px, L"Picture", picture)); });
    CHECK(saved.size() == 25 && !std::memcmp(&saved[1], &CLSID_StdPicture, sizeof(CLSID)));
    CPictureHolder copy;
    CHECK(Load(saved, [&](CPropExchange* px) { CHECK(PX_Picture(px, L"Picture", copy)); }) == kNone);
    CHECK(copy.m_pPict != nullptr);
}

FONTDESC Describe(LPCWSTR name, int size, BOOL italic) {
    FONTDESC font = {sizeof(font), const_cast<LPOLESTR>(name)};
    font.cySize.int64 = size * 10000;
    font.sWeight = FW_NORMAL;
    font.sCharset = DEFAULT_CHARSET;
    font.fItalic = italic;
    return font;
}
BOOL IsItalic(CFontHolder& holder) {
    BOOL italic = FALSE;
    CHECK(holder.m_pFont && SUCCEEDED(holder.m_pFont->get_Italic(&italic)));
    return italic;
}

void TestFonts() {
    const FONTDESC plain = Describe(L"Tahoma", 10, FALSE), italic = Describe(L"Tahoma", 10, TRUE);
    CComPtr<IFontDisp> italicFont, plainFont;
    ::OleCreateFontIndirect(const_cast<FONTDESC*>(&italic), IID_IFontDisp, reinterpret_cast<void**>(&italicFont));
    ::OleCreateFontIndirect(const_cast<FONTDESC*>(&plain), IID_IFontDisp, reinterpret_cast<void**>(&plainFont));
    const auto exchange = [](CFontHolder& font, const FONTDESC* description, IFontDisp* ambient) -> Exchange {
        return [&font, description, ambient](CPropExchange* px) { CHECK(PX_Font(px, L"Font", font, description, ambient)); };
    };
    CFontHolder font(nullptr);
    CHECK(Save(exchange(font, nullptr, nullptr)) == Bytes({0xFF}));
    font.InitializeFont(&italic);
    CHECK(Save(exchange(font, nullptr, italicFont)) == Bytes({0xFF}));
    // The font of the container counts, not the description.
    const Bytes saved = Save(exchange(font, &italic, plainFont));
    CHECK(saved.size() > 17 && saved[0] == 0 && !std::memcmp(&saved[1], &CLSID_StdFont, sizeof(CLSID)));

    CFontHolder copy(nullptr);
    CHECK(Load(saved, exchange(copy, &plain, nullptr)) == kNone && IsItalic(copy));
    CHECK(Load({0xFF}, exchange(copy, &plain, nullptr)) == kNone && !IsItalic(copy));
    CHECK(Load({0xFF}, exchange(copy, &plain, italicFont)) == kNone && IsItalic(copy));
    // A font that cannot be read is replaced.
    CHECK(Load(First(saved, 20), exchange(copy, &plain, nullptr)) == kNone && !IsItalic(copy));
    CHECK(Load(First(saved, 8), exchange(copy, &italic, nullptr)) == kNone && IsItalic(copy));
    CHECK(Load({}, [&](CPropExchange* px) { PX_Font(px, L"Font", copy, &plain); }) == CArchiveException::endOfFile);
}

// --- a control ----------------------------------------------------------------
class Control : public COleControl {
public:
    long value = 3;
    CString text = L"start";
    int resets = 0;
    Control() { SetInitialSize(100, 50); }
    using COleControl::m_bModified;
    HRESULT GetClassID(LPCLSID type) override { *type = kObjectClass; return S_OK; }
    UINT GetUserTypeNameID() override { return 0; }
    DWORD GetMiscStatus() override { return 0; }
    void OnResetState() override { ++resets; COleControl::OnResetState(); }
    void DoPropExchange(CPropExchange* px) override {
        ExchangeVersion(px, MAKELONG(2, 1));
        COleControl::DoPropExchange(px);
        PX_Long(px, L"Value", value, 0);
        PX_String(px, L"Text", text, L"none");
    }
    template<class Interface> CComPtr<Interface> Query() {
        CComPtr<Interface> result;
        ExternalQueryInterface(&__uuidof(Interface), reinterpret_cast<void**>(&result));
        CHECK(result);
        return result;
    }
};
struct Owner {
    Control* control = new Control;
    ~Owner() { control->ExternalRelease(); }
    Control* operator->() const { return control; }
};

CComPtr<IStream> Memory(const Bytes& bytes = {}) {
    CComPtr<IStream> stream;
    ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    if (!bytes.empty()) stream->Write(bytes.data(), static_cast<ULONG>(bytes.size()), nullptr);
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    return stream;
}
Bytes Contents(IStream* stream) {
    STATSTG status = {};
    stream->Stat(&status, STATFLAG_NONAME);
    Bytes bytes(static_cast<size_t>(status.cbSize.QuadPart));
    stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
    if (!bytes.empty()) stream->Read(bytes.data(), static_cast<ULONG>(bytes.size()), nullptr);
    return bytes;
}

void TestControlStream() {
    Owner first, second;
    CComPtr<IPersistStreamInit> persist = first->Query<IPersistStreamInit>();
    CComPtr<IStream> stream = Memory();
    CHECK(persist->IsDirty() == S_OK && persist->Save(stream, FALSE) == S_OK && persist->IsDirty() == S_OK);
    CHECK(persist->Save(Memory(), TRUE) == S_OK && persist->IsDirty() == S_FALSE);
    const Bytes saved = Contents(stream);
    CHECK(First(saved, 4) == Bytes({2, 0, 1, 0}) && saved.size() > 30);

    second->value = 0;
    second->text.Empty();
    CComPtr<IPersistStreamInit> loader = second->Query<IPersistStreamInit>();
    CHECK(loader->Load(Memory(saved)) == S_OK && second->value == 3 && second->text == L"start");
    CHECK(loader->IsDirty() == S_FALSE);
    // Damaged data resets the control. The stream stays before the property that is not complete.
    CComPtr<IStream> damaged = Memory(First(saved, 6));
    second->resets = 0;
    CHECK(FAILED(loader->Load(damaged)) && second->value == 0 && second->text == L"none" && second->resets == 1);
    ULARGE_INTEGER position = {};
    damaged->Seek(LARGE_INTEGER{}, STREAM_SEEK_CUR, &position);
    CHECK(position.QuadPart == 4);
}

void TestControlStorage() {
    Owner first, second;
    CComPtr<IPersistStorage> persist = first->Query<IPersistStorage>();
    CComPtr<ILockBytes> bytes;
    CComPtr<IStorage> storage;
    ::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes);
    CHECK(::StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &storage) == S_OK);
    CHECK(persist->InitNew(storage) == S_OK && first->resets == 1);
    first->value = 8;
    CHECK(persist->Save(storage, FALSE) == S_OK && persist->SaveCompleted(nullptr) == S_OK && persist->IsDirty() == S_OK);
    persist->SaveCompleted(storage);              // Windows does not expect it twice
    CHECK(!first->m_bModified);
    CComPtr<IStream> stream;
    CHECK(storage->OpenStream(L"Contents", nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &stream) == S_OK);
    stream.Release();
    CHECK(persist->HandsOffStorage() == S_OK);
    CComPtr<IPersistStorage> loader = second->Query<IPersistStorage>();
    CHECK(loader->Load(storage) == S_OK && second->value == 8 && second->text == L"none");
    CHECK(loader->HandsOffStorage() == S_OK);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || FAILED(::OleInitialize(nullptr))) return 2;
    AfxEnableControlContainer();
    TestValues();
    TestBlobs();
    TestObjects();
    TestFonts();
    TestControlStream();
    TestControlStorage();
    std::printf("archive property exchange: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
