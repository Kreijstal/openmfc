// Dialog data exchange of dates, currency, GUIDs, decimal numbers, properties of OLE
// controls and recordset fields. Runs against either library.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdb.h>
#include <afxdisp.h>
#include <afxdtctl.h>
#include <afxole.h>
#include <afxocc.h>
#include <afxpriv.h>
#include <oledb.h>
#include <afxoledb.h>
#include <atlcomtime.h>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <limits>
#include <string>

void AFXAPI AfxTextFloatFormat(CDataExchange*, int, void*, double, int);
BOOL AFXAPI AfxFieldText(CDataExchange*, int, void*, CRecordset*);

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

UINT prompt;            // the help topic of the last message box
class App : public CWinApp {
public:
    int DoMessageBox(LPCTSTR text, UINT, UINT help) override {
        CHECK(text && *text);
        prompt = help;
        return IDOK;
    }
} app;

enum { Edit = 1, Date, Month, Other, Missing };

class Window : public CWnd {
public:
    void SetContainer(COleControlContainer* container) { m_pCtrlCont = container; }
    void Create() {
        CHECK(CreateEx(0, AfxRegisterWndClass(0), L"Exchange", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 520, 420), nullptr, 0));
        Add(L"EDIT", 0, Edit, CRect(5, 5, 200, 25));
        Add(DATETIMEPICK_CLASSW, DTS_SHOWNONE, Date, CRect(5, 30, 200, 55));
        Add(MONTHCAL_CLASSW, 0, Month, CRect(5, 60, 300, 280));
        Add(L"EDIT", 0, Other, CRect(5, 290, 200, 310));
    }
    void Add(LPCWSTR type, DWORD style, int id, const CRect& r) {
        CHECK(::CreateWindowExW(0, type, L"", WS_CHILD | WS_VISIBLE | style, r.left, r.top, r.Width(), r.Height(), m_hWnd,
                                reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr));
    }
    HWND Item(int id) { return ::GetDlgItem(m_hWnd, id); }
} window;

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

CString Text() {
    CString text;
    CWnd::FromHandle(window.Item(Edit))->GetWindowText(text);
    return text;
}

template<class Value> CString Show(Value value) {
    CDataExchange exchange(&window, FALSE);
    DDX_Text(&exchange, Edit, value);
    CHECK(exchange.m_idLastControl == Edit && exchange.m_bEditLastControl);
    return Text();
}

template<class Value> void Read(LPCWSTR text, Value& value) {
    ::SetWindowTextW(window.Item(Edit), text);
    CDataExchange exchange(&window, TRUE);
    DDX_Text(&exchange, Edit, value);
}

// The text is refused with this prompt, and the control has the focus and is selected.
template<class Value> bool Refuses(LPCWSTR text, Value& value, UINT expected) {
    prompt = 0;
    ::SetFocus(window.Item(Other));
    if (!Throws<CUserException>([&] { Read(text, value); })) return false;
    DWORD first = 1, last = 0;
    ::SendMessageW(window.Item(Edit), EM_GETSEL, reinterpret_cast<WPARAM>(&first), reinterpret_cast<LPARAM>(&last));
    return prompt == expected && ::GetFocus() == window.Item(Edit) && first == 0 && last == std::wcslen(text);
}

template<class Value> void CheckMissing(Value value) {
    CHECK(Throws<CNotSupportedException>([&] { CDataExchange exchange(&window, FALSE); DDX_Text(&exchange, Missing, value); }));
    CHECK(Throws<CNotSupportedException>([&] { CDataExchange exchange(&window, TRUE); DDX_Text(&exchange, Missing, value); }));
}

CString FormatDate(double date) {
    BSTR text = nullptr;
    CHECK(SUCCEEDED(::VarBstrFromDate(date, LANG_USER_DEFAULT, 0, &text)));
    CString result(text);
    ::SysFreeString(text);
    return result;
}

void TestDates() {
    const COleDateTime moment(2003, 1, 2, 16, 5, 6), day(2003, 1, 2, 0, 0, 0);
    COleDateTime date;
    CHECK(Show(moment) == FormatDate(moment.m_dt));
    Read(FormatDate(moment.m_dt), date);
    CHECK(date == moment && date.GetStatus() == COleDateTime::valid);
    CHECK(Refuses(L"no date", date, AFX_IDP_PARSE_DATETIME) && date.GetStatus() == COleDateTime::invalid && !date.m_dt);
    CHECK(Refuses(L"", date, AFX_IDP_PARSE_DATETIME));
    const CString invalid = Show(date);
    CHECK(!invalid.IsEmpty());
    date.SetStatus(COleDateTime::null);
    CHECK(Show(date).IsEmpty());

    DBDATE only{2003, 1, 2};
    CHECK(Show(only) == FormatDate(day.m_dt));
    CHECK(Show(DBDATE{2003, 2, 30}) == invalid && Show(DBDATE{99, 1, 1}) == invalid && Show(DBDATE{}) == invalid);
    CHECK(Refuses(L"no date", only, AFX_IDP_PARSE_DATE) && only.day == 2);
    Read(FormatDate(COleDateTime(1950, 12, 31, 23, 0, 0)), only);
    CHECK(only.year == 1950 && only.month == 12 && only.day == 31);

    DBTIME time{16, 5, 6};
    CHECK(Show(time) == FormatDate(COleDateTime(1899, 12, 30, 16, 5, 6)));
    CHECK(Show(DBTIME{24, 0, 0}) == invalid && Show(DBTIME{1, 60, 0}) == invalid);
    CHECK(Refuses(L"no time", time, AFX_IDP_PARSE_TIME) && time.hour == 16);
    Read(FormatDate(COleDateTime(1950, 12, 31, 23, 4, 5)), time);
    CHECK(time.hour == 23 && time.minute == 4 && time.second == 5);

    // File times are shown and read without conversion to the local time.
    SYSTEMTIME fields{2003, 7, 0, 2, 4, 5, 6, 0};
    FILETIME file, result{1, 2};
    CHECK(::SystemTimeToFileTime(&fields, &file));
    CHECK(Show(file) == FormatDate(COleDateTime(2003, 7, 2, 4, 5, 6)));
    Read(FormatDate(COleDateTime(2003, 7, 2, 4, 5, 6)), result);
    CHECK(::CompareFileTime(&file, &result) == 0);
    Read(FormatDate(COleDateTime(1500, 7, 2, 0, 0, 0)), result);        // no file time
    CHECK(::CompareFileTime(&file, &result) == 0);
    CHECK(Refuses(L"no date", result, AFX_IDP_PARSE_DATETIME) && ::CompareFileTime(&file, &result) == 0);
    CheckMissing(date); CheckMissing(only); CheckMissing(time); CheckMissing(file);
}

bool Is(const DB_NUMERIC& number, int precision, int scale, int sign, ULONGLONG low, ULONGLONG high = 0) {
    return number.precision == precision && number.scale == scale && number.sign == sign &&
           !std::memcmp(number.val, &low, 8) && !std::memcmp(number.val + 8, &high, 8);
}

DB_NUMERIC Numeric(int scale, int sign, ULONGLONG low, ULONGLONG high = 0) {
    DB_NUMERIC number{};
    number.precision = 38;
    number.scale = static_cast<BYTE>(scale);
    number.sign = static_cast<BYTE>(sign);
    std::memcpy(number.val, &low, 8);
    std::memcpy(number.val + 8, &high, 8);
    return number;
}

void TestNumbers() {
    ::SetThreadLocale(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT));
    CHECK(Show(Numeric(0, 1, 0)) == L"0" && Show(Numeric(3, 1, 0)) == L"0.000" && Show(Numeric(2, 0, 12345)) == L"-123.45");
    CHECK(Show(Numeric(5, 1, 12345)) == L"0.12345" && Show(Numeric(7, 0, 12345)) == L"-0.0012345");
    CHECK(Show(Numeric(0, 1, ~0ull, ~0ull)) == L"340282366920938463463374607431768211455");
    CHECK(Show(Numeric(0, 0, 0)) == L"-0" && Show(Numeric(40, 1, 100)) == L"0." + CString(L'0', 37) + L"100");
    DB_NUMERIC number{};
    Read(L" 12.50 ", number);
    CHECK(Is(number, 3, 1, 1, 125));
    Read(L"-.25", number);
    CHECK(Is(number, 2, 2, 0, 25));
    Read(L"1,234", number);
    CHECK(Is(number, 4, 0, 1, 1234));
    Read(L"1e3", number);
    CHECK(Is(number, 4, 0, 1, 1000));
    Read(L"(5)", number);
    CHECK(Is(number, 1, 0, 0, 5));
    Read(L"340282366920938463463374607431768211455", number);
    CHECK(Is(number, 39, 0, 1, ~0ull, ~0ull));
    Read(L"12e36", number);
    CHECK(number.precision == 38);
    for (auto text : {L"", L"abc", L"12abc", L"1.2.3", L"-", L".", L"0x10", L"12e37", L"1e-39"}) {
        const DB_NUMERIC before = number;
        CHECK(Refuses(text, number, 0));          // the only type without a message
        CHECK(!std::memcmp(&before, &number, sizeof(number)));
    }

    DECIMAL decimal{};
    decimal.scale = 2;
    decimal.sign = DECIMAL_NEG;
    decimal.Lo64 = 12345;
    CHECK(Show(decimal) == L"-123.45");
    Read(L"1,234.5", decimal);
    CHECK(decimal.scale == 1 && !decimal.sign && decimal.Lo64 == 12345 && !decimal.Hi32);
    CHECK(Refuses(L"79228162514264337593543950336", decimal, AFX_IDP_PARSE_REAL) && decimal.Lo64 == 12345);
    CHECK(Refuses(L"", decimal, AFX_IDP_PARSE_REAL));

    COleCurrency amount(1234, 5600);
    BSTR text = nullptr;
    CHECK(SUCCEEDED(::VarBstrFromCy(amount.m_cur, LANG_USER_DEFAULT, 0, &text)));
    CHECK(Show(amount) == text);
    amount.SetCurrency(0, 0);
    Read(text, amount);
    ::SysFreeString(text);
    CHECK(amount == COleCurrency(1234, 5600));
    CHECK(Refuses(L"abc", amount, AFX_IDP_PARSE_CURRENCY) && amount.GetStatus() == COleCurrency::invalid && !amount.m_cur.int64);
    CHECK(!Show(amount).IsEmpty());
    amount.SetStatus(COleCurrency::null);
    CHECK(Show(amount).IsEmpty());
    CHECK(Refuses(L"99999999999999999999", amount, AFX_IDP_PARSE_CURRENCY));

    GUID id{0x1234567, 0x89ab, 0xcdef, {1, 2, 3, 4, 5, 6, 7, 255}}, read{};
    CHECK(Show(id) == L"{01234567-89AB-CDEF-0102-0304050607FF}");
    Read(L"{01234567-89ab-cdef-0102-0304050607ff}", read);
    CHECK(read == id);
    CHECK(Refuses(L"01234567", read, AFX_IDP_PARSE_GUID));
    CheckMissing(number); CheckMissing(decimal); CheckMissing(amount); CheckMissing(id);
}

void TestFloats() {
    BYTE raw[8];
    auto read = [&](LPCWSTR text, int digits) {
        ::SetWindowTextW(window.Item(Edit), text);
        CDataExchange exchange(&window, TRUE);
        std::memset(raw, 0x11, sizeof(raw));
        AfxTextFloatFormat(&exchange, Edit, raw, 0, digits);
    };
    auto show = [&](double value, int digits) {
        CDataExchange exchange(&window, FALSE);
        AfxTextFloatFormat(&exchange, Edit, nullptr, value, digits);
        return Text();
    };
    float single;
    double number;
    read(L" 1.5x", FLT_DIG);             // what follows the number does not matter
    std::memcpy(&single, raw, sizeof(single));
    CHECK(single == 1.5f && raw[4] == 0x11);
    read(L"-1e100", DBL_DIG);
    std::memcpy(&number, raw, sizeof(number));
    CHECK(number == -1e100);
    read((std::wstring(398, L' ') + L"5").c_str(), DBL_DIG);
    std::memcpy(&number, raw, sizeof(number));
    CHECK(number == 5);
    for (auto text : {std::wstring(), std::wstring(L"abc"), std::wstring(399, L' ') + L"5"}) {
        prompt = 0;
        CHECK(Throws<CUserException>([&] { read(text.c_str(), FLT_DIG); }) && prompt == AFX_IDP_PARSE_REAL);
    }
    CHECK(show(1.5, FLT_DIG) == L"1.5" && show(1234567, FLT_DIG) == L"1.23457e+06" && show(1234567, 7) == L"1234567");
    CHECK(show(0.1, DBL_DIG) == L"0.1" && show(-0.00001, DBL_DIG) == L"-1e-05");
}

void TestFailures() {
    for (int save = 0; save < 2; ++save) {
        CDataExchange exchange(&window, save);
        exchange.PrepareCtrl(Date);
        ::SetFocus(window.Item(Other));
        prompt = 0;
        CHECK(Throws<CUserException>([&] { AfxFailMaxChars(&exchange, 5); }) && prompt == AFX_IDP_PARSE_STRING_SIZE);
        CHECK(::GetFocus() == window.Item(save ? Date : Other));
        prompt = 0;
        CHECK(Throws<CInvalidArgException>([&] { AfxFailRadio(&exchange); }) && !prompt);
    }
}

void SetControls(WORD year, WORD month, WORD day, WORD hour, WORD minute, WORD second) {
    SYSTEMTIME time{year, month, 0, day, hour, minute, second, 0};
    CHECK(DateTime_SetSystemtime(window.Item(Date), GDT_VALID, &time) && MonthCal_SetCurSel(window.Item(Month), &time));
}

void TestDateControls() {
    CDataExchange load(&window, FALSE), save(&window, TRUE);
    DBDATE date{2003, 1, 2}, none{};
    DBTIME time{14, 5, 6};
    SYSTEMTIME fields{}, now{};
    DDX_DateTimeCtrl(&load, Date, date);
    CHECK(DateTime_GetSystemtime(window.Item(Date), &fields) == GDT_VALID);
    CHECK(fields.wYear == 2003 && fields.wMonth == 1 && fields.wDay == 2 && !fields.wHour);
    DDX_MonthCalCtrl(&load, Month, date);
    CHECK(MonthCal_GetCurSel(window.Item(Month), &fields) && fields.wYear == 2003 && fields.wDay == 2);
    CHECK(load.m_idLastControl == Month && !load.m_bEditLastControl);
    DDX_DateTimeCtrl(&load, Date, time);
    ::GetLocalTime(&now);
    CHECK(DateTime_GetSystemtime(window.Item(Date), &fields) == GDT_VALID);
    CHECK(fields.wHour == 14 && fields.wMinute == 5 && fields.wSecond == 6 && fields.wYear == now.wYear);
    DDX_DateTimeCtrl(&load, Date, none);      // no date, which the control refuses
    CHECK(DateTime_GetSystemtime(window.Item(Date), &fields) == GDT_VALID && fields.wHour == 14);

    SetControls(2010, 5, 6, 17, 8, 9);
    DDX_DateTimeCtrl(&save, Date, date);
    CHECK(date.year == 2010 && date.month == 5 && date.day == 6);
    DDX_DateTimeCtrl(&save, Date, time);
    CHECK(time.hour == 17 && time.minute == 8 && time.second == 9);
    date = {};
    DDX_MonthCalCtrl(&save, Month, date);
    CHECK(date.year == 2010 && date.month == 5 && date.day == 6);

    CString text = FormatDate(COleDateTime(2004, 2, 29, 3, 4, 5));
    DDX_DateTimeCtrl(&load, Date, text);
    CHECK(!load.m_bEditLastControl);
    CHECK(DateTime_GetSystemtime(window.Item(Date), &fields) == GDT_VALID && fields.wDay == 29 && fields.wSecond == 5);
    DateTime_SetFormat(window.Item(Date), L"yyyy'-'MM'-'dd");
    DDX_DateTimeCtrl(&save, Date, text);      // what the control shows
    CHECK(text == L"2004-02-29" && save.m_bEditLastControl);
    text = L"no date";
    DDX_DateTimeCtrl(&load, Date, text);
    CHECK(DateTime_GetSystemtime(window.Item(Date), &fields) == GDT_NONE);
    CHECK(Throws<CNotSupportedException>([&] { DDX_DateTimeCtrl(&load, Missing, text); }));
    CHECK(Throws<CNotSupportedException>([&] { DDX_DateTimeCtrl(&load, Missing, date); }));
    CHECK(Throws<CNotSupportedException>([&] { DDX_MonthCalCtrl(&load, Missing, date); }));
}

// The limits that the date picker and the calendar have after a validation.
template<class Value>
DWORD Limits(BOOL save, Value value, const Value* minimum, const Value* maximum, SYSTEMTIME* limits) {
    DateTime_SetRange(window.Item(Date), 0, nullptr);
    MonthCal_SetRange(window.Item(Month), 0, nullptr);
    CDataExchange exchange(&window, save);
    exchange.m_idLastControl = Date;
    DDV_MinMaxDateTime(&exchange, value, minimum, maximum);
    exchange.m_idLastControl = Month;
    DDV_MinMaxMonth(&exchange, value, minimum, maximum);
    const DWORD flags = DateTime_GetRange(window.Item(Date), limits);
    SYSTEMTIME month[2]{};
    CHECK(MonthCal_GetRange(window.Item(Month), month) == flags);
    return flags;
}

template<class Value>
void TestLimits(const Value& before, const Value& first, const Value& inside, const Value& last, const Value& after) {
    SYSTEMTIME limits[2]{};
    CHECK(Limits(FALSE, inside, &first, &last, limits) == (GDTR_MIN | GDTR_MAX));
    CHECK(limits[0].wYear == 2005 && limits[0].wMonth == 1 && limits[1].wYear == 2006 && limits[1].wMonth == 7);
    CHECK(Limits(FALSE, first, &first, &last, limits) == (GDTR_MIN | GDTR_MAX));
    CHECK(Limits(FALSE, last, &first, &last, limits) == (GDTR_MIN | GDTR_MAX));
    CHECK(Limits<Value>(FALSE, inside, &first, nullptr, limits) == GDTR_MIN);
    CHECK(Limits<Value>(FALSE, inside, nullptr, &last, limits) == GDTR_MAX);
    CHECK(Limits<Value>(FALSE, inside, nullptr, nullptr, limits) == 0);
    // A value outside is only skipped while the dialog is filled, and never refused.
    CHECK(Limits(FALSE, before, &first, &last, limits) == 0 && Limits(FALSE, after, &first, &last, limits) == 0);
    CHECK(Limits(TRUE, before, &first, &last, limits) == (GDTR_MIN | GDTR_MAX));
    CHECK(Limits(TRUE, after, &first, &last, limits) == (GDTR_MIN | GDTR_MAX));
    CDataExchange exchange(&window, TRUE);
    Value value = inside;
    CHECK(Throws<CInvalidArgException>([&] { DDV_MinMaxDateTime(&exchange, value, &first, &last); }));
    CHECK(Throws<CInvalidArgException>([&] { DDV_MinMaxMonth(&exchange, value, &first, &last); }));
}

void TestDateLimits() {
    TestLimits(COleDateTime(2004, 1, 1, 0, 0, 0), COleDateTime(2005, 1, 1, 1, 2, 3), COleDateTime(2005, 6, 1, 0, 0, 0),
               COleDateTime(2006, 7, 1, 4, 5, 6), COleDateTime(2007, 1, 1, 0, 0, 0));
    TestLimits(CTime(2004, 1, 1, 0, 0, 0), CTime(2005, 1, 1, 1, 2, 3), CTime(2005, 6, 1, 0, 0, 0),
               CTime(2006, 7, 1, 4, 5, 6), CTime(2007, 1, 1, 0, 0, 0));
    COleDateTime day(2005, 1, 1, 0, 0, 0), invalid;
    invalid.SetStatus(COleDateTime::invalid);
    SYSTEMTIME limits[2]{};
    CHECK(Limits(FALSE, invalid, &day, &day, limits) == (GDTR_MIN | GDTR_MAX));
    CHECK(Limits(FALSE, day, &invalid, &day, limits) == GDTR_MAX && Limits(FALSE, day, &day, &invalid, limits) == GDTR_MIN);
}

class Site : public COleControlSite {
public:
    using COleControlSite::COleControlSite;
    void AFX_CDECL SetProperty(DISPID id, VARTYPE type, ...) override {
        property = id;
        kind = type;
        va_list values;
        va_start(values, type);
        if (type == VT_BSTR) text = va_arg(values, LPCWSTR);
        else if (type == VT_R4 || type == VT_R8) number = va_arg(values, double);
        else number = va_arg(values, int);
        va_end(values);
    }
    void GetProperty(DISPID id, VARTYPE type, void* value) const override {
        property = id;
        kind = type;
        if (type == VT_BSTR) *static_cast<CString*>(value) = L"property";
        else if (type == VT_R4) *static_cast<float*>(value) = 1.25f;
        else if (type == VT_R8) *static_cast<double*>(value) = 1.25;
        else if (type == VT_I2) *static_cast<short*>(value) = 7;
        else *static_cast<int*>(value) = 7;
    }
    mutable DISPID property = 0;
    mutable VARTYPE kind = VT_EMPTY;
    double number = 0;
    CString text;
};

class Container : public COleControlContainer {
public:
    using COleControlContainer::COleControlContainer;
    COleControlSite* FindItem(UINT id) const override { return id == 20 ? site : nullptr; }
    Site* site = nullptr;
};

template<class Value>
void TestProperty(Site& site, VARTYPE type, Value value, Value received, void (AFXAPI* both)(CDataExchange*, int, DISPID, Value&),
                  void (AFXAPI* readOnly)(CDataExchange*, int, DISPID, Value&)) {
    for (auto exchange : {both, readOnly}) {
        Value current = value;
        CDataExchange load(&window, FALSE), save(&window, TRUE);
        site.property = 0;
        exchange(&load, 20, 42, current);
        if (exchange == both) CHECK(site.property == 42 && site.kind == type && site.number == value && load.m_idLastControl == 20);
        else CHECK(!site.property && !load.m_idLastControl);
        site.property = 0;
        exchange(&save, 20, 43, current);
        CHECK(site.property == 43 && site.kind == type && current == received && save.m_idLastControl == 20);
        CHECK(Throws<CNotSupportedException>([&] { exchange(&save, 21, 43, current); }));
        CHECK(Throws<CNotSupportedException>([&] { exchange(&load, 21, 43, current); }) == (exchange == both));
    }
}

void TestOleControls() {
    Container container(&window);
    Site site(&container);
    container.site = &site;
    window.SetContainer(&container);
    TestProperty<BOOL>(site, VT_BOOL, TRUE, 7, DDX_OCBool, DDX_OCBoolRO);
    TestProperty<int>(site, VT_I4, -5, 7, DDX_OCInt, DDX_OCIntRO);
    TestProperty<long>(site, VT_I4, -5, 7, DDX_OCInt, DDX_OCIntRO);
    TestProperty<short>(site, VT_I2, -5, 7, DDX_OCShort, DDX_OCShortRO);
    TestProperty<OLE_COLOR>(site, VT_COLOR, 5, 7, DDX_OCColor, DDX_OCColorRO);
    TestProperty<float>(site, VT_R4, 2.5f, 1.25f, DDX_OCFloat, DDX_OCFloatRO);
    TestProperty<double>(site, VT_R8, 0.1, 1.25, DDX_OCFloat, DDX_OCFloatRO);
    CString text = L"mine";
    CDataExchange load(&window, FALSE), save(&window, TRUE);
    DDX_OCText(&load, 20, 1, text);
    CHECK(site.text == L"mine" && site.kind == VT_BSTR);
    site.text.Empty();
    DDX_OCTextRO(&load, 20, 1, text);
    CHECK(site.text.IsEmpty());
    DDX_OCTextRO(&save, 20, 1, text);
    CHECK(text == L"property");

    // A control without a window has no text to exchange.
    GUID id{};
    CHECK(Throws<CInvalidArgException>([&] { DDX_Text(&load, 20, id); }));
    DBDATE date{};
    CHECK(Throws<CInvalidArgException>([&] { DDX_DateTimeCtrl(&load, 20, date); }));
    window.SetContainer(nullptr);
    CHECK(Throws<CNotSupportedException>([&] { DDX_OCText(&load, 20, 1, text); }));
}

class Records : public CRecordset {
public:
    Records() : CRecordset(nullptr) {
        m_hstmt = reinterpret_cast<HSTMT>(0x51);      // never used, the recordset only looks open
        m_lOpen = 1;
        m_pDatabase = &database;
        m_nFields = m_nParams = m_nResultCols = 2;
        m_rgODBCFieldInfos = columns;
        for (auto& column : columns) {
            column.m_strName = L"Field";
            column.m_nSQLType = SQL_VARCHAR;
            column.m_nPrecision = 10;
            column.m_nNullability = SQL_NULLABLE;
        }
        AllocStatusArrays();
        m_mapFieldIndex.SetAt(&first, reinterpret_cast<void*>(1));
        m_mapFieldIndex.SetAt(&second, reinterpret_cast<void*>(2));
    }
    ~Records() override {
        m_hstmt = nullptr;
        m_pDatabase = nullptr;
        m_rgODBCFieldInfos = nullptr;
    }
    void DoFieldExchange(CFieldExchange* fx) override {
        fx->SetFieldType(CFieldExchange::outputColumn);
        RFX_Text(fx, L"First", first);
        RFX_Text(fx, L"Second", second);
    }
    using CRecordset::m_bDeleted;
    using CRecordset::m_hstmt;
    CString first = L"a", second = L"b";
    CDatabase database;
    CODBCFieldInfo columns[2];
};

void TestFields() {
    Records records;
    records.m_bDeleted = FALSE;
    CDataExchange load(&window, FALSE), save(&window, TRUE);
    const HWND edit = window.Item(Edit);
    ::SetWindowTextW(edit, L"old");
    CHECK(!AfxFieldText(&load, Edit, &records.first, &records) && Text() == L"old");
    records.m_bDeleted = TRUE;
    CHECK(AfxFieldText(&load, Edit, &records.first, &records) && Text() != L"old" && !Text().IsEmpty());
    records.SetFieldNull(&records.first);
    CHECK(AfxFieldText(&load, Edit, &records.first, &records) && Text().IsEmpty());
    records.m_bDeleted = FALSE;

    ::SetWindowTextW(edit, L"new");
    CHECK(!AfxFieldText(&save, Edit, &records.first, &records) && !records.IsFieldNull(&records.first));
    CHECK(save.m_idLastControl == Edit && save.m_bEditLastControl);
    ::SetWindowTextW(edit, L"");
    CHECK(AfxFieldText(&save, Edit, &records.first, &records) && records.IsFieldNull(&records.first));
    CHECK(!records.IsFieldNull(&records.second));
    records.columns[1].m_nNullability = SQL_NO_NULLS;
    CHECK(!AfxFieldText(&save, Edit, &records.second, &records) && !records.IsFieldNull(&records.second));

    ::SetWindowTextW(edit, L"old");
    records.m_hstmt = nullptr;            // closed
    CHECK(AfxFieldText(&load, Edit, &records.second, &records) && Text().IsEmpty());
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    AfxEnableControlContainer();
    INITCOMMONCONTROLSEX classes{sizeof(classes), ICC_WIN95_CLASSES | ICC_DATE_CLASSES};
    CHECK(::InitCommonControlsEx(&classes));
    window.Create();
    TestDates();
    TestNumbers();
    TestFloats();
    TestFailures();
    TestDateControls();
    TestDateLimits();
    TestOleControls();
    TestFields();
    std::puts("data exchange: passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
