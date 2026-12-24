// Behaviour of toolbar buttons, the edit control of a toolbar combo box and the font combo box.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <vector>

static int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; std::printf("failed line %d: %s\n", __LINE__, #condition); } } while (0)

struct Frame : CFrameWndEx {};
struct Application : CWinApp {} application;

struct Button : CMFCToolBarButton {
    Button(UINT id, int image, LPCTSTR text) : CMFCToolBarButton(id, image, text) {}
    using CMFCToolBarButton::CopyFrom;
    using CMFCToolBarButton::OnCalculateSize;
    using CMFCToolBarButton::Serialize;
};

struct ComboButton : CMFCToolBarComboBoxButton {
    DECLARE_DYNCREATE(ComboButton)
    ComboButton() = default;
    explicit ComboButton(UINT id) : CMFCToolBarComboBoxButton(id, -1, CBS_DROPDOWN, 120) {}
    using CMFCToolBarComboBoxButton::m_bIsHotEdit;
    using CMFCToolBarComboBoxButton::m_pWndCombo;
    using CMFCToolBarComboBoxButton::m_pWndEdit;
    using CMFCToolBarComboBoxButton::m_strEdit;
    BOOL NotifyCommand(int code) override {
        notifications.push_back(code);
        return TRUE;
    }
    std::vector<int> notifications;
};
IMPLEMENT_DYNCREATE(ComboButton, CMFCToolBarComboBoxButton)

struct FontButton : CMFCToolBarFontComboBox {
    FontButton() = default;
    using CMFCToolBarFontComboBox::GetFontsCount;
    using CMFCToolBarFontComboBox::m_iWidth;
    using CMFCToolBarFontComboBox::m_lstFonts;
    using CMFCToolBarFontComboBox::m_nCharSet;
    using CMFCToolBarFontComboBox::m_nFontType;
    using CMFCToolBarFontComboBox::m_nPitchAndFamily;
    using CMFCToolBarFontComboBox::Serialize;
    using CMFCToolBarFontComboBox::SetContext;
    BOOL Add(LPCWSTR name, BYTE charSet, BYTE pitch, LPCWSTR script, int type = TRUETYPE_FONTTYPE) {
        ENUMLOGFONT font{};
        wcscpy_s(font.elfLogFont.lfFaceName, name);
        font.elfLogFont.lfCharSet = charSet;
        font.elfLogFont.lfPitchAndFamily = pitch;
        return AddFont(&font, type, script);
    }
};

template <class Object>
static void Copy(Object& from, Object& to) {
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        from.Serialize(archive);
    }
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    to.Serialize(archive);
    CHECK(file.GetPosition() == file.GetLength());
}

static void TestButton() {
    Button source(ID_EDIT_COPY, 3, L"Copy it");
    source.m_bText = TRUE;
    source.m_nStyle = TBBS_CHECKED;
    Button copy(1, -1, nullptr);
    copy.CopyFrom(source);
    CHECK(copy.m_nID == ID_EDIT_COPY && copy.m_strText == L"Copy it" && copy.m_bText);
    CHECK(copy.GetImage() == 3 && copy.m_nStyle == TBBS_CHECKED);

    Button loaded(1, -1, nullptr);
    Copy(source, loaded);
    CHECK(loaded.m_nID == ID_EDIT_COPY && loaded.m_strText == L"Copy it" && loaded.m_bText && loaded.GetImage() == 3);

    CClientDC screen(nullptr);
    const CSize standard(24, 22);
    Button picture(1, 0, L"Text");
    const CSize small_(picture.OnCalculateSize(&screen, standard, TRUE));
    CHECK(small_ == standard);
    Button text(1, -1, L"A rather long text");
    text.m_bText = TRUE;
    text.m_bImage = FALSE;
    const CSize wide(text.OnCalculateSize(&screen, standard, TRUE)), high(text.OnCalculateSize(&screen, standard, FALSE));
    CHECK(wide.cx > standard.cx && wide.cx > wide.cy);
    CHECK(high.cy > standard.cy && high.cy > high.cx);

    Button hidden(1, 0, L"Text");
    hidden.SetVisible(FALSE);
    CHECK(!hidden.IsVisible());
}

static LRESULT Key(CWnd& window, WPARAM key) {
    MSG message{window.m_hWnd, WM_KEYDOWN, key, 1};
    return window.PreTranslateMessage(&message);
}

static bool Notified(ComboButton& button, int code) {
    bool found = false;
    for (const int notification : button.notifications) found |= notification == code;
    button.notifications.clear();
    return found;
}

static void TestComboEdit() {
    auto* const frame = new Frame;
    CHECK(frame->Create(nullptr, L"frame", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 300)));
    application.m_pMainWnd = frame;
    frame->ShowWindow(SW_SHOW);
    CMFCToolBar toolbar;
    CHECK(toolbar.Create(frame, WS_CHILD | WS_VISIBLE | CBRS_TOP, 200));
    toolbar.InsertButton(ComboButton(500));
    frame->RecalcLayout();

    auto* const button = static_cast<ComboButton*>(toolbar.GetButton(0));
    CEdit* const edit = button->m_pWndEdit;
    CHECK(edit && button->m_pWndCombo);
    if (!edit || !button->m_pWndCombo) return;

    frame->SetFocus();
    button->notifications.clear();
    edit->SetFocus();
    CHECK(button->m_bIsHotEdit && Notified(*button, CBN_SETFOCUS));

    edit->SetWindowText(L"typed");
    CHECK(Notified(*button, CBN_EDITCHANGE));
    button->m_strEdit = L"old";
    CHECK(Key(*edit, VK_RETURN) && button->m_strEdit == L"typed");
    CHECK(::GetFocus() == edit->m_hWnd);

    CHECK(!Key(*edit, VK_HOME) && !Key(*edit, 'A'));
    CHECK(!button->m_pWndCombo->GetDroppedState());
    CHECK(Key(*edit, VK_DOWN) && button->m_pWndCombo->GetDroppedState());
    button->m_pWndCombo->ShowDropDown(FALSE);
    CHECK(Key(*edit, VK_TAB));

    button->notifications.clear();
    CHECK(Key(*edit, VK_ESCAPE));
    CHECK(::GetFocus() != edit->m_hWnd && !button->m_bIsHotEdit && Notified(*button, CBN_KILLFOCUS));

    toolbar.RemoveAllButtons();
    toolbar.DestroyWindow();
    application.m_pMainWnd = nullptr;
    frame->DestroyWindow();
}

static const CMFCFontInfo* FontAt(int index) {
    const POSITION position = FontButton::m_lstFonts.FindIndex(index);
    return position ? static_cast<const CMFCFontInfo*>(FontButton::m_lstFonts.GetAt(position)) : nullptr;
}

static void TestFontCombo() {
    {
        FontButton fonts;
        CHECK(FontButton::m_lstFonts.IsEmpty() && fonts.GetCount() == 0);
        CHECK(fonts.Add(L"Middle", ANSI_CHARSET, FF_SWISS | VARIABLE_PITCH, L"Western"));
        CHECK(fonts.Add(L"First", GREEK_CHARSET, FF_ROMAN | VARIABLE_PITCH, L"Greek"));
        CHECK(fonts.Add(L"Raster", ANSI_CHARSET, FF_MODERN | FIXED_PITCH, L"Western", RASTER_FONTTYPE));
        CHECK(!fonts.Add(L"Middle", GREEK_CHARSET, FF_SWISS | VARIABLE_PITCH, L"Greek"));
        CHECK(FontButton::m_lstFonts.GetCount() == 3);
        CHECK(FontAt(0)->m_strName == L"First" && FontAt(1)->m_strName == L"Middle" && FontAt(2)->m_strName == L"Raster");
        CHECK(FontButton::GetFontsCount(L"Middle") == 1 && FontButton::GetFontsCount(L"Absent") == 0);

        // A wanted pitch or family rejects other fonts.
        fonts.m_nPitchAndFamily = FIXED_PITCH;
        CHECK(!fonts.Add(L"Variable", ANSI_CHARSET, FF_SWISS | VARIABLE_PITCH, L"Western"));
        fonts.m_nPitchAndFamily = FF_ROMAN;
        CHECK(!fonts.Add(L"Swiss", ANSI_CHARSET, FF_SWISS | VARIABLE_PITCH, L"Western"));

        // The items are the fonts of the wanted types.
        fonts.m_nFontType = TRUETYPE_FONTTYPE;
        fonts.SetContext();
        CHECK(fonts.GetCount() == 2);
        CHECK(fonts.GetFontDesc(0) == FontAt(0) && !wcscmp(fonts.GetItem(0), L"First"));

        CHECK(fonts.SetFont(L"middle") && fonts.GetCurSel() == 1);
        CHECK(fonts.SetFont(L"Fir") && fonts.GetCurSel() == 0);
        CHECK(!fonts.SetFont(L"Mid", DEFAULT_CHARSET, TRUE) && fonts.SetFont(L"Middle", ANSI_CHARSET, TRUE));
        CHECK(!fonts.SetFont(L"Middle", GREEK_CHARSET) && fonts.SetFont(L"Middle (Western)", GREEK_CHARSET, TRUE));
        CHECK(!fonts.SetFont(L"Absent") && fonts.GetCurSel() == 1);

        // The items are not in the archive: they come from the list of fonts.
        fonts.m_nCharSet = GREEK_CHARSET;
        fonts.m_iWidth = 99;
        FontButton loaded;
        Copy(fonts, loaded);
        CHECK(loaded.m_nFontType == TRUETYPE_FONTTYPE && loaded.m_nCharSet == GREEK_CHARSET && loaded.m_nPitchAndFamily == 0);
        CHECK(loaded.m_iWidth == 99 && loaded.Rect().Width() == 99);
        CHECK(loaded.GetCount() == 2 && loaded.GetCurSel() == 1);
    }
    CHECK(FontButton::m_lstFonts.IsEmpty());

    CMFCToolBarFontComboBox installed(501, -1);
    CHECK(installed.GetCount() > 0 && FontButton::m_lstFonts.GetCount() >= installed.GetCount());
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) || !AfxOleInit()) return 1;
    TestButton();
    TestComboEdit();
    TestFontCombo();
    std::puts(failures ? "Toolbar button tests FAILED" : "Toolbar button tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
