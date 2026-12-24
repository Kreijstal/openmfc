// CMFCToolBarEditBoxButton in a toolbar and without a window. Runs against either library.
#include <afxwin.h>
#include <afxole.h>
#include <afxcontrolbars.h>

#include <cstdio>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {
public:
    using CWinAppEx::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {
public:
    int accelerators = 0;

    void SetAccelerators() {
        ACCEL keys[] = {{FVIRTKEY | FCONTROL, 'C', 300}, {FVIRTKEY | FCONTROL, 'V', 300}, {FVIRTKEY | FCONTROL, 'X', 300},
                        {FVIRTKEY | FCONTROL, 'Z', 300}, {FVIRTKEY | FCONTROL, 'T', 300}};
        m_hAccelTable = ::CreateAcceleratorTable(keys, _countof(keys));
    }
    BOOL OnCommand(WPARAM wParam, LPARAM lParam) override {
        if (LOWORD(wParam) != 300) return CFrameWndEx::OnCommand(wParam, lParam);
        ++accelerators;
        return TRUE;
    }
};

class Bar : public CMFCToolBar {
public:
    using CMFCToolBar::InsertButton;
    static void Customize(BOOL on) { CMFCToolBar::SetCustomizeMode(on); }
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}   // the commands have no handlers
};

class EditBox : public CMFCToolBarEditBoxButton {
public:
    EditBox() = default;
    EditBox(UINT id, int width = 0, DWORD style = ES_AUTOHSCROLL) : CMFCToolBarEditBoxButton(id, 0, style, width) {}
    using CMFCToolBarEditBoxButton::SetHotEdit;
    using CMFCToolBarEditBoxButton::m_bChangingText;
    using CMFCToolBarEditBoxButton::m_bHorz;
    using CMFCToolBarEditBoxButton::m_bIsHidden;
    using CMFCToolBarEditBoxButton::m_bIsHotEdit;
    using CMFCToolBarEditBoxButton::m_dwStyle;
    using CMFCToolBarEditBoxButton::m_iWidth;
    using CMFCToolBarEditBoxButton::m_pWndEdit;
    using CMFCToolBarEditBoxButton::m_rect;
    using CMFCToolBarEditBoxButton::m_sizeText;
    using CMFCToolBarEditBoxButton::m_strContents;

    BOOL editable = TRUE;
    int shown = 0, hidden = 0, moved = 0;

    BOOL IsEditable() const override { return editable; }
    void OnShowEditbox(BOOL show) override { ++(show ? shown : hidden); }
    void OnMove() override {
        ++moved;
        CMFCToolBarEditBoxButton::OnMove();
    }
    CString Text() const {
        CString text;
        m_pWndEdit->GetWindowText(text);
        return text;
    }
    CRect Bounds() const {
        CRect bounds;
        m_pWndEdit->GetWindowRect(bounds);
        m_pWndEdit->GetParent()->ScreenToClient(bounds);
        return bounds;
    }
};

}  // namespace

class Manager : public CMFCVisualManager {
    DECLARE_DYNCREATE(Manager)
public:
    static int borders;
    static BOOL disabled, highlighted;
    static CRect border;
    void OnDrawEditBorder(CDC*, CRect rect, BOOL isDisabled, BOOL isHighlighted, CMFCToolBarEditBoxButton*) override {
        ++borders;
        border = rect;
        disabled = isDisabled;
        highlighted = isHighlighted;
    }
};
int Manager::borders;
BOOL Manager::disabled, Manager::highlighted;
CRect Manager::border;
IMPLEMENT_DYNCREATE(Manager, CMFCVisualManager)

namespace {

template<class Call> bool ThrowsInvalidArgument(Call call) {
    try {
        call();
    } catch (CInvalidArgException* error) {
        error->Delete();
        return true;
    }
    return false;
}

CSize Measure(EditBox& box, CDC& dc, BOOL horizontal) { return box.OnCalculateSize(&dc, CSize(23, 40), horizontal); }

void CheckWithoutWindow(CWnd& window) {
    EditBox plain, first(5, 33, ES_NUMBER | WS_BORDER), narrow(6, -4, 0);
    CHECK(plain.m_iWidth == 150 && plain.m_dwStyle == (WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL) && plain.m_bHorz);
    CHECK(first.m_iWidth == 33 && first.m_dwStyle == (WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER));
    CHECK(narrow.m_iWidth == -4 && !first.GetEditBox() && !first.GetContextMenuID());
    CHECK(!first.GetHwnd() && first.HaveHotBorder() && first.CanBeStretched());
    CHECK(!first.OnClick(&window) && !first.NotifyCommand(EN_UPDATE) && !first.NotifyCommand(EN_CHANGE));

    first.OnSize(70);
    CHECK(first.m_iWidth == 70 && first.m_rect == CRect(0, 0, 70, 0) && first.moved == 1);
    first.OnShow(TRUE);
    CHECK(first.moved == 1 && !first.shown);
    first.SetContents(L"text");
    first.SetContextMenuID(9);
    first.m_strText = L"Label";
    first.m_rect = CRect(1, 2, 3, 4);

    EditBox copy(8);
    copy.CopyFrom(first);
    CHECK(copy.m_nID == 5 && copy.m_strText == L"Label" && copy.m_strContents == L"text" && copy.m_iWidth == 70);
    CHECK(copy.m_dwStyle == first.m_dwStyle && copy.GetContextMenuID() == 9 && copy.m_rect == CRect(0, 0, 0, 0));
}

void CheckSizes(CWnd& window) {
    CClientDC dc(&window);
    EditBox box(5, 60);
    CHECK(Measure(box, dc, TRUE) == CSize(60, 40) && box.m_sizeText == CSize(0, 0));
    box.m_strText = L"Two words";
    box.m_bText = TRUE;
    CHECK(Measure(box, dc, TRUE) == CSize(60, 40));   // only a label below needs space
    box.m_bTextBelow = TRUE;
    const CSize size = Measure(box, dc, TRUE);
    CHECK(size.cx == 60 && box.m_sizeText.cy > 0 && size.cy == 40 + box.m_sizeText.cy);
    // The label is centered below the button.
    box.m_rect = CRect(10, 0, 110, 30);
    box.m_sizeText = CSize(40, 12);
    CHECK(box.GetInvalidateRect() == CRect(40, 0, 80, 42));
    CHECK(Measure(box, dc, FALSE).cx == 23 && box.m_sizeText == CSize(0, 0) && !box.m_bHorz);
    CHECK(box.GetInvalidateRect() == box.m_rect);
    box.SetVisible(FALSE);
    CHECK(Measure(box, dc, TRUE) == CSize(0, 0) && !box.m_bHorz);
}

void CheckWindow(Bar& bar, EditBox& box) {
    CEdit* edit = box.GetEditBox();
    CHECK(edit && box.GetHwnd() == edit->m_hWnd && edit->GetParent() == &bar && edit->GetDlgCtrlID() == int(box.m_nID));
    CHECK(edit->IsKindOf(RUNTIME_CLASS(CMFCEditBrowseCtrl)) && !box.HaveHotBorder());

    const int height = afxGlobalData.GetTextHeight();
    box.m_sizeText = CSize(0, 0);
    box.m_rect = CRect(10, 5, 100, 5 + height + 20);
    box.OnMove();
    CHECK(box.Bounds() == CRect(13, 15, 97, 15 + height));
    box.m_sizeText = CSize(20, 8);
    box.OnMove();
    CHECK(box.Bounds() == CRect(13, 11, 97, 11 + height));
    box.m_sizeText = CSize(20, 50);   // not above the button
    box.OnSize(60);
    CHECK(box.Bounds() == CRect(13, 5, 67, 5 + height) && box.m_iWidth == 60);
    CRect border;
    box.GetEditBorder(border);
    CHECK(border == CRect(12, 4, 68, 6 + height));

    box.shown = box.hidden = box.moved = 0;
    box.OnShow(FALSE);
    CHECK(!box.IsWindowVisible() && box.hidden == 1 && !box.moved && box.HaveHotBorder() && !box.OnClick(&bar));
    box.OnMove();
    box.m_rect.OffsetRect(20, 0);
    CHECK(box.Bounds().left == 13);
    box.OnShow(TRUE);
    CHECK(box.IsWindowVisible() && box.shown == 1 && box.Bounds().left == 33 && box.OnClick(&bar));

    CClientDC dc(&bar);
    box.shown = box.hidden = 0;
    Measure(box, dc, FALSE);
    CHECK(!box.IsWindowVisible() && box.hidden == 1);
    box.m_bIsHidden = TRUE;
    Measure(box, dc, TRUE);
    CHECK(!box.IsWindowVisible() && !box.shown);
    box.m_bIsHidden = FALSE;
    Measure(box, dc, TRUE);
    CHECK(box.IsWindowVisible() && box.shown == 1);

    box.SetStyle(TBBS_DISABLED);
    CHECK(!edit->IsWindowEnabled() && box.m_nStyle == TBBS_DISABLED);
    box.SetStyle(0);
    CHECK(edit->IsWindowEnabled());

    edit->SetFont(nullptr);
    box.OnGlobalFontsChanged();
    CHECK(reinterpret_cast<HGDIOBJ>(edit->SendMessage(WM_GETFONT)) == afxGlobalData.fontRegular.m_hObject);
    dc.SetTextColor(1);
    CHECK(box.OnCtlColor(&dc, CTLCOLOR_EDIT) == static_cast<HBRUSH>(afxGlobalData.brWindow.m_hObject));
    CHECK(dc.GetTextColor() == afxGlobalData.clrWindowText && dc.GetBkColor() == afxGlobalData.clrWindow);

    CToolTipCtrl tips;
    CHECK(tips.Create(&bar));
    CString tip = L"Tip";
    CHECK(box.OnUpdateToolTip(&bar, 0, tips, tip) && tips.GetToolCount() == 1);

    box.m_strText = L"Label";
    CAccessibilityData data;
    CHECK(box.SetACCData(&bar, data) && data.m_nAccRole == ROLE_SYSTEM_TEXT && data.m_bAccState == STATE_SYSTEM_FOCUSABLE);
    CHECK(data.m_strAccValue == L"Label");
    edit->SetFocus();
    CHECK(box.SetACCData(&bar, data) && data.m_bAccState == (STATE_SYSTEM_FOCUSABLE | STATE_SYSTEM_FOCUSED));
    AfxGetMainWnd()->SetFocus();
}

void CheckDrawing(EditBox& box) {
    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    const auto draw = [&](BOOL customizing, BOOL hot) {
        Manager::borders = 0;
        dc.SetTextColor(1);
        box.OnDraw(&dc, box.m_rect, nullptr, TRUE, customizing, hot);
    };
    CRect border;
    box.GetEditBorder(border);
    box.m_bTextBelow = FALSE;
    draw(FALSE, TRUE);
    CHECK(Manager::borders == 1 && Manager::border == border && !Manager::disabled && !Manager::highlighted);
    CHECK(dc.GetTextColor() == 1);
    box.SetHotEdit(TRUE);
    draw(FALSE, FALSE);
    CHECK(box.m_bIsHotEdit && Manager::highlighted);
    box.SetHotEdit(FALSE);
    CMFCToolBarEditBoxButton::SetFlatMode(FALSE);
    draw(FALSE, FALSE);
    CHECK(Manager::highlighted && !CMFCToolBarEditBoxButton::IsFlatMode());
    CMFCToolBarEditBoxButton::SetFlatMode();

    box.m_bTextBelow = TRUE;
    draw(FALSE, FALSE);
    CHECK(dc.GetTextColor() == afxGlobalData.clrBtnText);
    CMFCToolBar::SetHotTextColor(RGB(1, 2, 3));
    draw(FALSE, TRUE);
    CHECK(dc.GetTextColor() == RGB(1, 2, 3));
    CMFCToolBar::SetHotTextColor(COLORREF(-1));
    box.m_nStyle = TBBS_DISABLED;
    draw(FALSE, TRUE);
    CHECK(Manager::disabled && dc.GetTextColor() == afxGlobalData.clrGrayedText);
    draw(TRUE, FALSE);
    CHECK(!Manager::disabled);
    box.editable = FALSE;
    draw(TRUE, FALSE);
    CHECK(Manager::disabled);
    box.editable = TRUE;
    box.m_nStyle = 0;
    box.m_bTextBelow = FALSE;

    box.OnShow(FALSE);
    draw(FALSE, FALSE);
    CHECK(!Manager::borders);   // a button like others
    box.OnShow(TRUE);
    EditBox other(9);
    CHECK(other.OnDrawOnCustomizeList(&dc, CRect(5, 0, 205, 22), FALSE) == 200);
}

void CheckContents(Bar& bar, EditBox& box) {
    auto& same = *new EditBox(box.m_nID, 50);
    auto& other = *new EditBox(62, 50);
    bar.InsertButton(&same);
    bar.InsertButton(&other);
    bar.AdjustLayout();

    // A change of one box reaches all boxes with the command.
    box.SetContents(L"one");
    CHECK(box.Text() == L"one" && same.Text() == L"one" && same.m_strContents == L"one" && other.Text().IsEmpty());
    same.m_pWndEdit->SetWindowText(L"typed");
    CHECK(box.Text() == L"typed" && box.m_strContents == L"typed" && !box.m_bChangingText);
    CHECK(box.NotifyCommand(EN_UPDATE) && !box.NotifyCommand(EN_CHANGE) && !box.NotifyCommand(EN_KILLFOCUS));

    CHECK(EditBox::GetByCmd(box.m_nID) == &box && !EditBox::GetByCmd(9999));
    CHECK(EditBox::SetContentsAll(box.m_nID, L"all") && same.Text() == L"all" && EditBox::GetContentsAll(box.m_nID) == L"all");
    box.m_strContents = L"old";   // the text of the window counts
    CHECK(EditBox::GetContentsAll(box.m_nID) == L"all");
    box.m_strContents = L"all";
    CHECK(!EditBox::SetContentsAll(9999, L"none") && EditBox::GetContentsAll(9999).IsEmpty());

    bar.InsertButton(new CMFCToolBarButton(77, 0));
    CHECK(ThrowsInvalidArgument([] { EditBox::GetByCmd(77); }));
    CHECK(ThrowsInvalidArgument([] { EditBox::GetContentsAll(77); }));
    CHECK(ThrowsInvalidArgument([] { EditBox::SetContentsAll(77, L"x"); }));

    EditBox page(box.m_nID);   // for the customization dialog
    page.OnAddToCustomizePage();
    CHECK(page.m_iWidth == box.m_iWidth && page.m_strContents == L"all" && !page.GetEditBox());
}

void CheckArchive(EditBox& box) {
    CMemFile file;
    {
        CArchive archive(&file, CArchive::store);
        box.SetContextMenuID(12);
        box.SetContents(L"saved");
        box.Serialize(archive);
        EditBox closed(7);
        closed.m_strContents = L"lost";   // only the text of a window is saved
        closed.Serialize(archive);
    }
    file.SeekToBegin();
    CArchive archive(&file, CArchive::load);
    EditBox loaded, empty;
    loaded.Serialize(archive);
    empty.Serialize(archive);
    CHECK(loaded.m_nID == box.m_nID && loaded.m_iWidth == box.m_iWidth && loaded.m_dwStyle == box.m_dwStyle);
    CHECK(loaded.m_strContents == L"saved" && loaded.GetContextMenuID() == 12 && loaded.m_rect.Width() == box.m_iWidth);
    CHECK(empty.m_nID == 7 && empty.m_strContents.IsEmpty() && empty.m_iWidth == 150);
}

void CheckCustomizing(EditBox& box) {
    Bar::Customize(TRUE);
    box.editable = FALSE;
    box.SetStyle(0);
    CHECK(!box.m_pWndEdit->IsWindowEnabled());
    box.editable = TRUE;
    box.SetStyle(TBBS_DISABLED);
    CHECK(box.m_pWndEdit->IsWindowEnabled());
    COleDataSource source;
    CHECK(box.PrepareDrag(source));
    COleDataObject data;
    data.Attach(static_cast<IDataObject*>(source.GetInterface(&IID_IDataObject)), FALSE);
    CMFCToolBarButton* dragged = CMFCToolBarButton::CreateFromOleData(&data);
    CHECK(dragged && dragged->IsKindOf(RUNTIME_CLASS(CMFCToolBarEditBoxButton)) && dragged->m_nID == box.m_nID);
    CHECK(!static_cast<CMFCToolBarEditBoxButton*>(dragged)->GetEditBox());
    delete dragged;
    Bar::Customize(FALSE);
    box.SetStyle(0);
}

// The clipboard belongs to all programs, so the messages stop here.
WNDPROC editProcedure;
UINT lastEditCommand;
LRESULT CALLBACK KeepClipboard(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CUT || message == WM_COPY || message == WM_PASTE || message == EM_UNDO) {
        lastEditCommand = message;
        return 0;
    }
    return ::CallWindowProc(editProcedure, window, message, wParam, lParam);
}

void PressControl(HWND target, UINT key) {
    BYTE keys[256]{};
    keys[VK_CONTROL] = keys[VK_LCONTROL] = 0x80;
    ::SetKeyboardState(keys);
    MSG event{target, WM_KEYDOWN, key, 1};
    AfxPreTranslateMessage(&event);
    keys[VK_CONTROL] = keys[VK_LCONTROL] = 0;
    ::SetKeyboardState(keys);
}

void CheckAccelerators(Frame& frame, EditBox& box) {
    frame.SetAccelerators();
    frame.SetFocus();
    PressControl(frame.m_hWnd, 'C');
    CHECK(frame.accelerators == 1);
    const HWND edit = box.GetHwnd();
    editProcedure = reinterpret_cast<WNDPROC>(::SetWindowLongPtr(edit, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(KeepClipboard)));
    ::SetFocus(edit);
    CHECK(::GetFocus() == edit && box.HasFocus() && box.m_bIsHotEdit);
    const struct { UINT key, command; } commands[] = {{'C', WM_COPY}, {'V', WM_PASTE}, {'X', WM_CUT}, {'Z', EM_UNDO}};
    for (const auto& item : commands) {
        lastEditCommand = 0;
        PressControl(edit, item.key);
        CHECK(lastEditCommand == item.command && frame.accelerators == 1);
    }
    frame.SetFocus();
    CHECK(!box.m_bIsHotEdit);
    ::SetWindowLongPtr(edit, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(editProcedure));
}

void CheckParents(Frame& frame, Bar& bar, EditBox& box) {
    box.SetContents(L"moves");
    const HWND first = box.GetHwnd();
    box.OnChangeParentWnd(&bar);
    CHECK(box.GetHwnd() == first);
    Bar second;
    CHECK(second.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 502));
    box.OnChangeParentWnd(&second);
    CHECK(!::IsWindow(first) && box.m_pWndEdit->GetParent() == &second && box.Text() == L"moves");
    box.OnChangeParentWnd(nullptr);
    CHECK(!box.GetEditBox() && box.m_strContents == L"moves");
    box.OnChangeParentWnd(&bar);
    CHECK(box.GetHwnd() && box.Text() == L"moves");
    second.DestroyWindow();
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC toolbar edit box tests");
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Manager));

    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Edit box", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    ::SetCursorPos(1000, 700);   // away from the toolbar
    CheckWithoutWindow(frame);
    CheckSizes(frame);

    Bar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    auto& box = *new EditBox(61, 90);
    bar.InsertButton(&box);
    bar.AdjustLayout();
    CheckWindow(bar, box);
    CheckDrawing(box);
    CheckContents(bar, box);
    CheckArchive(box);
    CheckCustomizing(box);
    CheckAccelerators(frame, box);
    CheckParents(frame, bar, box);
    bar.DestroyWindow();
    std::puts("Toolbar edit box tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
