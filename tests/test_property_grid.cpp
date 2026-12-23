// The property grid through its public classes: tree, values, layout, editing, keyboard,
// mouse, notifications and drawing. Runs against either library.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxpropertygridctrl.h>

#include <cstdio>
#include <string>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {} app;

std::string trace;
std::string Name(const CMFCPropertyGridProperty* property) {
    return property ? std::string(CStringA(property->GetName())) : "-";
}

class Property : public CMFCPropertyGridProperty {
public:
    using CMFCPropertyGridProperty::CMFCPropertyGridProperty;
    BOOL takesText = TRUE;
    BOOL hasValue = TRUE;

    void OnSetSelection(CMFCPropertyGridProperty* old) override { trace += "set " + Name(this) + "<" + Name(old) + ";"; }
    void OnKillSelection(CMFCPropertyGridProperty* next) override { trace += "kill " + Name(this) + ">" + Name(next) + ";"; }
    void OnClickName(CPoint) override { trace += "name " + Name(this) + ";"; }
    void OnRClickValue(CPoint, BOOL changed) override { trace += changed ? "right new;" : "right;"; }
    BOOL OnUpdateValue() override { trace += "update " + Name(this) + ";"; return CMFCPropertyGridProperty::OnUpdateValue(); }
    BOOL OnEndEdit() override { trace += "end " + Name(this) + ";"; return CMFCPropertyGridProperty::OnEndEdit(); }
    void OnClickButton(CPoint point) override { trace += "button;"; if (m_pWndCombo) CMFCPropertyGridProperty::OnClickButton(point); }
    BOOL TextToVar(const CString& text) override { return takesText && CMFCPropertyGridProperty::TextToVar(text); }
    BOOL HasValueField() const override { return hasValue; }

    using CMFCPropertyGridProperty::AdjustInPlaceEditRect;
    using CMFCPropertyGridProperty::HasButton;
    using CMFCPropertyGridProperty::IsValueChanged;
    using CMFCPropertyGridProperty::OnRotateListValue;
    using CMFCPropertyGridProperty::SetModifiedFlag;
    using CMFCPropertyGridProperty::m_dwFlags;
    using CMFCPropertyGridProperty::m_pWndCombo;
    using CMFCPropertyGridProperty::m_pWndInPlace;
    using CMFCPropertyGridProperty::m_pWndSpin;
    using CMFCPropertyGridProperty::m_rectButton;
    using CMFCPropertyGridProperty::m_varValue;
};

class Grid : public CMFCPropertyGridCtrl {
public:
    BOOL valid = TRUE;
    void OnChangeSelection(CMFCPropertyGridProperty* next, CMFCPropertyGridProperty* old) override {
        trace += "change " + Name(next) + "<" + Name(old) + ";";
    }
    BOOL ValidateItemData(CMFCPropertyGridProperty*) override { trace += "validate;"; return valid; }
    using CMFCPropertyGridCtrl::GetTotalItems;
    using CMFCPropertyGridCtrl::m_bControlBarColors;
    using CMFCPropertyGridCtrl::m_nVertScrollOffset;
    using CMFCPropertyGridCtrl::m_nVertScrollPage;
    using CMFCPropertyGridCtrl::m_nVertScrollTotal;
    using CMFCPropertyGridCtrl::m_wndScrollVert;

    void Mouse(UINT message, int x, int y) { SendMessage(message, 1, MAKELPARAM(x, y)); }
    void Click(const CRect& row, int x) {
        Mouse(WM_LBUTTONDOWN, x, row.CenterPoint().y);
        Mouse(WM_LBUTTONUP, x, row.CenterPoint().y);
    }
};

class Host : public CFrameWnd {
public:
    int changes = 0;
    WPARAM id = 0;
    CMFCPropertyGridProperty* last = nullptr;

    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == AFX_WM_PROPERTY_CHANGED) {
            ++changes;
            id = wp;
            last = reinterpret_cast<CMFCPropertyGridProperty*>(lp);
            trace += "changed " + Name(last) + ";";
            return 0;
        }
        return CFrameWnd::WindowProc(message, wp, lp);
    }
};

std::string Take() {
    std::string result;
    result.swap(trace);
    return result;
}

COleVariant Number(long value) { return COleVariant(value, VT_I4); }

void Key(UINT key) {
    MSG message{::GetFocus(), WM_KEYDOWN, key, 1};
    if (!AfxPreTranslateMessage(&message)) ::DispatchMessage(&message);
}

std::wstring Text(CWnd* window) {
    wchar_t text[256]{};
    ::GetWindowTextW(window->GetSafeHwnd(), text, 256);
    return text;
}

struct Tree {
    Property *group, *number, *inner, *text, *flag, *list, *first, *second, *choice, *spin;
    explicit Tree(CMFCPropertyGridCtrl& grid) {
        group = new Property(L"group", 1);
        number = new Property(L"number", Number(1), L"A number", 2);
        inner = new Property(L"inner", 3);
        text = new Property(L"text", COleVariant(L"value"), L"", 4);
        flag = new Property(L"flag", COleVariant((short)VARIANT_TRUE, VT_BOOL), L"", 5);
        list = new Property(L"list", 6, TRUE);
        first = new Property(L"first", Number(4), L"", 7);
        second = new Property(L"second", Number(5), L"", 8);
        choice = new Property(L"choice", COleVariant(L"one"), L"", 9);
        spin = new Property(L"spin", Number(7), L"", 10);
        CHECK(group->AddSubItem(number) && group->AddSubItem(inner));
        CHECK(inner->AddSubItem(text) && inner->AddSubItem(flag));
        CHECK(list->AddSubItem(first) && list->AddSubItem(second) && group->AddSubItem(list));
        CHECK(choice->AddOption(L"one") && choice->AddOption(L"two") && !choice->AddOption(L"two"));
        spin->EnableSpinControl(TRUE, 0, 20);
        CHECK(grid.AddProperty(group) == 0 && grid.AddProperty(choice) == 1 && grid.AddProperty(spin) == 2);
    }
};

// Without a window

void CheckTree() {
    Grid grid;
    CHECK(grid.IsHeaderCtrl() && !grid.IsDescriptionArea() && grid.GetDescriptionRows() == 3);
    CHECK(grid.IsGroupNameFullWidth() && grid.IsShowDragContext() && grid.IsAlwaysShowUserToolTip());
    Tree tree(grid);
    CHECK(tree.group->IsGroup() && tree.group->IsExpanded() && tree.list->IsGroup() && !tree.list->IsExpanded());
    CHECK(!tree.number->IsGroup() && tree.number->GetParent() == tree.group && tree.number->GetDescription() == L"A number");
    CHECK(tree.text->GetHierarchyLevel() == 2 && tree.text->IsParentExpanded() && !tree.first->IsParentExpanded());
    CHECK(tree.group->GetSubItemsCount() == 3 && tree.group->GetSubItem(2) == tree.list && !tree.group->GetSubItem(3));
    CHECK(tree.group->GetExpandedSubItems() == 5 && grid.GetTotalItems(TRUE) == 8);
    CHECK(tree.list->FormatProperty() == L"4, 5" && !tree.flag->IsAllowEdit() && tree.flag->HasButton());
    CHECK(tree.choice->GetOptionCount() == 2 && tree.flag->GetOptionCount() == 0 && !tree.choice->GetOption(2));
    CHECK(grid.FindItemByData(8) == tree.second && !grid.FindItemByData(8, FALSE) && !grid.FindItemByData(99));

    tree.inner->Show(FALSE);
    CHECK(!tree.text->IsVisible() && tree.group->GetExpandedSubItems(FALSE) == 2);
    tree.inner->Show(TRUE);

    // A removed property is searched in the whole tree. It dies only on request.
    CMFCPropertyGridProperty* removed = tree.text;
    CHECK(tree.group->RemoveSubItem(removed, FALSE) && removed == tree.text && tree.inner->GetSubItemsCount() == 1);
    delete tree.text;
    removed = tree.flag;
    CHECK(tree.group->RemoveSubItem(removed) && !removed && tree.inner->GetSubItemsCount() == 0);
    removed = tree.second;
    CHECK(grid.DeleteProperty(removed) && !removed && tree.list->FormatProperty() == L"4");
    grid.RemoveAll();
    CHECK(grid.GetPropertyCount() == 0);
    Take();
}

void CheckValue(VARTYPE type, const wchar_t* text, const wchar_t* expected, CMFCPropertyGridCtrl& grid) {
    COleVariant value;
    value.vt = type;
    value.llVal = 0;
    auto* property = new Property(L"value", value);
    grid.AddProperty(property);
    CHECK(property->TextToVar(text) == (expected != nullptr));
    CHECK(property->FormatProperty() == (expected ? expected : L"*** error ***"));
    grid.RemoveAll();
}

void CheckValues() {
    Grid grid;
    CheckValue(VT_I2, L"70000", L"4464", grid);
    CheckValue(VT_I2, L"12abc", L"12", grid);
    CheckValue(VT_I4, L" -5 ", L"-5", grid);
    CheckValue(VT_I4, L"99999999999999", L"2147483647", grid);
    CheckValue(VT_INT, L"nothing", L"0", grid);
    CheckValue(VT_UI2, L"-5", L"65531", grid);
    CheckValue(VT_UI4, L"4000000000", L"4000000000", grid);
    CheckValue(VT_UINT, L"-5", L"4294967291", grid);
    CheckValue(VT_R4, L"1.5 2", L"1.500000", grid);
    CheckValue(VT_R8, L"1e3", L"1000.000000", grid);
    CheckValue(VT_UI1, L"xyz", L"x", grid);
    CheckValue(VT_BOOL, L"True ", L"True", grid);
    CheckValue(VT_BOOL, L"true", L"False", grid);
    for (VARTYPE type : {VT_EMPTY, VT_NULL, VT_CY, VT_DATE, VT_I1, VT_I8, VT_UI8}) CheckValue(type, L"5", nullptr, grid);

    auto* number = new Property(L"number", Number(1));
    grid.AddProperty(number);
    number->SetValue(COleVariant(L"text"));    // of another type
    CHECK(number->GetValue().lVal == 1);
    number->SetValue(Number(2));
    CHECK(number->GetValue().lVal == 2 && number->IsValueChanged() && !number->IsModified());
    number->SetModifiedFlag();
    CHECK(number->IsModified() && number->GetOriginalValue().lVal == 1);
    number->ResetOriginalValue();
    CHECK(number->GetValue().lVal == 1 && !number->IsModified());

    auto* flag = new Property(L"flag", COleVariant((short)VARIANT_FALSE, VT_BOOL));
    grid.AddProperty(flag);
    grid.SetBoolLabels(L"Yes", L"No");
    grid.SetListDelimiter(L';');
    CHECK(flag->FormatProperty() == L"No" && flag->TextToVar(L"Yes") && flag->FormatProperty() == L"Yes");
    auto* list = new Property(L"list", 0, TRUE);
    list->AddSubItem(new Property(L"a", Number(1)));
    list->AddSubItem(new Property(L"b", COleVariant(L"x")));
    grid.AddProperty(list);
    CHECK(list->FormatProperty() == L"1; x");
    grid.RemoveAll();
    Take();
}

// With a window

void CheckLayout(Grid& grid, Tree& tree) {
    const int row = grid.GetRowHeight();
    const CRect list = grid.GetListRect();
    CRect client;
    grid.GetClientRect(client);
    CHECK(row > 4 && grid.GetHeaderHeight() == row + 4 && list.top == row + 4 && grid.GetLeftColumnWidth() == client.Width() / 2);
    const auto at = [&](int index, int level) {
        return CRect(list.left + level * row, list.top - 1 + index * row, list.right, list.top - 1 + (index + 1) * row);
    };
    CHECK(tree.group->GetRect() == at(0, 0) && tree.number->GetRect() == at(1, 1) && tree.text->GetRect() == at(3, 2));
    CHECK(tree.list->GetRect() == at(5, 1) && tree.first->GetRect().IsRectEmpty() && tree.choice->GetRect() == at(6, 0));
    tree.inner->Expand(FALSE);
    CHECK(tree.text->GetRect().IsRectEmpty() && tree.list->GetRect() == at(3, 1) && grid.GetTotalItems(FALSE) == 6);
    tree.inner->Expand();
    tree.list->Expand();
    CHECK(tree.first->GetRect() == at(6, 2) && tree.choice->GetRect() == at(8, 0));
    tree.list->Expand(FALSE);

    grid.SetAlphabeticMode();
    CHECK(tree.group->GetRect().IsRectEmpty() && tree.choice->GetRect() == at(0, 1) && tree.flag->GetRect() == at(1, 1));
    CHECK(tree.list->GetRect() == at(2, 0) && tree.number->GetRect() == at(3, 1) && tree.text->GetRect() == at(5, 1));
    grid.SetAlphabeticMode(FALSE);
    CHECK(tree.number->GetRect() == at(1, 1));

    CMFCPropertyGridProperty::ClickArea area{};
    const int split = list.left + grid.GetLeftColumnWidth(), middle = at(1, 0).CenterPoint().y;
    CHECK(grid.HitTest(CPoint(split, middle), &area) == tree.number && area == CMFCPropertyGridProperty::ClickName);
    CHECK(grid.HitTest(CPoint(split + 1, middle), &area) == tree.number && area == CMFCPropertyGridProperty::ClickValue);
    CHECK(!grid.HitTest(CPoint(list.left + 1, middle)) && !grid.HitTest(CPoint(list.left + 2, 2)));
    CHECK(grid.HitTest(CPoint(list.left + 2, at(0, 0).CenterPoint().y), &area) == tree.group &&
          area == CMFCPropertyGridProperty::ClickExpandBox);

    grid.EnableDescriptionArea();
    CHECK(grid.GetDescriptionHeight() == 3 * row + 8 && grid.GetListRect().bottom == client.bottom - grid.GetDescriptionHeight());
    CHECK(!grid.HitTest(CPoint(20, client.bottom - 5), &area) && area == CMFCPropertyGridProperty::ClickDescription);
    grid.EnableDescriptionArea(FALSE);
    grid.EnableHeaderCtrl(FALSE);
    CHECK(grid.GetHeaderHeight() == 0 && grid.GetListRect().top == 0 && !grid.IsHeaderCtrl());
    grid.EnableHeaderCtrl(TRUE, L"Left", L"Right");
    HDITEM item{HDI_TEXT};
    wchar_t text[20]{};
    item.pszText = text;
    item.cchTextMax = 20;
    CHECK(grid.GetHeaderCtrl().GetItem(1, &item) && std::wstring(text) == L"Right");
    Take();
}

void CheckSplitter(Grid& grid) {
    const int y = grid.GetListRect().bottom - 3, split = grid.GetListRect().left + grid.GetLeftColumnWidth();
    grid.SetCurSel(nullptr);
    grid.Mouse(WM_LBUTTONDOWN, split, y);
    grid.Mouse(WM_MOUSEMOVE, 80, y);
    CHECK(::GetCapture() == grid.m_hWnd && grid.GetPropertyColumnWidth() == 80);
    grid.Mouse(WM_MOUSEMOVE, 1, y);
    CHECK(grid.GetPropertyColumnWidth() == grid.GetRowHeight());
    grid.Mouse(WM_MOUSEMOVE, 100, y);
    grid.Mouse(WM_LBUTTONUP, 100, y);
    CHECK(::GetCapture() != grid.m_hWnd && grid.GetPropertyColumnWidth() == 100);
    Take();
}

void CheckEditing(Grid& grid, Tree& tree, Host& host) {
    grid.SetFocus();
    grid.SetCurSel(tree.number);
    CHECK(Take() == "change number<-;set number<-;" && grid.GetCurSel() == tree.number && tree.number->IsSelected());
    grid.SetCurSel(tree.number);
    CHECK(Take().empty());

    CHECK(!grid.EditItem(tree.group) && grid.EditItem(tree.number) && tree.number->IsInPlaceEditing());
    CRect edit, spin;
    tree.number->AdjustInPlaceEditRect(edit, spin);
    CHECK(::GetFocus() == tree.number->m_pWndInPlace->m_hWnd && Text(tree.number->m_pWndInPlace) == L"1" && spin.IsRectEmpty());
    CHECK(edit.top == tree.number->GetRect().top + 2 && edit.right == tree.number->GetRect().right);
    Take();
    host.changes = 0;
    tree.number->m_pWndInPlace->SetWindowText(L"42");
    CHECK(grid.EndEditItem() && Take() == "validate;update number;changed number;end number;");
    CHECK(host.changes == 1 && host.id == 5 && host.last == tree.number && tree.number->IsModified());
    CHECK(!tree.number->IsInPlaceEditing() && ::GetFocus() == grid.m_hWnd && grid.EndEditItem() && Take().empty());

    // The same text changes nothing, another text for the same number does.
    CHECK(grid.EditItem(tree.number) && grid.EndEditItem() && host.changes == 1);
    CHECK(grid.EditItem(tree.number));
    tree.number->m_pWndInPlace->SetWindowText(L"042");
    CHECK(grid.EndEditItem() && host.changes == 2 && tree.number->GetValue().lVal == 42);

    // Values that are not accepted keep the editor.
    CHECK(grid.EditItem(tree.number));
    grid.valid = FALSE;
    CHECK(!grid.EndEditItem() && tree.number->IsInPlaceEditing());
    grid.valid = TRUE;
    tree.number->takesText = FALSE;
    CHECK(!grid.EndEditItem() && tree.number->IsInPlaceEditing() && grid.EndEditItem(FALSE));
    tree.number->takesText = TRUE;

    CHECK(grid.EditItem(tree.number));
    tree.number->m_pWndInPlace->SetWindowText(L"43");
    host.SetFocus();
    CHECK(!tree.number->IsInPlaceEditing() && tree.number->GetValue().lVal == 43 && ::GetFocus() == host.m_hWnd);
    grid.SetFocus();

    // A new value replaces the text of an open editor.
    CHECK(grid.EditItem(tree.number));
    tree.number->SetValue(Number(6));
    CHECK(tree.number->IsInPlaceEditing() && Text(tree.number->m_pWndInPlace) == L"6");
    grid.SetCurSel(tree.text);
    CHECK(!tree.number->IsInPlaceEditing());

    CHECK(grid.EditItem(tree.spin) && tree.spin->m_pWndSpin && ::SendMessage(tree.spin->m_pWndSpin->m_hWnd, UDM_GETBUDDY, 0, 0) ==
          reinterpret_cast<LRESULT>(tree.spin->m_pWndInPlace->m_hWnd));
    tree.spin->m_pWndInPlace->SetWindowText(L"9");
    CHECK(tree.spin->OnUpdateValue() && tree.spin->GetValue().lVal == 9 && grid.EndEditItem(FALSE) && !tree.spin->m_pWndSpin);

    // Elements of a list, as many as the text has.
    CHECK(grid.EditItem(tree.list) && Text(tree.list->m_pWndInPlace) == L"4, 5");
    tree.list->m_pWndInPlace->SetWindowText(L"8");
    CHECK(tree.list->OnUpdateValue() && tree.first->GetValue().lVal == 8 && tree.second->GetValue().lVal == 5);
    tree.list->m_pWndInPlace->SetWindowText(L" 1 , 2, 3");
    CHECK(grid.EndEditItem() && tree.list->FormatProperty() == L"1, 2" && tree.list->IsModified() && host.last == tree.list);

    tree.text->Enable(FALSE);
    CHECK(grid.EditItem(tree.text) && (tree.text->m_pWndInPlace->GetStyle() & ES_READONLY) && grid.EndEditItem(FALSE));
    tree.text->Enable();
    Take();
}

void CheckOptions(Grid& grid, Tree& tree) {
    CHECK(!tree.choice->OnRotateListValue(TRUE) && grid.EditItem(tree.choice) && tree.choice->m_pWndCombo);
    CHECK(tree.choice->m_pWndCombo->GetCount() == 2 && !tree.choice->m_pWndCombo->IsWindowVisible());
    CHECK(tree.choice->OnRotateListValue(TRUE) && tree.choice->FormatProperty() == L"two");
    CHECK(tree.choice->OnRotateListValue(TRUE) && tree.choice->FormatProperty() == L"one");
    CHECK(tree.choice->OnRotateListValue(FALSE) && tree.choice->FormatProperty() == L"two");
    tree.choice->m_pWndCombo->SetCurSel(0);
    grid.SendMessage(WM_COMMAND, MAKEWPARAM(AFX_PROPLIST_ID_INPLACE, CBN_SELENDOK), (LPARAM)tree.choice->m_pWndCombo->m_hWnd);
    CHECK(tree.choice->FormatProperty() == L"one" && Text(tree.choice->m_pWndInPlace) == L"one");
    tree.choice->m_pWndInPlace->SetWindowText(L"own");
    CHECK(!tree.choice->OnRotateListValue(TRUE) && grid.EndEditItem() && tree.choice->FormatProperty() == L"own");

    CHECK(grid.EditItem(tree.flag) && tree.flag->GetOptionCount() == 2 && !tree.flag->PushChar(L'f'));
    CHECK(tree.flag->GetValue().boolVal == VARIANT_FALSE && !tree.flag->IsInPlaceEditing() && tree.flag->GetOptionCount() == 0);
    CHECK(grid.EditItem(tree.flag) && !tree.flag->PushChar(VK_SPACE) && tree.flag->GetValue().boolVal == VARIANT_TRUE);
    CHECK(grid.EditItem(tree.number) && tree.number->PushChar(L'7') && Text(tree.number->m_pWndInPlace) == L"7");
    CHECK(grid.EndEditItem(FALSE));
    Take();
}

void CheckKeyboard(Grid& grid, Tree& tree) {
    grid.SetFocus();
    grid.SetCurSel(nullptr);
    Key(VK_DOWN);
    CHECK(grid.GetCurSel() == tree.group);
    Key(VK_DOWN);
    Key(VK_RIGHT);
    CHECK(grid.GetCurSel() == tree.inner);
    Key(VK_LEFT);
    CHECK(grid.GetCurSel() == tree.inner && !tree.inner->IsExpanded());
    Key(VK_LEFT);
    CHECK(grid.GetCurSel() == tree.number);
    Key(VK_DOWN);
    Key(VK_RIGHT);
    CHECK(tree.inner->IsExpanded() && grid.GetCurSel() == tree.inner);
    Key(VK_RETURN);
    CHECK(!tree.inner->IsExpanded());
    Key(VK_RETURN);
    Key(VK_END);
    CHECK(tree.inner->IsExpanded() && grid.GetCurSel() == tree.spin);
    Key(VK_DOWN);
    CHECK(grid.GetCurSel() == tree.spin);
    Key(VK_HOME);
    Key(VK_UP);
    CHECK(grid.GetCurSel() == tree.group && grid.GetDlgCtrlID() == 5);

    grid.SetCurSel(tree.number);
    Key(VK_TAB);
    CHECK(tree.number->IsInPlaceEditing());
    tree.number->m_pWndInPlace->SetWindowText(L"77");
    Key(VK_ESCAPE);
    CHECK(!tree.number->IsInPlaceEditing() && tree.number->GetValue().lVal != 77);
    grid.SendMessage(WM_CHAR, L'8', 1);
    CHECK(tree.number->IsInPlaceEditing());
    Key(VK_RETURN);
    CHECK(!tree.number->IsInPlaceEditing() && tree.number->GetValue().lVal == 8);
    tree.number->Enable(FALSE);
    grid.SendMessage(WM_CHAR, L'9', 1);
    CHECK(!tree.number->IsInPlaceEditing());
    tree.number->Enable();
    CHECK((grid.SendMessage(WM_GETDLGCODE) & (DLGC_WANTARROWS | DLGC_WANTCHARS)) == (DLGC_WANTARROWS | DLGC_WANTCHARS));
    Take();
}

void CheckMouse(Grid& grid, Tree& tree) {
    const int value = grid.GetListRect().left + grid.GetLeftColumnWidth() + 30;
    grid.SetCurSel(nullptr);
    Take();
    grid.Click(tree.number->GetRect(), 40);
    CHECK(Take() == "change number<-;set number<-;name number;" && !tree.number->IsInPlaceEditing());
    grid.Click(tree.number->GetRect(), value);
    CHECK(Take().empty() && tree.number->IsInPlaceEditing());
    grid.Click(tree.group->GetRect(), 5);
    CHECK(!tree.number->IsInPlaceEditing() && !tree.group->IsExpanded());
    grid.Click(tree.group->GetRect(), 5);
    CHECK(tree.group->IsExpanded());
    grid.Mouse(WM_LBUTTONDBLCLK, 60, tree.group->GetRect().CenterPoint().y);
    CHECK(!tree.group->IsExpanded());
    tree.group->Expand();
    grid.SetCurSel(tree.text);
    Take();
    grid.Mouse(WM_RBUTTONDOWN, value, tree.number->GetRect().CenterPoint().y);
    CHECK(Take() == "change number<text;kill text>number;set number<text;right new;" && !tree.number->IsInPlaceEditing());

    // The double click selects the next value of a list.
    grid.SetCurSel(tree.flag);
    const VARIANT_BOOL before = tree.flag->GetValue().boolVal;
    grid.Mouse(WM_LBUTTONDBLCLK, value, tree.flag->GetRect().CenterPoint().y);
    CHECK(tree.flag->GetValue().boolVal != before && grid.EndEditItem(FALSE));

    // A property without a value shows only its name.
    tree.text->hasValue = FALSE;
    grid.SetCurSel(nullptr);
    Take();
    grid.Click(tree.text->GetRect(), value);
    CHECK(Take() == "change text<-;set text<-;name text;" && !tree.text->IsInPlaceEditing());
    tree.text->hasValue = TRUE;
    grid.Mouse(WM_LBUTTONDOWN, 40, grid.GetListRect().bottom - 1);
    CHECK(!grid.GetCurSel());
    Take();
}

COLORREF Pixel(CMFCPropertyGridCtrl& grid, int x, int y) {
    CClientDC screen(&grid);
    CDC memory;
    memory.CreateCompatibleDC(&screen);
    CRect client;
    grid.GetClientRect(client);
    CBitmap bitmap;
    bitmap.CreateCompatibleBitmap(&screen, client.Width(), client.Height());
    CBitmap* old = memory.SelectObject(&bitmap);
    grid.SendMessage(WM_PRINTCLIENT, reinterpret_cast<WPARAM>(memory.m_hDC), PRF_CLIENT);
    const COLORREF color = memory.GetPixel(x, y);
    memory.SelectObject(old);
    return color;
}

void CheckColors(Grid& grid, Tree& tree) {
    const COLORREF back = RGB(24, 56, 103), text = RGB(112, 223, 31), title = RGB(10, 90, 10), line = RGB(200, 0, 0), about = RGB(90, 80, 0);
    grid.SetCustomColors(back, text, title, RGB(1, 2, 3), about, RGB(4, 5, 6), line);
    COLORREF colors[7]{};
    grid.GetCustomColors(colors[0], colors[1], colors[2], colors[3], colors[4], colors[5], colors[6]);
    CHECK(colors[0] == back && colors[3] == RGB(1, 2, 3) && colors[6] == line && grid.GetBkColor() == back && grid.GetTextColor() == text);
    grid.EnableDescriptionArea();
    const CRect number = tree.number->GetRect(), group = tree.group->GetRect(), list = grid.GetListRect();
    const int split = list.left + grid.GetLeftColumnWidth();
    CHECK(Pixel(grid, list.right - 2, number.top + 2) == back && Pixel(grid, split, number.top + 2) == line);
    CHECK(Pixel(grid, 60, number.bottom) == line && Pixel(grid, list.right - 2, group.top + 2) == back);
    CHECK(Pixel(grid, split, group.top + 2) == back && Pixel(grid, 20, list.bottom + 2) == about);
    grid.SetVSDotNetLook();
    CHECK(Pixel(grid, list.right - 2, group.top + 2) == title && Pixel(grid, 2, number.top + 2) == title);
    grid.SetGroupNameFullWidth(FALSE);
    CHECK(Pixel(grid, list.right - 2, number.top + 2) == back);
    grid.SetGroupNameFullWidth();
    grid.SetVSDotNetLook(FALSE);

    CHECK(grid.EditItem(tree.number));
    CClientDC dc(tree.number->m_pWndInPlace);
    const auto brush = reinterpret_cast<HBRUSH>(grid.SendMessage(WM_CTLCOLOREDIT, reinterpret_cast<WPARAM>(dc.m_hDC),
                                                               reinterpret_cast<LPARAM>(tree.number->m_pWndInPlace->m_hWnd)));
    LOGBRUSH info{};
    CHECK(::GetObject(brush, sizeof(info), &info) && info.lbColor == back && dc.GetTextColor() == text && dc.GetBkColor() == back);
    CHECK(grid.EndEditItem(FALSE));
    grid.EnableDescriptionArea(FALSE);
    grid.SetCustomColors(CLR_INVALID, CLR_INVALID, CLR_INVALID, CLR_INVALID, CLR_INVALID, CLR_INVALID, CLR_INVALID);
    Take();
}

void CheckScrolling(Host& host) {
    Grid grid;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE | WS_BORDER, CRect(0, 0, 200, 100), &host, 6));
    CRect window, client;
    grid.GetWindowRect(window);
    grid.GetClientRect(client);
    CHECK(client.Width() == window.Width() - 4);    // one more pixel than the frame of the window
    grid.EnableHeaderCtrl(FALSE);
    std::vector<Property*> rows;
    for (int i = 0; i < 20; ++i) {
        rows.push_back(new Property(L"row", Number(i)));
        grid.AddProperty(rows.back());
    }
    const int height = grid.GetRowHeight(), page = client.Height() / height - 1, last = 20 - page + 1;
    CHECK(grid.m_nVertScrollTotal == 20 && grid.m_nVertScrollPage == page && grid.GetScrollBarCtrl(SB_VERT) == &grid.m_wndScrollVert);
    CHECK(!grid.GetScrollBarCtrl(SB_HORZ) && grid.GetListRect().right == client.right - ::GetSystemMetrics(SM_CXVSCROLL));
    const auto scroll = [&](int code, int position = 0) {
        grid.SendMessage(WM_VSCROLL, MAKEWPARAM(code, position), reinterpret_cast<LPARAM>(grid.m_wndScrollVert.m_hWnd));
        CHECK(rows[0]->GetRect().top == -1 - grid.m_nVertScrollOffset * height);
        return grid.m_nVertScrollOffset;
    };
    CHECK(scroll(SB_LINEDOWN) == 1 && scroll(SB_PAGEDOWN) == 1 + page && scroll(SB_LINEUP) == page && scroll(SB_BOTTOM) == last);
    CHECK(scroll(SB_LINEDOWN) == last && scroll(SB_THUMBPOSITION, 3) == 3 && scroll(SB_TOP) == 0 && scroll(SB_LINEUP) == 0);
    CHECK(grid.m_wndScrollVert.GetScrollPos() == 0);
    grid.SendMessage(WM_MOUSEWHEEL, MAKEWPARAM(0, -2 * WHEEL_DELTA), 0);
    CHECK(grid.m_nVertScrollOffset == 2);
    scroll(SB_TOP);
    grid.EnsureVisible(rows[1]);
    CHECK(grid.m_nVertScrollOffset == 0);
    grid.EnsureVisible(rows[page + 5]);
    CRect visible;
    CHECK(grid.m_nVertScrollOffset > 0 && visible.IntersectRect(rows[page + 5]->GetRect(), grid.GetListRect()));

    // An editor keeps its place. It closes before the list scrolls.
    scroll(SB_TOP);
    CHECK(grid.EditItem(rows[2]) && rows[2]->IsInPlaceEditing());
    scroll(SB_LINEDOWN);
    CHECK(!rows[2]->IsInPlaceEditing());
    while (grid.GetPropertyCount() > 2) {
        CMFCPropertyGridProperty* first = grid.GetProperty(0);
        CHECK(grid.DeleteProperty(first));
    }
    CHECK(grid.m_nVertScrollTotal == 0 && grid.m_nVertScrollOffset == 0 && grid.GetListRect().right == client.right);
    grid.DestroyWindow();
    CHECK(grid.GetPropertyCount() == 0);
    Take();
}

// Grids in a dialog and in a window inside of it, side by side with the one in the frame.
void CheckParents(Host& host, Grid& other, Tree& tree) {
    CHECK(other.m_bControlBarColors && other.DrawControlBarColors());
    struct {
        DLGTEMPLATE dialog;
        WORD menu, windowClass, title;
    } resource{{WS_POPUP | WS_VISIBLE, 0, 0, 0, 0, 200, 150}};
    CDialog dialog;
    CHECK(dialog.CreateIndirect(&resource.dialog, &host));
    CWnd panel;
    CHECK(panel.Create(AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE | WS_BORDER, CRect(5, 5, 250, 250), &dialog, 1));
    Grid grid, nested;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(260, 0, 400, 150), &dialog, 2) && !grid.m_bControlBarColors);
    CHECK(nested.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(3, 3, 150, 150), &panel, 3) && nested.m_bControlBarColors);
    auto* first = new Property(L"first", Number(1));
    auto* second = new Property(L"second", Number(2));
    grid.AddProperty(first);
    nested.AddProperty(second);
    nested.SetOwner(&host);
    CHECK(nested.EditItem(second));
    second->m_pWndInPlace->SetWindowText(L"3");
    host.changes = 0;
    CHECK(grid.EditItem(first) && !second->IsInPlaceEditing() && host.changes == 1 && host.id == 3 && host.last == second);
    CHECK(other.EditItem(tree.number) && !first->IsInPlaceEditing() && tree.number->IsInPlaceEditing());
    dialog.DestroyWindow();
    CHECK(!grid.m_hWnd && !nested.m_hWnd && tree.number->IsInPlaceEditing() && other.EndEditItem(FALSE));
    Take();
}

void CheckDeletion(Grid& grid, Tree& tree, Host& host) {
    CHECK(grid.EditItem(tree.text));
    tree.text->m_pWndInPlace->SetWindowText(L"other");
    grid.SetCurSel(tree.text);
    CMFCPropertyGridProperty* edited = tree.number;
    CHECK(grid.EditItem(edited) && grid.DeleteProperty(edited) && !edited && !grid.GetCurSel());
    CHECK(tree.group->GetSubItemsCount() == 2 && tree.text->FormatProperty() == L"other");
    grid.DestroyWindow();
    CHECK(grid.GetPropertyCount() == 0);
    host.SetFocus();
    Take();
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), SW_SHOW) && AfxOleInit());
    app.InitInstance();
    CheckTree();
    CheckValues();

    auto& host = *new Host;
    CHECK(host.Create(nullptr, L"host", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CRect(20, 20, 620, 560)));
    app.m_pMainWnd = &host;
    host.ShowWindow(SW_SHOW);
    Grid grid;
    CHECK(grid.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 300, 400), &host, 5));
    Tree tree(grid);
    grid.UpdateWindow();
    CheckLayout(grid, tree);
    CheckSplitter(grid);
    CheckEditing(grid, tree, host);
    CheckOptions(grid, tree);
    CheckKeyboard(grid, tree);
    CheckMouse(grid, tree);
    CheckColors(grid, tree);
    CheckScrolling(host);
    CheckParents(host, grid, tree);
    CheckDeletion(grid, tree, host);
    std::puts("Property grid tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
