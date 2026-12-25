#include "bag.h"
CWinApp app;
template<class F> void Try(const char* n, F f) {
    try { int r = f(); printf("%s -> %d", n, r); }
    catch (COleException* e) { printf("%s threw ole %08lx", n, e->m_sc); e->Delete(); }
    catch (CException* e) { printf("%s threw %s", n, e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
}
Log lg;
struct Named { const char* name; CComVariant v; };
bool textOk = true;
void LoadOne(Bag& bag, const wchar_t* n) {
    CPropbagPropExchange px(&bag, &lg, TRUE, FALSE);
    CPropExchange* p = &px;
    short s = 77; Try("short", [&] { return PX_Short(p, n, s); }); printf(" %d\n", s); s = 77; Try("shortd", [&] { return PX_Short(p, n, s, 5); }); printf(" %d\n", s);
    USHORT us = 77; Try("ushort", [&] { return PX_UShort(p, n, us); }); printf(" %d\n", us);
    long l = 77; Try("long", [&] { return PX_Long(p, n, l); }); printf(" %ld\n", l); l = 77; Try("longd", [&] { return PX_Long(p, n, l, 9); }); printf(" %ld\n", l);
    BOOL b = 77; Try("bool", [&] { return PX_Bool(p, n, b); }); printf(" %d\n", b); b = 77; Try("boold", [&] { return PX_Bool(p, n, b, 9); }); printf(" %d\n", b);
    if (textOk) { CString t = L"old"; Try("str", [&] { return PX_String(p, n, t); }); printf(" %s:%d\n", Narrow(t).c_str(), t.GetLength()); t = L"old"; Try("strd", [&] { return PX_String(p, n, t, L"def"); }); printf(" %s:%d\n", Narrow(t).c_str(), t.GetLength());
    t = L"old"; Try("strD", [&] { return PX_String(p, n, t, CString(L"d\0f", 3)); }); printf(" %s:%d\n", Narrow(t).c_str(), t.GetLength()); }
    CY c; c.int64 = 77; Try("cy", [&] { return PX_Currency(p, n, c); }); printf(" %lld\n", c.int64); CY cd; cd.int64 = 9; Try("cyd", [&] { return PX_Currency(p, n, c, cd); }); printf(" %lld\n", c.int64);
    float f = 77; Try("flt", [&] { return PX_Float(p, n, f); }); printf(" %g\n", f); f = 77; Try("fltd", [&] { return PX_Float(p, n, f, 9); }); printf(" %g\n", f);
    double d = 77; Try("dbl", [&] { return PX_Double(p, n, d); }); printf(" %g\n", d); d = 77; Try("dbld", [&] { return PX_Double(p, n, d, 9); }); printf(" %g\n", d);
    for (VARTYPE vt : {VT_EMPTY, VT_NULL, VT_UI1, VT_UI2, VT_UI4, VT_DATE, VT_VARIANT, VT_I8}) {
        __int64 buf[4] = {0x7777, 1}, def[4] = {5, 5};
        Try(Fmt("vt%d", vt).c_str(), [&] { return p->ExchangeProp(n, vt, buf, nullptr); }); printf(" %llx\n", buf[0]);
        Try(Fmt("vt%d def", vt).c_str(), [&] { return p->ExchangeProp(n, vt, buf, def); }); printf(" %llx\n", buf[0]);
    }
    DWORD v = 5; Try("ver", [&] { return p->ExchangeVersion(v, 3, TRUE); }); printf(" %lx %lx\n", v, px.GetVersion());
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); AfxEnableControlContainer();
    std::vector<Named> all; 
    auto add = [&](const char* n, CComVariant v) { all.push_back({n, v}); };
    add("i2", CComVariant(short(-3))); add("i4", CComVariant(long(70000))); add("i4small", CComVariant(long(4)));
    add("bstr num", CComVariant(L"42")); add("bstr text", CComVariant(L"hello")); add("bstr empty", CComVariant(L"")); { CComVariant v; v.vt = VT_BSTR; v.bstrVal = 0; add("bstr null", v); } { CComVariant v; v.vt = VT_BSTR; v.bstrVal = SysAllocStringLen(L"a\0b", 3); add("bstr nul", v); }
    add("bool", CComVariant(true)); { CComVariant v; v.vt = VT_BOOL; v.boolVal = 5; add("bool5", v); } add("bstr true", CComVariant(L"True"));  add("bstr false", CComVariant(L"False"));
    add("r4", CComVariant(1.5f)); add("r8", CComVariant(-2.5)); { CComVariant v; v.vt = VT_CY; v.cyVal.int64 = 12345; add("cy", v); } { CComVariant v; v.vt = VT_DATE; v.date = 3.25; add("date", v); }
    add("ui1", CComVariant(BYTE(200))); { CComVariant v; v.vt = VT_NULL; add("null", v); } add("empty", CComVariant()); { CComVariant v; v.vt = VT_ERROR; v.scode = 5; add("error", v); }
    { CComVariant v; v.vt = VT_UNKNOWN; v.punkVal = 0; add("unk0", v); } add("ui4", CComVariant((unsigned long)0x80000005)); add("i8", CComVariant(1LL << 40));
    for (auto& a : all) { printf("=== %s\n", a.name); textOk = a.v.vt == VT_BSTR; Bag b; b.values[L"x"] = a.v; LoadOne(b, L"x"); }
    { textOk = true; printf("=== missing\n"); Bag b; LoadOne(b, L"x"); }
    { textOk = false; printf("=== sfalse\n"); Bag b; b.result = S_FALSE; b.values[L"x"] = 4L; LoadOne(b, L"x"); }
    { printf("=== nullname\n"); Bag b; b.values[L"x"] = 4L; LoadOne(b, nullptr); }
    { printf("=== version\n"); Bag b; b.values[L"_Version"] = 0x20003L; LoadOne(b, L"_Version"); CPropbagPropExchange px(&b, 0, TRUE, 0); DWORD v = 1; Try("v", [&] { return px.ExchangeVersion(v, 9, TRUE); }); printf(" %lx %lx\n", v, px.GetVersion()); Try("v", [&] { return px.ExchangeVersion(v, 9, FALSE); }); printf(" %lx %lx\n", v, px.GetVersion()); }
    { printf("=== args\n"); Bag b; b.values[L"x"] = 4L; for (int load : {1, 0}) for (int all : {1, 0}) { CPropbagPropExchange px(&b, 0, load, all); short s = 4, d = 4;
      Try("nullvalue", [&] { return px.ExchangeProp(L"x", VT_I2, nullptr, nullptr); }); puts(""); Try("nullvalue d", [&] { return px.ExchangeProp(L"x", VT_I2, nullptr, &d); }); puts("");
      Try("nullname badtype", [&] { return px.ExchangeProp(nullptr, VT_VARIANT, &s, &d); }); puts(""); Try("nullvalue badtype", [&] { return px.ExchangeProp(L"x", VT_VARIANT, nullptr, &d); }); puts(""); 
      Try("nullvalue bool", [&] { return px.ExchangeProp(L"x", VT_BOOL, nullptr, nullptr); }); puts(""); Try("nullvalue str", [&] { return px.ExchangeProp(L"x", VT_BSTR, nullptr, nullptr); }); puts(""); 
      Try("nullname same", [&] { return px.ExchangeProp(nullptr, VT_I2, &s, &d); }); puts("");
      BOOL big = 0x10000; Try("big", [&] { return px.ExchangeProp(L"x", VT_BOOL, &big, nullptr); }); puts("");
      Try("byref", [&] { return px.ExchangeProp(L"x", VT_I4|VT_BYREF, &big, nullptr); }); puts("");Try("color", [&] { return px.ExchangeProp(L"x", VT_COLOR, &big, nullptr); }); puts("");
    } }
    TerminateProcess(GetCurrentProcess(), 0);
}
