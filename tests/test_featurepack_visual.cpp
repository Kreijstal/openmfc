// ABI and pixel checks for the native visual-manager classes.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagervs2008.h>
#include <afxvisualmanagerwindows7.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
struct ThemeProbe : CMFCBaseVisualManager {
    void exercise(CDC& dc) {
        const CRect rect(0, 0, 16, 16);
        const auto button = m_hThemeButton;
        auto& base = static_cast<CMFCBaseVisualManager&>(*this);
        CHECK(!!base.DrawCheckBox(&dc, rect, FALSE, 1, TRUE, FALSE) == !!button);
        CHECK(!!base.DrawRadioButton(&dc, rect, TRUE, FALSE, TRUE, TRUE) == !!button);
        CHECK(!!base.DrawComboDropButton(&dc, rect, FALSE, TRUE, TRUE) == !!m_hThemeComboBox);
        const auto theme = GetStandardWindowsTheme();
        CHECK(theme >= WinXpTheme_None && theme <= WinXpTheme_Silver);
        UpdateSystemColors();
        CHECK(!!m_hThemeButton == !!button);
    }
};

struct WindowsProbe : CMFCVisualManagerWindows {
    WindowsProbe() : CMFCVisualManagerWindows(TRUE) {}
    void exercise() {
        CMFCVisualManagerOfficeXP::CreateGripperBrush();
        CHECK(m_brGripperHorz.GetSafeHandle() && m_brGripperVert.GetSafeHandle());
        SetOfficeStyleMenus(TRUE);
        CHECK(IsOfficeStyleMenus());
        SetOfficeStyleMenus(FALSE);
        CHECK(!IsOfficeStyleMenus());
    }
};

void checkBasePainting(CDC& dc) {
    CMFCVisualManager manager(TRUE);
    const auto hdc = dc.GetSafeHdc();
    const auto marker = RGB(221, 12, 201);
    CRect rect(8, 8, 52, 48);
    auto reset = [&] {
        HBRUSH brush = ::CreateSolidBrush(marker);
        CHECK(brush && ::FillRect(hdc, rect, brush));
        ::DeleteObject(brush);
    };
    reset();
    COLORREF text = marker;
    CHECK(manager.CMFCVisualManager::OnDrawBrowseButton(&dc, rect, nullptr, CMFCVisualManager::ButtonsIsPressed, text));
    CHECK(text == marker && ::GetPixel(hdc, 25, 30) != marker);
    reset();
    CHECK(manager.CMFCVisualManager::OnDrawMenuLabel(&dc, rect) == ::GetSysColor(COLOR_MENUTEXT));
    CHECK(::GetPixel(hdc, 25, 30) != marker);
    reset();
    manager.CMFCVisualManager::OnDrawSplitterBorder(&dc, nullptr, rect);
    CHECK(::GetPixel(hdc, 8, 12) != marker);
    reset();
    manager.CMFCVisualManager::OnDrawSplitterBox(&dc, nullptr, rect);
    CHECK(::GetPixel(hdc, 8, 12) != marker);
    reset();
    const auto swatch = RGB(42, 32, 127);
    manager.CMFCVisualManager::OnDrawRibbonColorPaletteBox(&dc, nullptr, nullptr, swatch, rect,
                                                          TRUE, TRUE, FALSE, FALSE, FALSE);
    CHECK(::GetPixel(hdc, 25, 30) == swatch);
}

void checkDraw(CDC& dc) {
    CWnd frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
        CRect(0, 0, 260, 200), nullptr, 0));
    CMFCTabCtrl tabs;
    CHECK(tabs.Create(CMFCTabCtrl::STYLE_3D_VS2005, CRect(0, 0, 240, 180), &frame, 91,
                      CMFCBaseTabCtrl::LOCATION_TOP));
    CStatic page;
    CHECK(page.Create(L"", WS_CHILD, CRect(0, 0, 120, 100), &tabs, 51));
    tabs.CMFCBaseTabCtrl::AddTab(&page, L"First");
    tabs.CMFCTabCtrl::RecalcLayout();
    CRect bounds;
    CHECK(tabs.CMFCBaseTabCtrl::GetTabRect(0, bounds) && !bounds.IsRectEmpty());
    auto* manager = static_cast<CMFCVisualManagerVS2008*>(RUNTIME_CLASS(CMFCVisualManagerVS2008)->CreateObject());
    CHECK(manager && manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerVS2005)));
    CHECK(manager->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOfficeXP)));
    constexpr auto marker = RGB(248, 1, 237);
    const auto brush = ::CreateSolidBrush(marker);
    CHECK(brush && ::FillRect(dc.GetSafeHdc(), bounds, brush));
    ::DeleteObject(brush);
    COLORREF dark, black, light, face, shadow, bright;
    CBrush* faceBrush = nullptr;
    CBrush* blackBrush = nullptr;
    manager->CMFCVisualManager::GetTabFrameColors(&tabs, dark, black, light, face, shadow, bright, faceBrush, blackBrush);
    CHECK(faceBrush && faceBrush->GetSafeHandle());
    CHECK(blackBrush && blackBrush->GetSafeHandle());
    manager->CMFCVisualManagerVS2008::OnDrawTab(&dc, bounds, 0, TRUE, &tabs);
    ::GdiFlush();
    auto pt = bounds.CenterPoint();
    CHECK(::GetPixel(dc.GetSafeHdc(), pt.x, pt.y) != marker);
    delete manager;
    tabs.AutoDestroyWindow(FALSE);
    tabs.CMFCBaseTabCtrl::RemoveAllTabs();
}
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    CDC dc;
    CHECK(dc.CreateCompatibleDC(nullptr));
    auto screen = ::GetDC(nullptr);
    auto bitmap = ::CreateCompatibleBitmap(screen, 400, 200);
    ::ReleaseDC(nullptr, screen);
    CHECK(bitmap);
    auto old = ::SelectObject(dc.GetSafeHdc(), bitmap);
    CHECK(old);
    ThemeProbe().exercise(dc);
    WindowsProbe().exercise();
    checkBasePainting(dc);
    checkDraw(dc);
    auto* office = RUNTIME_CLASS(CMFCVisualManagerOffice2007)->CreateObject();
    CHECK(office && office->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerOffice2003)));
    delete office;
    auto* windows = RUNTIME_CLASS(CMFCVisualManagerWindows7)->CreateObject();
    CHECK(windows && windows->IsKindOf(RUNTIME_CLASS(CMFCVisualManagerWindows)));
    delete windows;
    CHECK(RUNTIME_CLASS(CMFCVisualManagerWindows7)->m_nObjectSize == sizeof(CMFCVisualManagerWindows7));
    CHECK(RUNTIME_CLASS(CMFCVisualManagerOffice2007)->m_nObjectSize == sizeof(CMFCVisualManagerOffice2007));
    ::SelectObject(dc.GetSafeHdc(), old);
    ::DeleteObject(bitmap);
    std::puts("Feature pack visual manager tests passed");
}
