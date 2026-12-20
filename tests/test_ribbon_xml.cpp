// x64 ABI tests for ribbon objects created by the public DLL exports.
#include <windows.h>
#include <oleauto.h>
#include <oleacc.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>

namespace {
HMODULE dll;

template<class Fn>
Fn* method(const char* name) {
    auto entry = ::GetProcAddress(dll, name);
    if (!entry) {
        std::printf("Missing export %s\n", name);
        std::exit(2);
    }
    return reinterpret_cast<Fn*>(entry);
}

#define CHECK(expr) do { if (!(expr)) { std::printf("FAIL line %d, %s\n", __LINE__, #expr); std::exit(1); } } while (0)

template<class T>
T field(const void* object, size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const BYTE*>(object) + offset, sizeof value);
    return value;
}

struct RibbonInfo {
    alignas(8) BYTE info[0x4e8]{};

    RibbonInfo() { method<void*(void*)>("??0CMFCRibbonInfo@@QEAA@XZ")(info); }
    ~RibbonInfo() { method<void(void*)>("??1CMFCRibbonInfo@@UEAA@XZ")(info); }

    bool Read(BYTE* buffer, UINT size) {
        return method<BOOL(void*, BYTE*, UINT)>("?Read@CMFCRibbonInfo@@UEAAHPEAEI@Z")(info, buffer, size);
    }
    bool Write(BYTE** buffer, UINT& size) {
        return method<BOOL(void*, BYTE**, UINT&)>("?Write@CMFCRibbonInfo@@UEAAHPEAPEAEAEAI@Z")(info, buffer, size);
    }
};

char xml[] =
    "<AFX_RIBBON><HEADER><VERSION>1</VERSION></HEADER><RIBBON_BAR>"
    "<ELEMENT_NAME>RibbonBar</ELEMENT_NAME><ENABLE_KEYS>FALSE</ENABLE_KEYS>"
    "<QAT_ELEMENTS><ITEMS><ITEM><ID><VALUE>713</VALUE></ID><VISIBLE>TRUE</VISIBLE>"
    "</ITEM></ITEMS></QAT_ELEMENTS><CATEGORIES><CATEGORY>"
    "<ELEMENT_NAME>Category</ELEMENT_NAME><NAME>Home &amp; More</NAME>"
    "<PANELS><PANEL><ELEMENT_NAME>Panel</ELEMENT_NAME><NAME>Actions</NAME>"
    "<ELEMENTS><ELEMENT><ELEMENT_NAME>Button</ELEMENT_NAME><ID><VALUE>713</VALUE></ID>"
    "<TEXT>One</TEXT></ELEMENT><ELEMENT><ELEMENT_NAME>Progress</ELEMENT_NAME>"
    "<WIDTH>120</WIDTH><POS>53</POS></ELEMENT></ELEMENTS>"
    "</PANEL></PANELS></CATEGORY></CATEGORIES></RIBBON_BAR></AFX_RIBBON>";

void CheckParsed(const RibbonInfo& result) {
    auto* bar = result.info + 0x18;
    CHECK(field<int>(bar, 0x18) == FALSE);
    CHECK(field<INT_PTR>(bar, 0x1e8 + 0x20) == 1);
    auto* commands = field<BYTE*>(bar, 0x1e8 + 0x18);
    CHECK(field<unsigned>(commands, 8) == 713);
    CHECK(field<INT_PTR>(bar, 0x458 + 0x10) == 1);
    auto category = field<void**>(bar, 0x458 + 8)[0];
    CHECK(std::wcscmp(field<LPCWSTR>(category, 0x10), L"Home & More") == 0);
    CHECK(field<INT_PTR>(category, 0x390 + 0x10) == 1);
    auto panel = field<void**>(category, 0x390 + 8)[0];
    CHECK(std::wcscmp(field<LPCWSTR>(panel, 0x10), L"Actions") == 0);
    CHECK(field<INT_PTR>(panel, 0xb8 + 0x10) == 2);
    auto elements = field<void**>(panel, 0xb8 + 8);
    CHECK(field<int>(elements[0], 0x08) == 0);
    CHECK(field<unsigned>(elements[0], 0x18) == 713);
    CHECK(std::wcscmp(field<LPCWSTR>(elements[0], 0x20), L"One") == 0);
    CHECK(field<int>(elements[1], 0x08) == 14);
    CHECK(field<int>(elements[1], 0x50) == 120);
    CHECK(field<int>(elements[1], 0x60) == 53);
}

void CheckRoundTrip() {
    RibbonInfo input;
    CHECK(input.Read(reinterpret_cast<BYTE*>(xml), sizeof xml - 1));
    CheckParsed(input);
    BYTE* output = nullptr;
    UINT size = 0;
    CHECK(input.Write(&output, size));
    CHECK(output && size);
    RibbonInfo copy;
    CHECK(copy.Read(output, size));
    method<void(void*)>("??3@YAXPEAX@Z")(output);
    CheckParsed(copy);

    RibbonInfo invalid;
    char incomplete[] = "<AFX_RIBBON>";
    CHECK(!invalid.Read(reinterpret_cast<BYTE*>(incomplete), sizeof incomplete - 1));
    CHECK(field<int>(invalid.info, 0x4d0));
}
}

int main() {
    dll = ::LoadLibraryW(L"openmfc.dll");
    CHECK(dll);
    CHECK(SUCCEEDED(::CoInitialize(nullptr)));
    CheckRoundTrip();
    ::CoUninitialize();
    std::puts("Ribbon XML round-trip tests passed.");
    return 0;
}
