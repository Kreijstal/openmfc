#include "dlg.h"
#include <afxdb.h>
App theApp;
struct D : CDialog { void DoDataExchange(CDataExchange* p) override {} } dlg;
struct Records : CRecordset {
    Records() : CRecordset(nullptr) { m_hstmt = (HSTMT)0x51; m_lOpen = 1; m_pDatabase = &database; m_nFields = m_nParams = m_nResultCols = 3; m_rgODBCFieldInfos = columns;
        for (auto& c : columns) { c.m_strName = L"F"; c.m_nSQLType = SQL_VARCHAR; c.m_nPrecision = 10; c.m_nNullability = SQL_NULLABLE; } columns[2].m_nNullability = SQL_NO_NULLS; columns[1].m_nSQLType = SQL_INTEGER; columns[2].m_nSQLType = SQL_INTEGER;
        AllocStatusArrays(); m_mapFieldIndex.SetAt(&s, (void*)1); m_mapFieldIndex.SetAt(&n, (void*)2); m_mapFieldIndex.SetAt(&nn, (void*)3); }
    void DoFieldExchange(CFieldExchange* fx) override { fx->SetFieldType(CFieldExchange::outputColumn); RFX_Text(fx, L"s", s); RFX_Long(fx, L"n", (long&)n); RFX_Long(fx, L"nn", (long&)nn); }
    using CRecordset::m_bDeleted; using CRecordset::m_hstmt; CString s = L"a"; int n = 1, nn = 1; CDatabase database; CODBCFieldInfo columns[3];
} *rs;
void ex(const char* n, BOOL save, std::function<void(CDataExchange*)> g) {
    printf("%s %d:", n, save); CDataExchange x(&dlg, save); Guard(n, [&] { try { g(&x); } catch (CException* e) { printf(" %s", e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }); printf(" last %u %d n %d nn %d s '%ls' null %d%d%d\n", x.m_idLastControl, x.m_bEditLastControl, rs->n, rs->nn, (LPCWSTR)rs->s, rs->IsFieldNull(&rs->s), rs->IsFieldNull(&rs->n), rs->IsFieldNull(&rs->nn));
}
void state(int id) { wchar_t t[40]; GetDlgItemText(dlg, id, t, 40); printf("   %d: text '%ls' chk %d%d%d cur %d/%d pos %d\n", id, t, (int)SendDlgItemMessage(dlg, 102, BM_GETCHECK, 0, 0), (int)SendDlgItemMessage(dlg, 110, BM_GETCHECK, 0, 0), (int)SendDlgItemMessage(dlg, 111, BM_GETCHECK, 0, 0), (int)SendDlgItemMessage(dlg, 120, LB_GETCURSEL, 0, 0), (int)SendDlgItemMessage(dlg, 130, CB_GETCURSEL, 0, 0), GetScrollPos(::GetDlgItem(dlg, 140), SB_CTL)); }
int main() {
    Start(); Guard("rs", [&] { rs = new Records; });
    Tpl t(WS_POPUP | WS_VISIBLE | DS_SETFONT, 0, 0, 300, 250, L"T", L"MS Shell Dlg", 8);
    t.item(L"EDIT", L"77", WS_TABSTOP | ES_AUTOHSCROLL, 100, 5, 5, 100, 12).item(L"BUTTON", L"c", WS_TABSTOP | BS_AUTO3STATE, 102, 5, 40, 50, 12).item(L"BUTTON", L"r1", WS_GROUP | BS_AUTORADIOBUTTON, 110, 5, 60, 50, 12).item(L"BUTTON", L"r2", BS_AUTORADIOBUTTON, 111, 5, 72, 50, 12)
     .item(L"LISTBOX", L"", WS_GROUP | LBS_NOTIFY, 120, 100, 40, 50, 40).item(L"COMBOBOX", L"", CBS_DROPDOWN, 130, 100, 90, 60, 60).item(L"SCROLLBAR", L"", SBS_HORZ, 140, 5, 110, 90, 10);
    printf("create %d\n", dlg.CreateIndirect(t.get())); SetScrollRange(::GetDlgItem(dlg, 140), SB_CTL, 0, 9, FALSE);
    for (auto* s : {L"alpha", L"beta", L"zz"}) { ::SendDlgItemMessage(dlg, 120, LB_ADDSTRING, 0, (LPARAM)s); ::SendDlgItemMessage(dlg, 130, CB_ADDSTRING, 0, (LPARAM)s); }
    typedef void (*G)(CDataExchange*, int, int&, CRecordset*); typedef void (*H)(CDataExchange*, int, CString&, CRecordset*);
    struct { const char* n; int id; G g; } gs[] = {{"Check", 102, DDX_FieldCheck}, {"Radio", 110, DDX_FieldRadio}, {"LBIndex", 120, DDX_FieldLBIndex}, {"CBIndex", 130, DDX_FieldCBIndex}, {"Scroll", 140, DDX_FieldScroll}, {"Text", 100, DDX_FieldText}};
    struct { const char* n; int id; H g; } hs[] = {{"LBString", 120, DDX_FieldLBString}, {"LBStringEx", 120, DDX_FieldLBStringExact}, {"CBString", 130, DDX_FieldCBString}, {"CBStringEx", 130, DDX_FieldCBStringExact}, {"TextS", 100, DDX_FieldText}};
    for (int mode : {0, 1, 2, 3, 4}) {     // normal, null, deleted, closed, no recordset
        printf("== mode %d\n", mode); auto prep = [&] { rs->m_bDeleted = FALSE; rs->m_hstmt = (HSTMT)0x51; rs->SetFieldNull(&rs->n, FALSE); rs->SetFieldNull(&rs->s, FALSE); rs->n = rs->nn = 1; rs->s = L"beta"; if (mode == 1) { rs->SetFieldNull(&rs->n); rs->SetFieldNull(&rs->s); rs->n = 1; rs->s = L"beta"; } rs->m_bDeleted = mode == 2; if (mode == 3) rs->m_hstmt = nullptr; };
        auto reset = [&] { SetDlgItemText(dlg, 100, L"5"); SendDlgItemMessage(dlg, 102, BM_SETCHECK, 2, 0); SendDlgItemMessage(dlg, 110, BM_SETCHECK, 1, 0); SendDlgItemMessage(dlg, 111, BM_SETCHECK, 0, 0); SendDlgItemMessage(dlg, 120, LB_SETCURSEL, 2, 0); SendDlgItemMessage(dlg, 130, CB_SETCURSEL, 2, 0); SetScrollPos(::GetDlgItem(dlg, 140), SB_CTL, 5, 0); };
        CRecordset* r = mode == 4 ? nullptr : rs;
        for (auto& g : gs) { prep(); reset(); ex(g.n, 0, [&](CDataExchange* p) { g.g(p, g.id, rs->n, r); }); state(g.id); prep(); reset(); ex(g.n, 1, [&](CDataExchange* p) { g.g(p, g.id, rs->n, r); }); prep(); ex(g.n, 1, [&](CDataExchange* p) { g.g(p, g.id, rs->nn, r); }); }
        for (auto& g : hs) { prep(); reset(); ex(g.n, 0, [&](CDataExchange* p) { g.g(p, g.id, rs->s, r); }); state(g.id); prep(); reset(); ex(g.n, 1, [&](CDataExchange* p) { g.g(p, g.id, rs->s, r); }); }
        for (auto* tx : {L"", L"abc"}) for (int fld : {0, 1}) { prep(); SetDlgItemText(dlg, 100, tx); ex("Text save", 1, [&](CDataExchange* p) { DDX_FieldText(p, 100, fld ? rs->nn : rs->n, r); }); }
        for (int sel : {0, -1}) { prep(); SendDlgItemMessage(dlg, 120, LB_SETCURSEL, sel, 0); SendDlgItemMessage(dlg, 130, CB_SETCURSEL, sel, 0); SendDlgItemMessage(dlg, 110, BM_SETCHECK, 0, 0); SendDlgItemMessage(dlg, 111, BM_SETCHECK, 0, 0); ex("lbs", 1, [&](CDataExchange* p) { DDX_FieldLBString(p, 120, rs->s, r); }); prep(); ex("cbs", 1, [&](CDataExchange* p) { DDX_FieldCBString(p, 130, rs->s, r); }); prep(); ex("lbi", 1, [&](CDataExchange* p) { DDX_FieldLBIndex(p, 120, rs->n, r); }); prep(); ex("cbi", 1, [&](CDataExchange* p) { DDX_FieldCBIndex(p, 130, rs->n, r); });  prep(); ex("radio", 1, [&](CDataExchange* p) { DDX_FieldRadio(p, 110, rs->n, r); }); }
        for (int sel : {0, -1}) { prep(); SendDlgItemMessage(dlg, 120, LB_SETCURSEL, sel, 0); SendDlgItemMessage(dlg, 130, CB_SETCURSEL, sel, 0); ex("lbi nn", 1, [&](CDataExchange* p) { DDX_FieldLBIndex(p, 120, rs->nn, r); }); prep(); ex("cbi nn", 1, [&](CDataExchange* p) { DDX_FieldCBIndex(p, 130, rs->nn, r); });  prep(); ex("radio nn", 1, [&](CDataExchange* p) { DDX_FieldRadio(p, 110, rs->nn, r); }); }
    }
    Stop();
}
