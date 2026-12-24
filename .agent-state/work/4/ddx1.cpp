#include "dlg.h"
App theApp;
struct D : CDialog { std::function<void(CDataExchange*)> f; void DoDataExchange(CDataExchange* p) override { if (f) f(p); } } dlg;
template<class T> void show(T v) { if constexpr (std::is_floating_point_v<T>) printf("%.17g", (double)v); else if constexpr (std::is_signed_v<T>) printf("%lld", (long long)v); else printf("%llu", (unsigned long long)v); }
template<class T> void num(const char* name) {
    static const wchar_t* t[] = {L"", L" ", L"abc", L"12", L" 12 ", L"\t7", L"7\t", L"+5", L"-5", L"- 5", L"+-5", L"--5", L"12abc", L"1 2", L"0x10", L"010", L"255", L"256", L"300", L"-1", L"32767", L"32768", L"-32768", L"-32769", L"65535",L"65536",
        L"2147483647", L"2147483648", L"-2147483648", L"-2147483649", L"4294967295", L"4294967296", L"99999999999", L"9223372036854775807", L"9223372036854775808", L"-9223372036854775808", L"-9223372036854775809", L"18446744073709551615", L"18446744073709551616", L"99999999999999999999999999999999999999999999", L"-0", L"+", L"-", L"1.5", L"1,5", L"1,000", L".5", L"5.", L"1e3", L"1e400", L"-1e400", L"1e39",L"1e-400", L"inf", L"nan", L"0x1p3", L"1d3", L"00000000000000000000000000000000000000000000000012", L"                                              3", L"5\u00a0", L"\u00a05", L"\u0665", L"\r\n5"};
    printf("== %s\n", name);
    for (auto* s : t) {
        dlg.SetDlgItemText(100, s); dlg.GetDlgItem(101)->SetFocus(); dlg.SendDlgItemMessage(100, EM_SETSEL, 0, 0);
        T v = (T)77; theApp.quiet = true; theApp.boxes = 0; theApp.last.clear();
        BOOL r = -1; Guard("num", [&] { dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, v); }; r = dlg.UpdateData(TRUE); });
        DWORD a = 0, b = 0; dlg.SendDlgItemMessage(100, EM_GETSEL, (WPARAM)&a, (LPARAM)&b);
        printf("'%ls' -> %d ", s, r); show(v); printf(" focus %d sel %lu-%lu", GetDlgCtrlID(GetFocus()), a, b);
        if (theApp.boxes) printf(" box%d '%ls' %x %x", theApp.boxes, theApp.last.c_str(), theApp.lastType, theApp.lastHelp); printf("\n");
    }
}
template<class T> void out(const char* n, std::initializer_list<T> l) { printf("== out %s\n", n); for (T v : l) { dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, v); }; BOOL r = dlg.UpdateData(FALSE); CString s; dlg.GetDlgItemText(100, s); printf("%d '%ls'\n", r, (LPCWSTR)s); } }
int main() {
    Start(); Tpl t(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT, 0, 0, 200, 100, L"T", L"MS Shell Dlg", 8);
    t.item(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL|ES_MULTILINE, 100, 5, 5, 100, 12).item(L"EDIT", L"", WS_TABSTOP, 101, 5, 25, 100, 12);
    printf("create %d\n", dlg.CreateIndirect(t.get())); 
    num<BYTE>("BYTE"); num<short>("short"); num<int>("int"); num<UINT>("UINT"); num<long>("long"); num<DWORD>("DWORD"); num<LONGLONG>("LL"); num<ULONGLONG>("ULL"); num<float>("float"); num<double>("double");
    out<BYTE>("BYTE", {0, 255}); out<short>("short", {-32768, 32767}); out<int>("int", {INT_MIN, INT_MAX, 0}); out<UINT>("UINT", {UINT_MAX}); out<DWORD>("DWORD", {UINT_MAX}); out<LONGLONG>("LL", {LLONG_MIN, LLONG_MAX}); out<ULONGLONG>("ULL", {ULLONG_MAX});
    out<float>("float", {0.f, -0.f, 1.5f, 0.1f, 1e10f, 1e-10f, 3.4e38f, 1234567.f, 12345678.f, 16777216.f, 1.f / 3, INFINITY, -INFINITY, NAN});
    out<double>("double", {0., -0., 1.5, 0.1, 1e10, 1e15, 1e16, 1e-10, 1.7e308, 1. / 3, 123456789012345678., 5e-324, INFINITY, NAN});
    Stop();
}
