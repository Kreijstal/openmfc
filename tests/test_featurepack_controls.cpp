// SDK-compiled tests for Feature Pack controls and their message routing.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxtoolbarslistcheckbox.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct ImageButton : CMFCButton {
    int stages = 0;
    void OnFillBackground(CDC* dc, const CRect& bounds) override {
        stages = stages * 10 + 1;
        CMFCButton::OnFillBackground(dc, bounds);
    }
    void OnDrawBorder(CDC* dc, CRect& bounds, UINT state) override {
        stages = stages * 10 + 2;
        CMFCButton::OnDrawBorder(dc, bounds, state);
    }
    void OnDraw(CDC* dc, const CRect& bounds, UINT state) override {
        stages = stages * 10 + 3;
        CMFCButton::OnDraw(dc, bounds, state);
    }
    void testImages() {
        HBITMAP image = ::CreateBitmap(9, 8, 1, 32, nullptr);
        CHECK(image != nullptr);
        SetImage(image, FALSE, image, FALSE, image);
        SetCheckedImage(image, FALSE, image, FALSE, image);
        CHECK(m_Image.GetCount() == 1 && m_ImageHot.GetCount() == 1 && m_ImageDisabled.GetCount() == 1);
        CHECK(m_ImageChecked.GetCount() == 1 && m_ImageCheckedHot.GetCount() == 1 && m_ImageCheckedDisabled.GetCount() == 1);
        CHECK(m_sizeImage == CSize(9, 8));
        CHECK(::DeleteObject(image));
        CHECK(::GetObjectType(GetBitmap()) == OBJ_BITMAP);
        ClearImages(TRUE);
        CHECK(m_Image.GetCount() == 1 && m_ImageChecked.GetCount() == 0);
        HICON icon = ::LoadIconW(nullptr, IDI_APPLICATION);
        SetImage(icon, FALSE, nullptr, nullptr, TRUE);
        CHECK(m_Image.GetCount() == 1 && m_sizeImage.cx > 0 && m_sizeImage.cy > 0);
        CleanUp();
        CHECK(m_Image.GetCount() == 0 && m_sizeImage == CSize(0, 0));
    }
};

void testButton(CWnd& frame) {
    ImageButton button;
    CHECK(button.Create(L"Toggle", WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, CRect(0, 0, 110, 60), &frame, 543));
    CHECK(button.IsCheckBox() && button.IsAutoCheck() && !button.IsChecked());
    button.SetCheck(BST_CHECKED);
    CHECK(button.GetCheck() == BST_CHECKED && button.IsChecked());
    button.SetCheck(BST_UNCHECKED);
    CHECK(!button.IsChecked());
    button.testImages();
    button.SetTooltip(L"Tooltip text");
    CHECK(button.GetToolTipCtrl().GetSafeHwnd());
    button.SetTooltip(nullptr);
    auto size = button.SizeToContent(TRUE);
    CHECK(size.cx > 0 && size.cy > 0);
    HDC dc = ::GetDC(button.GetSafeHwnd());
    DRAWITEMSTRUCT draw{};
    draw.hDC = dc;
    draw.CtlType = ODT_BUTTON;
    draw.CtlID = 543;
    draw.hwndItem = button.GetSafeHwnd();
    draw.itemAction = ODA_DRAWENTIRE;
    ::GetClientRect(draw.hwndItem, &draw.rcItem);
    button.stages = 0;
    button.CMFCButton::DrawItem(&draw);
    CHECK(button.stages == 123);
    ::ReleaseDC(draw.hwndItem, dc);
    CHECK(button.DestroyWindow());
}

struct EditableList : CVSListBox {
    bool allowRemoval = false;
    int up = -1, down = -1, renamed = -1, added = -1;
    int custom = 0;
    int stdIndex(UINT bit) const { return GetStdButtonNum(bit); }
    HWND button(int i) const {
        auto pos = m_lstButtons.FindIndex(i);
        return pos ? m_lstButtons.GetAt(pos)->GetSafeHwnd() : nullptr;
    }
    void OnClickButton(int index) override {
        if (GetButtonID(index) == 42) ++custom;
        else CVSListBoxBase::OnClickButton(index);
    }
    BOOL OnBeforeRemoveItem(int) override { return allowRemoval; }
    void OnAfterMoveItemUp(int index) override { up = index; }
    void OnAfterMoveItemDown(int index) override { down = index; }
    void OnAfterRenameItem(int index) override { renamed = index; }
    void OnAfterAddItem(int index) override { added = index; }
    void press(WORD key) {
        NMLVKEYDOWN event{};
        event.hdr = {m_pWndList->m_hWnd, 1, LVN_KEYDOWN};
        event.wVKey = key;
        ::SendMessageW(m_hWnd, WM_NOTIFY, 1, reinterpret_cast<LPARAM>(&event));
    }
};

void testEditableList(CWnd& frame) {
    EditableList list;
    CHECK(list.IsKindOf(RUNTIME_CLASS(CVSListBoxBase)));
    CHECK(!list.GetButtonsCount() && !list.IsCreatingNewItem());
    CHECK(list.GetButtonNum(1) == -1 && list.GetButtonID(0) == 0);
    CHECK(list.Create(L"Targets", WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 300, 160), &frame, 541));
    CHECK(list.m_pWndList && ::IsWindow(list.m_pWndList->m_hWnd));
    CHECK(::GetDlgItem(list.m_hWnd, 1) == list.m_pWndList->m_hWnd);
    CHECK(list.SetStandardButtons());
    CHECK(list.GetButtonsCount() == 4);
    CHECK(list.GetButtonID(0) == AFX_VSLISTBOX_BTN_NEW_ID);
    CHECK(list.GetButtonNum(AFX_VSLISTBOX_BTN_DOWN_ID) == 3);
    CHECK(list.stdIndex(AFX_VSLISTBOX_BTN_DELETE) == 1 && list.stdIndex(AFX_VSLISTBOX_BTN_UP) == 2);
    CHECK(list.AddButton(555, L"Extra", VK_F8, 0, 42));
    CHECK(list.GetButtonsCount() == 5 && list.GetButtonNum(42) == 4);
    CHECK(list.button(4) && list.EnableButton(4, FALSE) && !::IsWindowEnabled(list.button(4)));
    CHECK(list.EnableButton(4, TRUE) && ::IsWindowEnabled(list.button(4)));
    list.EnableBrowseButton(TRUE);
    list.SetGrayDisabledButtons(TRUE);
    CHECK(list.IsBrowseButton() && list.IsGrayDisabledButtons());
    list.EnableBrowseButton(FALSE);
    CHECK(!list.IsBrowseButton());
    ::SendMessageW(list.button(4), BM_CLICK, 0, 0);
    CHECK(list.custom == 1);
    list.press(VK_F8);
    CHECK(list.custom == 2);
    constexpr DWORD_PTR userData = 0x1ff002211ccULL;
    CHECK(list.AddItem(L"One", userData) == 0);
    CHECK(list.AddItem(L"Two", 2) == 1);
    CHECK(list.AddItem(L"Three", 3) == 2);
    CHECK(list.GetCount() == 3 && list.GetSelItem() == 0);
    CHECK(list.GetItemData(0) == userData && list.GetItemText(0) == L"One");
    list.OnClickButton(3);
    CHECK(list.GetSelItem() == 1 && list.GetItemData(1) == userData);
    CHECK(list.GetItemText(1) == L"One" && list.down >= 0);
    list.OnClickButton(2);
    CHECK(list.GetSelItem() == 0 && list.GetItemText(0) == L"One" && list.up >= 0);
    list.OnEndEditLabel(L"Changed");
    CHECK(list.renamed == 0 && list.GetItemText(0) == L"Changed");
    list.OnClickButton(1);
    CHECK(list.GetCount() == 3);
    list.allowRemoval = true;
    list.press(VK_DELETE);
    CHECK(list.GetCount() == 2 && list.GetItemText(0) == L"Two");
    list.OnClickButton(0);
    CHECK(list.IsCreatingNewItem() && list.GetCount() == 3);
    CHECK(ListView_GetEditControl(list.m_pWndList->m_hWnd));
    list.OnEndEditLabel(L"Four");
    CHECK(list.added == 2 && !list.IsCreatingNewItem() && list.GetItemText(2) == L"Four");
    CHECK(list.DestroyWindow());
}

struct CheckList : CMFCToolBarsListCheckBox {
    void run(CWnd& parent) {
        CHECK(Create(WS_CHILD | WS_VISIBLE | LBS_HASSTRINGS | LBS_NOTIFY,
                     CRect(0, 0, 180, 90), &parent, 121));
        CHECK(GetStyle() & LBS_OWNERDRAWFIXED);
        CHECK(GetCheckStyle() == 0 && m_arCheckData.IsEmpty());
        CHECK(AddString(L"File") == 0 && AddString(L"Edit") == 1);
        CHECK(m_arCheckData.GetSize() == 2 && IsCheckEnabled(0) && IsCheckEnabled(1));
        CHECK(SetItemData(0, 0x12345678abcdef01ULL) != LB_ERR);
        CHECK(SetItemData(1, 0x350) != LB_ERR);
        EnableCheck(1, FALSE);
        SetCheckStyle(BS_AUTO3STATE);
        SetCheck(0, BST_INDETERMINATE);
        CHECK(GetCheck(0) == BST_INDETERMINATE);
        CHECK(InsertString(0, L"New") == 0 && m_arCheckData.GetSize() == 3);
        CHECK(IsCheckEnabled(0) && IsCheckEnabled(1) && !IsCheckEnabled(2));
        CHECK(GetCheck(1) == BST_INDETERMINATE && GetItemData(1) == 0x12345678abcdef01ULL);
        CHECK(GetItemData(2) == 0x350 && GetCheck(2) == BST_UNCHECKED);
        CHECK(SetCurSel(2) == 2);
        SendMessage(WM_KEYDOWN, VK_SPACE, 1);
        CHECK(GetCheck(2) == BST_UNCHECKED);
        EnableCheck(2, TRUE);
        SendMessage(WM_KEYDOWN, VK_SPACE, 1);
        CHECK(GetCheck(2) == BST_CHECKED);
        CHECK(DeleteString(0) == 2 && m_arCheckData.GetSize() == 2);
        CHECK(GetCheck(0) == BST_INDETERMINATE && GetItemData(0) == 0x12345678abcdef01ULL);
        CHECK(GetCheck(1) == BST_CHECKED && GetItemData(1) == 0x350);
        Enable(1, FALSE);
        CHECK(!IsEnabled(1) && IsCheckEnabled(1));
        SendMessage(WM_KEYDOWN, VK_SPACE, 1);
        CHECK(GetCheck(1) == BST_CHECKED);
        ResetContent();
        CHECK(m_arCheckData.IsEmpty() && !GetCount());
        CHECK(AddString(L"Open") == 0 && !GetCheck(0) && IsEnabled(0) && IsCheckEnabled(0));
        CHECK(DestroyWindow());
    }
};

void testListInstance(CWnd& frame) {
    CVSListBox list;
    CHECK(list.Create(L"Plain", WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 150), &frame, 542));
    CHECK(list.SetStandardButtons(AFX_VSLISTBOX_BTN_NEW | AFX_VSLISTBOX_BTN_DOWN));
    CHECK(list.GetButtonsCount() == 2 && list.GetButtonNum(AFX_VSLISTBOX_BTN_DELETE_ID) == -1);
    CHECK(list.AddItem(L"One", 5) == 0);
    CHECK(list.AddItem(L"Two", 8) == 1);
    CHECK(list.AddItem(L"Before", 24, 0) == 0);
    CHECK(list.GetSelItem() == 0 && list.GetItemData(0) == 24);
    CHECK(!list.RemoveItem(2) && list.GetCount() == 2);
    CHECK(list.RemoveItem(0) && list.GetSelItem() == 0);
    CHECK(list.GetItemText(0) == L"One");
    CHECK(list.DestroyWindow());
}
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&init));
    CWnd frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
                         CRect(0, 0, 320, 200), nullptr, 0));
    testButton(frame);
    testEditableList(frame);
    testListInstance(frame);
    CheckList().run(frame);
    std::puts("Feature pack controls tests passed");
}
