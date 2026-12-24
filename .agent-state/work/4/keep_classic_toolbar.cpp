// CToolBar: images, buttons, texts, wrapping, layout, embedded controls, hit
// test, command updates and borders. Runs against either library.
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxpriv.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

namespace {

CWinApp application;

class Bar : public CToolBar {
public:
    using CToolBar::m_bDelayedButtonLayout;
    using CToolBar::m_hbmImageWell;
    using CToolBar::m_sizeButton;
    using CToolBar::m_sizeImage;
    using CToolBar::CalcSize;
    using CToolBar::Layout;
    using CToolBar::OnToolHitTest;
    using CToolBar::SizeToolBar;
    using CToolBar::WrapToolBar;
};

class Frame : public CFrameWnd {
public:
    BOOL OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override {
        if (code == CN_UPDATE_COMMAND_UI) {
            auto* ui = static_cast<CCmdUI*>(extra);
            if (id == 101) { ui->SetCheck(1); return TRUE; }
            if (id == 102) { ui->Enable(FALSE); return TRUE; }
            if (id == 103) { ui->SetCheck(2); ui->SetText(L"ignored"); return TRUE; }
            if (id == 104) return FALSE;    // Without a handler the button is disabled.
        }
        if (code == CN_COMMAND && info && id >= 100 && id != 104) return TRUE;
        return CFrameWnd::OnCmdMsg(id, code, extra, info);
    }
};

// One letter for each button: b button, h hidden button, s separator, c place of a control.
std::vector<TBBUTTON> Make(const char* letters) {
    std::vector<TBBUTTON> buttons;
    for (int id = 100; *letters; ++letters, ++id) {
        TBBUTTON button{};
        button.iString = -1;
        button.fsState = TBSTATE_ENABLED;
        button.idCommand = id;
        if (*letters == 'h') button.fsState |= TBSTATE_HIDDEN;
        if (*letters == 's' || *letters == 'c') {
            button.fsStyle = TBSTYLE_SEP;
            button.iBitmap = *letters == 's' ? 8 : 50;
            if (*letters == 's') button.idCommand = 0;
        }
        buttons.push_back(button);
    }
    return buttons;
}

std::string Rows(const std::vector<TBBUTTON>& buttons) {
    std::string rows;
    for (const TBBUTTON& button : buttons) rows += button.fsState & TBSTATE_WRAP ? '|' : '.';
    return rows;
}

CSize SizeOf(Bar& bar, std::vector<TBBUTTON>& buttons) {
    return bar.CalcSize(buttons.data(), static_cast<int>(buttons.size()));
}

std::string Wrapped(Bar& bar, const char* letters, int width) {
    auto buttons = Make(letters);
    const int count = static_cast<int>(buttons.size());
    const int rows = bar.WrapToolBar(buttons.data(), count, width);
    const std::string result = Rows(buttons);
    CHECK(rows == 1 + std::count(result.begin(), result.end(), '|'));
    return result;
}

std::string Fitted(Bar& bar, const char* letters, int length, BOOL vertical) {
    auto buttons = Make(letters);
    bar.SizeToolBar(buttons.data(), static_cast<int>(buttons.size()), length, vertical);
    const CSize size = SizeOf(bar, buttons);
    return Rows(buttons) + " " + std::to_string(size.cx) + " " + std::to_string(size.cy);
}

HBITMAP Images(int width) {
    CClientDC screen(nullptr);
    return ::CreateCompatibleBitmap(screen, width, 15);
}

// ---------------------------------------------------------------------------

std::vector<BYTE> BitmapResource(int width, int height) {
    const int stride = (width * 4 + 31) / 32 * 4;
    std::vector<BYTE> data(sizeof(BITMAPINFOHEADER) + 16 * sizeof(RGBQUAD) + stride * height, 0x77);
    auto* header = reinterpret_cast<BITMAPINFOHEADER*>(data.data());
    *header = {sizeof(BITMAPINFOHEADER), width, height, 1, 4, BI_RGB};
    auto* colors = reinterpret_cast<RGBQUAD*>(header + 1);
    std::memset(colors, 0, 16 * sizeof(RGBQUAD));
    colors[7] = {192, 192, 192, 0};
    return data;
}

// A copy of this program with a toolbar and its bitmap.
class Resources {
public:
    Resources() {
        wchar_t program[MAX_PATH], folder[MAX_PATH];
        ::GetModuleFileNameW(nullptr, program, MAX_PATH);
        ::GetTempPathW(MAX_PATH, folder);
        CHECK(::GetTempFileNameW(folder, L"tb", 0, path_));
        CHECK(::CopyFileW(program, path_, FALSE));
        const HANDLE update = ::BeginUpdateResourceW(path_, FALSE);
        CHECK(update);
        WORD bar[] = {1, 24, 20, 4, 200, 0, 201, 202};
        auto bitmap = BitmapResource(72, 20);
        for (WORD id : {WORD(300), WORD(301)})
            CHECK(::UpdateResourceW(update, RT_TOOLBAR, MAKEINTRESOURCEW(id), 0x409, bar, sizeof(bar)));
        CHECK(::UpdateResourceW(update, RT_BITMAP, MAKEINTRESOURCEW(300), 0x409, bitmap.data(), static_cast<DWORD>(bitmap.size())));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module_ = ::LoadLibraryExW(path_, nullptr, LOAD_LIBRARY_AS_DATAFILE);
        CHECK(module_);
        old_ = AfxGetResourceHandle();
        AfxSetResourceHandle(module_);
    }
    ~Resources() {
        AfxSetResourceHandle(old_);
        ::FreeLibrary(module_);
        ::DeleteFileW(path_);
    }

private:
    wchar_t path_[MAX_PATH];
    HMODULE module_;
    HINSTANCE old_;
};

COLORREF FirstPixel(HBITMAP bitmap) {
    CClientDC screen(nullptr);
    CDC dc;
    dc.CreateCompatibleDC(&screen);
    const HGDIOBJ old = ::SelectObject(dc, bitmap);
    const COLORREF color = dc.GetPixel(0, 0);
    ::SelectObject(dc, old);
    return color;
}

COLORREF OnScreen(COLORREF color) {
    CClientDC screen(nullptr);
    CDC dc;
    dc.CreateCompatibleDC(&screen);
    CBitmap bitmap;
    bitmap.CreateCompatibleBitmap(&screen, 1, 1);
    CBitmap* old = dc.SelectObject(&bitmap);
    color = dc.SetPixel(0, 0, color);
    dc.SelectObject(old);
    return color;
}

void TestResources(Frame& frame) {
    Resources resources;
    Bar bar;
    CHECK(bar.CreateEx(&frame));
    CHECK(bar.LoadToolBar(300));
    CHECK(bar.GetCount() == 4 && bar.m_sizeImage == CSize(24, 20) && bar.m_sizeButton == CSize(31, 27));
    CHECK(bar.GetItemID(0) == 200 && bar.GetItemID(1) == ID_SEPARATOR && bar.GetItemID(3) == 202);
    UINT id, style;
    int image;
    bar.GetButtonInfo(1, id, style, image);
    CHECK(id == 0 && style == TBBS_SEPARATOR && image == 6);
    bar.GetButtonInfo(3, id, style, image);
    CHECK(id == 202 && style == TBBS_BUTTON && image == 2);

    // Gray becomes the color of the buttons.
    CHECK(FirstPixel(bar.m_hbmImageWell) == OnScreen(::GetSysColor(COLOR_BTNFACE)));
    bar.SendMessage(WM_SYSCOLORCHANGE);
    CHECK(FirstPixel(bar.m_hbmImageWell) == OnScreen(::GetSysColor(COLOR_BTNFACE)));

    CHECK(!bar.LoadToolBar(999) && bar.GetCount() == 4 && !bar.LoadBitmap(301));
    const HBITMAP old = bar.m_hbmImageWell;
    CHECK(!bar.LoadToolBar(301) && bar.m_hbmImageWell == old);    // A toolbar without a bitmap.
    CHECK(bar.LoadBitmap(300));
    bar.DestroyWindow();
}

void TestButtons(Frame& frame) {
    Bar bar;
    CHECK(bar.m_sizeButton == CSize(23, 22) && bar.m_sizeImage == CSize(16, 15));
    CHECK(bar.GetBorders() == CRect(6, 3, 6, 3) && bar.m_bDelayedButtonLayout);
    CHECK(bar.CreateEx(&frame, 0, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP));
    CHECK((bar.GetStyle() & (CCS_NORESIZE | CCS_NOPARENTALIGN | CCS_NODIVIDER)) == (CCS_NORESIZE | CCS_NOPARENTALIGN | CCS_NODIVIDER));
    const UINT ids[] = {100, 0, 101, 102};
    CHECK(bar.SetButtons(ids, 4) && bar.GetCount() == 4);
    CHECK(bar.CommandToIndex(102) == 3 && bar.CommandToIndex(999) == -1);
    UINT id, style;
    int image;
    bar.GetButtonInfo(1, id, style, image);
    CHECK(style == TBBS_SEPARATOR && image == 8);    // It has no line in a toolbar that is not flat.

    CRect rect;
    bar.GetItemRect(0, rect);
    CHECK(!bar.m_bDelayedButtonLayout && !rect.IsRectEmpty());
    bar.SetButtonStyle(2, TBBS_CHECKBOX | TBBS_CHECKED | TBBS_DISABLED);
    CHECK(bar.m_bDelayedButtonLayout && bar.GetButtonStyle(2) == (TBBS_CHECKBOX | TBBS_CHECKED | TBBS_DISABLED));
    CHECK(!bar.GetToolBarCtrl().IsButtonEnabled(101) && bar.GetToolBarCtrl().IsButtonChecked(101));
    bar.Layout();
    bar.SetButtonStyle(2, bar.GetButtonStyle(2));
    CHECK(!bar.m_bDelayedButtonLayout);
    bar.SetButtonInfo(2, 200, TBBS_BUTTON, 7);
    bar.GetButtonInfo(2, id, style, image);
    CHECK(id == 200 && style == TBBS_BUTTON && image == 7 && bar.m_bDelayedButtonLayout);

    CHECK(bar.GetButtonText(0).IsEmpty());
    CHECK(bar.SetButtonText(0, L"one") && bar.SetButtonText(2, L"two") && bar.SetButtonText(3, L"one"));
    TBBUTTON first{}, last{};
    CHECK(bar.GetToolBarCtrl().GetButton(0, &first) && bar.GetToolBarCtrl().GetButton(3, &last));
    CHECK(first.iString == last.iString);    // Equal texts are one string of the control.
    CString text;
    bar.GetButtonText(2, text);
    CHECK(text == L"two" && bar.GetButtonText(3) == L"one");

    bar.SetSizes(CSize(40, 38), CSize(16, 15));
    CHECK(bar.m_sizeButton == CSize(40, 38));
    CHECK(bar.SetButtons(nullptr, 2) && bar.GetCount() == 2 && bar.GetItemID(1) == 0);
    CHECK(bar.SetButtons(ids, 0) && bar.GetCount() == 0);
    bar.DestroyWindow();
}

void TestImages(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame));
    const HBITMAP first = Images(64), second = Images(32);
    CHECK(bar.SetBitmap(first) && bar.m_hbmImageWell == first);
    CHECK(bar.AddReplaceBitmap(second) && bar.m_hbmImageWell == second);
    bar.SendMessage(WM_SYSCOLORCHANGE);    // Only bitmaps from a resource can change.
    CHECK(bar.m_hbmImageWell == second && ::GetObjectType(second) == OBJ_BITMAP);
    bar.DestroyWindow();
}

void TestWrapping(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame));    // Buttons of 23x22
    auto buttons = Make("bbsbhc");
    CHECK(SizeOf(bar, buttons) == CSize(3 * 23 + 8 + 50, 22));
    buttons[2].fsState |= TBSTATE_WRAP;    // The separator lies between the rows.
    CHECK(SizeOf(bar, buttons) == CSize(23 + 50, 22 + 8 + 22));
    bar.ModifyStyle(TBSTYLE_FLAT, 0);
    CHECK(SizeOf(bar, buttons) == CSize(23 + 50, 22 + 5 + 22));
    bar.ModifyStyle(0, TBSTYLE_FLAT);

    CHECK(Wrapped(bar, "bbbbbb", 0) == "|||||.");
    CHECK(Wrapped(bar, "bbbbbb", 45) == "|||||." && Wrapped(bar, "bbbbbb", 46) == ".|.|..");
    CHECK(Wrapped(bar, "bbsbbsbb", 99) == "..|..|..");     // At separators,
    CHECK(Wrapped(bar, "bbsbbsbb", 100) == ".....|..");    // and at the last one that is possible.
    CHECK(Wrapped(bar, "bbcbbcbb", 46) == ".|.||.|.");     // A control stays with the next button.
    CHECK(Wrapped(bar, "cc", 0) == "..");
    CHECK(Wrapped(bar, "bbhbb", 46) == ".|...");

    CHECK(Fitted(bar, "bbbbbbb", 140, FALSE) == "...|... 92 44");    // Two rows of equal width
    CHECK(Fitted(bar, "bbbbbbb", 161, FALSE) == "....... 161 22");
    CHECK(Fitted(bar, "bbbbbbb", 44, TRUE) == "...|... 92 44");
    CHECK(Fitted(bar, "bbbbbbb", 65, TRUE) == "...|... 92 44");
    CHECK(Fitted(bar, "bbbbbbb", 66, TRUE) == "..|..|. 69 66");
    CHECK(Fitted(bar, "bbbbbbb", 1000, TRUE) == "||||||. 23 154");
    CHECK(Fitted(bar, "bbbbbbb", 0, TRUE) == "....... 161 22");
    bar.DestroyWindow();
}

void TestLayout(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_SIZE_DYNAMIC, CRect(1, 2, 3, 4)));
    const UINT ids[] = {100, 101, 0, 102, 103};
    bar.SetButtons(ids, 5);
    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == CSize(4 * 23 + 6 + 4, 22 + 6));
    CHECK(bar.CalcFixedLayout(TRUE, TRUE) == CSize(32767, 22 + 6));
    CHECK(bar.CalcFixedLayout(FALSE, FALSE) == CSize(23 + 6, 4 * 22 + 6 + 4));    // The borders turn, too.
    CHECK(bar.CalcDynamicLayout(60, LM_HORZ) == CSize(46 + 4, 44 + 6 + 6));
    CHECK(bar.CalcDynamicLayout(-1, LM_VERTDOCK) == bar.CalcFixedLayout(FALSE, FALSE));
    bar.m_nMRUWidth = 46;
    CHECK(bar.CalcDynamicLayout(-1, LM_HORZ | LM_MRUWIDTH) == CSize(46 + 4, 44 + 6 + 6));
    CHECK(bar.m_nMRUWidth == 46 && !(bar.GetButtonStyle(2) & TBBS_WRAPPED));    // Only LM_COMMIT changes the buttons.
    bar.CalcDynamicLayout(60, LM_HORZ | LM_COMMIT);
    CHECK(bar.GetButtonStyle(2) & TBBS_WRAPPED);
    bar.CalcDynamicLayout(1000, LM_HORZ | LM_COMMIT);
    CHECK(!(bar.GetButtonStyle(2) & TBBS_WRAPPED));

    // The bar has rows of its own even if the program chose others.
    bar.SetBarStyle(CBRS_ALIGN_TOP | CBRS_SIZE_FIXED);
    bar.SetButtonStyle(0, TBBS_WRAPPED);
    CHECK(bar.CalcFixedLayout(FALSE, TRUE) == CSize(3 * 23 + 6 + 4, 44 + 6));

    // SetHeight puts the space around the buttons.
    bar.SetHeight(29);
    CHECK(bar.m_cyTopBorder == 4 && bar.m_cyBottomBorder == 3);
    bar.SetBarStyle(CBRS_ALIGN_TOP | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM);
    bar.SetHeight(29);
    CHECK(bar.m_cyTopBorder == 2 && bar.m_cyBottomBorder == 1);
    CHECK(bar.CalcFixedLayout(FALSE, TRUE).cy == 29);
    bar.DestroyWindow();
}

void TestControls(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_SIZE_DYNAMIC));
    const UINT ids[] = {100, 101, 102, 103};
    bar.SetButtons(ids, 4);
    bar.SetButtonInfo(2, 700, TBBS_SEPARATOR, 60);
    CRect place;
    bar.GetItemRect(2, place);
    CStatic control;
    CHECK(control.Create(L"", WS_CHILD | WS_VISIBLE, CRect(place.TopLeft() + CSize(3, 1), CSize(50, 15)), &bar, 700));

    // The control moves to the next row with its place.
    bar.CalcDynamicLayout(80, LM_HORZ | LM_COMMIT);
    CHECK(bar.GetButtonStyle(1) & TBBS_WRAPPED);
    bar.m_bDelayedButtonLayout = FALSE;
    CRect moved, window;
    bar.GetItemRect(2, moved);
    control.GetWindowRect(window);
    bar.ScreenToClient(window);
    CHECK(moved.top > place.top && moved.left < place.left);
    CHECK(window == CRect(moved.TopLeft() + CSize(3, 1), CSize(50, 15)));
    control.DestroyWindow();
    bar.DestroyWindow();
}

void TestMouse(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP));
    const UINT ids[] = {100, 0, 101};
    bar.SetButtons(ids, 3);
    frame.RecalcLayout();
    CRect first, separator, last;
    bar.GetItemRect(0, first);
    bar.GetItemRect(1, separator);
    bar.GetItemRect(2, last);
    TOOLINFO info{sizeof(TOOLINFO)};
    CHECK(bar.OnToolHitTest(last.CenterPoint(), &info) == 101);
    CHECK(info.hwnd == bar.m_hWnd && info.uId == 101 && info.lpszText == LPSTR_TEXTCALLBACK);
    CHECK(info.rect.left == last.left && info.rect.right == last.right + 1 && info.rect.bottom == last.bottom + 1);
    CHECK(bar.OnToolHitTest(first.CenterPoint(), nullptr) == 100);
    CHECK(bar.OnToolHitTest(CPoint(first.left, first.bottom), nullptr) == 100);
    CHECK(bar.OnToolHitTest(CPoint(separator.left + 2, separator.CenterPoint().y), nullptr) == -1);
    CHECK(bar.OnToolHitTest(CPoint(last.right + 30, 5), nullptr) == -1);
    CHECK(bar.SendMessage(WM_NCHITTEST, 0, MAKELPARAM(-5, -5)) == HTCLIENT);
    bar.DestroyWindow();
}

void TestUpdates(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame));
    const UINT ids[] = {100, 101, 0, 102, 103, 104};
    bar.SetButtons(ids, 6);
    bar.OnUpdateCmdUI(&frame, FALSE);
    CHECK(bar.GetButtonStyle(5) == TBBS_BUTTON);
    bar.OnUpdateCmdUI(&frame, TRUE);
    CHECK(bar.GetButtonStyle(0) == TBBS_BUTTON && bar.GetButtonStyle(1) == (TBBS_CHECKBOX | TBBS_CHECKED));
    CHECK(bar.GetButtonStyle(2) == TBBS_SEPARATOR && bar.GetButtonStyle(3) == TBBS_DISABLED);
    CHECK(bar.GetButtonStyle(4) == (TBBS_CHECKBOX | TBBS_INDETERMINATE) && bar.GetButtonStyle(5) == TBBS_DISABLED);
    bar.DestroyWindow();
}

void TestFrame(Frame& frame) {
    Bar bar;
    CHECK(bar.CreateEx(&frame, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_GRIPPER | CBRS_BORDER_TOP, CRect(1, 2, 3, 4)));
    NCCALCSIZE_PARAMS sizes{};
    ::SetRect(&sizes.rgrc[0], 0, 0, 200, 100);
    CHECK(bar.SendMessage(WM_NCCALCSIZE, FALSE, reinterpret_cast<LPARAM>(&sizes)) == 0);
    CHECK(CRect(sizes.rgrc[0]) == CRect(1 + 7, 2 + 2, 200 - 3, 100 - 4));
    bar.Layout();
    bar.SetBarStyle(bar.GetBarStyle() | CBRS_BORDER_BOTTOM);
    CHECK(bar.m_bDelayedButtonLayout);
    ::SetRect(&sizes.rgrc[0], 0, 0, 200, 100);
    bar.SendMessage(WM_NCCALCSIZE, FALSE, reinterpret_cast<LPARAM>(&sizes));
    CHECK(sizes.rgrc[0].bottom == 100 - 4 - 2);

    // Bars take the font without a change of their buttons.
    bar.SendMessage(WM_SETFONT, reinterpret_cast<WPARAM>(::GetStockObject(DEFAULT_GUI_FONT)), TRUE);
    CHECK(bar.m_sizeButton == CSize(23, 22) && (bar.GetStyle() & (TBSTYLE_FLAT | TBSTYLE_TRANSPARENT)) == TBSTYLE_FLAT);
    bar.SetOwner(&frame);
    CHECK(bar.GetOwner() == &frame);

    bar.SetWindowText(L"Name");
    VARIANT self{};
    self.vt = VT_I4;
    self.lVal = CHILDID_SELF;
    BSTR name = nullptr;
    CHECK(bar.get_accName(self, &name) == S_OK && !std::wcscmp(name, L"Name"));
    ::SysFreeString(name);
    bar.DestroyWindow();
}

} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, L"", SW_SHOW));
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Toolbar", WS_OVERLAPPEDWINDOW, CRect(20, 20, 620, 420)));
    frame->ShowWindow(SW_SHOWNOACTIVATE);
    TestResources(*frame);
    TestButtons(*frame);
    TestImages(*frame);
    TestWrapping(*frame);
    TestLayout(*frame);
    TestControls(*frame);
    TestMouse(*frame);
    TestUpdates(*frame);
    TestFrame(*frame);
    frame->DestroyWindow();
    std::puts("classic toolbar passed");
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
