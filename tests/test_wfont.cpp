// Properties in a section of a property set: a font that is loaded belongs to
// its holder, and a default text is copied with all of its characters.
#include <afxctl.h>
#include <initializer_list>
#include <afxole.h>
#include <cstdio>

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


// Exported but not declared in public headers.
#define IMPORTED __declspec(dllimport)
class IMPORTED CPropertySection {
public:
    CPropertySection();
    ~CPropertySection();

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

CWinApp app;

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    int failures = 0;
#define CHECK_(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    {
        CPropertySection section;
        FONTDESC description = {sizeof(description), const_cast<LPOLESTR>(L"MS Shell Dlg")};
        description.cySize.int64 = 140000;
        description.sWeight = FW_BOLD;
        {
            CFontHolder font(nullptr);
            font.InitializeFont(&description);
            CPropsetPropExchange exchange(section, nullptr, FALSE);
            CHECK(PX_Font(&exchange, L"Font", font));
        }
        CPropsetPropExchange exchange(section, nullptr, TRUE);
        CFontHolder font(nullptr);
        CHECK(PX_Font(&exchange, L"Font", font) && font.m_pFont);
        font.m_pFont->AddRef();
        CHECK(font.m_pFont->Release() == 1);
        for (LPCWSTR face : {L"MS Shell Dlg", L"Arial", L"MS Sans Serif", L"Tahoma"}) for (int weight : {400, 700, 900}) for (int size : {80000, 140000}) {
            FONTDESC d = {sizeof(d), const_cast<LPOLESTR>(face)}; d.cySize.int64 = size; d.sWeight = (SHORT)weight; CFontHolder h(nullptr); h.InitializeFont(&d); CPropertySection sec; { CPropsetPropExchange x(sec, nullptr, FALSE); PX_Font(&x, L"Font", h); } CPropsetPropExchange x(sec, nullptr, TRUE); CFontHolder l(nullptr); PX_Font(&x, L"Font", l);
            for (CFontHolder* q : {&h, &l}) { BOOL b = 5; SHORT w = -1; CY c{}; BSTR n = nullptr; SHORT cs = -1; if (q->m_pFont) { q->m_pFont->get_Bold(&b); q->m_pFont->get_Weight(&w); q->m_pFont->get_Size(&c); q->m_pFont->get_Name(&n); q->m_pFont->get_Charset(&cs); } printf("%ls %d %d: %d %d %lld %ls %d\n", face, weight, size, b, w, c.int64, n ? n : L"-", cs); } }
        BOOL bold = FALSE;
        CHECK(SUCCEEDED(font.m_pFont->get_Bold(&bold)) && bold);
        CString text;
        CHECK(PX_String(&exchange, L"None", text, CString(L"a\0b", 3)) && text.GetLength() == 3);
    }
    std::printf(failures ? "property set font: %d failures\n" : "property set font: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
