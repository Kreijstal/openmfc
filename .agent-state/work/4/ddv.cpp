#include "dlg.h"
App theApp;
struct D : CDialog { void DoDataExchange(CDataExchange* p) override {} } dlg;
void ex(const char* n, BOOL save, int prev, std::function<void(CDataExchange*)> g) {
    printf("%s %s prev %d: ", n, save ? "save" : "load", prev); ::SetFocus(::GetDlgItem(dlg, 101)); theApp.boxes = 0;
    CDataExchange x(&dlg, save); if (prev == 130) x.PrepareCtrl(130); else if (prev == 1130) x.PrepareEditCtrl(130); else if (prev == 1) {} else if (prev) x.PrepareEditCtrl(prev);
    Guard(n, [&] { try { g(&x); printf("ok"); } catch (CUserException* e) { printf("CUserException"); e->Delete(); } catch (CException* e) { printf("%s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } });
    DWORD a = 0, b = 0; dlg.SendDlgItemMessage(100, EM_GETSEL, (WPARAM)&a, (LPARAM)&b);
    printf(" focus %d sel %lu-%lu limit %d\n", GetDlgCtrlID(::GetFocus()), a, b, (int)dlg.SendDlgItemMessage(100, EM_GETLIMITTEXT)); dlg.SendDlgItemMessage(100, EM_SETSEL, 0, 0);
}
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic);
    Tpl t(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT, 0, 0, 300, 250, L"T", L"MS Shell Dlg", 8);
    t.item(L"EDIT", L"abcdef", WS_TABSTOP | ES_AUTOHSCROLL, 100, 5, 5, 100, 12).item(L"EDIT", L"", WS_TABSTOP, 101, 5, 25, 100, 12).item(L"BUTTON", L"c", WS_TABSTOP | BS_AUTO3STATE, 102, 5, 40, 50, 12)
     .item(L"COMBOBOX", L"", CBS_DROPDOWN | WS_TABSTOP, 130, 100, 90, 60, 60).item(L"msctls_trackbar32", L"", 0, 141, 5, 125, 90, 15);
    printf("create %d\n", dlg.CreateIndirect(t.get()));
#define DDV(n, F, T, ...) for (auto a : std::vector<std::vector<T>>{__VA_ARGS__}) for (int save : {0, 1}) { printf("%.17g in %.17g..%.17g  ", (double)a[0], (double)a[1], (double)a[2]); ex(n, save, 100, [&](CDataExchange* p) { F(p, a[0], a[1], a[2]); }); }
    DDV("byte", DDV_MinMaxByte, BYTE, {5, 1, 9}, {0, 1, 9}, {200, 1, 9}, {5, 9, 1}, {9, 9, 9})
    DDV("short", DDV_MinMaxShort, short, {-5, -9, 9}, {-10, -9, 9}, {200, 1, 9}, {5, 9, 1})
    DDV("int", DDV_MinMaxInt, int, {-5, -9, 9}, {-10, -9, 9}, {200, 1, 9}, {5, 9, 1}, {0, INT_MIN, -1})
    DDV("uint", DDV_MinMaxUInt, UINT, {5, 1, 9}, {0, 1, 9}, {4000000000u, 1, 3000000000u}, {5, 9, 1})
    DDV("long", DDV_MinMaxLong, long, {-10, -9, 9}, {200, 1, 9})
    DDV("dword", DDV_MinMaxDWord, DWORD, {0, 1, 9}, {4000000000u, 1, 3000000000u}, {5, 9, 1})
    DDV("ll", DDV_MinMaxLongLong, LONGLONG, {5, 1, 9}, {-10, -9, 9}, {0, LLONG_MIN, -1}, {200, 1, 9})
    DDV("ull", DDV_MinMaxULongLong, ULONGLONG, {5, 1, 9}, {0, 1, 9}, {ULLONG_MAX, 1, ULLONG_MAX - 1})
    DDV("float", DDV_MinMaxFloat, float, {5, 1, 9}, {0, 1, 9}, {1e30f, 0.1f, 1.f / 3}, {NAN, 0, 1}, {0.5f, NAN, 1}, {5, 9, 1}, {-1, 1234567.f, 12345678.f})
    DDV("double", DDV_MinMaxDouble, double, {5, 1, 9}, {0, 1, 9}, {1e300, 0.1, 1. / 3}, {NAN, 0, 1}, {5, 9, 1}, {-1, 1234567, 123456789012345678.}, {0, 1e-7, 1e15})
    DDV("slider", DDV_MinMaxSlider, DWORD, {5, 1, 9}, {0, 1, 9}, {200, 1, 9}, {5, 9, 1})
    for (int prev : {1, 102, 130, 1130, 101}) for (int save : {0, 1}) { ex("int", save, prev, [&](CDataExchange* p) { DDV_MinMaxInt(p, 5, 6, 7); }); ex("max", save, prev, [&](CDataExchange* p) { DDV_MaxChars(p, L"abcdef", 5); }); }
    for (int prev : {100, 1}) for (int n : {-1, 0, 5, 6, 7, 40000}) for (int save : {0, 1}) { printf("%d ", n); ex("maxchars", save, prev, [&](CDataExchange* p) { DDV_MaxChars(p, L"abcdef", n); }); }
    for (int save : {0, 1}) for (DWORD v : {0, 5, 50}) { dlg.SendDlgItemMessage(141, TBM_SETRANGE, 0, MAKELONG(0, 100)); CDataExchange x(&dlg, save); int k = v; DDX_Slider(&x, 141, k); DDV_MinMaxSlider(&x, v, 3, 9); printf("slider %d %lu: range %d..%d\n", save, v, (int)dlg.SendDlgItemMessage(141, TBM_GETRANGEMIN), (int)dlg.SendDlgItemMessage(141, TBM_GETRANGEMAX)); }
    for (int prev : {130, 1130}) { SendDlgItemMessage(dlg, 130, CB_LIMITTEXT, 100, 0); ex("maxcombo", 0, prev, [&](CDataExchange* p) { DDV_MaxChars(p, L"ab", 5); }); COMBOBOXINFO ci{sizeof ci}; GetComboBoxInfo(::GetDlgItem(dlg, 130), &ci); printf(" combo limit %d\n", (int)::SendMessage(ci.hwndItem, EM_GETLIMITTEXT, 0, 0)); }
    Stop();
}
