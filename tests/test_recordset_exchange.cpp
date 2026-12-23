// Record field exchange, bulk exchange and field values of CRecordset, as far as they
// need no driver. Runs against either library.
#include <afxwin.h>
#include <afxdisp.h>
#include <afxdb.h>

#include <cstdio>
#include <cstring>
#include <cwchar>
#include <functional>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

CWinApp app;

class Records : public CRecordset {
public:
    Records() : CRecordset(nullptr) {
        // Never used by the operations below, but an exchange requires a statement.
        m_hstmt = reinterpret_cast<HSTMT>(0x51);
        m_pDatabase = &database;
        m_nFields = m_nParams = 2;
        m_rgODBCFieldInfos = columns;
        m_nResultCols = 2;
        columns[0].m_strName = L"First";
        columns[1].m_strName = L"Second";
        columns[0].m_nSQLType = columns[1].m_nSQLType = SQL_VARCHAR;
        columns[0].m_nPrecision = columns[1].m_nPrecision = 10;
        AllocStatusArrays();
    }
    ~Records() override {
        m_hstmt = nullptr;
        m_pDatabase = nullptr;
        m_rgODBCFieldInfos = nullptr;
    }
    void DoFieldExchange(CFieldExchange* fx) override {
        if (exchange) exchange(fx);
    }
    using CRecordset::m_bAppendable;
    using CRecordset::m_bDeleted;
    using CRecordset::m_bEOF;
    using CRecordset::m_bUpdatable;
    using CRecordset::m_dwRowsetSize;
    using CRecordset::m_nEditMode;
    using CRecordset::m_pbFieldFlags;
    using CRecordset::m_strTableName;
    using CRecordset::m_strUpdateSQL;
    using CRecordset::BuildUpdateSQL;
    using CRecordset::UpdateInsertDelete;

    std::function<void(CFieldExchange*)> exchange;
    CDatabase database;
    CODBCFieldInfo columns[2];
};

const BYTE dirty = 1, null = 2;

// Runs an operation on the first column.
void Run(Records& records, UINT operation, const std::function<void(CFieldExchange*)>& call, CString* sql = nullptr) {
    CFieldExchange fx(operation, &records);
    fx.SetFieldType(CFieldExchange::outputColumn);
    fx.m_pstr = sql;
    fx.m_lpszSeparator = L",";
    call(&fx);
}

template <class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

template <class Call> int DatabaseError(Call call) {
    try {
        call();
    } catch (CDBException* error) {
        const int code = error->m_nRetCode;
        error->Delete();
        return code;
    }
    return 0;
}

void TestExchangeObject() {
    Records records;
    int field;
    CFieldExchange fx(CFieldExchange::Name, &records, &field);
    CHECK(fx.m_nOperation == CFieldExchange::Name && fx.m_prs == &records && fx.m_pvField == &field);
    CHECK(fx.m_nFieldType == UINT(CFieldExchange::noFieldType) && !fx.m_pstr && !fx.m_lpszSeparator && !fx.m_bField);
    CHECK(!fx.m_nFields && !fx.m_nParams && !fx.m_nParamFields && !fx.m_nFieldFound && !fx.m_hstmt);
    CHECK(fx.m_lDefaultLBFetchSize == 0x10000 && fx.m_lDefaultLBReallocSize == 0x10000);
    CHECK(Throws<CInvalidArgException>([] { CFieldExchange none(CFieldExchange::Name, nullptr); }));

    UINT index = 0;
    fx.SetFieldType(CFieldExchange::outputColumn);
    CHECK(fx.IsFieldType(&index) && index == 1 && fx.IsFieldType(&index) && index == 2);
    fx.SetFieldType(CFieldExchange::param);
    CHECK(!fx.IsFieldType(&index) && index == 1 && fx.m_nFields == 2 && fx.m_nParams == 1);
    CHECK(Throws<CInvalidArgException>([&] { fx.IsFieldType(nullptr); }));

    CFieldExchange bind(CFieldExchange::BindParam, &records);
    CHECK(bind.IsFieldType(&index));
    bind.SetFieldType(CFieldExchange::outputColumn);
    CHECK(!bind.IsFieldType(&index));
    CFieldExchange fixup(CFieldExchange::Fixup, &records);
    for (UINT type : {UINT(CFieldExchange::inputParam), UINT(CFieldExchange::outputParam), UINT(CFieldExchange::inoutParam)}) {
        fixup.SetFieldType(type);
        CHECK(fixup.IsFieldType(&index) == (type != CFieldExchange::inputParam));
    }
}

template <class String, class Char> void TestText(const Char* abc, const Char* spaces) {
    Records records;
    String value(abc);
    BYTE& flags = records.m_pbFieldFlags[0];
    LONG_PTR& length = records.m_rgFieldInfos[0].m_nLength;
    auto run = [&](UINT operation, CString* sql = nullptr) {
        Run(records, operation, [&](CFieldExchange* fx) { RFX_Text(fx, L"[First]", value, 20); }, sql);
    };

    run(CFieldExchange::AllocCache);
    run(CFieldExchange::StoreField);
    run(CFieldExchange::MarkForUpdate);
    CHECK(flags == 0);
    value = spaces;
    run(CFieldExchange::MarkForUpdate);
    CHECK(flags == dirty);
    run(CFieldExchange::LoadField);
    CHECK(value == abc && length == LONG_PTR(3 * sizeof(Char)));
    value.Empty();
    flags = 0;
    run(CFieldExchange::MarkForUpdate);
    CHECK(flags == (dirty | null));

    flags = null;
    run(CFieldExchange::MarkForAddNew);
    CHECK(flags == null);
    value = abc;
    run(CFieldExchange::MarkForAddNew);
    CHECK(flags == dirty);

    CString sql;
    run(CFieldExchange::Name, &sql);
    CHECK(sql == L"[First],");
    records.m_dwOptions = CRecordset::optimizeBulkAdd;
    run(CFieldExchange::Value, &sql);
    CHECK(sql == L"[First]," && length == LONG_PTR(3 * sizeof(Char)));

    value = spaces;
    records.database.m_bStripTrailingSpaces = TRUE;
    length = 0;
    run(CFieldExchange::Fixup);
    CHECK(value.GetLength() == 3 && length == LONG_PTR(3 * sizeof(Char)));
    flags = 0;
    length = SQL_NULL_DATA;
    run(CFieldExchange::Fixup);
    CHECK(value.IsEmpty() && flags == null);

    value = abc;
    records.exchange = [&](CFieldExchange* fx) {
        fx->SetFieldType(CFieldExchange::outputColumn);
        RFX_Text(fx, L"[First]", value, 20);
    };
    records.SetFieldNull(&records);
    CHECK(value == abc);
    records.SetFieldNull(&value, FALSE);
    CHECK(value == abc && flags == 0 && length == SQL_NTS);
    records.SetFieldNull(&value);
    CHECK(value.IsEmpty() && flags == null && length == SQL_NULL_DATA);

    CHECK(Throws<CInvalidArgException>([&] { RFX_Text(static_cast<CFieldExchange*>(nullptr), L"x", value); }));
    CHECK(Throws<CInvalidArgException>([&] {
        Run(records, CFieldExchange::Name, [&](CFieldExchange* fx) { RFX_Text(fx, nullptr, value); });
    }));
}

void TestTextArray() {
    Records records;
    wchar_t value[21] = L"abc";
    BYTE& flags = records.m_pbFieldFlags[0];
    LONG_PTR& length = records.m_rgFieldInfos[0].m_nLength;
    auto run = [&](UINT operation) {
        Run(records, operation, [&](CFieldExchange* fx) { RFX_Text(fx, L"First", value, 20); });
    };
    run(CFieldExchange::AllocCache);
    run(CFieldExchange::StoreField);
    run(CFieldExchange::MarkForUpdate);
    CHECK(flags == 0);
    std::wcscpy(value, L"xyz  ");
    run(CFieldExchange::MarkForUpdate);
    CHECK(flags == dirty);
    void* saved = nullptr;
    // Unlike a CString, an array keeps its text.
    run(CFieldExchange::LoadField);
    CHECK(length == 6 && !std::wcscmp(value, L"xyz  "));
    // Without a saved copy the length is zero.
    std::swap(records.m_rgFieldInfos[0].m_pvDataCache, saved);
    run(CFieldExchange::LoadField);
    CHECK(length == 0 && !std::wcscmp(value, L"xyz  "));
    std::swap(records.m_rgFieldInfos[0].m_pvDataCache, saved);
    run(CFieldExchange::Fixup);
    CHECK(length == 10);
    records.database.m_bStripTrailingSpaces = TRUE;
    run(CFieldExchange::Fixup);
    CHECK(length == 6 && !std::wcscmp(value, L"xyz"));
    length = SQL_NULL_DATA;
    flags = 0;
    run(CFieldExchange::Fixup);
    CHECK(!*value && flags == null);
    CHECK(Throws<CInvalidArgException>([&] {
        Run(records, CFieldExchange::Name, [&](CFieldExchange* fx) { RFX_Text(fx, L"First", static_cast<wchar_t*>(nullptr), 5); });
    }));
}

void TestDates() {
    Records records;
    BYTE& flags = records.m_pbFieldFlags[0];
    COleDateTime date(2020, 2, 3, 4, 5, 6);
    auto run = [&](UINT operation) {
        Run(records, operation, [&](CFieldExchange* fx) { RFX_Date(fx, L"First", date); });
    };
    run(CFieldExchange::MarkForAddNew);
    CHECK(flags == dirty);
    flags = 0;
    records.m_rgFieldInfos[0].m_nLength = SQL_NULL_DATA;
    run(CFieldExchange::Fixup);
    CHECK(flags == null && date.GetStatus() == COleDateTime::null);
    run(CFieldExchange::MarkForAddNew);
    CHECK(flags == null);

    CTime time(1583000000);
    Run(records, CFieldExchange::MarkForAddNew, [&](CFieldExchange* fx) { RFX_Date(fx, L"First", time); });
    CHECK(flags == dirty);
    Run(records, CFieldExchange::Fixup, [&](CFieldExchange* fx) { RFX_Date(fx, L"First", time); });
    CHECK(flags == (dirty | null) && time.GetTime() == 0);
}

void TestBulk() {
    Records records;
    records.m_dwRowsetSize = 5;
    LPWSTR texts = nullptr;
    TIMESTAMP_STRUCT* dates = nullptr;
    LONG_PTR *textLengths = nullptr, *dateLengths = nullptr;
    auto both = [&](CFieldExchange* fx) {
        RFX_Text_Bulk(fx, L"First", &texts, &textLengths, 10);
        RFX_Date_Bulk(fx, L"Second", &dates, &dateLengths);
    };
    Run(records, CFieldExchange::AllocMultiRowBuffer, both);
    CHECK(texts && textLengths && dates && dateLengths);
    std::memset(texts, 1, 5 * 10 * sizeof(wchar_t));
    std::memset(textLengths, 1, 5 * sizeof(LONG_PTR));
    std::memset(dates, 1, 5 * sizeof(TIMESTAMP_STRUCT));
    std::memset(dateLengths, 1, 5 * sizeof(LONG_PTR));
    CString names;
    Run(records, CFieldExchange::Name, both, &names);
    CHECK(names == L"First,Second,");
    Run(records, CFieldExchange::DeleteMultiRowBuffer, both);
    CHECK(!texts && !textLengths && !dates && !dateLengths);
    CHECK(Throws<CMemoryException>([&] {
        Run(records, CFieldExchange::AllocMultiRowBuffer, [&](CFieldExchange* fx) { RFX_Text_Bulk(fx, L"First", &texts, &textLengths, -1); });
    }));
    CHECK(Throws<CInvalidArgException>([&] {
        Run(records, CFieldExchange::Name, [&](CFieldExchange* fx) { RFX_Int_Bulk(fx, L"First", nullptr, &textLengths); });
    }));
}

void TestUpdates() {
    Records records;
    CString first(L"abc");
    int second = 5;
    records.exchange = [&](CFieldExchange* fx) {
        fx->SetFieldType(CFieldExchange::outputColumn);
        RFX_Text(fx, L"[First]", first, 20);
        RFX_Int(fx, L"[Second]", second);
    };
    records.AllocDataCache();
    records.database.m_chIDQuoteChar = L'"';
    CHECK(DatabaseError([&] { records.AddNew(); }) == AFX_SQL_ERROR_RECORDSET_READONLY);
    CHECK(DatabaseError([&] { records.UpdateInsertDelete(); }) == AFX_SQL_ERROR_RECORDSET_READONLY);
    records.m_bUpdatable = TRUE;
    records.m_bEOF = TRUE;
    CHECK(DatabaseError([&] { records.UpdateInsertDelete(); }) == AFX_SQL_ERROR_NO_CURRENT_RECORD);

    records.m_bAppendable = TRUE;
    records.AddNew();
    CHECK(records.m_nEditMode == 2 && first.IsEmpty());
    CHECK(records.m_pbFieldFlags[0] == null && records.m_pbFieldFlags[1] == null);
    CHECK(!records.UpdateInsertDelete());  // nothing changed
    records.CancelUpdate();
    CHECK(first == L"abc" && second == 5);

    records.m_strTableName = L"[Table]";
    records.m_dwOptions = CRecordset::optimizeBulkAdd;
    records.m_nEditMode = 2;
    records.m_pbFieldFlags[0] = records.m_pbFieldFlags[1] = dirty;
    records.BuildUpdateSQL();
    CHECK(records.m_strUpdateSQL.Left(43) == L"INSERT INTO \"Table\" (\"First\",\"Second\") VALU");
    records.m_nEditMode = 0;
}

void TestValues() {
    Records records;
    CHECK(records.GetFieldIndexByName(L"Second") == 1);
    CHECK(DatabaseError([&] { records.GetFieldIndexByName(L"second"); }) == AFX_SQL_ERROR_FIELD_NOT_FOUND);
    CODBCFieldInfo info;
    records.GetODBCFieldInfo(short(1), info);
    CHECK(info.m_strName == L"Second" && info.m_nSQLType == SQL_VARCHAR && info.m_nPrecision == 10);
    CDBVariant value;
    CHECK(DatabaseError([&] { records.GetFieldValue(short(2), value); }) == AFX_SQL_ERROR_FIELD_NOT_FOUND);
    CHECK(DatabaseError([&] { records.GetBookmark(value); }) == AFX_SQL_ERROR_BOOKMARKS_NOT_ENABLED);

    static const short types[][2] = {{SQL_BIT, SQL_C_BIT}, {SQL_TINYINT, SQL_C_UTINYINT}, {SQL_SMALLINT, SQL_C_SSHORT},
        {SQL_INTEGER, SQL_C_SLONG}, {SQL_BIGINT, SQL_C_WCHAR}, {SQL_NUMERIC, SQL_C_WCHAR}, {SQL_REAL, SQL_C_FLOAT},
        {SQL_DOUBLE, SQL_C_DOUBLE}, {SQL_TIMESTAMP, SQL_C_TIMESTAMP}, {SQL_VARCHAR, SQL_C_CHAR},
        {SQL_WVARCHAR, SQL_C_WCHAR}, {SQL_LONGVARBINARY, SQL_C_BINARY}, {SQL_GUID, 0}};
    for (auto& type : types) CHECK(CRecordset::GetDefaultFieldType(type[0]) == type[1]);

    SQLLEN size = 0;
    {
        CDBVariant text;
        CHECK(CRecordset::GetDataBuffer(text, SQL_C_WCHAR, &size, SQL_VARCHAR, 50) == text.m_pstringW->GetString());
        CHECK(text.m_dwType == DBVT_WSTRING && size == 51 && text.m_pstringW->GetLength() == 51);
    }
    {
        CDBVariant binary;
        CHECK(CRecordset::GetDataBuffer(binary, SQL_C_BINARY, &size, SQL_BINARY, 50));
        CHECK(binary.m_dwType == DBVT_BINARY && size == 50 && binary.m_pbinary->m_dwDataLength == 50);
        ::GlobalUnlock(binary.m_pbinary->m_hData);
    }
    {
        CDBVariant number;
        CHECK(CRecordset::GetDataBuffer(number, SQL_C_DOUBLE, &size, SQL_DOUBLE, 0) == &number.m_dblVal);
        CHECK(number.m_dwType == DBVT_DOUBLE && size == 8);
        CDBVariant none;
        CHECK(!CRecordset::GetDataBuffer(none, SQL_C_GUID, &size, SQL_GUID, 0) && none.m_dwType == DBVT_NULL);
    }
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    TestExchangeObject();
    TestText<CStringW, wchar_t>(L"abc", L" de  ");
    TestText<CStringA, char>("abc", " de  ");
    TestTextArray();
    TestDates();
    TestBulk();
    TestUpdates();
    TestValues();
    std::puts("recordset exchange: passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
