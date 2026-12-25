// Dialog data exchange and validation for plain types and standard controls, for the
// fields of recordsets (DDX_Field) and for the properties behind property pages (DDP).
// CDataExchange.cpp has the functions for dates as text, currency and other special types.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxctrlcontainer.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxole.h"
#include "detail/RealText.h"

#include <commctrl.h>
#include <oleauto.h>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <ctime>
#include <cwctype>
#include <memory>
#include <type_traits>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" {
void MS_ABI impl__AfxFormatString2__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W1_Z(
    void* result, UINT format, const wchar_t* first, const wchar_t* second);
int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t* text, UINT type, UINT help);
int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT prompt, UINT type, UINT help);
void MS_ABI impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(HWND window, const wchar_t* text);
void MS_ABI impl__AfxFailMaxChars__YAXPEAVCDataExchange__H_Z(void* pDX, int nChars);
void MS_ABI impl__AfxFailRadio__YAXPEAVCDataExchange___Z(void* pDX);
int MS_ABI impl__AfxFieldText__YAHPEAVCDataExchange__HPEAXPEAVCRecordset___Z(
    void* pDX, int nIDC, void* pv, void* pRecordset);
void MS_ABI impl__AfxTextFloatFormat__YAXPEAVCDataExchange__HPEAXNH_Z(
    void* pDX, int nIDC, void* pData, double value, int nSizeGcvt);
void MS_ABI impl__AfxThrowNotSupportedException__YAXXZ();
void MS_ABI impl__AfxThrowOleException__YAXJ_Z(long result);
void MS_ABI impl__AttachControlSite_CWnd__QEAAXPEAV1_I_Z(CWnd* control, CWnd* parent, UINT id);
void* MS_ABI impl___0AFX_DDPDATA__QEAA_PEAXHH0IPEB_W_Z(
    void* self, void* exchange, int id, int type, void* value, UINT size, LPCWSTR property);

// core/ole/COlePropertyPage.cpp
int MS_ABI impl__SetPropCheck_COlePropertyPage__QEAAHPEB_WH_Z(COlePropertyPage*, const wchar_t*, int);
int MS_ABI impl__GetControlStatus_COlePropertyPage__QEAAHI_Z(COlePropertyPage*, unsigned int);
int MS_ABI impl__MessageBoxW_COlePropertyPage__QEAAHPEB_W0I_Z(COlePropertyPage*, const wchar_t*, const wchar_t*, unsigned int);
int MS_ABI impl__GetPropCheck_COlePropertyPage__QEAAHPEB_WPEAH_Z(COlePropertyPage*, const wchar_t*, int*);
int MS_ABI impl__SetPropRadio_COlePropertyPage__QEAAHPEB_WH_Z(COlePropertyPage*, const wchar_t*, int);
int MS_ABI impl__GetPropRadio_COlePropertyPage__QEAAHPEB_WPEAH_Z(COlePropertyPage*, const wchar_t*, int*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAE_Z(COlePropertyPage*, const wchar_t*, unsigned char*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAE_Z(COlePropertyPage*, const wchar_t*, unsigned char*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAF_Z(COlePropertyPage*, const wchar_t*, short*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAF_Z(COlePropertyPage*, const wchar_t*, short*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAH_Z(COlePropertyPage*, const wchar_t*, int*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAH_Z(COlePropertyPage*, const wchar_t*, int*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAI_Z(COlePropertyPage*, const wchar_t*, unsigned int*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAI_Z(COlePropertyPage*, const wchar_t*, unsigned int*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAJ_Z(COlePropertyPage*, const wchar_t*, long*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAJ_Z(COlePropertyPage*, const wchar_t*, long*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAK_Z(COlePropertyPage*, const wchar_t*, unsigned long*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAK_Z(COlePropertyPage*, const wchar_t*, unsigned long*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAM_Z(COlePropertyPage*, const wchar_t*, float*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAM_Z(COlePropertyPage*, const wchar_t*, float*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAN_Z(COlePropertyPage*, const wchar_t*, double*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAN_Z(COlePropertyPage*, const wchar_t*, double*);
int MS_ABI impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(COlePropertyPage*, const wchar_t*, void*);
int MS_ABI impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(COlePropertyPage*, const wchar_t*, void*);

// The second half of the exchange of properties, defined below.
void MS_ABI impl__DDP_EndCheck__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndRadio__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAEPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAFPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAIPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAJPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAKPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAMPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEANPEB_W_Z(void*, int, void*, const wchar_t*);
void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(void*, int, void*, const wchar_t*);
}

namespace {

// Resource identifiers from afxres.h; the prompts are their own help topics.
enum : UINT {
    IntegerPrompt = 0xF110,
    IntegerRangePrompt = 0xF112,
    RealRangePrompt = 0xF113,
    BytePrompt = 0xF116,
    UnsignedPrompt = 0xF117,
    DeletedText = 0xF29D,
};

CDataExchange& Exchange(void* exchange) {
    return *static_cast<CDataExchange*>(exchange);
}

CRecordset& Records(void* recordset) {
    return *static_cast<CRecordset*>(recordset);
}

void SetText(HWND control, const wchar_t* text) {
    impl__AfxSetWindowText__YAXPEAUHWND____PEB_W_Z(control, text);
}

CString GetText(HWND control) {
    CString text;
    const int length = ::GetWindowTextLengthW(control);
    ::GetWindowTextW(control, text.GetBuffer(length), length + 1);
    text.ReleaseBuffer();
    return text;
}

// ---- Text and numbers -------------------------------------------------------

// Reads a number at the start of the text and ignores what follows it. A number that does
// not fit in 64 bits becomes the nearest one that does.
template<class Wide>
bool ParseInteger(const wchar_t* text, Wide& number) {
    while (std::iswspace(*text)) ++text;
    const bool negative = *text == L'-';
    const wchar_t* digits = negative || *text == L'+' ? text + 1 : text;
    if (*digits < L'0' || *digits > L'9') return false;
    if constexpr (std::is_signed_v<Wide>) number = std::wcstoll(text, nullptr, 10);
    else number = std::wcstoull(text, nullptr, 10);
    return true;
}

template<class Integer>
void FormatInteger(wchar_t (&text)[32], Integer value) {
    if constexpr (std::is_signed_v<Integer>) std::swprintf(text, 32, L"%lld", static_cast<long long>(value));
    else std::swprintf(text, 32, L"%llu", static_cast<unsigned long long>(value));
}

template<class Integer>
void ExchangeInteger(void* target, int id, Integer& value) {
    auto& exchange = Exchange(target);
    const HWND control = exchange.PrepareEditCtrl(id);
    if (!exchange.m_bSaveAndValidate) {
        wchar_t text[32];
        FormatInteger(text, value);
        SetText(control, text);
        return;
    }
    wchar_t text[64]{};
    ::GetWindowTextW(control, text, 64);
    constexpr bool isByte = std::is_same_v<Integer, BYTE>;
    std::conditional_t<isByte || std::is_signed_v<Integer>, LONGLONG, ULONGLONG> number = 0;
    if (!ParseInteger(text, number) || (isByte && static_cast<int>(number) > 255)) {
        constexpr UINT prompt = isByte ? BytePrompt : std::is_signed_v<Integer> ? IntegerPrompt : UnsignedPrompt;
        impl__AfxMessageBox__YAHIII_Z(prompt, MB_OK, prompt);
        exchange.Fail();
    }
    value = static_cast<Integer>(number);
}

void ExchangeReal(void* target, int id, float& value) {
    impl__AfxTextFloatFormat__YAXPEAVCDataExchange__HPEAXNH_Z(target, id, &value, value, FLT_DIG);
}

void ExchangeReal(void* target, int id, double& value) {
    impl__AfxTextFloatFormat__YAXPEAVCDataExchange__HPEAXNH_Z(target, id, &value, value, DBL_DIG);
}

void ExchangeText(void* target, int id, CString& value) {
    auto& exchange = Exchange(target);
    const HWND control = exchange.PrepareEditCtrl(id);
    if (exchange.m_bSaveAndValidate) value = GetText(control);
    else SetText(control, value.GetString());
}

void ExchangeText(void* target, int id, wchar_t* text, int size) {
    auto& exchange = Exchange(target);
    const HWND control = exchange.PrepareEditCtrl(id);
    if (exchange.m_bSaveAndValidate) ::GetWindowTextW(control, text, size);
    else SetText(control, text);
}

// ---- Controls ---------------------------------------------------------------

void ExchangeControl(void* target, int id, CWnd& control) {
    // Only the first exchange binds the object.
    if (control.m_hWnd || control.m_pCtrlSite) return;
    auto& exchange = Exchange(target);
    CWnd* dialog = exchange.m_pDlgWnd;
    const HWND window = exchange.PrepareCtrl(id);
    // The dialog has already wrapped the library controls that have settings
    // in its template. The object of the application takes their place.
    auto* container = dialog->m_pMFCCtrlContainer;
    if (window && container && container->IsSubclassedFeaturePackControl(window))
        container->ReSubclassControl(window, static_cast<WORD>(id), control);
    else if (window && !control.SubclassWindow(window))
        impl__AfxThrowNotSupportedException__YAXXZ();
    // A window of another parent, or none at all, belongs to an OLE control.
    if (!window || ::GetParent(window) != dialog->m_hWnd)
        impl__AttachControlSite_CWnd__QEAAXPEAV1_I_Z(&control, dialog, window ? 0 : id);
}

void ExchangeCheck(void* target, int id, int& value) {
    auto& exchange = Exchange(target);
    const HWND button = exchange.PrepareCtrl(id);
    if (exchange.m_bSaveAndValidate) {
        value = static_cast<int>(::SendMessageW(button, BM_GETCHECK, 0, 0));
        return;
    }
    if (value < BST_UNCHECKED || value > BST_INDETERMINATE) value = BST_UNCHECKED;
    ::SendMessageW(button, BM_SETCHECK, value, 0);
}

// The value counts the radio buttons from the first one to the end of its group.
void ExchangeRadio(void* target, int first, int& value) {
    auto& exchange = Exchange(target);
    HWND control = exchange.PrepareCtrl(first);
    if (exchange.m_bSaveAndValidate) value = -1;
    int button = 0;
    do {
        if (::SendMessageW(control, WM_GETDLGCODE, 0, 0) & DLGC_RADIOBUTTON) {
            if (!exchange.m_bSaveAndValidate) ::SendMessageW(control, BM_SETCHECK, button == value, 0);
            else if (::SendMessageW(control, BM_GETCHECK, 0, 0)) value = button;
            ++button;
        }
        control = ::GetWindow(control, GW_HWNDNEXT);
    } while (control && !(::GetWindowLongW(control, GWL_STYLE) & WS_GROUP));
}

// Lists and other controls that get and set one number with a message each.
void ExchangePosition(void* target, int id, int& value, UINT get, UINT set) {
    auto& exchange = Exchange(target);
    const HWND control = exchange.PrepareCtrl(id);
    if (exchange.m_bSaveAndValidate) value = static_cast<int>(::SendMessageW(control, get, 0, 0));
    else if (set == TBM_SETPOS) ::SendMessageW(control, set, TRUE, value);
    else ::SendMessageW(control, set, value, 0);
}

void ExchangeScroll(void* target, int id, int& value) {
    auto& exchange = Exchange(target);
    const HWND bar = exchange.PrepareCtrl(id);
    if (exchange.m_bSaveAndValidate) value = ::GetScrollPos(bar, SB_CTL);
    else ::SetScrollPos(bar, SB_CTL, value, TRUE);
}

enum class Match { Prefix, Exact };

// Selects the item with the text. False if the list has none.
bool SelectText(HWND list, const CString& text, Match match, UINT selectPrefix, UINT findExact, UINT select) {
    const auto argument = reinterpret_cast<LPARAM>(text.GetString());
    const auto anywhere = static_cast<WPARAM>(-1);
    if (match == Match::Prefix) return ::SendMessageW(list, selectPrefix, anywhere, argument) != LB_ERR;
    const LRESULT item = ::SendMessageW(list, findExact, anywhere, argument);
    if (item == LB_ERR) return false;
    ::SendMessageW(list, select, item, 0);
    return true;
}

void ExchangeListText(void* target, int id, CString& value, Match match) {
    auto& exchange = Exchange(target);
    const HWND list = exchange.PrepareCtrl(id);
    if (!exchange.m_bSaveAndValidate) {
        SelectText(list, value, match, LB_SELECTSTRING, LB_FINDSTRINGEXACT, LB_SETCURSEL);
        return;
    }
    const LRESULT item = ::SendMessageW(list, LB_GETCURSEL, 0, 0);
    if (item == LB_ERR) {
        value.Empty();
        return;
    }
    const int length = static_cast<int>(::SendMessageW(list, LB_GETTEXTLEN, item, 0));
    ::SendMessageW(list, LB_GETTEXT, item, reinterpret_cast<LPARAM>(value.GetBuffer(length)));
    value.ReleaseBuffer();
}

HWND PrepareComboBox(CDataExchange& exchange, int id) {
    const HWND control = ::GetDlgItem(exchange.m_pDlgWnd->m_hWnd, id);
    const LONG type = ::GetWindowLongW(control, GWL_STYLE) & (CBS_SIMPLE | CBS_DROPDOWN | CBS_DROPDOWNLIST);
    return type == CBS_DROPDOWNLIST ? exchange.PrepareCtrl(id) : exchange.PrepareEditCtrl(id);
}

bool SelectComboText(HWND box, const CString& text, Match match) {
    return SelectText(box, text, match, CB_SELECTSTRING, CB_FINDSTRINGEXACT, CB_SETCURSEL);
}

void ExchangeComboText(void* target, int id, CString& value, Match match) {
    auto& exchange = Exchange(target);
    const HWND box = PrepareComboBox(exchange, id);
    if (exchange.m_bSaveAndValidate) value = GetText(box);
    else if (!SelectComboText(box, value, match)) SetText(box, value.GetString());
}

// ---- Dates ------------------------------------------------------------------

// The classes of the program: ATL::CTime and ATL::COleDateTime.
struct Time {
    __time64_t seconds;
};
struct DateTime {
    enum Status : int { Valid, Invalid, Null };
    DATE date;
    Status status;
};
static_assert(sizeof(Time) == 8 && sizeof(DateTime) == 16, "layouts of atltime.h and atlcomtime.h");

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
    return true;
}

bool ToSystemTime(const DateTime& value, SYSTEMTIME& fields) {
    return value.status == DateTime::Valid && ::VariantTimeToSystemTime(value.date, &fields);
}

bool ToSystemTime(const FILETIME& value, SYSTEMTIME& fields) {
    // The control refuses the empty date of a value that cannot be converted.
    if (!::FileTimeToSystemTime(&value, &fields)) fields = {};
    return true;
}

void FromSystemTime(const SYSTEMTIME& fields, Time& value) {
    if (fields.wYear < 1900) {
        value.seconds = 0;
        return;
    }
    std::tm local{};
    local.tm_year = fields.wYear - 1900;
    local.tm_mon = fields.wMonth - 1;
    local.tm_mday = fields.wDay;
    local.tm_hour = fields.wHour;
    local.tm_min = fields.wMinute;
    local.tm_sec = fields.wSecond;
    local.tm_isdst = -1;
    const __time64_t seconds = ::_mktime64(&local);
    if (seconds == -1) impl__AfxThrowOleException__YAXJ_Z(E_INVALIDARG);
    value.seconds = seconds;
}

void FromSystemTime(const SYSTEMTIME& fields, DateTime& value) {
    // The system also converts days that do not exist, to other ones.
    DATE date = 0;
    SYSTEMTIME check{};
    const bool valid = ::SystemTimeToVariantTime(const_cast<SYSTEMTIME*>(&fields), &date) &&
                       ::VariantTimeToSystemTime(date, &check) && check.wMonth == fields.wMonth && check.wDay == fields.wDay;
    value.date = valid ? date : 0;
    value.status = valid ? DateTime::Valid : DateTime::Invalid;
}

void FromSystemTime(const SYSTEMTIME& fields, FILETIME& value) {
    ::SystemTimeToFileTime(&fields, &value);
}

void NoDate(Time&) {}
void NoDate(FILETIME&) {}
void NoDate(DateTime& value) { value.status = DateTime::Null; }

template<class Value>
void ExchangeDate(void* target, int id, void* data) {
    auto& exchange = Exchange(target);
    auto& value = *static_cast<Value*>(data);
    const HWND picker = exchange.PrepareCtrl(id);
    SYSTEMTIME fields{};
    if (!exchange.m_bSaveAndValidate) {
        const WPARAM state = ToSystemTime(value, fields) ? GDT_VALID : GDT_NONE;
        ::SendMessageW(picker, DTM_SETSYSTEMTIME, state, reinterpret_cast<LPARAM>(&fields));
    } else if (::SendMessageW(picker, DTM_GETSYSTEMTIME, 0, reinterpret_cast<LPARAM>(&fields)) == GDT_VALID) {
        FromSystemTime(fields, value);
    } else {
        NoDate(value);
    }
}

// A month calendar always has a date, and only the day counts.
template<class Value>
void ExchangeMonth(void* target, int id, void* data) {
    auto& exchange = Exchange(target);
    auto& value = *static_cast<Value*>(data);
    const HWND calendar = exchange.PrepareCtrl(id);
    SYSTEMTIME fields{};
    if (!exchange.m_bSaveAndValidate) {
        if (ToSystemTime(value, fields)) ::SendMessageW(calendar, MCM_SETCURSEL, 0, reinterpret_cast<LPARAM>(&fields));
        return;
    }
    ::SendMessageW(calendar, MCM_GETCURSEL, 0, reinterpret_cast<LPARAM>(&fields));
    fields.wHour = fields.wMinute = fields.wSecond = fields.wMilliseconds = 0;
    FromSystemTime(fields, value);
}

// ---- Validation -------------------------------------------------------------

void RejectRange(CDataExchange& exchange, const CString& minimum, const CString& maximum, UINT prompt) {
    CString text;
    impl__AfxFormatString2__YAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IPEB_W1_Z(
        &text, prompt, minimum.GetString(), maximum.GetString());
    impl__AfxMessageBox__YAHPEB_WII_Z(text.GetString(), MB_ICONEXCLAMATION, prompt);
    text.Empty();
    exchange.Fail();
}

// Only what the user entered is checked. The program may load any value.
template<class Value>
void CheckRange(void* target, Value value, Value minimum, Value maximum) {
    auto& exchange = Exchange(target);
    if (!exchange.m_bSaveAndValidate || !(value < minimum || value > maximum)) return;
    if constexpr (std::is_floating_point_v<Value>) {
        constexpr int digits = std::is_same_v<Value, float> ? FLT_DIG : DBL_DIG;
        const auto first = openmfc::detail::RealText(minimum, digits), last = openmfc::detail::RealText(maximum, digits);
        RejectRange(exchange, CString(first.c_str()), CString(last.c_str()), RealRangePrompt);
    } else {
        wchar_t first[32], last[32];
        FormatInteger(first, minimum);
        FormatInteger(last, maximum);
        RejectRange(exchange, CString(first), CString(last), IntegerRangePrompt);
    }
}

// ---- Fields of recordsets ---------------------------------------------------

// The buffer of the field is bound to the column, so its size limits the text and it
// has to stay where it is.
void SaveFieldText(CDataExchange& exchange, CString& value, const CString& text, CRecordset& records) {
    const int limit = value.GetAllocLength();
    if (text.GetLength() > limit) impl__AfxFailMaxChars__YAXPEAVCDataExchange__H_Z(&exchange, limit);
    if (limit) {
        std::wmemcpy(value.GetBuffer(limit), text.GetString(), text.GetLength() + 1);
        value.ReleaseBuffer(text.GetLength());
    }
    const BOOL null = text.IsEmpty() && records.IsFieldNullable(&value);
    records.SetFieldNull(&value, null);
}

bool HasValue(CRecordset& records, void* field) {
    return records.IsOpen() && !records.IsFieldNull(field);
}

void ExchangeFieldIndex(void* target, int id, int& value, void* recordset, UINT get, UINT set) {
    int none = 0;
    const bool useNone = !Exchange(target).m_bSaveAndValidate && !HasValue(Records(recordset), &value);
    ExchangePosition(target, id, useNone ? none : value, get, set);
}

void ExchangeFieldList(void* target, int id, CString& value, void* recordset, Match match) {
    auto& exchange = Exchange(target);
    auto& records = Records(recordset);
    if (exchange.m_bSaveAndValidate) {
        CString text;
        ExchangeListText(target, id, text, match);
        SaveFieldText(exchange, value, text, records);
        return;
    }
    const HWND list = exchange.PrepareCtrl(id);
    if (HasValue(records, &value)) SelectText(list, value, match, LB_SELECTSTRING, LB_FINDSTRINGEXACT, LB_SETCURSEL);
    else ::SendMessageW(list, LB_SETCURSEL, static_cast<WPARAM>(-1), 0);
}

void ExchangeFieldCombo(void* target, int id, CString& value, void* recordset, Match match) {
    auto& exchange = Exchange(target);
    auto& records = Records(recordset);
    const HWND box = exchange.PrepareCtrl(id);
    if (exchange.m_bSaveAndValidate) SaveFieldText(exchange, value, GetText(box), records);
    else if (!HasValue(records, &value)) ::SendMessageW(box, CB_SETCURSEL, static_cast<WPARAM>(-1), 0);
    else if (!SelectComboText(box, value, match) && match == Match::Prefix) SetText(box, value.GetString());
}

// Shows or stores a missing value. False if there is one for the usual exchange.
bool ExchangeNullField(void* target, int id, void* value, void* recordset) {
    return impl__AfxFieldText__YAHPEAVCDataExchange__HPEAXPEAVCRecordset___Z(target, id, value, recordset) != FALSE;
}

// Text shows its value even if it is null, which is an empty string.
bool ShowDeletedText(void* target, int id, void* recordset) {
    const HWND control = Exchange(target).PrepareEditCtrl(id);
    if (!Records(recordset).IsDeleted()) return false;
    CString text;
    text.LoadString(DeletedText);
    SetText(control, text.GetString());
    return true;
}

// ---- Properties of property pages -------------------------------------------

// The arguments of AFX_DDPDATA, which the property page keeps until DDP_PostProcessing.
struct PropertyExchange : CObject {
    void (MS_ABI* finish)(void*, int, void*, const wchar_t*);
    int id;
    int type;
    void* value;
    UINT size;
    const wchar_t* name;
};

COlePropertyPage& Page(void* exchange) {
    return *static_cast<COlePropertyPage*>(Exchange(exchange).m_pDlgWnd);
}

// The value of the control reaches the variable only after this call, so the
// property is set at the end, if the user has changed the control.
template<class Value>
void SetPropertyLater(void* target, int id, Value& value, const wchar_t* name,
                      void (MS_ABI* finish)(void*, int, void*, const wchar_t*)) {
    if (!impl__GetControlStatus_COlePropertyPage__QEAAHI_Z(&Page(target), id)) return;
    void* memory = ::operator new(sizeof(PropertyExchange));
    Page(target).m_arrayDDP.Add(impl___0AFX_DDPDATA__QEAA_PEAXHH0IPEB_W_Z(
        memory, reinterpret_cast<void*>(finish), id, 0, &value, sizeof(value), name));
}

} // namespace

// Symbol: ?DDP_Check@@YAXPEAVCDataExchange@@HAEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_Check__YAXPEAVCDataExchange__HAEAHPEB_W_Z(void* pDX, int nIDC, int* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndCheck__YAXPEAVCDataExchange__HPEAHPEB_W_Z);
    else impl__GetPropCheck_COlePropertyPage__QEAAHPEB_WPEAH_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_EndCheck@@YAXPEAVCDataExchange@@HPEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndCheck__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropCheck_COlePropertyPage__QEAAHPEB_WH_Z(&Page(pDX), name, *static_cast<int*>(pv));
}
// Symbol: ?DDP_EndRadio@@YAXPEAVCDataExchange@@HPEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndRadio__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropRadio_COlePropertyPage__QEAAHPEB_WH_Z(&Page(pDX), name, *static_cast<int*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAEPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAEPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAE_Z(&Page(pDX), name, static_cast<unsigned char*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAFPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAFPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAF_Z(&Page(pDX), name, static_cast<short*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAHPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAH_Z(&Page(pDX), name, static_cast<int*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAIPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAIPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAI_Z(&Page(pDX), name, static_cast<unsigned int*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAJPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAJPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAJ_Z(&Page(pDX), name, static_cast<long*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAKPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAKPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAK_Z(&Page(pDX), name, static_cast<unsigned long*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAMPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAMPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAM_Z(&Page(pDX), name, static_cast<float*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEANPEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEANPEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAN_Z(&Page(pDX), name, static_cast<double*>(pv));
}
// Symbol: ?DDP_EndText@@YAXPEAVCDataExchange@@HPEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@Z
extern "C" void MS_ABI impl__DDP_EndText__YAXPEAVCDataExchange__HPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    (void)nIDC;
    if (Exchange(pDX).m_bSaveAndValidate) impl__SetPropText_COlePropertyPage__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_PostProcessing@@YAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DDP_PostProcessing__YAXPEAVCDataExchange___Z(void* pDX) {
    auto& exchange = Exchange(pDX);
    if (!exchange.m_bSaveAndValidate) return;
    // The page may get other objects or go into another exchange while an object works.
    std::vector<std::unique_ptr<PropertyExchange>> pending;
    auto& waiting = Page(pDX).m_arrayDDP;
    for (INT_PTR i = 0; i < waiting.GetSize(); ++i) pending.emplace_back(static_cast<PropertyExchange*>(waiting[i]));
    waiting.RemoveAll();
    for (const auto& property : pending) {
        try {
            exchange.PrepareCtrl(property->id);
            property->finish(pDX, property->id, property->value, property->name);
        } catch (COleDispatchException* error) {
            // The object explains why it does not accept the value, and the user can correct it.
            impl__MessageBoxW_COlePropertyPage__QEAAHPEB_W0I_Z(&Page(pDX), error->m_strDescription.GetString(), nullptr, MB_ICONEXCLAMATION);
            error->Delete();
            exchange.Fail();
        } catch (COleException* error) {
            error->Delete();           // the other properties are still set
        }
    }
}
// Symbol: ?DDP_Radio@@YAXPEAVCDataExchange@@HAEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_Radio__YAXPEAVCDataExchange__HAEAHPEB_W_Z(void* pDX, int nIDC, int* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndRadio__YAXPEAVCDataExchange__HPEAHPEB_W_Z);
    else impl__GetPropRadio_COlePropertyPage__QEAAHPEB_WPEAH_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAEPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAEPEB_W_Z(void* pDX, int nIDC, unsigned char* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAEPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAE_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAFPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAFPEB_W_Z(void* pDX, int nIDC, short* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAFPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAF_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAHPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAHPEB_W_Z(void* pDX, int nIDC, int* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAHPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAH_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAIPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAIPEB_W_Z(void* pDX, int nIDC, unsigned int* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAIPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAI_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAJPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAJPEB_W_Z(void* pDX, int nIDC, long* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAJPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAJ_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAKPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAKPEB_W_Z(void* pDX, int nIDC, unsigned long* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAKPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAK_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAMPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAMPEB_W_Z(void* pDX, int nIDC, float* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAMPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAM_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEANPEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEANPEB_W_Z(void* pDX, int nIDC, double* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *pv, name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEANPEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAN_Z(&Page(pDX), name, pv);
}
// Symbol: ?DDP_Text@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEB_W@Z
extern "C" void MS_ABI impl__DDP_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(void* pDX, int nIDC, void* pv, const wchar_t* name) {
    if (Exchange(pDX).m_bSaveAndValidate) SetPropertyLater(pDX, nIDC, *static_cast<CString*>(pv), name, impl__DDP_EndText__YAXPEAVCDataExchange__HPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z);
    else impl__GetPropText_COlePropertyPage__QEAAHPEB_WPEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(&Page(pDX), name, pv);
}
// Symbol: ?DDV_MaxChars@@YAXPEAVCDataExchange@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" void MS_ABI impl__DDV_MaxChars__YAXPEAVCDataExchange__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(void* pDX, const void* pv, int n) {
    auto& exchange = Exchange(pDX);
    if (exchange.m_bSaveAndValidate && static_cast<const CString*>(pv)->GetLength() > n) {
        impl__AfxFailMaxChars__YAXPEAVCDataExchange__H_Z(pDX, n);
    } else if (exchange.m_bEditLastControl) {
        // The user cannot enter more in the first place. Each of the messages is for one kind of control.
        const HWND control = ::GetDlgItem(exchange.m_pDlgWnd->m_hWnd, static_cast<int>(exchange.m_idLastControl));
        ::SendMessageW(control, EM_LIMITTEXT, n, 0);
        ::SendMessageW(control, CB_LIMITTEXT, n, 0);
    }
}
// Symbol: ?DDV_MinMaxByte@@YAXPEAVCDataExchange@@EEE@Z
extern "C" void MS_ABI impl__DDV_MinMaxByte__YAXPEAVCDataExchange__EEE_Z(void* pDX, unsigned char v, unsigned char lo, unsigned char hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxDWord@@YAXPEAVCDataExchange@@KKK@Z
extern "C" void MS_ABI impl__DDV_MinMaxDWord__YAXPEAVCDataExchange__KKK_Z(void* pDX, unsigned long v, unsigned long lo, unsigned long hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxDouble@@YAXPEAVCDataExchange@@AEBNNN@Z
extern "C" void MS_ABI impl__DDV_MinMaxDouble__YAXPEAVCDataExchange__AEBNNN_Z(void* pDX, const double* v, double lo, double hi) {
    CheckRange(pDX, *v, lo, hi);
}
// Symbol: ?DDV_MinMaxFloat@@YAXPEAVCDataExchange@@AEBMMM@Z
extern "C" void MS_ABI impl__DDV_MinMaxFloat__YAXPEAVCDataExchange__AEBMMM_Z(void* pDX, const float* v, float lo, float hi) {
    CheckRange(pDX, *v, lo, hi);
}
// Symbol: ?DDV_MinMaxInt@@YAXPEAVCDataExchange@@HHH@Z
extern "C" void MS_ABI impl__DDV_MinMaxInt__YAXPEAVCDataExchange__HHH_Z(void* pDX, int v, int lo, int hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxLong@@YAXPEAVCDataExchange@@JJJ@Z
extern "C" void MS_ABI impl__DDV_MinMaxLong__YAXPEAVCDataExchange__JJJ_Z(void* pDX, long v, long lo, long hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxLongLong@@YAXPEAVCDataExchange@@_J11@Z
extern "C" void MS_ABI impl__DDV_MinMaxLongLong__YAXPEAVCDataExchange___J11_Z(void* pDX, long long v, long long lo, long long hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxShort@@YAXPEAVCDataExchange@@FFF@Z
extern "C" void MS_ABI impl__DDV_MinMaxShort__YAXPEAVCDataExchange__FFF_Z(void* pDX, short v, short lo, short hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxSlider@@YAXPEAVCDataExchange@@KKK@Z
extern "C" void MS_ABI impl__DDV_MinMaxSlider__YAXPEAVCDataExchange__KKK_Z(void* pDX, unsigned long v, unsigned long lo, unsigned long hi) {
    // The control enforces the range. A value of the program outside of it is left alone.
    auto& exchange = Exchange(pDX);
    if (!exchange.m_bSaveAndValidate && (v < lo || v > hi)) return;
    const HWND slider = ::GetDlgItem(exchange.m_pDlgWnd->m_hWnd, static_cast<int>(exchange.m_idLastControl));
    ::SendMessageW(slider, TBM_SETRANGEMIN, FALSE, static_cast<LPARAM>(lo));
    ::SendMessageW(slider, TBM_SETRANGEMAX, TRUE, static_cast<LPARAM>(hi));
}
// Symbol: ?DDV_MinMaxUInt@@YAXPEAVCDataExchange@@III@Z
extern "C" void MS_ABI impl__DDV_MinMaxUInt__YAXPEAVCDataExchange__III_Z(void* pDX, unsigned int v, unsigned int lo, unsigned int hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDV_MinMaxULongLong@@YAXPEAVCDataExchange@@_K11@Z
extern "C" void MS_ABI impl__DDV_MinMaxULongLong__YAXPEAVCDataExchange___K11_Z(void* pDX, unsigned long long v, unsigned long long lo, unsigned long long hi) {
    CheckRange(pDX, v, lo, hi);
}
// Symbol: ?DDX_CBIndex@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_CBIndex__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangePosition(pDX, nIDC, *pv, CB_GETCURSEL, CB_SETCURSEL);
}
// Symbol: ?DDX_CBString@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_CBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeComboText(pDX, nIDC, *static_cast<CString*>(pv), Match::Prefix);
}
// Symbol: ?DDX_CBStringExact@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_CBStringExact__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeComboText(pDX, nIDC, *static_cast<CString*>(pv), Match::Exact);
}
// Symbol: ?DDX_Check@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_Check__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangeCheck(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Control@@YAXPEAVCDataExchange@@HAEAVCWnd@@@Z
extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void* pDX, int nIDC, void* pv) {
    ExchangeControl(pDX, nIDC, *static_cast<CWnd*>(pv));
}
// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAU_FILETIME@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAU_FILETIME___Z(void* pDX, int nIDC, void* pv) {
    ExchangeDate<FILETIME>(pDX, nIDC, pv);
}
// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAVCOleDateTime@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAVCOleDateTime_ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeDate<DateTime>(pDX, nIDC, pv);
}
// Symbol: ?DDX_DateTimeCtrl@@YAXPEAVCDataExchange@@HAEAVCTime@ATL@@@Z
extern "C" void MS_ABI impl__DDX_DateTimeCtrl__YAXPEAVCDataExchange__HAEAVCTime_ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeDate<Time>(pDX, nIDC, pv);
}
// Symbol: ?DDX_FieldCBIndex@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldCBIndex__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    ExchangeFieldIndex(pDX, nIDC, *pv, pRs, CB_GETCURSEL, CB_SETCURSEL);
}
// Symbol: ?DDX_FieldCBString@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldCBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCRecordset___Z(void* pDX, int nIDC, void* pv, void* pRs) {
    ExchangeFieldCombo(pDX, nIDC, *static_cast<CString*>(pv), pRs, Match::Prefix);
}
// Symbol: ?DDX_FieldCBStringExact@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldCBStringExact__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCRecordset___Z(void* pDX, int nIDC, void* pv, void* pRs) {
    ExchangeFieldCombo(pDX, nIDC, *static_cast<CString*>(pv), pRs, Match::Exact);
}
// Symbol: ?DDX_FieldCheck@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldCheck__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    auto& records = Records(pRs);
    if (!Exchange(pDX).m_bSaveAndValidate) {
        Exchange(pDX).PrepareCtrl(nIDC);
        if (!HasValue(records, pv)) *pv = BST_INDETERMINATE;
        ExchangeCheck(pDX, nIDC, *pv);
        return;
    }
    ExchangeCheck(pDX, nIDC, *pv);
    if (*pv != BST_INDETERMINATE) return;
    if (records.IsFieldNullable(pv)) records.SetFieldNull(pv);
    else *pv = BST_UNCHECKED;
}
// Symbol: ?DDX_FieldLBIndex@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldLBIndex__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    ExchangeFieldIndex(pDX, nIDC, *pv, pRs, LB_GETCURSEL, LB_SETCURSEL);
}
// Symbol: ?DDX_FieldLBString@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldLBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCRecordset___Z(void* pDX, int nIDC, void* pv, void* pRs) {
    ExchangeFieldList(pDX, nIDC, *static_cast<CString*>(pv), pRs, Match::Prefix);
}
// Symbol: ?DDX_FieldLBStringExact@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldLBStringExact__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCRecordset___Z(void* pDX, int nIDC, void* pv, void* pRs) {
    ExchangeFieldList(pDX, nIDC, *static_cast<CString*>(pv), pRs, Match::Exact);
}
// Symbol: ?DDX_FieldRadio@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldRadio__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    auto& records = Records(pRs);
    if (!Exchange(pDX).m_bSaveAndValidate) {
        if (!HasValue(records, pv)) *pv = -1;
        ExchangeRadio(pDX, nIDC, *pv);
        return;
    }
    ExchangeRadio(pDX, nIDC, *pv);
    const bool null = *pv == -1;
    if (null && !records.IsFieldNullable(pv)) impl__AfxFailRadio__YAXPEAVCDataExchange___Z(pDX);
    records.SetFieldNull(pv, null);
}
// Symbol: ?DDX_FieldScroll@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldScroll__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    int none = 0;
    const bool useNone = !Exchange(pDX).m_bSaveAndValidate && !HasValue(Records(pRs), pv);
    ExchangeScroll(pDX, nIDC, useNone ? none : *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAEPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAEPEAVCRecordset___Z(void* pDX, int nIDC, unsigned char* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAHPEAVCRecordset___Z(void* pDX, int nIDC, int* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAIPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAIPEAVCRecordset___Z(void* pDX, int nIDC, unsigned int* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAJPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAJPEAVCRecordset___Z(void* pDX, int nIDC, long* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAKPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAKPEAVCRecordset___Z(void* pDX, int nIDC, unsigned long* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAMPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAMPEAVCRecordset___Z(void* pDX, int nIDC, float* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeReal(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEANPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEANPEAVCRecordset___Z(void* pDX, int nIDC, double* pv, void* pRs) {
    if (!ExchangeNullField(pDX, nIDC, pv, pRs)) ExchangeReal(pDX, nIDC, *pv);
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCRecordset___Z(void* pDX, int nIDC, void* pv, void* pRs) {
    auto& value = *static_cast<CString*>(pv);
    if (Exchange(pDX).m_bSaveAndValidate) {
        CString text;
        ExchangeText(pDX, nIDC, text);
        SaveFieldText(Exchange(pDX), value, text, Records(pRs));
    } else if (!ShowDeletedText(pDX, nIDC, pRs)) {
        ExchangeText(pDX, nIDC, value);
    }
}
// Symbol: ?DDX_FieldText@@YAXPEAVCDataExchange@@HPEA_WHPEAVCRecordset@@@Z
extern "C" void MS_ABI impl__DDX_FieldText__YAXPEAVCDataExchange__HPEA_WHPEAVCRecordset___Z(void* pDX, int nIDC, wchar_t* pv, int n, void* pRs) {
    if (!Exchange(pDX).m_bSaveAndValidate && ShowDeletedText(pDX, nIDC, pRs)) return;
    ExchangeText(pDX, nIDC, pv, n);
    if (!Exchange(pDX).m_bSaveAndValidate) return;
    const BOOL null = !*pv && Records(pRs).IsFieldNullable(pv);
    Records(pRs).SetFieldNull(pv, null);
}
// Symbol: ?DDX_IPAddress@@YAXPEAVCDataExchange@@HAEAK@Z
extern "C" void MS_ABI impl__DDX_IPAddress__YAXPEAVCDataExchange__HAEAK_Z(void* pDX, int nIDC, unsigned long* pv) {
    auto& exchange = Exchange(pDX);
    const HWND control = exchange.PrepareCtrl(nIDC);
    if (exchange.m_bSaveAndValidate) ::SendMessageW(control, IPM_GETADDRESS, 0, reinterpret_cast<LPARAM>(pv));
    else ::SendMessageW(control, IPM_SETADDRESS, 0, static_cast<LPARAM>(*pv));
}
// Symbol: ?DDX_LBIndex@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_LBIndex__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangePosition(pDX, nIDC, *pv, LB_GETCURSEL, LB_SETCURSEL);
}
// Symbol: ?DDX_LBString@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_LBString__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeListText(pDX, nIDC, *static_cast<CString*>(pv), Match::Prefix);
}
// Symbol: ?DDX_LBStringExact@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_LBStringExact__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeListText(pDX, nIDC, *static_cast<CString*>(pv), Match::Exact);
}
// Symbol: ?DDX_MonthCalCtrl@@YAXPEAVCDataExchange@@HAEAU_FILETIME@@@Z
extern "C" void MS_ABI impl__DDX_MonthCalCtrl__YAXPEAVCDataExchange__HAEAU_FILETIME___Z(void* pDX, int nIDC, void* pv) {
    ExchangeMonth<FILETIME>(pDX, nIDC, pv);
}
// Symbol: ?DDX_MonthCalCtrl@@YAXPEAVCDataExchange@@HAEAVCOleDateTime@ATL@@@Z
extern "C" void MS_ABI impl__DDX_MonthCalCtrl__YAXPEAVCDataExchange__HAEAVCOleDateTime_ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeMonth<DateTime>(pDX, nIDC, pv);
}
// Symbol: ?DDX_MonthCalCtrl@@YAXPEAVCDataExchange@@HAEAVCTime@ATL@@@Z
extern "C" void MS_ABI impl__DDX_MonthCalCtrl__YAXPEAVCDataExchange__HAEAVCTime_ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeMonth<Time>(pDX, nIDC, pv);
}
// Symbol: ?DDX_Radio@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_Radio__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangeRadio(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Scroll@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_Scroll__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangeScroll(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Slider@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_Slider__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangePosition(pDX, nIDC, *pv, TBM_GETPOS, TBM_SETPOS);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAE@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAE_Z(void* pDX, int nIDC, unsigned char* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAF@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAF_Z(void* pDX, int nIDC, short* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAH@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAH_Z(void* pDX, int nIDC, int* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAI@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAI_Z(void* pDX, int nIDC, unsigned int* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAJ@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAJ_Z(void* pDX, int nIDC, long* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAK@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAK_Z(void* pDX, int nIDC, unsigned long* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAM@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAM_Z(void* pDX, int nIDC, float* pv) {
    ExchangeReal(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAN@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAN_Z(void* pDX, int nIDC, double* pv) {
    ExchangeReal(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* pDX, int nIDC, void* pv) {
    ExchangeText(pDX, nIDC, *static_cast<CString*>(pv));
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEA_J@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEA_J_Z(void* pDX, int nIDC, long long* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HAEA_K@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEA_K_Z(void* pDX, int nIDC, unsigned long long* pv) {
    ExchangeInteger(pDX, nIDC, *pv);
}
// Symbol: ?DDX_Text@@YAXPEAVCDataExchange@@HPEA_WH@Z
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HPEA_WH_Z(void* pDX, int nIDC, wchar_t* pv, int n) {
    ExchangeText(pDX, nIDC, pv, n);
}
