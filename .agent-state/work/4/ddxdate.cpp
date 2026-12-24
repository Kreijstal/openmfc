#include "dlg.h"
App theApp; struct D : CDialog {} dlg;
int main() {
    Start(); INITCOMMONCONTROLSEX ic{sizeof ic, 0xffff}; InitCommonControlsEx(&ic);
    Tpl t(WS_POPUP | WS_VISIBLE | DS_SETFONT, 0, 0, 300, 250, L"T", L"MS Shell Dlg", 8);
    t.item(L"SysDateTimePick32", L"", DTS_SHOWNONE, 143, 5, 160, 90, 12).item(L"SysMonthCal32", L"", 0, 144, 120, 120, 120, 110).item(L"EDIT", L"", 0, 145, 5, 5, 20, 12); printf("create %d\n", dlg.CreateIndirect(t.get()));
    SYSTEMTIME list[] = {{2020, 2, 0, 29, 1, 2, 3, 4}, {1950, 1, 0, 1, 1, 0, 0, 0}, {1970, 1, 0, 1, 0, 0, 0, 0}, {1969, 12, 0, 31, 23, 59, 59, 999}, {3001, 1, 0, 1, 0, 0, 0, 0}, {5000, 1, 0, 1, 0, 0, 0, 0}, {1850, 6, 0, 7, 18, 0, 0, 0}, {0}};
    for (int id : {143, 144, 145}) for (auto& st : list) {
        LRESULT ok = id == 145 ? 0 : SendDlgItemMessage(dlg, id, id == 143 ? DTM_SETSYSTEMTIME : MCM_SETCURSEL, id == 144 ? 0 : st.wYear ? GDT_VALID : GDT_NONE, (LPARAM)&st);
        printf("%d %d/%d (%d):", id, st.wYear, st.wMonth, (int)ok); CDataExchange x(&dlg, TRUE);
        auto g = [&](const char* n, std::function<void()> f) { printf(" %s", n); Guard(n, [&] { try { f(); } catch (CException* e) { printf(" %s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }); };
        CTime a(77); COleDateTime b(7.25); FILETIME c{5, 6};
        g("ct", [&] { id == 144 ? DDX_MonthCalCtrl(&x, id, a) : DDX_DateTimeCtrl(&x, id, a); }); printf(" %lld", a.GetTime());
        g("ole", [&] { id == 144 ? DDX_MonthCalCtrl(&x, id, b) : DDX_DateTimeCtrl(&x, id, b); }); printf(" %d %.6f", b.GetStatus(), (double)b.m_dt);
        g("ft", [&] { id == 144 ? DDX_MonthCalCtrl(&x, id, c) : DDX_DateTimeCtrl(&x, id, c); }); printf(" %lx %lx\n", c.dwHighDateTime, c.dwLowDateTime);
    }
    Stop();
}
