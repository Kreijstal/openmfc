// CMFCMaskedEdit: masks, templates, typing, moving, the clipboard and the text a program
// reads and writes. Runs against either library.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxmaskededit.h>

#include <cstdio>
#include <cstring>
#include <cwchar>
#include <string>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinApp {} app;

class Edit : public CMFCMaskedEdit {
public:
    Edit() { EnableGetMaskedCharsOnly(FALSE); }
    using CMFCMaskedEdit::GetMaskedValue;
    using CMFCMaskedEdit::GetValue;
    using CMFCMaskedEdit::OnInitControl;
    using CMFCMaskedEdit::SetValue;

    BOOL IsMaskedChar(TCHAR value, TCHAR mask) const override {
        ++asked;
        return mask == L'x' ? value == L'x' : CMFCMaskedEdit::IsMaskedChar(value, mask);
    }

    void Create(CWnd& parent, const wchar_t* text = nullptr) {
        CHECK(CWnd::Create(L"EDIT", nullptr, WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, CRect(5, 5, 300, 30), &parent, 7));
        if (text) SetWindowText(text);
    }
    void Type(const char* text) {
        for (; *text; ++text) SendMessage(WM_CHAR, static_cast<BYTE>(*text), 1);
    }
    void Press(UINT key, bool shift = false, bool control = false) {
        BYTE keys[256]{};
        if (shift) keys[VK_SHIFT] = keys[VK_LSHIFT] = 0x80;
        if (control) keys[VK_CONTROL] = keys[VK_LCONTROL] = 0x80;
        ::SetKeyboardState(keys);
        SendMessage(WM_KEYDOWN, key, 1);
        std::memset(keys, 0, sizeof(keys));
        ::SetKeyboardState(keys);
    }
    // The text on the screen, the value of the class and the selection.
    bool Is(const wchar_t* text, int begin, int end) {
        wchar_t shown[100] = L"";
        DefWindowProc(WM_GETTEXT, 100, reinterpret_cast<LPARAM>(shown));
        int first, last;
        GetSel(first, last);
        return std::wcscmp(shown, text) == 0 && GetValue() == text && first == begin && last == end;
    }
    CString Text() const {
        CString text;
        GetWindowText(text);
        return text;
    }
    mutable int asked = 0;
};

void Phone(Edit& edit, CWnd& parent, const wchar_t* text = L"(425) 555-0187") {
    edit.EnableMask(L" ddd  ddd dddd", L"(___) ___-____", L' ');
    edit.Create(parent, text);
}

void CheckMasks() {
    Edit edit;
    const struct { wchar_t mask; const wchar_t* yes; const wchar_t* no; } kinds[] = {
        {L'D', L"09", L" a-"}, {L'd', L"09 \t", L"a-"}, {L'+', L"+- ", L"1a"}, {L'C', L"aZ\xe9", L" 1"},
        {L'c', L"aZ ", L"1-"}, {L'A', L"aZ9", L" -"}, {L'a', L"aZ9 ", L"-_"}, {L'*', L"a9 -_", L"\t\x5"}, {L'?', L"", L"?a1 "},
    };
    for (const auto& kind : kinds) {
        for (const wchar_t* c = kind.yes; *c; ++c) CHECK(edit.IsMaskedChar(*c, kind.mask));
        for (const wchar_t* c = kind.no; *c; ++c) CHECK(!edit.IsMaskedChar(*c, kind.mask));
    }
}

void CheckValue() {
    Edit edit;
    edit.EnableMask(L"  aa aa", L"0x__-__", L'_', L"12ab");
    CHECK(edit.GetValue() == L"0x__-__");
    CHECK(edit.SetValue(L"0x1", TRUE) && edit.GetValue() == L"0x1_-__");
    CHECK(edit.GetMaskedValue() == L"1___" && edit.GetMaskedValue(FALSE) == L"1");
    CHECK(!edit.SetValue(L"0y1", TRUE) && !edit.SetValue(L"0x9", TRUE) && !edit.SetValue(L"0x12-12-", TRUE));
    CHECK(edit.GetValue() == L"0x1_-__");
    CHECK(edit.SetValue(L"1_ab", FALSE) && edit.GetValue() == L"0x1_-ab" && !edit.SetValue(L"12ab1", FALSE));
    // Valid characters are looked up at the index in the text.
    CHECK(edit.SetValue(L"99", FALSE) && !edit.SetValue(L"119", FALSE));
    CHECK(edit.SetValue(L"", TRUE) && edit.GetValue() == L"0x__-__");
    edit.DisableMask();
    CHECK(edit.SetValue(L"1221", TRUE) && !edit.SetValue(L"13", TRUE) && edit.GetMaskedValue() == L"1221");
    edit.SetValidChars();
    CHECK(edit.SetValue(L"13", TRUE));
}

void CheckText(CWnd& parent) {
    Edit edit;
    Phone(edit, parent);
    CHECK(edit.Is(L"(425) 555-0187", 0, 0) && edit.Text() == L"(425) 555-0187");
    edit.EnableGetMaskedCharsOnly();
    CHECK(edit.Text() == L"4255550187" && edit.SendMessage(WM_GETTEXTLENGTH) == 10);
    wchar_t buffer[20];
    std::wmemset(buffer, L'@', 20);
    CHECK(edit.GetWindowText(buffer, 4) == 8 && std::wmemcmp(buffer, L"4255@", 5) == 0);
    CHECK(edit.GetWindowText(buffer, 20) == 20 && std::wcscmp(buffer, L"4255550187") == 0);
    edit.SetWindowText(L"4255550187");
    edit.SetWindowText(L"(425) 555-018x");
    CHECK(edit.Is(L"(425) 555-0187", 0, 0));
    edit.EnableSetMaskedCharsOnly();
    edit.SetWindowText(L"123");
    CHECK(edit.Is(L"(123)    -    ", 0, 0));
    edit.SetWindowText(L"(12");
    CHECK(edit.Is(L"(123)    -    ", 0, 0));
    edit.SetWindowText(L"");
    CHECK(edit.Is(L"(   )    -    ", 0, 0));
}

void CheckTyping(CWnd& parent) {
    Edit edit;
    Phone(edit, parent, L"");
    edit.Type("1");
    CHECK(edit.Is(L"(   )    -    ", 1, 4));    // not in a group: only selects one
    edit.Type("425");
    CHECK(edit.Is(L"(425)    -    ", 2, 2) || edit.Is(L"(425)    -    ", 6, 6));
    edit.Type("5x55");
    CHECK(edit.Is(L"(425) 555-    ", 10, 10));
    edit.Type("01879");
    CHECK(edit.Is(L"(425) 555-0187", 14, 14));
    edit.SetSel(6, 8);
    edit.Type("9");
    CHECK(edit.Is(L"(425) 95 -0187", 7, 7));
    edit.SetSel(3, 7);
    edit.Type("9");
    CHECK(edit.Is(L"(425) 95 -0187", 1, 4));
    edit.Type("\b");                            // the key has done it
    CHECK(edit.Is(L"(425) 95 -0187", 1, 4));

    Edit mixed;
    mixed.EnableMask(L"ddcx", L"____", L'.');
    mixed.Create(parent, L"12ax");
    mixed.SetSel(0, 3);
    mixed.Type("7");
    CHECK(mixed.Is(L"12ax", 0, 2));             // different kinds do not mix
    mixed.Type("7");
    CHECK(mixed.Is(L"7.ax", 1, 1));
    mixed.SetSel(3, 3);
    mixed.Type("yx");
    CHECK(mixed.Is(L"7.ax", 4, 4));

    Edit upper;
    upper.EnableMask(L"CC", L"__");
    upper.Create(parent, L"");
    upper.ModifyStyle(0, ES_UPPERCASE);
    upper.Type("ab");
    CHECK(upper.GetValue() == L"AB");

    Edit plain;
    plain.SetValidChars(L"123");
    plain.Create(parent, L"");
    plain.Type("142");
    CHECK(plain.Is(L"12", 2, 2));
}

void CheckDeleting(CWnd& parent) {
    Edit edit;
    Phone(edit, parent);
    edit.SetSel(10, 10);
    edit.Press(VK_DELETE);
    CHECK(edit.Is(L"(425) 555-187 ", 10, 10));
    edit.Press(VK_BACK);
    CHECK(edit.Is(L"(425) 555-187 ", 9, 9));
    edit.Press(VK_BACK);
    CHECK(edit.Is(L"(425) 55 -187 ", 8, 8));
    edit.SetSel(1, 3);
    edit.Press(VK_DELETE);
    CHECK(edit.Is(L"(5  ) 55 -187 ", 1, 1));
    edit.Press(VK_BACK);
    CHECK(edit.Is(L"(5  ) 55 -187 ", 1, 1));
    edit.SetSel(0, 14);
    edit.Press(VK_DELETE);
    CHECK(edit.Is(L"(5  ) 55 -187 ", 1, 4));
    edit.Press(VK_INSERT);
    CHECK(edit.Is(L"(5  ) 55 -187 ", 1, 4));

    // The characters that stay are checked if the group goes on with another kind.
    Edit mixed;
    mixed.EnableMask(L"dcdd", L"____", L' ');
    mixed.Create(parent, L"1a22");
    mixed.SetSel(0, 0);
    mixed.asked = 0;
    mixed.Press(VK_DELETE);
    CHECK(mixed.Is(L" a22", 0, 0) && mixed.asked == 3);
    mixed.SetSel(2, 2);
    mixed.asked = 0;
    mixed.Press(VK_DELETE);
    CHECK(mixed.Is(L" a2 ", 2, 2) && mixed.asked == 0);
}

void CheckMoving(CWnd& parent) {
    Edit edit;
    Phone(edit, parent);
    const struct { UINT key; bool shift, control; int begin, end, newBegin, newEnd; } moves[] = {
        {VK_HOME, false, false, 0, 0, 1, 1}, {VK_HOME, false, false, 8, 12, 6, 6}, {VK_END, false, false, 5, 5, 9, 9},
        {VK_LEFT, false, false, 6, 6, 4, 4}, {VK_LEFT, false, false, 6, 8, 6, 6}, {VK_LEFT, false, false, 1, 1, 1, 1},
        {VK_UP, false, false, 3, 3, 2, 2}, {VK_RIGHT, false, false, 4, 4, 6, 6}, {VK_RIGHT, false, false, 1, 4, 4, 4},
        {VK_DOWN, false, false, 14, 14, 14, 14}, {VK_LEFT, true, false, 6, 7, 6, 7}, {VK_LEFT, true, false, 8, 9, 7, 9},
        {VK_RIGHT, true, false, 7, 9, 7, 9}, {VK_RIGHT, true, false, 7, 8, 7, 9}, {VK_LEFT, false, true, 10, 14, 6, 9},
        {VK_LEFT, false, true, 1, 1, 1, 4}, {VK_RIGHT, false, true, 2, 4, 6, 9}, {VK_RIGHT, false, true, 14, 14, 10, 14},
        {VK_RIGHT, true, true, 7, 8, 7, 9},
    };
    for (const auto& move : moves) {
        edit.SetSel(move.begin, move.end);
        edit.Press(move.key, move.shift, move.control);
        CHECK(edit.Is(L"(425) 555-0187", move.newBegin, move.newEnd));
    }
    edit.EnableSelectByGroup(FALSE);
    edit.SetSel(7, 9);
    edit.Press(VK_RIGHT, true);
    CHECK(edit.Is(L"(425) 555-0187", 7, 10));
    edit.SetFocus();
    CHECK(edit.Is(L"(425) 555-0187", 0, 14));
    parent.SetFocus();
    edit.EnableSelectByGroup();
    edit.SetFocus();
    CHECK(edit.Is(L"(425) 555-0187", 1, 4));
    edit.SetSel(5, 12);
    edit.SendMessage(WM_LBUTTONUP);
    CHECK(edit.Is(L"(425) 555-0187", 6, 9));

    Edit literals;
    literals.EnableMask(L"  ", L"[]");
    literals.Create(parent, L"");
    literals.SetSel(1, 1);
    literals.Press(VK_LEFT);
    literals.Press(VK_BACK);
    CHECK(literals.Is(L"[]", 1, 1));
}

void SetClipboard(CWnd& parent, const wchar_t* text) {
    int tries = 0;
    while (!::OpenClipboard(parent.m_hWnd)) {
        CHECK(++tries < 200);
        ::Sleep(5);
    }
    ::EmptyClipboard();
    const size_t bytes = (std::wcslen(text) + 1) * sizeof(wchar_t);
    const HGLOBAL memory = ::GlobalAlloc(GMEM_MOVEABLE, bytes);
    std::memcpy(::GlobalLock(memory), text, bytes);
    ::GlobalUnlock(memory);
    ::SetClipboardData(CF_UNICODETEXT, memory);
    ::CloseClipboard();
}

void CheckClipboard(CWnd& parent) {
    Edit edit;
    Phone(edit, parent);
    SetClipboard(parent, L"98");
    edit.SetSel(2, 2);
    edit.SendMessage(WM_PASTE);
    CHECK(edit.Is(L"(498) 555-0187", 1, 1));
    edit.SetSel(3, 3);
    edit.SendMessage(WM_PASTE);
    CHECK(edit.Is(L"(498) 555-0187", 1, 1));
    edit.EnableSetMaskedCharsOnly();
    edit.SetSel(3, 3);
    edit.SendMessage(WM_PASTE);
    CHECK(edit.Is(L"(499) 855-0187", 1, 1));
    edit.SetSel(6, 9);
    edit.SendMessage(WM_CLEAR);
    CHECK(edit.Is(L"(499) 855-0187", 6, 6));    // does not fit without the characters
    edit.SetSel(9, 14);
    edit.SendMessage(WM_CUT);
    CHECK(edit.Is(L"(499) 855-    ", 6, 6));

    Edit plain;
    plain.SetValidChars(L"1289");
    plain.Create(parent, L"12");
    SetClipboard(parent, L"98");
    plain.SetSel(1, 1);
    plain.SendMessage(WM_PASTE);
    CHECK(plain.Is(L"1982", 0, 0));
    SetClipboard(parent, L"a");
    plain.SendMessage(WM_PASTE);
    CHECK(plain.Is(L"1982", 0, 0));
}

void CheckProperties(CWnd& parent) {
    const char properties[] =
        "<MFCMaskedEdit_Mask>\" ddd \"</MFCMaskedEdit_Mask><MFCMaskedEdit_InputTemplate>\"(___)\"</MFCMaskedEdit_InputTemplate>"
        "<MFCMaskedEdit_DefaultChar>\"0 \"</MFCMaskedEdit_DefaultChar><MFCMaskedEdit_ValidChars>\"123\"</MFCMaskedEdit_ValidChars>"
        "<MFCMaskedEdit_SelectByGroup>FALSE</MFCMaskedEdit_SelectByGroup>";
    Edit edit;
    edit.Create(parent);
    edit.OnInitControl(sizeof(properties), reinterpret_cast<LPARAM>(properties));
    edit.SetWindowText(L"");
    CHECK(edit.Is(L"(000)", 0, 0));
    edit.SetSel(1, 1);
    edit.Type("492");
    CHECK(edit.Is(L"(200)", 2, 2));
    edit.SetSel(1, 1);
    edit.Press(VK_LEFT, true);
    CHECK(edit.Is(L"(200)", 0, 1));
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CWnd parent;
    CHECK(parent.CreateEx(0, AfxRegisterWndClass(0), L"Masked", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 420, 320), nullptr, 0));
    CheckMasks();
    CheckValue();
    CheckText(parent);
    CheckTyping(parent);
    CheckDeleting(parent);
    CheckMoving(parent);
    CheckClipboard(parent);
    CheckProperties(parent);
    std::puts("masked edit passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
