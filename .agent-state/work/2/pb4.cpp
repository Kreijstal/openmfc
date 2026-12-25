#include "pbobj.h"
// second identity: another pointer of the same object
struct Two : IUnknown { Obj* o; bool same; int refs = 1; STDMETHODIMP QueryInterface(REFIID i, void** p) { printf("   two QI\n"); if (same) return o->QueryInterface(i, p); *p = 0; return E_NOINTERFACE; } STDMETHODIMP_(ULONG) AddRef() { return ++refs; } STDMETHODIMP_(ULONG) Release() { return --refs; } };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    { printf("== font defaults\n"); Bag b; CPropbagPropExchange px(&b, 0, FALSE, FALSE), all(&b, 0, FALSE, TRUE); CFontHolder f(nullptr); FONTDESC g = fd; g.lpstrName = (LPOLESTR)L"MS Shell Dlg"; f.InitializeFont(&g); 
      BSTR n; f.m_pFont->get_Name(&n); g.lpstrName = n; f.m_pFont->get_Size(&g.cySize); f.m_pFont->get_Weight(&g.sWeight); f.m_pFont->get_Charset(&g.sCharset); f.m_pFont->get_Italic(&g.fItalic); f.m_pFont->get_Underline(&g.fUnderline); f.m_pFont->get_Strikethrough(&g.fStrikethrough);
      printf("%lld %d %d %d %d %d\n", g.cySize.int64, g.sWeight, g.sCharset, g.fItalic, g.fUnderline, g.fStrikethrough);
      auto t = [&](const char* w, const FONTDESC* d, IFontDisp* a, CPropbagPropExchange& x) { Try(w, [&] { return PX_Font(&x, L"f", f, d, a); }); puts(""); };
      t("same", &g, 0, px); t("same all", &g, 0, all); t("none", 0, 0, px);
      FONTDESC h = g; h.sWeight++; t("weight", &h, 0, px); h = g; h.fItalic = 1; t("italic", &h, 0, px); h = g; h.fUnderline = 1; t("under", &h, 0, px); h = g; h.fStrikethrough = 1; t("strike", &h, 0, px); h = g; h.cySize.int64++; t("size", &h, 0, px); h = g; h.sCharset = 1; t("charset", &h, 0, px); h = g; h.lpstrName = (LPOLESTR)L"ms shell dlg"; t("case", &h, 0, px); h = g; h.lpstrName = 0; t("null name", &h, 0, px); h = g; h.cbSizeofstruct = 0; t("cb", &h, 0, px);
      CFontHolder a(nullptr); a.InitializeFont(&g); CComQIPtr<IFontDisp> ad(a.m_pFont); t("ambient eq", 0, ad, px); t("ambient eq desc diff", &fd, ad, px); a.m_pFont->put_Italic(1); t("ambient diff", 0, ad, px); t("ambient diff desc same", &g, ad, px); t("ambient self", 0, CComQIPtr<IFontDisp>(f.m_pFont), px);
      a.m_pFont->put_Italic(0);  t("ambient eq again", 0, ad, px); t("ambient eq all", 0, ad, all);
      Obj o("o"); o.disp = true; t("ambient nofont", 0, (IFontDisp*)(IDispatch*)&o, px); t("ambient nofont desc same", &g, (IFontDisp*)(IDispatch*)&o, px); printf("%ld\n", o.refs);
      CFontHolder std(nullptr); FONTDESC z = {sizeof z, (LPOLESTR)L"MS Shell Dlg", {{120000}}, 400, DEFAULT_CHARSET}; std.InitializeFont(&z); short cs; std.m_pFont->get_Charset(&cs); printf("cs %d\n", cs); std.m_pFont->put_Charset(1);  std.m_pFont->get_Charset(&cs); printf("cs %d\n", cs); Try("std", [&] { return PX_Font(&px, L"std", std); }); puts("");
    }
    { printf("== identity\n"); Bag b; CPropbagPropExchange px(&b, 0, FALSE, FALSE), all(&b, 0, FALSE, TRUE); Obj o("o"), p("p"); Two t, no; t.o = &o; t.same = true; no.o = &o; no.same = false; LPUNKNOWN u = (IPersistStream*)&o, pu = &t;
      Try("two", [&] { return PX_IUnknown(&px, L"u", u, IID_IUnknown, &t); }); puts(""); Try("two all", [&] { return PX_IUnknown(&all, L"u", u, IID_IUnknown, &t); }); puts(""); Try("two b", [&] { return PX_IUnknown(&px, L"u", pu, IID_IUnknown, (IPersistStream*)&o); }); puts(""); Try("two no", [&] { return PX_IUnknown(&px, L"u", u, IID_IUnknown, &no); }); puts(""); pu = &no; Try("no first", [&] { return PX_IUnknown(&px, L"u", pu, IID_IUnknown, &t); }); puts(""); Try("no first eq", [&] { return PX_IUnknown(&px, L"u", pu, IID_IUnknown, &no); }); puts(""); b.values.clear(); printf("%ld %d %d\n", o.refs, t.refs, no.refs); }
    { printf("== colour\n"); Bag b; DWORD c = 5; CPropbagPropExchange px(&b, 0, TRUE, FALSE); Try("missing", [&] { return px.ExchangeProp(L"c", VT_COLOR, &c, nullptr); }); printf(" %lu\n", c); DWORD d = 0x99; Try("missing d", [&] { return px.ExchangeProp(L"c", VT_COLOR, &c, &d); }); printf(" %lx\n", c); b.values[L"c"] = 7L; Try("there", [&] { return PX_Color(&px, L"c", c, 3); }); printf(" %lx\n", c);
      CString s; Try("lpstr", [&] { return px.ExchangeProp(L"zz", VT_LPSTR, &s, nullptr); }); puts(""); Try("lpstr", [&] { return px.ExchangeProp(L"zz", VT_LPSTR, &s, L"q\0q"); }); printf("%s\n", Narrow(s).c_str());
      CPropbagPropExchange sv(&b, 0, FALSE, FALSE); d = 7; c = 7; Try("col same", [&] { return sv.ExchangeProp(L"c", VT_COLOR, &c, &d); }); puts(""); s = L"q"; Try("lpstr same", [&] { return sv.ExchangeProp(L"c", VT_LPSTR, &s, L"q"); }); puts(""); }
    TerminateProcess(GetCurrentProcess(), 0);
}
