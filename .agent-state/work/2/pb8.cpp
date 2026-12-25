#include "pbobj.h"
class IMPORTED CPropertySection { public: CPropertySection(); ~CPropertySection(); private: void* storage[64]; };
class CPropsetPropExchange : public CPropExchange { public: IMPORTED CPropsetPropExchange(CPropertySection&, IStorage*, BOOL loading); IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override; IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override; IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override; IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override; void* storage[32]; };
long R(IUnknown* u) { u->AddRef(); return u->Release(); }
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    CComPtr<IFont> font; OleCreateFontIndirect(&fd, IID_IFont, (void**)&font); printf("%ld\n", R(font));
    { CFontHolder h(nullptr); font.p->AddRef(); h.SetFont(font); printf("set %ld\n", R(font)); font.p->AddRef(); h.SetFont(font); printf("again %ld\n", R(font)); h.ReleaseFont(); printf("rel %ld\n", R(font)); font.p->AddRef(); h.SetFont(font); } printf("dtor %ld\n", R(font));
    { CFontHolder h(nullptr), a(nullptr); a.InitializeFont(&fd); printf("amb %ld\n", R(a.m_pFont)); LPFONTDISP d = a.GetFontDispatch(); printf("disp %ld\n", R(a.m_pFont)); d->Release(); h.InitializeFont(&fd, a.GetFontDispatch()); printf("init from amb %ld same %d\n", R(a.m_pFont), h.m_pFont == a.m_pFont); }
    CPropertySection s; CPropsetPropExchange px(s, 0, TRUE); CString t; PX_String(&px, L"x", t, CString(L"d\0f", 3)); printf("propset default %d\n", t.GetLength());
    // order of release
    struct B : Bag { STDMETHODIMP_(ULONG) AddRef() { puts("bag +"); return 2; } STDMETHODIMP_(ULONG) Release() { puts("bag -"); return 1; } } b; { CPropbagPropExchange p(&b, &lg, 0, 0); puts("made"); }
    TerminateProcess(GetCurrentProcess(), 0);
}
