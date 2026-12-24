// The exchange functions for dates, currency, GUIDs, decimal numbers, OLE controls
// and recordset fields. DdxExchange.cpp has those for plain types and controls.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdb.h"
#include "detail/Numeric128.h"

#include <commctrl.h>
#include <oleauto.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <vector>

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

extern "C" {
void MS_ABI impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(
    void* result, UINT format, const wchar_t* text);
int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* text, UINT type, UINT help);
int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT prompt, UINT type, UINT help);
int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(void* string, UINT id);
void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND window, const wchar_t* text);
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
}

namespace {

// Values of the client's classes and of oledb.h, whose headers this library cannot include.
struct DateTime {              // ATL::COleDateTime
    enum Status : int { Valid, Invalid, Null };
    DATE date;
    Status status;
};
static_assert(sizeof(DateTime) == 16, "layout of COleDateTime");
struct Time {                  // ATL::CTime
    __time64_t seconds;
};
struct DbDate {                // DBDATE
    SHORT year;
    USHORT month, day;
};
struct DbTime {                // DBTIME
    USHORT hour, minute, second;
};
struct DbNumeric {             // DB_NUMERIC
    BYTE precision, scale, positive, coefficient[16];
};
static_assert(sizeof(DbDate) == 6 && sizeof(DbTime) == 6 && sizeof(DbNumeric) == 19, "layouts of oledb.h");

// Resource identifiers from afxres.h and atlrc.h; the prompts are their own help topics.
enum : UINT {
    InvalidCurrencyText = 0xF098,
    NumberPrompt = 0xF111,
    TextLengthPrompt = 0xF114,
    DateTimePrompt = 0xF118,
    CurrencyPrompt = 0xF119,
    GuidPrompt = 0xF11A,
    TimePrompt = 0xF11B,
    DatePrompt = 0xF11C,
    DeletedText = 0xF29D,
    InvalidDateText = 0xD800,
};

// Dates and currency follow the settings of the user, decimal numbers those of the thread.
constexpr LCID userLocale = LANG_USER_DEFAULT;

CDataExchange& Exchange(void* exchange) {
    return *static_cast<CDataExchange*>(exchange);
}

CString LoadText(UINT id) {
    CString text;
    impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(&text, id);
    return text;
}

CString TakeText(BSTR text) {
    CString result(text ? text : L"");
    ::SysFreeString(text);
    return result;
}

// A control without a window has no text and takes no messages.
HWND RequireWindow(HWND control) {
    if (!control) impl__AfxThrowInvalidArgException__YAXXZ();
    return control;
}

CString GetText(HWND control) {
    CString text;
    const int length = ::GetWindowTextLengthW(control);
    if (length > 0) {
        ::GetWindowTextW(control, text.GetBuffer(length), length + 1);
        text.ReleaseBuffer();
    }
    return text;
}

void SetText(HWND control, const wchar_t* text) {
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(RequireWindow(control), text);
}

void Reject(CDataExchange& exchange, UINT prompt) {
    impl__AfxMessageBox__YAHIII_Z(prompt, MB_OK, prompt);
    exchange.Fail();
}

bool ToSystemTime(const DateTime& value, SYSTEMTIME& fields) {
    return value.status == DateTime::Valid && ::VariantTimeToSystemTime(value.date, &fields);
}

bool ToSystemTime(const Time& value, SYSTEMTIME& fields) {
    std::tm local;
    if (::_localtime64_s(&local, &value.seconds) != 0) return false;
    fields.wYear = static_cast<WORD>(local.tm_year + 1900);
    fields.wMonth = static_cast<WORD>(local.tm_mon + 1);
    fields.wDayOfWeek = static_cast<WORD>(local.tm_wday);
    fields.wDay = static_cast<WORD>(local.tm_mday);
    fields.wHour = static_cast<WORD>(local.tm_hour);
    fields.wMinute = static_cast<WORD>(local.tm_min);
    fields.wSecond = static_cast<WORD>(local.tm_sec);
    fields.wMilliseconds = 0;
    return true;
}

// The conversion of the system accepts February 30 and years of two digits and
// returns another date for them. Only a date that survives both ways is valid.
DateTime FromSystemTime(const SYSTEMTIME& fields) {
    DateTime value{0, DateTime::Invalid};
    SYSTEMTIME check;
    if (::SystemTimeToVariantTime(const_cast<SYSTEMTIME*>(&fields), &value.date) &&
        ::VariantTimeToSystemTime(value.date, &check) && check.wYear == fields.wYear && check.wMonth == fields.wMonth &&
        check.wDay == fields.wDay && check.wHour == fields.wHour && check.wMinute == fields.wMinute &&
        check.wSecond == fields.wSecond)
        value.status = DateTime::Valid;
    return value;
}

DateTime ParseDateTime(const wchar_t* text) {
    DateTime value{0, DateTime::Valid};
    if (FAILED(::VarDateFromStr(text, userLocale, 0, &value.date))) value = {0, DateTime::Invalid};
    return value;
}

CString FormatDateTime(const DateTime& value) {
    if (value.status == DateTime::Null) return CString();
    BSTR text = nullptr;
    if (value.status != DateTime::Invalid && SUCCEEDED(::VarBstrFromDate(value.date, userLocale, 0, &text)))
        return TakeText(text);
    CString invalid = LoadText(InvalidDateText);   // a program can supply its own
    if (invalid.IsEmpty()) invalid = L"Invalid DateTime";
    return invalid;
}

// Reads the date in an edit control. Anything else ends the exchange with the prompt.
void ReadDateTime(CDataExchange& exchange, HWND control, UINT prompt, SYSTEMTIME& fields) {
    if (!ToSystemTime(ParseDateTime(GetText(control).GetString()), fields)) Reject(exchange, prompt);
}

// Dates before 1899-12-30 count their days down and their hours up. A value just below
// zero is a rounded zero.
double Ordered(DATE date) {
    constexpr double halfSecond = 0.5 / (24 * 60 * 60);
    if (date > -halfSecond) return date;
    const double day = std::ceil(date);
    return day - (date - day);
}

bool Exceeds(const DateTime& left, const DateTime& right) {
    return left.status == DateTime::Valid && right.status == DateTime::Valid && Ordered(left.date) > Ordered(right.date);
}

bool Exceeds(const Time& left, const Time& right) {
    return left.seconds > right.seconds;
}

// The control enforces the range, which therefore is set in both directions and
// never rejects what the user entered. A value of the program outside of the range is
// left alone together with the control. Limits that are no valid date do not apply.
template<class Value>
void LimitDates(CDataExchange& exchange, UINT message, const void* value, const void* minimum, const void* maximum) {
    const auto& date = *static_cast<const Value*>(value);
    const auto* first = static_cast<const Value*>(minimum);
    const auto* last = static_cast<const Value*>(maximum);
    if (!exchange.m_bSaveAndValidate && ((first && Exceeds(*first, date)) || (last && Exceeds(date, *last)))) return;

    SYSTEMTIME limits[2]{};
    WPARAM present = 0;
    if (first && ToSystemTime(*first, limits[0])) present |= GDTR_MIN;
    if (last && ToSystemTime(*last, limits[1])) present |= GDTR_MAX;
    const HWND control = ::GetDlgItem(exchange.m_pDlgWnd->m_hWnd, static_cast<int>(exchange.m_idLastControl));
    ::SendMessageW(RequireWindow(control), message, present, reinterpret_cast<LPARAM>(limits));
}

// The date of a date picker or, with the messages of that control, of a month calendar.
void ExchangeDate(CDataExchange& exchange, int id, DbDate& date, UINT get, UINT set) {
    const HWND control = RequireWindow(exchange.PrepareCtrl(id));
    SYSTEMTIME fields{};
    if (exchange.m_bSaveAndValidate) {
        ::SendMessageW(control, get, 0, reinterpret_cast<LPARAM>(&fields));
        date = {static_cast<SHORT>(fields.wYear), fields.wMonth, fields.wDay};
    } else {
        fields.wYear = static_cast<WORD>(date.year);
        fields.wMonth = date.month;
        fields.wDay = date.day;
        ::SendMessageW(control, set, 0, reinterpret_cast<LPARAM>(&fields));
    }
}

template<class Value>
void LoadProperty(void* target, int id, DISPID property, VARTYPE type, Value* value) {
    auto& exchange = Exchange(target);
    if (exchange.m_bSaveAndValidate) exchange.PrepareOleCtrl(id)->GetProperty(property, type, value);
}

template<class Value>
void ExchangeProperty(void* target, int id, DISPID property, VARTYPE type, Value* value) {
    auto& exchange = Exchange(target);
    if (exchange.m_bSaveAndValidate) exchange.PrepareOleCtrl(id)->GetProperty(property, type, value);
    else exchange.PrepareOleCtrl(id)->SetProperty(property, type, *value);
}

// Scales and precisions that DB_NUMERIC can store.
constexpr int maxDigits = 38;

bool ParseNumeric(const CString& text, DbNumeric& number) {
    NUMPARSE parsed{};
    std::vector<BYTE> digits(static_cast<std::size_t>(text.GetLength()) + 1);
    parsed.cDig = text.GetLength();
    parsed.dwInFlags = NUMPRS_STD & ~NUMPRS_HEX_OCT;
    if (FAILED(::VarParseNumFromStr(text.GetString(), ::GetThreadLocale(), 0, &parsed, digits.data()))) return false;
    const int zeros = (std::max)(parsed.nPwr10, 0);
    const int scale = (std::max)(-parsed.nPwr10, 0);
    if (scale > maxDigits || (zeros && parsed.cDig + zeros > maxDigits)) return false;

    openmfc::detail::Numeric128 coefficient;
    for (int i = 0; i < parsed.cDig; ++i) coefficient.AppendDigit(digits[i]);
    for (int i = 0; i < zeros; ++i) coefficient.AppendDigit(0);
    coefficient.Store(number.coefficient);
    number.precision = static_cast<BYTE>(parsed.cDig + zeros);
    number.scale = static_cast<BYTE>(scale);
    number.positive = !(parsed.dwOutFlags & NUMPRS_NEG);
    return true;
}

CString FormatNumeric(const DbNumeric& number) {
    openmfc::detail::Numeric128 rest(number.coefficient);
    wchar_t text[2 + 255 + 40];      // sign, digits after the point, point and digits before it
    wchar_t* first = text + sizeof(text) / sizeof(text[0]);
    *--first = 0;
    for (int written = 0; written <= number.scale || !rest.IsZero(); ++written) {
        if (written && written == number.scale) *--first = L'.';
        *--first = static_cast<wchar_t>(L'0' + rest.RemoveDigit());
    }
    if (!number.positive) *--first = L'-';
    return CString(first);
}

} // namespace

// Symbol: ?AfxFailMaxChars@@YAXPEAVCDataExchange@@H@Z
extern "C" void MS_ABI impl__AfxFailMaxChars__YAXPEAVCDataExchange__H_Z(void* pDX, int nChars) {
    wchar_t count[16];
    std::swprintf(count, sizeof(count) / sizeof(count[0]), L"%d", nChars);
    CString prompt;
    impl__AfxFormatString1__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W_Z(
        &prompt, TextLengthPrompt, count);
    impl__AfxMessageBox__YAHPEB_WII_Z(prompt.GetString(), MB_ICONEXCLAMATION, TextLengthPrompt);
    prompt.Empty();
    Exchange(pDX).Fail();
}

// Symbol: ?AfxFailRadio@@YAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__AfxFailRadio__YAXPEAVCDataExchange___Z(void* pDX) {
    // The buttons are not one group, which only the author of the dialog can correct.
    (void)pDX;
    impl__AfxThrowInvalidArgException__YAXXZ();
}

// Symbol: ?AfxFieldText@@YAHPEAVCDataExchange@@HPEAXPEAVCRecordset@@@Z
extern "C" int MS_ABI impl__AfxFieldText__YAHPEAVCDataExchange__HPEAXPEAVCRecordset___Z(
    void* pDX, int nIDC, void* pv, void* pRecordset) {
    auto& exchange = Exchange(pDX);
    auto& records = *static_cast<CRecordset*>(pRecordset);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) {
        const BOOL empty = ::GetWindowTextLengthW(control) == 0;
        if (empty && !records.IsFieldNullable(pv)) return FALSE;      // the exchange rejects the text
        records.SetFieldNull(pv, empty);
        return empty;
    }
    // The control shows no value of a field that has none.
    if (!records.IsOpen() || records.IsFieldNull(pv)) SetText(control, L"");
    else if (records.m_bDeleted) SetText(control, LoadText(DeletedText).GetString());
    else return FALSE;
    return TRUE;
}

// Symbol: ?AfxTextFloatFormat@@YAXPEAVCDataExchange@@HPEAXNH@Z
extern "C" void MS_ABI impl__AfxTextFloatFormat__YAXPEAVCDataExchange__HPEAXNH_Z(
    void* pDX, int nIDC, void* pData, double value, int nSizeGcvt) {
    auto& exchange = Exchange(pDX);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    wchar_t text[400]{};
    if (!exchange.m_bSaveAndValidate) {
        char digits[64]{};
        ::_gcvt_s(digits, value, nSizeGcvt);     // rounds halves up, unlike printf
        SetText(control, CString(digits).GetString());
        return;
    }
    ::GetWindowTextW(control, text, sizeof(text) / sizeof(text[0]));
    // Unlike strtod, scanf also rejects a number with an incomplete exponent.
    double number = 0;
    if (std::swscanf(text, L"%lf", &number) != 1) Reject(exchange, NumberPrompt);
    // The precision tells which type the caller has.
    if (nSizeGcvt == FLT_DIG) *static_cast<float*>(pData) = static_cast<float>(number);
    else *static_cast<double*>(pData) = number;
}

// Symbol: ?DDV_MinMaxDateTime@@YAXPEAVCDataExchange@@AEAVCOleDateTime@ATL@@PEBV23@2@Z
extern "C" void MS_ABI impl__DDV_MinMaxDateTime__YAXPEAVCDataExchange__AEAVCOleDateTime_ATL__PEBV23_2_Z(
    void* pDX, void* pValue, const void* pMinRange, const void* pMaxRange) {
    LimitDates<DateTime>(Exchange(pDX), DTM_SETRANGE, pValue, pMinRange, pMaxRange);
}

// Symbol: ?DDV_MinMaxDateTime@@YAXPEAVCDataExchange@@AEAVCTime@ATL@@PEBV23@2@Z
extern "C" void MS_ABI impl__DDV_MinMaxDateTime__YAXPEAVCDataExchange__AEAVCTime_ATL__PEBV23_2_Z(
    void* pDX, void* pValue, const void* pMinRange, const void* pMaxRange) {
    LimitDates<Time>(Exchange(pDX), DTM_SETRANGE, pValue, pMinRange, pMaxRange);
}

// Symbol: ?DDV_MinMaxMonth@@YAXPEAVCDataExchange@@AEAVCOleDateTime@ATL@@PEBV23@2@Z
extern "C" void MS_ABI impl__DDV_MinMaxMonth__YAXPEAVCDataExchange__AEAVCOleDateTime_ATL__PEBV23_2_Z(
    void* pDX, void* pValue, const void* pMinRange, const void* pMaxRange) {
    LimitDates<DateTime>(Exchange(pDX), MCM_SETRANGE, pValue, pMinRange, pMaxRange);
}

// Symbol: ?DDV_MinMaxMonth@@YAXPEAVCDataExchange@@AEAVCTime@ATL@@PEBV23@2@Z
extern "C" void MS_ABI impl__DDV_MinMaxMonth__YAXPEAVCDataExchange__AEAVCTime_ATL__PEBV23_2_Z(
    void* pDX, void* pValue, const void* pMinRange, const void* pMaxRange) {
    LimitDates<Time>(Exchange(pDX), MCM_SETRANGE, pValue, pMinRange, pMaxRange);
}

// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAUtagDBDATE@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAUtagDBDATE___Z(
    void* pDX, int nIDC, void* pValue) {
    ExchangeDate(Exchange(pDX), nIDC, *static_cast<DbDate*>(pValue), DTM_GETSYSTEMTIME, DTM_SETSYSTEMTIME);
}

// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAUtagDBTIME@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAUtagDBTIME___Z(
    void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& time = *static_cast<DbTime*>(pValue);
    const HWND control = RequireWindow(exchange.PrepareCtrl(nIDC));
    SYSTEMTIME fields{};
    if (exchange.m_bSaveAndValidate) {
        ::SendMessageW(control, DTM_GETSYSTEMTIME, 0, reinterpret_cast<LPARAM>(&fields));
        time = {fields.wHour, fields.wMinute, fields.wSecond};
        return;
    }
    ::GetLocalTime(&fields);         // the control also wants a date
    fields.wHour = time.hour;
    fields.wMinute = time.minute;
    fields.wSecond = time.second;
    fields.wMilliseconds = 0;
    ::SendMessageW(control, DTM_SETSYSTEMTIME, GDT_VALID, reinterpret_cast<LPARAM>(&fields));
}

// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& text = *static_cast<CString*>(pValue);
    if (exchange.m_bSaveAndValidate) {
        text = GetText(exchange.PrepareEditCtrl(nIDC));
        return;
    }
    const HWND control = RequireWindow(exchange.PrepareCtrl(nIDC));
    SYSTEMTIME fields{};
    const bool valid = ToSystemTime(ParseDateTime(text.GetString()), fields);
    ::SendMessageW(control, DTM_SETSYSTEMTIME, valid ? GDT_VALID : GDT_NONE, reinterpret_cast<LPARAM>(&fields));
}

// Symbol: ?DDX_MonthCalCtrl@@YAXPEAVCDataExchange@@HAEAUtagDBDATE@@@Z
extern "C" void MS_ABI impl__DDX_MonthCalCtrl__YAXPEAVCDataExchange__HAEAUtagDBDATE___Z(
    void* pDX, int nIDC, void* pValue) {
    ExchangeDate(Exchange(pDX), nIDC, *static_cast<DbDate*>(pValue), MCM_GETCURSEL, MCM_SETCURSEL);
}

// Symbol: ?DDX_OCBool@@YAXPEAVCDataExchange@@HJAEAH@Z
extern "C" void MS_ABI impl__DDX_OCBool__YAXPEAVCDataExchange__HJAEAH_Z(void* pDX, int nIDC, long dispid, int* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_BOOL, pValue);
}

// Symbol: ?DDX_OCBoolRO@@YAXPEAVCDataExchange@@HJAEAH@Z
extern "C" void MS_ABI impl__DDX_OCBoolRO__YAXPEAVCDataExchange__HJAEAH_Z(void* pDX, int nIDC, long dispid, int* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_BOOL, pValue);
}

// Symbol: ?DDX_OCColor@@YAXPEAVCDataExchange@@HJAEAK@Z
extern "C" void MS_ABI impl__DDX_OCColor__YAXPEAVCDataExchange__HJAEAK_Z(void* pDX, int nIDC, long dispid, unsigned long* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_COLOR, pValue);
}

// Symbol: ?DDX_OCColorRO@@YAXPEAVCDataExchange@@HJAEAK@Z
extern "C" void MS_ABI impl__DDX_OCColorRO__YAXPEAVCDataExchange__HJAEAK_Z(void* pDX, int nIDC, long dispid, unsigned long* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_COLOR, pValue);
}

// Symbol: ?DDX_OCFloat@@YAXPEAVCDataExchange@@HJAEAM@Z
extern "C" void MS_ABI impl__DDX_OCFloat__YAXPEAVCDataExchange__HJAEAM_Z(void* pDX, int nIDC, long dispid, float* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_R4, pValue);
}

// Symbol: ?DDX_OCFloat@@YAXPEAVCDataExchange@@HJAEAN@Z
extern "C" void MS_ABI impl__DDX_OCFloat__YAXPEAVCDataExchange__HJAEAN_Z(void* pDX, int nIDC, long dispid, double* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_R8, pValue);
}

// Symbol: ?DDX_OCFloatRO@@YAXPEAVCDataExchange@@HJAEAM@Z
extern "C" void MS_ABI impl__DDX_OCFloatRO__YAXPEAVCDataExchange__HJAEAM_Z(void* pDX, int nIDC, long dispid, float* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_R4, pValue);
}

// Symbol: ?DDX_OCFloatRO@@YAXPEAVCDataExchange@@HJAEAN@Z
extern "C" void MS_ABI impl__DDX_OCFloatRO__YAXPEAVCDataExchange__HJAEAN_Z(void* pDX, int nIDC, long dispid, double* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_R8, pValue);
}

// Symbol: ?DDX_OCInt@@YAXPEAVCDataExchange@@HJAEAH@Z
extern "C" void MS_ABI impl__DDX_OCInt__YAXPEAVCDataExchange__HJAEAH_Z(void* pDX, int nIDC, long dispid, int* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_I4, pValue);
}

// Symbol: ?DDX_OCInt@@YAXPEAVCDataExchange@@HJAEAJ@Z
extern "C" void MS_ABI impl__DDX_OCInt__YAXPEAVCDataExchange__HJAEAJ_Z(void* pDX, int nIDC, long dispid, long* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_I4, pValue);
}

// Symbol: ?DDX_OCIntRO@@YAXPEAVCDataExchange@@HJAEAH@Z
extern "C" void MS_ABI impl__DDX_OCIntRO__YAXPEAVCDataExchange__HJAEAH_Z(void* pDX, int nIDC, long dispid, int* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_I4, pValue);
}

// Symbol: ?DDX_OCIntRO@@YAXPEAVCDataExchange@@HJAEAJ@Z
extern "C" void MS_ABI impl__DDX_OCIntRO__YAXPEAVCDataExchange__HJAEAJ_Z(void* pDX, int nIDC, long dispid, long* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_I4, pValue);
}

// Symbol: ?DDX_OCShort@@YAXPEAVCDataExchange@@HJAEAF@Z
extern "C" void MS_ABI impl__DDX_OCShort__YAXPEAVCDataExchange__HJAEAF_Z(void* pDX, int nIDC, long dispid, short* pValue) {
    ExchangeProperty(pDX, nIDC, dispid, VT_I2, pValue);
}

// Symbol: ?DDX_OCShortRO@@YAXPEAVCDataExchange@@HJAEAF@Z
extern "C" void MS_ABI impl__DDX_OCShortRO__YAXPEAVCDataExchange__HJAEAF_Z(void* pDX, int nIDC, long dispid, short* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_I2, pValue);
}

// Symbol: ?DDX_OCText@@YAXPEAVCDataExchange@@HJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_OCText__YAXPEAVCDataExchange__HJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pDX, int nIDC, long dispid, void* pValue) {
    auto& text = *static_cast<CString*>(pValue);
    if (Exchange(pDX).m_bSaveAndValidate) LoadProperty(pDX, nIDC, dispid, VT_BSTR, &text);
    else Exchange(pDX).PrepareOleCtrl(nIDC)->SetProperty(dispid, VT_BSTR, text.GetString());
}

// Symbol: ?DDX_OCTextRO@@YAXPEAVCDataExchange@@HJAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_OCTextRO__YAXPEAVCDataExchange__HJAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pDX, int nIDC, long dispid, void* pValue) {
    LoadProperty(pDX, nIDC, dispid, VT_BSTR, static_cast<CString*>(pValue));
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAU_FILETIME@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAU_FILETIME___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& time = *static_cast<FILETIME*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    SYSTEMTIME fields{};           // shown as it is, without regard to the time zone
    if (exchange.m_bSaveAndValidate) {
        ReadDateTime(exchange, control, DateTimePrompt, fields);
        // A year before 1601 has no file time and changes nothing.
        ::SystemTimeToFileTime(&fields, &time);
        return;
    }
    DateTime value{0, DateTime::Invalid};
    if (::FileTimeToSystemTime(&time, &fields)) value = FromSystemTime(fields);
    SetText(control, FormatDateTime(value).GetString());
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAU_GUID@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAU_GUID___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& id = *static_cast<GUID*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) {
        if (FAILED(::CLSIDFromString(GetText(control).GetString(), &id))) Reject(exchange, GuidPrompt);
        return;
    }
    wchar_t text[40];
    ::StringFromGUID2(id, text, sizeof(text) / sizeof(text[0]));
    SetText(control, text);
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAUtagDBDATE@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAUtagDBDATE___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& date = *static_cast<DbDate*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    SYSTEMTIME fields{};
    if (exchange.m_bSaveAndValidate) {
        ReadDateTime(exchange, control, DatePrompt, fields);
        date = {static_cast<SHORT>(fields.wYear), fields.wMonth, fields.wDay};
        return;
    }
    fields.wYear = static_cast<WORD>(date.year);
    fields.wMonth = date.month;
    fields.wDay = date.day;
    SetText(control, FormatDateTime(FromSystemTime(fields)).GetString());
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAUtagDBTIME@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAUtagDBTIME___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& time = *static_cast<DbTime*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    SYSTEMTIME fields{};
    if (exchange.m_bSaveAndValidate) {
        ReadDateTime(exchange, control, TimePrompt, fields);
        time = {fields.wHour, fields.wMinute, fields.wSecond};
        return;
    }
    // Day zero, of which only the time is shown.
    fields.wYear = 1899;
    fields.wMonth = 12;
    fields.wDay = 30;
    fields.wHour = time.hour;
    fields.wMinute = time.minute;
    fields.wSecond = time.second;
    SetText(control, FormatDateTime(FromSystemTime(fields)).GetString());
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAUtagDB_NUMERIC@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAUtagDB_NUMERIC___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& number = *static_cast<DbNumeric*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (!exchange.m_bSaveAndValidate) SetText(control, FormatNumeric(number).GetString());
    else if (!ParseNumeric(GetText(control), number)) exchange.Fail();
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAUtagDEC@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAUtagDEC___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& number = *static_cast<DECIMAL*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) {
        if (FAILED(::VarDecFromStr(GetText(control).GetString(), ::GetThreadLocale(), 0, &number)))
            Reject(exchange, NumberPrompt);
        return;
    }
    BSTR text = nullptr;
    ::VarBstrFromDec(&number, ::GetThreadLocale(), 0, &text);
    SetText(control, TakeText(text).GetString());
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAVCOleCurrency@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAVCOleCurrency___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& amount = *static_cast<COleCurrency*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) {
        const HRESULT result = ::VarCyFromStr(GetText(control).GetString(), userLocale, 0, &amount.m_cur);
        amount.m_status = COleCurrency::CY_VALID;
        if (FAILED(result)) {
            // An amount that is too large leaves the smallest one, any other text zero.
            amount.m_cur.int64 = result == DISP_E_OVERFLOW ? (std::numeric_limits<LONGLONG>::min)() : 0;
            amount.m_status = COleCurrency::CY_INVALID;
            Reject(exchange, CurrencyPrompt);
        }
        return;
    }
    CString text;
    BSTR formatted = nullptr;
    if (amount.m_status == COleCurrency::CY_INVALID ||
        (amount.m_status != COleCurrency::CY_NULL && FAILED(::VarBstrFromCy(amount.m_cur, userLocale, 0, &formatted))))
        text = LoadText(InvalidCurrencyText);
    else text = TakeText(formatted);
    SetText(control, text.GetString());
}

// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAVCOleDateTime@ATL@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAVCOleDateTime_ATL___Z(void* pDX, int nIDC, void* pValue) {
    auto& exchange = Exchange(pDX);
    auto& value = *static_cast<DateTime*>(pValue);
    const HWND control = exchange.PrepareEditCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) {
        const DateTime parsed = ParseDateTime(GetText(control).GetString());
        value.date = parsed.date;
        value.status = parsed.status;
        if (value.status != DateTime::Valid) Reject(exchange, DateTimePrompt);
        return;
    }
    SetText(control, FormatDateTime(value).GetString());
}
