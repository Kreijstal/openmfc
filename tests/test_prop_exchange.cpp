// The PX_ functions: what reaches the CPropExchange object, versions, data
// paths and the fonts of old VBX controls.
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>
#include <map>
#include <string>

namespace {
CWinApp app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

// Writes down the calls and loads what the test provides.
struct Recorder : CPropExchange {
    explicit Recorder(BOOL loading, BOOL async = FALSE) {
        m_bLoading = loading;
        m_bAsync = async;
    }
    using CPropExchange::m_dwVersion;

    std::string calls;
    BOOL result = TRUE;
    std::map<std::wstring, CString> stored;

    void Note(const char* kind, LPCTSTR name, int type, const char* preset) {
        char text[100];
        sprintf_s(text, "%s %ls %x %s;", kind, name, type, preset);
        calls += text;
    }
    BOOL ExchangeProp(LPCTSTR name, VARTYPE type, void* value, const void* preset) override {
        char text[60] = "-";
        if (preset) {
            switch (type) {
            case VT_BSTR: sprintf_s(text, "%ls", static_cast<LPCTSTR>(*static_cast<const CString*>(preset))); break;
            case VT_LPSTR: sprintf_s(text, "'%ls'", static_cast<LPCTSTR>(preset)); break;
            case VT_I2: sprintf_s(text, "%d", *static_cast<const short*>(preset)); break;
            case VT_R4: sprintf_s(text, "%g", *static_cast<const float*>(preset)); break;
            case VT_R8: sprintf_s(text, "%g", *static_cast<const double*>(preset)); break;
            case VT_CY: sprintf_s(text, "%lld", static_cast<const CY*>(preset)->int64); break;
            default: sprintf_s(text, "%ld", *static_cast<const long*>(preset)); break;
            }
        }
        Note("prop", name, type, text);
        const auto found = stored.find(name);
        if (!m_bLoading || found == stored.end()) return result;
        switch (type) {
        case VT_BSTR: case VT_LPSTR: *static_cast<CString*>(value) = found->second; break;
        case VT_CY: static_cast<CY*>(value)->int64 = _wtoi(found->second) * 10000LL; break;
        case VT_I2: *static_cast<short*>(value) = static_cast<short>(_wtoi(found->second)); break;
        default: *static_cast<long*>(value) = _wtoi(found->second); break;
        }
        return TRUE;
    }
    BOOL ExchangeBlobProp(LPCTSTR name, HGLOBAL*, HGLOBAL preset) override {
        Note("blob", name, 0, preset ? "+" : "-");
        return result;
    }
    BOOL ExchangeFontProp(LPCTSTR name, CFontHolder&, const FONTDESC* font, LPFONTDISP ambient) override {
        Note("font", name, font != nullptr, ambient ? "+" : "-");
        return result;
    }
    BOOL ExchangePersistentProp(LPCTSTR name, LPUNKNOWN*, REFIID iid, LPUNKNOWN preset) override {
        Note(iid == IID_IPicture ? "picture" : "object", name, 0, preset ? "+" : "-");
        return result;
    }
};
#define CALLS(px, expected) do { if ((px).calls != (expected)) { ++failures; \
    std::printf("FAIL line %d:\n  expected %s\n  received %s\n", __LINE__, expected, (px).calls.c_str()); } (px).calls.clear(); } while (0)

struct Values {
    short small_ = 1;
    USHORT smallUnsigned = 1;
    long number = 1;
    ULONG numberUnsigned = 1;
    OLE_COLOR color = 1;
    BOOL flag = 1;
    CString text;
    CY money = {};
    float real = 1;
    double precise = 1;
    HGLOBAL blob = nullptr;
    CFontHolder font{nullptr};
    LPUNKNOWN object = nullptr;
    CY other = {};

    // Every function once without and once with a default value.
    int Exchange(CPropExchange* px) {
        other.int64 = 25000;
        int done = 0;
        done += PX_Short(px, L"a", small_) + PX_Short(px, L"a", small_, -2);
        done += PX_UShort(px, L"b", smallUnsigned) + PX_UShort(px, L"b", smallUnsigned, 65535);
        done += PX_Long(px, L"c", number) + PX_Long(px, L"c", number, -3);
        done += PX_ULong(px, L"d", numberUnsigned) + PX_ULong(px, L"d", numberUnsigned, 4);
        done += PX_Color(px, L"e", color) + PX_Color(px, L"e", color, 5);
        done += PX_Bool(px, L"f", flag) + PX_Bool(px, L"f", flag, FALSE);
        done += PX_String(px, L"g", text) + PX_String(px, L"g", text, CString(L"x")) + PX_String(px, L"g", text, L"y");
        done += PX_Currency(px, L"h", money) + PX_Currency(px, L"h", money, other);
        done += PX_Float(px, L"i", real) + PX_Float(px, L"i", real, 1.5f);
        done += PX_Double(px, L"j", precise) + PX_Double(px, L"j", precise, 2.5);
        done += PX_Blob(px, L"k", blob) + PX_Font(px, L"l", font);
        done += PX_IUnknown(px, L"m", object, IID_IDispatch);
        return done;
    }
};

void TestValues() {
    Values values;
    const char* expected =
        "prop a 2 -;prop a 2 -2;prop b 2 -;prop b 2 -1;prop c 3 -;prop c 3 -3;prop d 3 -;prop d 3 4;"
        "prop e 3 -;prop e 3 5;prop f b -;prop f b 0;prop g 8 -;prop g 8 x;prop g 1e 'y';"
        "prop h 6 -;prop h 6 25000;prop i 4 -;prop i 4 1.5;prop j 5 -;prop j 5 2.5;"
        "blob k 0 -;font l 0 -;object m 0 -;";
    for (BOOL loading : {FALSE, TRUE}) {
        Recorder px(loading);
        CHECK(values.Exchange(&px) == 24);
        CALLS(px, expected);
        px.result = FALSE;
        CHECK(values.Exchange(&px) == 0);
        CALLS(px, expected);
        // Only data paths matter in the second pass.
        Recorder second(loading, TRUE);
        CHECK(values.Exchange(&second) == 24);
        CALLS(second, "");
    }
}

void TestVersion() {
    for (BOOL convert : {FALSE, TRUE}) {
        Recorder saving(FALSE);
        DWORD version = 0x10002;
        CHECK(saving.CPropExchange::ExchangeVersion(version, 0x20003, convert));
        CALLS(saving, "prop _Version 3 -;");
        CHECK(version == 0x10002 && saving.GetVersion() == (convert ? 0x20003u : 0x10002u));

        Recorder loading(TRUE);
        loading.stored[L"_Version"] = L"65541";
        CHECK(loading.CPropExchange::ExchangeVersion(version, 0x20003, convert));
        CALLS(loading, "prop _Version 3 131075;");
        CHECK(version == 65541 && loading.GetVersion() == 65541);
    }
}

struct Path : CDataPathProperty {
    Path() : CDataPathProperty(L"start") {}
    int opened = 0;
    BOOL Open(COleControl*, CFileException*) override { return FALSE; }
    BOOL Open(LPCTSTR, COleControl*, CFileException*) override { return FALSE; }
    BOOL Open(LPCTSTR, CFileException*) override { return FALSE; }
    BOOL Open(CFileException*) override { ++opened; return TRUE; }
};

void TestDataPath() {
    Path path;
    Recorder saving(FALSE);
    CHECK(PX_DataPath(&saving, L"p", path) && PX_DataPath(&saving, L"p", path, L"d") &&
          PX_DataPath(&saving, L"p", path, CString(L"e")));
    CALLS(saving, "prop p 8 -;prop p 1e 'd';prop p 8 e;");
    CHECK(path.GetPath() == L"start" && path.opened == 0);
    Recorder loading(TRUE);
    loading.stored[L"p"] = L"new";
    CHECK(PX_DataPath(&loading, L"p", path) && path.GetPath() == L"new" && path.opened == 0);
    loading.result = FALSE;
    CHECK(!PX_DataPath(&loading, L"q", path) && path.GetPath() == L"new");
    Recorder second(TRUE, TRUE);
    CHECK(PX_DataPath(&second, L"p", path) && path.opened == 1);
    CALLS(second, "");
}

void TestOldFont() {
    CFontHolder font(nullptr);
    Recorder px(TRUE);
    CHECK(PX_VBXFontConvert(&px, font) && !font.m_pFont);
    CALLS(px, "");

    FONTDESC description = {sizeof(description), const_cast<LPOLESTR>(L"Arial")};
    description.cySize.int64 = 120000;
    description.sWeight = FW_NORMAL;
    font.InitializeFont(&description);
    px.stored[L"FontBold"] = L"1";
    px.stored[L"FontItalic"] = L"1";
    px.stored[L"FontUnderline"] = L"0";
    px.result = FALSE;   // the other parts are missing
    CHECK(PX_VBXFontConvert(&px, font));
    CALLS(px, "prop FontName 8 -;prop FontSize 6 -;prop FontBold b -;prop FontItalic b -;"
              "prop FontUnderline b -;prop FontStrikethru b -;");
    BOOL bold = FALSE, italic = FALSE, underline = TRUE;
    CHECK(SUCCEEDED(font.m_pFont->get_Bold(&bold)) && bold);
    CHECK(SUCCEEDED(font.m_pFont->get_Italic(&italic)) && italic);
    CHECK(SUCCEEDED(font.m_pFont->get_Underline(&underline)) && !underline);
}
}  // namespace

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && SUCCEEDED(::OleInitialize(nullptr)));
    TestValues();
    TestVersion();
    TestDataPath();
    TestOldFont();
    if (failures) std::printf("PX functions: %d failures\n", failures);
    else std::printf("PX functions: ok\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
