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
    "<ELEMENT_NAME>Category</ELEMENT_NAME><NAME>Home &amp;More</NAME>"
    "<PANELS><PANEL><ELEMENT_NAME>Panel</ELEMENT_NAME><NAME>Actions</NAME>"
    "<ELEMENTS><ELEMENT><ELEMENT_NAME>Button</ELEMENT_NAME><ID><VALUE>713</VALUE></ID>"
    "<TEXT>One</TEXT></ELEMENT><ELEMENT><ELEMENT_NAME>Progress</ELEMENT_NAME>"
    "<ID><VALUE>714</VALUE></ID>"
    "<WIDTH>120</WIDTH><POS>53</POS></ELEMENT></ELEMENTS>"
    "</PANEL></PANELS></CATEGORY></CATEGORIES></RIBBON_BAR></AFX_RIBBON>";

void CheckParsed(const RibbonInfo& result, int progress = 53, LPCWSTR name = L"Home &More") {
    auto* bar = result.info + 0x18;
    CHECK(field<int>(bar, 0x18) == FALSE);
    CHECK(field<INT_PTR>(bar, 0x1e8 + 0x20) == 1);
    auto* commands = field<BYTE*>(bar, 0x1e8 + 0x18);
    CHECK(field<unsigned>(commands, 8) == 713);
    CHECK(field<INT_PTR>(bar, 0x458 + 0x10) == 1);
    auto category = field<void**>(bar, 0x458 + 8)[0];
    CHECK(std::wcscmp(field<LPCWSTR>(category, 0x10), name) == 0);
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
    CHECK(field<int>(elements[1], 0x60) == progress);
}

void CheckLiveRibbon() {
    alignas(8) BYTE bar[8400];
    CHECK(method<void*(void*, BOOL)>("??0CMFCRibbonBar@@QEAA@H@Z")(bar, FALSE) == bar);
    auto load = method<BOOL(void*, LPCWSTR)>("?LoadFromBuffer@CMFCRibbonBar@@UEAAHPEB_W@Z");
    auto save = method<UINT(const void*, BYTE**)>("?SaveToXMLBuffer@CMFCRibbonBar@@QEBAIPEAPEAE@Z");
    auto count = method<int(const void*)>("?GetCategoryCount@CMFCRibbonBar@@QEBAHXZ");
    auto find = method<void*(void*, UINT, int, int)>("?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z");
    CHECK(!load(bar, L"<invalid>") && !count(bar));
    // Wine's parser needs the byte order mark of a UTF-16 text, Windows accepts both.
    wchar_t definition[sizeof xml + 1]{0xfeff};
    CHECK(::MultiByteToWideChar(CP_UTF8, 0, xml, -1, definition + 1, _countof(definition) - 1));
    CHECK(load(bar, definition));
    CHECK(count(bar) == 1);
    CHECK(find(bar, 713, FALSE, FALSE));
    auto* progress = find(bar, 714, FALSE, FALSE);
    CHECK(progress && field<int>(progress, 0x188) == 53);
    method<void(void*, int, BOOL)>("?SetPos@CMFCRibbonProgressBar@@QEAAXHH@Z")(progress, 67, FALSE);
    BYTE* output = nullptr;
    UINT length = save(bar, &output);
    CHECK(length && output);
    RibbonInfo saved;
    CHECK(saved.Read(output, length));
    method<void(void*)>("??3@YAXPEAX@Z")(output);
    // Creating a live category interprets the ampersand as a mnemonic.
    CheckParsed(saved, 67, L"Home More");

    wchar_t dir[MAX_PATH]{}, filename[MAX_PATH]{};
    CHECK(::GetTempPathW(_countof(dir), dir));
    CHECK(::GetTempFileNameW(dir, L"rib", 0, filename));
    CHECK(method<BOOL(const void*, LPCWSTR)>("?SaveToXMLFile@CMFCRibbonBar@@QEBAHPEB_W@Z")(bar, filename));
    WIN32_FILE_ATTRIBUTE_DATA file{};
    CHECK(::GetFileAttributesExW(filename, GetFileExInfoStandard, &file));
    CHECK(::DeleteFileW(filename));
    CHECK(file.nFileSizeHigh == 0 && file.nFileSizeLow == length);
    method<void(void*)>("??1CMFCRibbonBar@@UEAA@XZ")(bar);
}

void CheckElementFactories() {
    RibbonInfo info;
    alignas(8) BYTE constructor[0x10], collector[0x18], group[0x670];
    method<void*(void*, const void*)>("??0CMFCRibbonConstructor@@QEAA@AEBVCMFCRibbonInfo@@@Z")(
        constructor, info.info);
    method<void*(void*, void*, DWORD)>("??0CMFCRibbonCollector@@QEAA@AEAVCMFCRibbonInfo@@K@Z")(
        collector, info.info, 0x10);
    method<void*(void*)>("??0CMFCRibbonButtonsGroup@@QEAA@XZ")(group);
    auto add = method<void(void*, void*)>("?AddButton@CMFCRibbonButtonsGroup@@QEAAXPEAVCMFCRibbonBaseElement@@@Z");
    auto make = method<void*(int)>("?CreateFromType@XBase@CMFCRibbonInfo@@SAPEAV12@W4XElementType@2@@Z");
    using Convert = void* (*)(void*, const void*);
    auto create = reinterpret_cast<Convert>(field<void**>(constructor, 0)[2]);
    auto collect = reinterpret_cast<Convert>(field<void**>(collector, 0)[4]);
    auto release = [](void* record) {
        using Destroy = void* (*)(void*, UINT);
        reinterpret_cast<Destroy>(field<void**>(record, 0)[0])(record, 1);
    };
    for (int type = 0; type <= 16; ++type) {
        auto* record = make(type);
        CHECK(record && field<int>(record, 8) == type);
        auto* element = create(constructor, record);
        CHECK(element);
        release(record);
        auto* rebuilt = collect(collector, element);
        CHECK(rebuilt && field<int>(rebuilt, 8) == type);
        release(rebuilt);
        add(group, element);
    }
    method<void(void*)>("??1CMFCRibbonButtonsGroup@@UEAA@XZ")(group);
    method<void(void*)>("??1CMFCRibbonCollector@@UEAA@XZ")(collector);
    method<void(void*)>("??1CMFCRibbonConstructor@@UEAA@XZ")(constructor);
}

void CheckResource() {
    char source[] =
        "<AFX_RIBBON><HEADER><VERSION>1</VERSION></HEADER><RIBBON_BAR>"
        "<BUTTON_MAIN><TEXT>File</TEXT></BUTTON_MAIN><CATEGORY_MAIN><NAME>File</NAME>"
        "<RECENT_FILE_LIST><ENABLE>TRUE</ENABLE><LABEL>History</LABEL><WIDTH>220</WIDTH></RECENT_FILE_LIST>"
        "<ELEMENTS><ELEMENT><ELEMENT_NAME>Button_Main_Panel</ELEMENT_NAME><TEXT>Exit</TEXT>"
        "<ID><VALUE>800</VALUE></ID></ELEMENT></ELEMENTS></CATEGORY_MAIN>"
        "<TAB_ELEMENTS><ELEMENTS><ELEMENT><ELEMENT_NAME>Button</ELEMENT_NAME>"
        "<ID><VALUE>801</VALUE></ID><TEXT>Help</TEXT></ELEMENT></ELEMENTS></TAB_ELEMENTS>"
        "<CATEGORIES><CATEGORY><ELEMENT_NAME>Category</ELEMENT_NAME><NAME>View</NAME>"
        "<IMAGE_SMALL><ID><VALUE>48</VALUE></ID></IMAGE_SMALL>"
        "<PANELS><PANEL><ELEMENT_NAME>Panel</ELEMENT_NAME><NAME>Zoom</NAME><ELEMENTS>"
        "<ELEMENT><ELEMENT_NAME>ComboBox</ELEMENT_NAME><ID><VALUE>802</VALUE></ID>"
        "<ITEMS><ITEM>50%</ITEM><ITEM>100%</ITEM></ITEMS><VALUE>100%</VALUE></ELEMENT>"
        "<ELEMENT><ELEMENT_NAME>Separator</ELEMENT_NAME><HORIZ>TRUE</HORIZ></ELEMENT>"
        "<ELEMENT><ELEMENT_NAME>Group</ELEMENT_NAME><ELEMENTS><ELEMENT>"
        "<ELEMENT_NAME>Button_Check</ELEMENT_NAME><ID><VALUE>803</VALUE></ID>"
        "</ELEMENT></ELEMENTS></ELEMENT></ELEMENTS></PANEL></PANELS></CATEGORY></CATEGORIES>"
        "</RIBBON_BAR></AFX_RIBBON>";
    wchar_t exe[MAX_PATH]{}, dir[MAX_PATH]{}, filename[MAX_PATH]{};
    CHECK(::GetModuleFileNameW(nullptr, exe, _countof(exe)));
    CHECK(::GetTempPathW(_countof(dir), dir));
    CHECK(::GetTempFileNameW(dir, L"rib", 0, filename));
    CHECK(::CopyFileW(exe, filename, FALSE));
    auto update = ::BeginUpdateResourceW(filename, TRUE);
    CHECK(update);
    CHECK(::UpdateResourceW(update, L"RIBBON", MAKEINTRESOURCEW(47), 0, source, sizeof source - 1));
    struct {
        BITMAPINFOHEADER header;
        BYTE pixels[16 * 16 * 3];
    } image{};
    image.header.biSize = sizeof(image.header);
    image.header.biWidth = image.header.biHeight = 16;
    image.header.biPlanes = 1;
    image.header.biBitCount = 24;
    image.header.biSizeImage = sizeof(image.pixels);
    CHECK(::UpdateResourceW(update, RT_BITMAP, MAKEINTRESOURCEW(48), 0, &image, sizeof image));
    CHECK(::EndUpdateResourceW(update, FALSE));
    HMODULE resource = ::LoadLibraryExW(filename, nullptr, LOAD_LIBRARY_AS_DATAFILE);
    CHECK(resource);

    alignas(8) BYTE bar[8400];
    method<void*(void*, BOOL)>("??0CMFCRibbonBar@@QEAA@H@Z")(bar, FALSE);
    auto load = method<BOOL(void*, UINT, LPCWSTR, HINSTANCE)>(
        "?LoadFromResource@CMFCRibbonBar@@UEAAHIPEB_WPEAUHINSTANCE__@@@Z");
    CHECK(!load(bar, 46, L"RIBBON", resource));
    CHECK(load(bar, 47, L"RIBBON", resource));
    CHECK(::FreeLibrary(resource));
    CHECK(::DeleteFileW(filename));
    auto find = method<void*(void*, UINT, int, int)>("?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z");
    CHECK(find(bar, 801, FALSE, FALSE));
    CHECK(find(bar, 803, FALSE, FALSE));
    void* combo = find(bar, 802, FALSE, FALSE);
    CHECK(combo);
    auto getItem = method<LPCWSTR(const void*, int)>("?GetItem@CMFCRibbonComboBox@@QEBAPEB_WH@Z");
    CHECK(getItem(combo, 1) && std::wcscmp(getItem(combo, 1), L"100%") == 0);

    RibbonInfo collected;
    BYTE* output = nullptr;
    UINT length = method<UINT(const void*, BYTE**)>("?SaveToXMLBuffer@CMFCRibbonBar@@QEBAIPEAPEAE@Z")(bar, &output);
    CHECK(length && collected.Read(output, length));
    method<void(void*)>("??3@YAXPEAX@Z")(output);
    auto main = field<void*>(collected.info, 0x18 + 0x1e0);
    auto category = field<void**>(collected.info, 0x18 + 0x458 + 8)[0];
    CHECK(field<UINT>(category, 0x20 + 8) == 48);
    CHECK(main && field<int>(main, 0x3b0) && field<int>(main, 0x3c0) == 220);
    CHECK(field<INT_PTR>(main, 0x388 + 0x10) == 1);
    CHECK(std::wcscmp(field<LPCWSTR>(main, 0x3b8), L"History") == 0);
    method<void(void*)>("??1CMFCRibbonBar@@UEAA@XZ")(bar);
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
    CheckLiveRibbon();
    CheckElementFactories();
    CheckResource();
    ::CoUninitialize();
    std::puts("Ribbon XML round-trip tests passed.");
    return 0;
}
