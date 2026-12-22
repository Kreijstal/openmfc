// Pixel checks for the Office 2003 and Office 2007 visual managers. Derived
// managers give every colour and image their own value, so a painted pixel
// tells which part of the look it came from.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxcmn.h>
#include <afxcontrolbars.h>
#include <afxvisualmanageroffice2003.h>
#include <afxvisualmanageroffice2007.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
const COLORREF kEmpty = RGB(255, 0, 255);
const CRect kNone(0, 0, 0, 0);
const CRect kRect(10, 10, 50, 40);

struct Canvas : CDC {
    enum { Width = 240, Height = 60 };
    HBITMAP bitmap, old;
    DWORD* bits = nullptr;

    Canvas() {
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), Width, -Height, 1, 32, BI_RGB};
        CHECK(CreateCompatibleDC(nullptr));
        bitmap = ::CreateDIBSection(m_hDC, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
        CHECK(bitmap && bits);
        old = static_cast<HBITMAP>(::SelectObject(m_hDC, bitmap));
        SetTextColor(RGB(0, 1, 2));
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
    template <class Match> CRect Bounds(Match match) {
        CRect found = kNone;
        for (int y = 0; y < Height; ++y)
            for (int x = 0; x < Width; ++x)
                if (match(At(x, y))) {
                    found.UnionRect(found, CRect(x, y, x + 1, y + 1));
                }
        return found;
    }
    CRect Of(COLORREF color) { return Bounds([=](COLORREF value) { return value == color; }); }
    CRect Ink() { return Bounds([](COLORREF value) { return value != kEmpty; }); }
};

// Elements compiled here use the members of the SDK declarations. The classes
// they stand for have no accessible constructor.
template <class Base> struct Element : Base {
    using Base::Base;
    void Set(bool hot, bool pressed = false, bool disabled = false, bool dropped = false, bool checked = false,
             bool focused = false) {
        this->m_bIsHighlighted = hot;
        this->m_bIsPressed = pressed;
        this->m_bIsDisabled = disabled;
        this->m_bIsDroppedDown = dropped;
        this->m_bIsChecked = checked;
        this->m_bIsFocused = focused;
    }
    void Place(const CRect& rect) {
        this->SetRect(rect);
        this->m_bQuickAccessMode = FALSE;
        Set(false);
    }
};
struct TabBase : CMFCRibbonBaseElement {
    AFX_RibbonCategoryColor color = AFX_CategoryColor_None;
    BOOL truncated = FALSE;
    int fullWidth = 0;
    CSize GetRegularSize(CDC*) override { return CSize(0, 0); }
    void OnDraw(CDC*) override {}
};
struct Tab : Element<TabBase> {
    operator CMFCRibbonTab*() { return reinterpret_cast<CMFCRibbonTab*>(static_cast<CMFCRibbonBaseElement*>(this)); }
};
struct ContextCaption : Element<CMFCRibbonButton> {
    AFX_RibbonCategoryColor color = AFX_CategoryColor_None;
    UINT context = 0;
    int rightTab = 0;
    operator CMFCRibbonContextCaption*() {
        return reinterpret_cast<CMFCRibbonContextCaption*>(static_cast<CMFCRibbonButton*>(this));
    }
};
struct CaptionButton : Element<CMFCRibbonButton> {
    HWND child = nullptr;
    operator CMFCRibbonCaptionButton*() {
        return reinterpret_cast<CMFCRibbonCaptionButton*>(static_cast<CMFCRibbonButton*>(this));
    }
};
struct Scroll : Element<CMFCRibbonButton> {
    BOOL left = FALSE;
    operator CRibbonCategoryScroll*() {
        return reinterpret_cast<CRibbonCategoryScroll*>(static_cast<CMFCRibbonButton*>(this));
    }
};
struct Pane : Element<CMFCRibbonStatusBarPane> {
    using Element::Element;
    void Extend(BOOL extended) { m_bIsExtended = extended; }
};
struct QuickButton : Element<CMFCRibbonDefaultPanelButton> {
    using Element::Element;
    void Quick(BOOL quick) { m_bQuickAccessMode = quick; }
};
struct Bar : CMFCRibbonBar {
    void Hide(DWORD flags) { m_dwHideFlags = flags; }
    void Truncate(int ratio) { m_nTabTruncateRatio = ratio; }
};
struct DialogBar : CMFCToolBar {
    void Dialog(BOOL dialog) { m_bIsDlgControl = dialog; }
};
struct StatusBar : CMFCStatusBar {
    StatusBar() { m_bIsDlgControl = FALSE; }
};

template <class Pen> void SetPen(Pen& pen, COLORREF color) {
    pen.DeleteObject();
    CHECK(pen.CreatePen(PS_SOLID, 1, color));
}
template <class Brush> void SetBrush(Brush& brush, COLORREF color) {
    brush.DeleteObject();
    CHECK(brush.CreateSolidBrush(color));
}

const COLORREF kSeparator = RGB(1, 10, 0), kSeparatorLight = RGB(1, 11, 0), kGroupBorder = RGB(1, 12, 0);

template <class Base> struct Marked : Base {
    int updates = 0;
    void OnUpdateSystemColors() override {
        ++updates;
        Base::OnUpdateSystemColors();
    }
    void Mark() {
        SetPen(this->m_penSeparator, kSeparator);
        SetPen(this->m_penSeparatorLight, kSeparatorLight);
        SetPen(this->m_penTaskPaneGroupBorder, kGroupBorder);
    }
};

struct Manager2003 : Marked<CMFCVisualManagerOffice2003> {
    using Marked::Marked;
    // The palettes for the themes of Windows have colors of their own.
    WinXpTheme GetStandardWindowsTheme() override { return WinXpTheme_NonStandard; }
    void Palette();
    void Sliders(Canvas& dc);
    void Bars(Canvas& dc);
    void Tasks(Canvas& dc);
    void Ribbon(Canvas& dc);
};

void Manager2003::Palette() {
    OnUpdateSystemColors();
    const COLORREF face = GetGlobalData()->clrBarFace;
    CHECK(m_clrBarGradientDark != m_clrBarGradientLight);
    CHECK(m_clrToolBarGradientLight == m_clrToolBarGradientVertLight);
    CHECK(m_clrToolBarGradientVertDark == CDrawingManager::PixelAlpha(m_clrToolBarGradientDark, 98));
    CHECK(m_clrToolBarBottomLine == CDrawingManager::PixelAlpha(m_clrToolBarGradientDark, 75));
    CHECK(m_clrHighlightGradientLight == m_clrHighlight && m_clrHighlightGradientDark == m_clrHighlightDn);
    CHECK(m_clrTaskPaneGradientDark == m_clrBarGradientDark && m_clrTaskPaneGradientLight == m_clrToolBarGradientLight);
    CHECK(m_clrCustomizeButtonGradientDark == GetGlobalData()->clrBarShadow);
    CHECK(m_clrHighlightMenuItem == CLR_INVALID && face != CLR_INVALID);
    CHECK(GetTasksPaneGroupCaptionHeight() == 18 && GetTasksPaneIconHorzOffset() == 5);

    // The static switches rebuild the palette of the current manager.
    auto* previous = m_pVisManager;
    m_pVisManager = this;
    const int before = updates;
    SetDefaultWinXPColors(FALSE);
    CHECK(updates == before + 1 && !IsDefaultWinXPColorsEnabled());
    SetDefaultWinXPColors(TRUE);
    SetUseGlobalTheme(TRUE);
    CHECK(updates == before + 3);
    m_pVisManager = previous;
}

void Manager2003::Sliders(Canvas& dc) {
    const auto& global = *GetGlobalData();
    const HTHEME track = m_hThemeTrack;
    m_hThemeTrack = nullptr;
    OnDrawRibbonSliderChannel(&dc, nullptr, CRect(10, 10, 50, 15));
    CHECK(dc.Ink() == CRect(10, 9, 50, 16));
    CHECK(dc.At(10, 9) == global.clrBarShadow && dc.At(49, 15) == global.clrBarHilite && dc.At(30, 12) == kEmpty);

    m_clrMenuItemBorder = RGB(2, 0, 0);
    m_clrHighlight = RGB(2, 1, 0);
    m_clrHighlightDn = RGB(2, 2, 0);
    dc.Clear();
    OnDrawRibbonSliderThumb(&dc, nullptr, CRect(10, 10, 21, 31), TRUE, FALSE, FALSE);
    CHECK(dc.Ink() == CRect(11, 11, 21, 30) && dc.At(15, 29) == RGB(2, 0, 0) && dc.At(15, 20) == RGB(2, 1, 0));
    CHECK(dc.At(11, 26) == kEmpty && dc.At(11, 25) == RGB(2, 0, 0));
    dc.Clear();
    OnDrawRibbonSliderThumb(&dc, nullptr, CRect(10, 10, 20, 31), TRUE, TRUE, FALSE);
    CHECK(dc.Ink() == CRect(11, 12, 20, 29) && dc.At(15, 20) == RGB(2, 2, 0));
    dc.Clear();
    OnDrawRibbonSliderThumb(&dc, nullptr, CRect(10, 10, 21, 31), FALSE, FALSE, TRUE);
    CHECK(dc.At(11, 11) == global.clrBarShadow && dc.At(15, 20) == global.clrBarFace);
    m_hThemeTrack = track;
    if (track) {
        dc.Clear();
        OnDrawRibbonSliderThumb(&dc, nullptr, CRect(10, 10, 21, 31), FALSE, TRUE, FALSE);
        CHECK(dc.Ink() != kNone && dc.Of(RGB(2, 2, 0)) == kNone);
    }

    m_clrHighlightDnGradientLight = RGB(3, 0, 0);
    m_clrHighlightDnGradientDark = RGB(3, 1, 0);
    dc.Clear();
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, FALSE, FALSE, FALSE, FALSE);
    CHECK(dc.Ink() == CRect(23, 18, 38, 33) && dc.At(25, 25) == kEmpty);
    CHECK(dc.At(30, 22) == global.clrBtnDkShadow && dc.At(27, 25) == global.clrBtnDkShadow);
    dc.Clear();
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, TRUE, TRUE, FALSE, FALSE);
    CHECK(dc.At(30, 22) == RGB(3, 1, 0) && dc.At(33, 25) == global.clrBarDkShadow);
    dc.Clear();
    OnDrawRibbonSliderZoomButton(&dc, nullptr, kRect, TRUE, TRUE, TRUE, FALSE);
    CHECK(dc.At(30, 22) == RGB(3, 0, 0));
}

void Manager2003::Bars(Canvas& dc) {
    const auto& global = *GetGlobalData();
    Mark();
    DialogBar bar;
    StatusBar status;
    dc.Clear();
    OnDrawSeparator(&dc, &bar, kRect, TRUE);
    CHECK(dc.Of(kSeparator) == CRect(29, 13, 30, 36) && dc.Of(kSeparatorLight) == CRect(30, 14, 31, 37));
    dc.Clear();
    OnDrawSeparator(&dc, &bar, kRect, FALSE);
    CHECK(dc.Of(kSeparator) == CRect(13, 24, 46, 25) && dc.Of(kSeparatorLight) == CRect(14, 25, 47, 26));
    dc.Clear();
    OnDrawSeparator(&dc, &status, kRect, TRUE);
    CHECK(dc.Ink() == CRect(30, 10, 31, 39) && dc.At(30, 10) == kSeparator);
    bar.Dialog(TRUE);
    dc.Clear();
    OnDrawSeparator(&dc, &bar, kRect, TRUE);
    CHECK(dc.Ink() == CRect(29, 10, 31, 40) && dc.At(29, 20) == global.clrBtnShadow && dc.At(30, 20) == global.clrBtnHilite);
    bar.Dialog(FALSE);

    m_clrMenuItemBorder = RGB(4, 0, 0);
    m_clrHighlight = RGB(4, 1, 0);
    m_clrHighlightMenuItem = CLR_INVALID;
    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 2, 0, FALSE);
    CHECK(dc.Ink() == CRect(10, 8, 50, 40) && dc.At(10, 10) == global.clrBarShadow && dc.At(12, 12) == global.clrBarFace);
    CHECK(dc.Of(global.clrBtnText) == CRect(28, 24, 33, 27));
    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 0, 1, TRUE);
    CHECK(dc.At(10, 10) == RGB(4, 0, 0) && dc.At(12, 12) == RGB(4, 1, 0));
    CHECK(dc.Of(global.clrBtnText) == CRect(29, 23, 32, 28));
    m_clrHighlightMenuItem = RGB(4, 2, 0);
    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 0, 1, TRUE);
    CHECK(dc.At(12, 12) == RGB(4, 2, 0));

    m_clrToolBarGradientDark = RGB(5, 100, 0);
    m_clrMenuLight = RGB(5, 0, 100);
    dc.Clear();
    OnDrawShowAllMenuItems(&dc, kRect, CMFCVisualManager::ButtonsIsRegular);
    CHECK(dc.Ink() == CRect(23, 18, 39, 34));
    CHECK(GetGValue(dc.At(36, 29)) > 80 && GetBValue(dc.At(36, 29)) < 20);
    CHECK(GetGValue(dc.At(26, 20)) < 20 && GetBValue(dc.At(26, 20)) > 80);
    CHECK(dc.Of(global.clrBtnText) == CRect(30, 23, 35, 31));

    const HTHEME theme = m_hThemeStatusBar;
    m_hThemeStatusBar = nullptr;
    m_clrPaneBorder = RGB(6, 0, 0);
    dc.Clear();
    OnDrawStatusBarPaneBorder(&dc, &status, kRect, 1, SBPS_NOBORDERS);
    CHECK(dc.Ink() == kNone);
    OnDrawStatusBarPaneBorder(&dc, &status, kRect, 1, 0);
    CHECK(dc.Of(RGB(6, 0, 0)) == kRect && dc.At(20, 20) == kEmpty);
    m_hThemeStatusBar = theme;
    if (theme) {
        // The theme replaces the frame, unless Office XP borders are wanted too.
        SetStatusBarOfficeXPLook(TRUE);
        dc.Clear();
        OnDrawStatusBarPaneBorder(&dc, &status, kRect, 1, 0);
        CHECK(dc.Of(RGB(6, 0, 0)) == kNone);
        SetStatusBarOfficeXPLook(FALSE);
        OnDrawStatusBarPaneBorder(&dc, &status, kRect, 1, 0);
        CHECK(dc.Of(RGB(6, 0, 0)) == kRect);
        SetStatusBarOfficeXPLook(TRUE);
    }

    const HTHEME scroll = m_hThemeScrollBar;
    m_hThemeScrollBar = nullptr;
    dc.Clear();
    OnDrawStatusBarSizeBox(&dc, &status, kRect);
    const CRect grip = dc.Ink();
    CHECK(grip != kNone && grip.right <= 50 && grip.bottom <= 40 && grip.left >= 36 && grip.top >= 26);
    m_hThemeScrollBar = scroll;

    SetBrush(m_brMenuLight, RGB(7, 0, 0));
    SetBrush(m_brTearOffCaption, RGB(7, 1, 0));
    SetBrush(m_brHighlight, RGB(7, 2, 0));
    m_clrMenuBorder = RGB(7, 3, 0);
    m_clrGripper = RGB(7, 4, 0);
    const COLORREF gripper = m_clrHighlightCheckedGradientDark;
    dc.Clear();
    OnDrawTearOffCaption(&dc, kRect, FALSE);
    CHECK(dc.Of(RGB(7, 0, 0)) == kRect && dc.Of(RGB(7, 1, 0)) == CRect(11, 11, 49, 39));
    CHECK(dc.Of(global.clrBtnHilite) == CRect(15, 36, 45, 38) && gripper == m_clrHighlightCheckedGradientDark);
    dc.Clear();
    OnDrawTearOffCaption(&dc, kRect, TRUE);
    CHECK(dc.Of(RGB(7, 3, 0)) == CRect(11, 11, 49, 39) && dc.Of(RGB(7, 2, 0)) == CRect(12, 12, 48, 38));
}

void Manager2003::Tasks(Canvas& dc) {
    const auto& global = *GetGlobalData();
    Mark();
    for (BOOL special : {FALSE, TRUE}) {
        dc.Clear();
        OnDrawTasksGroupAreaBorder(&dc, kRect, special, !special);
        CHECK(dc.Of(kGroupBorder) == kRect && dc.At(20, 20) == kEmpty);
    }

    CMFCTasksPane pane;
    CMFCTasksPanePropertyPage page(L"Page", &pane);
    CMFCTasksPaneTaskGroup group(L"", FALSE, FALSE, FALSE, &page);
    group.m_rect = CRect(5, 5, 75, 35);
    m_clrTaskPaneGroupCaptionLight = RGB(8, 0, 0);
    m_clrTaskPaneGroupCaptionDark = RGB(8, 0, 128);
    m_clrTaskPaneGroupCaptionSpecDark = RGB(8, 200, 0);
    m_clrTaskPaneGroupCaptionSpecLight = RGB(8, 200, 200);
    dc.Clear();
    OnDrawTasksGroupCaption(&dc, &group);
    CHECK(dc.Ink() == group.m_rect && dc.At(5, 5) == kEmpty && dc.At(5, 8) == kEmpty && dc.At(74, 5) != kEmpty);
    CHECK(dc.At(5, 20) == RGB(8, 0, 0) && GetBValue(dc.At(74, 20)) > 120 && dc.At(5, 34) != kEmpty);
    group.m_bIsSpecial = TRUE;
    dc.Clear();
    OnDrawTasksGroupCaption(&dc, &group);
    CHECK(dc.At(5, 20) == RGB(8, 200, 0) && GetBValue(dc.At(74, 20)) > 190);

    group.m_strName = L"Caption";
    group.m_clrText = RGB(9, 0, 0);
    group.m_clrTextHot = RGB(9, 1, 0);
    dc.Clear();
    OnDrawTasksGroupCaption(&dc, &group, TRUE, FALSE, FALSE);
    CHECK(dc.Bounds([](COLORREF c) { return GetRValue(c) != 8 && c != kEmpty; }).left >= 8);
    CHECK(dc.At(55, 15) != global.clrWindow);
    OnDrawTasksGroupCaption(&dc, &group, TRUE, FALSE, TRUE);
    CHECK(dc.At(55, 15) == global.clrWindow && dc.At(63, 23) == global.clrBarShadow);
    CHECK(dc.GetTextColor() == RGB(0, 1, 2));

    CImageList icons;
    CHECK(icons.Create(8, 8, ILC_COLOR32, 1, 1));
    CMFCTasksPaneTask line(&group, nullptr, -1, 0);
    line.m_rect = CRect(5, 5, 75, 25);
    dc.Clear();
    OnDrawTask(&dc, &line, &icons);
    CHECK(dc.Ink() == CRect(5, 15, 75, 16) && dc.At(5, 15) == kSeparator);
    CMFCTasksPaneTask task(&group, L"Task", -1, 100);
    task.m_rect = line.m_rect;
    dc.Clear();
    OnDrawTask(&dc, &task, &icons);
    const CRect normal = dc.Ink();
    CHECK(normal.left >= 18 && normal.right < 60);
    dc.Clear();
    OnDrawTask(&dc, &task, &icons, TRUE);
    CHECK(dc.Ink().bottom > normal.bottom);   // underlined
}

void Manager2003::Ribbon(Canvas& dc) {
    const auto& global = *GetGlobalData();
    Bar bar;
    auto* plain = bar.AddCategory(L"Plain", 0, 0);
    auto* red = bar.AddContextCategory(L"Red", L"Tools", 9, AFX_CategoryColor_Red, 0, 0);
    CHECK(plain && red);
    m_clrHighlightGradientLight = RGB(100, 20, 0);
    m_clrHighlightGradientDark = RGB(100, 220, 0);

    Tab tab;
    tab.Place(kRect);
    tab.SetParentCategory(plain);
    dc.Clear();
    CHECK(OnDrawRibbonCategoryTab(&dc, tab, FALSE) == global.clrBarText && dc.Ink() == kNone);
    CHECK(OnDrawRibbonCategoryTab(&dc, tab, TRUE) == global.clrBarText);
    CHECK(dc.Ink() == CRect(10, 13, 48, 41) && dc.At(13, 13) == global.clrBarShadow && dc.At(12, 13) == kEmpty);
    CHECK(dc.At(30, 39) == global.clrBarFace && dc.At(30, 40) == kEmpty);
    tab.Set(true);
    dc.Clear();
    OnDrawRibbonCategoryTab(&dc, tab, FALSE);
    CHECK(GetGValue(dc.At(30, 14)) < 40 && GetGValue(dc.At(30, 39)) > 200 && dc.At(11, 20) == global.clrBarShadow);
    dc.Clear();
    OnDrawRibbonCategoryTab(&dc, tab, TRUE);
    CHECK(dc.At(12, 20) == RGB(100, 220, 0) && dc.At(46, 20) == RGB(100, 220, 0));
    tab.Set(true, false, false, true);
    dc.Clear();
    OnDrawRibbonCategoryTab(&dc, tab, FALSE);
    CHECK(dc.Ink() == kNone);
    tab.Set(false);
    bar.Hide(1);
    OnDrawRibbonCategoryTab(&dc, tab, TRUE);
    CHECK(dc.Ink() == kNone);
    bar.Hide(0);
    bar.Truncate(50);
    OnDrawRibbonCategoryTab(&dc, tab, FALSE);
    CHECK(dc.Ink() == CRect(49, 13, 50, 40));
    bar.Truncate(0);
    tab.SetParentCategory(red);
    dc.Clear();
    OnDrawRibbonCategoryTab(&dc, tab, TRUE);
    const COLORREF tint = RibbonCategoryColorToRGB(AFX_CategoryColor_Red);
    CHECK(abs(GetGValue(dc.At(30, 14)) - GetGValue(tint)) < 10);

    ContextCaption caption;
    caption.Place(kRect);
    dc.Clear();
    CHECK(OnDrawRibbonCategoryCaption(&dc, caption) == global.clrBarText && dc.Ink() == kNone);
    caption.color = AFX_CategoryColor_Red;
    CHECK(OnDrawRibbonCategoryCaption(&dc, caption) == global.clrBarText && dc.Ink() == kRect);
    CHECK(abs(GetGValue(dc.At(30, 39)) - GetGValue(tint)) < 5 && GetGValue(dc.At(30, 10)) > GetGValue(tint) + 40);

    Pane pane(5, L"Pane");
    pane.Place(kRect);
    SetBrush(m_brHighlight, RGB(11, 0, 0));
    SetBrush(m_brHighlightDn, RGB(11, 1, 0));
    m_clrMenuItemBorder = RGB(11, 2, 0);
    dc.Clear();
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == CLR_INVALID && dc.Ink() == kNone);
    pane.Set(true);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == CLR_INVALID);
    CHECK(dc.Of(RGB(11, 2, 0)) == CRect(11, 11, 49, 39) && dc.Of(RGB(11, 0, 0)) == CRect(12, 12, 48, 38));
    pane.Set(true, true);
    OnDrawRibbonStatusBarPane(&dc, nullptr, &pane);
    CHECK(dc.Of(RGB(11, 1, 0)) == CRect(12, 12, 48, 38));
}

// Renderer N has images of 6 by 6 pixels, one under the other. All pixels of
// image I have the colour Part(N, I). The other images are 5 pixels wide.
COLORREF Part(int part, int image) { return RGB(200, part, 10 * image); }
COLORREF Glyph(int part, int image) { return RGB(210, part, 10 * image); }
COLORREF StyleColor(int index) { return RGB(220, index, 0); }

struct StyleImages {
    enum { Parts = 81 + 4, Glyphs = 20, Images = 5 };
    HMODULE module = nullptr;
    wchar_t path[MAX_PATH]{};

    template <class Color> static std::vector<BYTE> Bitmap(int cx, int cy, Color color) {
        BITMAPINFOHEADER header{sizeof(header), cx, cy, 1, 32, BI_RGB};
        std::vector<BYTE> data(sizeof(header) + cx * cy * 4);
        std::memcpy(data.data(), &header, sizeof(header));
        auto* pixel = reinterpret_cast<RGBQUAD*>(data.data() + sizeof(header));
        for (int y = cy - 1; y >= 0; --y)
            for (int x = 0; x < cx; ++x, ++pixel) {
                const COLORREF c = color(x, y);
                *pixel = {GetBValue(c), GetGValue(c), GetRValue(c), 255};
            }
        return data;
    }
    StyleImages() {
        wchar_t self[MAX_PATH], folder[MAX_PATH];
        ::GetModuleFileNameW(nullptr, self, MAX_PATH);
        ::GetTempPathW(MAX_PATH, folder);
        CHECK(::GetTempFileNameW(folder, L"ovs", 0, path) && ::CopyFileW(self, path, FALSE));
        HANDLE update = ::BeginUpdateResourceW(path, TRUE);
        CHECK(update);
        const auto add = [&](int id, const std::vector<BYTE>& data) {
            CHECK(::UpdateResourceW(update, RT_BITMAP, MAKEINTRESOURCEW(id), 0,
                                    const_cast<BYTE*>(data.data()), DWORD(data.size())));
        };
        for (int i = 0; i < Parts; ++i)
            add(1000 + i, Bitmap(6, 6 * Images, [=](int, int y) { return Part(i, y / 6); }));
        for (int i = 0; i < Glyphs; ++i)
            add(2000 + i, Bitmap(5, 5 * Images, [=](int, int y) { return Glyph(i, y / 5); }));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module = ::LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE);
        CHECK(module);
    }
    ~StyleImages() {
        ::FreeLibrary(module);
        ::DeleteFileW(path);
    }
};

struct Manager2007 : Marked<CMFCVisualManagerOffice2007> {
    void Load();
    void Fallback(Canvas& dc);
    void Sliders(Canvas& dc);
    void Bars(Canvas& dc);
    void Ribbon(Canvas& dc);
    void Buttons(Canvas& dc);
    void Panels(Canvas& dc);
    void Caption(Canvas& dc);

    int Index(const CMFCControlRenderer& renderer) const { return int(&renderer - &m_ctrlToolBarBorder); }
    int Index(const CMFCToolBarImages& images) const { return int(&images - &m_ToolBarGripper); }
    COLORREF Of(const CMFCControlRenderer& renderer, int image) const { return Part(Index(renderer), image); }
    COLORREF Of(const CMFCToolBarImages& images, int image = 0) const { return Glyph(Index(images), image); }
    COLORREF Context(int part, int image) const { return Part(81 + part, image); }
};

void Manager2007::Load() {
    StyleImages images;
    const HINSTANCE resources = AfxGetResourceHandle();
    AfxSetResourceHandle(images.module);
    const CRect cell(0, 0, 6, 6), corners(2, 2, 2, 2);
    for (int i = 0; i < 81; ++i)
        CHECK((&m_ctrlToolBarBorder)[i].Create(CMFCControlRendererInfo(1000 + i, cell, corners)));
    auto& red = m_ctrlRibbonContextCategory[AFX_CategoryColor_Red - 1];
    CMFCControlRenderer* const context[] = {&red.m_ctrlCaption, &red.m_ctrlBack, &red.m_ctrlTab, &red.m_ctrlBtnDefault};
    for (int i = 0; i < 4; ++i)
        CHECK(context[i]->Create(CMFCControlRendererInfo(1081 + i, cell, corners)));
    auto& orange = m_ctrlRibbonContextCategory[AFX_CategoryColor_Orange - 1];
    CHECK(orange.m_ctrlTab.Create(CMFCControlRendererInfo(1083, cell, corners)));
    for (int i = 0; i < 20; ++i) {
        auto& strip = (&m_ToolBarGripper)[i];
        strip.SetImageSize(CSize(5, 5 * StyleImages::Images));
        CHECK(strip.Load(2000 + i));
        strip.SetImageSize(CSize(5, 5));
    }
    AfxSetResourceHandle(resources);

    COLORREF* const colors = &m_clrAppCaptionActiveStart;
    const int count = int(&m_clrRibbonStatusbarHyperlinkActive - colors) + 1;
    for (int i = 0; i < count; ++i) colors[i] = StyleColor(i);
    red.m_clrCaptionText = RGB(230, 0, 0);
    red.m_clrText = RGB(230, 1, 0);
    red.m_clrTextHighlighted = RGB(230, 2, 0);
    orange.m_clrText = RGB(230, 3, 0);
    orange.m_clrTextHighlighted = RGB(230, 4, 0);
    Mark();
    SetPen(m_penSeparator2, RGB(1, 13, 0));
    SetPen(m_penSeparatorDark, RGB(1, 14, 0));
    m_bLoaded = TRUE;
    m_nType = 20;
}

// Without a style the manager looks like its base class.
void Manager2007::Fallback(Canvas& dc) {
    Canvas expected;
    DialogBar bar;
    StatusBar status;
    Bar ribbon;
    Tab tab;
    ContextCaption caption;
    tab.SetParentCategory(ribbon.AddCategory(L"Plain", 0, 0));
    Pane pane(5, L"Pane");
    tab.Place(kRect);
    tab.Set(true);
    caption.Place(kRect);
    caption.color = AFX_CategoryColor_Green;
    pane.Place(kRect);
    pane.Set(true);
    const auto compare = [&](auto paint) {
        dc.Clear();
        expected.Clear();
        const COLORREF first = paint(static_cast<CMFCVisualManagerOffice2007*>(this), dc);
        CHECK(first == paint(static_cast<CMFCVisualManagerOffice2003*>(this), expected));
        ::GdiFlush();
        CHECK(dc.Ink() != kNone);
        CHECK(std::memcmp(dc.bits, expected.bits, Canvas::Width * Canvas::Height * 4) == 0);
    };
#define SAME(call) compare([&](auto* manager, Canvas& out) { \
        using Class = std::remove_pointer_t<decltype(manager)>; return manager->Class::call; })
#define SAME_VOID(call) compare([&](auto* manager, Canvas& out) { \
        using Class = std::remove_pointer_t<decltype(manager)>; manager->Class::call; return COLORREF(0); })
    SAME_VOID(OnDrawRibbonSliderChannel(&out, nullptr, kRect));
    SAME_VOID(OnDrawRibbonSliderThumb(&out, nullptr, kRect, TRUE, FALSE, FALSE));
    SAME_VOID(OnDrawRibbonSliderZoomButton(&out, nullptr, kRect, FALSE, TRUE, FALSE, FALSE));
    SAME_VOID(OnDrawScrollButtons(&out, kRect, 2, 1, TRUE));
    SAME_VOID(OnDrawSeparator(&out, &bar, kRect, TRUE));
    SAME_VOID(OnDrawShowAllMenuItems(&out, kRect, CMFCVisualManager::ButtonsIsRegular));
    SAME_VOID(OnDrawStatusBarPaneBorder(&out, &status, kRect, 1, 0));
    SAME_VOID(OnDrawStatusBarSizeBox(&out, &status, kRect));
    SAME_VOID(OnDrawRibbonGalleryBorder(&out, nullptr, kRect));
    SAME_VOID(OnDrawRibbonMainPanelFrame(&out, nullptr, kRect));
    SAME(OnDrawRibbonCategoryTab(&out, tab, TRUE));
    SAME(OnDrawRibbonCategoryCaption(&out, caption));
    SAME(OnDrawRibbonStatusBarPane(&out, nullptr, &pane));
#undef SAME_VOID
#undef SAME
}

void Manager2007::Sliders(Canvas& dc) {
    dc.Clear();
    OnDrawRibbonSliderChannel(&dc, nullptr, CRect(10, 10, 50, 15));
    CHECK(dc.Ink() == CRect(10, 8, 50, 17));
    CHECK(dc.At(12, 11) == RGB(1, 14, 0) && dc.At(12, 12) == RGB(1, 13, 0));
    CHECK(dc.At(29, 8) == RGB(1, 14, 0) && dc.At(30, 16) == RGB(1, 13, 0));
    for (int state = 0; state < 3; ++state) {
        dc.Clear();
        OnDrawRibbonSliderThumb(&dc, nullptr, CRect(10, 10, 21, 31), state == 1, state == 2, FALSE);
        CHECK(dc.Ink() == CRect(14, 19, 16, 21) && dc.At(14, 19) == Of(m_ctrlRibbonSliderThumb, state));
        for (BOOL out : {FALSE, TRUE}) {
            dc.Clear();
            OnDrawRibbonSliderZoomButton(&dc, nullptr, CRect(10, 10, 27, 27), out, state > 0, state == 2, TRUE);
            CHECK(dc.Ink() == CRect(17, 17, 19, 19));
            CHECK(dc.At(17, 17) == Of(out ? m_ctrlRibbonSliderBtnMinus : m_ctrlRibbonSliderBtnPlus, state));
        }
    }
}

void Manager2007::Bars(Canvas& dc) {
    DialogBar bar;
    StatusBar status;
    Bar ribbon;
    dc.Clear();
    OnDrawScrollButtons(&dc, kRect, 5, 0, TRUE);
    CHECK(dc.Ink() == CRect(10, 9, 50, 40) && dc.At(10, 9) == Of(m_ctrlTaskScrollBtn, 1));
    CHECK(dc.Of(GetGlobalData()->clrBtnText) == CRect(28, 24, 33, 27));
    dc.Clear();
    OnDrawSeparator(&dc, &bar, kRect, TRUE);
    CHECK(dc.Of(RGB(1, 14, 0)) == CRect(29, 16, 30, 34) && dc.Of(kSeparatorLight) == CRect(30, 16, 31, 34));
    dc.Clear();
    OnDrawSeparator(&dc, &status, kRect, FALSE);
    CHECK(dc.Of(RGB(1, 14, 0)) == CRect(18, 24, 42, 25) && dc.Of(kSeparatorLight) == CRect(18, 25, 42, 26));
    dc.Clear();
    OnDrawSeparator(&dc, &ribbon, kRect, TRUE);
    CHECK(dc.Ink() == CRect(27, 22, 32, 27) && dc.At(27, 22) == Of(m_RibbonPanelSeparator));
    for (int state : {int(CMFCVisualManager::ButtonsIsRegular), int(CMFCVisualManager::ButtonsIsPressed),
                      int(CMFCVisualManager::ButtonsIsHighlighted)}) {
        dc.Clear();
        OnDrawShowAllMenuItems(&dc, kRect, CMFCVisualManager::AFX_BUTTON_STATE(state));
        CHECK(dc.Ink() == CRect(29, 24, 31, 26));
        CHECK(dc.At(29, 24) == Of(m_ctrlMenuItemShowAll, state == CMFCVisualManager::ButtonsIsHighlighted));
    }
    dc.Clear();
    OnDrawStatusBarPaneBorder(&dc, &status, kRect, 1, SBPS_NOBORDERS);
    CHECK(dc.Ink() == CRect(46, 10, 51, 40) && dc.At(46, 39) == Of(m_StatusBarPaneBorder));
    dc.Clear();
    OnDrawStatusBarSizeBox(&dc, &status, kRect);
    CHECK(dc.Ink() == CRect(45, 35, 50, 40) && dc.At(45, 35) == Of(m_StatusBarSizeBox));
}

void Manager2007::Ribbon(Canvas& dc) {
    Bar bar;
    auto* plain = bar.AddCategory(L"Plain", 0, 0);
    auto* red = bar.AddContextCategory(L"Red", L"Tools", 9, AFX_CategoryColor_Red, 0, 0);
    dc.Clear();
    CHECK(OnDrawRibbonTabsFrame(&dc, &bar, kRect) == m_clrRibbonCategoryText && dc.Ink() == kNone);
    OnDrawRibbonCategory(&dc, plain, kRect);
    CHECK(dc.Ink() == kRect && dc.At(30, 25) == Of(m_ctrlRibbonCategoryBack, 0));
    OnDrawRibbonCategory(&dc, red, kRect);
    CHECK(dc.Ink() == kRect && dc.At(30, 25) == Context(1, 0));

    Tab tab;
    tab.Place(kRect);
    tab.SetParentCategory(plain);
    const auto drawn = [&](CMFCRibbonCategory* category, BOOL active, COLORREF image, COLORREF text) {
        tab.SetParentCategory(category);
        dc.Clear();
        CHECK(OnDrawRibbonCategoryTab(&dc, tab, active) == text);
        CHECK(dc.Ink() == CRect(10, 10, 50, 41) && dc.At(30, 25) == image);
    };
    drawn(plain, FALSE, Of(m_ctrlRibbonCategoryTab, 0), m_clrRibbonCategoryText);
    drawn(plain, TRUE, Of(m_ctrlRibbonCategoryTab, 3), m_clrRibbonCategoryTextHighlighted);
    drawn(red, FALSE, Context(2, 0), RGB(230, 1, 0));
    drawn(red, TRUE, Context(2, 3), RGB(230, 2, 0));
    tab.Set(true);
    drawn(plain, FALSE, Of(m_ctrlRibbonCategoryTab, 1), m_clrRibbonCategoryText);
    drawn(plain, TRUE, Of(m_ctrlRibbonCategoryTab, 4), m_clrRibbonCategoryTextHighlighted);
    drawn(red, TRUE, Context(2, 4), RGB(230, 4, 0));   // hot context tabs turn orange
    bar.Hide(1);
    drawn(plain, TRUE, Of(m_ctrlRibbonCategoryTab, 1), m_clrRibbonCategoryText);
    bar.Hide(0);
    tab.Set(true, true);
    drawn(plain, FALSE, Of(m_ctrlRibbonCategoryTab, 2), m_clrRibbonCategoryText);
    drawn(plain, TRUE, Of(m_ctrlRibbonCategoryTab, 3), m_clrRibbonCategoryTextHighlighted);
    tab.Set(false, false, false, false, false, true);
    drawn(plain, FALSE, Context(2, 0), RGB(230, 3, 0));
    tab.Set(false);
    bar.Truncate(100);
    dc.Clear();
    OnDrawRibbonCategoryTab(&dc, tab, FALSE);
    CHECK(dc.At(10, 25) == kEmpty && dc.At(11, 25) == Of(m_ctrlRibbonCategoryTab, 0));
    CHECK(dc.At(50, 25) == Of(m_ctrlRibbonCategoryTabSep, 0) && dc.At(52, 25) == kEmpty);
    bar.Truncate(0);

    ContextCaption caption;
    caption.Place(kRect);
    dc.Clear();
    CHECK(OnDrawRibbonCategoryCaption(&dc, caption) == GetGlobalData()->clrBarText && dc.Ink() == kNone);
    caption.color = AFX_CategoryColor_Red;
    CHECK(OnDrawRibbonCategoryCaption(&dc, caption) == RGB(230, 0, 0));
    CHECK(dc.Ink() == kRect && dc.At(30, 25) == Context(0, 0));

    CMFCRibbonButtonsGroup group;
    CHECK(OnDrawRibbonButtonsGroup(&dc, &group, kRect) == CLR_INVALID);
}

void Manager2007::Buttons(Canvas& dc) {
    Scroll scroll;
    scroll.Place(kRect);
    for (BOOL left : {FALSE, TRUE})
        for (int state = 0; state < 3; ++state) {
            scroll.left = left;
            scroll.Set(state > 0, state == 2);
            dc.Clear();
            OnDrawRibbonCategoryScroll(&dc, scroll);
            CHECK(dc.Ink() == kRect && dc.At(12, 12) == Of(m_ctrlRibbonCategoryBtnPage[left ? 0 : 1], state));
            CHECK(dc.Of(GetGlobalData()->clrBtnText) == (left ? CRect(28, 22, 32, 29) : CRect(29, 22, 33, 29)));
        }

    CaptionButton button;
    button.Place(kRect);
    const struct { UINT id; const CMFCToolBarImages& images; } commands[] = {
        {SC_CLOSE, m_SysBtnClose[0]}, {SC_MINIMIZE, m_SysBtnMinimize[0]},
        {SC_MAXIMIZE, m_SysBtnMaximize[0]}, {SC_RESTORE, m_SysBtnRestore[0]}};
    for (const auto& command : commands)
        for (HWND child : {HWND(nullptr), ::GetDesktopWindow()})
            for (int state = 0; state < 3; ++state) {
                button.SetID(command.id);
                button.child = child;
                button.Set(state > 0, state == 2);
                dc.Clear();
                OnDrawRibbonCaptionButton(&dc, button);
                CHECK(dc.Of(Of(command.images, state)) == CRect(27, 22, 32, 27));
                const auto& back = child ? m_ctrlRibbonBtn[0] : m_SysBtnBack[0];
                CHECK(dc.At(12, 12) == (state ? Of(back, state - 1) : kEmpty));
            }

    Pane pane(5, L"Pane");
    pane.Place(kRect);
    pane.Extend(FALSE);
    dc.Clear();
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == m_clrStatusBarText && dc.Ink() == kNone);
    pane.Set(false, false, true);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == m_clrStatusBarTextDisabled);
    pane.Extend(TRUE);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == m_clrExtenedStatusBarTextDisabled && dc.Ink() == kNone);
    pane.Set(true);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == m_clrToolBarBtnTextHighlighted);
    CHECK(dc.Ink() == CRect(11, 11, 49, 39) && dc.At(30, 25) == Of(m_ctrlRibbonBtnStatusPane, 0));
    pane.Set(false, false, false, false, true);
    CHECK(OnDrawRibbonStatusBarPane(&dc, nullptr, &pane) == m_clrStatusBarText);
    CHECK(dc.At(30, 25) == Of(m_ctrlRibbonBtnStatusPane, 1));

    CMFCRibbonCheckBox box(6, L"Box");
    dc.Clear();
    OnDrawRibbonCheckBoxOnList(&dc, &box, kRect, TRUE, FALSE);
    CHECK(dc.Ink() == CRect(27, 22, 32, 27) && dc.At(27, 22) == Of(m_MenuItemMarkerC));

    Element<CMFCRibbonButton> item;
    item.Place(kRect);
    item.Set(true, true);
    dc.Clear();
    OnDrawRibbonMainPanelButtonBorder(&dc, &item);
    CHECK(dc.Ink() == kNone);
}

void Manager2007::Panels(Canvas& dc) {
    Bar bar;
    CMFCRibbonCategory* categories[] = {
        bar.AddCategory(L"Plain", 0, 0),
        bar.AddContextCategory(L"Red", L"Tools", 9, AFX_CategoryColor_Red, 0, 0)};
    CMFCRibbonPanel* panels[] = {categories[0]->AddPanel(L"Panel"), categories[1]->AddPanel(L"Panel")};
    for (int i = 0; i < 2; ++i) {
        // Only the height of the caption counts.
        dc.Clear();
        CHECK(OnDrawRibbonPanel(&dc, panels[i], kRect, CRect(0, 0, 5, 10)) ==
              (i ? m_clrRibbonContextPanelText : m_clrRibbonPanelText));
        CHECK(dc.Ink() == kRect);
        CHECK(dc.Of(Of(i ? m_ctrlRibbonContextPanelBack_T : m_ctrlRibbonPanelBack_T, 0)) == CRect(10, 10, 50, 30));
        CHECK(dc.Of(Of(i ? m_ctrlRibbonContextPanelBack_B : m_ctrlRibbonPanelBack_B, 0)) == CRect(10, 30, 50, 40));
        dc.Clear();
        OnDrawRibbonPanel(&dc, panels[i], kRect, kNone);
        CHECK(dc.Ink() == kNone);
        OnDrawRibbonPanelCaption(&dc, panels[i], CRect(10, 20, 110, 42));
        const CRect text = dc.Of(m_clrRibbonPanelCaptionText);
        CHECK(text != kNone && abs((text.left + text.right) / 2 - 60) <= 3 && dc.GetTextColor() == RGB(0, 1, 2));
        dc.Clear();
        OnDrawRibbonPanelCaption(&dc, panels[i], CRect(10, 20, 30, 42));
        CHECK(dc.Ink() != kNone && dc.Ink().right <= 30);

        QuickButton button(panels[i]);
        button.Place(kRect);
        button.SetParentCategory(categories[i]);
        const auto face = [&](int image) { return i ? Context(3, image) : Of(m_ctrlRibbonBtnDefault, image); };
        const auto drawn = [&](COLORREF color) {
            dc.Clear();
            OnDrawRibbonDefaultPaneButton(&dc, &button);
            CHECK(dc.At(10, 25) == color);
            CHECK(dc.Of(Of(m_ctrlRibbonBtnDefaultIcon, 0)) == CRect(11, 13, 49, 51));
            CHECK(dc.Of(Of(m_RibbonBtnDefaultImage)) == CRect(27, 25, 32, 30));
        };
        drawn(face(0));
        button.Set(true);
        drawn(face(1));
        button.Set(true, true);
        drawn(face(2));
        button.Set(false, false, false, false, false, true);
        drawn(face(3));
        button.Set(true, false, false, true, false, true);
        drawn(face(2));
        button.Quick(TRUE);
        button.Set(true);
        dc.Clear();
        OnDrawRibbonDefaultPaneButton(&dc, &button);
        CHECK(dc.Ink() == kRect && dc.At(12, 12) == Of(m_ctrlRibbonBtnDefaultQAT, 1));
        CHECK(dc.Of(Of(m_RibbonBtnDefaultImage)) == CRect(27, 22, 32, 27));
    }
    dc.Clear();
    OnDrawRibbonMainPanelFrame(&dc, nullptr, kRect);
    CHECK(dc.Ink() == CRect(10, 10, 52, 40) && dc.At(30, 25) == kEmpty);
    CHECK(dc.At(10, 10) == Of(m_ctrlRibbonMainPanelBorder, 0));
    dc.Clear();
    OnDrawRibbonGalleryBorder(&dc, nullptr, kRect);
    CHECK(dc.Of(GetGlobalData()->clrBarShadow) == CRect(10, 10, 45, 40) && dc.At(20, 20) == kEmpty);
}

void Manager2007::Caption(Canvas& dc) {
    auto& frame = *new CFrameWnd;   // deletes itself with its window
    CHECK(frame.Create(nullptr, L"Document - Application", WS_OVERLAPPEDWINDOW, CRect(0, 0, 400, 300)));
    Bar bar;
    CHECK(bar.Attach(::CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE, 0, 0, 300, 80, frame.m_hWnd,
                                     HMENU(9), nullptr, nullptr)));
    LOGFONTW font{};
    GetGlobalData()->fontRegular.GetLogFont(&font);
    font.lfQuality = NONANTIALIASED_QUALITY;
    m_AppCaptionFont.DeleteObject();
    CHECK(m_AppCaptionFont.CreateFontIndirect(&font));

    const CRect caption(10, 10, 210, 40), title(20, 10, 200, 40);
    const int cx = ::GetSystemMetrics(SM_CXSIZEFRAME), cy = ::GetSystemMetrics(SM_CYSIZEFRAME);
    dc.Clear();
    OnDrawRibbonCaption(&dc, &bar, caption, title);
    { const CRect ink = dc.Ink(), x = dc.Of(m_clrAppCaptionActiveTitleText); BOOL dwm = FALSE; auto* lib = ::LoadLibraryW(L"dwmapi.dll");
      if (lib) if (auto f = (HRESULT(WINAPI*)(BOOL*))::GetProcAddress(lib, "DwmIsCompositionEnabled")) f(&dwm);
      printf("@ink %d,%d,%d,%d cx %d cy %d pad %d at8,12 %lx of %lx caption %d dwm %d global %d text %d,%d,%d,%d\n", ink.left, ink.top, ink.right, ink.bottom, cx, cy, ::GetSystemMetrics(92), dc.At(8, 12), Of(m_ctrlMainBorderCaption, 0), ::GetSystemMetrics(SM_CYCAPTION), dwm, 0, x.left, x.top, x.right, x.bottom);
      for (int y = 0; y < 45; y += 3) { for (int c : {2, 5, 8, 10, 12, 30, 100, 208, 212}) printf(" %06lx", dc.At(c, y)); puts(""); } }
    const CRect text = dc.Of(m_clrAppCaptionActiveTitleText);
    CHECK(text.left >= 20 && text.left < 24 && text.right < 180 && text.top > 14 && text.bottom < 36);
    m_bNcTextCenter = TRUE;
    dc.Clear();
    OnDrawRibbonCaption(&dc, &bar, caption, title);
    const CRect centered = dc.Of(m_clrAppCaptionActiveTitleText);
    HGDIOBJ previous = ::SelectObject(dc, m_AppCaptionFont.m_hObject);
    const CSize extent = dc.GetTextExtent(L"Document - Application");
    ::SelectObject(dc, previous);
    CHECK(centered.Width() == text.Width() && abs(centered.left - text.left - (title.Width() - extent.cx) / 2) <= 1);
    m_bNcTextCenter = FALSE;

    // Without an application button the frame's icon comes first.
    ICONINFO info{TRUE};
    info.hbmColor = ::CreateBitmap(16, 16, 1, 32, std::vector<DWORD>(256, 0xff0a1400).data());
    info.hbmMask = ::CreateBitmap(16, 16, 1, 1, std::vector<BYTE>(32).data());
    HICON icon = ::CreateIconIndirect(&info);
    frame.SetIcon(icon, FALSE);
    bar.Hide(2);
    dc.Clear();
    OnDrawRibbonCaption(&dc, &bar, caption, title);
    CHECK(dc.Of(RGB(10, 20, 0)) == CRect(15, 17, 31, 33));
    CHECK(dc.Of(m_clrAppCaptionActiveTitleText).left - text.left == 16);
    bar.Hide(0);

    // Styles before the release fade from both ends to the middle.
    m_nType = 15;
    m_clrAppCaptionActiveStart = RGB(240, 0, 0);
    m_clrAppCaptionActiveFinish = RGB(240, 0, 128);
    dc.Clear();
    OnDrawRibbonCaption(&dc, &bar, caption, title);
    CHECK(GetBValue(dc.At(9, 12)) < 10 && GetBValue(dc.At(110, 12)) > 118 && GetBValue(dc.At(208, 12)) < 10);
    CHECK(abs(GetBValue(dc.At(58, 12)) - 64) < 6 && dc.At(110, 10 - cy) == Of(m_ctrlMainBorderCaption, 0));
    m_nType = 20;

    ::DestroyWindow(bar.Detach());
    ::DestroyIcon(icon);
    ::DeleteObject(info.hbmColor);
    ::DeleteObject(info.hbmMask);
    CHECK(frame.DestroyWindow());
}
} // namespace

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    CWinAppEx app;
    GetGlobalData()->Initialize();
    CHECK(GetGlobalData()->m_nBitsPerPixel > 8 && !GetGlobalData()->IsHighContrastMode());
    Canvas dc;
    {
        Manager2003 manager;
        manager.Palette();
        manager.Sliders(dc);
        manager.Bars(dc);
        manager.Tasks(dc);
        manager.Ribbon(dc);
    }
    {
        auto* manager = new Manager2007;
        manager->CMFCVisualManagerOffice2003::OnUpdateSystemColors();
        manager->Fallback(dc);
        manager->Load();
        manager->Sliders(dc);
        manager->Bars(dc);
        manager->Ribbon(dc);
        manager->Buttons(dc);
        manager->Panels(dc);
        manager->Caption(dc);
        delete manager;
    }
    std::puts("Office visual manager checks passed");
    std::fflush(stdout);
    return 0;
}
