#include "dlg.h"
App theApp; struct D : CDialog { std::function<void(CDataExchange*)> f; void DoDataExchange(CDataExchange* p) override { if (f) f(p); } } dlg;
unsigned seed = 1; unsigned rnd(unsigned n) { seed = seed * 1103515245 + 12345; return (seed >> 8) % n; }
int main() {
    Start(); theApp.quiet = true; Tpl t(WS_POPUP | DS_SETFONT, 0, 0, 200, 100, L"T", L"MS Shell Dlg", 8); t.item(L"EDIT", L"", ES_AUTOHSCROLL | ES_MULTILINE, 100, 5, 5, 100, 12); printf("create %d\n", dlg.CreateIndirect(t.get()));
    const wchar_t common[] = L"0123456789012345678901234567890123456789 +-.,eEdDxXabnifNIF#INQSp()$%_\t\r\n'\"", odd[] = L"\u00a0\x85\u00ad\u2003\u3000\uff15\u0665\u0967\u2212\u200b\u1680\u180e\ufeff\u00b2\u00bd\v\f\x1f\u2028\u20ac";
    for (int i = 0; i < 5000; ++i) { wchar_t s[90]; int n = rnd(rnd(8) ? 8 : 80); for (int k = 0; k < n; ++k) s[k] = rnd(12) ? common[rnd(rnd(2) ? 40 : (sizeof(common)/2) - 1)] : odd[rnd((sizeof(odd)/2) - 1)]; s[n] = 0; dlg.SetDlgItemText(100, s);
        BYTE b = 77; int v = 77; ULONGLONG u = 77; double d = 77; float f = 77; bool ok[5]; int k = 0;
        auto go = [&](auto& x) { dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, x); }; ok[k++] = dlg.UpdateData(TRUE); }; go(b); go(v); go(u); go(d); go(f);
        if (i < 3) printf("[%d]", i); printf("%d", i); for (int j = 0; j < n; ++j) printf(s[j] > 32 && s[j] < 127 ? " %c" : " %x", s[j]); printf(" => %d%d%d%d%d %d %d %llu %.17g %.9g\n", ok[0], ok[1], ok[2], ok[3], ok[4], b, v, u, d, f); }
    for (int i = 0; i < 1500; ++i) { union { double d; unsigned w[2]; } x; union { float f; unsigned w; } y; x.w[0] = seed * 7 + rnd(1 << 24); x.w[1] = rnd(1 << 16) << 16 | rnd(1 << 16); y.w = rnd(1 << 16) << 16 | rnd(1 << 16); if (i & 1) { x.d = (int)rnd(2000000) / 1000.0; y.f = (float)x.d; }
        CString a, b; dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, x.d); }; dlg.UpdateData(FALSE); dlg.GetDlgItemText(100, a); dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, y.f); }; dlg.UpdateData(FALSE); dlg.GetDlgItemText(100, b); printf("%d %ls %ls\n", i, (LPCWSTR)a, (LPCWSTR)b); }
    Stop();
}
