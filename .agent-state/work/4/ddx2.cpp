#include "dlg.h"
App theApp;
struct D : CDialog { std::function<void(CDataExchange*)> f; void DoDataExchange(CDataExchange* p) override { if (f) f(p); } } dlg;
int cur;
void ex(const char* n, BOOL save, std::function<void(CDataExchange*)> g) {
    printf("%s %s: ", n, save ? "save" : "load"); ::SetFocus(::GetDlgItem(dlg, 101)); theApp.boxes = 0;
    CDataExchange x(&dlg, save); Guard(n, [&] {
        try { g(&x); printf("ok"); } catch (CUserException* e) { printf("CUserException"); e->Delete(); } catch (CException* e) { printf("%s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); }
    });
    printf(" last %u edit %d focus %d\n", x.m_idLastControl, x.m_bEditLastControl, GetDlgCtrlID(::GetFocus()));
}
#define BOTH(n, expr) ex(n, 0, [&](CDataExchange* p) { expr; }); ex(n, 1, [&](CDataExchange* p) { expr; });
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); CoInitialize(nullptr);
    Tpl t(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT, 0, 0, 300, 250, L"T", L"MS Shell Dlg", 8);
    t.item(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 100, 5, 5, 100, 12).item(L"EDIT", L"", WS_TABSTOP, 101, 5, 25, 100, 12)
     .item(L"BUTTON", L"c", WS_TABSTOP | BS_AUTO3STATE, 102, 5, 40, 50, 12).item(L"BUTTON", L"c", WS_TABSTOP | BS_AUTOCHECKBOX, 103, 5, 40, 50, 12)
     .item(L"BUTTON", L"r1", WS_GROUP | WS_TABSTOP | BS_AUTORADIOBUTTON, 110, 5, 60, 50, 12).item(L"BUTTON", L"r2", BS_AUTORADIOBUTTON, 111, 5, 72, 50, 12).item(L"STATIC", L"s", 0, 112, 60, 60, 10, 10).item(L"BUTTON", L"r3", BS_RADIOBUTTON, 113, 5, 84, 50, 12)
     .item(L"LISTBOX", L"", WS_GROUP | WS_TABSTOP | LBS_NOTIFY, 120, 100, 40, 50, 40).item(L"LISTBOX", L"", WS_TABSTOP | LBS_EXTENDEDSEL, 121, 160, 40, 50, 40)
     .item(L"COMBOBOX", L"", CBS_DROPDOWN | WS_TABSTOP, 130, 100, 90, 60, 60).item(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 131, 170, 90, 60, 60)
     .item(L"SCROLLBAR", L"", SBS_HORZ, 140, 5, 110, 90, 10).item(L"msctls_trackbar32", L"", 0, 141, 5, 125, 90, 15)
     .item(L"SysIPAddress32", L"", 0, 142, 5, 145, 90, 12).item(L"SysDateTimePick32", L"", DTS_SHOWNONE, 143, 5, 160, 90, 12).item(L"SysMonthCal32", L"", 0, 144, 120, 120, 120, 110).item(L"SysDateTimePick32", L"", DTS_TIMEFORMAT, 145, 5, 180, 90, 12);
    printf("create %d\n", dlg.CreateIndirect(t.get()));
    for (int id : {120, 121}) for (auto* s : {L"alpha", L"beta", L"Alphabet", L"al"}) ::SendDlgItemMessage(dlg, id, LB_ADDSTRING, 0, (LPARAM)s);
    for (int id : {130, 131}) for (auto* s : {L"alpha", L"beta", L"Alphabet", L"al"}) ::SendDlgItemMessage(dlg, id, CB_ADDSTRING, 0, (LPARAM)s);
    int v = 1; CString s = L"x"; double d = 1; wchar_t buf[8] = L"abc";
    BOTH("missing Text", DDX_Text(p, 999, v)); BOTH("missing TextS", DDX_Text(p, 999, s)); BOTH("missing buf", DDX_Text(p, 999, buf, 8)); BOTH("missing Check", DDX_Check(p, 999, v)); BOTH("missing Radio", DDX_Radio(p, 999, v)); BOTH("missing LB", DDX_LBIndex(p, 999, v)); BOTH("missing LBS", DDX_LBString(p, 999, s)); BOTH("missing CB", DDX_CBString(p, 999, s)); BOTH("missing Scroll", DDX_Scroll(p, 999, v)); BOTH("missing slider", DDX_Slider(p, 999, v));
    { DWORD ip = 5; BOTH("missing ip", DDX_IPAddress(p, 999, ip)); CTime c(2020, 1, 2, 3, 4, 5); BOTH("missing dt", DDX_DateTimeCtrl(p, 999, c)); BOTH("missing mc", DDX_MonthCalCtrl(p, 999, c)); CEdit e; BOTH("missing ctl", DDX_Control(p, 999, e)); }
    for (int i : {-1, 0, 1, 2, 3, 5}) for (int id : {102, 103, 100, 110}) { v = i; ex("Check", 0, [&](CDataExchange* p) { DDX_Check(p, id, v); }); v = 77; ex("Check", 1, [&](CDataExchange* p) { DDX_Check(p, id, v); }); printf("  %d id %d -> %d state %d\n", i, id, v, (int)SendDlgItemMessage(dlg, id, BM_GETCHECK, 0, 0)); }
    for (int i : {-1, 0, 1, 2, 3, 5}) for (int id : {110, 111, 102, 100}) { v = i; ex("Radio", 0, [&](CDataExchange* p) { DDX_Radio(p, id, v); }); printf("  v %d", v); v = 77; ex("Radio", 1, [&](CDataExchange* p) { DDX_Radio(p, id, v); }); printf("  %d id %d -> %d state %d%d%d\n", i, id, v, (int)SendDlgItemMessage(dlg, 110, BM_GETCHECK, 0, 0), (int)SendDlgItemMessage(dlg, 111, BM_GETCHECK, 0, 0), (int)SendDlgItemMessage(dlg, 113, BM_GETCHECK, 0, 0)); }
    CheckDlgButton(dlg, 110, 1); CheckDlgButton(dlg, 111, 1); ex("two", 1, [&](CDataExchange* p) { DDX_Radio(p, 110, v); }); printf("  %d\n", v);
    for (int id : {120, 121, 130, 131}) for (int i : {1, -1, 3, 9, -5, 0}) { bool cb = id >= 130; v = i; ex("Index", 0, [&](CDataExchange* p) { cb ? DDX_CBIndex(p, id, v) : DDX_LBIndex(p, id, v); }); v = 77; ex("Index", 1, [&](CDataExchange* p) { cb ? DDX_CBIndex(p, id, v) : DDX_LBIndex(p, id, v); }); printf("  %d id %d -> %d\n", i, id, v); }
    for (int id : {120, 121, 130, 131}) for (int e : {0, 1}) for (auto* i : {L"beta", L"alp", L"AL", L"ALPHA", L"zz", L"", L"be"}) {
        bool cb = id >= 130; s = i; auto g = [&](CDataExchange* p) { cb ? (e ? DDX_CBStringExact(p, id, s) : DDX_CBString(p, id, s)) : (e ? DDX_LBStringExact(p, id, s) : DDX_LBString(p, id, s)); };
        ex("Str", 0, g); s = L"old"; ex("Str", 1, g); printf("  '%ls' exact %d id %d -> '%ls' sel %d\n", i, e, id, (LPCWSTR)s, (int)SendDlgItemMessage(dlg, id, cb ? CB_GETCURSEL : LB_GETCURSEL, 0, 0)); }
    SendDlgItemMessage(dlg, 120, LB_SETCURSEL, -1, 0); s = L"old"; ex("LBString none", 1, [&](CDataExchange* p) { DDX_LBString(p, 120, s); }); printf("  '%ls'\n", (LPCWSTR)s);
    SendDlgItemMessage(dlg, 131, CB_SETCURSEL, -1, 0); s = L"old"; ex("CBString none", 1, [&](CDataExchange* p) { DDX_CBString(p, 131, s); }); printf("  '%ls'\n", (LPCWSTR)s);
    SetScrollRange(::GetDlgItem(dlg, 140), SB_CTL, 10, 50, FALSE); for (int id : {140, 141}) for (int i : {20, 5, 70, -3}) { auto g = [&](CDataExchange* p) { id == 140 ? DDX_Scroll(p, id, v) : DDX_Slider(p, id, v); }; v = i; ex("Pos", 0, g); v = 77; ex("Pos", 1, g); printf("  %d id %d -> %d\n", i, id, v); }
    for (DWORD i : {0u, 0x01020304u, 0xffffffffu}) { DWORD a = i; auto g = [&](CDataExchange* p) { DDX_IPAddress(p, 142, a); }; ex("IP", 0, g); a = 77; ex("IP", 1, g); printf("  %lx -> %lx\n", i, a); }
    SendDlgItemMessage(dlg, 142, IPM_CLEARADDRESS, 0, 0); { DWORD a = 77; ex("IP", 1, [&](CDataExchange* p) { DDX_IPAddress(p, 142, a); }); printf("  blank %lx\n", a); }
    wchar_t w[8]; SetDlgItemText(dlg, 100, L"123456789"); for (int n : {8, 4, 1}) { wcscpy(w, L"zzzzzzz"); ex("buf", 1, [&](CDataExchange* p) { DDX_Text(p, 100, w, n); }); printf("  %d '%ls'\n", n, w); }
    for (int n : {8, 3, 0}) { wcscpy(w, L"abcdef"); ex("buf", 0, [&](CDataExchange* p) { DDX_Text(p, 100, w, n); }); GetDlgItemText(dlg, 100, buf, 8); printf("  %d '%ls'\n", n, buf); }
    s = CString(L'q', 3000); BOTH("long", DDX_Text(p, 100, s)); printf("  %d\n", s.GetLength());
    for (int N : {10, 20, 30, 31, 32, 33, 40, 62, 63, 64, 65, 100, 127, 128, 200, 255, 256, 300, 398, 399, 400, 401, 600, 2000}) { CString q = CString(L' ', N) + L"5"; SetDlgItemText(dlg, 100, q); LONGLONG l = 77; double f = 77; v = 77; theApp.quiet = true; dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, v); }; dlg.UpdateData(); dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, l); }; dlg.UpdateData(); dlg.f = [&](CDataExchange* p) { DDX_Text(p, 100, f); }; dlg.UpdateData(); printf("  spaces %d: %d %lld %g\n", N, v, l, f); }
    Stop();
}
