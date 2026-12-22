#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstring>

namespace {
CWinApp app;
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
struct Record : CObject {
    DWORD value = 0;
    void Serialize(CArchive& ar) override {
        if (ar.IsStoring()) ar << value;
        else ar >> value;
    }
};

struct Store : CSettingsStore {
    Store(BOOL readOnly) : CSettingsStore(FALSE, readOnly) {
        CHECK(!m_bAdmin && m_bReadOnly == readOnly);
    }
    void checkCreated() { CHECK(m_strPath.IsEmpty()); }
};

void testStore(LPCWSTR path) {
    BYTE bytes[] = {3, 0, 9, 255};
    CRect rect(-3, 50, 201, 88);
    {
        Store writer(FALSE);
        CHECK(!writer.Open(path));
        CHECK(writer.CreateKey(path));
        writer.checkCreated();
        CHECK(writer.Write(L"negative", -55));
        CHECK(writer.Write(L"dword", 0xfedcba98UL));
        CHECK(writer.Write(L"string", L"ABC\x03bb"));
        CHECK(writer.Write(L"rect", rect));
        CHECK(writer.Write(L"bytes", bytes, sizeof(bytes)));
        Record record;
        record.value = 0x7394;
        CHECK(writer.Write(L"record", record));
        record.value = 0x3222;
        writer.Close();
    }
    DWORD type = 0, size = 0;
    CHECK(RegGetValueW(HKEY_CURRENT_USER, path, L"negative", RRF_RT_REG_DWORD, &type, nullptr, &size) == ERROR_SUCCESS);
    CHECK(size == 4 && type == REG_DWORD);
    CHECK(RegGetValueW(HKEY_CURRENT_USER, path, L"rect", RRF_RT_REG_BINARY, &type, nullptr, &size) == ERROR_SUCCESS);
    CHECK(size == sizeof(rect));
    {
        CSettingsStoreSP factory(71);
        auto& store = factory.Create(FALSE, TRUE);
        CHECK(store.IsKindOf(RUNTIME_CLASS(CSettingsStore)));
        CHECK(store.Open(path));
        int number = 1;
        CHECK(store.Read(L"Negative", number) && number == -55);
        DWORD word = 0;
        CHECK(store.Read(L"dword", word) && word == 0xfedcba98UL);
        CString text;
        CHECK(store.Read(L"string", text) && text == L"ABC\x03bb");
        CRect readRect;
        CHECK(store.Read(L"rect", readRect) && readRect == rect);
        BYTE* copy = nullptr;
        UINT count = 0;
        CHECK(store.Read(L"bytes", &copy, &count));
        CHECK(count == sizeof(bytes) && copy && !std::memcmp(copy, bytes, count));
        delete[] copy;
        Record record;
        CHECK(store.Read(L"record", record) && record.value == 0x7394);
        CHECK(!store.Read(L"missing", word));
        CHECK(!store.Write(L"negative", 71));
        CHECK(!store.DeleteValue(L"negative"));
    }
    {
        CSettingsStoreSP factory;
        auto& store = factory.Create(FALSE, FALSE);
        CHECK(store.Open(path));
        CHECK(store.DeleteValue(L"string"));
        CString text;
        CHECK(!store.Read(L"string", text));
        store.Close();
        CHECK(store.DeleteKey(path));
        CHECK(!store.Open(path));
    }
}
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0)) return 2;
    WCHAR path[128]{};
    swprintf_s(path, L"Software\\OpenMFC_StoreTest_%lu_%lu", GetCurrentProcessId(), GetTickCount());
    try { testStore(path); }
    catch (CException* e) {
        std::printf("FAIL %s\n", e->GetRuntimeClass()->m_lpszClassName);
        e->Delete();
        ++failures;
    }
    RegDeleteTreeW(HKEY_CURRENT_USER, path);
    return failures ? 1 : 0;
}
