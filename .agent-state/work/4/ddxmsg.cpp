#include "dlg.h"
App theApp; bool logOn;
struct D : CDialog { void DoDataExchange(CDataExchange* p) override {} } dlg;
LRESULT CALLBACK Sub(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) { bool ptr = m == 0xC || m == 0xD || (l >> 20); if (logOn && m != 0x31F) { logOn = false; printf(" %d:%x(%llx,%s%llx)", GetDlgCtrlID(h), m, (long long)w, ptr ? "p" : "", ptr ? 0 : (long long)l); if (m==0xc||m==LB_SELECTSTRING||m==CB_SELECTSTRING||m==LB_FINDSTRINGEXACT||m==CB_FINDSTRINGEXACT||m==LB_FINDSTRING||m==CB_FINDSTRING) printf("'%ls'", (LPCWSTR)l); logOn = true; } LRESULT r = DefSubclassProc(h, m, w, l); return r; }
void ex(const char* n, BOOL save, std::function<void(CDataExchange*)> g) {
    printf("%s %d:", n, save); CDataExchange x(&dlg, save); logOn = true;
    Guard(n, [&] { try { g(&x); } catch (CException* e) { printf(" %s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }); logOn = false; printf(" last %u %d\n", x.m_idLastControl, x.m_bEditLastControl);
}
#define BOTH(n, expr) ex(n, 0, [&](CDataExchange* p) { expr; }); ex(n, 1, [&](CDataExchange* p) { expr; });
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic); CoInitialize(nullptr);
    Tpl t(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT, 0, 0, 300, 250, L"T", L"MS Shell Dlg", 8);
    t.item(L"EDIT", L"77", WS_TABSTOP | ES_AUTOHSCROLL, 100, 5, 5, 100, 12).item(L"EDIT", L"", WS_TABSTOP, 101, 5, 25, 100, 12).item(L"BUTTON", L"c", WS_TABSTOP | BS_AUTO3STATE, 102, 5, 40, 50, 12)
     .item(L"BUTTON", L"r1", WS_GROUP | WS_TABSTOP | BS_AUTORADIOBUTTON, 110, 5, 60, 50, 12).item(L"BUTTON", L"r2", BS_AUTORADIOBUTTON, 111, 5, 72, 50, 12).item(L"STATIC", L"s", 0, 112, 60, 60, 10, 10).item(L"BUTTON", L"r3", BS_RADIOBUTTON, 113, 5, 84, 50, 12)
     .item(L"LISTBOX", L"", WS_GROUP | WS_TABSTOP | LBS_NOTIFY, 120, 100, 40, 50, 40).item(L"LISTBOX", L"", WS_TABSTOP | LBS_EXTENDEDSEL, 121, 160, 40, 50, 40)
     .item(L"COMBOBOX", L"", CBS_DROPDOWN | WS_TABSTOP, 130, 100, 90, 60, 60).item(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 131, 170, 90, 60, 60).item(L"COMBOBOX", L"", CBS_SIMPLE | WS_TABSTOP, 132, 170, 90, 60, 60)
     .item(L"SCROLLBAR", L"", SBS_HORZ, 140, 5, 110, 90, 10).item(L"msctls_trackbar32", L"", 0, 141, 5, 125, 90, 15).item(L"SysIPAddress32", L"", 0, 142, 5, 145, 90, 12)
     .item(L"SysDateTimePick32", L"", DTS_SHOWNONE, 143, 5, 160, 90, 12).item(L"SysMonthCal32", L"", 0, 144, 120, 120, 120, 110).item(L"RichEdit20W", L"", 0, 150, 5, 180, 90, 12);
    LoadLibraryA("riched20.dll"); printf("create %d\n", dlg.CreateIndirect(t.get()));
    for (int id : {120, 121}) for (auto* s : {L"alpha", L"beta", L"Alphabet", L"al"}) ::SendDlgItemMessage(dlg, id, LB_ADDSTRING, 0, (LPARAM)s);
    for (int id : {130, 131, 132}) for (auto* s : {L"alpha", L"beta", L"Alphabet", L"al"}) ::SendDlgItemMessage(dlg, id, CB_ADDSTRING, 0, (LPARAM)s);
    for (HWND h = GetTopWindow(dlg); h; h = GetWindow(h, GW_HWNDNEXT)) SetWindowSubclass(h, Sub, 1, 0);
    int v = 1; CString s; wchar_t w[10] = L"77";
    BOTH("int", DDX_Text(p, 100, v)); BOTH("same int", DDX_Text(p, 100, v)); double d = 77; float f = 78; BOTH("double", DDX_Text(p, 100, d)); BOTH("float", DDX_Text(p, 100, f)); s = L"abc"; BOTH("str", DDX_Text(p, 100, s)); BOTH("same str", DDX_Text(p, 100, s)); BOTH("buf", DDX_Text(p, 100, w, 10)); s = L""; BOTH("empty", DDX_Text(p, 100, s)); 
    s = L"x"; BOTH("rich", DDX_Text(p, 150, s)); BOTH("combo text", DDX_Text(p, 130, s)); BOTH("list text", DDX_Text(p, 131, s)); BOTH("btn text", DDX_Text(p, 102, s));
    v = 1; BOTH("check", DDX_Check(p, 102, v)); v = 1; BOTH("radio", DDX_Radio(p, 110, v)); BOTH("radio group in list", DDX_Radio(p, 111, v)); BOTH("radio on edit", DDX_Radio(p, 100, v)); BOTH("check on radio", DDX_Check(p, 110, v)); v = 1; BOTH("check on edit", DDX_Check(p, 101, v));
    for (int id : {120, 121}) for (auto* i : {L"beta", L"zz"}) { s = i; BOTH("LBS", DDX_LBString(p, id, s)); s = i; BOTH("LBSE", DDX_LBStringExact(p, id, s)); v = 1; BOTH("LBI", DDX_LBIndex(p, id, v)); }
    for (int id : {130, 131, 132}) for (auto* i : {L"beta", L"zz", L"be"}) { s = i; BOTH("CBS", DDX_CBString(p, id, s)); s = i; BOTH("CBSE", DDX_CBStringExact(p, id, s)); v = 1; BOTH("CBI", DDX_CBIndex(p, id, v)); }
    v = 5; BOTH("scroll", DDX_Scroll(p, 140, v)); BOTH("slider", DDX_Slider(p, 141, v)); DWORD ip = 0x1020304; BOTH("ip", DDX_IPAddress(p, 142, ip));
    BOTH("ddv slider", DDX_Slider(p, 141, v); DDV_MinMaxSlider(p, v, 3, 100000)); BOTH("ddv slider none", DDV_MinMaxSlider(p, v, 3, 100000)); BOTH("ddv slider edit", p->PrepareCtrl(100); DDV_MinMaxSlider(p, v, 3, 9));
    BOTH("max edit", DDX_Text(p, 100, s); DDV_MaxChars(p, s, 20)); BOTH("max combo", DDX_CBString(p, 130, s); DDV_MaxChars(p, s, 20)); BOTH("max combolist", DDX_CBString(p, 131, s); DDV_MaxChars(p, s, 20)); BOTH("max simple", DDX_CBString(p, 132, s); DDV_MaxChars(p, s, 20)); BOTH("max rich", DDX_Text(p, 150, s); DDV_MaxChars(p, s, 20)); BOTH("max long value", DDX_Text(p, 100, s); DDV_MaxChars(p, L"abcdefghijklmnopqrstuvwxyz", 20)); BOTH("max combo text", DDX_Text(p, 130, s); DDV_MaxChars(p, s, 20));
    CTime c(2020, 5, 6, 7, 8, 9), c0(-1), cbig(253402300800LL); COleDateTime o(2021, 5, 6, 7, 8, 9), on, oi; on.SetStatus(COleDateTime::null); oi.SetStatus(COleDateTime::invalid); SYSTEMTIME st = {2022, 5, 0, 6, 7, 8, 9, 10}; FILETIME ft, fz{}, fb{~0u, ~0u}; SystemTimeToFileTime(&st, &ft);
    auto st2 = [&](int id) { SYSTEMTIME x{}; LRESULT r = SendDlgItemMessage(dlg, id, id == 143 ? DTM_GETSYSTEMTIME : MCM_GETCURSEL, 0, (LPARAM)&x); printf("   ctl %d %d-%d-%d %d:%d:%d.%d", (int)r, x.wYear, x.wMonth, x.wDay, x.wHour, x.wMinute, x.wSecond, x.wMilliseconds); };
    for (int id : {143, 144}) {
#define DT(P) (id == 143 ? DDX_DateTimeCtrl(p, id, P) : DDX_MonthCalCtrl(p, id, P))
        for (auto a : {c, c0, cbig, CTime(0)}) { BOTH("ctime", DT(a)); st2(id); printf(" -> %lld\n", a.GetTime() == a.GetTime() ? (a.GetTime() / 86400) : 0); }
        for (auto a : {o, on, oi, COleDateTime(1000.5), COleDateTime(-5.25)}) { BOTH("ole", DT(a)); st2(id); printf(" -> %d %.5f\n", a.GetStatus(), a.GetStatus() ? 0 : (double)a.m_dt); }
        for (auto a : {ft, fz, fb}) { BOTH("ft", DT(a)); st2(id); SYSTEMTIME x{}; FileTimeToSystemTime(&a, &x); printf(" -> %d-%d-%d %d:%d:%d.%d\n", x.wYear, x.wMonth, x.wDay, x.wHour, x.wMinute, x.wSecond, x.wMilliseconds); }
    }
    SendDlgItemMessage(dlg, 143, DTM_SETSYSTEMTIME, GDT_NONE, 0); CTime a = c; BOTH("none", if (p->m_bSaveAndValidate) DDX_DateTimeCtrl(p, 143, a)); printf(" %lld\n", a.GetTime()); COleDateTime b = o; BOTH("none", if (p->m_bSaveAndValidate) DDX_DateTimeCtrl(p, 143, b)); printf(" %d %g\n", b.GetStatus(), (double)b.m_dt); FILETIME q = ft; BOTH("none", if (p->m_bSaveAndValidate) DDX_DateTimeCtrl(p, 143, q)); printf(" %d %d\n", q.dwLowDateTime == ft.dwLowDateTime, q.dwHighDateTime == 0);
    { CEdit e; BOTH("ctl", DDX_Control(p, 100, e)); printf(" %d\n", e.m_hWnd != 0); BOTH("ctl again", DDX_Control(p, 100, e)); CEdit e2; BOTH("ctl second", DDX_Control(p, 100, e2)); e.UnsubclassWindow(); }
    Stop();
}
