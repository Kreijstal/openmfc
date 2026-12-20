// CMFCBaseVisualManager - per-instance UxTheme handles and drawing primitives.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#include <uxtheme.h>
#include <vssym32.h>
#include <algorithm>
#include <cwchar>
#include <new>
#include <utility>

namespace {
constexpr const wchar_t* themeClasses[] = {
    L"WINDOW", L"TOOLBAR", L"REBAR", L"BUTTON", L"STATUS", L"COMBOBOX", L"PROGRESS",
    L"HEADER", L"SCROLLBAR", L"EXPLORERBAR", L"TREEVIEW", L"STARTPANEL", L"TASKBAND",
    L"TASKBAR", L"SPIN", L"TAB", L"TOOLTIP", L"TRACKBAR", L"MENU"
};
static_assert(sizeof(themeClasses) / sizeof(*themeClasses) == CMFCBaseVisualManager::ThemeCount);

BOOL ThemedPart(HTHEME theme, CDC* dc, const CRect& bounds, int part, int state) {
    if (!theme || !dc || !dc->GetSafeHdc()) return FALSE;
    return SUCCEEDED(::DrawThemeBackground(theme, dc->GetSafeHdc(), part, state, bounds, nullptr));
}

int ControlState(BOOL highlighted, BOOL enabled, BOOL pressed) {
    return !enabled ? PBS_DISABLED : pressed ? PBS_PRESSED : highlighted ? PBS_HOT : PBS_NORMAL;
}
}

CMFCBaseVisualManager::CMFCBaseVisualManager() { UpdateSystemColors(); }
CMFCBaseVisualManager::~CMFCBaseVisualManager() { CleanUpThemes(); }

void CMFCBaseVisualManager::CleanUpThemes() {
    for (auto& theme : m_themes)
        if (auto old = std::exchange(theme, nullptr)) ::CloseThemeData(old);
}

void CMFCBaseVisualManager::UpdateSystemColors() {
    CleanUpThemes();
    if (!::IsThemeActive() || !::IsAppThemed()) return;
    for (int i = 0; i < ThemeCount; ++i) m_themes[i] = ::OpenThemeData(nullptr, themeClasses[i]);
}

CMFCBaseVisualManager::WinXpTheme CMFCBaseVisualManager::GetStandardWindowsTheme() {
    wchar_t path[MAX_PATH]{}, color[MAX_PATH]{};
    if (FAILED(::GetCurrentThemeName(path, MAX_PATH, color, MAX_PATH, nullptr, 0))) return WinXpTheme_None;
    const auto* file = std::wcsrchr(path, L'\\');
    if (::lstrcmpiW(file ? file + 1 : path, L"Luna.msstyles")) return WinXpTheme_NonStandard;
    if (!::lstrcmpiW(color, L"NormalColor")) return WinXpTheme_Blue;
    if (!::lstrcmpiW(color, L"HomeStead")) return WinXpTheme_Olive;
    if (!::lstrcmpiW(color, L"Metallic")) return WinXpTheme_Silver;
    return WinXpTheme_NonStandard;
}

BOOL CMFCBaseVisualManager::DrawCheckBox(CDC* dc, CRect rect, BOOL hot, int checked, BOOL enabled, BOOL pressed) {
    const int group = checked == BST_INDETERMINATE ? 8 : checked ? 4 : 0;
    return ThemedPart(Theme(Button), dc, rect, BP_CHECKBOX, group + ControlState(hot, enabled, pressed));
}

BOOL CMFCBaseVisualManager::DrawRadioButton(CDC* dc, CRect rect, BOOL hot, BOOL checked, BOOL enabled, BOOL pressed) {
    return ThemedPart(Theme(Button), dc, rect, BP_RADIOBUTTON, (checked ? 4 : 0) + ControlState(hot, enabled, pressed));
}

BOOL CMFCBaseVisualManager::DrawComboDropButton(CDC* dc, CRect rect, BOOL disabled, BOOL dropped, BOOL hot) {
    return ThemedPart(Theme(Combo), dc, rect, CP_DROPDOWNBUTTON, ControlState(hot, !disabled, dropped));
}

BOOL CMFCBaseVisualManager::DrawComboBorder(CDC* dc, CRect rect, BOOL disabled, BOOL dropped, BOOL hot) {
    if (!Theme(Window)) return FALSE;
    if (!hot && !dropped) return TRUE;
    if (!dc || !dc->GetSafeHdc()) return FALSE;
    const int color = disabled ? COLOR_GRAYTEXT : COLOR_HIGHLIGHT;
    return ::FrameRect(dc->GetSafeHdc(), rect, ::GetSysColorBrush(color)) != 0;
}

BOOL CMFCBaseVisualManager::DrawPushButton(CDC* dc, CRect rect, CMFCButton* button, UINT state) {
    if (!Theme(Button)) return FALSE;
    const HWND hwnd = button ? button->GetSafeHwnd() : nullptr;
    const UINT flags = hwnd ? static_cast<UINT>(::SendMessageW(hwnd, BM_GETSTATE, 0, 0)) : 0;
    const bool disabled = (state & ODS_DISABLED) || (hwnd && !::IsWindowEnabled(hwnd));
    const bool pressed = (state & ODS_SELECTED) || (flags & (BST_PUSHED | BST_CHECKED));
    const bool hot = (state & ODS_HOTLIGHT) || (flags & BST_HOT);
    int part = ControlState(hot, !disabled, pressed);
    if (part == PBS_NORMAL && ((state & (ODS_DEFAULT | ODS_FOCUS)) || (hwnd && hwnd == ::GetFocus())))
        part = PBS_DEFAULTED;
    return ThemedPart(Theme(Button), dc, rect, BP_PUSHBUTTON, part);
}

void CMFCBaseVisualManager::FillReBarPane(CDC* dc, CBasePane* bar, CRect rect) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || rect.IsRectEmpty()) return;
    RECT bounds = *static_cast<const RECT*>(rect);
    if (Theme(Rebar)) {
        const HWND pane = bar ? bar->GetSafeHwnd() : nullptr;
        const HWND parent = pane ? ::GetParent(pane) : nullptr;
        if (parent && ::GetClientRect(parent, &bounds)) {
            ::MapWindowPoints(parent, pane, reinterpret_cast<POINT*>(&bounds), 2);
            ::UnionRect(&bounds, &bounds, rect);
        }
        if (SUCCEEDED(::DrawThemeBackground(Theme(Rebar), hdc, RP_BACKGROUND, 0, &bounds, rect))) return;
    }
    ::FillRect(hdc, rect, ::GetSysColorBrush(COLOR_BTNFACE));
}

BOOL CMFCBaseVisualManager::DrawStatusBarProgress(CDC* dc, CMFCStatusBar*, CRect bounds, int total, int current,
        COLORREF, COLORREF, COLORREF textColor, BOOL showText) {
    auto theme = Theme(Progress);
    if (!ThemedPart(theme, dc, bounds, PP_BAR, 0)) return FALSE;
    if (total <= 0) return TRUE;
    HDC hdc = dc->GetSafeHdc();
    RECT interior{};
    if (FAILED(::GetThemeBackgroundContentRect(theme, hdc, PP_BAR, 0, bounds, &interior)))
        interior = *static_cast<const RECT*>(bounds);
    current = (std::clamp)(current, 0, total);
    interior.right = interior.left + ::MulDiv(interior.right - interior.left, current, total);
    if (interior.right > interior.left) ::DrawThemeBackground(theme, hdc, PP_CHUNK, 0, &interior, nullptr);
    if (showText) {
        const int saved = ::SaveDC(hdc);
        wchar_t value[24]{};
        ::wsprintfW(value, L"%d%%", ::MulDiv(current, 100, total));
        ::SetBkMode(hdc, TRANSPARENT);
        ::SetTextColor(hdc, textColor == COLORREF(-1) ? ::GetSysColor(COLOR_BTNTEXT) : textColor);
        ::DrawTextW(hdc, value, -1, bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        if (saved) ::RestoreDC(hdc, saved);
    }
    return TRUE;
}

// Symbol: ?CleanUpThemes@CMFCBaseVisualManager@@IEAAXXZ
extern "C" void impl__CleanUpThemes_CMFCBaseVisualManager__IEAAXXZ(
    CMFCBaseVisualManager* pThis) {
    if (pThis) pThis->CMFCBaseVisualManager::CleanUpThemes();
}

// Symbol: ?UpdateSystemColors@CMFCBaseVisualManager@@IEAAXXZ
extern "C" void impl__UpdateSystemColors_CMFCBaseVisualManager__IEAAXXZ(
    CMFCBaseVisualManager* pThis) {
    if (pThis) pThis->CMFCBaseVisualManager::UpdateSystemColors();
}

// Symbol: ?GetStandardWindowsTheme@CMFCBaseVisualManager@@UEAA?AW4WinXpTheme@1@XZ
extern "C" int impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ(
    CMFCBaseVisualManager* pThis) {
    return pThis ? pThis->CMFCBaseVisualManager::GetStandardWindowsTheme() : CMFCBaseVisualManager::WinXpTheme_None;
}

// Symbol: ?DrawCheckBox@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHHH@Z
extern "C" int impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CRect rect, int bHot, int bChecked,
    int bEnabled, int bPressed) {
    return pThis && pThis->CMFCBaseVisualManager::DrawCheckBox(pDC, rect, bHot, bChecked, bEnabled, bPressed);
}

// Symbol: ?DrawComboBorder@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHH@Z
extern "C" int impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CRect rect, int bDisabled,
    int bIsDropped, int bIsHighlighted) {
    return pThis && pThis->CMFCBaseVisualManager::DrawComboBorder(pDC, rect, bDisabled, bIsDropped, bIsHighlighted);
}

// Symbol: ?DrawComboDropButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHH@Z
extern "C" int impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CRect rect, int bDisabled,
    int bIsDropped, int bIsHighlighted) {
    return pThis && pThis->CMFCBaseVisualManager::DrawComboDropButton(pDC, rect, bDisabled, bIsDropped, bIsHighlighted);
}

// Symbol: ?DrawPushButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCButton@@I@Z
extern "C" int impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CRect rect, CMFCButton* pButton,
    unsigned int uiState) {
    return pThis && pThis->CMFCBaseVisualManager::DrawPushButton(pDC, rect, pButton, uiState);
}

// Symbol: ?DrawRadioButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHHH@Z
extern "C" int impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CRect rect, int bHot, int bChecked,
    int bEnabled, int bPressed) {
    return pThis && pThis->CMFCBaseVisualManager::DrawRadioButton(pDC, rect, bHot, bChecked, bEnabled, bPressed);
}

// Symbol: ?FillReBarPane@CMFCBaseVisualManager@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@@Z
extern "C" void impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect rectClient) {
    if (pThis) pThis->CMFCBaseVisualManager::FillReBarPane(pDC, pBar, rectClient);
}

// Symbol: ??0CMFCBaseVisualManager@@QEAA@XZ
extern "C" void* impl___0CMFCBaseVisualManager__QEAA_XZ(void* pThis) {
    return pThis ? new (pThis) CMFCBaseVisualManager : nullptr;
}

// Symbol: ??1CMFCBaseVisualManager@@UEAA@XZ
extern "C" void impl___1CMFCBaseVisualManager__UEAA_XZ(CMFCBaseVisualManager* pThis) {
    if (pThis) pThis->CMFCBaseVisualManager::~CMFCBaseVisualManager();
}

// Symbol: ?DrawStatusBarProgress@CMFCBaseVisualManager@@UEAAHPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@HHKKKH@Z
extern "C" int impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z(
    CMFCBaseVisualManager* pThis, CDC* pDC, CMFCStatusBar* pBar,
    CRect rectProgress, int nProgressTotal, int nProgressCurr,
    unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText, int bProgressText) {
    return pThis && pThis->CMFCBaseVisualManager::DrawStatusBarProgress(pDC, pBar, rectProgress, nProgressTotal, nProgressCurr, clrBar, clrProgressBarDest, clrProgressText, bProgressText);
}
