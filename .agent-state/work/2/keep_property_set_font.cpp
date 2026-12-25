// Properties in a section of a property set: a font that is loaded belongs to
// its holder, and a default text is copied with all of its characters.
#include <afxctl.h>
#include <afxole.h>
#include <cstdio>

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
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)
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
        BOOL bold = FALSE;
        CHECK(SUCCEEDED(font.m_pFont->get_Bold(&bold)) && bold);
        CString text;
        CHECK(PX_String(&exchange, L"None", text, CString(L"a\0b", 3)) && text.GetLength() == 3);
    }
    std::printf(failures ? "property set font: %d failures\n" : "property set font: ok\n", failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
