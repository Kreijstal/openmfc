// Pixel checks for the Office XP visual manager. Every colour, brush and pen
// gets a value of its own, so a painted pixel tells where it came from.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagerofficexp.h>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstring>
#include <cstdio>
#include <dbghelp.h>
namespace diag {
inline LONG CALLBACK Report(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != 0xc0000005) return 0;
    void* frames[40]; const int count = ::CaptureStackBackTrace(0, 40, frames, nullptr);
    std::printf("DIAG crash at %p kind %llx address %llx\n", info->ExceptionRecord->ExceptionAddress, (unsigned long long)info->ExceptionRecord->ExceptionInformation[0], (unsigned long long)info->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0; i < count; ++i) { HMODULE m = nullptr; char name[MAX_PATH] = ""; ::GetModuleHandleExA(6, (LPCSTR)frames[i], &m); ::GetModuleFileNameA(m, name, MAX_PATH); const char* s = std::strrchr(name, '\\'); std::printf("DIAG   %s+%llx\n", s ? s + 1 : name, (unsigned long long)((char*)frames[i] - (char*)m)); }
    std::fflush(stdout); return 0;
}
struct Install { Install() { ::AddVectoredExceptionHandler(1, Report); } }; inline Install install;
}


#define CHECK_(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)
#define CHECK(...) do { std::printf("DIAG line %d\n", __LINE__); CHECK_((__VA_ARGS__)); } while (0)

namespace officexp_look {
const COLORREF kEmpty = RGB(255, 0, 255);
const CRect kRect(10, 10, 40, 30);
const CRect kInner(11, 11, 39, 29);

struct Canvas : CDC {
    enum { Width = 90, Height = 60 };
    HBITMAP bitmap, old;
    DWORD* bits = nullptr;
    Canvas() {
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), Width, -Height, 1, 32, BI_RGB};
        CHECK(CreateCompatibleDC(nullptr));
        bitmap = ::CreateDIBSection(m_hDC, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
        CHECK(bitmap && bits);
        old = static_cast<HBITMAP>(::SelectObject(m_hDC, bitmap));
        Clear();
    }
    ~Canvas() {
        ::SelectObject(m_hDC, old);
        ::DeleteObject(bitmap);
    }
    void Clear() {
        ::GdiFlush();
        for (int i = 0; i < Width * Height; ++i) bits[i] = 0xff00ff;
    }
    COLORREF At(int x, int y) {
        ::GdiFlush();
        const DWORD value = bits[y * Width + x];
        return RGB(BYTE(value >> 16), BYTE(value >> 8), BYTE(value));
    }
    CRect Of(COLORREF color, bool inverse = false) {
        CRect found(0, 0, 0, 0);
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x)
                if ((At(x, y) == color) != inverse) found.UnionRect(found, CRect(x, y, x + 1, y + 1));
        return found;
    }
    CRect Ink() { return Of(kEmpty, true); }
    // Exactly the outline of the rectangle has the colour.
    bool Framed(const CRect& rect, COLORREF color) {
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x) {
                const bool edge = rect.PtInRect(CPoint(x, y)) &&
                                  (x == rect.left || x == rect.right - 1 || y == rect.top || y == rect.bottom - 1);
                if (edge != (At(x, y) == color)) return false;
            }
        return true;
    }
    bool Filled(const CRect& rect, COLORREF color) {
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x)
                if ((rect.PtInRect(CPoint(x, y)) != FALSE) != (At(x, y) == color)) return false;
        return true;
    }
};

struct Button : CMFCToolBarButton {
    void Parent(CWnd* parent) { m_pWndParent = parent; }
};
struct MenuButton : CMFCToolBarMenuButton {
    BOOL open = FALSE;
    BOOL IsDroppedDown() const override { return open; }
    void Place(CWnd* parent, const CRect& rect) {
        m_pWndParent = parent;
        SetRect(rect);
    }
};
struct ToolBar : CMFCToolBar {
    void Dialog(BOOL dialog) { m_bIsDlgControl = dialog; }
};
struct Popup : CMFCPopupMenu {
    void Open(MenuButton* button, DROP_DIRECTION direction) {
        m_pParentBtn = button;
        m_DropDirection = direction;
    }
};
struct AlertButton : CMFCDesktopAlertWndButton {
    void Set(BOOL pushed, BOOL hot, BOOL caption) {
        m_bPushed = pushed;
        m_bHighlighted = hot;
        m_bIsCaptionButton = caption;
    }
};
struct MessageBar : CMFCCaptionBar {
    MessageBar() { m_bIsMessageBarMode = TRUE; }
};
struct TabButton : CMFCButton {
    void Set(BOOL pushed, BOOL hot) {
        m_bPushed = pushed;
        m_bHighlighted = hot;
    }
};
struct FloatingFrame : CPaneFrameWnd {
    CWnd* pane = nullptr;
    CWnd* GetPane() const override { return pane; }
};

// Values that no mix of others produces.
const COLORREF kFace = RGB(1, 103, 0), kShadow = RGB(2, 103, 0), kDark = RGB(3, 103, 0), kHilite = RGB(4, 103, 0);
const COLORREF kText = RGB(5, 103, 0), kGray = RGB(6, 103, 0), kButtonText = RGB(7, 103, 0), kTextHilite = RGB(8, 103, 0);
const COLORREF kCaptionText = RGB(9, 103, 0), kBarWindow = RGB(10, 103, 0);
const COLORREF kFaceBrush = RGB(1, 105, 0), kActiveBrush = RGB(2, 105, 0), kInactiveBrush = RGB(3, 105, 0);
const COLORREF kBar = RGB(1, 101, 0), kLight = RGB(2, 101, 0), kRare = RGB(3, 101, 0), kTabs = RGB(4, 101, 0);
const COLORREF kHot = RGB(5, 101, 0), kDown = RGB(6, 101, 0), kChecked = RGB(7, 101, 0), kFloat = RGB(8, 101, 0);
const COLORREF kGripH = RGB(9, 101, 0), kGripV = RGB(10, 101, 0);
const COLORREF kSeparator = RGB(1, 102, 0), kItemPen = RGB(2, 102, 0);
const COLORREF kItem = RGB(1, 100, 0), kPressed = RGB(2, 100, 0), kMenuBorder = RGB(3, 100, 0), kMenuLight = RGB(4, 100, 0);
const COLORREF kPaneBorder = RGB(5, 100, 0), kGripper = RGB(6, 100, 0), kBarColor = RGB(7, 100, 0);

void Set(CBrush& brush, COLORREF color) {
    brush.DeleteObject();
    CHECK(brush.CreateSolidBrush(color));
}

struct Manager : CMFCVisualManagerOfficeXP {
    Manager() : CMFCVisualManagerOfficeXP(TRUE) {}
    Canvas dc;
    int fills = 0, grippers = 0;
    CRect lastFill;
    void OnFillHighlightedArea(CDC* target, CRect rect, CBrush* brush, CMFCToolBarButton* button) override {
        ++fills;
        lastFill = rect;
        CMFCVisualManagerOfficeXP::OnFillHighlightedArea(target, rect, brush, button);
    }
    void CreateGripperBrush() override {
        ++grippers;
        CMFCVisualManagerOfficeXP::CreateGripperBrush();
    }
    COLORREF BrushColor(const CBrush& brush) {
        LOGBRUSH data{};
        CHECK(::GetObject(brush.m_hObject, sizeof(data), &data) && data.lbStyle == BS_SOLID);
        return data.lbColor;
    }
    void Mark();
    void Palette();
    void Buttons(CWnd* parent);
    void Bars(CWnd* parent);
    void Menus(CWnd* parent);
    void Grippers();
    void Windows(CWnd* parent);
    void Tabs(CWnd* parent);
    void Small();
};

void Manager::Mark() {
    AFX_GLOBAL_DATA& global = *GetGlobalData();
    global.clrBarFace = kFace, global.clrBarShadow = kShadow, global.clrBarDkShadow = kDark, global.clrBarHilite = kHilite;
    global.clrBarText = kText, global.clrGrayedText = kGray, global.clrBtnText = kButtonText, global.clrTextHilite = kTextHilite;
    global.clrCaptionText = kCaptionText, global.clrBarWindow = kBarWindow;
    Set(global.brBarFace, kFaceBrush), Set(global.brActiveCaption, kActiveBrush), Set(global.brInactiveCaption, kInactiveBrush);
    m_clrMenuItemBorder = kItem, m_clrPressedButtonBorder = kPressed, m_clrMenuBorder = kMenuBorder, m_clrMenuLight = kMenuLight;
    m_clrPaneBorder = kPaneBorder, m_clrGripper = kGripper, m_clrBarBkgnd = kBarColor;
    Set(m_brBarBkgnd, kBar), Set(m_brMenuLight, kLight), Set(m_brMenuRarelyUsed, kRare), Set(m_brTabBack, kTabs);
    Set(m_brHighlight, kHot), Set(m_brHighlightDn, kDown), Set(m_brHighlightChecked, kChecked), Set(m_brFloatToolBarBorder, kFloat);
    Set(m_brGripperHorz, kGripH), Set(m_brGripperVert, kGripV);
    m_penSeparator.DeleteObject(), m_penSeparator.CreatePen(PS_SOLID, 1, kSeparator);
    m_penMenuItemBorder.DeleteObject(), m_penMenuItemBorder.CreatePen(PS_SOLID, 1, kItemPen);
    dc.Clear();
}

void Manager::Palette() {
    CHECK(IsOfficeXPStyleMenus() && GetPopupMenuBorderSize() == 1 && GetMenuShadowDepth() == 4);
    CHECK(!IsEmbossDisabledImage() && IsFadeInactiveImage() && !IsFrameMenuCheckedItems() && IsMenuFlatLook());
    CHECK(GetTasksPaneVertMargin() == 4 && GetTasksPaneTaskHorzOffset() == 12 && GetTasksPaneIconHorzOffset() == 5);
    CHECK(m_clrPressedButtonBorder == CLR_INVALID && !m_brGripperHorz.m_hObject && !m_brGripperVert.m_hObject);

    AFX_GLOBAL_DATA& global = *GetGlobalData();
    const AFX_GLOBAL_DATA* const data = &global;
    const int depth = global.m_nBitsPerPixel;
    const BOOL black = global.m_bIsBlackHighContrast, white = global.m_bIsWhiteHighContrast;
    global.m_nBitsPerPixel = 32;
    global.m_bIsBlackHighContrast = global.m_bIsWhiteHighContrast = FALSE;
    global.clrBarFace = RGB(200, 100, 0), global.clrWindow = RGB(0, 200, 255), global.clrHilite = RGB(255, 50, 100);
    global.clrBarShadow = RGB(100, 200, 250);
    OnUpdateSystemColors();
    CHECK(m_clrBarBkgnd == RGB(168, 115, 40));
    CHECK(m_clrMenuLight == RGB(28, 185, 219));
    CHECK(m_clrMenuRarelyUsed == RGB(157, 108, 37));
    CHECK(m_clrInactiveTabText == RGB(110, 55, 0) && m_clrMenuBorder == m_clrInactiveTabText);
    CHECK(m_clrGripper == RGB(110, 220, 255) && m_clrSeparator == RGB(172, 86, 0));
    CHECK(m_clrPaneBorder == data->clrBarShadow && m_clrMenuItemBorder == data->clrHilite);
    CHECK(m_clrHighlight == RGB(97, 146, 186) && m_clrHighlightDn == RGB(84, 127, 161));
    CHECK(m_clrHighlightChecked == RGB(65, 162, 199));
    CHECK(BrushColor(m_brHighlight) == m_clrHighlight && BrushColor(m_brBarBkgnd) == m_clrBarBkgnd);
    CHECK(BrushColor(m_brFloatToolBarBorder) == RGB(85, 170, 213));
    COLORREF background = 0, border = 0;
    GetSmartDockingBaseGuideColors(background, border);
    CHECK(background == m_clrBarBkgnd && border == m_clrMenuBorder && GetToolbarHighlightColor() == m_clrHighlight);

    // A light selection colour makes the highlight darker than its mix.
    global.clrHilite = RGB(250, 250, 200);
    OnUpdateSystemColors();
    CHECK(m_clrHighlight == RGB(86, 185, 193) && m_clrHighlightDn == RGB(93, 199, 208));

    for (int mode = 0; mode < 3; ++mode) {
        global.clrBtnFace = RGB(1, 1, 1), global.clrBtnShadow = RGB(2, 2, 2), global.clrBtnDkShadow = RGB(3, 3, 3);
        global.clrBarLight = RGB(4, 4, 4), global.clrWindow = RGB(5, 5, 5), global.clrHilite = RGB(6, 6, 6);
        global.m_nBitsPerPixel = mode == 0 ? 8 : 32;
        global.m_bIsBlackHighContrast = mode == 1;
        global.m_bIsWhiteHighContrast = mode == 2;
        OnUpdateSystemColors();
        CHECK(m_clrBarBkgnd == data->clrBtnFace && m_clrMenuLight == data->clrWindow && m_clrSeparator == data->clrBtnShadow);
        CHECK(m_clrHighlight == (mode == 1 ? data->clrHilite : data->clrBtnFace) && m_clrHighlightDn == m_clrHighlight);
        CHECK(m_clrHighlightChecked == (mode == 1 ? data->clrHilite : data->clrWindow));
        CHECK(m_clrMenuRarelyUsed == (mode == 1 ? data->clrBtnFace : data->clrBarLight));
        CHECK(m_clrMenuItemBorder == (mode == 0 ? data->clrHilite : data->clrBtnDkShadow));
        CHECK(m_clrMenuBorder == data->clrBtnDkShadow && BrushColor(m_brTabBack) == data->clrBtnFace);
    }
    global.m_nBitsPerPixel = depth;
    global.m_bIsBlackHighContrast = black;
    global.m_bIsWhiteHighContrast = white;
}

void Manager::Buttons(CWnd* parent) {
    ToolBar bar;
    CMFCPopupMenuBar menuBar;
    CHECK(bar.Create(parent) && menuBar.Create(parent));
    Mark();

    const auto look = [&](CMFCToolBarButton& button, AFX_BUTTON_STATE state, COLORREF fill, const CRect& area, COLORREF border,
                          const CRect& frame) {
        dc.Clear();
        OnFillButtonInterior(&dc, &button, kRect, state);
        const bool filled = fill == kEmpty ? dc.Ink().IsRectEmpty() != FALSE : dc.Filled(area, fill);
        dc.Clear();
        OnDrawButtonBorder(&dc, &button, kRect, state);
        const bool framed = border == kEmpty ? dc.Ink().IsRectEmpty() != FALSE : dc.Framed(frame, border);
        dc.Clear();
        return filled && framed;
    };
    Button button;
    CHECK(look(button, ButtonsIsRegular, kEmpty, kRect, kEmpty, kRect));
    CHECK(look(button, ButtonsIsHighlighted, kHot, kInner, kItem, kRect));
    CHECK(look(button, ButtonsIsPressed, kHot, kInner, kPressed, kRect));
    button.m_nStyle = TBBS_PRESSED;
    CHECK(look(button, ButtonsIsPressed, kDown, kInner, kPressed, kRect));
    button.m_nStyle = TBBS_CHECKED;
    CHECK(look(button, ButtonsIsPressed, kChecked, kRect, kItem, kRect));
    CHECK(look(button, ButtonsIsHighlighted, kDown, kRect, kItem, kRect));
    button.m_nStyle = TBBS_CHECKED | TBBS_DISABLED;
    CHECK(look(button, ButtonsIsHighlighted, kDown, kRect, kItem, kRect));
    CHECK(GetToolbarButtonTextColor(&button, ButtonsIsHighlighted) == kTextHilite);
    CHECK(GetToolbarButtonTextColor(&button, ButtonsIsPressed) == kGray);
    button.m_nStyle = 0;
    CHECK(GetToolbarButtonTextColor(&button, ButtonsIsHighlighted) == kButtonText);
    CHECK(GetToolbarButtonTextColor(&button, ButtonsIsPressed) == kText);
    button.m_nStyle = TBBS_CHECKED;
    CHECK(GetToolbarButtonTextColor(&button, ButtonsIsHighlighted) == kTextHilite);
    m_bEnableToolbarButtonFill = FALSE;
    CHECK(look(button, ButtonsIsPressed, kEmpty, kRect, kItem, kRect));
    m_bEnableToolbarButtonFill = TRUE;

    // Without a border for pressed buttons the one of items is used.
    button.m_nStyle = 0;
    m_clrPressedButtonBorder = CLR_INVALID;
    CHECK(look(button, ButtonsIsPressed, kHot, kInner, kItem, kRect));
    m_clrPressedButtonBorder = kPressed;

    MenuButton menu;
    menu.Place(&bar, kRect);
    CHECK(look(menu, ButtonsIsPressed, kHot, kInner, kPressed, kRect));
    menu.open = TRUE;
    CHECK(look(menu, ButtonsIsPressed, kBar, kInner, kItem, kRect));
    menu.m_nStyle = TBBS_DISABLED;
    CHECK(look(menu, ButtonsIsHighlighted, kLight, kInner, kItem, kRect));
    menu.m_nStyle = TBBS_CHECKED;
    menu.Place(&menuBar, kRect);
    CHECK(look(menu, ButtonsIsPressed, kChecked, kRect, kItem, CRect(10, 10, 40, 31)));
    menu.m_nStyle = TBBS_PRESSED;
    CHECK(look(menu, ButtonsIsPressed, kHot, kInner, kItem, kRect));

    OnDrawButtonSeparator(&dc, &button, kRect, ButtonsIsRegular, TRUE);
    CHECK(dc.Filled(CRect(10, 10, 11, 30), kItemPen));
    dc.Clear();
    OnDrawButtonSeparator(&dc, &button, kRect, ButtonsIsRegular, FALSE);
    CHECK(dc.Filled(CRect(10, 10, 40, 11), kItemPen));
    dc.Clear();
}

void Manager::Bars(CWnd* parent) {
    ToolBar bar;
    CMFCPopupMenuBar menu;
    CHECK(bar.Create(parent) && menu.Create(parent));
    Mark();
    OnFillBarBackground(&dc, &bar, CRect(2, 2, 60, 50), CRect(5, 5, 55, 45));
    CHECK(dc.Filled(CRect(5, 5, 55, 45), kBar));
    dc.Clear();
    OnFillBarBackground(&dc, &bar, CRect(2, 2, 60, 50), CRect(0, 0, 0, 0));
    CHECK(dc.Filled(CRect(2, 2, 60, 50), kBar));
    dc.Clear();

    // The side bar is painted beyond the clip rectangle.
    const int gutter = menu.GetGutterWidth();
    CHECK(gutter > 10 && gutter < 50);
    OnFillBarBackground(&dc, &menu, CRect(0, 0, 80, 60), CRect(0, 20, 80, 40));
    CHECK(dc.Of(kBar) == CRect(0, 1, gutter, 59) && dc.Of(kLight) == CRect(gutter, 20, 80, 40));
    dc.Clear();
    menu.m_bDisableSideBarInXPMode = TRUE;
    OnFillBarBackground(&dc, &menu, CRect(0, 0, 80, 60), CRect(0, 0, 0, 0));
    CHECK(dc.Filled(CRect(0, 0, 80, 60), kLight));
    dc.Clear();

    OnDrawSeparator(&dc, &bar, kRect, TRUE);
    CHECK(dc.Filled(CRect(25, 10, 26, 29), kSeparator));
    dc.Clear();
    OnDrawSeparator(&dc, &bar, kRect, FALSE);
    CHECK(dc.Filled(CRect(10, 20, 40, 21), kSeparator));
    dc.Clear();

    const struct { DWORD style; CRect rest, ink; } borders[] = {
        {0, {10, 10, 40, 30}, {0, 0, 0, 0}},
        {CBRS_BORDER_LEFT, {11, 10, 40, 30}, {0, 0, 1, 19}},
        {CBRS_BORDER_TOP, {10, 11, 40, 30}, {0, 0, 29, 1}},
        {CBRS_BORDER_RIGHT, {10, 10, 39, 30}, {39, 0, 40, 20}},
        {CBRS_BORDER_BOTTOM, {10, 10, 40, 29}, {0, 29, 29, 30}},
        {CBRS_BORDER_ANY, {11, 11, 39, 29}, {0, 0, 40, 30}},
    };
    for (const auto& border : borders) {
        bar.SetPaneStyle(CBRS_ALIGN_TOP | border.style);
        CRect rect = kRect;
        OnDrawPaneBorder(&dc, &bar, rect);
        CHECK(rect == border.rest && dc.Ink() == border.ink);
        CHECK(border.style == 0 || dc.Of(kFace) == border.ink);
        dc.Clear();
    }
    OnHighlightRarelyUsedMenuItems(&dc, CRect(5, 10, 75, 20));
    const int image = CMFCToolBar::GetMenuImageSize().cx;
    CHECK(dc.Filled(CRect(4, 10, 4 + image + 8, 20), kRare));
    dc.Clear();
}

void Manager::Menus(CWnd* parent) {
    ToolBar bar;
    CHECK(bar.Create(parent));
    Popup& menu = *new Popup;  // lives until the process ends
    CHECK(menu.CreateEx(0, L"STATIC", L"", WS_POPUP, CRect(100, 100, 300, 260), parent, 0));
    Mark();
    CPoint menuOrigin(0, 0), barOrigin(0, 0);
    menu.ClientToScreen(&menuOrigin);
    bar.ClientToScreen(&barOrigin);
    const CRect rect(0, 0, 60, 50);
    MenuButton button;
    const auto draw = [&](const CRect& place, CMFCPopupMenu::DROP_DIRECTION direction) {
        CRect position = place;  // relative to the menu
        position.OffsetRect(menuOrigin - barOrigin);
        button.Place(&bar, position);
        menu.Open(&button, direction);
        dc.Clear();
        OnDrawMenuBorder(&dc, &menu, rect);
    };
    menu.Open(nullptr, CMFCPopupMenu::DROP_DIRECTION_NONE);
    OnDrawMenuBorder(&dc, &menu, rect);
    CHECK(dc.Framed(rect, kMenuBorder) && dc.Of(kBar) == CRect(1, 1, 2, 48) && dc.At(58, 20) == kMenuLight);

    draw(CRect(10, -20, 30, 0), CMFCPopupMenu::DROP_DIRECTION_BOTTOM);
    CHECK(dc.At(10, 0) == kMenuBorder && dc.At(11, 0) == kBar && dc.At(28, 0) == kBar && dc.At(29, 0) == kMenuBorder);
    draw(CRect(10, -20, 30, 0), CMFCPopupMenu::DROP_DIRECTION_TOP);
    CHECK(dc.Framed(rect, kMenuBorder));
    draw(CRect(10, -20, 30, -1), CMFCPopupMenu::DROP_DIRECTION_BOTTOM);
    CHECK(dc.Framed(rect, kMenuBorder));
    draw(CRect(-1, -20, 61, 0), CMFCPopupMenu::DROP_DIRECTION_BOTTOM);
    CHECK(dc.At(0, 0) == kBar && dc.At(59, 0) == kBar);
    draw(CRect(-5, -20, 60, 0), CMFCPopupMenu::DROP_DIRECTION_BOTTOM);
    CHECK(dc.Framed(rect, kMenuBorder));
    draw(CRect(10, 50, 30, 70), CMFCPopupMenu::DROP_DIRECTION_TOP);
    CHECK(dc.At(10, 49) == kMenuBorder && dc.At(11, 49) == kBar && dc.At(28, 49) == kBar);
    draw(CRect(-20, 10, 0, 30), CMFCPopupMenu::DROP_DIRECTION_RIGHT);
    CHECK(dc.At(0, 10) == kMenuBorder && dc.At(0, 11) == kBar && dc.At(0, 28) == kBar && dc.At(0, 29) == kMenuBorder);
    draw(CRect(60, 10, 80, 30), CMFCPopupMenu::DROP_DIRECTION_LEFT);
    CHECK(dc.At(59, 11) == kBar && dc.At(59, 28) == kBar && dc.At(59, 29) == kMenuBorder);
    m_bConnectMenuToParent = FALSE;
    draw(CRect(60, 10, 80, 30), CMFCPopupMenu::DROP_DIRECTION_LEFT);
    CHECK(dc.Framed(rect, kMenuBorder));
    m_bConnectMenuToParent = TRUE;
    menu.Open(nullptr, CMFCPopupMenu::DROP_DIRECTION_NONE);
    dc.Clear();

    // Items
    COLORREF text = 0;
    m_clrHighlight = RGB(128, 200, 200);
    OnHighlightMenuItem(&dc, &button, kRect, text);
    CHECK(dc.Framed(CRect(11, 10, 39, 30), kItem) && dc.At(20, 20) == kHot && text == RGB(255, 255, 255));
    m_clrHighlight = RGB(129, 129, 129);
    CHECK(GetHighlightedMenuItemTextColor(&button) == RGB(0, 0, 0));
    dc.Clear();
    button.m_nStyle = TBBS_DISABLED;
    OnHighlightMenuItem(&dc, &button, kRect, text);
    CHECK(dc.At(20, 20) == kLight && text == kGray);
    dc.Clear();
    OnHighlightQuickCustomizeMenuButton(&dc, &button, kRect);
    CHECK(dc.Framed(kRect, kMenuBorder) && dc.At(20, 20) == kBar);
    dc.Clear();
    CHECK(OnDrawMenuLabel(&dc, kRect) == kText);
    CHECK(dc.At(39, 27) == kBar && dc.At(38, 28) == kShadow && dc.At(39, 28) == kHilite && dc.At(10, 29) == kHilite);
    dc.Clear();
    CHECK(OnFillCommandsListBackground(&dc, CRect(5, 10, 75, 20), FALSE) == kText);
    const int side = CMFCToolBar::GetMenuImageSize().cx + 10;
    CHECK(dc.Of(kBar) == CRect(5, 10, side, 20) && dc.Of(kLight) == CRect(side, 10, 75, 20));
    dc.Clear();
    CHECK(OnFillCommandsListBackground(&dc, CRect(5, 10, 75, 20), TRUE) == RGB(0, 0, 0));
    CHECK(dc.Framed(CRect(0, 10, 75, 20), kItem));
    dc.Clear();
}

void Manager::Grippers() {
    Mark();
    OnDrawBarGripper(&dc, kRect, TRUE, nullptr);
    CHECK(dc.Filled(CRect(24, 15, 27, 25), kGripH));
    dc.Clear();
    OnDrawBarGripper(&dc, kRect, FALSE, nullptr);
    CHECK(dc.Filled(CRect(15, 19, 35, 22), kGripV));
    dc.Clear();
    OnDrawTearOffCaption(&dc, CRect(5, 5, 85, 15), FALSE);
    CHECK(dc.Of(kGripH) == CRect(29, 7, 61, 13) && dc.Framed(CRect(5, 5, 85, 15), kLight) && lastFill == CRect(6, 6, 84, 14));
    dc.Clear();
    OnDrawTearOffCaption(&dc, CRect(5, 5, 85, 15), TRUE);
    CHECK(dc.Of(kGripH) == CRect(29, 8, 61, 12) && dc.Framed(CRect(6, 6, 84, 14), kDark) && dc.At(10, 8) == kHot);
    dc.Clear();
    OnDrawMenuResizeBar(&dc, CRect(5, 5, 65, 15), CMFCPopupMenu::MENU_RESIZE_TOP);
    CHECK(dc.Of(kGripH) == CRect(33, 8, 37, 12) && dc.At(5, 5) == kLight && dc.At(6, 6) == kBar);
    dc.Clear();
    OnDrawMenuResizeBar(&dc, CRect(5, 5, 65, 15), CMFCPopupMenu::MENU_RESIZE_TOP_RIGHT);
    CHECK(dc.Of(kGripH) == CRect(58, 8, 62, 12));
    dc.Clear();

    // The pattern brushes are made on demand and take the colours of the bar.
    m_brGripperHorz.DeleteObject();
    grippers = 0;
    OnDrawBarGripper(&dc, kRect, TRUE, nullptr);
    OnDrawBarGripper(&dc, CRect(40, 10, 70, 30), TRUE, nullptr);
    CHECK(grippers == 1 && m_brGripperVert.m_hObject);
    CHECK(dc.At(24, 16) != dc.At(24, 15) && dc.At(24, 16) == dc.At(26, 16) && dc.At(24, 17) == dc.At(24, 15));
    CHECK(dc.At(24, 15) == kGripper || dc.At(24, 15) == kBarColor);
    dc.Clear();
}

void Manager::Windows(CWnd* parent) {
    ToolBar bar;
    CHECK(bar.Create(parent));
    Mark();
    CHECK(OnDrawPaneCaption(&dc, nullptr, FALSE, kRect, kRect) == kText);
    for (int y = 8; y < 32; ++y) { for (int x = 8; x < 42; x += (x < 13 || x > 36) ? 1 : 6) std::printf(" %06lx", dc.At(x, y)); std::puts(""); }
    std::printf("DIAG shadow %06lx face %06lx\n", kShadow, kFaceBrush);
    CHECK(dc.Framed(kRect, kShadow) && dc.At(20, 20) == kFaceBrush);
    dc.Clear();
    CHECK(OnDrawPaneCaption(&dc, nullptr, TRUE, kRect, kRect) == kCaptionText);
    CHECK(dc.Of(kActiveBrush) == kRect && dc.Ink() == CRect(9, 9, 41, 31));
    dc.Clear();
    {
        FloatingFrame frame;
        CHECK(OnFillMiniFrameCaption(&dc, kRect, &frame, TRUE) == kCaptionText && dc.Filled(kRect, kActiveBrush));
        CHECK(OnFillMiniFrameCaption(&dc, kRect, &frame, FALSE) == kCaptionText && dc.Filled(kRect, kInactiveBrush));
        frame.pane = &bar;
        CHECK(OnFillMiniFrameCaption(&dc, kRect, &frame, TRUE) == kCaptionText && dc.Filled(kRect, kFloat));
        frame.pane = nullptr;
        dc.Clear();
    }
    OnDrawFloatingToolbarBorder(&dc, &bar, CRect(5, 5, 65, 45), CRect(4, 4, 4, 4));
    CHECK(dc.At(5, 5) == kFloat && dc.At(7, 7) == kFloat && dc.At(8, 7) == kFaceBrush && dc.At(7, 8) == kFaceBrush);
    CHECK(dc.At(62, 42) == kFloat && dc.At(61, 42) == kFaceBrush && dc.At(30, 25) == kEmpty && dc.Ink() == CRect(5, 5, 65, 45));
    dc.Clear();

    OnDrawPopupWindowBorder(&dc, kRect);
    CHECK(dc.Framed(kRect, kMenuBorder) && dc.Framed(kInner, kMenuLight));
    dc.Clear();
    m_clrHighlight = RGB(1, 2, 3), m_clrHighlightDn = RGB(3, 2, 1);
    AlertButton button;
    button.Set(FALSE, FALSE, FALSE);
    OnDrawPopupWindowButtonBorder(&dc, kRect, &button);
    CHECK(dc.Ink().IsRectEmpty());
    button.Set(FALSE, TRUE, FALSE);
    OnErasePopupWindowButton(&dc, kRect, &button);
    CHECK(dc.Filled(kRect, m_clrHighlight));
    button.Set(TRUE, TRUE, FALSE);
    OnErasePopupWindowButton(&dc, kRect, &button);
    CHECK(dc.Filled(kRect, m_clrHighlightDn));
    button.Set(FALSE, FALSE, TRUE);
    OnDrawPopupWindowButtonBorder(&dc, kRect, &button);
    CHECK(dc.Framed(kRect, kItem));
    dc.Clear();

    MessageBar message;
    CHECK(OnFillCaptionBarButton(&dc, &message, kRect, FALSE, FALSE, FALSE, FALSE, FALSE) == kText && dc.Filled(kRect, kLight));
    dc.Clear();
    CHECK(OnFillCaptionBarButton(&dc, &message, kRect, FALSE, TRUE, TRUE, FALSE, FALSE) == CLR_INVALID && dc.Ink().IsRectEmpty());
    CHECK(OnFillCaptionBarButton(&dc, &message, kRect, FALSE, TRUE, FALSE, FALSE, TRUE) == RGB(255, 255, 255));
    CHECK(dc.Filled(kRect, kHot));
    OnDrawCaptionBarButtonBorder(&dc, &message, kRect, TRUE, TRUE, FALSE, FALSE, TRUE);
    CHECK(dc.Framed(kRect, kPressed));
    OnDrawCaptionBarButtonBorder(&dc, &message, kRect, FALSE, FALSE, FALSE, FALSE, FALSE);
    CHECK(dc.Framed(kRect, kDark));
    dc.Clear();
}

void Manager::Tabs(CWnd* parent) {
    CMFCTabCtrl round, flat;
    CHECK(round.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 80, 50), parent, 9));
    CHECK(flat.Create(CMFCTabCtrl::STYLE_FLAT, CRect(0, 0, 80, 50), parent, 10));
    Mark();
    OnEraseTabsArea(&dc, kRect, &round);
    CHECK(dc.Filled(kRect, kTabs));
    OnEraseTabsArea(&dc, kRect, &flat);
    CHECK(dc.Filled(kRect, kFaceBrush));
    TabButton button;
    button.Set(TRUE, TRUE);
    OnEraseTabsButton(&dc, kRect, &button, &round);
    CHECK(dc.Filled(kRect, kTabs));
    OnEraseTabsButton(&dc, kRect, &button, &flat);
    CHECK(dc.Filled(kRect, kDown));
    CRect rect = kRect;
    OnDrawTabsButtonBorder(&dc, rect, &button, 0, &flat);
    CHECK(dc.Framed(kRect, kDark));
    OnDrawTabsButtonBorder(&dc, rect, &button, 0, &round);
    CHECK(dc.At(10, 10) == kDark && dc.At(39, 29) == kGripper);
    dc.Clear();
    CBrush brush(RGB(9, 9, 9));
    OnFillTab(&dc, kRect, &brush, 0, FALSE, &round);
    CHECK(dc.Ink().IsRectEmpty());
    OnFillTab(&dc, kRect, &brush, 0, TRUE, &round);
    CHECK(dc.Filled(kRect, RGB(9, 9, 9)));
    dc.Clear();
}

void Manager::Small() {
    Mark();
    OnDrawComboBorder(&dc, kRect, FALSE, FALSE, FALSE, nullptr);
    OnDrawEditBorder(&dc, kRect, FALSE, FALSE, nullptr);
    OnDrawTasksGroupAreaBorder(&dc, kRect);
    OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 0, SBPS_NOBORDERS);
    CHECK(dc.Ink().IsRectEmpty());
    OnDrawComboBorder(&dc, kRect, FALSE, TRUE, FALSE, nullptr);
    CHECK(dc.Framed(kInner, kItem));
    dc.Clear();
    OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 0, 0);
    CHECK(dc.Framed(kRect, kPaneBorder));
    dc.Clear();
    OnDrawComboDropButton(&dc, kRect, FALSE, FALSE, FALSE, nullptr);
    CHECK(dc.Framed(kRect, kBarWindow) && dc.At(12, 12) == kFaceBrush);
    dc.Clear();
    OnDrawComboDropButton(&dc, kRect, FALSE, TRUE, FALSE, nullptr);
    CHECK(dc.Of(kItemPen) == CRect(10, 10, 11, 30) && dc.At(12, 12) == kDown);
    dc.Clear();

    // The halves of a spin button: up over down, or right and left.
    OnDrawSpinButtons(&dc, kRect, AFX_SPIN_PRESSEDUP | AFX_SPIN_HIGHLIGHTEDDOWN, FALSE, nullptr);
    CHECK(dc.Of(kDown) == CRect(10, 10, 40, 20) && dc.Framed(CRect(10, 21, 40, 30), kItem) && dc.At(12, 22) == kHot);
    dc.Clear();
    OnDrawSpinButtons(&dc, CRect(5, 5, 30, 30), AFX_SPIN_PRESSEDUP | AFX_SPIN_HIGHLIGHTEDDOWN, TRUE, nullptr);
    CHECK(dc.Of(kDown) == CRect(18, 5, 30, 30) && dc.Framed(CRect(5, 5, 18, 30), kItem));
    dc.Clear();
    OnDrawSpinButtons(&dc, kRect, AFX_SPIN_PRESSEDUP | AFX_SPIN_PRESSEDDOWN, FALSE, nullptr);
    CHECK(dc.Of(kDown).IsRectEmpty() && dc.At(10, 10) == kHilite && dc.At(39, 29) == kHilite);
    dc.Clear();

    CMFCCaptionButton button(HTCLOSE);
    button.Move(CPoint(12, 14));
    const CRect place = button.GetRect();
    button.m_bPushed = TRUE;
    OnDrawCaptionButton(&dc, &button, TRUE, TRUE, FALSE, TRUE);
    CHECK(dc.Of(kDark).IsRectEmpty() && dc.Of(kHot).IsRectEmpty());
    dc.Clear();
    OnDrawCaptionButton(&dc, &button, TRUE, TRUE, FALSE, FALSE);
    CHECK(dc.Framed(place, kDark) && dc.At(13, 15) == kHot);
    button.m_bFocused = TRUE;
    OnDrawCaptionButton(&dc, &button, TRUE, TRUE, FALSE, FALSE);
    CHECK(dc.At(13, 15) == kDown);
    dc.Clear();

    const COLORREF color = RGB(9, 9, 9);
    OnDrawRibbonColorPaletteBox(&dc, nullptr, nullptr, color, kRect, TRUE, FALSE, FALSE, FALSE, FALSE);
    CHECK(dc.Of(color) == CRect(11, 11, 39, 30) && dc.At(25, 10) == RGB(197, 197, 197));
    dc.Clear();
    OnDrawRibbonColorPaletteBox(&dc, nullptr, nullptr, color, kRect, TRUE, TRUE, TRUE, TRUE, FALSE);
    CHECK(dc.Framed(kRect, kPressed) && dc.Of(color) == CRect(12, 12, 38, 28) && dc.At(11, 11) == kHot);
    dc.Clear();
    COLORREF line = 0, fill = 0;
    GetRibbonSliderColors(nullptr, TRUE, TRUE, FALSE, line, fill);
    CHECK(line == kItem && fill == m_clrHighlightDn);
    GetRibbonSliderColors(nullptr, FALSE, TRUE, TRUE, line, fill);
    CHECK(line == kShadow && fill == kFace);

    fills = 0;
    CHECK(OnDrawPropertySheetListItem(&dc, nullptr, kRect, TRUE, TRUE) == kButtonText);
    CHECK(fills == 1 && dc.Framed(kRect, kItem) && dc.At(20, 20) == kDown);
    dc.Clear();
}

struct App : CWinAppEx {
    using CWinApp::SetRegistryKey;
};
struct Frame : CFrameWndEx {};
App app;
} // namespace officexp_look

int main() {
    using namespace officexp_look;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC Office XP tests");
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Frame", WS_POPUP, CRect(0, 0, 500, 400)));
    Manager manager;
    manager.Palette();
    manager.Buttons(frame);
    manager.Bars(frame);
    manager.Menus(frame);
    manager.Grippers();
    manager.Windows(frame);
    manager.Tabs(frame);
    manager.Small();
    std::puts("Office XP look tests passed");
    std::fflush(nullptr);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
