// Properties of a control in a property bag: the values that are written and
// read, defaults, blobs, fonts, pictures and other objects, errors, and
// IPersistPropertyBag of COleControl.
#include <afxctl.h>
#include <afxole.h>
#include <atlcomcli.h>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>

// Exported but not declared in public headers.
#define IMPORTED __declspec(dllimport)
class CPropbagPropExchange : public CPropExchange {
public:
    IMPORTED CPropbagPropExchange(IPropertyBag*, IErrorLog*, BOOL loading, BOOL saveAll);
    IMPORTED virtual ~CPropbagPropExchange();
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
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

struct Bag final : IPropertyBag {
    std::map<std::wstring, CComVariant> values;
    std::string blob;             // what the last blob wrote, or what a blob is to read
    HRESULT result = S_OK;
    ULONG references = 1;
    int reads = 0, writes = 0;
    VARTYPE asked = VT_EMPTY;
    IErrorLog* log = nullptr;

    STDMETHODIMP QueryInterface(REFIID, void** object) override { *object = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }

    STDMETHODIMP Read(LPCOLESTR name, VARIANT* value, IErrorLog* errors) override {
        ++reads;
        asked = value->vt;
        log = errors;
        if (FAILED(result)) return result;
        if (value->vt == VT_UNKNOWN && value->punkVal) {  // an object that loads the data itself
            CComQIPtr<IPersistStream> persist(value->punkVal);
            CComPtr<IStream> stream;
            ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
            stream->Write(blob.data(), ULONG(blob.size()), nullptr);
            stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr);
            return persist && !blob.empty() ? persist->Load(stream) : E_FAIL;
        }
        const auto found = values.find(name);
        return found == values.end() ? E_INVALIDARG : ::VariantCopy(value, &found->second);
    }

    STDMETHODIMP Write(LPCOLESTR name, VARIANT* value) override {
        ++writes;
        if (FAILED(result)) return result;
        values[name] = *value;
        CComQIPtr<IPersistStream> persist(value->vt == VT_UNKNOWN ? value->punkVal : nullptr);
        CLSID type;
        constexpr CLSID blobClass = {0xF6F07540, 0x42EC, 0x11CE, {0x81, 0x35, 0x00, 0xAA, 0x00, 0x4B, 0xB8, 0x51}};
        if (persist && SUCCEEDED(persist->GetClassID(&type)) && type == blobClass) {
            values.erase(name);  // the object only lends its memory
            CComPtr<IStream> stream;
            ::CreateStreamOnHGlobal(nullptr, TRUE, &stream);
            blob.clear();
            char bytes[64];
            ULONG count = 0;
            if (SUCCEEDED(persist->Save(stream, TRUE)) &&
                SUCCEEDED(stream->Seek(LARGE_INTEGER{}, STREAM_SEEK_SET, nullptr)) &&
                SUCCEEDED(stream->Read(bytes, sizeof(bytes), &count)))
                blob.assign(bytes, count);
        }
        return result;
    }

    BOOL Has(LPCWSTR name, VARTYPE type) const {
        const auto found = values.find(name);
        return found != values.end() && found->second.vt == type;
    }
    const CComVariant& operator[](LPCWSTR name) { return values[name]; }
};

struct Log final : IErrorLog {
    ULONG references = 1;
    STDMETHODIMP QueryInterface(REFIID, void** object) override { *object = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() override { return ++references; }
    STDMETHODIMP_(ULONG) Release() override { return --references; }
    STDMETHODIMP AddError(LPCOLESTR, EXCEPINFO*) override { return S_OK; }
};

CY Money(LONGLONG amount) {
    CY result;
    result.int64 = amount;
    return result;
}

HGLOBAL MakeBlob(const std::string& text) {
    const DWORD count = DWORD(text.size());
    HGLOBAL blob = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(count) + count);
    char* bytes = static_cast<char*>(::GlobalLock(blob));
    std::memcpy(bytes, &count, sizeof(count));
    std::memcpy(bytes + sizeof(count), text.data(), count);
    ::GlobalUnlock(blob);
    return blob;
}

BOOL IsBlob(HGLOBAL blob, const std::string& text) {
    if (!blob) return FALSE;
    const char* bytes = static_cast<char*>(::GlobalLock(blob));
    DWORD count;
    std::memcpy(&count, bytes, sizeof(count));
    const BOOL result = count == text.size() && !std::memcmp(bytes + sizeof(count), text.data(), count);
    ::GlobalUnlock(blob);
    return result;
}

void TestSaving() {
    Bag bag;
    Log log;
    short whole = 5;
    unsigned short high = 40000;
    long number = 70000;
    OLE_COLOR color = 0x80000005;
    BOOL flag = TRUE;
    float single = 1.5f;
    double exact = 2.5;
    CY money = Money(12345);
    CString text(L"abc");
    {
        CPropbagPropExchange exchange(&bag, &log, FALSE, FALSE);
        CHECK(bag.references == 2 && log.references == 2);
        CHECK(!exchange.IsLoading() && !exchange.IsAsynchronous() && !exchange.GetVersion());
        DWORD version = 0;
        CHECK(exchange.ExchangeVersion(version, 0x10002, TRUE) && exchange.GetVersion() == 0x10002);
        CHECK(bag.Has(L"_Version", VT_I4) && bag[L"_Version"].lVal == 0x10002);
        CHECK(PX_Short(&exchange, L"Short", whole) && bag.Has(L"Short", VT_I2) && bag[L"Short"].iVal == 5);
        CHECK(PX_UShort(&exchange, L"High", high) && bag.Has(L"High", VT_I2) && bag[L"High"].uiVal == 40000);
        CHECK(PX_Long(&exchange, L"Long", number, 1) && bag.Has(L"Long", VT_I4) && bag[L"Long"].lVal == 70000);
        CHECK(PX_Color(&exchange, L"Color", color) && bag.Has(L"Color", VT_I4) && bag[L"Color"].ulVal == color);
        CHECK(PX_Bool(&exchange, L"Bool", flag) && bag.Has(L"Bool", VT_BOOL) && bag[L"Bool"].boolVal);
        CHECK(PX_Float(&exchange, L"Float", single) && bag.Has(L"Float", VT_R4) && bag[L"Float"].fltVal == 1.5f);
        CHECK(PX_Double(&exchange, L"Double", exact) && bag.Has(L"Double", VT_R8) && bag[L"Double"].dblVal == 2.5);
        CHECK(PX_Currency(&exchange, L"Money", money) && bag.Has(L"Money", VT_CY) && bag[L"Money"].cyVal.int64 == 12345);
        CHECK(PX_String(&exchange, L"Text", text) && bag.Has(L"Text", VT_BSTR) && !std::wcscmp(bag[L"Text"].bstrVal, L"abc"));
        CHECK(PX_String(&exchange, L"Text2", text, L"ABC") && bag.Has(L"Text2", VT_BSTR));

        // A default is not written ...
        const int before = bag.writes;
        CHECK(PX_Short(&exchange, L"A", whole, 5) && PX_Long(&exchange, L"B", number, 70000));
        CHECK(PX_String(&exchange, L"C", text, L"abc") && PX_String(&exchange, L"D", text, CString(L"abc")));
        CHECK(PX_Bool(&exchange, L"E", flag, TRUE) && PX_Currency(&exchange, L"F", money, money));
        CHECK(bag.writes == before);
        exact = -0.0;
        CHECK(PX_Double(&exchange, L"Zero", exact, 0.0) && bag.writes == before + 1);

        // and a type that no property has is not either.
        double data[2] = {};
        for (VARTYPE type : {VT_EMPTY, VT_NULL, VT_I1, VT_UI2, VT_UI4, VT_DATE, VT_I8, VT_VARIANT})
            CHECK(!exchange.ExchangeProp(L"Other", type, data, nullptr));
        CHECK(bag.writes == before + 1);
        CHECK(!bag.log);
    }
    CHECK(bag.references == 1 && log.references == 1);
    {
        CPropbagPropExchange exchange(&bag, nullptr, FALSE, TRUE);
        CHECK(PX_Short(&exchange, L"A", whole, 5) && bag.Has(L"A", VT_I2));
        CHECK(PX_String(&exchange, L"C", text, L"abc") && bag.Has(L"C", VT_BSTR));
        bag.result = E_ACCESSDENIED;
        CHECK(!PX_Short(&exchange, L"X", whole) && !PX_String(&exchange, L"X", text));
        bag.result = S_FALSE;
        CHECK(PX_Short(&exchange, L"X", whole));
    }
}

void TestLoading() {
    Bag bag;
    Log log;
    bag.values[L"Short"] = CComVariant(short(-3));
    bag.values[L"Long"] = CComVariant(long(70000));
    bag.values[L"True"] = CComVariant(true);
    bag.values[L"Text"] = CComVariant(L"hello");
    bag.values[L"Cut"].vt = VT_BSTR;
    bag.values[L"Cut"].bstrVal = ::SysAllocStringLen(L"a\0b", 3);
    bag.values[L"Float"] = CComVariant(1.5f);
    bag.values[L"Double"] = CComVariant(-2.5);
    bag.values[L"Money"].vt = VT_CY;
    bag.values[L"Money"].cyVal.int64 = 12345;
    bag.values[L"_Version"] = CComVariant(long(0x20003));

    CPropbagPropExchange exchange(&bag, &log, TRUE, FALSE);
    CHECK(exchange.IsLoading());
    DWORD version = 0;
    CHECK(exchange.ExchangeVersion(version, 0x10000, TRUE) && version == 0x20003 && bag.log == &log);

    short whole = 77;
    long number = 77;
    BOOL flag = 77;
    float single = 77;
    double exact = 77;
    CY money = Money(77);
    CString text(L"old");
    OLE_COLOR color = 77;
    CHECK(PX_Short(&exchange, L"Short", whole, 9) && whole == -3 && bag.asked == VT_I2);
    CHECK(PX_Short(&exchange, L"Long", whole) && whole == short(70000));  // only the lower half
    CHECK(PX_Long(&exchange, L"Long", number) && number == 70000 && bag.asked == VT_I4);
    CHECK(PX_Color(&exchange, L"Long", color) && color == 70000 && bag.asked == VT_I4);
    CHECK(PX_Bool(&exchange, L"True", flag) && flag == VARIANT_TRUE && bag.asked == VT_BOOL);
    CHECK(PX_Float(&exchange, L"Float", single) && single == 1.5f && bag.asked == VT_R4);
    CHECK(PX_Double(&exchange, L"Double", exact) && exact == -2.5 && bag.asked == VT_R8);
    CHECK(PX_Currency(&exchange, L"Money", money) && money.int64 == 12345 && bag.asked == VT_CY);
    CHECK(PX_String(&exchange, L"Text", text, L"x") && text == L"hello" && bag.asked == VT_BSTR);
    CHECK(PX_String(&exchange, L"Cut", text) && text == L"a" && text.GetLength() == 1);

    // Without a value the default counts, without a default nothing changes.
    CHECK(!PX_Short(&exchange, L"None", whole) && whole == short(70000));
    CHECK(PX_Short(&exchange, L"None", whole, 9) && whole == 9);
    CHECK(!PX_Bool(&exchange, L"None", flag) && PX_Bool(&exchange, L"None", flag, 5) && flag == 5);
    CHECK(!PX_Double(&exchange, L"None", exact) && PX_Double(&exchange, L"None", exact, 4.5) && exact == 4.5);
    CHECK(PX_Currency(&exchange, L"None", money, Money(8)) && money.int64 == 8);
    CHECK(PX_Color(&exchange, L"None", color, 0x112233) && color == 0x112233);
    CHECK(!PX_String(&exchange, L"None", text) && text == L"a");
    CHECK(PX_String(&exchange, L"None", text, L"standard") && text == L"standard");
    CHECK(PX_String(&exchange, L"None", text, CString(L"d\0f", 3)) && text.GetLength() == 3);
    bag.result = E_FAIL;
    CHECK(PX_Long(&exchange, L"Long", number, 6) && number == 6);
}

template<class Function>
BOOL Throws(Function function) {
    try {
        function();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return TRUE;
    }
    return FALSE;
}

void TestArguments() {
    for (BOOL loading : {FALSE, TRUE}) {
        Bag bag;
        CPropbagPropExchange exchange(&bag, nullptr, loading, FALSE);
        CPropExchange& base = exchange;
        short value = 1;
        HGLOBAL blob = nullptr;
        LPUNKNOWN object = nullptr;
        CFontHolder font(nullptr);
        CHECK(Throws([&] { base.ExchangeProp(nullptr, VT_I2, &value, &value); }));
        CHECK(Throws([&] { base.ExchangeProp(L"A", VT_I2, nullptr, &value); }));
        CHECK(Throws([&] { base.ExchangeBlobProp(nullptr, &blob, nullptr); }));
        CHECK(Throws([&] { base.ExchangeBlobProp(L"A", nullptr, nullptr); }));
        CHECK(Throws([&] { base.ExchangeFontProp(nullptr, font, nullptr, nullptr); }));
        CHECK(Throws([&] { base.ExchangePersistentProp(nullptr, &object, IID_IUnknown, nullptr); }));
        CHECK(Throws([&] { base.ExchangePersistentProp(L"A", nullptr, IID_IUnknown, nullptr); }));
        CHECK(!bag.reads && !bag.writes);
    }
}

void TestBlobs() {
    Bag bag;
    HGLOBAL blob = MakeBlob("12345");
    {
        CPropbagPropExchange exchange(&bag, nullptr, FALSE, FALSE);
        CHECK(PX_Blob(&exchange, L"Blob", blob) && bag.blob == std::string("\5\0\0\0" "12345", 9));
        CHECK(PX_Blob(&exchange, L"Blob", blob, blob) && bag.writes == 2);  // the default does not matter
        bag.result = E_FAIL;
        CHECK(!PX_Blob(&exchange, L"Blob", blob));
        bag.result = S_OK;
    }
    CPropbagPropExchange exchange(&bag, nullptr, TRUE, FALSE);
    HGLOBAL standard = MakeBlob("default");
    bag.blob.assign("\3\0\0\0" "xyz", 7);
    CHECK(PX_Blob(&exchange, L"Blob", blob, standard) && IsBlob(blob, "xyz"));
    bag.blob.assign("\0\0\0\0", 4);
    CHECK(PX_Blob(&exchange, L"Blob", blob, standard) && IsBlob(blob, ""));
    bag.blob.clear();  // now the bag has none
    CHECK(PX_Blob(&exchange, L"Blob", blob, standard) && blob != standard && IsBlob(blob, "default"));
    CHECK(!PX_Blob(&exchange, L"Blob", blob) && !blob);
    CHECK(IsBlob(standard, "default"));
    HGLOBAL empty = MakeBlob("");
    CHECK(!PX_Blob(&exchange, L"Blob", blob, empty) && !blob);
    ::GlobalFree(empty);
    ::GlobalFree(standard);
}

ULONG References(IUnknown* object) {
    object->AddRef();
    return object->Release();
}

BOOL IsItalic(const CFontHolder& font) {
    BOOL italic = FALSE;
    return font.m_pFont && SUCCEEDED(font.m_pFont->get_Italic(&italic)) && italic;
}

void TestFonts() {
    FONTDESC description = {sizeof(description), const_cast<LPOLESTR>(L"MS Shell Dlg")};
    description.cySize.int64 = 100000;
    description.sWeight = FW_NORMAL;
    CFontHolder font(nullptr);
    font.InitializeFont(&description);
    // The system may choose another font. That one is described here.
    CComBSTR name;
    font.m_pFont->get_Name(&name);
    font.m_pFont->get_Size(&description.cySize);
    font.m_pFont->get_Weight(&description.sWeight);
    font.m_pFont->get_Charset(&description.sCharset);
    description.lpstrName = name;

    Bag bag;
    {
        CPropbagPropExchange exchange(&bag, nullptr, FALSE, FALSE);
        CHECK(PX_Font(&exchange, L"Font", font, &description) && !bag.writes);
        FONTDESC other = description;
        other.fUnderline = TRUE;
        CHECK(PX_Font(&exchange, L"Font", font, &other) && bag.writes == 1);
        CHECK(bag.Has(L"Font", VT_UNKNOWN) && bag[L"Font"].punkVal == font.m_pFont);
        CFontHolder none(nullptr);
        CHECK(PX_Font(&exchange, L"None", none, &description) && bag.writes == 1);
        bag.result = E_FAIL;
        CHECK(!PX_Font(&exchange, L"Font", font, &other));
        bag.result = S_OK;
        CPropbagPropExchange all(&bag, nullptr, FALSE, TRUE);
        CHECK(PX_Font(&all, L"Font", font, &description) && bag.writes == 3);
    }
    const ULONG references = References(font.m_pFont);

    CPropbagPropExchange exchange(&bag, nullptr, TRUE, FALSE);
    description.fItalic = TRUE;
    {
        CFontHolder loaded(nullptr);
        CHECK(PX_Font(&exchange, L"Font", loaded, &description) && loaded.m_pFont == font.m_pFont);
        CHECK(References(font.m_pFont) == references + 1);
        CHECK(!PX_Font(&exchange, L"None", loaded, &description) && IsItalic(loaded));
        CHECK(References(font.m_pFont) == references);
        CHECK(!PX_Font(&exchange, L"None", loaded) && loaded.m_pFont && !IsItalic(loaded));
        // The font of the container goes first.
        CFontHolder ambient(nullptr);
        ambient.InitializeFont(&description);
        CComPtr<IFontDisp> dispatch;
        dispatch.Attach(ambient.GetFontDispatch());
        CHECK(!PX_Font(&exchange, L"None", loaded, nullptr, dispatch) && IsItalic(loaded));
    }
    CHECK(References(font.m_pFont) == references);
}

void TestObjects() {
    Bag bag;
    CComPtr<IStream> first, second;
    ::CreateStreamOnHGlobal(nullptr, TRUE, &first);
    ::CreateStreamOnHGlobal(nullptr, TRUE, &second);
    {
        CPropbagPropExchange exchange(&bag, nullptr, FALSE, FALSE);
        LPUNKNOWN object = first, none = nullptr;
        CHECK(PX_IUnknown(&exchange, L"None", none, IID_IUnknown, second) && !bag.writes);
        CHECK(PX_IUnknown(&exchange, L"Object", object, IID_IUnknown, object) && !bag.writes);
        CHECK(PX_IUnknown(&exchange, L"Object", object, IID_IUnknown, second) && bag.writes == 1);
        CHECK(bag.Has(L"Object", VT_UNKNOWN) && bag[L"Object"].punkVal == first);
        CPictureHolder picture;
        CHECK(PX_Picture(&exchange, L"Picture", picture) && bag.writes == 1);
        CHECK(picture.CreateFromIcon(::LoadIcon(nullptr, IDI_APPLICATION)));
        CHECK(PX_Picture(&exchange, L"Picture", picture) && bag.Has(L"Picture", VT_UNKNOWN));
    }
    const ULONG references = References(first);
    CPropbagPropExchange exchange(&bag, nullptr, TRUE, FALSE);
    LPUNKNOWN object = second;
    object->AddRef();
    CHECK(PX_IUnknown(&exchange, L"Object", object, IID_IStream) && object == first && bag.asked == VT_UNKNOWN);
    CHECK(References(first) == references + 1 && References(second) == 1);
    CHECK(PX_IUnknown(&exchange, L"None", object, IID_IStream) && !object && References(first) == references);
    CHECK(PX_IUnknown(&exchange, L"None", object, IID_IStream, second) && object == second);
    // An object without the interface does not count.
    CHECK(PX_IUnknown(&exchange, L"Object", object, IID_IFont) && !object && References(second) == 1);
    CHECK(!PX_IUnknown(&exchange, L"Object", object, IID_IFont, second) && !object);
    CPictureHolder picture;
    CHECK(PX_Picture(&exchange, L"Picture", picture) && picture.m_pPict && picture.GetType() == PICTYPE_ICON);
    CHECK(PX_Picture(&exchange, L"None", picture) && !picture.m_pPict);
}

struct Control final : COleControl {
    short level = 1;
    CString text;
    CFontHolder font{nullptr};
    int resets = 0;
    BOOL fail = FALSE;

    HRESULT GetClassID(LPCLSID id) override { *id = CLSID_StdFont; return S_OK; }
    UINT GetUserTypeNameID() override { return 0; }
    DWORD GetMiscStatus() override { return 0; }
    void OnResetState() override { ++resets; COleControl::OnResetState(); }
    void DoPropExchange(CPropExchange* exchange) override {
        ExchangeVersion(exchange, MAKELONG(5, 1));
        COleControl::DoPropExchange(exchange);
        PX_Short(exchange, L"Level", level, 7);
        PX_String(exchange, L"Text2", text, L"standard");
        PX_Font(exchange, L"Font2", font);
        if (fail) {
            fail = FALSE;
            AfxThrowOleException(E_ACCESSDENIED);
        }
    }
};

void TestControl() {
    Control* control = new Control;
    CComPtr<IPersistPropertyBag> persist;
    control->ExternalQueryInterface(&IID_IPersistPropertyBag, reinterpret_cast<void**>(&persist));
    CHECK(persist);
    CHECK(persist->InitNew() == S_OK && control->resets == 1 && control->level == 7 && control->text == L"standard");
    CHECK(persist->Load(nullptr, nullptr) == E_INVALIDARG && persist->Save(nullptr, TRUE, TRUE) == E_INVALIDARG);

    Bag bag;
    CHECK(control->SetControlSize(100, 50));
    control->SetModifiedFlag();
    CHECK(persist->Save(&bag, FALSE, FALSE) == S_OK && control->IsModified());
    CHECK(!bag.Has(L"Level", VT_I2) && bag.Has(L"_ExtentX", VT_I4) && bag.Has(L"_StockProps", VT_I4));
    control->level = 9;
    control->text = L"changed";
    CHECK(persist->Save(&bag, TRUE, TRUE) == S_OK && !control->IsModified());
    CHECK(bag.Has(L"Level", VT_I2) && bag[L"_Version"].lVal == MAKELONG(5, 1) && bag.references == 1);

    control->level = 1;
    control->text.Empty();
    control->SetControlSize(10, 10);
    CHECK(persist->Load(&bag, nullptr) == S_OK && control->level == 9 && control->text == L"changed");
    int width = 0, height = 0;
    control->GetControlSize(&width, &height);
    CHECK(width == 100 && height == 50 && !control->IsModified());

    // An error keeps what was read and becomes E_FAIL.
    Bag empty;
    control->fail = TRUE;
    CHECK(persist->Load(&empty, nullptr) == E_FAIL && control->level == 7 && control->resets == 1);
    control->fail = TRUE;
    control->SetModifiedFlag();
    CHECK(persist->Save(&bag, FALSE, FALSE) == E_FAIL && control->IsModified());
    control->fail = TRUE;
    CHECK(persist->Save(&bag, TRUE, FALSE) == E_FAIL && !control->IsModified());
    CHECK(bag.references == 1 && empty.references == 1);

    persist.Release();
    control->ExternalRelease();
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    TestSaving();
    TestLoading();
    TestArguments();
    TestBlobs();
    TestFonts();
    TestObjects();
    TestControl();
    std::printf(failures ? "property bag: %d failures\n" : "property bag: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
