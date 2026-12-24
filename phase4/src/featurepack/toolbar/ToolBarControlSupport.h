#pragma once
// What the toolbar buttons with an edit box or a date and time control share.

#include "openmfc/afxmfc.h"
#include "../tabs/TabLayout.h"

extern "C" int MS_ABI impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(unsigned int command, CObList* buttons);
extern "C" unsigned long MS_ABI impl__GetHotTextColor_CMFCToolBar__SAKXZ();
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarButton* button, CDC* dc, const RECT* bounds, int selected);
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarButton* button, SIZE* result, CDC* dc, const SIZE* standard, int horizontal);
extern "C" void MS_ABI impl__FillSolidRect_CDC__QEAAXPEBUtagRECT__K_Z(CDC* dc, const RECT* bounds, unsigned long color);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC* dc, const RECT* bounds, unsigned long topLeft, unsigned long bottomRight);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* toolTip, CWnd* window, const wchar_t* text, const RECT* bounds, unsigned __int64 id);

namespace openmfc::detail::toolbar {

// The rest of AFX_GLOBAL_DATA, for the height of the text.
struct FullGlobalData : tabs::GlobalData {
    CFont fontDefaultGUIBold, fontUnderline, fontDefaultGUIUnderline, fontVert, fontVertCaption, fontSmall, fontMarlett;
    CRect rectVirtual;
    BOOL isWindows7, isRemoteSession, isBlackHighContrast, isWhiteHighContrast, useBuiltIn32BitIcons;
    BOOL menuAnimation, menuFadeEffect, isRTL, enableAccessibility;
    BOOL underlineShortcuts, sysUnderlineShortcuts, refreshAutohideBars;
    int bitsPerPixel, dragFrameThicknessFloat, dragFrameThicknessDock, autoHideSpacing, autoHideMargin;
    int coveredPercent, maxToolTipWidth, shellAutohideBars;
    int textHeightHorz, textHeightVert, textWidthHorz, textWidthVert;
    double ribbonImageScale;
    BOOL isRibbonImageScale, bufferedPaintInited;
    HINSTANCE dwmapi;
};
static_assert(sizeof(FullGlobalData) == 720);

inline int TextHeight() { return static_cast<FullGlobalData&>(tabs::Global()).textHeightHorz; }

constexpr UINT disabledStyle = 0x40000;   // TBBS_DISABLED of afxext.h

// A window of a button may be missing, or an object without a window.
inline HWND HandleOf(const CWnd* window) { return window ? window->m_hWnd : nullptr; }
inline bool IsShown(const CWnd* window) {
    const HWND handle = HandleOf(window);
    return handle && (::GetWindowLongW(handle, GWL_STYLE) & WS_VISIBLE);
}

inline CRect BoundsInParent(HWND window) {
    CRect bounds;
    ::GetWindowRect(window, bounds);
    ::MapWindowPoints(HWND_DESKTOP, ::GetParent(window), reinterpret_cast<POINT*>(static_cast<RECT*>(bounds)), 2);
    return bounds;
}

inline void UseRegularFont(HWND window) {
    ::SendMessageW(window, WM_SETFONT, reinterpret_cast<WPARAM>(tabs::Global().fontRegular.m_hObject), TRUE);
}

inline bool IsCustomizing() { return impl__m_bCustomizeMode_CMFCToolBar__1HA != FALSE; }

// While the toolbars are customized, only commands that the user may not
// change look disabled.
inline bool LooksDisabled(const CMFCToolBarButton& button, bool customizing) {
    return customizing ? !button.IsEditable() : (button.m_nStyle & disabledStyle) != 0;
}

inline bool HasLabelBelow(const CMFCToolBarButton& button, BOOL horizontal) {
    return horizontal && button.m_bTextBelow && !button.m_strText.IsEmpty();
}

inline void DrawLabel(const CMFCToolBarButton& button, CDC& dc, CRect bounds, bool disabled, bool hot) {
    const auto& global = tabs::Global();
    COLORREF color = global.clrBtnText;
    if (disabled) color = global.clrGrayedText;
    else if (hot) color = impl__GetHotTextColor_CMFCToolBar__SAKXZ();
    dc.SetTextColor(color);
    dc.DrawTextW(button.m_strText, button.m_strText.GetLength(), bounds, DT_CENTER | DT_WORDBREAK);
}

inline CSize MeasureLabel(CDC& dc, const CString& text, int width) {
    CRect bounds(0, 0, width, 0);
    dc.DrawTextW(text, text.GetLength(), bounds, DT_CENTER | DT_WORDBREAK | DT_CALCRECT);
    return bounds.Size();
}

// The first button of a command in all toolbars. Null if there is none; it is
// an error if that button has another type.
template<class Button> Button* FirstButtonOf(UINT command) {
    CObList buttons;
    if (!impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(command, &buttons)) return nullptr;
    CObject* first = buttons.GetHead();
    if (!first || !first->IsKindOf(RUNTIME_CLASS(Button))) AfxThrowInvalidArgException();
    return static_cast<Button*>(first);
}

// Calls action for the buttons of this type with the command.
template<class Button, class Action> void ForButtonsOf(UINT command, Action action) {
    CObList buttons;
    impl__GetCommandButtons_CMFCToolBar__SAHIAEAVCObList___Z(command, &buttons);
    for (auto position = buttons.GetHeadPosition(); position != nullptr;) {
        CObject* button = buttons.GetNext(position);
        if (button && button->IsKindOf(RUNTIME_CLASS(Button))) action(static_cast<Button&>(*button));
    }
}

}  // namespace openmfc::detail::toolbar
