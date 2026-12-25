#include "pbobj.h"
#include <random>
int main() { setvbuf(stdout, nullptr, _IOFBF, 1 << 20); AfxWinInit(GetModuleHandle(0), 0, L"", 0); AfxOleInit(); std::mt19937 g(7); auto rnd = [&](unsigned n) { return g() % n; };
  const VARTYPE types[] = {VT_UI1, VT_I2, VT_I4, VT_BOOL, VT_R4, VT_R8, VT_CY, VT_COLOR, VT_BSTR, VT_LPSTR, VT_DATE, VT_UI4};
  Bag b; b.quiet = true; b.coerce = true; 
  for (int i = 0; i < 20000; ++i) { VARTYPE t = types[rnd(12)]; const wchar_t* names[] = {L"a", L"b", L"c", L"d"}; const wchar_t* n = names[rnd(4)]; BOOL load = rnd(2), all = rnd(2); b.result = rnd(12) == 0 ? E_FAIL : rnd(12) == 0 ? S_FALSE : S_OK; if (rnd(5) == 0) b.values.erase(n);
    CPropbagPropExchange px(&b, 0, load, all); int r; std::string out;
    if (t == VT_BSTR || t == VT_LPSTR) { const wchar_t* w[] = {L"", L"1", L"abc", L"-7.5", L"True", L"300"}; CString v = w[rnd(6)], d = w[rnd(6)]; LPCWSTR lit = d; bool def = rnd(3); r = px.ExchangeProp(n, t, &v, !def ? nullptr : t == VT_BSTR ? (const void*)&d : lit); out = Narrow(v); }
    else { __int64 v = 0, d = 0; auto fill = [&](__int64& x) { switch (t) { case VT_R4: *(float*)&x = float(int(rnd(5)) - 2); break; case VT_R8: *(double*)&x = double(int(rnd(5)) - 2) / 2; break; case VT_CY: x = rnd(4) * 10000; break; default: *(int*)&x = int(rnd(5)) - 2; } }; fill(v); fill(d); bool def = rnd(3); r = px.ExchangeProp(n, t, &v, def ? &d : nullptr); out = Fmt("%llx", v); }
    printf("%d t%d load%d all%d %d %s |", i, t, load, all, r, out.c_str()); auto f = b.values.find(n); puts(f == b.values.end() ? "-" : Var(f->second).c_str()); }
  fflush(stdout); TerminateProcess(GetCurrentProcess(), 0); }
