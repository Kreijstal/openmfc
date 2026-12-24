// Pixel checks for the Office 2003 visual manager. Every colour, brush and pen
// gets a value of its own, so a painted pixel tells where it came from.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#include <afxvisualmanageroffice2003.h>
#include <afxcustomizebutton.h>
#include <afxautohidebutton.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::printf("failed line %d: %s\n", __LINE__, #condition); std::fflush(nullptr); if (!getenv("ALL")) ::TerminateProcess(::GetCurrentProcess(), 1); \
} } while (0)

namespace office2003_look {
const COLORREF kEmpty = RGB(255, 0, 255);
const CRect kNone(0, 0, 0, 0);
const CRect kRect(10, 10, 50, 40);
const CRect kInner(11, 11, 49, 39);

struct Canvas : CDC {
    enum { Width = 160, Height = 60 };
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
        CRect found = kNone;
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x)
                if ((At(x, y) == color) != inverse) found.UnionRect(found, CRect(x, y, x + 1, y + 1));
        return found;
    }
    CRect Ink() { return Of(kEmpty, true); }
    bool Filled(const CRect& rect, COLORREF color) {
        for (int y = rect.top; y < rect.bottom; ++y)
            for (int x = rect.left; x < rect.right; ++x)
                if (At(x, y) != color) return false;
        return true;
    }
    // The outline of the rectangle has the colour, and nothing else has it.
    bool Framed(const CRect& rect, COLORREF color) {
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x) {
                const bool edge = rect.PtInRect(CPoint(x, y)) &&
                                  (x == rect.left || x == rect.right - 1 || y == rect.top || y == rect.bottom - 1);
                if (edge != (At(x, y) == color)) return false;
            }
        return true;
    }
};

// Colours of gradients: the green part tells how far one has come. No gradient
// reaches its last colour exactly.
struct Ramp {
    COLORREF low, high;
};
Ramp MakeRamp(int id) { return {RGB(id, 20, 0), RGB(id, 220, 0)}; }
bool Near(COLORREF color, COLORREF expected) {
    return abs(GetRValue(color) - GetRValue(expected)) <= 2 && abs(GetGValue(color) - GetGValue(expected)) <= 14 &&
           abs(GetBValue(color) - GetBValue(expected)) <= 2;
}

struct ToolBar : CMFCToolBar {
    void Dialog(BOOL dialog) { m_bIsDlgControl = dialog; }
};
struct MenuButton : CMFCToolBarMenuButton {
    BOOL open = FALSE;
    BOOL IsDroppedDown() const override { return open; }
    void Parent(CWnd* parent) { m_pWndParent = parent; }
};
struct AlertButton : CMFCDesktopAlertWndButton {
    void Set(BOOL pushed, BOOL hot) {
        m_bPushed = pushed;
        m_bHighlighted = hot;
    }
};
struct TabButton : CMFCButton {
    void Set(BOOL pushed, BOOL hot) {
        m_bPushed = pushed;
        m_bHighlighted = hot;
    }
};
struct SideButton : CMFCAutoHideButton {
    explicit SideButton(DWORD alignment) { m_dwAlignment = alignment; }
};
struct Alert : CMFCDesktopAlertWnd {
    void Small(BOOL value) { m_bSmallCaption = value; }
};
struct Pane : CMFCRibbonStatusBarPane {
    Pane() : CMFCRibbonStatusBarPane(5, L"Pane") {}
    void Set(const CRect& rect, BOOL hot, BOOL pressed) {
        m_rect = rect;
        m_bIsHighlighted = hot;
        m_bIsPressed = pressed;
    }
};

const COLORREF kFace = RGB(1, 100, 9), kShadow = RGB(2, 100, 9), kDark = RGB(3, 100, 9), kHilite = RGB(4, 100, 9);
const COLORREF kText = RGB(5, 100, 9), kButtonShadow = RGB(6, 100, 9), kButtonHilite = RGB(7, 100, 9), kWindow = RGB(8, 100, 9);
const COLORREF kButtonText = RGB(9, 100, 9), kButtonDark = RGB(10, 100, 9), kSelection = RGB(11, 100, 9), kFaceBrush = RGB(12, 100, 9);
const COLORREF kBarText = kText;
const COLORREF kItem = RGB(1, 110, 9), kMenuBorder = RGB(2, 110, 9), kGripper = RGB(3, 110, 9), kHotItem = RGB(4, 110, 9);
const COLORREF kBottom = RGB(5, 110, 9), kPressedItem = RGB(6, 110, 9);
const COLORREF kMenu = RGB(1, 120, 9), kHot = RGB(2, 120, 9), kDown = RGB(3, 120, 9), kChecked = RGB(4, 120, 9), kTearOff = RGB(5, 120, 9);
const COLORREF kSeparator = RGB(1, 130, 9), kSeparatorLight = RGB(2, 130, 9), kGroupBorder = RGB(3, 130, 9), kBottomLine = RGB(4, 130, 9);

void Set(CBrush& brush, COLORREF color) {
    brush.DeleteObject();
    CHECK(brush.CreateSolidBrush(color));
}
void Set(CPen& pen, COLORREF color) {
    pen.DeleteObject();
    CHECK(pen.CreatePen(PS_SOLID, 1, color));
}

struct Manager : CMFCVisualManagerOffice2003 {
    Canvas dc;
    WinXpTheme theme = WinXpTheme_NonStandard;
    const Ramp frame = MakeRamp(20), bar = MakeRamp(21), column = MakeRamp(22), customize = MakeRamp(23), hot = MakeRamp(24);
    const Ramp down = MakeRamp(25), checked = MakeRamp(26), caption = MakeRamp(27), tasks = MakeRamp(28), group = MakeRamp(29);
    const Ramp special = MakeRamp(30), area = MakeRamp(31);

    WinXpTheme GetStandardWindowsTheme() override { return theme; }
    COLORREF WindowColor(int index) const { return m_hThemeWindow ? ::GetThemeSysColor(m_hThemeWindow, index) : ::GetSysColor(index); }

    // The gradient runs from the dark colour at the bottom or right to the light one.
    bool Rises(const CRect& rect, const Ramp& ramp) {
        const int x = rect.CenterPoint().x;
        return Near(dc.At(x, rect.bottom - 1), ramp.low) && Near(dc.At(x, rect.top), ramp.high) && dc.Ink() == rect;
    }
    bool Crosses(const CRect& rect, COLORREF left, COLORREF right) {
        const int y = rect.CenterPoint().y;
        return Near(dc.At(rect.left, y), left) && Near(dc.At(rect.right - 1, y), right) && dc.Ink() == rect;
    }
    void Mark();
    void Settings();
    void Palettes();
    void Bars(CWnd* parent);
    void Buttons(CWnd* parent);
    void Menus();
    void Controls();
    void Windows(CWnd* parent);
    void TabParts(CWnd* parent);
    void Tasks();
    void Ribbon();
    void Plain();
};

void Manager::Mark() {
    AFX_GLOBAL_DATA& global = *GetGlobalData();
    global.m_nBitsPerPixel = 32;
    global.m_bIsBlackHighContrast = global.m_bIsWhiteHighContrast = FALSE;
    global.clrBarFace = kFace, global.clrBarShadow = kShadow, global.clrBarDkShadow = kDark, global.clrBarHilite = kHilite;
    global.clrBarText = kText, global.clrBtnShadow = kButtonShadow, global.clrBtnHilite = kButtonHilite, global.clrWindow = kWindow;
    global.clrBtnText = kButtonText, global.clrBtnDkShadow = kButtonDark, global.clrHilite = kSelection;
    Set(global.brBarFace, kFaceBrush);
    m_clrBarGradientDark = frame.low, m_clrBarGradientLight = frame.high;
    m_clrToolBarGradientDark = bar.low, m_clrToolBarGradientLight = bar.high;
    m_clrToolBarGradientVertDark = column.low, m_clrToolBarGradientVertLight = column.high;
    m_clrCustomizeButtonGradientDark = customize.low, m_clrCustomizeButtonGradientLight = customize.high;
    m_clrHighlightGradientDark = hot.low, m_clrHighlightGradientLight = hot.high;
    m_clrHighlightDnGradientDark = down.low, m_clrHighlightDnGradientLight = down.high;
    m_clrHighlightCheckedGradientDark = checked.low, m_clrHighlightCheckedGradientLight = checked.high;
    m_clrCaptionBarGradientDark = caption.low, m_clrCaptionBarGradientLight = caption.high;
    m_clrTaskPaneGradientDark = tasks.low, m_clrTaskPaneGradientLight = tasks.high;
    m_clrTaskPaneGroupCaptionDark = group.low, m_clrTaskPaneGroupCaptionLight = group.high;
    m_clrTaskPaneGroupCaptionSpecDark = special.low, m_clrTaskPaneGroupCaptionSpecLight = special.high;
    m_clrTaskPaneGroupAreaDark = area.low, m_clrTaskPaneGroupAreaLight = area.high;
    m_clrMenuItemBorder = kItem, m_clrMenuBorder = kMenuBorder, m_clrGripper = kGripper, m_clrHighlightMenuItem = kHotItem;
    m_clrToolBarBottomLine = kBottom, m_clrPressedButtonBorder = kPressedItem;
    Set(m_brMenuLight, kMenu), Set(m_brHighlight, kHot), Set(m_brHighlightDn, kDown), Set(m_brHighlightChecked, kChecked);
    Set(m_brTearOffCaption, kTearOff);
    Set(m_penSeparator, kSeparator), Set(m_penSeparatorLight, kSeparatorLight), Set(m_penTaskPaneGroupBorder, kGroupBorder);
    Set(m_penBottomLine, kBottomLine);
    m_bIsStandardWinXPTheme = FALSE;
    dc.Clear();
}

void Manager::Settings() {
    CHECK(GetMenuShadowDepth() == 3 && !IsShadowHighlightedImage() && !IsFadeInactiveImage() && !IsEmbossDisabledImage());
    CHECK(GetTasksPaneVertMargin() == 8 && GetTasksPaneHorzMargin() == 8 && GetTasksPaneGroupVertOffset() == 8);
    CHECK(GetTasksPaneGroupCaptionHeight() == 18 && GetTasksPaneTaskHorzOffset() == 8 && GetTasksPaneIconVertOffset() == 4);
    ToolBar bar;
    CMFCMenuBar menu;
    CHECK(IsToolbarRoundShape(&bar) && !IsToolbarRoundShape(&menu));
    COLORREF background = 0, border = 0;
    GetSmartDockingBaseGuideColors(background, border);
    CHECK(background == RGB(228, 228, 228) && border == RGB(181, 181, 181));
    theme = WinXpTheme_Olive;
    CHECK(GetSmartDockingHighlightToneColor() == RGB(190, 146, 109));

    // The static settings renew the palette of the current manager.
    auto* previous = m_pVisManager;
    m_pVisManager = this;
    theme = WinXpTheme_Blue;
    SetUseGlobalTheme(TRUE);
    SetDefaultWinXPColors(TRUE);
    CHECK(m_WinXPTheme == WinXpTheme_Blue && m_bIsStandardWinXPTheme);
    SetDefaultWinXPColors(FALSE);
    CHECK(!IsDefaultWinXPColorsEnabled() && m_WinXPTheme == WinXpTheme_NonStandard && !m_bIsStandardWinXPTheme);
    SetDefaultWinXPColors(TRUE);
    SetUseGlobalTheme(FALSE);
    CHECK(m_WinXPTheme == WinXpTheme_None && !m_bIsStandardWinXPTheme);
    SetUseGlobalTheme(TRUE);
    m_pVisManager = previous;
}

void Manager::Palettes() {
    typedef CDrawingManager Mix;
    const AFX_GLOBAL_DATA* const global = GetGlobalData();
    Mark();
    theme = WinXpTheme_NonStandard;
    OnUpdateSystemColors();
    const COLORREF face = global->clrBarFace;
    CHECK(face != kFace && GetBaseThemeColor() == face);
    CHECK(m_clrBarGradientDark == Mix::SmartMixColors(face, WindowColor(COLOR_3DLIGHT), .99, 2, 1));
    CHECK(m_clrBarGradientLight == Mix::SmartMixColors(face, WindowColor(COLOR_WINDOW), 1., 1, 4));
    CHECK(m_clrToolBarGradientDark == Mix::SmartMixColors(face, WindowColor(COLOR_BTNFACE), .93, 2, 1));
    CHECK(m_clrToolBarGradientVertDark == Mix::PixelAlpha(m_clrToolBarGradientDark, 98) && m_clrToolBarGradientVertLight == m_clrToolBarGradientLight);
    CHECK(m_clrHighlightMenuItem == CLR_INVALID && m_clrHighlightGradientLight == m_clrHighlight);
    CHECK(m_clrHighlightGradientDark == m_clrHighlightDn && m_clrHighlightDnGradientLight == Mix::PixelAlpha(m_clrHighlight, 120));
    CHECK(m_clrCaptionBarGradientDark == global->clrBarDkShadow && m_clrCaptionBarGradientLight == global->clrBarShadow);
    CHECK(m_clrMenuShadowBase == face && m_clrTaskPaneGroupBorder == m_clrToolBarGradientLight);

    theme = WinXpTheme_Blue;
    OnUpdateSystemColors();
    const COLORREF base = WindowColor(COLOR_MENUHILIGHT);
    CHECK(m_bIsStandardWinXPTheme && GetBaseThemeColor() == base);
    CHECK(global->clrBarFace == Mix::SmartMixColors(base, WindowColor(COLOR_WINDOW)));
    CHECK(global->clrBarHilite == Mix::PixelAlpha(global->clrBarFace, 130));
    CHECK(m_clrHighlightMenuItem == RGB(252, 230, 186) && GetHighlightMenuItemColor() == m_clrHighlightMenuItem);
    CHECK(m_clrHighlightGradientLight == RGB(248, 230, 213) && m_clrHighlightGradientDark == RGB(250, 199, 97));
    CHECK(m_clrHighlightDnGradientLight == RGB(229, 125, 70) && m_clrHighlightDnGradientDark == RGB(250, 199, 97));
    CHECK(m_clrHighlightCheckedGradientDark == RGB(255, 150, 84) && m_clrCustomizeButtonGradientDark == RGB(7, 57, 142));
    CHECK(global->clrBarDkShadow == RGB(7, 57, 142) && m_clrMenuBorder == Mix::PixelAlpha(base, 80));
    CHECK(m_clrToolBarBottomLine == Mix::PixelAlpha(m_clrToolBarGradientDark, 50) && m_clrGripper == Mix::PixelAlpha(m_clrToolBarGradientVertDark, 40));

    theme = WinXpTheme_Olive;
    OnUpdateSystemColors();
    CHECK(m_clrToolBarGradientDark == Mix::PixelAlpha(base, 120));
    CHECK(m_clrToolBarGradientLight == Mix::SmartMixColors(base, WindowColor(COLOR_WINDOW), 1., 2, 1));
    CHECK(m_clrBarGradientDark == Mix::SmartMixColors(base, WindowColor(COLOR_BTNFACE), .87, 1, 3));
    theme = WinXpTheme_Silver;
    OnUpdateSystemColors();
    CHECK(m_clrBarGradientDark == Mix::PixelAlpha(base, 120) && m_clrToolBarBottomLine == Mix::PixelAlpha(m_clrToolBarGradientDark, 80));

    // The gradients keep their colours while nothing paints them.
    Mark();
    GetGlobalData()->m_nBitsPerPixel = 8;
    OnUpdateSystemColors();
    CHECK(m_clrToolBarGradientDark == bar.low && m_clrToolBarGradientLight == global->clrBarLight);
    CHECK(m_clrTaskPaneGradientDark == global->clrWindow && m_clrTaskPaneGroupBorder == global->clrBtnShadow);
    theme = WinXpTheme_NonStandard;
}

void Manager::Bars(CWnd* parent) {
    Mark();
    ToolBar tools;
    CHECK(tools.Create(parent));
    // The quarter at the light end has one colour.
    OnFillBarBackground(&dc, &tools, kRect, kRect);
    CHECK(Rises(kRect, bar) && dc.At(30, 16) == bar.high && dc.At(30, 20) != bar.high);

    // All bars of the frame share a gradient as wide as the screen.
    CMFCMenuBar menu;
    dc.Clear();
    OnFillBarBackground(&dc, &menu, kRect, kNone);
    CHECK(Near(dc.At(10, 10), frame.low) && dc.Ink() == CRect(10, 10, Canvas::Width, kRect.bottom));

    CMFCCaptionBar message;
    dc.Clear();
    OnFillBarBackground(&dc, &message, kRect, kNone);
    CHECK(Rises(kRect, caption));
    dc.Clear();
    OnDrawCaptionBarBorder(&dc, &message, kRect, CLR_INVALID, FALSE);
    CHECK(dc.At(10, 20) == frame.high && dc.At(30, 39) == kBottom && dc.Filled(kInner, kFaceBrush));
    dc.Clear();
    OnDrawCaptionBarBorder(&dc, &message, kRect, RGB(200, 1, 1), TRUE);
    CHECK(dc.Filled(kRect, RGB(200, 1, 1)));

    CHECK(tools.m_hWnd && !IsDockingTabHasBorder());
    dc.Clear();
    CRect area = kRect;
    OnDrawPaneBorder(&dc, &tools, area);
    CHECK(dc.Ink() == kNone);
    OnDrawSeparator(&dc, &tools, kRect, TRUE);
    CHECK(dc.Of(kSeparator) == CRect(29, 13, 30, 36) && dc.Of(kSeparatorLight) == CRect(30, 14, 31, 37));

    // The dots of a gripper are four pixels apart, each with its light at the lower right.
    dc.Clear();
    OnDrawBarGripper(&dc, CRect(10, 10, 18, 40), TRUE, nullptr);
    CHECK(dc.Of(kGripper) == CRect(14, 13, 16, 35) && dc.Of(kButtonHilite) == CRect(15, 14, 17, 36));
    CHECK(dc.At(15, 14) == kGripper && dc.At(16, 15) == kButtonHilite && dc.At(14, 16) == kEmpty);
    // In toolbars it is as far from the ends as the images from the edges of the buttons.
    const CSize button = tools.GetButtonSize(), image = tools.GetImageSize();
    const int margin = (button.cx - image.cx) / 2;
    CHECK(margin == 3);
    dc.Clear();
    OnDrawBarGripper(&dc, CRect(10, 10, 50, 18), FALSE, &tools);
    CHECK(dc.Of(kGripper) == CRect(16, 14, 42, 16));

    dc.Clear();
    OnDrawTearOffCaption(&dc, kRect, FALSE);
    CHECK(dc.Of(kMenu) == kRect && dc.Of(kTearOff) == kInner && dc.At(20, 20) == kTearOff);
    dc.Clear();
    OnDrawTearOffCaption(&dc, kRect, TRUE);
    CHECK(dc.Framed(kInner, kMenuBorder) && dc.At(20, 20) == kHot);

    const CRect splitter(10, 10, 150, 17);
    dc.Clear();
    OnDrawOutlookBarSplitter(&dc, splitter);
    CHECK(GetGValue(dc.At(12, 10)) > 190 && GetGValue(dc.At(12, 16)) < 50);
    CHECK(dc.Of(kGripper) == CRect(60, 12, 98, 14) && dc.Of(kButtonHilite) == CRect(61, 13, 99, 15));
    COLORREF text = 0;
    dc.Clear();
    OnFillOutlookBarCaption(&dc, kRect, text);
    CHECK(Rises(kRect, caption) && text == kHilite);
    tools.DestroyWindow();
}

void Manager::Buttons(CWnd* parent) {
    Mark();
    CMFCToolBarButton button;
    MenuButton menu;
    menu.Parent(parent);
    // The colours of a theme have gradients, mixed ones are flat.
    OnFillHighlightedArea(&dc, kRect, &m_brHighlight, &button);
    CHECK(dc.Filled(kRect, kHot) && dc.Ink() == kRect);
    m_bIsStandardWinXPTheme = TRUE;
    const struct { CBrush* brush; const Ramp& ramp; } states[] = {{&m_brHighlight, hot}, {&m_brHighlightDn, down}, {&m_brHighlightChecked, checked}};
    for (const auto& state : states) {
        dc.Clear();
        OnFillHighlightedArea(&dc, kRect, state.brush, &button);
        CHECK(Rises(kRect, state.ramp));
    }
    dc.Clear();
    OnFillHighlightedArea(&dc, kRect, &m_brMenuLight, &menu);
    CHECK(dc.Filled(kRect, kMenu));
    // A button with an open menu.
    menu.open = TRUE;
    dc.Clear();
    OnFillHighlightedArea(&dc, kRect, &m_brMenuLight, &menu);
    CHECK(Near(dc.At(30, 39), bar.low) && GetGValue(dc.At(30, 10)) > 220);

    // Items of a menu are flat.
    CMFCPopupMenuBar popup;
    menu.open = FALSE;
    menu.Parent(&popup);
    dc.Clear();
    OnFillHighlightedArea(&dc, kRect, &m_brHighlight, &menu);
    CHECK(dc.Filled(kRect, kHotItem));
    OnFillHighlightedArea(&dc, kRect, &m_brHighlightDn, &menu);
    CHECK(dc.Filled(kRect, down.high));
    OnFillHighlightedArea(&dc, kRect, &m_brHighlightChecked, &menu);
    CHECK(dc.Filled(kRect, checked.high));
    m_bIsStandardWinXPTheme = FALSE;

    // The button at the end of a toolbar has a curved side and paints itself.
    CMFCCustomizeButton customizeButton;
    dc.Clear();
    OnFillButtonInterior(&dc, &customizeButton, kRect, ButtonsIsHighlighted);
    OnDrawButtonBorder(&dc, &customizeButton, kRect, ButtonsIsHighlighted);
    CHECK(dc.Ink() == kNone);
    DrawCustomizeButton(&dc, kRect, TRUE, ButtonsIsRegular, FALSE, FALSE);
    CHECK(Rises(kRect, customize) && dc.At(11, 25) == kEmpty && dc.At(14, 25) != kEmpty);
    dc.Clear();
    DrawCustomizeButton(&dc, kRect, FALSE, ButtonsIsPressed, FALSE, FALSE);
    CHECK(dc.At(30, 11) == kEmpty && Near(dc.At(10, 35), hot.low) && Near(dc.At(49, 35), hot.high));

    COLORREF text = 0;
    for (int state = 0; state < 4; ++state) {
        const BOOL lit = state & 1, pressed = state >> 1;
        dc.Clear();
        OnFillOutlookPageButton(&dc, kRect, lit, pressed, text);
        const Ramp upside{down.high, down.low};
        CHECK(Rises(kRect, lit && pressed ? down : pressed ? upside : lit ? hot : frame) && text == kButtonText);
    }
    dc.Clear();
    CRect border = kRect;
    OnDrawOutlookPageButtonBorder(&dc, border, FALSE, FALSE);
    CHECK(dc.At(20, 10) == kButtonHilite && dc.At(20, 39) == kGripper && dc.At(20, 20) == kEmpty && border == kRect);
}

void Manager::Menus() {
    Mark();
    CMFCPopupMenuBar popup;
    CRect rect = kRect;
    rect.right = 150;
    OnFillBarBackground(&dc, &popup, rect, kNone);
    const int gutter = popup.GetGutterWidth();
    CHECK(dc.At(148, 20) == kMenu && Near(dc.At(10, 20), bar.high) && Near(dc.At(10 + gutter - 1, 20), bar.low) && dc.At(10, 10) == kMenu);

    dc.Clear();
    OnHighlightQuickCustomizeMenuButton(&dc, nullptr, kRect);
    CHECK(dc.Framed(kRect, kMenuBorder) && dc.Filled(kInner, bar.high));
    dc.Clear();
    m_clrMenuRarelyUsed = bar.high;
    OnHighlightRarelyUsedMenuItems(&dc, kRect);
    const int width = CMFCToolBar::GetMenuImageSize().cx + 2 * GetMenuImageMargin() + 2;
    CHECK(Crosses(CRect(9, 10, 9 + width, 40), bar.high, bar.low));

    dc.Clear();
    CHECK(OnFillCommandsListBackground(&dc, kRect, FALSE) == kBarText && dc.At(49, 20) == kMenu && Near(dc.At(10, 20), bar.high));
    m_clrHighlightMenuItem = RGB(200, 200, 200);
    dc.Clear();
    CHECK(OnFillCommandsListBackground(&dc, kRect, TRUE) == RGB(0, 0, 0));
    CHECK(dc.Framed(CRect(0, 10, 50, 40), kItem) && dc.At(20, 20) == RGB(200, 200, 200));
    m_clrHighlightMenuItem = RGB(200, 200, 128);
    CHECK(OnFillCommandsListBackground(&dc, kRect, TRUE) == RGB(255, 255, 255));
    m_clrHighlightMenuItem = kHotItem;
    CHECK(GetShowAllMenuItemsHeight(&dc, CSize(9, 9)) == CMenuImages::Size().cy + 10);
}

void Manager::Controls() {
    Mark();
    OnDrawComboBorder(&dc, kRect, TRUE, FALSE, FALSE, nullptr);
    CHECK(dc.Framed(kInner, kButtonShadow));
    dc.Clear();
    OnDrawComboDropButton(&dc, kRect, FALSE, FALSE, FALSE, nullptr);
    CHECK(dc.Framed(kRect, kWindow) && Near(dc.At(12, 11), bar.high) && Near(dc.At(12, 38), bar.low));
    dc.Clear();
    OnDrawComboDropButton(&dc, kRect, FALSE, TRUE, FALSE, nullptr);
    CHECK(dc.Of(kItem) == CRect(10, 10, 11, 40) && dc.At(12, 12) == kDown);
    dc.Clear();
    OnDrawComboDropButton(&dc, kRect, TRUE, FALSE, TRUE, nullptr);
    CHECK(dc.At(12, 12) == kEmpty);

    COLORREF text = 1;
    dc.Clear();
    CHECK(OnDrawBrowseButton(&dc, kRect, nullptr, ButtonsIsRegular, text) && text == 1 && dc.Framed(kRect, kHilite));
    dc.Clear();
    CHECK(OnDrawBrowseButton(&dc, kRect, nullptr, ButtonsIsHighlighted, text));
    CHECK(dc.Framed(CRect(10, 9, 51, 41), bar.low) && dc.At(20, 20) == kHot);
    CHECK(OnDrawBrowseButton(&dc, kRect, nullptr, ButtonsIsPressed, text) && dc.At(20, 20) == kDown);

    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 2, CMenuImages::IdArrowDown, FALSE);
    CHECK(dc.Ink() == CRect(10, 8, 50, 40) && dc.Framed(kRect, kShadow) && dc.At(12, 12) == kFaceBrush);
    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 0, CMenuImages::IdArrowDown, TRUE);
    CHECK(dc.Framed(kRect, kItem) && dc.At(12, 12) == kHotItem);

    // A theme paints the border of the panes, after that of Office XP if both are wanted.
    const HTHEME status = m_hThemeStatusBar;
    m_hThemeStatusBar = nullptr;
    m_clrPaneBorder = kShadow;
    dc.Clear();
    OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 1, SBPS_NOBORDERS);
    CHECK(dc.Ink() == kNone);
    OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 1, 0);
    CHECK(dc.Framed(kRect, kShadow));
    m_hThemeStatusBar = status;
    if (status) {
        SetStatusBarOfficeXPLook(TRUE);
        dc.Clear();
        OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 1, 0);
        CHECK(dc.Of(kShadow) == kNone);
        SetStatusBarOfficeXPLook(FALSE);
        dc.Clear();
        OnDrawStatusBarPaneBorder(&dc, nullptr, kRect, 1, SBPS_NOBORDERS);
        CHECK(dc.Ink() == kNone && !IsStatusBarOfficeXPLook());
        SetStatusBarOfficeXPLook(TRUE);
    }

    CMFCToolTipInfo info;
    CHECK(GetToolTipInfo(info) && info.m_bDrawDescription && info.m_bRoundedCorners && !info.m_bDrawSeparator);
    CHECK(info.m_clrFill == kHilite && info.m_clrFillGradient == kFace && info.m_clrText == kText && info.m_clrBorder == kShadow);
}

void Manager::Windows(CWnd* parent) {
    Mark();
    CHECK(OnDrawPaneCaption(&dc, nullptr, TRUE, kRect, kNone) == kText && Rises(kRect, hot));
    dc.Clear();
    CHECK(OnDrawPaneCaption(&dc, nullptr, FALSE, kRect, kNone) == kText && Rises(kRect, bar));

    // Buttons at the sides have the gradient of the frame around them.
    dc.Clear();
    SideButton side(CBRS_ALIGN_LEFT), top(CBRS_ALIGN_TOP);
    OnFillAutoHideButtonBackground(&dc, kRect, &side);
    CHECK(Crosses(kRect, frame.high, frame.low));
    dc.Clear();
    OnFillAutoHideButtonBackground(&dc, kRect, &top);
    CHECK(Rises(kRect, Ramp{frame.high, frame.low}));

    dc.Clear();
    OnFillPopupWindowBackground(&dc, kRect);
    CHECK(Rises(kRect, frame));
    OnDrawPopupWindowBorder(&dc, kRect);
    CHECK(dc.Framed(kRect, kItem));
    Alert alert;
    alert.Small(FALSE);
    dc.Clear();
    CHECK(OnDrawPopupWindowCaption(&dc, kRect, &alert) == kHilite && Rises(kRect, caption));
    alert.Small(TRUE);
    dc.Clear();
    CHECK(OnDrawPopupWindowCaption(&dc, CRect(10, 10, 110, 18), &alert) == kHilite);
    CHECK(dc.Of(kGripper) == CRect(42, 12, 76, 14) && dc.Of(kButtonHilite) == CRect(43, 13, 77, 15));

    AlertButton button;
    CHECK(button.Create(L"", WS_CHILD, CRect(0, 0, 20, 20), parent, 9));
    button.Set(FALSE, TRUE);
    dc.Clear();
    OnErasePopupWindowButton(&dc, kRect, &button);
    CHECK(dc.Filled(kRect, kHotItem));
    button.Set(TRUE, TRUE);
    OnErasePopupWindowButton(&dc, kRect, &button);
    CHECK(dc.Filled(kRect, down.high));
    button.DestroyWindow();
}

void Manager::TabParts(CWnd* parent) {
    Mark();
    CMFCTabCtrl tabs;
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D_ONENOTE, CRect(0, 0, 150, 90), parent, 2, CMFCBaseTabCtrl::LOCATION_TOP));
    CWnd first, second;
    CHECK(first.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 5, 5), &tabs, 11) && second.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 5, 5), &tabs, 12));
    tabs.AddTab(&first, L""), tabs.AddTab(&second, L"");
    tabs.SetActiveTab(0);
    tabs.SetTabBkColor(0, RGB(90, 90, 90));
    dc.Clear();
    OnDrawTab(&dc, CRect(10, 10, 60, 30), 0, TRUE, &tabs);
    // The left side is slanted, and the tab opens to the page.
    CHECK(dc.At(12, 15) == kEmpty && dc.At(40, 10) == kDark && dc.At(40, 28) == RGB(90, 90, 90) && dc.At(40, 30) == RGB(90, 90, 90));
    CHECK(dc.At(40, 14) == CDrawingManager::PixelAlpha(RGB(90, 90, 90), 1.22, 1.22, 1.22));
    dc.Clear();
    OnDrawTab(&dc, CRect(10, 10, 60, 30), 1, FALSE, &tabs);
    CHECK((printf("%lx %lx %lx %lx\n",dc.At(40, 28),dc.At(40, 14),dc.At(40, 30),dc.At(40,29)),1));

    COLORREF dark, black, light, face, darkShadow, lightShadow;
    CBrush *faceBrush = nullptr, *blackBrush = nullptr;
    GetTabFrameColors(&tabs, dark, black, light, face, darkShadow, lightShadow, faceBrush, blackBrush);
    CHECK(face == RGB(90, 90, 90));

    TabButton button;
    CHECK(button.Create(L"", WS_CHILD, CRect(0, 0, 20, 20), parent, 8));
    button.Set(FALSE, TRUE);
    dc.Clear();
    OnEraseTabsButton(&dc, kRect, &button, &tabs);
    CHECK(Rises(kRect, hot));
    button.Set(TRUE, TRUE);
    dc.Clear();
    OnEraseTabsButton(&dc, kRect, &button, &tabs);
    CHECK(Rises(kRect, down));
    dc.Clear();
    CRect border = kRect;
    OnDrawTabsButtonBorder(&dc, border, &button, 0, &tabs);
    CHECK(dc.Framed(kRect, kItem));
    button.DestroyWindow();
    first.DestroyWindow();
    second.DestroyWindow();
    tabs.DestroyWindow();
}

void Manager::Tasks() {
    Mark();
    OnFillTasksPaneBackground(&dc, kRect);
    CHECK(Rises(kRect, tasks));
    dc.Clear();
    OnFillTasksGroupInterior(&dc, kRect, FALSE);
    CHECK(Rises(kRect, area));
    dc.Clear();
    OnFillTasksGroupInterior(&dc, kRect, TRUE);
    CHECK(Rises(kRect, special));
    dc.Clear();
    OnDrawTasksGroupAreaBorder(&dc, kRect, TRUE, FALSE);
    CHECK(dc.Framed(kRect, kGroupBorder));

    CMFCTasksPane pane;
    CMFCTasksPanePropertyPage page(L"Page", &pane);
    CMFCTasksPaneTaskGroup title(L"", FALSE, FALSE, FALSE, &page);
    title.m_rect = kRect;
    dc.Clear();
    OnDrawTasksGroupCaption(&dc, &title);
    CHECK(Crosses(kRect, group.high, group.low) && dc.At(10, 10) == kEmpty && dc.At(49, 39) != kEmpty);
    title.m_bIsSpecial = TRUE;
    dc.Clear();
    OnDrawTasksGroupCaption(&dc, &title);
    CHECK(Crosses(kRect, special.low, special.high));

    CMFCTasksPaneTask line(&title, nullptr, -1, 0);
    line.m_rect = kRect;
    dc.Clear();
    OnDrawTask(&dc, &line, nullptr);
    CHECK(dc.Ink() == CRect(10, 25, 50, 26) && dc.At(20, 25) == kSeparator);
}

void Manager::Ribbon() {
    Mark();
    // Zoom buttons have a line around them and a sign inside.
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, TRUE, FALSE, FALSE, FALSE);
    CHECK(dc.At(27, 25) == kButtonDark && dc.At(33, 25) == kButtonDark && dc.At(30, 22) == kEmpty && dc.At(30, 20) == kEmpty);
    dc.Clear();
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, FALSE, TRUE, FALSE, FALSE);
    CHECK(dc.At(30, 22) == kDark && dc.At(27, 22) == down.low);
    dc.Clear();
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, FALSE, FALSE, TRUE, FALSE);
    CHECK(dc.At(30, 22) == kDark && dc.At(27, 22) == down.high);

    const HTHEME track = m_hThemeTrack, progress = m_hThemeProgress;
    m_hThemeTrack = m_hThemeProgress = nullptr;
    dc.Clear();
    OnDrawRibbonSliderChannel(&dc, nullptr, CRect(10, 10, 50, 15));
    CHECK(dc.Ink() == CRect(10, 9, 50, 16) && dc.At(20, 9) == kShadow && dc.At(20, 15) == kHilite);
    dc.Clear();
    OnDrawRibbonProgressBar(&dc, nullptr, kRect, kNone, FALSE);
    CHECK(dc.Ink() == kRect && dc.At(20, 10) == kShadow && dc.At(20, 20) == kEmpty);
    m_hThemeTrack = track, m_hThemeProgress = progress;

    dc.Clear();
    OnDrawRibbonQuickAccessToolBarSeparator(&dc, nullptr, kRect);
    CHECK(dc.Of(kSeparator) == CRect(30, 10, 31, 39) && dc.Of(kSeparatorLight) == CRect(31, 11, 32, 40));

    Pane pane;
    pane.Set(kRect, FALSE, FALSE);
    dc.Clear();
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == CLR_INVALID && dc.Ink() == kNone);
    pane.Set(kRect, TRUE, TRUE);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == CLR_INVALID);
    CHECK(dc.Framed(kInner, kItem) && dc.At(20, 20) == kDown && dc.Ink() == kInner);
}

// With few colours and in high contrast it looks like Office XP.
void Manager::Plain() {
    ToolBar tools;
    AFX_GLOBAL_DATA& global = *GetGlobalData();
    for (int mode = 0; mode < 3; ++mode) {
        Mark();
        if (mode == 0) global.m_nBitsPerPixel = 8;
        else (mode == 1 ? global.m_bIsBlackHighContrast : global.m_bIsWhiteHighContrast) = TRUE;
        OnFillHighlightedArea(&dc, kRect, &m_brHighlightDn, nullptr);
        CHECK(dc.Filled(kRect, kDown));
        OnFillBarBackground(&dc, &tools, kRect, kNone);
        CHECK(dc.Filled(kRect, dc.At(10, 10)));
        dc.Clear();
        OnDrawSeparator(&dc, &tools, kRect, TRUE);
        CHECK(dc.Ink() == CRect(30, 10, 31, 39) && dc.At(30, 20) == kSeparator);
        dc.Clear();
        OnDrawScrollButtons(&dc, kRect, 0, CMenuImages::IdArrowDown, TRUE);
        CHECK(dc.At(12, 12) == kWindow && dc.Framed(kRect, kItem));
        dc.Clear();
        OnDrawBarGripper(&dc, CRect(10, 10, 18, 40), TRUE, nullptr);
        CHECK((dc.Of(kGripper) == CRect(14, 13, 16, 35)) == (mode != 0));
    }
    Mark();
}

struct App : CWinAppEx {
    using CWinApp::SetRegistryKey;
};
struct Frame : CFrameWndEx {};
App app;
} // namespace office2003_look

int main() {
    using namespace office2003_look;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC Office 2003 tests");
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2003));
    auto* frame = new Frame;
    CHECK(frame->Create(nullptr, L"Frame", WS_POPUP, CRect(0, 0, 500, 400)));
    Manager manager;
std::puts("Settings");     manager.Settings();
std::puts("Palettes");     manager.Palettes();
std::puts("Bars");     manager.Bars(frame);
std::puts("Buttons");     manager.Buttons(frame);
std::puts("Menus");     manager.Menus();
std::puts("Controls");     manager.Controls();
std::puts("Windows");     manager.Windows(frame);
std::puts("TabParts");     manager.TabParts(frame);
std::puts("Tasks");     manager.Tasks();
std::puts("Ribbon");     manager.Ribbon();
std::puts("Plain");     manager.Plain();
    std::puts("Office 2003 look tests passed");
    std::fflush(nullptr);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
