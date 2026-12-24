// Edit boxes, spin boxes and the box with font sizes in toolbars, and
// CMFCBaseToolBar. Runs against either library.
#include <afxwin.h>
#include <afxcontrolbars.h>

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {
public:
    using CWinAppEx::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {};

class Bar : public CMFCToolBar {
public:
    using CMFCToolBar::InsertButton;
    void OnUpdateCmdUI(CFrameWnd*, BOOL) override {}   // the commands have no handlers
};

// --- CMFCBaseToolBar ---------------------------------------------------------

class Pane : public CMFCBaseToolBar {
public:
    using CMFCBaseToolBar::OnAfterStretch;
    using CMFCBaseToolBar::m_pData;
    int layouts = 0, paints = 0;

    CSize CalcFixedLayout(BOOL, BOOL) override {
        ++layouts;
        return CSize(80, 30);
    }
    CSize CalcSize(BOOL) override { return CSize(80, 30); }
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        if (message == WM_PAINT) ++paints;
        return CMFCBaseToolBar::WindowProc(message, wParam, lParam);
    }
};

void CheckBaseToolBar(CFrameWndEx& frame) {
    {
        Pane data;
        data.m_pData = std::malloc(100);   // the pane frees it
    }
    auto& pane = *new Pane;
    CHECK(pane.CPane::Create(nullptr, WS_CHILD | WS_VISIBLE | CBRS_TOP, CRect(0, 200, 80, 230), &frame, 700));
    pane.SetWindowPos(&CWnd::wndTop, 0, 200, 80, 30, SWP_SHOWWINDOW);
    pane.UpdateWindow();

    pane.paints = 0;
    auto say=[&](const char*t){ printf("%s: paints %d pend %d",t,pane.paints,pane.GetUpdateRect(0)); HDC d=GetDC(pane.m_hWnd); RECT c; int k=GetClipBox(d,&c); printf(" clip %d %d %d %d %d\n",k,c.left,c.top,c.right,c.bottom); ReleaseDC(pane.m_hWnd,d); pane.paints=0; };
 say("start"); pane.OnAfterStretch(5); say("stretch"); pane.Invalidate(); say("inval"); pane.UpdateWindow(); say("upd"); pane.OnAfterStretch(5); say("stretch"); MSG m; while(PeekMessage(&m,0,0,0,PM_REMOVE)) DispatchMessage(&m); say("pump"); pane.OnAfterStretch(5); say("stretch"); pane.OnAfterStretch(0); say("stretch 0"); pane.Invalidate(); say("inval"); pane.UpdateWindow(); say("upd");  pane.OnAfterStretch(5);
    CHECK(pane.paints == 1 && !pane.GetUpdateRect(nullptr));

    // A plain pane measures itself again for its new parent.
    pane.layouts = 0;
    pane.OnAfterChangeParent(&frame);
    pane.OnAfterChangeParent(nullptr);
    CHECK(pane.layouts == 0);

    CSize smallest;
    pane.GetMinSize(smallest);
    CHECK(smallest == CSize(40, 16));
    pane.DestroyWindow();
}

// --- CMFCToolBarFontSizeComboBox ---------------------------------------------

class SizeBox : public CMFCToolBarFontSizeComboBox {
public:
    SizeBox() : CMFCToolBarFontSizeComboBox(20, 0) {}
    using CMFCToolBarFontSizeComboBox::EnumSizeCallBack;
    using CMFCToolBarFontSizeComboBox::InsertSize;
    using CMFCToolBarFontSizeComboBox::TwipsToPointString;
    using CMFCToolBarFontSizeComboBox::m_nLogVert;
    using CMFCToolBarFontSizeComboBox::m_strEdit;

    int Parse(LPCTSTR text) {
        m_strEdit = text;
        return GetTwipSize();
    }
    int Enumerate(int height, int leading, int type) {
        NEWTEXTMETRIC metrics{};
        metrics.tmHeight = height;
        metrics.tmInternalLeading = leading;
        LOGFONT font{};
        return EnumSizeCallBack(&font, &metrics, type, this);
    }
};

void CheckFontSizeText() {
    SizeBox box;
    CHECK(box.m_nLogVert == 0);
    const struct { int twips; LPCTSTR text; } texts[] = {
        {0, L"0"}, {4, L"0"}, {5, L"0.5"}, {14, L"0.5"}, {15, L"1"}, {200, L"10"}, {204, L"10"}, {205, L"10.5"},
        {214, L"10.5"}, {215, L"11"}, {1440, L"72"}, {32767, L"1638.5"}, {-1, L""}, {-200, L""}};
    for (const auto& item : texts) CHECK(box.TwipsToPointString(item.twips) == item.text);

    const struct { LPCTSTR text; int twips; } sizes[] = {
        {L"", -1}, {L" \t", -1}, {L"10", 200}, {L"10.5", 210}, {L" 12\t", 240}, {L".5", 10}, {L"10.04", 200},
        {L"10.06", 201}, {L"1e2", 2000}, {L"-10", 0}, {L"abc", -2}, {L"12x", -2}, {L"1 2", -2}, {L"10,5", -2},
        {L"-", -2}, {L"107374182", 2147483640}};
    for (const auto& item : sizes) CHECK(box.Parse(item.text) == item.twips);

    for (int twips : {200, 210, 1440}) {
        box.SetTwipSize(twips);
        CHECK(box.GetTwipSize() == twips && box.GetText() == box.TwipsToPointString(twips));
    }
    box.SetTwipSize(-5);
    CHECK(box.GetTwipSize() == -1);
}

void CheckFontSizeList() {
    SizeBox box;
    box.m_nLogVert = 96;
    CHECK(box.Enumerate(16, 3, RASTER_FONTTYPE) == TRUE);
    CHECK(box.Enumerate(16, 0, RASTER_FONTTYPE) == TRUE);
    CHECK(box.GetCount() == 2 && !wcscmp(box.GetItem(0), L"10") && box.GetItemData(0) == 195 && box.GetItemData(1) == 240);
    box.SetTwipSize(240);
    CHECK(box.GetCurSel() == 1 && box.GetTwipSize() == 240);

    // Scalable fonts get one list for all sizes and end the enumeration.
    for (int type : {0, DEVICE_FONTTYPE, TRUETYPE_FONTTYPE, TRUETYPE_FONTTYPE | RASTER_FONTTYPE}) {
        SizeBox scalable;
        CHECK(scalable.Enumerate(16, 3, type) == FALSE);
        CHECK(scalable.GetCount() == 16 && !wcscmp(scalable.GetItem(0), L"8") && !wcscmp(scalable.GetItem(15), L"72"));
        CHECK(scalable.GetItemData(5) == 0);
    }

    SizeBox font;
    font.InsertSize(500);
    font.RebuildFontSizes(L"");   // keeps everything
    CHECK(font.GetCount() == 1 && font.GetItemData(0) == 500 && font.m_nLogVert == 0);
    font.RebuildFontSizes(L"OpenMFC has no such font");
    CHECK(font.GetCount() == 0 && font.m_nLogVert > 0);
    font.SetText(L"33.5");
    font.RebuildFontSizes(L"Tahoma");
    CHECK(font.GetCount() == 16 && font.GetTwipSize() == 670);   // the size stays
    font.m_strEdit = L"12";
    font.RebuildFontSizes(L"Tahoma");
    CHECK(font.GetCurSel() == 4 && font.GetTwipSize() == 240);
}

// --- CMFCToolBarSpinEditBoxButton --------------------------------------------

class SpinBox : public CMFCToolBarSpinEditBoxButton {
public:
    SpinBox() = default;
    SpinBox(UINT id, int width) : CMFCToolBarSpinEditBoxButton(id, 0, ES_AUTOHSCROLL, width) {}
    using CMFCToolBarSpinEditBoxButton::CopyFrom;
    using CMFCToolBarSpinEditBoxButton::GetEditBorder;
    using CMFCToolBarSpinEditBoxButton::Init;
    using CMFCToolBarSpinEditBoxButton::OnMove;
    using CMFCToolBarSpinEditBoxButton::OnShowEditbox;
    using CMFCToolBarSpinEditBoxButton::OnUpdateToolTip;
    using CMFCToolBarSpinEditBoxButton::m_strText;

    bool HasRange(int low, int high) {
        int a = 0, b = 0;
        GetRange(a, b);
        return a == low && b == high;
    }
};

void CheckSpinRange() {
    SpinBox first, second(5, 80);
    CHECK(first.HasRange(INT_MIN, INT_MAX) && second.HasRange(INT_MIN, INT_MAX));
    first.SetRange(9, -3);
    CHECK(first.HasRange(9, -3) && !first.GetSpinControl()->m_hWnd);
    second.CopyFrom(first);
    CHECK(second.HasRange(9, -3));
    second.Init();
    CHECK(second.HasRange(INT_MIN, INT_MAX));

    CObject* created = RUNTIME_CLASS(CMFCToolBarSpinEditBoxButton)->CreateObject();
    CHECK(created->IsKindOf(RUNTIME_CLASS(CMFCToolBarSpinEditBoxButton)));
    delete created;
}

CRect BoundsIn(const CWnd& parent, const CWnd& child) {
    CRect bounds;
    child.GetWindowRect(bounds);
    parent.ScreenToClient(bounds);
    return bounds;
}

void CheckSpinWindow(CFrameWndEx& frame) {
    Bar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    auto& box = *new SpinBox(5, 90);
    box.SetRange(2, 20);
    bar.InsertButton(&box);
    bar.AdjustLayout();

    CSpinButtonCtrl& spin = *box.GetSpinControl();
    CEdit* edit = box.GetEditBox();
    CHECK(edit && edit->m_hWnd && spin.m_hWnd && spin.GetParent() == &bar);
    CHECK(spin.GetBuddy() == edit && spin.GetDlgCtrlID() == 5);
    const DWORD wanted = UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS;
    CHECK((spin.GetStyle() & (wanted | UDS_AUTOBUDDY | UDS_WRAP | UDS_HORZ)) == wanted);
    int low = 0, high = 0;
    spin.GetRange32(low, high);
    CHECK(low == 2 && high == 20);
    box.SetRange(-70000, 100000);
    spin.GetRange32(low, high);
    CHECK(low == -70000 && high == 100000);

    // The control sits at the right end, and the border surrounds both windows.
    CRect border;
    box.GetEditBorder(border);
    CHECK(BoundsIn(bar, spin).right > BoundsIn(bar, *edit).right);
    CHECK(border.right == BoundsIn(bar, spin).right + 1 && border.left == BoundsIn(bar, *edit).left - 1);
    const int width = BoundsIn(bar, *edit).Width();
    box.OnMove();
    CHECK(BoundsIn(bar, *edit).Width() == width && spin.GetBuddy() == edit);

    box.SetContents(L"12");
    CHECK(spin.GetPos32() == 12);
    spin.SetPos32(7);
    CString number;
    edit->GetWindowText(number);
    CHECK(number == L"7");printf("%ls|%ls\n",(LPCWSTR)CMFCToolBarEditBoxButton::GetContentsAll(5),(LPCWSTR)number);

    box.OnShowEditbox(FALSE);
    CHECK(!(spin.GetStyle() & WS_VISIBLE) && (edit->GetStyle() & WS_VISIBLE));
    box.OnShowEditbox(TRUE);
    CHECK(spin.GetStyle() & WS_VISIBLE);

    CToolTipCtrl tips;
    CHECK(tips.Create(&frame));
    CString tip = L"Number";
    CHECK(box.OnUpdateToolTip(&bar, 0, tips, tip) && tips.GetToolCount() == 2);

    box.m_strText = L"Label";
    CAccessibilityData data;
    CHECK(box.SetACCData(&bar, data) && data.m_strAccValue == L"Label");

    const HWND spinWindow = spin.m_hWnd;
    bar.RemoveAllButtons();
    CHECK(!::IsWindow(spinWindow));
    bar.DestroyWindow();
}

// --- CMFCToolBarEditCtrl -------------------------------------------------------

class Edit : public CMFCToolBarEditCtrl {
public:
    explicit Edit(CMFCToolBarEditBoxButton& button) : CMFCToolBarEditCtrl(button) {}
    using CMFCToolBarEditCtrl::OnContextMenu;
    using CMFCToolBarEditCtrl::OnMouseLeave;
    using CMFCToolBarEditCtrl::OnMouseMove;
    using CMFCToolBarEditCtrl::m_bTracked;
    using CMFCToolBarEditCtrl::m_buttonEdit;
    UINT command = 0;

    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam) override {
        // Other programs use the clipboard as well.
        if (message == WM_CUT || message == WM_COPY || message == WM_PASTE || message == WM_CLEAR || message == EM_UNDO) {
            command = message;
            return 0;
        }
        return CMFCToolBarEditCtrl::WindowProc(message, wParam, lParam);
    }
};

class EditBox : public CMFCToolBarEditBoxButton {
public:
    explicit EditBox(UINT id) : CMFCToolBarEditBoxButton(id, 0, ES_AUTOHSCROLL, 80) {}
    using CMFCToolBarEditBoxButton::m_bIsHotEdit;

    CEdit* CreateEdit(CWnd* parent, const CRect& bounds) override {
        auto* edit = new Edit(*this);
        CHECK(edit->Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, bounds, parent, m_nID));
        return edit;
    }
    Edit& Control() { return static_cast<Edit&>(*GetEditBox()); }
};

BOOL Key(CWnd& target, UINT key, bool control = false, UINT message = WM_KEYDOWN) {
    BYTE keys[256]{};
    if (control) keys[VK_CONTROL] = keys[VK_LCONTROL] = 0x80;
    ::SetKeyboardState(keys);
    MSG event{target.m_hWnd, message, key, 1};
    const BOOL result = target.PreTranslateMessage(&event);
    keys[VK_CONTROL] = keys[VK_LCONTROL] = 0;
    ::SetKeyboardState(keys);
    return result;
}

class Menus : public CContextMenuManager {
public:
    int shown = 0, items = 0;
    CPoint where;
    CWnd* owner = nullptr;
    using CContextMenuManager::ShowPopupMenu;
    CMFCPopupMenu* ShowPopupMenu(HMENU menu, int x, int y, CWnd* window, BOOL own, BOOL destroy, BOOL) override {
        CHECK(!own && destroy);
        ++shown;
        items = ::GetMenuItemCount(menu);
        where = CPoint(x, y);
        owner = window;
        ::DestroyMenu(menu);
        return nullptr;
    }
};

// A copy of this program with a menu.
class MenuResource {
public:
    MenuResource() {
        wchar_t program[MAX_PATH], folder[MAX_PATH];
        CHECK(::GetTempPathW(MAX_PATH, folder) && ::GetTempFileNameW(folder, L"tbe", 0, path_));
        CHECK(::GetModuleFileNameW(nullptr, program, MAX_PATH) && ::CopyFileW(program, path_, FALSE));
        const HANDLE update = ::BeginUpdateResourceW(path_, TRUE);
        WORD menu[] = {0, 0, MF_POPUP | MF_END, 'M', 0, 0, 301, 'O', 'n', 'e', 0, MF_END, 302, 'T', 'w', 'o', 0};
        CHECK(update && ::UpdateResourceW(update, RT_MENU, MAKEINTRESOURCEW(100), 0, menu, sizeof(menu)));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module_ = ::LoadLibraryExW(path_, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        CHECK(module_);
        AfxSetResourceHandle(module_);
    }
    ~MenuResource() {
        AfxSetResourceHandle(previous_);
        ::FreeLibrary(module_);
        ::DeleteFileW(path_);
    }

private:
    wchar_t path_[MAX_PATH]{};
    HINSTANCE previous_ = AfxGetResourceHandle(), module_ = nullptr;
};

void CheckEditKeys(CFrameWndEx& frame, EditBox& box, EditBox& next) {
    Edit& edit = box.Control();
    edit.SetFocus();
    CHECK(::GetFocus() == edit.m_hWnd);
    const struct { UINT key, command; } commands[] = {
        {'Z', EM_UNDO}, {'X', WM_CUT}, {'C', WM_COPY}, {'V', WM_PASTE}, {VK_DELETE, WM_CLEAR}};
    for (const auto& item : commands) {
        edit.command = 0;
        CHECK(!Key(edit, item.key) && !edit.command);
        CHECK(!Key(edit, item.key, true, WM_KEYUP) && !edit.command);
        CHECK(Key(edit, item.key, true) && edit.command == item.command);
    }
    // The frame may use these.
    edit.command = 0;
    for (UINT key : {UINT('A'), UINT('S'), UINT('Y'), UINT(VK_INSERT), UINT(VK_RETURN), UINT(VK_BACK), UINT(VK_F4)})
        CHECK(!Key(edit, key, true) && !Key(edit, key) && !edit.command);

    CHECK(Key(edit, VK_TAB) && ::GetFocus() == next.Control().m_hWnd);
    CHECK(!Key(edit, 'C', true) && !edit.command);   // only with the focus
    CHECK(!Key(edit, VK_ESCAPE, false, WM_KEYUP) && ::GetFocus() == next.Control().m_hWnd);
    CHECK(Key(next.Control(), VK_ESCAPE) && ::GetFocus() == frame.m_hWnd);
}

void CheckEditHot(CFrameWndEx& frame, EditBox& box) {
    Edit& edit = box.Control();
    frame.SetFocus();
    CHECK(&edit.m_buttonEdit == &box && !box.m_bIsHotEdit && !edit.m_bTracked);
    edit.OnMouseMove(0, CPoint(2, 2));
    CHECK(edit.m_bTracked && box.m_bIsHotEdit);
    edit.OnMouseLeave();
    CHECK(!edit.m_bTracked && !box.m_bIsHotEdit);
    edit.SetFocus();
    CHECK(box.m_bIsHotEdit && !edit.m_bTracked);
    edit.OnMouseMove(0, CPoint(2, 2));
    edit.OnMouseLeave();
    CHECK(box.m_bIsHotEdit);   // it has the focus
    frame.SetFocus();
    CHECK(!box.m_bIsHotEdit);
}

void CheckEditMenu(Bar& bar, EditBox& box) {
    MenuResource resource;
    auto* menus = new Menus;
    CHECK(app.GetContextMenuManager() == menus);
    Edit& edit = box.Control();
    box.SetContextMenuID(100);
    edit.SendMessage(WM_CONTEXTMENU, reinterpret_cast<WPARAM>(edit.m_hWnd), MAKELPARAM(70, 80));
    CHECK(menus->shown == 1 && menus->items == 2 && menus->where == CPoint(70, 80) && menus->owner == &bar);
    edit.OnContextMenu(nullptr, CPoint(-1, -1));
    CHECK(menus->shown == 2 && menus->where == CPoint(-1, -1));
    box.SetContextMenuID(0);
    edit.OnContextMenu(nullptr, CPoint(70, 80));
    CHECK(menus->shown == 2);
}

void CheckEdits(CFrameWndEx& frame) {
    Bar bar;
    CHECK(bar.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 502));
    auto& first = *new EditBox(61);
    auto& second = *new EditBox(62);
    bar.InsertButton(&first);
    bar.InsertButton(&second);
    bar.AdjustLayout();
    CheckEditHot(frame, first);
    CheckEditKeys(frame, first, second);
    CheckEditMenu(bar, first);
    bar.DestroyWindow();
}
}  // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&controls));
    app.SetRegistryKey(L"OpenMFC toolbar edit tests");
    CheckFontSizeText();
    CheckFontSizeList();
    CheckSpinRange();

    auto& frame = *new Frame;
    CHECK(frame.Create(nullptr, L"Edits", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(20, 20, 620, 420)));
    app.m_pMainWnd = &frame;
    ::SetCursorPos(1000, 700);   // away from the toolbars
    CheckBaseToolBar(frame);
    CheckSpinWindow(frame);
    CheckEdits(frame);
    std::puts("Toolbar edit tests passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
