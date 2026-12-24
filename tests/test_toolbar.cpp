// Buttons, sizes, mouse and keyboard, customization and saved options of CMFCToolBar.
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxole.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::printf("failed line %d: %s\n", __LINE__, #condition); ::TerminateProcess(::GetCurrentProcess(), 1); \
} } while (0)

namespace toolbar_buttons {
std::string calls;
void Log(const char* format, int value = 0) {
    char text[64];
    sprintf_s(text, format, value);
    calls += text;
    calls += ' ';
}
bool Calls(const char* expected) {
    const bool same = calls == expected;
    if (!same) std::fprintf(stderr, "calls: %s\nexpected: %s\n", calls.c_str(), expected);
    calls.clear();
    return same;
}
template<class Function> bool Throws(Function function) {
    try { function(); } catch (CInvalidArgException* error) { error->Delete(); return true; }
    return false;
}

struct Button : CMFCToolBarButton {
    DECLARE_SERIAL(Button)
    static BOOL opens, handled, accepted;
    BOOL stretchable = FALSE;
    Button() {}
    explicit Button(UINT id, LPCTSTR text = L"Text") : CMFCToolBarButton(id, -1, text) {}
    void OnCancelMode() override { Log("cancel%d", m_nID); }
    void OnDblClk(CWnd*) override { Log("double%d", m_nID); }
    void EnableWindow(BOOL enable) override { Log(enable ? "enable%d" : "disable%d", m_nID); }
    void SaveBarState() override { Log("save%d", m_nID); }
    BOOL OnClick(CWnd*, BOOL) override { Log("click%d", m_nID); return opens; }
    BOOL OnClickUp() override { Log("up%d", m_nID); return handled; }
    BOOL OnBeforeDrop(CMFCToolBar*) override { return accepted; }
    BOOL CanBeStretched() const override { return stretchable; }
    void OnSize(int width) override { Log("width%d", width); }
};
BOOL Button::opens = FALSE;
BOOL Button::handled = FALSE;
BOOL Button::accepted = TRUE;
IMPLEMENT_SERIAL(Button, CMFCToolBarButton, 1)

struct App : CWinAppEx {
    using CWinApp::SetRegistryKey;
};

struct Frame : CFrameWndEx {
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (id >= 100 && id < 200) {
            if (code == CN_UPDATE_COMMAND_UI) { static_cast<CCmdUI*>(extra)->Enable(id != 150); return TRUE; }
            if (code == CN_COMMAND) { Log("command%d", id); return TRUE; }
        }
        return CFrameWndEx::OnCmdMsg(id, code, extra, info);
    }
};

struct Bar : CMFCToolBar {
    int InsertButton(const CMFCToolBarButton& button, INT_PTR index) override {
        Log("copy%d", button.m_nID);
        return CMFCToolBar::InsertButton(button, index);
    }
    int InsertButton(CMFCToolBarButton* button, int index) override {
        Log("insert%d", button ? button->m_nID : -1);
        return CMFCToolBar::InsertButton(button, index);
    }
    BOOL RemoveButton(int index) override { Log("remove%d", index); return CMFCToolBar::RemoveButton(index); }
    void RemoveAllButtons() override { Log("clear"); CMFCToolBar::RemoveAllButtons(); }
    void OnReset() override { Log("reset"); }
    void OnChangeHot(int hot) override { Log("hot%d", hot); CMFCToolBar::OnChangeHot(hot); }
    void SetButtonStyle(int index, UINT style) override { Log("style%x", style); CMFCToolBar::SetButtonStyle(index, style); }
    void ShowCommandMessageString(UINT id) override { Log("prompt%d", id); CMFCToolBar::ShowCommandMessageString(id); }
    BOOL OnSendCommand(const CMFCToolBarButton*) override { Log("send"); return FALSE; }
    void OnCustomizeMode(BOOL set) override { Log("mode%d", set); CMFCToolBar::OnCustomizeMode(set); }
    void Deactivate() override { Log("deactivate"); CMFCToolBar::Deactivate(); }
    void RestoreFocus() override { Log("focus"); CMFCToolBar::RestoreFocus(); }
    CMFCToolBarButton* CreateDroppedButton(COleDataObject* data) override { Log("dropped"); return CMFCToolBar::CreateDroppedButton(data); }
    void AddRemoveSeparator(const CMFCToolBarButton*, const CPoint&, const CPoint&) override { Log("separate"); }

    // The buttons as IDs, separators as 0.
    bool Has(std::vector<UINT> ids) const {
        if (GetCount() != static_cast<int>(ids.size())) return false;
        for (int i = 0; i < GetCount(); ++i)
            if (GetItemID(i) != ids[i] || !!(GetButtonStyle(i) & TBBS_SEPARATOR) != !ids[i]) return false;
        return true;
    }
    void Fill(std::vector<UINT> ids) {
        RemoveAllButtons();
        for (UINT id : ids) id ? CMFCToolBar::InsertButton(new Button(id), -1) : CMFCToolBar::InsertSeparator(-1);
        CMFCToolBar::AdjustLayout();
        m_iHot = m_iHighlighted = m_iButtonCapture = m_iSelected = -1;
        calls.clear();
    }
    void Index(int value) { m_iHot = m_iHighlighted = m_iButtonCapture = m_iSelected = value; }
    LPARAM At(int index) const {
        const CPoint center = GetButton(index)->Rect().CenterPoint();
        return MAKELPARAM(center.x, center.y);
    }
    CPoint Point(int index) const { return GetButton(index)->Rect().CenterPoint(); }

    void Insertion();
    void Removal();
    void Properties();
    void Keys();
    void Mouse(CFrameWnd& frame);
    void Focus(CFrameWnd& frame);
    void Messages();
    void Sizes();
    void Lists();
    void Accessibility();
    void Customizing();
    void Dropping();
    void Options();
    void Siblings(Frame& frame);
};

void Bar::Insertion() {
    CHECK(CMFCToolBar::InsertSeparator(-1) == -1);
    CHECK(InsertButton(Button(101), -1) == 0 && Calls("copy101 insert101 "));
    CHECK(GetButton(0)->IsKindOf(RUNTIME_CLASS(Button)) && GetButton(0)->GetParentWnd() == this);
    CHECK(InsertButton(new Button(102), 0) == 0 && InsertButton(new Button(103), 2) == 2);
    Button extra(104);
    CHECK(InsertButton(&extra, 9) == -1 && InsertButton(&extra, -7) == -1);
    CHECK(Throws([&] { InsertButton(nullptr, -1); }));
    CHECK(CMFCToolBar::InsertSeparator(0) == -1 && CMFCToolBar::InsertSeparator(1) == 1);
    CHECK(Has({102, 0, 101, 103}));
    EnableCustomizeButton(TRUE, 44, L"Customize");
    CHECK(InsertButton(new Button(104), -1) == 4 && InsertButton(new Button(105), 6) == 5);
    CHECK(GetCount() == 7 && !CMFCToolBar::RemoveButton(6));

    const UINT ids[] = {0, 101, 0, 102};
    calls.clear();
    CHECK(SetButtons(ids, 4, TRUE) && GetCount() == 4 && GetCustomizeButton());
    CHECK(Calls("clear cancel102 cancel101 cancel103 cancel104 cancel105 copy101 insert101 insert0 copy102 insert102 insert0 reset "));
    CHECK(GetDefaultImage(101) == 0 && GetDefaultImage(102) == 1 && GetOrigButtons().GetCount() == 4);
    EnableCustomizeButton(FALSE, 0, L"");
    CHECK(Has({101, 0, 102}) && SetButtons(nullptr, 0, TRUE) && !GetCount());
}

void Bar::Removal() {
    Fill({1, 0, 2, 0, 3});
    CHECK(CMFCToolBar::RemoveButton(2) && Has({1, 0, 3}) && Calls("cancel2 remove2 "));
    CHECK(CMFCToolBar::RemoveButton(2) && Has({1}));
    Fill({1, 0, 2});
    CHECK(CMFCToolBar::RemoveButton(0) && Has({0, 2}));
    CHECK(!CMFCToolBar::RemoveButton(-1) && !CMFCToolBar::RemoveButton(2));

    const struct { int before, after; const char* calls; } cases[] = {
        {1, 1, "cancel3 "}, {2, -1, "cancel3 hot-1 "}, {3, 2, "cancel3 hot2 "}};
    for (const auto& item : cases) {
        Fill({1, 2, 3, 4});
        Index(item.before);
        CHECK(CMFCToolBar::RemoveButton(2) && Calls(item.calls));
        CHECK(m_iSelected == item.after && m_iButtonCapture == item.after && m_iHighlighted == item.after && m_iHot == item.after);
    }
    Fill({1, 2, 1});
    CHECK(ReplaceButton(1, Button(9), TRUE) == 2 && Has({9, 2, 9}));
    Index(1);
    CMFCToolBar::RemoveAllButtons();
    CHECK(!GetCount() && m_iSelected == -1 && m_iButtonCapture == -1 && m_iHighlighted == -1 && m_iHot == 1);
}

void Bar::Properties() {
    Fill({101, 0, 102, 101});
    CHECK(CommandToIndex(101) == 0 && CommandToIndex(101, 1) == 3 && CommandToIndex(101, -4) == 0 && CommandToIndex(9) == -1);
    CHECK(ButtonToIndex(GetButton(2)) == 2 && ButtonToIndex(nullptr) == -1);
    UINT id = 7, style = 7;
    int image = 7;
    GetButtonInfo(9, id, style, image);
    CHECK(!id && !style && image == -1 && !GetItemID(9) && !GetButtonStyle(-1));
    SetButtonInfo(2, 105, TBBS_CHECKED, 4);
    GetButtonInfo(2, id, style, image);
    CHECK(id == 105 && style == TBBS_CHECKED && image == 4);
    CHECK(SetButtonText(2, L"New") && GetButtonText(2) == L"New" && !SetButtonText(9, L"New"));
    CHECK(Throws([&] { SetButtonText(2, nullptr); }) && Throws([&] { CMFCToolBar::GetItemRect(0, nullptr); }));
    CRect rect(1, 2, 3, 4);
    CMFCToolBar::GetItemRect(9, rect);
    CHECK(rect == CRect(0, 0, 0, 0));
    CMFCToolBar::GetItemRect(0, rect);
    CHECK(rect == GetButton(0)->Rect() && !rect.IsRectEmpty());
    CHECK(HitTest(rect.TopLeft()) == 0 && HitTest(CPoint(0, 0)) == -1 && HitTest(Point(1)) == -1 && HitTest(Point(3)) == 3);
}

void Bar::Keys() {
    Fill({});
    const wchar_t* const texts[] = {L"&a", L"x&&y", L"end&", L"&\u00e9", L"p&\u044f", L"&Same", L"&same", L"plain"};
    UINT id = 201;
    for (const auto* text : texts) CMFCToolBar::InsertButton(new Button(id++, text), -1);
    auto* imageOnly = new Button(300, L"&z");
    imageOnly->m_bText = FALSE;
    CMFCToolBar::InsertButton(imageOnly, -1);
    RebuildAccelerationKeys();
    const auto key = [this](UINT character) {
        CMFCToolBarButton* button = nullptr;
        return m_AccelKeys.Lookup(character, button) ? button->m_nID : 0;
    };
    CHECK(m_AccelKeys.GetCount() == 5 && key('A') == 201 && key('&') == 202 && key(0xc9) == 204 && key(0x42f) == 205);
    CHECK(key('S') == 207 && !key('Z') && !key('a'));
    CHECK(CMFCToolBar::RemoveButton(0) && !key('A') && key('S') == 207);
}

void Bar::Mouse(CFrameWnd&) {
    Fill({101, 102, 0, 150});
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(1));
    CHECK(Calls("style0 prompt102 click102 ") && m_iButtonCapture == 1 && ::GetCapture() == m_hWnd);
    CHECK(GetButtonStyle(1) == TBBS_PRESSED && m_iHighlighted == -1);
    SendMessage(WM_MOUSEMOVE, MK_LBUTTON, At(0));
    CHECK(!GetButtonStyle(1) && m_iHighlighted == 0);
    SendMessage(WM_MOUSEMOVE, MK_LBUTTON, At(1));
    CHECK(GetButtonStyle(1) == TBBS_PRESSED);
    calls.clear();
    SendMessage(WM_LBUTTONUP, 0, At(1));
    CHECK(Calls("style20000 focus send up102 command102 style0 style0 prompt102 hot1 "));
    CHECK(m_iButtonCapture == -1 && ::GetCapture() != m_hWnd && m_iHighlighted == 1);

    // Released elsewhere, nothing is sent.
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(1));
    calls.clear();
    SendMessage(WM_LBUTTONUP, 0, At(0));
    CHECK(Calls("focus style0 style0 prompt101 hot0 "));
    Button::handled = TRUE;
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(1));
    calls.clear();
    SendMessage(WM_LBUTTONUP, 0, At(1));
    CHECK(calls.find("up102") != std::string::npos && calls.find("command") == std::string::npos);
    Button::handled = FALSE;
    Button::opens = TRUE;
    calls.clear();
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(1));
    CHECK(Calls("style0 prompt102 click102 hot-1 ") && m_iButtonCapture == -1 && ::GetCapture() != m_hWnd);
    CHECK(!GetButtonStyle(1) && m_iHighlighted == -1);
    Button::opens = FALSE;
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(3));
    CHECK(Calls("style40000 ") && m_iButtonCapture == -1);

    GetButton(0)->SetStyle(TBBS_CHECKBOX);
    for (UINT checked : {UINT(TBBS_CHECKED), 0u}) {
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, At(0));
        SendMessage(WM_LBUTTONUP, 0, At(0));
        CHECK(GetButtonStyle(0) == (TBBS_CHECKBOX | checked));
    }
    calls.clear();
    SendMessage(WM_MOUSELEAVE);
    CHECK(Calls("hot-1 ") && m_iHighlighted == -1 && !m_bTracked);
    SendMessage(WM_MOUSELEAVE);
    CHECK(Calls("prompt-1 "));
    SendMessage(WM_LBUTTONDBLCLK, 0, At(1));
    CHECK(Calls("double102 style0 prompt102 click102 "));
    SendMessage(WM_CANCELMODE);
}

void Bar::Focus(CFrameWnd& frame) {
    CEdit edit;
    CHECK(edit.Create(WS_CHILD | WS_VISIBLE, CRect(300, 200, 400, 220), &frame, 9));
    edit.SetFocus();
    SetFocus();
    CHECK(GetHwndLastFocus() == edit.m_hWnd);
    m_iHighlighted = m_iHot = 1;
    calls.clear();
    frame.SetFocus();
    CHECK(Calls("deactivate focus ") && m_iHighlighted == -1 && m_iHot == -1 && !GetHwndLastFocus());
    m_hwndLastFocus = edit.m_hWnd;
    CMFCToolBar::RestoreFocus();
    CHECK(::GetFocus() == edit.m_hWnd && !GetHwndLastFocus());
    CEdit gone;
    CHECK(gone.Create(WS_CHILD, CRect(0, 0, 10, 10), &frame, 10));
    const HWND destroyed = gone.m_hWnd;
    gone.DestroyWindow();
    m_hwndLastFocus = destroyed;
    CMFCToolBar::RestoreFocus();
    CHECK(::GetFocus() == edit.m_hWnd && !GetHwndLastFocus());
    edit.DestroyWindow();

    SetHelpMode(TRUE);
    const HHOOK hook = m_hookMouseHelp;
    SetHelpMode(TRUE);
    CHECK(hook && m_hookMouseHelp == hook);
    m_pLastHookedToolbar = this;
    SetHelpMode(FALSE);
    CHECK(!m_hookMouseHelp && !m_pLastHookedToolbar);
}

void Bar::Messages() {
    Fill({101, 0});
    CHECK(SendMessage(TB_BUTTONCOUNT) == 2);
    CRect rect;
    CHECK(SendMessage(TB_GETITEMRECT, 0, reinterpret_cast<LPARAM>(static_cast<RECT*>(rect))) && rect == GetButton(0)->Rect());
    TBBUTTON button;
    std::memset(&button, 0x55, sizeof(button));
    GetButton(0)->SetStyle(TBBS_CHECKED | TBBS_CHECKBOX | TBBS_DISABLED);
    CHECK(SendMessage(TB_GETBUTTON, 0, reinterpret_cast<LPARAM>(&button)));
    CHECK(button.idCommand == 101 && button.fsState == 5 && button.fsStyle == TBBS_CHECKBOX && !button.iBitmap && !button.iString);
    CHECK(SendMessage(TB_GETBUTTON, 9, reinterpret_cast<LPARAM>(&button)) && !button.idCommand);
    wchar_t text[32] = L"old";
    CHECK(SendMessage(TB_GETBUTTONTEXTW, 101, reinterpret_cast<LPARAM>(text)) == 4 && !::wcscmp(text, L"Text"));
    CHECK(!SendMessage(TB_GETBUTTONTEXTW, 555, reinterpret_cast<LPARAM>(text)) && !*text);
    CHECK(SendMessage(0x366, 0, At(0)) == 0x10000 + 101 && SendMessage(0x366, 0, At(1)) == -1);
    GetButton(0)->m_nID = SC_CLOSE;
    CHECK(SendMessage(0x366, 0, At(0)) == 0x1ef06);
    CClientDC dc(this);
    CHECK(OnEraseBkgnd(&dc) && OnNcHitTest(CPoint(-500, -500)) == HTCLIENT);
}

void Bar::Sizes() {
    SetSizes(CSize(30, 29), CSize(21, 20));
    CHECK(GetMenuButtonSize() == CSize(30, 29) && GetMenuImageSize() == CSize(21, 20) && CSize(m_LargeImages.GetImageSize()) == CSize(42, 40));
    SetMenuSizes(CSize(27, 28), CSize(18, 19));
    CHECK(GetMenuButtonSize() == CSize(27, 28) && GetMenuImageSize() == CSize(18, 19) && CSize(m_MenuImages.GetImageSize()) == CSize(18, 19));
    CHECK(CMFCToolBar::GetRowHeight() == 29);
    m_bMenuMode = TRUE;
    CHECK(CMFCToolBar::GetRowHeight() == 28);
    m_bMenuMode = FALSE;
    m_bDrawTextLabels = TRUE;
    m_nMaxBtnHeight = 25;
    CHECK(CMFCToolBar::GetRowHeight() == 25);
    m_bDrawTextLabels = FALSE;
    m_sizeMenuButton = m_sizeMenuImage = CSize(-1, -1);

    m_dblLargeImageRatio = 1.5;
    SetLargeIcons(TRUE);
    CHECK(IsLargeIcons() && m_sizeCurButton == CSize(45, 44) && m_sizeCurImage == CSize(32, 30) && m_sizeButton == CSize(30, 29));
    SetLockedSizes(CSize(20, 21), CSize(10, 11));
    CHECK(m_sizeCurButtonLocked == CSize(30, 32) && m_sizeCurImageLocked == CSize(15, 17) && CSize(m_LargeImagesLocked.GetImageSize()) == CSize(15, 17));
    m_dblLargeImageRatio = 2;
    SetSizes(CSize(23, 22), CSize(16, 15));
    CHECK(m_sizeCurButton == CSize(46, 44));
    SetLargeIcons(FALSE);
    CHECK(m_sizeCurButton == CSize(23, 22) && m_sizeCurImage == CSize(16, 15));

    const DWORD style = m_dwStyle;
    m_dwStyle &= ~CBRS_BORDER_ANY;
    SetHeight(CMFCToolBar::GetRowHeight() + 9);
    CHECK(m_cyTopBorder == 5 && m_cyBottomBorder == 4);
    m_dwStyle |= CBRS_BORDER_ANY;
    SetHeight(CMFCToolBar::GetRowHeight() + 9);
    CHECK(m_cyTopBorder == 3 && m_cyBottomBorder == 2);
    SetHeight(CMFCToolBar::GetRowHeight());
    CHECK(!m_cyTopBorder && m_cyBottomBorder == -4);
    m_dwStyle = style;
    m_cyTopBorder = m_cyBottomBorder = 1;

    // A toolbar outside of a dock site spans its parent.
    CRect window, parent;
    ::SetWindowPos(m_hWnd, nullptr, 5, 6, 40, 90, SWP_NOZORDER);
    CMFCToolBar::AdjustLayout();
    GetWindowRect(window);
    GetParent()->GetClientRect(parent);
    CHECK(window.Width() == parent.Width() && window.Height() == CalcFixedLayout(FALSE, TRUE).cy);

    CMFCToolBarImages regular, regularLocked, large, largeLocked;
    const HBITMAP bitmap = ::CreateBitmap(32, 30, 1, 32, nullptr);
    large.SetImageSize(CSize(32, 30));
    m_bLargeIcons = TRUE;
    CHECK(GetImageList(regular, regularLocked, large, largeLocked) == &regular);
    large.AddImage(bitmap);
    CHECK(GetImageList(regular, regularLocked, large, largeLocked) == &large);
    m_bLocked = TRUE;
    CHECK(GetImageList(regular, regularLocked, large, largeLocked) == &regularLocked);
    m_bLocked = m_bLargeIcons = FALSE;

    m_ImagesLocked.SetImageSize(CSize(32, 30));
    m_ImagesLocked.AddImage(bitmap);
    m_Images.AddImage(bitmap);
    AutoGrayInactiveImages(TRUE, 40, FALSE);
    CHECK(IsAutoGrayInactiveImages() && m_nGrayImagePercentage == 40 && m_ColdImages.GetCount() == m_Images.GetCount());
    AutoGrayInactiveImages(FALSE, 0, FALSE);
    CHECK(!m_ColdImages.GetCount() && m_ImagesLocked.GetCount());
    CleanUpLockedImages();
    CHECK(m_ImagesLocked.GetCount());
    m_bLocked = TRUE;
    CleanUpLockedImages();
    m_bLocked = FALSE;
    m_DefaultImages.SetAt(7, 8);
    ResetAllImages();
    CHECK(!m_ImagesLocked.GetCount() && !m_Images.GetCount() && GetDefaultImage(7) == 8);
    CleanUpImages();
    CHECK(GetDefaultImage(7) == -1);
    ::DeleteObject(bitmap);
    CHECK(Throws([] { AddToolBarForImageCollection(0); }) && !AddToolBarForImageCollection(999));
}

void Bar::Lists() {
    CList<UINT, UINT> commands;
    for (UINT id : {5, 6, 5}) commands.AddTail(id);
    SetBasicCommands(commands);
    AddBasicCommand(6);
    CHECK(GetBasicCommands().GetCount() == 3);
    AddBasicCommand(7);
    CHECK(IsBasicCommand(7) && GetBasicCommands().GetCount() == 4);
    SetNonPermittedCommands(commands);
    CHECK(!IsCommandPermitted(5) && IsCommandPermitted(7));
    commands.RemoveAll();
    SetBasicCommands(commands);
    SetNonPermittedCommands(commands);
    CHECK(GetBasicCommands().IsEmpty() && IsCommandPermitted(5));
    CHECK(SetCommandUsageOptions(3, 99) && !SetCommandUsageOptions(4, 100) && SetCommandUsageOptions(1, 5));
    SetHotTextColor(0x112233);
    CHECK(GetHotTextColor() == 0x112233);
    SetHotTextColor(CLR_NONE);
    CHECK(GetHotTextColor() == ::GetSysColor(COLOR_BTNTEXT));

    Fill({101, 0, 102, 101});
    CObList found;
    found.AddTail(this);
    CHECK(GetCommandButtons(101, found) == 2 && found.GetCount() == 2 && found.GetHead() == GetButton(0));
    CHECK(!GetCommandButtons(0, found) && found.IsEmpty());
    CObList originals;
    auto* original = new Button(9);
    originals.AddTail(original);
    SetOrigButtons(originals);
    CHECK(GetOrigButtons().GetCount() == 1 && GetOrigButtons().GetHead() == original);
    const int resets = static_cast<int>(GetOrigResetButtons().GetCount());
    CHECK(InsertResetStateButton(Button(21), 0) == 0 && InsertResetStateButton(Button(20), 0) == 0);
    CHECK(InsertResetStateButton(Button(22), -1) == resets + 2 && InsertResetStateButton(Button(23), resets + 4) == -1);
}

void Bar::Accessibility() {
    Fill({101, 0, 102});
    CHECK(!AccGetButtonByChildId(0) && AccGetButtonByChildId(1) == GetButton(0) && AccGetButtonByChildId(2) == GetButton(2));
    CHECK(!AccGetButtonByChildId(3));
    VARIANT child;
    child.vt = VT_I4;
    child.lVal = 2;
    CHECK(accDoDefaultAction(child) == S_OK && Calls("up102 command102 "));
    GetButton(2)->m_nID = 0;
    CHECK(accDoDefaultAction(child) == S_OK && Calls("click0 "));
    child.lVal = 9;
    CHECK(accDoDefaultAction(child) == S_OK && Calls(""));
    child.vt = VT_EMPTY;
    CHECK(accDoDefaultAction(child) == E_INVALIDARG);
}

void Bar::Customizing() {
    Fill({101, 102});
    Index(1);
    CHECK(!SetCustomizeMode(FALSE) && SetCustomizeMode(TRUE) && !SetCustomizeMode(TRUE));
    CHECK(Calls("mode1 cancel101 disable101 cancel102 disable102 "));
    CHECK(m_iSelected == -1 && m_iButtonCapture == -1 && m_iHighlighted == -1 && m_iHot == 1);
    m_pSelToolbar = this;

    // The right edge of the selected button stretches it.
    auto* button = static_cast<Button*>(GetButton(1));
    button->stretchable = TRUE;
    const CRect rect = button->Rect();
    SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(rect.right - 2, 10));
    CHECK(m_bStretchButton && m_iSelected == 1 && ::GetCapture() == m_hWnd && IsDragButton(button));
    SendMessage(WM_MOUSEMOVE, MK_LBUTTON, MAKELPARAM(rect.right + 20, 10));
    CHECK(m_rectTrack.right == rect.right + 20);
    calls.clear();
    SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(rect.left + 35, 10));
    CHECK(!calls.find("width35 ") && !m_bStretchButton && ::GetCapture() != m_hWnd && !IsDragButton(button));
    calls.clear();
    CHECK(SetCustomizeMode(FALSE) && !m_pSelToolbar && m_iSelected == -1);
    CHECK(Calls("mode0 cancel101 enable101 cancel102 enable102 "));
}

void Bar::Dropping() {
    Button source(120);
    COleDataSource storage;
    CHECK(source.PrepareDrag(storage));
    COleDataObject data;
    data.Attach(static_cast<IDataObject*>(storage.GetInterface(&IID_IDataObject)), FALSE);
    Fill({101, 102, 103, 104});
    CHECK(OnDragOver(&data, 0, CPoint(3, 5)) == DROPEFFECT_MOVE && m_iDragIndex == 0 && m_rectDrag.Width() == 6);
    CHECK(OnDragOver(&data, MK_CONTROL, CPoint(3, 5)) == DROPEFFECT_COPY && m_bIsDragCopy);
    m_DropSource.m_bDeleteOnDrop = FALSE;
    OnDragLeave();
    CHECK(m_iDragIndex == -1 && m_rectDrag.IsRectEmpty() && m_DropSource.m_bDeleteOnDrop);
    m_bLocked = TRUE;
    CHECK(OnDragOver(&data, 0, CPoint(3, 5)) == DROPEFFECT_NONE);
    m_bLocked = FALSE;
    CHECK(Throws([&] { OnDragOver(nullptr, 0, CPoint(3, 5)); }) && Throws([&] { CMFCToolBar::CreateDroppedButton(nullptr); }));

    const CPoint empty(590, 5);
    const auto drop = [&](int index, int own, DROPEFFECT effect, CPoint point) {
        Fill({101, 102, 103, 104});
        m_iDragIndex = index;
        m_pDragButton = own < 0 ? nullptr : GetButton(own);
        const BOOL dropped = OnDrop(&data, effect, point);
        CHECK(m_iDragIndex == -1 && !m_pDragButton);
        return dropped;
    };
    CHECK(!drop(-1, -1, DROPEFFECT_COPY, empty) && Calls(""));
    CHECK(drop(2, -1, DROPEFFECT_COPY, empty) && Has({101, 102, 120, 103, 104}) && Calls("dropped insert120 "));
    CHECK(drop(0, 2, DROPEFFECT_MOVE, empty) && Has({120, 101, 102, 104}) && Calls("dropped remove2 cancel103 insert120 "));
    CHECK(drop(4, 1, DROPEFFECT_MOVE, empty) && Has({101, 103, 104, 120}));
    CHECK(drop(1, 1, DROPEFFECT_COPY, empty) && Has({101, 120, 102, 103, 104}));
    for (int index : {1, 2}) {
        CHECK(drop(index, 1, DROPEFFECT_MOVE, empty) && Has({101, 102, 103, 104}) && Calls("dropped separate "));
        CHECK(!drop(index, 1, DROPEFFECT_MOVE, Point(1)) && Has({101, 102, 103, 104}) && Calls(""));
    }
    Button::accepted = FALSE;
    CHECK(drop(2, -1, DROPEFFECT_COPY, empty) && Has({101, 102, 103, 104}));
    Button::accepted = TRUE;
    m_bAltCustomizeMode = TRUE;
    CHECK(drop(0, -1, DROPEFFECT_COPY, empty) && Calls("dropped insert120 save120 "));
    m_bAltCustomizeMode = FALSE;
}

void Bar::Options() {
    // The name of the profile is the start of the path.
    const wchar_t profile[] = L"Software\\OpenMFCToolbarButtons\\";
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMFCToolbarButtons");
    CHECK(!LoadParameters(profile) && !LoadLargeIconsState(profile));
    m_bShowTooltips = m_bShowShortcutKeys = FALSE;
    m_bLargeIcons = TRUE;
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::SLIDE);
    m_UsageCount.Reset();
    AddCommandUsage(103);
    CHECK(SaveParameters(profile));
    m_bShowTooltips = m_bShowShortcutKeys = TRUE;
    m_bLargeIcons = FALSE;
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    m_UsageCount.Reset();
    CHECK(LoadLargeIconsState(profile) && m_bLargeIcons && m_sizeCurButton == m_sizeButton);
    CHECK(LoadParameters(profile) && !m_bShowTooltips && !m_bShowShortcutKeys && m_sizeCurButton == CSize(46, 44));
    CHECK(CMFCPopupMenu::GetAnimationType() == CMFCPopupMenu::SLIDE && m_UsageCount.GetCount(103) == 1);
    m_bShowTooltips = m_bShowShortcutKeys = TRUE;
    CMFCPopupMenu::SetAnimationType(CMFCPopupMenu::NO_ANIMATION);
    SetLargeIcons(FALSE);
    CHECK(CMFCToolBar::SaveState(profile, 5, 0x33) && RemoveStateFromRegistry(profile, 5, 0x33));
    CHECK(!RemoveStateFromRegistry(profile, 5, 0x33));
    ::RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OpenMFCToolbarButtons");
}

void Bar::Siblings(Frame& frame) {
    Bar other;
    CHECK(other.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 502));
    other.Fill({101});
    frame.EnableDocking(CBRS_ALIGN_ANY);
    SetSiblingToolBar(&other);
    CHECK(m_bElderBrother && !other.m_bElderBrother && other.GetSiblingToolBar() == this && !CanHandleSiblings());
    for (Bar* bar : {this, &other}) {
        bar->EnableDocking(CBRS_ALIGN_ANY);
        frame.DockPane(bar);
    }
    CHECK(CanHandleSiblings() && other.CanHandleSiblings() && !IsOneRowWithSibling());
    for (Bar* bar : {this, &other}) {
        CRect a, b;
        bar->SetOneRowWithSibling();
        GetWindowRect(a);
        other.GetWindowRect(b);
        CHECK(IsOneRowWithSibling() && a.top == b.top && b.left == a.right);
        bar->SetTwoRowsWithSibling();
        GetWindowRect(a);
        other.GetWindowRect(b);
        CHECK(!IsOneRowWithSibling() && a.left == b.left && b.top >= a.bottom);
    }
    other.DestroyWindow();
}
}

int main() {
    using namespace toolbar_buttons;
    setvbuf(stdout, nullptr, _IONBF, 0);
    static App app;
    if (!AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0) || !AfxOleInit()) return 2;
    app.SetRegistryKey(L"OpenMFCToolbarButtons");
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Toolbars", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CRect(0, 0, 620, 400)));
    app.m_pMainWnd = frame;
    ::SetCursorPos(1000, 700);   // away from the toolbars
    Bar bar;
    CHECK(bar.Create(frame, AFX_DEFAULT_TOOLBAR_STYLE, 501));
    CHECK(CMFCToolBar::FromHandlePermanent(bar.m_hWnd) == &bar);
    bar.Insertion();
    bar.Removal();
    bar.Properties();
    bar.Keys();
    bar.Mouse(*frame);
    bar.Focus(*frame);
    bar.Messages();
    bar.Sizes();
    bar.Lists();
    bar.Accessibility();
    bar.Customizing();
    bar.Dropping();
    bar.Options();
    bar.DestroyWindow();
    Bar docked;
    CHECK(docked.Create(frame, AFX_DEFAULT_TOOLBAR_STYLE, 503));
    docked.Fill({101, 102});
    docked.Siblings(*frame);
    docked.DestroyWindow();
    CHECK(CMFCToolBar::GetAllToolbars().IsEmpty());
    std::puts("Toolbar button checks passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
