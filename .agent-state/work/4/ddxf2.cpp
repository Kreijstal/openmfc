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
    auto run = [&](const char* w, int prec, int type, const wchar_t* old, int alloc, const wchar_t* now) {
        for (int k = 0; k < 5; ++k) { rs->columns[0].m_nPrecision = prec; rs->columns[0].m_nSQLType = type; rs->SetFieldNull(&rs->s, FALSE); rs->s = CString(); if (alloc) { rs->s.GetBuffer(alloc); rs->s.ReleaseBuffer(0); } rs->s = old; SetDlgItemText(dlg, 100, now); SendDlgItemMessage(dlg, 120, LB_RESETCONTENT, 0, 0); SendDlgItemMessage(dlg, 120, LB_ADDSTRING, 0, (LPARAM)now); SendDlgItemMessage(dlg, 120, LB_SETCURSEL, 0, 0); SetDlgItemText(dlg, 130, now);
            printf("%s ", w); ex(hs[k].n, 1, [&](CDataExchange* p) { hs[k].g(p, hs[k].id, rs->s, rs); }); } };
    run("base", 10, SQL_VARCHAR, L"beta", 0, L"alpha"); run("prec5", 5, SQL_VARCHAR, L"beta", 0, L"alpha"); run("prec5 6", 5, SQL_VARCHAR, L"beta", 0, L"alphas"); run("long old", 10, SQL_VARCHAR, L"betabetabeta", 0, L"alpha"); run("alloc", 10, SQL_VARCHAR, L"beta", 50, L"alpha"); run("wvar", 10, SQL_WVARCHAR, L"beta", 0, L"alpha"); run("int", 10, SQL_INTEGER, L"beta", 0, L"alpha"); run("empty old", 10, SQL_VARCHAR, L"", 0, L"alpha"); run("prec0", 0, SQL_VARCHAR, L"beta", 0, L"alpha"); run("prec 4", 4, SQL_VARCHAR, L"betabetabeta", 0, L"alpha");
    for (int st : {0, 1}) for (int from : {0, 1}) { rs->SetFieldNull(&rs->n, from); rs->n = 1; SendDlgItemMessage(dlg, 102, BM_SETCHECK, st, 0); ex("Check save", 1, [&](CDataExchange* p) { DDX_FieldCheck(p, 102, rs->n, rs); }); }
    for (int prec : {5, 20}) for (int k = 0; k < 5; ++k) { rs->columns[0].m_nPrecision = prec; rs->s = L"abcdefgh"; SendDlgItemMessage(dlg, 100, EM_LIMITTEXT, 100, 0); SetDlgItemText(dlg, 130, L"q"); ex(hs[k].n, 0, [&](CDataExchange* p) { hs[k].g(p, hs[k].id, rs->s, rs); }); state(hs[k].id); printf("   limit %d\n", (int)SendDlgItemMessage(dlg, 100, EM_GETLIMITTEXT, 0, 0)); }
    wchar_t w[10] = L"old"; for (int mapped : {0, 1}) { if (mapped) rs->m_mapFieldIndex.SetAt(w, (void*)1);
        for (auto* tx : {L"", L"abc", L"0123456789012"}) { wcscpy(w, L"old"); SetDlgItemText(dlg, 100, tx); ex("buf", 1, [&](CDataExchange* p) { DDX_FieldText(p, 100, w, 10, rs); }); printf("  '%ls'\n", w); }
        for (int m = 0; m < 8; ++m) { rs->m_hstmt = (HSTMT)0x51; rs->SetFieldNull(&rs->s, m & 1); rs->s = L"val"; wcscpy(w, L"old"); rs->m_bDeleted = m & 2; if (m & 4) rs->m_hstmt = nullptr; SetDlgItemText(dlg, 100, L"x"); ex("buf", 0, [&](CDataExchange* p) { DDX_FieldText(p, 100, w, 10, rs); }); state(100); SetDlgItemText(dlg, 100, L"x"); ex("str", 0, [&](CDataExchange* p) { DDX_FieldText(p, 100, rs->s, rs); }); state(100); }
        rs->m_hstmt = (HSTMT)0x51; rs->m_bDeleted = 0; }
    rs->s = CString(L"abcdefghijklm"); const wchar_t* at = rs->s; SetDlgItemText(dlg, 100, L"x"); ex("ptr", 1, [&](CDataExchange* p) { DDX_FieldText(p, 100, rs->s, rs); }); printf("same buffer %d\n", at == (LPCWSTR)rs->s);
    Stop();
}
