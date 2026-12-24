// Toolbar buttons with a combo box: items with and without a window, selection
// and text, buttons of the same command, sizes, drawing, tool tips,
// accessibility, copying, storing and the customize page.
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxaccessibility.h>

#include <cstdio>
#include <vector>

int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

template<class Exception, class Action> bool Throws(Action action) {
    try { action(); }
    catch (Exception* error) { error->Delete(); return true; }
    return false;
}

class TestApp : public CWinAppEx {
    BOOL InitInstance() override { return TRUE; }
} app;

struct Combo : CMFCToolBarComboBoxButton {
    DECLARE_SERIAL(Combo)
public:
    Combo() {}
    Combo(UINT id, DWORD style, int width = 120) : CMFCToolBarComboBoxButton(id, -1, style, width) {}

    BOOL NotifyCommand(int code) override {
        notifications.push_back(code);
        return CMFCToolBarComboBoxButton::NotifyCommand(code);
    }
    void OnMove() override { ++moves; CMFCToolBarComboBoxButton::OnMove(); }
    void ClearData() override { ++cleared; }
    void DuplicateData() override { ++duplicated; }

    void CopyFrom(const CMFCToolBarButton& source) override { CMFCToolBarComboBoxButton::CopyFrom(source); }

    CString Items() const {
        CString all;
        POSITION data = m_lstItemData.GetHeadPosition();
        for (POSITION position = m_lstItems.GetHeadPosition(); position;) {
            all += m_lstItems.GetNext(position);
            all.AppendFormat(L"=%d;", data ? static_cast<int>(m_lstItemData.GetNext(data)) : -1);
        }
        return all;
    }
    CString WindowItems() const {
        CString all;
        for (int i = 0; i < m_pWndCombo->GetCount(); ++i) {
            CString text;
            m_pWndCombo->GetLBText(i, text);
            all.AppendFormat(L"%s=%d;", text.GetString(), static_cast<int>(m_pWndCombo->GetItemData(i)));
        }
        return all;
    }

    std::vector<int> notifications;
    int moves = 0, cleared = 0, duplicated = 0;

    using CMFCToolBarComboBoxButton::m_bHorz;
    using CMFCToolBarComboBoxButton::m_bIsHotEdit;
    using CMFCToolBarComboBoxButton::m_dwStyle;
    using CMFCToolBarComboBoxButton::m_iSelIndex;
    using CMFCToolBarComboBoxButton::m_iWidth;
    using CMFCToolBarComboBoxButton::m_nDropDownHeight;
    using CMFCToolBarComboBoxButton::m_pWndCombo;
    using CMFCToolBarComboBoxButton::m_pWndEdit;
    using CMFCToolBarComboBoxButton::m_rect;
    using CMFCToolBarComboBoxButton::m_rectButton;
    using CMFCToolBarComboBoxButton::m_rectCombo;
    using CMFCToolBarComboBoxButton::m_sizeText;
    using CMFCToolBarComboBoxButton::m_strEdit;
    using CMFCToolBarComboBoxButton::SetHotEdit;
};
IMPLEMENT_SERIAL(Combo, CMFCToolBarComboBoxButton, 1)

struct ToolBar : CMFCToolBar {
    Combo* Add(UINT id, DWORD style) {
        auto* combo = new Combo(id, style);
        CMFCToolBar::InsertButton(combo, -1);
        return combo;
    }
    using CMFCToolBar::m_bCustomizeMode;
};

struct Drawing { CRect rect; bool disabled, dropped, hot; };
std::vector<Drawing> borders, arrows;

struct Manager : CMFCVisualManager {
    DECLARE_DYNCREATE(Manager)
    void OnDrawComboBorder(CDC*, CRect rect, BOOL disabled, BOOL dropped, BOOL hot, CMFCToolBarComboBoxButton* button) override {
        CHECK(button);
        borders.push_back({rect, disabled != FALSE, dropped != FALSE, hot != FALSE});
    }
    void OnDrawComboDropButton(CDC*, CRect rect, BOOL disabled, BOOL dropped, BOOL hot, CMFCToolBarComboBoxButton* button) override {
        CHECK(button);
        arrows.push_back({rect, disabled != FALSE, dropped != FALSE, hot != FALSE});
    }
};
IMPLEMENT_DYNCREATE(Manager, CMFCVisualManager)

void TestItems() {
    Combo combo(9, CBS_DROPDOWN, 0);
    CHECK(combo.m_iWidth == 150 && combo.m_nDropDownHeight == 150 && combo.m_iSelIndex == -1 && combo.m_bHorz);
    CHECK(combo.m_dwStyle == (WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWN));
    CHECK(!combo.GetHwnd() && !combo.GetEditCtrl() && !combo.IsWindowVisible() && !combo.HasFocus());
    CHECK(!combo.GetItem() && !combo.GetItem(0) && !combo.GetItemData() && combo.GetCount() == 0);

    // A text is an item only once; the first one is the text of the button.
    CHECK(combo.AddItem(L"beta", 5) == 0 && combo.AddItem(L"BETA", 6) == 0 && combo.AddItem(L"alpha", 7) == 1);
    CHECK(CString(combo.GetText()) == L"beta" && combo.GetCurSel() == -1);
    CHECK(combo.AddSortedItem(L"delta", 8) == 2 && combo.AddSortedItem(L"aaa", 9) == 0 && combo.AddSortedItem(L"AAA", 1) == 3);
    CHECK(combo.Items() == L"aaa=9;beta=5;alpha=7;delta=8;");
    CHECK(combo.Compare(L"B", L"a") < 0 && combo.Compare(L"a", L"b") < 0 && combo.Compare(L"a", L"a") == 0);

    CHECK(combo.FindItem(L"ALPHA") == 2 && combo.FindItem(L"alp") == -1);
    CHECK(combo.SelectItem(L"alpha") && combo.GetCurSel() == 2 && CString(combo.GetItem()) == L"alpha" && combo.GetItemData() == 7);
    CHECK(CString(combo.GetText()) == L"beta");
    CHECK(!combo.SelectItem(4) && combo.GetCurSel() == 2 && combo.SelectItem(-1) && combo.GetCurSel() == -1);
    CHECK(combo.SelectItem(static_cast<DWORD_PTR>(8)) && combo.GetCurSel() == 3 && !combo.SelectItem(static_cast<DWORD_PTR>(77)));

    combo.SetText(L"beta");
    CHECK(combo.GetCurSel() == 1 && CString(combo.GetText()) == L"beta");
    combo.SetText(L"other");
    CHECK(combo.GetCurSel() == 1 && CString(combo.GetText()) == L"other");

    CHECK(combo.DeleteItem(1) && combo.GetCurSel() == 1 && CString(combo.GetItem()) == L"alpha");
    CHECK(combo.DeleteItem(static_cast<DWORD_PTR>(9)) && combo.DeleteItem(L"DELTA") && !combo.DeleteItem(L"none"));
    CHECK(!combo.DeleteItem(-1) && !combo.DeleteItem(1) && combo.Items() == L"alpha=7;");
    CHECK(Throws<CInvalidArgException>([&] { combo.AddItem(nullptr); }));
    CHECK(Throws<CInvalidArgException>([&] { combo.FindItem(nullptr); }));
    CHECK(Throws<CInvalidArgException>([&] { combo.SetText(nullptr); }));

    combo.RemoveAllItems();
    CHECK(combo.cleared == 1 && combo.GetCount() == 0 && !*combo.GetText());
    combo.RemoveAllItems();
    CHECK(combo.cleared == 2);

    combo.SetDropDownHeight(150);
    CHECK(combo.moves == 0);
    combo.SetDropDownHeight(77);
    CHECK(combo.moves == 1 && combo.m_nDropDownHeight == 77);
    CHECK(!combo.OnClick(nullptr) && !combo.NotifyCommand(CBN_SELENDOK));
}

void TestWindow(CWnd& parent) {
    Combo combo(9, CBS_DROPDOWNLIST);
    combo.m_rect.SetRect(10, 10, 130, 32);
    combo.AddItem(L"one", 1);
    combo.AddItem(L"two", 2);
    combo.SelectItem(1);
    combo.OnChangeParentWnd(&parent);
    CHECK(combo.GetHwnd() && !combo.GetEditCtrl() && combo.m_pWndCombo->GetParent() == &parent);
    CHECK(::GetDlgCtrlID(combo.GetHwnd()) == 9 && ::GetParent(combo.GetHwnd()) == parent.m_hWnd);
    CHECK(combo.WindowItems() == L"one=1;two=2;" && combo.m_pWndCombo->GetCurSel() == 1 && CString(combo.GetText()) == L"two");
    const HWND window = combo.GetHwnd();
    combo.OnChangeParentWnd(&parent);
    CHECK(combo.GetHwnd() == window);

    // New items are selected in the window, and an existing one gets the data.
    combo.AddItem(L"three", 3);
    CHECK(combo.m_pWndCombo->GetCurSel() == 2 && combo.GetCurSel() == 1 && CString(combo.GetItem()) == L"three");
    combo.AddItem(L"one", 9);
    CHECK(combo.WindowItems() == L"one=9;two=2;three=3;" && combo.Items() == L"one=1;two=2;three=3;");
    CHECK(combo.GetItemData() == 9 && combo.GetItemData(7) == static_cast<DWORD_PTR>(-1));

    combo.notifications.clear();
    CHECK(combo.SelectItem(2, FALSE) && combo.notifications.empty() && CString(combo.GetText()) == L"three");
    CHECK(combo.SelectItem(0) && combo.notifications == std::vector<int>{CBN_SELENDOK});
    CHECK(combo.SelectItem(0) && combo.notifications.size() == 1);
    CHECK(!combo.SelectItem(-1) && !*combo.GetText() && combo.SelectItem(-1));

    combo.m_pWndCombo->SetCurSel(1);
    CHECK(combo.NotifyCommand(CBN_SELENDOK) && combo.GetCurSel() == 1 && CString(combo.GetText()) == L"two");
    CHECK(combo.NotifyCommand(0) && combo.NotifyCommand(CBN_SELCHANGE) && !combo.NotifyCommand(CBN_CLOSEUP) && !combo.NotifyCommand(CBN_DROPDOWN));

    combo.SetStyle(TBBS_DISABLED);
    CHECK(!::IsWindowEnabled(combo.GetHwnd()));
    combo.SetStyle(0);
    CHECK(::IsWindowEnabled(combo.GetHwnd()));
    ToolBar::m_bCustomizeMode = TRUE;
    combo.SetStyle(0);
    ToolBar::m_bCustomizeMode = FALSE;
    CHECK(!::IsWindowEnabled(combo.GetHwnd()));
    combo.SetStyle(0);

    combo.SetHotEdit(TRUE);
    CHECK(combo.m_bIsHotEdit);
    combo.SetHotEdit(FALSE);
    combo.DeleteItem(1);
    CHECK(combo.WindowItems() == L"one=9;three=3;" && combo.GetCurSel() == 1 && CString(combo.GetText()) == L"three");
    combo.RemoveAllItems();
    CHECK(combo.m_pWndCombo->GetCount() == 0);
    combo.OnChangeParentWnd(nullptr);
    CHECK(!combo.GetHwnd() && !::IsWindow(window));
}

void TestEditor(CWnd& parent) {
    Combo combo(9, CBS_DROPDOWN);
    combo.m_rect.SetRect(10, 10, 130, 32);
    combo.OnChangeParentWnd(&parent);
    CHECK(combo.GetEditCtrl() && combo.GetEditCtrl()->GetSafeHwnd());
    for (const wchar_t* text : {L"abc", L"abd", L"xyz"}) combo.AddItem(text);
    CString text;
    CHECK(combo.SelectItem(2));
    combo.m_pWndEdit->GetWindowText(text);
    CHECK(text == L"xyz" && combo.m_pWndCombo->GetCurSel() == 2);
    combo.SetText(L"new");
    combo.m_pWndEdit->GetWindowText(text);
    CHECK(text == L"new" && combo.GetCurSel() == 2);

    combo.m_pWndEdit->SetWindowText(L"ABD");
    combo.NotifyCommand(CBN_EDITCHANGE);
    CHECK(combo.m_pWndCombo->GetCurSel() == 1);
    combo.EnableWindow(FALSE);
    CHECK(!combo.m_pWndEdit->IsWindowEnabled() && !combo.m_pWndCombo->IsWindowEnabled());
    combo.OnChangeParentWnd(nullptr);
    CHECK(!combo.GetEditCtrl());

    CMFCToolBarComboBoxButton::SetFlatMode(FALSE);
    combo.OnChangeParentWnd(&parent);
    CHECK(combo.GetHwnd() && !combo.GetEditCtrl() && combo.m_rectButton.IsRectNull());
    combo.OnChangeParentWnd(nullptr);
    CMFCToolBarComboBoxButton::SetFlatMode(TRUE);
}

void TestSizes(CWnd& parent) {
    CClientDC dc(&parent);
    Combo combo(9, CBS_DROPDOWNLIST, 80);
    CHECK(CSize(combo.OnCalculateSize(&dc, CSize(23, 22), TRUE)) == CSize(80, 22) && combo.m_bHorz);
    combo.m_strText = L"Label";
    combo.m_bTextBelow = TRUE;
    const CSize size = combo.OnCalculateSize(&dc, CSize(23, 22), TRUE);
    CHECK(combo.m_sizeText.cy > 0 && size == CSize(80, 22 + combo.m_sizeText.cy));

    combo.m_strText.Empty();
    combo.m_rect.SetRect(10, 10, 90, 32);
    combo.OnChangeParentWnd(&parent);
    combo.OnMove();
    CHECK(combo.m_rectCombo.left == 11 && combo.m_rectCombo.top == 10 && combo.m_rectCombo.right == 89);
    CHECK(combo.m_rectButton.right == combo.m_rectCombo.right - 2 && combo.m_rectButton.top == combo.m_rectCombo.top + 2);
    CHECK(combo.m_rect.bottom == combo.m_rectCombo.bottom);
    combo.OnCalculateSize(&dc, CSize(23, 22), TRUE);
    CHECK(!combo.m_pWndCombo->IsWindowVisible());   // the button draws the box
    combo.OnSize(200);
    CHECK(combo.m_iWidth == 200 && combo.m_rect.Width() == 200 && combo.m_rectCombo.Width() == 198);
    combo.OnCalculateSize(&dc, CSize(23, 22), FALSE);
    combo.OnMove();
    CHECK(!combo.m_bHorz && combo.m_rectCombo.IsRectNull() && combo.m_rectButton.IsRectNull());
    combo.OnChangeParentWnd(nullptr);
}

void TestDrawing(CWnd& parent) {
    CClientDC screen(&parent);
    CDC dc;
    dc.CreateCompatibleDC(&screen);
    CBitmap bitmap;
    bitmap.CreateCompatibleBitmap(&screen, 300, 60);
    CBitmap* previous = dc.SelectObject(&bitmap);

    Combo combo(9, CBS_DROPDOWNLIST);
    combo.m_rect.SetRect(10, 10, 130, 32);
    combo.AddItem(L"one");
    combo.OnChangeParentWnd(&parent);
    combo.OnMove();
    const auto draw = [&](BOOL customize, BOOL hot) {
        borders.clear();
        arrows.clear();
        combo.OnDraw(&dc, combo.m_rect, nullptr, TRUE, customize, hot, TRUE, TRUE);
        return borders.size() == 1 && arrows.size() == 1;
    };
    CHECK(draw(FALSE, FALSE) && borders[0].rect == combo.m_rectCombo && arrows[0].rect == combo.m_rectButton);
    CHECK(!borders[0].disabled && !borders[0].dropped && !borders[0].hot);
    CHECK(draw(FALSE, TRUE) && borders[0].hot && arrows[0].hot);
    combo.m_nStyle = TBBS_DISABLED;
    CHECK(draw(FALSE, FALSE) && borders[0].disabled && arrows[0].disabled);
    CHECK(draw(TRUE, FALSE) && !borders[0].disabled);
    combo.m_nStyle = 0;
    combo.m_bIsHotEdit = TRUE;
    CHECK(draw(FALSE, FALSE) && borders[0].hot);
    combo.m_bIsHotEdit = FALSE;
    CMFCToolBarComboBoxButton::SetFlatMode(FALSE);
    CHECK(!draw(FALSE, FALSE) && borders.empty() && arrows.empty());
    CMFCToolBarComboBoxButton::SetFlatMode(TRUE);

    combo.m_strText = L"Name";
    arrows.clear();
    CHECK(combo.OnDrawOnCustomizeList(&dc, CRect(0, 0, 200, 20), FALSE) == 200);
    CHECK(arrows.size() == 1 && arrows[0].rect.right == 198 && arrows[0].rect.top == 2 && arrows[0].rect.bottom == 18);

    dc.SetTextColor(RGB(1, 2, 3));
    CHECK(combo.OnCtlColor(&dc, CTLCOLOR_EDIT) == static_cast<HBRUSH>(afxGlobalData.brWindow.GetSafeHandle()));
    CHECK(dc.GetTextColor() == afxGlobalData.clrWindowText && dc.GetBkColor() == afxGlobalData.clrWindow);
    dc.SelectObject(previous);
    combo.OnChangeParentWnd(nullptr);
}

void TestCommands(CWnd& parent) {
    CHECK(!CMFCToolBarComboBoxButton::GetByCmd(500) && CMFCToolBarComboBoxButton::GetCountAll(500) == -1);
    CHECK(CMFCToolBarComboBoxButton::GetCurSelAll(500) == -1 && !CMFCToolBarComboBoxButton::GetTextAll(500));
    CHECK(!CMFCToolBarComboBoxButton::SelectItemAll(500, 0) && !CMFCToolBarComboBoxButton::GetItemAll(500, 0));

    ToolBar first, second;
    CHECK(first.Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1001) && second.Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP, 1002));
    Combo* const combo = first.Add(500, CBS_DROPDOWNLIST);
    Combo* const other = second.Add(500, CBS_DROPDOWNLIST);
    Combo* const different = second.Add(501, CBS_DROPDOWNLIST);
    first.AdjustLayout();
    second.AdjustLayout();
    for (Combo* button : {combo, other, different}) {
        button->AddItem(L"one", 1);
        button->AddItem(L"two", 2);
        button->SelectItem(0, FALSE);
    }
    CHECK(CMFCToolBarComboBoxButton::GetByCmd(500) == combo && CMFCToolBarComboBoxButton::GetByCmd(501) == different);
    CHECK(!CMFCToolBarComboBoxButton::GetByCmd(500, TRUE));
    CHECK(CMFCToolBarComboBoxButton::GetCountAll(500) == 2 && CString(CMFCToolBarComboBoxButton::GetItemAll(500, 1)) == L"two");
    CHECK(CMFCToolBarComboBoxButton::GetItemDataAll(500, 1) == 2 && CMFCToolBarComboBoxButton::GetItemDataPtrAll(500, 1) == reinterpret_cast<void*>(2));

    // The buttons of a command have the same selection.
    CHECK(CMFCToolBarComboBoxButton::SelectItemAll(500, 1) && combo->GetCurSel() == 1 && other->GetCurSel() == 1);
    CHECK(CString(other->GetText()) == L"two" && different->GetCurSel() == 0);
    CHECK(CMFCToolBarComboBoxButton::GetCurSelAll(500) == 1 && CString(CMFCToolBarComboBoxButton::GetTextAll(500)) == L"two");
    CHECK(CMFCToolBarComboBoxButton::SelectItemAll(500, L"one") && other->GetCurSel() == 0);
    CHECK(CMFCToolBarComboBoxButton::SelectItemAll(500, static_cast<DWORD_PTR>(2)) && other->GetCurSel() == 1);
    CHECK(CMFCToolBarComboBoxButton::SelectItemAll(500, 9) && other->GetCurSel() == 1);

    // The customize page takes the items from the toolbar.
    Combo page(500, CBS_DROPDOWNLIST);
    page.OnAddToCustomizePage();
    CHECK(page.Items() == L"one=1;two=2;" && page.GetCurSel() == 1);
    Combo unknown(502, CBS_DROPDOWNLIST);
    unknown.OnAddToCustomizePage();
    CHECK(unknown.GetCount() == 0);

    first.CMFCToolBar::InsertButton(CMFCToolBarButton(503, -1));
    CHECK(Throws<CInvalidArgException>([] { CMFCToolBarComboBoxButton::GetByCmd(503); }));
    first.DestroyWindow();
    second.DestroyWindow();
}

void TestCopies() {
    Combo source(9, CBS_DROPDOWN, 90);
    source.AddItem(L"one", 1);
    source.AddItem(L"two", 2);
    source.SelectItem(1);
    source.SetDropDownHeight(88);
    source.SetContextMenuID(55);

    Combo copy(3, CBS_DROPDOWNLIST);
    copy.AddItem(L"old", 7);
    copy.CopyFrom(source);
    CHECK(copy.Items() == L"one=1;two=2;" && copy.GetCurSel() == 1 && copy.m_iWidth == 90 && copy.m_nDropDownHeight == 88);
    CHECK(copy.GetContextMenuID() == 55 && copy.m_dwStyle == source.m_dwStyle && copy.cleared == 1 && copy.duplicated == 1);
    CHECK(CString(copy.GetText()) == L"old");

    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        source.Serialize(archive);
    }
    file.SeekToBegin();
    Combo loaded;
    {
        CArchive archive(&file, CArchive::load);
        loaded.Serialize(archive);
    }
    CHECK(loaded.Items() == L"one=1;two=2;" && loaded.GetCurSel() == 1 && CString(loaded.GetText()) == L"one");
    CHECK(loaded.m_iWidth == 90 && loaded.m_rect.Width() == 90 && loaded.m_nDropDownHeight == 88 && loaded.GetContextMenuID() == 55);
    CHECK(loaded.m_nID == 9 && loaded.m_dwStyle == source.m_dwStyle);

    CMFCToolBarMenuButton menu;
    menu.m_strText = L"before";
    CHECK(source.ExportToMenuButton(menu) && menu.m_strText == L"before");
    Combo save(ID_FILE_SAVE, CBS_DROPDOWNLIST);
    CHECK(save.ExportToMenuButton(menu) && menu.m_strText != L"before" && menu.m_strText.Find(L'\n') < 0);
}

void TestHelp(CWnd& parent) {
    Combo combo(9, CBS_DROPDOWNLIST);
    combo.m_rect.SetRect(10, 10, 130, 32);
    combo.m_strText = L"Name";
    combo.AddItem(L"one");
    combo.OnChangeParentWnd(&parent);
    CAccessibilityData data;
    CHECK(combo.SetACCData(&parent, data) && data.m_nAccRole == ROLE_SYSTEM_DROPLIST && data.m_strAccValue == L"one");
    CHECK(data.m_strAccName == L"Name" && data.m_strAccDefAction == L"Open" && data.m_bAccState == STATE_SYSTEM_FOCUSABLE);

    CToolTipCtrl tips;
    CHECK(tips.Create(&parent));
    CString text = L"tip";
    CHECK(combo.OnUpdateToolTip(&parent, 3, tips, text) && tips.GetToolCount() == 1);
    tips.DestroyWindow();
    combo.OnChangeParentWnd(nullptr);

    Combo editable(9, CBS_DROPDOWN);
    CHECK(editable.SetACCData(&parent, data) && data.m_nAccRole == ROLE_SYSTEM_COMBOBOX);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 2;
    InitCommonControls();
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Manager));
    CMFCVisualManager::GetInstance();
    CWnd parent;
    CHECK(parent.CreateEx(0, AfxRegisterWndClass(0), L"Toolbar combo", WS_POPUP | WS_VISIBLE, 0, 0, 500, 300, nullptr, nullptr));

    TestItems();
    TestWindow(parent);
    TestEditor(parent);
    TestSizes(parent);
    TestDrawing(parent);
    TestCommands(parent);
    TestCopies();
    TestHelp(parent);

    parent.DestroyWindow();
    std::puts(failures ? "Toolbar combo tests FAILED" : "Toolbar combo tests passed");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
