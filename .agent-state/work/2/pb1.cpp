#include "bag.h"
CWinApp app;
template<class F> void Try(const char* n, F f) {
    try { int r = f(); printf("%s -> %d\n", n, r); }
    catch (COleException* e) { printf("%s threw ole %08lx\n", n, e->m_sc); e->Delete(); }
    catch (CException* e) { printf("%s threw %s\n", n, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
}
Log lg;
#define V(T, x, f) T x = f
void SaveAll(Bag& bag, BOOL all) {
    printf("--- save all=%d\n", all);
    CPropbagPropExchange px(&bag, &lg, FALSE, all);
    printf("refs %d loading %d async %d version %lu\n", bag.refs, px.IsLoading(), px.IsAsynchronous(), px.GetVersion());
    CPropExchange* p = &px;
    DWORD v = 0;
    Try("ver", [&] { return p->ExchangeVersion(v, 0x10002, TRUE); }); printf("v %lx %lx\n", v, px.GetVersion());
    Try("ver", [&] { return p->ExchangeVersion(v, 0x10003, FALSE); }); printf("v %lx %lx\n", v, px.GetVersion());
    short s = 5; Try("short", [&] { return PX_Short(p, L"short", s); }); Try("shortd", [&] { return PX_Short(p, L"shortd", s, 5); }); Try("shorte", [&] { return PX_Short(p, L"shorte", s, 6); });
    USHORT us = 40000; Try("ushort", [&] { return PX_UShort(p, L"ushort", us); }); Try("ushortd", [&] { return PX_UShort(p, L"ushortd", us, us); }); 
    long l = 70000; Try("long", [&] { return PX_Long(p, L"long", l); }); Try("longd", [&] { return PX_Long(p, L"longd", l, l); }); Try("longe", [&] { return PX_Long(p, L"longe", l, 3); });
    DWORD ul = 0x80000005; Try("ulong", [&] { return PX_ULong(p, L"ulong", ul); }); Try("ulongd", [&] { return PX_ULong(p, L"ulongd", ul, ul); }); Try("color", [&] { return PX_Color(p, L"color", ul); }); Try("colord", [&] { return PX_Color(p, L"colord", ul, 5); });
    BOOL b = 5; Try("bool", [&] { return PX_Bool(p, L"bool", b); }); Try("boold", [&] { return PX_Bool(p, L"boold", b, TRUE); }); Try("boole", [&] { return PX_Bool(p, L"boole", b, 5); }); b = 0; Try("boolf", [&] { return PX_Bool(p, L"boolf", b, 5); });
    CString t = L"abc"; Try("str", [&] { return PX_String(p, L"str", t); }); Try("strd", [&] { return PX_String(p, L"strd", t, L"abc"); }); Try("strD", [&] { return PX_String(p, L"strD", t, L"ABC"); }); Try("strC", [&] { return PX_String(p, L"strC", t, CString(L"abc")); }); Try("strE", [&] { return PX_String(p, L"strE", t, CString(L"x")); });
    CString nul(L"a\0b", 3); Try("strn", [&] { return PX_String(p, L"strn", nul, L"a"); }); Try("strn2", [&] { return PX_String(p, L"strn2", nul); });
    CString em; Try("strem", [&] { return PX_String(p, L"strem", em); }); Try("strem2", [&] { return PX_String(p, L"strem2", em, L""); }); 
    CY cy; cy.int64 = 12345; CY cd; cd.int64 = 1; Try("cy", [&] { return PX_Currency(p, L"cy", cy); }); Try("cyd", [&] { return PX_Currency(p, L"cyd", cy, cy); }); Try("cye", [&] { return PX_Currency(p, L"cye", cy, cd); });
    float f = 1.5f; Try("flt", [&] { return PX_Float(p, L"flt", f); }); Try("fltd", [&] { return PX_Float(p, L"fltd", f, 1.5f); }); f = -0.0f; Try("fltz", [&] { return PX_Float(p, L"fltz", f, 0.0f); });
    double d = 2.5; Try("dbl", [&] { return PX_Double(p, L"dbl", d); }); Try("dbld", [&] { return PX_Double(p, L"dbld", d, 2.5); });
    d = -0.0; Try("dblz", [&] { return PX_Double(p, L"dblz", d, 0.0); });
    for (VARTYPE vt : {VT_EMPTY, VT_NULL, VT_UI1, VT_UI2, VT_UI4, VT_I1, VT_DATE, VT_LPSTR, VT_LPWSTR, VT_VARIANT, VT_INT, VT_I8, VT_ERROR, VT_UNKNOWN, VT_DISPATCH}) {
        if (vt == VT_LPSTR || vt == VT_LPWSTR || vt == VT_VARIANT || vt == VT_UNKNOWN || vt == VT_DISPATCH) continue;
        double buf[4] = {3.5, 1}; double def[4] = {3.5, 1}, def2[4] = {4.5, 1};
        Try(Fmt("vt%d", vt).c_str(), [&] { return p->ExchangeProp(L"raw", vt, buf, nullptr); });
        Try(Fmt("vt%d same", vt).c_str(), [&] { return p->ExchangeProp(L"raw", vt, buf, def); });
        Try(Fmt("vt%d diff", vt).c_str(), [&] { return p->ExchangeProp(L"raw", vt, buf, def2); });
    }
    Try("lpstr", [&] { return p->ExchangeProp(L"lpstr", VT_LPSTR, &t, nullptr); });
    Try("bstr", [&] { return p->ExchangeProp(L"bstr", VT_BSTR, &t, nullptr); });
    Try("lpwstr", [&] { return p->ExchangeProp(L"lpwstr", VT_LPWSTR, &t, nullptr); });
    Try("nullname", [&] { return p->ExchangeProp(nullptr, VT_I2, &s, nullptr); });
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    printf("bool/dt sizes ok\n");
    { Bag b; SaveAll(b, TRUE); printf("refs %d\n", b.refs); }
    { Bag b; SaveAll(b, FALSE); printf("refs %d\n", b.refs); }
    { Bag b; b.result = E_FAIL; CPropbagPropExchange px(&b, &lg, FALSE, TRUE); long l = 4; Try("fail", [&] { return PX_Long(&px, L"l", l); }); CString s; Try("fail", [&] { return PX_String(&px, L"l", s); }); Try("ver", [&] { DWORD v = 5; return px.ExchangeVersion(v, 6, 0); }); }
    { Bag b; b.result = S_FALSE; CPropbagPropExchange px(&b, &lg, FALSE, TRUE); long l = 4; Try("sfalse", [&] { return PX_Long(&px, L"l", l); }); }
    { CPropbagPropExchange* px = new CPropbagPropExchange(nullptr, nullptr, TRUE, 7); printf("null bag ok loading %d\n", px->IsLoading()); delete px; }
    { CPropbagPropExchange px(nullptr, nullptr, 7, 0); printf("loading %d\n", px.IsLoading()); }
    TerminateProcess(GetCurrentProcess(), 0);
}
