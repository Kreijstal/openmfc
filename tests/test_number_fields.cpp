// DDX and DDV functions for numbers, texts, controls and recordset fields: what a
// dialog accepts, how it complains, and where the user continues after a mistake.
#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>
#include <afxdtctl.h>
#include <afxext.h>
#include <afxdisp.h>
#include <afxtempl.h>

#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace {
int checks = 0;
int failures = 0;

void Check(bool passed, const char* text, int line) {
    ++checks;
    if (passed) return;
    ++failures;
    std::printf("line %d: %s\n", line, text);
}
#define CHECK(...) Check((__VA_ARGS__), #__VA_ARGS__, __LINE__)

// Answers the message boxes and remembers the last one.
class Application : public CWinApp {
public:
    int DoMessageBox(LPCTSTR text, UINT type, UINT help) override {
        ++boxes;
        lastText = text ? text : L"";
        lastType = type;
        lastHelp = help;
        return answer;
    }
    int boxes = 0;
    int answer = IDOK;
    CString lastText;
    UINT lastType = 0, lastHelp = 0;
} application;

enum Item { Number = 100, Other, CheckBox, FirstRadio = 110, NoRadio, SecondRadio, ListBox = 120, Combo = 130, DropList,
            Scroll = 140, Slider, Date, Month };

class Template {
public:
    Template() {
        Long(WS_POPUP | WS_CAPTION | WS_VISIBLE | DS_SETFONT);
        Long(0);
        words.push_back(0);                 // number of items
        for (const WORD value : {10, 10, 220, 220, 0, 0}) words.push_back(value);
        Text(L"Fields");
        words.push_back(8);
        Text(L"MS Shell Dlg");
    }
    void Add(int id, const wchar_t* type, DWORD style = 0) {
        if (words.size() % 2) words.push_back(0);
        Long(style | WS_CHILD | WS_VISIBLE);
        Long(0);
        const WORD row = words[4]++;
        for (const int value : {5 + row % 2 * 105, 5 + row / 2 * 22, 100, 20, id}) words.push_back(static_cast<WORD>(value));
        Text(type);
        Text(L"");
        words.push_back(0);
    }
    const DLGTEMPLATE* Get() const { return reinterpret_cast<const DLGTEMPLATE*>(words.data()); }

private:
    void Long(DWORD value) {
        words.push_back(LOWORD(value));
        words.push_back(HIWORD(value));
    }
    void Text(const wchar_t* text) {
        do words.push_back(*text);
        while (*text++);
    }
    std::vector<WORD> words;
};

class Dialog : public CDialog {
public:
    void DoDataExchange(CDataExchange* exchange) override {
        if (fields) fields(exchange);
    }
    std::function<void(CDataExchange*)> fields;
} dialog;

HWND Control(int id) { return ::GetDlgItem(dialog.m_hWnd, id); }

CString TextOf(int id) {
    CString text;
    dialog.GetDlgItemText(id, text);
    return text;
}

bool Exchange(bool save, std::function<void(CDataExchange*)> fields) {
    dialog.fields = std::move(fields);
    application.boxes = 0;
    const BOOL done = dialog.UpdateData(save);
    dialog.fields = nullptr;
    return done != FALSE;
}

template<class Function>
bool Rejects(Function function, UINT prompt, UINT type) {
    ::SetFocus(Control(Other));
    return !Exchange(true, function) && application.boxes == 1 && application.lastHelp == prompt &&
           application.lastType == type && !application.lastText.IsEmpty();
}

template<class Value>
bool Reads(const wchar_t* text, Value expected) {
    dialog.SetDlgItemText(Number, text);
    Value value = 77;
    return Exchange(true, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, value); }) && value == expected &&
           application.boxes == 0;
}

// The variable keeps its value. The user is back in the field with its text selected.
template<class Value>
bool Refuses(const wchar_t* text, UINT prompt) {
    dialog.SetDlgItemText(Number, text);
    Value value = 77;
    if (!Rejects([&](CDataExchange* exchange) { DDX_Text(exchange, Number, value); }, prompt, 0)) return false;
    DWORD first = 1, last = 0;
    ::SendMessage(Control(Number), EM_GETSEL, reinterpret_cast<WPARAM>(&first), reinterpret_cast<LPARAM>(&last));
    return value == 77 && ::GetFocus() == Control(Number) && first == 0 && last == ::wcslen(text);
}

template<class Value>
CString Shown(Value value) {
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, value); }));
    return TextOf(Number);
}

template<class Value>
void TestNoNumber(UINT prompt) {
    for (const wchar_t* text : {L"", L" ", L"abc", L"-", L"+", L"- 5", L"--5", L"x5", L"$5"}) CHECK(Refuses<Value>(text, prompt));
    CHECK(Reads<Value>(L"12", 12));
    CHECK(Reads<Value>(L"  12 ", 12));
    CHECK(Reads<Value>(L"\t+12\t", 12));
    CHECK(Reads<Value>(L"12abc", 12));
    CHECK(Reads<Value>(L"0012", 12));
}

void TestNumbers() {
    TestNoNumber<BYTE>(AFX_IDP_PARSE_BYTE);
    TestNoNumber<short>(AFX_IDP_PARSE_INT);
    TestNoNumber<int>(AFX_IDP_PARSE_INT);
    TestNoNumber<long>(AFX_IDP_PARSE_INT);
    TestNoNumber<LONGLONG>(AFX_IDP_PARSE_INT);
    TestNoNumber<UINT>(AFX_IDP_PARSE_UINT);
    TestNoNumber<DWORD>(AFX_IDP_PARSE_UINT);
    TestNoNumber<ULONGLONG>(AFX_IDP_PARSE_UINT);
    TestNoNumber<float>(AFX_IDP_PARSE_REAL);
    TestNoNumber<double>(AFX_IDP_PARSE_REAL);

    CHECK(Reads<BYTE>(L"255", 255) && Refuses<BYTE>(L"256", AFX_IDP_PARSE_BYTE) && Refuses<BYTE>(L"70000", AFX_IDP_PARSE_BYTE));
    CHECK(Reads<short>(L"-32768", SHRT_MIN) && Reads<short>(L"32768", SHRT_MIN));
    CHECK(Reads<int>(L"-2147483648", INT_MIN) && Reads<int>(L"99999999999", 1215752191));
    CHECK(Reads<UINT>(L"4294967295", UINT_MAX) && Reads<UINT>(L"-1", UINT_MAX));
    CHECK(Reads<LONGLONG>(L"-9223372036854775808", LLONG_MIN) && Reads<LONGLONG>(L"99999999999", 99999999999));
    CHECK(Reads<ULONGLONG>(L"18446744073709551615", ULLONG_MAX));
    CHECK(Reads<int>(L"1.9", 1) && Refuses<int>(L".9", AFX_IDP_PARSE_INT) && Reads<int>(L"0x10", 0));
    CHECK(Reads<double>(L"1.5", 1.5) && Reads<double>(L".5", .5) && Reads<double>(L"-2e3", -2000.) && Reads<float>(L"0.25", .25f));
    CHECK(Refuses<double>(L"2e", AFX_IDP_PARSE_REAL) && Refuses<float>(L"3E+", AFX_IDP_PARSE_REAL));

    CHECK(Shown(BYTE(255)) == L"255" && Shown(short(-5)) == L"-5" && Shown(INT_MIN) == L"-2147483648");
    CHECK(Shown(UINT_MAX) == L"4294967295" && Shown(LLONG_MIN) == L"-9223372036854775808" && Shown(ULLONG_MAX) == L"18446744073709551615");
    CHECK(Shown(1.5) == L"1.5" && Shown(1. / 3) == L"0.333333333333333" && Shown(1.f / 3) == L"0.333333" && Shown(0.) == L"0");
    CHECK(Shown(1234565.f) == L"1.23457e+06");          // a half is rounded up
    CHECK(Shown(-1e-5) == L"-1e-05" && Shown(0.0001) == L"0.0001" && Shown(0.012) == L"0.012" && Shown(1e15) == L"1e+15");
    CHECK(Shown(100.) == L"100" && Shown(-0.) == L"-0" && Shown(1e100) == L"1e+100" && Shown(999999.5f) == L"1e+06" && Shown(-123456.f) == L"-123456");
}

// The text of the prompt is translated, the numbers in it are not.
template<class Function>
bool RejectsRange(Function function, UINT prompt, const wchar_t* first, const wchar_t* last) {
    return Rejects(function, prompt, MB_ICONEXCLAMATION) && application.lastText.Find(first) >= 0 && application.lastText.Find(last) >= 0;
}

template<class Value, class Function>
void TestRange(Function validate, UINT prompt) {
    const auto field = [validate](Value value) {
        return [validate, value](CDataExchange* exchange) {
            exchange->PrepareEditCtrl(Number);
            validate(exchange, value, Value(17), Value(42));
        };
    };
    CHECK(Exchange(true, field(17)) && Exchange(true, field(30)) && Exchange(true, field(42)) && application.boxes == 0);
    CHECK(RejectsRange(field(16), prompt, L"17", L"42") && ::GetFocus() == Control(Number));
    CHECK(RejectsRange(field(43), prompt, L"17", L"42"));
    CHECK(Exchange(false, field(5)) && application.boxes == 0);      // the program may show anything
}

void TestRanges() {
    TestRange<BYTE>(DDV_MinMaxByte, AFX_IDP_PARSE_INT_RANGE);
    TestRange<short>(DDV_MinMaxShort, AFX_IDP_PARSE_INT_RANGE);
    TestRange<int>(DDV_MinMaxInt, AFX_IDP_PARSE_INT_RANGE);
    TestRange<long>(DDV_MinMaxLong, AFX_IDP_PARSE_INT_RANGE);
    TestRange<UINT>(DDV_MinMaxUInt, AFX_IDP_PARSE_INT_RANGE);
    TestRange<DWORD>(DDV_MinMaxDWord, AFX_IDP_PARSE_INT_RANGE);
    TestRange<LONGLONG>(DDV_MinMaxLongLong, AFX_IDP_PARSE_INT_RANGE);
    TestRange<ULONGLONG>(DDV_MinMaxULongLong, AFX_IDP_PARSE_INT_RANGE);
    TestRange<float>(DDV_MinMaxFloat, AFX_IDP_PARSE_REAL_RANGE);
    TestRange<double>(DDV_MinMaxDouble, AFX_IDP_PARSE_REAL_RANGE);
    CHECK(RejectsRange([](CDataExchange* exchange) { DDV_MinMaxInt(exchange, 0, INT_MIN, -1); }, AFX_IDP_PARSE_INT_RANGE,
                       L"-2147483648", L"-1"));
    CHECK(Exchange(true, [](CDataExchange* exchange) { DDV_MinMaxDouble(exchange, NAN, 0, 1); }));

    // The slider keeps its range by itself.
    ::SendMessage(Control(Slider), TBM_SETRANGE, FALSE, MAKELONG(0, 100));
    int position = 50;
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Slider(exchange, Slider, position); DDV_MinMaxSlider(exchange, position, 3, 9); }));
    CHECK(::SendMessage(Control(Slider), TBM_GETRANGEMAX, 0, 0) == 100);
    position = 5;
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Slider(exchange, Slider, position); DDV_MinMaxSlider(exchange, position, 3, 9); }));
    CHECK(::SendMessage(Control(Slider), TBM_GETRANGEMIN, 0, 0) == 3 && ::SendMessage(Control(Slider), TBM_GETRANGEMAX, 0, 0) == 9);
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_Slider(exchange, Slider, position); DDV_MinMaxSlider(exchange, position, 3, 9); }) && position == 5);
}

void TestTexts() {
    CString text = L"five5";
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); DDV_MaxChars(exchange, text, 5); }));
    CHECK(TextOf(Number) == L"five5" && ::SendMessage(Control(Number), EM_GETLIMITTEXT, 0, 0) == 5);
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); DDV_MaxChars(exchange, text, 5); }));
    CHECK(Rejects([&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); DDV_MaxChars(exchange, text, 4); },
                  AFX_IDP_PARSE_STRING_SIZE, MB_ICONEXCLAMATION) && application.lastText.Find(L'4') >= 0);
    ::SendMessage(Control(Number), EM_LIMITTEXT, 0, 0);

    wchar_t buffer[8] = L"";
    dialog.SetDlgItemText(Number, L"0123456789");
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, buffer, 8); }) && ::wcscmp(buffer, L"0123456") == 0);
    text = CString(L'x', 5000);
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); }));
    text.Empty();
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); }) && text.GetLength() == 5000);
    dialog.SetDlgItemText(Number, L"");
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_Text(exchange, Number, text); }) && text.IsEmpty());
}

template<class Function>
int Saved(Function function) {
    int value = 77;
    CHECK(Exchange(true, [&](CDataExchange* exchange) { function(exchange, value); }));
    return value;
}

void TestControls() {
    const auto check = [](CDataExchange* exchange, int& value) { DDX_Check(exchange, CheckBox, value); };
    for (int value : {BST_CHECKED, BST_INDETERMINATE, BST_UNCHECKED}) {
        const int expected = value;
        CHECK(Exchange(false, [&](CDataExchange* exchange) { check(exchange, value); }) && Saved(check) == expected);
    }
    for (int value : {-1, 3}) CHECK(Exchange(false, [&](CDataExchange* exchange) { check(exchange, value); }) && value == 0 && Saved(check) == 0);

    // Only radio buttons count.
    const auto radio = [](CDataExchange* exchange, int& value) { DDX_Radio(exchange, FirstRadio, value); };
    for (int value : {0, 1, -1}) CHECK(Exchange(false, [&](CDataExchange* exchange) { radio(exchange, value); }) && Saved(radio) == value);
    int second = 1;
    CHECK(Exchange(false, [&](CDataExchange* exchange) { radio(exchange, second); }));
    CHECK(::SendMessage(Control(SecondRadio), BM_GETCHECK, 0, 0) == BST_CHECKED);

    for (const wchar_t* item : {L"alpha", L"beta", L"gamma"}) {
        ::SendMessage(Control(ListBox), LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item));
        for (const int id : {Combo, DropList}) ::SendMessage(Control(id), CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item));
    }
    const auto list = [](CDataExchange* exchange, int& value) { DDX_LBIndex(exchange, ListBox, value); };
    const auto combo = [](CDataExchange* exchange, int& value) { DDX_CBIndex(exchange, DropList, value); };
    for (int value : {2, -1, 0}) {
        CHECK(Exchange(false, [&](CDataExchange* exchange) { list(exchange, value); combo(exchange, value); }));
        CHECK(Saved(list) == value && Saved(combo) == value);
    }

    CString text = L"be";
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_LBString(exchange, ListBox, text); DDX_CBString(exchange, DropList, text); }));
    CHECK(Saved(list) == 1 && Saved(combo) == 1);
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_LBString(exchange, ListBox, text); }) && text == L"beta");
    text = L"gam";
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_LBStringExact(exchange, ListBox, text); DDX_CBStringExact(exchange, DropList, text); }));
    CHECK(Saved(list) == 1 && Saved(combo) == 1);       // no such item
    text = L"new";
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_CBString(exchange, Combo, text); }) && TextOf(Combo) == L"new");
    text.Empty();
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_CBString(exchange, Combo, text); }) && text == L"new");
    ::SendMessage(Control(ListBox), LB_SETCURSEL, static_cast<WPARAM>(-1), 0);
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_LBString(exchange, ListBox, text); }) && text.IsEmpty());

    ::SetScrollRange(Control(Scroll), SB_CTL, 0, 50, FALSE);
    int position = 20;
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_Scroll(exchange, Scroll, position); }));
    CHECK(Saved([](CDataExchange* exchange, int& value) { DDX_Scroll(exchange, Scroll, value); }) == 20);

    // A field without a control is a mistake of the program.
    CDataExchange missing(&dialog, TRUE);
    bool thrown = false;
    try {
        DDX_Check(&missing, 999, position);
    } catch (CNotSupportedException* error) {
        error->Delete();
        thrown = true;
    }
    CHECK(thrown);
}

void TestDates() {
    const COleDateTime moment(2021, 5, 6, 7, 8, 9);
    COleDateTime date = moment;
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_DateTimeCtrl(exchange, Date, date); DDX_MonthCalCtrl(exchange, Month, date); }));
    CTime time;
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_DateTimeCtrl(exchange, Date, time); }));
    CHECK(time == CTime(2021, 5, 6, 7, 8, 9));
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_MonthCalCtrl(exchange, Month, date); }));
    CHECK(date.GetStatus() == COleDateTime::valid && date == COleDateTime(2021, 5, 6, 0, 0, 0));

    // A date that the user has switched off.
    date.SetStatus(COleDateTime::null);
    CHECK(Exchange(false, [&](CDataExchange* exchange) { DDX_DateTimeCtrl(exchange, Date, date); }));
    date = moment;
    CHECK(Exchange(true, [&](CDataExchange* exchange) { DDX_DateTimeCtrl(exchange, Date, date); }) && date.GetStatus() == COleDateTime::null);
}

void TestMessageBox() {
    application.boxes = 0;
    application.answer = IDNO;
    CHECK(AfxMessageBox(12345u, MB_YESNO) == IDNO && application.boxes == 1);     // there is no such text
    CHECK(application.lastText.IsEmpty() && application.lastType == MB_YESNO && application.lastHelp == 12345);
    CHECK(AfxMessageBox(AFX_IDP_PARSE_INT, MB_YESNO, 7) == IDNO && application.lastHelp == 7 && !application.lastText.IsEmpty());
}

void TestHash() {
    CHECK(HashKey<LPCWSTR>(L"") == 2166136261u && HashKey<LPCSTR>("a") == HashKey<LPCWSTR>(L"a"));
    CHECK(HashKey<LPCWSTR>(L"abc") == 1134309195u);
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    wchar_t commandLine[] = L"";
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, commandLine, SW_SHOW));
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES | ICC_DATE_CLASSES};
    ::InitCommonControlsEx(&controls);

    Template form;
    form.Add(Number, L"EDIT", WS_TABSTOP | ES_AUTOHSCROLL);
    form.Add(Other, L"EDIT", WS_TABSTOP | ES_AUTOHSCROLL);
    form.Add(CheckBox, L"BUTTON", WS_TABSTOP | BS_AUTO3STATE);
    form.Add(FirstRadio, L"BUTTON", WS_TABSTOP | WS_GROUP | BS_AUTORADIOBUTTON);
    form.Add(NoRadio, L"STATIC");
    form.Add(SecondRadio, L"BUTTON", BS_AUTORADIOBUTTON);
    form.Add(ListBox, L"LISTBOX", WS_TABSTOP | WS_GROUP);
    form.Add(Combo, L"COMBOBOX", WS_TABSTOP | CBS_DROPDOWN);
    form.Add(DropList, L"COMBOBOX", WS_TABSTOP | CBS_DROPDOWNLIST);
    form.Add(Scroll, L"SCROLLBAR", SBS_HORZ);
    form.Add(Slider, TRACKBAR_CLASS);
    form.Add(Date, DATETIMEPICK_CLASS, DTS_SHOWNONE);
    form.Add(Month, MONTHCAL_CLASS);
    CHECK(dialog.CreateIndirect(form.Get()));

    TestNumbers();
    TestRanges();
    TestTexts();
    TestControls();
    TestDates();
    TestMessageBox();
    TestHash();
    dialog.DestroyWindow();
    std::printf("number fields: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
